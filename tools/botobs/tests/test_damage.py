"""Tests for where damage dealers lose damage, and for the one shape of every reader's guide checks.

    python -m unittest discover -s tools/botobs/tests
"""
from __future__ import annotations

import importlib
import json
import pathlib
import sys
import tempfile
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))
from bosses import sindragosa  # noqa: E402
from raidobs.checks import FAIL, NONE, PASS, guide_checks, has_checks, verdict_of  # noqa: E402
from raidobs.damage import (  # noqa: E402
    DEAD, IDLE, ON_ADDS, ON_BOSS, STOPPED, UNTARGETED, WALKING, damage_of, health_curve)
from raidobs.trace import Trace  # noqa: E402

BOSS = (1 << 32) | 50
ADD = (1 << 32) | 51
DRAKE = (3 << 32) | 9
ROGUE, MAGE, WARRIOR, TANK, PRIEST = 1, 2, 3, 4, 5
ROLES = {ROGUE: "melee", MAGE: "ranged", WARRIOR: "melee", TANK: "tank", PRIEST: "heal"}
SECOND = 1000


class Fight:
    """A pull written one second at a time; every roster member stands on the boss and hits it for 100 a second
    unless a second says otherwise."""

    def __init__(self, seconds: int):
        self.seconds = seconds
        self.changes: dict[tuple[int, int], dict] = {}
        self.boss_health = lambda second: 100.0
        self.riders: dict[int, int] = {}

    def during(self, guid: int, start: int, stop: int, **change) -> Fight:
        for second in range(start, stop):
            self.changes.setdefault((guid, second), {}).update(change)
        return self

    def trace(self) -> Trace:
        lines = [{"e": "hdr", "v": 14, "ts": 1, "map": 631, "diff": 3, "boss": "sindragosa",
                  "roster": [{"g": guid, "n": f"Bot{guid}", "c": 4, "r": role} for guid, role in ROLES.items()]},
                 {"e": "unit", "t": 0, "g": BOSS, "n": "Sindragosa", "en": 36853, "b": 1},
                 {"e": "unit", "t": 0, "g": ADD, "n": "Ice Tomb", "en": 36980},
                 {"e": "unit", "t": 0, "g": DRAKE, "n": "Wyrmrest Skytalon", "en": 30161, "own": ROGUE},
                 {"e": "note", "t": 0, "g": TANK, "k": "sg.phase", "txt": "ground"}]
        dealt = dict.fromkeys(ROLES, 0)
        for second in range(self.seconds + 1):
            rows = [[BOSS, 0.0, 0.0, 0.0, 0.0, self.boss_health(second), 100, 0, 0, 0, 0, 0]]
            for guid in ROLES:
                now = self.changes.get((guid, second), {})
                x, y = now.get("at", (-5.0, 0.0))
                rows.append([guid, x, y, 0.0, 0.0, now.get("hp", 100), 100, now.get("target", BOSS),
                             now.get("moving", 0), 0, now.get("casting", 0), dealt[guid]])
                dealt[guid] += now.get("damage", 100)
            if self.riders.get(ROGUE, self.seconds + 1) <= second:
                rows.append([DRAKE, 0.0, 0.0, 0.0, 0.0, 100, 0, 0, 0, 0, 0, 0])
            lines.append({"e": "snap", "t": second * SECOND, "u": rows})
        lines.append({"e": "end", "t": self.seconds * SECOND, "out": "wipe"})
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "631_1_sindragosa_1796650000.ndjson"
            path.write_text("\n".join(json.dumps(line) for line in lines) + "\n", encoding="utf-8")
            return Trace(path)

    def damage(self, stop: int | None = None) -> dict:
        return damage_of(self.trace(), (stop or self.seconds) * SECOND)


