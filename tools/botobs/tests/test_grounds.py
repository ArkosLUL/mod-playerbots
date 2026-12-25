"""Tests for learning from pulls which ground an ability hits, and for laying it over a trace.

    python -m unittest discover -s tools/botobs/tests
"""
from __future__ import annotations

import dataclasses
import json
import math
import pathlib
import sys
import tempfile
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))
from learn_grounds import learn, observe, picks_one, updated  # noqa: E402
from raidobs import grounds  # noqa: E402
from raidobs.grounds import AIMED, CUE, HITS, SOURCE, UNIT, areas_of, read, write  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

BOSS = (1 << 32) | 1
BOMB = (1 << 32) | 2
SPELL, THROW = 900, 901
RAID = {guid: (4.0 * guid, 0.0) for guid in range(1, 11)}
STEP = 250


def pull(records: list[dict], seconds: int = 40, unit: tuple | None = None, facing: float = 0.0,
         raid: dict | None = None) -> Trace:
    """The boss at the origin, ten bots on a line 4 yd apart unless `raid` says where, and maybe one unit (spot, first
    second, last second)."""
    lines = [{"e": "hdr", "v": 14, "ts": 1, "map": 631, "diff": 3, "boss": "x",
              "roster": [{"g": guid, "n": f"Bot{guid}", "c": 4, "r": "ranged"} for guid in RAID]},
             {"e": "unit", "t": 0, "g": BOSS, "n": "Boss", "en": 1, "b": 1},
             {"e": "unit", "t": 0, "g": BOMB, "n": "Bomb", "en": 2},
             {"e": "spell", "t": 0, "sp": SPELL, "n": "Blast"}]
    rows = list(records)
    for when in range(0, seconds * 1000 + 1, STEP):
        units = [[BOSS, 0.0, 0.0, 0.0, facing, 100, 100, 0, 0, 0, 0, 0]]
        units += [[guid, *spot, 0.0, 0.0, 100, 100, BOSS, 0, 0, 0, 0] for guid, spot in (raid or RAID).items()]
        if unit and unit[1] * 1000 <= when <= unit[2] * 1000:
            units.append([BOMB, *unit[0], 0.0, 0.0, 100, 100, 0, 0, 0, 0, 0])
        rows.append({"e": "snap", "t": when, "u": units})
    lines += sorted(rows, key=lambda row: row["t"])
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / "631_1_x_1.ndjson"
        path.write_text("\n".join(json.dumps(line) for line in lines), encoding="utf-8")
        return Trace(path)


def hits(when: int, victims, source: int = BOSS) -> list[dict]:
    return [{"e": "dmg", "t": when, "s": source, "d": guid, "sp": SPELL, "a": 1} for guid in victims]


def cast(when: int, target: int = 0, spell: int = SPELL, ct: int = 0) -> dict:
    return {"e": "cast", "t": when, "s": BOSS, "sp": spell, "tgt": target, "ct": ct}


