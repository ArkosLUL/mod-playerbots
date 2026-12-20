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


class Labels(unittest.TestCase):
    def test_a_bot_reads_as_its_spec(self):
        self.assertEqual(overhead.spec_label(pull(), PRIEST), "Holy")

    def test_a_feral_druid_reads_as_bear_or_cat_by_role(self):
        trace = pull()
        self.assertEqual((overhead.spec_label(trace, BEAR), overhead.spec_label(trace, DRUID)), ("Bear", "Cat"))

    def test_a_bot_joining_after_the_header_reads_as_its_spec_too(self):
        self.assertEqual(overhead.spec_label(pull(), WARRIOR), "Prot")

    def test_a_trace_without_specs_falls_back_to_the_role(self):
        self.assertEqual(overhead.spec_label(pull(), PALADIN), "melee")

    def test_bots_standing_together_share_one_label_by_role(self):
        words = overhead.word_list(pull(), [DRUID, PRIEST, BEAR], frozenset())
        self.assertLess(words.index("Bear"), words.index("Holy"))
        self.assertLess(words.index("Holy"), words.index("Cat"))

    def test_the_same_spec_twice_is_counted(self):
        trace = pull()
        trace.specs[PALADIN], trace.classes[PALADIN], trace.roles[PALADIN] = 1, 5, "heal"
        self.assertIn("2 Holy", overhead.word_list(trace, [PRIEST, PALADIN], frozenset()))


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

    def test_a_closer_point_spreads_further_from_the_middle(self):
        low, high = ABOVE.project(0, -10, 0), ABOVE.project(0, -10, 20)
        self.assertGreater(high[0], low[0])

    def test_nothing_outside_the_frame_or_above_the_camera_is_placed(self):
        self.assertIsNone(ABOVE.project(500, 0, 0))
        self.assertIsNone(ABOVE.project(0, 0, 80))


class Layout(unittest.TestCase):
    def test_groups_whose_labels_would_overlap_share_one(self):
        found = overhead.layout(pull(), {PRIEST: (600, 400), BEAR: (640, 400)}, frozenset())
        self.assertEqual([sorted(group) for group in found], [[PRIEST, BEAR]])

    def test_groups_with_room_for_their_labels_keep_their_own(self):
        found = overhead.layout(pull(), {PRIEST: (600, 300), BEAR: (640, 500)}, frozenset())
        self.assertEqual(len(found), 2)

    def test_close_bots_group_and_a_distant_one_stands_alone(self):
        spots = {1: (100, 100), 2: (110, 100), 3: (128, 100), 4: (400, 400)}
        self.assertEqual(sorted(sorted(group) for group in overhead.groups(spots)), [[1, 2, 3], [4]])

    def test_a_label_too_wide_for_its_side_slides_back_into_the_frame(self):
        (x, _), left = overhead.label_spot((overhead.VIDEO_WIDTH - 300, 400), 600.0)
        self.assertTrue(left)
        self.assertGreaterEqual(x - 600, 0)


class Cues(unittest.TestCase):
    def test_a_bot_that_stands_still_is_one_dot(self):
        trace = pull(*({"t": t, "e": "snap", "u": [row(PRIEST, 0, 0), row(BEAR, 10, 0)]} for t in (0, 300, 600)))
        cues = overhead.cues(trace, ABOVE, -10000, 25000)
        white = overhead.ass_colour("FFFFFF")
        dots = [c for c in cues if c.text.endswith(overhead.DOT) and white in c.text]
        self.assertEqual([(c.start, c.end) for c in dots], [(10000, 35000)])

    def test_a_moving_bot_glides_between_snapshots(self):
        trace = pull({"t": 0, "e": "snap", "u": [row(PRIEST, 0, 0)]},
                     {"t": 300, "e": "snap", "u": [row(PRIEST, 5, 0)]})
        cues = overhead.cues(trace, ABOVE, -10000, 25000)
        self.assertTrue(any("\\move(" in c.text and c.start == 10000 for c in cues))

    def test_the_camera_and_the_boss_get_no_mark(self):
        trace = pull({"t": 0, "e": "snap", "u": [row(PRIEST, 0, 0), row(BOSS, 5, 0), row(CAMERA, -5, 0)]})
        text = "".join(c.text for c in overhead.cues(trace, ABOVE, -10000, 25000))
        self.assertIn("Holy", text)
        self.assertNotIn("Frost", text)
        self.assertNotIn("Marrowgar", text)

    def test_a_dead_bot_turns_grey(self):
        trace = pull({"t": 0, "e": "snap", "u": [row(PRIEST, 0, 0, 0), row(BEAR, 10, 0)]})
        grey = overhead.ass_colour(overhead.DEAD_COLOUR)
        self.assertTrue(any(grey in c.text and "Holy" in c.text for c in overhead.cues(trace, ABOVE, -10000, 25000)))

    def test_a_bot_out_of_the_picture_gets_no_mark(self):
        trace = pull({"t": 0, "e": "snap", "u": [row(PRIEST, 500, 0)]})
        self.assertEqual(overhead.cues(trace, ABOVE, -10000, 25000), [])


if __name__ == "__main__":
    unittest.main()
