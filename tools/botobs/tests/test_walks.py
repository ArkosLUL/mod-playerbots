"""Tests for which walks the bots needed.

    python -m unittest discover -s tools/botobs/tests
"""
from __future__ import annotations

import json
import pathlib
import sys
import tempfile
import types
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))
from bosses import the_lich_king  # noqa: E402
from raidobs.areas import Area, circle, cone  # noqa: E402
from raidobs.trace import Trace  # noqa: E402
from raidobs.walks import (  # noqa: E402
    EARLY, HIT, JOB, NOT, REACH, UNJUDGED, UNORDERED, Judge, judge_of, rule_rows, swept_areas, walking_of)

BOSS = (1 << 32) | 50
TRAP = (1 << 32) | 51
DEFILE = (1 << 32) | 52
DRAKE = (3 << 32) | 9
ROGUE, MAGE, TANK, PRIEST, WARRIOR = 1, 2, 4, 5, 6
ROLES = {ROGUE: "melee", MAGE: "ranged", TANK: "tank", PRIEST: "heal", WARRIOR: "melee"}
STEP = 250
SPEED = 7.0


class Fight:
    """Everybody stands by the boss at the origin unless told to walk; a walk goes at run speed."""

    def __init__(self, seconds: int):
        self.stop = seconds * 1000
        self.paths: dict[int, list[tuple[int, tuple, tuple, float]]] = {}
        self.starts = {ROGUE: (-3.0, 0.0), MAGE: (-20.0, 0.0), TANK: (3.0, 0.0), PRIEST: (-20.0, 2.0),
                       WARRIOR: (-3.0, 1.0), BOSS: (0.0, 0.0)}
        self.more: list[dict] = []
        self.riders: tuple[int, int, int] | None = None
        self.ground: list[list] = []
        self.targets = {TANK: BOSS, PRIEST: 0, BOSS: TANK}

    def walk(self, guid: int, second: float, to: tuple, rule: str = "stand", speed: float = SPEED) -> Fight:
        when = int(second * 1000)
        self.paths.setdefault(guid, []).append((when, self.at(guid, when), to, speed))
        if rule:
            self.more.append({"e": "move", "t": when, "g": guid, "k": "point", "ok": 1, "by": rule})
        return self

    def at(self, guid: int, when: int) -> tuple:
        spot = self.starts[guid]
        for start, origin, to, speed in self.paths.get(guid, []):
            if when < start:
                break
            whole = ((to[0] - origin[0]) ** 2 + (to[1] - origin[1]) ** 2) ** 0.5
            part = min(1.0, speed * (when - start) / 1000 / whole)
            spot = (origin[0] + part * (to[0] - origin[0]), origin[1] + part * (to[1] - origin[1]))
        return spot

    def cast(self, guid: int, second: float, target: int, ct: int = 0, spell: int = 1) -> Fight:
        self.more.append({"e": "cast", "t": int(second * 1000), "s": guid, "sp": spell, "tgt": target, "ct": ct})
        return self

    def trace(self) -> Trace:
        lines = [{"e": "hdr", "v": 14, "ts": 1, "map": 631, "diff": 3, "boss": "the-lich-king",
                  "roster": [{"g": guid, "n": f"Bot{guid}", "c": 4, "r": role} for guid, role in ROLES.items()]},
                 {"e": "unit", "t": 0, "g": BOSS, "n": "The Lich King", "en": 36597, "b": 1},
                 {"e": "unit", "t": 0, "g": TRAP, "n": "Shadow Trap", "en": 39137},
                 {"e": "unit", "t": 0, "g": DEFILE, "n": "Defile", "en": 38757},
                 {"e": "unit", "t": 0, "g": DRAKE, "n": "Drake", "en": 1, "own": ROGUE}]
        rows = list(self.more)
        for when in range(0, self.stop + 1, STEP):
            units = []
            for guid in self.starts:
                x, y = self.at(guid, when)
                target = self.targets.get(guid, BOSS)
                units.append([guid, x, y, 0.0, 0.0, 100, 100, target, 0, 0, 0, 0])
            if self.riders and self.riders[1] <= when < self.riders[2]:
                units.append([DRAKE, 0.0, 0.0, 0.0, 0.0, 100, 100, 0, 0, 0, 0, 0])
            rows.append({"e": "snap", "t": when, "u": units, "hz": self.ground})
        lines += sorted(rows, key=lambda row: row["t"])
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "631_1_the-lich-king_1.ndjson"
            path.write_text("\n".join(json.dumps(line) for line in lines), encoding="utf-8")
            return Trace(path)


