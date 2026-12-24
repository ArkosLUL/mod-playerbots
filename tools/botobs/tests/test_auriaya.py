"""Tests for the Auriaya reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic pull walks one Sentry onto a druid off-tank, in form and behind Survival Instincts or
neither, while a second one stands on nobody; the shared v14 fixture shows every section reads empty
elsewhere.
"""
from __future__ import annotations

import contextlib
import io
import json
import pathlib
import sys
import tempfile
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from bosses import auriaya as au  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL_V14 = BOTOBS / "fixtures" / "full-v14.ndjson"

MAIN = 7801
OFF = 7802
CASTER = 7803
AURIAYA = (1 << 32) | 1
SENTRY = (1 << 32) | 2
IDLER = (1 << 32) | 3

RAGE = 1
MANA = 0
SURVIVAL_INSTINCTS = 61336
BARKSKIN = 22812


def row(guid: int, x: float, hp: float, target: int, power: int = MANA, z: float = 411.0) -> list:
    return [guid, x, 50.0, z, 0, hp, 100, target, 0, 0, 0, 0, power, 50]


def pull(ready: bool, z: float = 411.0) -> list[dict]:
    records = [
        {"e": "hdr", "v": 19, "ts": 1797772149000, "map": 603, "inst": 84, "diff": 1, "boss": "auriaya",
         "bin": 1797766558000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 6, "hardmode": {}, "iccbuffs": 0},
         "roster": [{"g": MAIN, "n": "Bulwark", "r": "tank", "c": 2, "h": 0},
                    {"g": OFF, "n": "Bruin", "r": "tank", "c": 11, "h": 0},
                    {"g": CASTER, "n": "Caster", "r": "ranged", "c": 9, "h": 0}]},
        {"t": 0, "e": "unit", "g": AURIAYA, "en": 33515, "n": "Auriaya", "b": 1},
        {"t": 0, "e": "unit", "g": SENTRY, "en": 34014, "n": "Sanctum Sentry"},
        {"t": 0, "e": "unit", "g": IDLER, "en": 34014, "n": "Sanctum Sentry"},
        {"t": 0, "e": "pull", "boss": "auriaya", "src": "engage"},
        {"t": 5000, "e": "note", "g": OFF, "k": "auriaya.sentry", "txt": "free"},
    ]
    if ready:
        records.append({"t": 11000, "e": "aura", "d": OFF, "s": OFF, "sp": SURVIVAL_INSTINCTS, "dur": 20000})
    else:
        records.append({"t": 13000, "e": "cast", "s": OFF, "sp": 53312})
    for second in range(0, 31):
        near = second >= 14
        records.append({"t": second * 1000, "e": "snap", "u": [
            row(AURIAYA, 1960.0, 100, MAIN),
            row(OFF, 1950.0, 100, SENTRY if near else 0, RAGE if ready else MANA, z),
            row(SENTRY, 1951.0 if near else 1990.0, 100 if second < 25 else 0, OFF),
            row(IDLER, 1990.0, 100, 0 if 16 <= second <= 28 else MAIN),
        ]})
    records.append({"t": 14200, "e": "dmg", "s": SENTRY, "d": OFF, "sp": 0, "a": 12000 if ready else 25000, "ok": 0,
                    "hp": 60.0})
    if not ready:
        records.append({"t": 15000, "e": "aura", "d": OFF, "s": OFF, "sp": BARKSKIN, "dur": 12000})
        records.append({"t": 16000, "e": "death", "g": OFF, "killer": SENTRY, "x": 1950.0, "y": 50.0, "z": 411.0,
                        "rewind": [[15900, SENTRY, 0, 25000]]})
    records.append({"t": 30500, "e": "end", "out": "kill"})
    return [records[0]] + sorted(records[1:], key=lambda rec: rec["t"])


def load(records: list[dict]) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / "603_84_auriaya_1797772149.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


def printed(show, *args) -> str:
    out = io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
        show(*args)
    return out.getvalue()


