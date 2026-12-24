from __future__ import annotations

import json
import math
import pathlib
import sys
import tempfile
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from raidobs import overhead  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

PRIEST, DRUID, BEAR, PALADIN, WARRIOR, CAMERA = 11, 12, 13, 14, 15, 99
BOSS = (1 << 32) | 500
MIDDLE = (overhead.VIDEO_WIDTH / 2, overhead.VIDEO_HEIGHT / 2)
ABOVE = overhead.Camera(0.0, 0.0, 40.0, 0.0, 15.0, math.radians(88.4))


def load(*records: dict) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / "pull.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


def row(guid: int, x: float, y: float, hp: int = 100) -> list:
    return [guid, x, y, 0.0, 0.0, hp, 100, 0, 0, 0, 0, 0, 0, 100]


def pull(*snaps: dict) -> Trace:
    return load(
        {"v": 20, "e": "hdr", "ts": 1_800_000_000_000, "roster": [
            {"g": PRIEST, "n": "Holly", "c": 5, "s": 1, "r": "heal"},
            {"g": DRUID, "n": "Kitty", "c": 11, "s": 1, "r": "melee"},
            {"g": BEAR, "n": "Bruin", "c": 11, "s": 1, "r": "tank"},
            {"g": CAMERA, "n": "Camera", "c": 8, "s": 2, "r": "ranged", "h": 1},
        ]},
        {"e": "unit", "g": PALADIN, "n": "Lately", "c": 2, "r": "melee"},
        {"e": "unit", "g": WARRIOR, "n": "Latest", "c": 1, "s": 2, "r": "tank"},
        {"e": "unit", "g": BOSS, "en": 36612, "n": "Lord Marrowgar", "b": 1, "mhp": 1000},
        {"t": 0, "e": "pull", "boss": "lord-marrowgar", "src": "bossstate"},
        *snaps,
        {"t": 20000, "e": "end", "out": "kill"},
    )


def snap(t: int, *rows: list) -> dict:
    return {"t": t, "e": "snap", "u": list(rows)}


def drawn(trace: Trace, camera: overhead.Camera = ABOVE) -> tuple[list[overhead.Mark], list[str]]:
    found = overhead.samples(trace, camera, set(overhead.bots(trace)), -10000, 25000)
    marks = overhead.marks(trace, found)
    return marks, overhead.schedule(found, marks, -10000, 25000).splitlines()


class Icons(unittest.TestCase):
    def test_a_bot_wears_its_spec(self):
        self.assertEqual(overhead.spec_icon(pull(), PRIEST), "Spell_Holy_GuardianSpirit")

    def test_a_feral_druid_is_a_bear_or_a_cat_by_role(self):
        trace = pull()
        self.assertEqual((overhead.spec_icon(trace, BEAR), overhead.spec_icon(trace, DRUID)),
                         ("Ability_Racial_BearForm", "Ability_Druid_CatForm"))

    def test_a_bot_joining_after_the_header_wears_its_spec_too(self):
        self.assertEqual(overhead.spec_icon(pull(), WARRIOR), "INV_Shield_06")

    def test_a_bot_without_a_spec_has_no_icon(self):
        self.assertIsNone(overhead.spec_icon(pull(), PALADIN))

    def test_no_two_specs_share_an_icon(self):
        icons = [icon for tabs in overhead.SPEC_ICONS.values() for icon in tabs] + [overhead.CAT_ICON]
        self.assertEqual(len(icons), 31)
        self.assertEqual(len(set(icons)), 31)

    def test_every_class_with_icons_has_a_colour(self):
        self.assertEqual(set(overhead.SPEC_ICONS), set(overhead.CLASS_COLOURS))


