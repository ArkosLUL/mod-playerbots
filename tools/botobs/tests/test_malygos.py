"""Tests for the Malygos reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic 25-man phase one on the +46.51 degree landing: an off-tank on the flank spot, a healer who
holds him and walks out, a breath whose caster carrier blows up on the flank, a gripped spark corpse
behind the stack buffing both damage dealers. Each variant breaks one settled tactic. The shared v14
fixture shows every section reads empty elsewhere.
"""
from __future__ import annotations

import contextlib
import io
import json
import math
import pathlib
import sys
import tempfile
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from bosses import malygos as mg  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL_V14 = BOTOBS / "fixtures" / "full-v14.ndjson"

MT = 8801
OT = 8802
MELEE = 8803
CASTER = 8804
HEALER = 8805
HUNTER = 8806
BOSS = (1 << 32) | 1
SPARK = (1 << 32) | 2

ANGLE = 0.8117
UX, UY = math.cos(ANGLE), math.sin(ANGLE)
Z = 266.1


def spot(offset: float, lateral: float = 0.0) -> tuple[float, float]:
    return (mg.CENTRE[0] + UX * offset - UY * lateral, mg.CENTRE[1] + UY * offset + UX * lateral)


BOSS_SPOT = spot(29.0)
TANK_SPOT = spot(46.0)
STACK = spot(14.0)
FLANK = spot(12.0, 24.0)
HUNTER_SPOT = spot(-14.0)
CORPSE = spot(9.0)


def row(guid: int, where: tuple[float, float], target: int = 0, hp: float = 100.0) -> list:
    return [guid, where[0], where[1], Z, 0, hp, 100, target]


def pull(holder: int = HEALER, holder_walks: bool = True, carrier_walks: bool = True,
         tricks_on: int = MT, offtank_at: tuple[float, float] = FLANK, holder_arrives: int = 12000,
         holder_leaves: int = 13000) -> list[dict]:
    records = [
        {"e": "hdr", "v": 19, "ts": 1797766734000, "map": 616, "inst": 2, "diff": 1, "boss": "malygos",
         "bin": 1797766558000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 24, "hardmode": {}, "iccbuffs": 0},
         "roster": [{"g": MT, "n": "Bulwark", "c": 1, "r": "tank", "h": 0},
                    {"g": OT, "n": "Bastion", "c": 2, "r": "tank", "h": 0},
                    {"g": MELEE, "n": "Shiv", "c": 4, "r": "melee", "h": 0},
                    {"g": CASTER, "n": "Frostbolt", "c": 8, "r": "ranged", "h": 0},
                    {"g": HEALER, "n": "Mender", "c": 5, "r": "heal", "h": 0},
                    {"g": HUNTER, "n": "Arrow", "c": 3, "r": "ranged", "h": 0}]},
        {"t": 0, "e": "unit", "g": BOSS, "en": 28859, "n": "Malygos", "b": 1},
        {"t": 0, "e": "unit", "g": SPARK, "en": 30084, "n": "Power Spark"},
        {"t": 0, "e": "spell", "sp": 60072, "n": "Arcane Breath"},
        {"t": 0, "e": "spell", "sp": 61079, "n": "Arcane Breath"},
        {"t": 0, "e": "pull", "boss": "malygos", "src": "bossstate"},
    ]
    for t in range(0, 31000, 1000):
        victim = holder if 10000 <= t <= holder_leaves else MT
        hp = 100.0 if t < 2000 else 99.0 - t / 1000
        holder_spot = FLANK if holder_walks and holder_arrives <= t <= holder_leaves else STACK
        carrier_spot = FLANK if carrier_walks and 18000 <= t <= 21000 else STACK
        units = [
            row(BOSS, BOSS_SPOT, victim, hp),
            row(MT, TANK_SPOT, BOSS),
            row(OT, offtank_at, BOSS),
            row(MELEE, holder_spot if holder == MELEE else (CORPSE if 6000 <= t <= 12000 else STACK), BOSS),
            row(CASTER, carrier_spot if 16000 <= t else (CORPSE if 6000 <= t <= 12000 else STACK), BOSS),
            row(HEALER, holder_spot if holder == HEALER else STACK),
            row(HUNTER, HUNTER_SPOT, BOSS),
        ]
        spark_spot = CORPSE if t >= 6000 else (CORPSE[0] + 60.0 - 10.0 * t / 1000, CORPSE[1])
        units.append(row(SPARK, spark_spot))
        records.append({"t": t, "e": "snap", "u": units})
    records += [
        {"t": 5500, "e": "cast", "s": MELEE, "sp": 49576, "tgt": SPARK},
        {"t": 7000, "e": "aura", "d": MELEE, "s": SPARK, "sp": 55849, "dur": 1500},
        {"t": 7000, "e": "aura", "d": CASTER, "s": SPARK, "sp": 55849, "dur": 1500},
        {"t": 8000, "e": "note", "g": CASTER, "k": "malygos.brake", "txt": "1"},
        {"t": 9500, "e": "note", "g": CASTER, "k": "malygos.brake", "txt": "0"},
        {"t": 9000, "e": "cast", "s": MELEE, "sp": 57934, "tgt": tricks_on},
        {"t": 15000, "e": "cast", "s": BOSS, "sp": 60072, "tgt": MT, "ct": 1000},
        {"t": 16000, "e": "aura", "d": MT, "s": BOSS, "sp": 60072, "dur": 5000, "p": 0},
        {"t": 16000, "e": "aura", "d": CASTER, "s": BOSS, "sp": 60072, "dur": 5000, "p": 0},
        {"t": 21000, "e": "cast", "s": MT, "sp": 61079, "tr": 1},
        {"t": 21000, "e": "cast", "s": CASTER, "sp": 61079, "tr": 1},
        {"t": 21000, "e": "dmg", "s": BOSS, "d": MT, "sp": 61079, "a": 20000, "ok": 0, "hp": 90.0},
        {"t": 21000, "e": "dmg", "s": BOSS, "d": CASTER, "sp": 61079, "a": 20000, "ok": 0, "hp": 90.0},
    ]
    if carrier_walks:
        records.append({"t": 21000, "e": "dmg", "s": BOSS, "d": OT, "sp": 61079, "a": 20000, "ok": 0, "hp": 90.0})
    else:
        records.append({"t": 21000, "e": "dmg", "s": BOSS, "d": HEALER, "sp": 61079, "a": 20000, "ok": 0,
                        "hp": 30.0})
        records.append({"t": 21050, "e": "death", "g": HEALER, "killer": BOSS, "x": STACK[0], "y": STACK[1],
                        "z": Z, "rewind": [[21000, BOSS, 61079, 20000]]})
    records.append({"t": 40000, "e": "end", "out": "wipe"})
    return sorted(records, key=lambda rec: rec.get("t", -1))