class Opening(unittest.TestCase):
    def test_a_bear_braced_before_they_reach_him(self):
        self.assertEqual(printed(au.show_opening, load(pull(True))), (
            "THE SENTRIES REACH THE OFF-TANK\n"
            "  Bruin at 0:14.000\n"
            "  form: bear at the pull, bear then\n"
            "  defensive up: Survival Instincts\n"
            "  first hits: 12,000 at 0:14.200\n"
            "  lived\n"))

    def test_a_druid_out_of_form_with_a_late_defensive(self):
        self.assertEqual(printed(au.show_opening, load(pull(False))), (
            "THE SENTRIES REACH THE OFF-TANK\n"
            "  Bruin at 0:14.000\n"
            "  form: no bear form at the pull, no bear form then\n"
            "  defensive up: none, the first is Barkskin at 0:15.000\n"
            "  first hits: 25,000 at 0:14.200\n"
            "  Nature's Grasp at 0:13.000\n"
            "  died 0:16.000\n"))

    def test_an_expired_defensive_does_not_count(self):
        records = pull(True)
        records.append({"t": 13500, "e": "aura", "d": OFF, "s": OFF, "sp": SURVIVAL_INSTINCTS, "r": 1})
        trace = load([records[0]] + sorted(records[1:], key=lambda rec: rec["t"]))
        self.assertEqual(au.opening(trace)["up"], [])

    def test_an_off_tank_under_the_floor_is_called_out(self):
        self.assertIn("UNDER THE FLOOR from 0:00.000", printed(au.show_opening, load(pull(True, z=-27.7))))


class Sentries(unittest.TestCase):
    def test_deaths_and_the_longest_idle_stretch(self):
        self.assertEqual(printed(au.show_sentries, load(pull(True))), (
            "SENTRIES\n"
            "  dead at 0:24.000, the end alive\n"
            "  longest with a living one on nobody: 12s from 0:16.000\n"
            "  cooldowns on them: none\n"))

    def test_the_cooldowns_spent_on_them(self):
        records = pull(True) + [{"t": t, "e": "note", "g": CASTER, "k": "auriaya.burst", "txt": name}
                                for t, name in ((15000, "starfall"), (16000, "bladestorm"), (17000, "starfall"))]
        self.assertIn("  cooldowns on them: starfall 2, bladestorm 1\n", printed(au.show_sentries, load(records)))


class Floor(unittest.TestCase):
    @staticmethod
    def walk(t: int, z: float) -> dict:
        return {"t": t, "e": "move", "g": OFF, "k": "point", "x": 1951.3, "y": 64.1, "z": z, "ok": 1, "r": "",
                "by": au.SENTRY_WALK, "pr": "combat"}

    def test_nobody_down_there(self):
        records = pull(True) + [self.walk(6000, 412.3)]
        self.assertEqual(printed(au.show_floor, load(records)), (
            "UNDER THE FLOOR\n"
            "  bots 0, 0s together; walks aimed there 0 of 1; reach walks held 0\n"))

    def test_a_fallen_off_tank_and_the_walk_that_did_it(self):
        records = pull(True, z=-27.7) + [self.walk(6000, 412.3), self.walk(6500, -27.7)]
        self.assertEqual(printed(au.show_floor, load(records)), (
            "UNDER THE FLOOR\n"
            "  Bruin (tank) 0:00.000 .. 0:30.000, 30s\n"
            "  bots 1, 30s together; walks aimed there 1 of 2, auriaya sentry taunt action 1; reach walks held 0\n"))

    def test_a_reach_walk_aimed_there_and_one_held(self):
        records = pull(True) + [self.walk(6000, -27.7) | {"by": "reach melee"},
                                {"t": 6500, "e": "veto", "g": CASTER, "m": au.FLOOR_HOLD, "a": "reach spell"}]
        self.assertEqual(printed(au.show_floor, load(records)), (
            "UNDER THE FLOOR\n"
            "  bots 0, 0s together; walks aimed there 1 of 1, reach melee 1; reach walks held 1\n"))

    def test_a_fallen_sentry_counts_apart_and_only_while_it_lives(self):
        records = pull(True)
        for rec in records:
            if rec["e"] == "snap" and rec["t"] >= 20000:
                rec["u"][2][3] = -27.7
        self.assertEqual(printed(au.show_floor, load(records)), (
            "UNDER THE FLOOR\n"
            "  a Sentry 0:20.000 .. 0:24.000, 4s\n"
            "  bots 0, 0s together; walks aimed there 0 of 0; reach walks held 0\n"))


class Deaths(unittest.TestCase):
    def test_by_mechanic(self):
        self.assertEqual(printed(au.show_deaths, load(pull(False))), (
            "DEATHS BY MECHANIC\n"
            "    1  Sentry melee, first at 0:16.000 (tank 1)\n"))

    def test_banner(self):
        self.assertIn("outcome kill at 0:30.500, 1 death(s)", printed(au.show_banner, load(pull(False))))


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_boss(self):
        trace = Trace(FULL_V14)
        out = io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
            au.show_banner(trace)
            for _, _, section in au.SECTIONS:
                section(trace)
        self.assertIn("not an Auriaya pull", out.getvalue())


if __name__ == "__main__":
    unittest.main()