def verdicts(fight: Fight, *areas, jobs=None) -> list[tuple]:
    walks = Judge(fight.trace(), fight.stop, list(areas), jobs).run()
    return [(walk.guid, walk.verdict, walk.why) for walk in walks]


class WalkTest(unittest.TestCase):
    def test_swept_ground_that_helps_who_stands_in_it_is_no_danger(self):
        fight = Fight(10)
        fight.ground = [[50, -20.0, 0.0, 0.0, 5.0, 1], [51, -20.0, 0.0, 0.0, 6.0, 1], [52, -20.0, 0.0, 0.0, 7.0, 0]]
        fight.more.append({"e": "aura", "t": 1000, "s": BOSS, "d": MAGE, "sp": 51, "p": 1})
        self.assertEqual([area.covers((-15.5, 0.0), 1000) for area in swept_areas(fight.trace())], [True])

    def test_a_walk_out_of_an_area_is_needed_and_one_into_the_next_yard_of_it_is_not(self):
        pool = circle("pool", 4000, 9000, (-20.0, 0.0), 5.0)
        self.assertEqual(verdicts(Fight(20).walk(MAGE, 2, (-20.0, 12.0)), pool), [(MAGE, HIT, "pool")])
        self.assertEqual(verdicts(Fight(20).walk(MAGE, 2, (-20.0, 3.0)), pool), [(MAGE, NOT, "")])
        self.assertEqual(verdicts(Fight(20).walk(MAGE, 2, (-20.0, 12.0))), [(MAGE, NOT, "")])

    def test_a_hit_that_comes_much_later_makes_the_walk_early(self):
        pool = circle("pool", 15000, 16000, (-20.0, 0.0), 5.0)
        self.assertEqual(verdicts(Fight(20).walk(MAGE, 2, (-20.0, 12.0)), pool), [(MAGE, EARLY, "pool")])

    def test_melee_after_a_boss_that_left_is_needed(self):
        fight = Fight(20).walk(BOSS, 2, (20.0, 0.0), "").walk(ROGUE, 3, (17.0, 0.0), "reach melee")
        self.assertEqual(verdicts(fight), [(ROGUE, REACH, "out of reach")])

    def test_a_walk_away_from_the_target_is_not_reach(self):
        fight = Fight(20).walk(BOSS, 2, (20.0, 0.0), "").walk(ROGUE, 3, (-20.0, 0.0), "stand")
        self.assertEqual(verdicts(fight), [(ROGUE, NOT, "")])

    def test_a_job_and_a_tank_are_not_judged_by_standing_still(self):
        fight = Fight(20).walk(MAGE, 2, (-20.0, 12.0), "carry").walk(TANK, 2, (3.0, 9.0), "tank spot")
        self.assertEqual(verdicts(fight, jobs={"carry": "the plague"}), [(MAGE, JOB, "the plague"), (TANK, UNJUDGED, "")])

    def test_a_healer_needs_the_walk_when_most_of_its_heals_would_not_reach(self):
        far = Fight(20).walk(TANK, 1, (60.0, 0.0), "").walk(PRIEST, 9, (30.0, 2.0))
        for second in (10, 12, 14):
            far.cast(PRIEST, second, TANK)
        self.assertIn((PRIEST, REACH, "out of reach"), verdicts(far))
        for second in (10.5, 11, 12.5, 13):
            far.cast(PRIEST, second, ROGUE)
        self.assertIn((PRIEST, NOT, ""), verdicts(far))

    def test_a_throw_is_no_walk_and_a_new_rule_starts_a_new_one(self):
        self.assertEqual(verdicts(Fight(20).walk(MAGE, 2, (-20.0, 30.0), "", speed=40.0)), [])
        fight = Fight(20).walk(MAGE, 2, (-20.0, 14.0), "stand").walk(MAGE, 3, (-20.0, 28.0), "dodge")
        rules = [walk.rule for walk in Judge(fight.trace(), fight.stop).run()]
        self.assertEqual(rules, ["stand", "dodge"])

    def test_a_walk_nobody_ordered_and_one_while_riding(self):
        fight = Fight(20).walk(MAGE, 2, (-20.0, 14.0), "")
        self.assertEqual([walk.rule for walk in Judge(fight.trace(), fight.stop).run()], [UNORDERED])
        ridden = Fight(20).walk(ROGUE, 2, (-3.0, 14.0))
        ridden.riders = (ROGUE, 0, 20_001)
        self.assertEqual(Judge(ridden.trace(), ridden.stop).run(), [])

    def test_melee_reach_leaves_out_charges_and_ranged_buttons(self):
        fight = Fight(60)
        for second in range(30):
            fight.cast(ROGUE, second, BOSS)
        fight.walk(WARRIOR, 31, (-28.0, 1.0), "")
        for second in range(40, 52):
            fight.cast(WARRIOR, second, BOSS)
        self.assertEqual(Judge(fight.trace(), fight.stop).reach.of(ROGUE, BOSS), 5.0)

    def test_an_enemy_that_would_have_caught_the_bot_makes_the_walk_needed(self):
        fight = Fight(20)
        fight.starts[TRAP] = (30.0, 0.0)
        fight.targets[TRAP] = MAGE
        fight.walk(TRAP, 2, (-20.0, 0.0), "").walk(MAGE, 2, (-20.0, 30.0), "kite")
        self.assertEqual(verdicts(fight), [(MAGE, HIT, "chased by Shadow Trap")])
        fight.targets[TRAP] = TANK
        self.assertEqual(verdicts(fight), [(MAGE, NOT, "")])

    def test_who_carries_an_area_only_needs_to_walk_away_from_the_others(self):
        carried = Area("Blood Nova", 5000, 5000, lambda point, when: True, MAGE, 8.0)
        self.assertEqual(verdicts(Fight(20).walk(MAGE, 2, (-20.0, 14.0)), carried), [(MAGE, HIT, "Blood Nova on others")])
        self.assertEqual(verdicts(Fight(20).walk(MAGE, 2, (-20.0, 4.0)), carried), [(MAGE, NOT, "")])

    def test_a_cone_covers_only_its_front(self):
        front = cone("wave", 10, (0.0, 0.0), 0.0, 20.0, 90.0)
        self.assertTrue(front.covers((10.0, 5.0), 10))
        self.assertFalse(front.covers((5.0, 10.0), 10))
        self.assertFalse(front.covers((-5.0, 0.0), 10))
        self.assertFalse(front.covers((25.0, 0.0), 10))