def load(records: list[dict]) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / "616_2_malygos_1797766734.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


def printed(show, *args) -> str:
    out = io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
        show(*args)
    return out.getvalue()


def verdicts(trace: Trace) -> dict[str, str]:
    return {name: verdict for name, _, verdict, _ in mg.guide_rows(trace)}


class Guide(unittest.TestCase):
    def test_a_clean_phase_one_passes_every_check(self):
        self.assertEqual(verdicts(load(pull())), {
            "pool shift": "pass", "off-tank on the flank": "pass", "DPS threat cap": "pass",
            "Tricks on the main tank": "pass", "breath carriers out": "pass", "aggro holders to the flank": "pass"})

    def test_a_carrier_blowing_up_in_the_stack_fails(self):
        trace = load(pull(carrier_walks=False))
        self.assertEqual(verdicts(trace)["breath carriers out"], "FAIL")
        self.assertIn("blast caught 1 bystander(s), 1 died to it", printed(mg.show_breath, trace))

    def test_a_damage_dealer_holding_him_in_the_stack_fails_twice(self):
        found = verdicts(load(pull(holder=MELEE, holder_walks=False)))
        self.assertEqual((found["DPS threat cap"], found["aggro holders to the flank"]), ("FAIL", "FAIL"))

    def test_a_holder_reaching_the_flank_after_five_seconds_fails(self):
        trace = load(pull(holder_arrives=16000, holder_leaves=16000))
        self.assertEqual(verdicts(trace)["aggro holders to the flank"], "FAIL")
        self.assertIn("at the flank +6.0 s", printed(mg.show_aggro, trace))

    def test_tricks_off_the_main_tank_fails(self):
        self.assertEqual(verdicts(load(pull(tricks_on=CASTER)))["Tricks on the main tank"], "FAIL")

    def test_an_off_tank_on_the_stack_fails(self):
        self.assertEqual(verdicts(load(pull(offtank_at=STACK)))["off-tank on the flank"], "FAIL")


class Sections(unittest.TestCase):
    def test_banner_names_phase_one(self):
        self.assertIn("phase one 0:02.000-0:40.000", printed(mg.show_banner, load(pull())))

    def test_aggro_reads_the_walk_to_the_flank(self):
        self.assertIn("0:10.000 Mender (heal) 3.0 s, at the flank +2.0 s", printed(mg.show_aggro, load(pull())))

    def test_sparks_count_the_buffed(self):
        self.assertIn("gripped by Shiv", printed(mg.show_sparks, load(pull())))
        self.assertIn("casters 1/1, melee 0/0 buffed", printed(mg.show_sparks, load(pull())))

    def test_brake_spans(self):
        self.assertIn("Frostbolt (ranged) 1 latch(es), 1.5 s held", printed(mg.show_brake, load(pull())))

    def test_every_section_reads_empty_on_another_boss(self):
        trace = Trace(FULL_V14)
        out = io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
            mg.show_banner(trace)
            for _, _, section in mg.SECTIONS:
                section(trace)
        self.assertIn("not a Malygos pull", out.getvalue())


if __name__ == "__main__":
    unittest.main()