class LearnTest(unittest.TestCase):
    def only(self, trace: Trace):
        found = learn([observe(trace)], "x")
        self.assertEqual(len(found), 1, found)
        return found[0]

    def test_a_blast_round_its_caster_counts_the_casts_that_hit_nobody(self):
        records = [row for when in (5000, 15_000, 25_000) for row in [cast(when, ct=2000), *hits(when + 2000, (1, 2, 3, 4))]]
        ground = self.only(pull(records))
        self.assertEqual((ground.name, ground.centre, ground.when, ground.cue), ("Blast", SOURCE, CUE, SPELL))
        self.assertEqual((ground.yards, ground.degrees, ground.sure), (16.0, 360, 1.0))
        areas = areas_of(pull([cast(9000, ct=2000)]), {SPELL: ground})
        self.assertEqual([(area.start, area.stop) for area in areas], [(11_000, 11_000)])
        self.assertTrue(areas[0].covers((0.0, 15.0), 11_000))
        self.assertFalse(areas[0].covers((0.0, 17.0), 11_000))

    def test_a_cone_takes_the_size_the_core_uses(self):
        ring = {guid: (10 * math.cos(math.radians(36 * guid)), 10 * math.sin(math.radians(36 * guid))) for guid in RAID}
        records = [row for when in (5000, 15_000, 25_000, 35_000) for row in [cast(when), *hits(when, (10, 1, 9))]]
        ground = self.only(pull(records, raid=ring))
        self.assertEqual((ground.centre, ground.degrees), (SOURCE, 104))
        self.assertTrue(areas_of(pull([cast(9000)]), {SPELL: ground})[0].covers((9.0, 0.0), 9000))
        self.assertFalse(areas_of(pull([cast(9000)], facing=math.pi), {SPELL: ground})[0].covers((9.0, 0.0), 9000))

    def test_a_throw_lands_where_its_target_stood(self):
        records = [row for when, target in ((5000, 3), (15_000, 6), (25_000, 9), (33_000, 5))
                   for row in [cast(when, target, THROW), *hits(when + 3000, (target - 1, target, target + 1))]]
        ground = self.only(pull(records))
        self.assertEqual((ground.centre, ground.when, ground.cue, ground.yards), (AIMED, CUE, THROW, 4.0))
        area = areas_of(pull([cast(9000, 4, THROW)]), {SPELL: ground})[0]
        self.assertEqual((area.start, area.covers((16.0, 3.0), 12_000), area.covers((22.0, 0.0), 12_000)),
                         (12_000, True, False))

    def test_a_unit_that_pulses_is_dangerous_for_as_long_as_it_is_there(self):
        records = [row for when in range(6000, 20_000, 1000) for row in hits(when, (4, 5, 6), BOMB)]
        ground = self.only(pull(records, unit=((20.0, 0.0), 5, 20)))
        self.assertEqual((ground.when, ground.by, ground.yards, ground.delay), (UNIT, 2, 4.0, 1000))
        area = areas_of(pull([], unit=((0.0, 30.0), 8, 14)), {SPELL: ground})[0]
        self.assertEqual((area.start, area.stop, area.covers((0.0, 27.0), 10_000)), (9000, 14_000, True))

    def test_what_hits_one_of_many_near_or_most_of_the_raid_has_no_ground(self):
        random = [row for index, when in enumerate(range(3000, 39_000, 3000)) for row in hits(when, (index * 7 % 10 + 1,))]
        self.assertEqual(learn([observe(pull(random))]), [])
        wide = [row for when in range(3000, 39_000, 3000) for row in hits(when, range(1, 9))]
        self.assertEqual(learn([observe(pull(wide))]), [])

    def test_a_ground_learned_at_another_difficulty_counts_for_the_same_ability(self):
        known = grounds.Ground(77, "Blast", "x", 1, "Boss", SOURCE, CUE, 16.0, 360, 77, 0, 0, 0.9, 20, 3)
        self.assertEqual([area.start for area in areas_of(pull([cast(9000)]), {77: known})], [9000])
        other = dataclasses.replace(known, name="Other")
        stranger = dataclasses.replace(known, by=55)
        for ground in (other, stranger):
            self.assertEqual(areas_of(pull([cast(9000)]), {77: ground}), [])

    def test_a_zone_that_only_gives_an_aura_is_no_danger(self):
        records = [{"e": "aura", "t": when, "s": BOMB, "d": guid, "sp": SPELL, "p": 0}
                   for when in range(6000, 20_000, 2000) for guid in (4, 5, 6)]
        self.assertEqual(learn([observe(pull(records, unit=((20.0, 0.0), 5, 20)))]), [])

    def test_a_spell_that_only_ever_takes_one_of_two_in_reach_has_no_ground(self):
        apart = {guid: spot if guid < 3 else (40.0 + guid, 0.0) for guid, spot in RAID.items()}
        alone = {**apart, 1: (60.0, 0.0)}
        self.assertTrue(picks_one([(1, [(4.0, 0, True, 0), (8.0, 0, False, 0)])] * 3 + [(1, [(4.0, 0, True, 0)])] * 9,
                                  8.0, 360.0))
        for raid, victims, known in ((alone, (2,), 1), (apart, (1, 2), 1)):
            records = [row for when in range(3000, 39_000, 3000) for row in hits(when, victims)]
            self.assertEqual(len(learn([observe(pull(records, raid=raid))])), known)

    def test_relearning_drops_what_as_many_hits_no_longer_show(self):
        def ground(spell: int, boss: str, count: int) -> grounds.Ground:
            return grounds.Ground(spell, "Pool", boss, 2, "Puddle", SOURCE, HITS, 4.0, 360, 0, 0, 0, 0.9, count, 3)
        old = {1: ground(1, "x", 20), 2: ground(2, "x", 50), 3: ground(3, "y", 20), 4: ground(4, "x", 90)}
        seen = [{"spells": {spell: {"events": [{"hits": 30}]} for spell in (1, 2, 3, 4)}}]
        new = [ground(4, "x", 30), ground(5, "x", 30)]
        self.assertEqual({spell: one.hits for spell, one in updated(old, new, seen, "x").items()},
                         {2: 50, 3: 20, 4: 90, 5: 30})

    def test_the_file_keeps_every_field(self):
        ground = grounds.Ground(1, "Pool", "x", 2, "Puddle", SOURCE, HITS, 4.0, 360, 0, 0, 0, 0.9, 20, 3, 0.4, 8.0)
        self.assertEqual((ground.reach(0), ground.reach(5000), ground.reach(60_000)), (4.0, 6.0, 8.0))
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "grounds.json"
            write({1: ground}, path)
            self.assertEqual(read(path), {1: ground})


if __name__ == "__main__":
    unittest.main()