class Damage(unittest.TestCase):
    def test_a_raid_that_only_hits_the_boss_loses_nothing(self):
        found = Fight(20).damage()
        self.assertEqual(found["ms"], 20 * SECOND)
        self.assertEqual(found["dealt"], 5 * 20 * 100)
        self.assertEqual(found["roles"]["melee"]["time"][ON_BOSS], 2 * 20 * SECOND)
        self.assertEqual(sum(found["roles"]["melee"]["lost"].values()), 0)

    def test_walking_loses_only_what_it_did_not_deal(self):
        found = Fight(20).during(ROGUE, 5, 10, moving=1, damage=40).damage()["roles"]["melee"]
        self.assertEqual(found["time"][WALKING], 5 * SECOND)
        self.assertEqual(found["lost"][WALKING], 5 * 60)

    def test_time_without_a_target_is_lost_even_on_the_move(self):
        found = Fight(20).during(MAGE, 5, 9, target=0, moving=1, damage=0).damage()["roles"]["ranged"]
        self.assertEqual((found["time"][UNTARGETED], found["time"][WALKING]), (4 * SECOND, 0))
        self.assertEqual(found["lost"][UNTARGETED], 400)

    def test_standing_silent_for_three_seconds_is_idle_but_a_cast_or_a_short_gap_is_not(self):
        def idle(**change) -> int:
            stop = change.pop("stop", 9)
            return Fight(20).during(MAGE, 5, stop, damage=0, **change).damage()["roles"]["ranged"]["time"][IDLE]

        self.assertEqual(idle(), 4 * SECOND)
        self.assertEqual(idle(casting=42842), 0)
        self.assertEqual(idle(stop=7), 0)

    def test_adds_are_work_and_not_a_loss(self):
        found = Fight(20).during(ROGUE, 5, 15, target=ADD).damage()["roles"]["melee"]
        self.assertEqual(found["time"][ON_ADDS], 10 * SECOND)
        self.assertEqual(sum(found["lost"].values()), 0)

    def test_a_dead_dealer_loses_its_own_rate_to_the_end(self):
        found = Fight(20).during(ROGUE, 10, 21, hp=0, damage=0).damage()["roles"]["melee"]
        self.assertEqual((found["time"][DEAD], found["lost"][DEAD]), (10 * SECOND, 1000))

    def test_seconds_in_which_nobody_hits_are_the_raids_not_the_bots(self):
        fight = Fight(30)
        for guid in ROLES:
            fight.during(guid, 10, 20, moving=1, damage=0)
        found = fight.damage()["roles"]
        self.assertEqual(found["melee"]["time"][STOPPED], 2 * 8 * SECOND)
        self.assertEqual(found["melee"]["time"][WALKING], 2 * 2 * SECOND)

    def test_riding_time_is_left_out(self):
        fight = Fight(20).during(ROGUE, 10, 21, target=0, damage=0)
        fight.riders[ROGUE] = 10
        found = fight.damage()
        self.assertEqual(found["ms"], 10 * SECOND)
        self.assertEqual(sum(found["roles"]["melee"]["lost"].values()), 0)

    def test_the_damage_stops_at_the_given_time(self):
        found = Fight(20).during(ROGUE, 12, 20, moving=1, damage=0).damage(stop=10)
        self.assertEqual(found["dealt"], 5 * 10 * 100)
        self.assertEqual(sum(found["roles"]["melee"]["lost"].values()), 0)

    def test_no_damage_reads_nothing(self):
        fight = Fight(10)
        for guid in ROLES:
            fight.during(guid, 0, 11, damage=0)
        self.assertEqual(fight.damage(), {})


class Curve(unittest.TestCase):
    def test_the_lowest_health_so_far_every_ten_seconds(self):
        fight = Fight(30)
        fight.boss_health = lambda second: 90.0 if second == 25 else 100.0 - second
        self.assertEqual(health_curve(fight.trace(), {BOSS}, 30 * SECOND), [100.0, 91.0, 81.0, 71.0])
        self.assertEqual(health_curve(fight.trace(), set(), 30 * SECOND), [])


class Checks(unittest.TestCase):
    def test_every_reader_with_a_guide_section_is_understood(self):
        trace = Fight(1).trace()
        seen = 0
        for source in sorted((BOTOBS / "bosses").glob("*.py")):
            if "\ndef show_guide(" not in source.read_text(encoding="utf-8"):
                continue
            reader = importlib.import_module(f"bosses.{source.stem}")
            with self.subTest(source.stem):
                self.assertTrue(has_checks(reader))
                found = guide_checks(reader, trace)
                self.assertTrue(found)
                self.assertLessEqual(set(found.values()), {PASS, FAIL, NONE})
            seen += 1
        self.assertGreater(seen, 10)

    def test_a_verdict_is_a_word_or_a_truth_value(self):
        self.assertEqual([verdict_of(row) for row in (("a", "3 of 4", "FAIL", "rule"), ("a", True, "x"),
                                                      ("a", "x", None), ("a", "rule", "pass", "x"), ("a", "-", "x"))],
                         [FAIL, PASS, NONE, PASS, NONE])
        with self.assertRaises(ValueError):
            verdict_of(("a", "no", "verdict"))

    def test_sindragosas_flank_costs_what_the_same_bot_deals_behind_her(self):
        front = Fight(40).during(ROGUE, 20, 30, at=(5.0, 0.0), damage=40)
        self.assertEqual(sindragosa.check_costs(front.trace()), {"melee flank": 10 * 60})
        self.assertEqual(sindragosa.check_costs(Fight(40).trace()), {"melee flank": 0})
        walking = Fight(40).during(ROGUE, 20, 30, at=(5.0, 0.0), damage=40, moving=1)
        self.assertEqual(sindragosa.check_costs(walking.trace()), {"melee flank": 0})


if __name__ == "__main__":
    unittest.main()
