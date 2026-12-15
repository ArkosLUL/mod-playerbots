"""Tests for the fight-model measure reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic 25N pull with one AoE of known radius, a hazard, two add waves, a mover at a known speed,
far-off trash and a redirected player spell pins each section of `raidobs.fightmodel`.
"""
from __future__ import annotations

import json
import pathlib
import sys
import tempfile
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from raidobs import fightmodel as fm  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

CREATURE = 1 << 32
BOSS = CREATURE | 1
ADDS = [CREATURE | 10, CREATURE | 11, CREATURE | 12, CREATURE | 13]
RUNNER = CREATURE | 20
TRASH = CREATURE | 30
VEHICLE = CREATURE | 40
TANK, HEALER, MELEE, RANGED = 7401, 7402, 7403, 7404
ROSTER = ((TANK, "tank"), (HEALER, "heal"), (MELEE, "melee"), (RANGED, "ranged"))
AOE, HAZARD, SACRIFICE, TRANSFORMATION, BEAM = 500, 600, 6940, 700, 800


def row(guid: int, x: float, y: float, moving: int = 0) -> list:
    return [guid, x, y, 0.0, 0.0, 100.0, 100.0, 0, moving, 0, 0, 0, 0, 100.0]


def snap(when: int, rows: list, hz: list | None = None) -> dict:
    rec = {"t": when, "e": "snap", "u": rows}
    if hz is not None:
        rec["hz"] = hz
    return rec


def hit(when: int, victim: int, spell: int, source: int = BOSS, amount: int = 1000) -> dict:
    return {"t": when, "e": "dmg", "s": source, "d": victim, "sp": spell, "a": amount, "ok": 0, "ab": 0,
            "rs": 0, "hp": 90.0}


def raid(when: int, extra: list | None = None) -> list:
    return [row(BOSS, 0, 0), row(TANK, 5, 0), row(HEALER, 0, 8), row(MELEE, 0, -12), row(RANGED, 24, 0)] + (extra or [])


def pull() -> list[dict]:
    records = [
        {"e": "hdr", "v": 14, "ts": 1789800000000, "map": 631, "inst": 1, "diff": 1, "boss": "test-boss",
         "roster": [{"g": guid, "n": f"P{guid}", "r": role, "c": "warrior", "h": 0} for guid, role in ROSTER]},
        {"t": 0, "e": "pull", "boss": "test-boss", "src": "bossstate"},
        {"t": 1, "e": "unit", "g": BOSS, "en": 100, "n": "Test Boss", "b": 1, "mhp": 1000000},
        *({"t": 1, "e": "unit", "g": guid, "en": 200, "n": "Add", "mhp": 50000} for guid in ADDS),
        {"t": 1, "e": "unit", "g": RUNNER, "en": 300, "n": "Runner", "mhp": 9000},
        {"t": 1, "e": "unit", "g": TRASH, "en": 400, "n": "Trash", "mhp": 70000},
        {"t": 1, "e": "unit", "g": VEHICLE, "en": 500, "n": "Ridden", "own": TANK, "mhp": 90000},
        {"t": 1, "e": "spell", "sp": AOE, "n": "Shockwave"},
        {"t": 1, "e": "spell", "sp": HAZARD, "n": "Pool"},
        {"t": 1, "e": "spell", "sp": SACRIFICE, "n": "Hand of Sacrifice"},
        snap(500, raid(500)),
        {"t": 9000, "e": "cast", "s": BOSS, "sp": AOE, "tgt": 0, "ct": 0},
        {"t": 29000, "e": "cast", "s": BOSS, "sp": AOE, "tgt": 0, "ct": 0},
        {"t": 15000, "e": "cast", "s": TANK, "sp": SACRIFICE, "tgt": HEALER, "ct": 0},
    ]
    for when in (10000, 30000):
        records += [hit(when, TANK, AOE), hit(when + 100, HEALER, AOE)]
    records += [snap(19500, raid(19500), hz=[[HAZARD, 20.0, 0.0, 0.0, 5.0, 1]]),
                hit(19600, RANGED, HAZARD),
                hit(16000, TANK, SACRIFICE),
                hit(17000, HEALER, TRANSFORMATION, source=VEHICLE),
                {"t": 17000, "e": "cast", "s": VEHICLE, "sp": 701, "tgt": TRASH, "ct": 0},
                snap(40000, raid(40000, [row(ADDS[0], 0, 5), row(ADDS[1], 12, -6)])),
                hit(40100, HEALER, BEAM, source=ADDS[0]), hit(40100, TANK, BEAM, source=ADDS[0]),
                hit(40200, RANGED, BEAM, source=ADDS[1]), hit(40200, MELEE, BEAM, source=ADDS[1])]
    waves = [(20000, ADDS[:2]), (50000, ADDS[2:])]
    for when, guids in waves:
        records.append(snap(when, raid(when, [row(guid, 3, 3) for guid in guids]
                                       + [row(TRASH, 300, 0)])))
    for step in range(8):
        when = 60000 + step * 500
        records.append(snap(when, raid(when, [row(RUNNER, 30 + step * 4.0, 0, moving=1)])))
    return records


class MeasureTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.path = pathlib.Path(self.tmp.name) / "631_1_test-boss_1789800000.ndjson"
        self.path.write_text("\n".join(json.dumps(rec) for rec in pull()) + "\n", encoding="utf-8")
        self.result = fm.measure_trace(Trace(self.path))

    def tearDown(self):
        self.tmp.cleanup()

    def test_aoe_radius_from_caster(self):
        aoe = self.result["spells"][AOE]
        self.assertEqual(aoe["groups"], [10000, 30000])
        self.assertEqual(aoe["victims"], [2, 2])
        self.assertEqual(sorted(aoe["caster_hit"]), [5.0, 5.0, 8.0, 8.0])
        self.assertEqual(aoe["caster_miss"], [12.0, 12.0])

    def test_radius_from_each_hits_own_caster(self):
        beam = self.result["spells"][BEAM]
        self.assertEqual(beam["victims"], [4])
        self.assertEqual([round(d, 2) for d in sorted(beam["caster_hit"])], [3.0, 7.07, 13.42, 13.42])
        self.assertEqual([round(d, 2) for d in beam["caster_miss"]], [17.0, 9.22])

    def test_hazard_edge(self):
        pool = self.result["spells"][HAZARD]
        self.assertEqual(pool["hz_spell"], HAZARD)
        self.assertEqual(pool["hz_hit"], [-1.0])

    def test_ridden_creature_hits_count_its_casts_do_not(self):
        self.assertEqual(self.result["spells"][TRANSFORMATION]["hits"], 1)
        self.assertNotIn(701, self.result["casts"])
        self.assertNotIn(500, self.result["adds"])

    def test_casts_and_player_spells(self):
        self.assertEqual(self.result["casts"][AOE], [9000, 29000])
        self.assertNotIn(SACRIFICE, self.result["spells"])
        self.assertNotIn(SACRIFICE, self.result["casts"])

    def test_add_waves_skip_far_trash(self):
        adds = self.result["adds"]
        self.assertEqual(set(adds), {200, 300})
        self.assertEqual(adds[200]["waves"], [20000, 50000])
        self.assertEqual(adds[200]["sizes"], [2, 2])

    def test_runner_speed(self):
        speeds = self.result["speeds"][300]
        self.assertEqual(len(speeds), 7)
        for value in speeds:
            self.assertAlmostEqual(value, 8.0)

    def test_render_and_build(self):
        text = fm.build([self.path], "test-boss", set(), 5)
        self.assertIn("## 25N: 1 pulls", text)
        self.assertIn("| Shockwave 500 | Test Boss 100 |", text)
        self.assertIn("| Add 200 | 4.0 | 0:20 | 30.0 s | 2 |", text)
        self.assertIn("| Runner 300 | 7 | 8.00 | 8.00 | 8.00 |", text)
        self.assertIn("Pool 600: -1.0/-1.0 /", text)
        self.assertNotIn("Trash", text)
        self.assertNotIn("Hand of Sacrifice", text)

    def test_no_match(self):
        self.assertEqual(fm.build([self.path], "other-boss", set(), 5), "no traces matched\n")


if __name__ == "__main__":
    unittest.main()