class WalkingTest(unittest.TestCase):
    def test_a_needless_walk_costs_the_casting_it_replaced(self):
        fight = Fight(20).walk(MAGE, 10, (-20.0, 14.0))
        for second in range(0, 10):
            fight.cast(MAGE, second, BOSS, ct=1000)
        for second in range(12, 21):
            fight.cast(MAGE, second, BOSS, ct=1000)
        out = walking_of(None, fight.trace(), fight.stop)
        self.assertEqual(out["areas"], [])
        mage = out["roles"]["ranged"]
        self.assertEqual((mage["n"], mage["alive"], mage["walking"], mage["needless"]), (1, 20_000, 2000, 2000))
        self.assertEqual(mage["busy"][0], 1.0)
        self.assertLess(mage["busy"][1], 0.2)
        self.assertEqual(out["rules"][0]["rule"], "stand")
        self.assertEqual(out["rules"][0]["lost"], mage["lost"])
        both = rule_rows([out, out])
        self.assertEqual((both[0]["walks"], both[0]["lost"]), (2, 2 * mage["lost"]))
        self.assertEqual(out["rules"][0]["walks"], 1)

    def test_the_reader_names_areas_and_jobs(self):
        reader = types.SimpleNamespace(
            walk_areas=lambda trace: [circle("pool", 0, 20_000, (-20.0, 0.0), 5.0)], WALK_JOBS={"carry": "the plague"})
        fight = Fight(20).walk(MAGE, 2, (-20.0, 12.0)).walk(WARRIOR, 2, (-3.0, 12.0), "carry")
        self.assertEqual(walking_of(reader, fight.trace(), fight.stop)["areas"], ["pool"])
        self.assertEqual({walk.verdict for walk in judge_of(reader, fight.trace(), fight.stop).run()}, {HIT, JOB})

    def test_the_reader_names_a_single_walk_a_job(self):
        reader = types.SimpleNamespace(walk_job_of=lambda trace: lambda walk: "home" if walk.guid == MAGE else None)
        fight = Fight(20).walk(MAGE, 2, (-20.0, 12.0)).walk(WARRIOR, 2, (-3.0, 12.0))
        verdicts = {walk.guid: walk.verdict for walk in judge_of(reader, fight.trace(), fight.stop).run()}
        self.assertEqual(verdicts[MAGE], JOB)
        self.assertNotEqual(verdicts[WARRIOR], JOB)

    def test_an_area_in_another_realm_hits_nobody_here(self):
        fight = Fight(20).walk(MAGE, 2, (-20.0, 12.0))
        for hits, verdict in ((None, HIT), (lambda guid, when: guid != MAGE, NOT)):
            area = Area("beam", 0, 20_000, lambda point, when: point[1] < 6.0, hits=hits)
            reader = types.SimpleNamespace(walk_areas=lambda trace, area=area: [area])
            walk, = judge_of(reader, fight.trace(), fight.stop).run()
            self.assertEqual(walk.verdict, verdict)