class Projection(unittest.TestCase):
    def test_the_spot_under_a_straight_down_camera_is_the_frame_middle(self):
        camera = overhead.Camera(5.0, 7.0, 50.0, 1.0, 15.0, math.pi / 2)
        self.assertEqual(camera.project(5.0, 7.0, 0.0), (round(MIDDLE[0]), round(MIDDLE[1])))

    def test_north_is_up_and_west_is_left_when_the_camera_faces_north(self):
        north, west = ABOVE.project(10, 0, 0), ABOVE.project(0, 10, 0)
        self.assertLess(north[1], MIDDLE[1])
        self.assertLess(west[0], MIDDLE[0])

    def test_a_camera_facing_south_turns_the_picture_around(self):
        camera = overhead.Camera(0.0, 0.0, 40.0, math.pi, 15.0, math.radians(88.4))
        north, west = camera.project(10, 0, 0), camera.project(0, 10, 0)
        self.assertGreater(north[1], MIDDLE[1])
        self.assertGreater(west[0], MIDDLE[0])

    def test_the_saved_view_turns_the_camera_on_top_of_its_facing(self):
        turned = overhead.Camera(0.0, 0.0, 40.0, 0.3, 15.0, math.radians(88.4), yaw=-0.3)
        self.assertEqual(turned.project(10, 5, 0), ABOVE.project(10, 5, 0))

    def test_a_closer_point_spreads_further_from_the_middle(self):
        low, high = ABOVE.project(0, -10, 0), ABOVE.project(0, -10, 20)
        self.assertGreater(high[0], low[0])

    def test_nothing_outside_the_frame_or_above_the_camera_is_placed(self):
        self.assertIsNone(ABOVE.project(500, 0, 0))
        self.assertIsNone(ABOVE.project(0, 0, 80))


class Marks(unittest.TestCase):
    def test_the_camera_and_the_boss_get_no_mark(self):
        marks, _ = drawn(pull(snap(0, row(PRIEST, 0, 0), row(BOSS, 5, 0), row(CAMERA, -5, 0))))
        self.assertEqual([mark.guid for mark in marks], [PRIEST])

    def test_tanks_are_drawn_over_healers_over_melee_and_the_dead_below_all(self):
        marks, _ = drawn(pull(snap(0, row(BEAR, 0, 0), row(PRIEST, 0, 0), row(DRUID, 0, 0)),
                              snap(300, row(BEAR, 0, 0, 0))))
        self.assertEqual([(mark.guid, mark.dead) for mark in marks],
                         [(BEAR, True), (DRUID, False), (PRIEST, False), (BEAR, False)])

    def test_a_bot_that_never_dies_has_no_dead_mark(self):
        marks, _ = drawn(pull(snap(0, row(PRIEST, 0, 0))))
        self.assertEqual([mark.dead for mark in marks], [False])


class Schedule(unittest.TestCase):
    def test_a_bot_that_stands_still_is_placed_once_centred_on_its_spot(self):
        _, lines = drawn(pull(*(snap(t, row(PRIEST, 10, 0)) for t in (0, 300, 600))))
        x, y = (value - overhead.MARK_PX // 2 for value in ABOVE.project(10, 0, overhead.BODY_LIFT_YD))
        self.assertEqual(lines, [f"10.000-10.300 [enter] overlay@bot{PRIEST} x {x}, "
                                 f"[enter] overlay@bot{PRIEST} y {y};"])

    def test_a_moving_bot_reaches_its_next_spot_when_the_next_snapshot_starts(self):
        _, lines = drawn(pull(snap(0, row(PRIEST, 0, 0)), snap(300, row(PRIEST, 0, -5))))
        here, there = ABOVE.project(0, 0, overhead.BODY_LIFT_YD), ABOVE.project(0, -5, overhead.BODY_LIFT_YD)
        move = lines[0].split(f"overlay@bot{PRIEST} x ")[1].split(",")[0]
        value = eval(move, {"t": 10.3})
        self.assertAlmostEqual(value, there[0] - overhead.MARK_PX // 2, places=1)
        self.assertGreater(there[0], here[0])
        self.assertTrue(lines[1].startswith("10.300-35.000 "))
        self.assertIn(f"x {there[0] - overhead.MARK_PX // 2}", lines[1])

    def test_dying_hides_the_living_mark_and_shows_the_dead_one(self):
        _, lines = drawn(pull(snap(0, row(PRIEST, 0, 0)), snap(300, row(PRIEST, 0, 0, 0))))
        self.assertNotIn("dead", lines[0])
        self.assertIn(f"overlay@bot{PRIEST} x -99", lines[1])
        self.assertRegex(lines[1], rf"overlay@dead{PRIEST} x \d+")

    def test_a_bot_leaving_the_picture_is_hidden(self):
        _, lines = drawn(pull(snap(0, row(PRIEST, 0, 0)), snap(300, row(PRIEST, 500, 0))))
        self.assertIn(f"overlay@bot{PRIEST} x -99", lines[1])

    def test_a_bot_never_in_the_picture_gets_no_mark(self):
        self.assertEqual(drawn(pull(snap(0, row(PRIEST, 500, 0)))), ([], []))


if __name__ == "__main__":
    unittest.main()