class LichKingAreasTest(unittest.TestCase):
    def test_a_shadow_trap_and_a_defile_that_grows_with_each_hit(self):
        fight = Fight(20)
        fight.starts |= {TRAP: (40.0, 0.0), DEFILE: (0.0, 40.0)}
        fight.more += [{"e": "dmg", "t": 5000, "s": DEFILE, "d": MAGE, "sp": 73710, "a": 1} for _ in range(4)]
        areas = {area.name: area for area in the_lich_king.walk_areas(fight.trace())}
        self.assertEqual(set(areas), {"Shadow Trap", "Defile"})
        self.assertEqual(areas["Shadow Trap"].start, 5000)
        self.assertTrue(areas["Shadow Trap"].covers((42.0, 0.0), 6000))
        self.assertFalse(areas["Shadow Trap"].covers((44.0, 0.0), 6000))
        self.assertFalse(areas["Defile"].covers((11.0, 40.0), 1000))
        self.assertTrue(areas["Defile"].covers((11.0, 40.0), 6000))

    def test_the_winter_lasts_to_the_quake_that_drops_the_edge(self):
        fight = Fight(60)
        fight.cast(BOSS, 10, 0, ct=2500, spell=74272).cast(BOSS, 40, 0, ct=1500, spell=72262)
        areas = {area.name: area for area in the_lich_king.walk_areas(fight.trace())}
        self.assertEqual((areas["Remorseless Winter"].start, areas["Remorseless Winter"].stop), (12_500, 40_000))
        self.assertTrue(areas["Remorseless Winter"].covers((30.0, 0.0), 20_000))
        self.assertEqual(areas["fallen edge"].start, 46_500)
        self.assertFalse(areas["fallen edge"].covers(the_lich_king.LK_CENTRE, 50_000))


if __name__ == "__main__":
    unittest.main()
