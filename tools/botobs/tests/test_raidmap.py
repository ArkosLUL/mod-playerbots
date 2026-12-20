from __future__ import annotations

import json
import math
import pathlib
import sys
import tempfile
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from raidobs import raidmap  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

PRIEST, DRUID, BEAR, PALADIN, WARRIOR, CAMERA = 11, 12, 13, 14, 15, 99
BOSS = (1 << 32) | 500


def load(*records: dict) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / "pull.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


MIDDLE = (raidmap.PANEL_LEFT + raidmap.PANEL / 2, raidmap.PANEL_TOP + raidmap.PANEL / 2)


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
        self.assertEqual(raidmap.spec_label(pull(), PRIEST), "Holy")

    def test_a_feral_druid_reads_as_bear_or_cat_by_role(self):
        trace = pull()
        self.assertEqual((raidmap.spec_label(trace, BEAR), raidmap.spec_label(trace, DRUID)), ("Bear", "Cat"))

    def test_a_bot_joining_after_the_header_reads_as_its_spec_too(self):
        self.assertEqual(raidmap.spec_label(pull(), WARRIOR), "Prot")

    def test_a_trace_without_specs_falls_back_to_the_role(self):
        self.assertEqual(raidmap.spec_label(pull(), PALADIN), "melee")

    def test_bots_standing_together_share_one_label_by_role(self):
        trace = pull()
        words = raidmap.word_list(trace, [DRUID, PRIEST, BEAR], set())
        self.assertLess(words.index("Bear"), words.index("Holy"))
        self.assertLess(words.index("Holy"), words.index("Cat"))

    def test_the_boss_leads_the_label_it_shares_with_its_tank(self):
        words = raidmap.word_list(pull(), [BEAR, BOSS], set(), frozenset({BOSS}))
        self.assertLess(words.index("Lord Marrowgar"), words.index("Bear"))

    def test_the_same_spec_twice_is_counted(self):
        trace = pull()
        trace.specs[PALADIN], trace.classes[PALADIN], trace.roles[PALADIN] = 1, 5, "heal"
        self.assertIn("2 Holy", raidmap.word_list(trace, [PRIEST, PALADIN], set()))


class Placing(unittest.TestCase):
    def test_north_is_up_and_west_is_left_when_the_boss_faced_north(self):
        frame = raidmap.Frame(0.0, 0.0, 0.0, 1.0)
        north, west = frame.place(10, 0), frame.place(0, 10)
        self.assertLess(north[1], MIDDLE[1])
        self.assertLess(west[0], MIDDLE[0])

    def test_a_boss_facing_south_turns_the_map_around(self):
        frame = raidmap.Frame(math.pi, 0.0, 0.0, 1.0)
        north, west = frame.place(10, 0), frame.place(0, 10)
        self.assertGreater(north[1], MIDDLE[1])
        self.assertGreater(west[0], MIDDLE[0])

    def test_a_bot_far_out_stays_on_the_panel_edge(self):
        x, y = raidmap.Frame(0.0, 0.0, 0.0, 1.0).place(5000, 0)
        self.assertGreaterEqual(y, raidmap.PANEL_TOP)

    def test_close_bots_group_and_a_distant_one_stands_alone(self):
        spots = {1: (100, 100), 2: (110, 100), 3: (128, 100), 4: (400, 400)}
        self.assertEqual(sorted(sorted(group) for group in raidmap.groups(spots)), [[1, 2, 3], [4]])

    def test_groups_whose_labels_would_overlap_share_one(self):
        x = raidmap.PANEL_LEFT + 100
        found = raidmap.layout(pull(), {PRIEST: (x, 400), BEAR: (x + 40, 400)}, set(), frozenset())
        self.assertEqual([sorted(group) for group in found], [[PRIEST, BEAR]])

    def test_a_label_too_wide_for_its_side_slides_back_inside_the_panel(self):
        (x, _), left = raidmap.label_spot((raidmap.PANEL_LEFT + 250, 400), 400.0)
        self.assertFalse(left)
        self.assertLessEqual(x + 400, raidmap.PANEL_LEFT + raidmap.PANEL)

    def test_groups_with_room_for_their_labels_keep_their_own(self):
        x = raidmap.PANEL_LEFT + 100
        found = raidmap.layout(pull(), {PRIEST: (x, 300), BEAR: (x + 40, 500)}, set(), frozenset())
        self.assertEqual(len(found), 2)


class Cues(unittest.TestCase):
    def test_a_bot_that_stands_still_is_one_cue(self):
        trace = pull(*({"t": t, "e": "snap", "u": [row(PRIEST, 0, 0), row(BEAR, 30, 0), row(BOSS, 32, 0)]}
                       for t in (0, 300, 600, 900)))
        cues = raidmap.cues(trace, -10000, 25000)
        dots = [c for c in cues if c.text.endswith(raidmap.DOT) and raidmap.ass_colour("FFFFFF") in c.text]
        self.assertEqual(len(dots), 1)
        self.assertEqual((dots[0].start, dots[0].end), (10000, 35000))

    def test_a_moving_bot_glides_between_snapshots(self):
        trace = pull({"t": 0, "e": "snap", "u": [row(PRIEST, 0, 0), row(BEAR, 30, 0)]},
                     {"t": 300, "e": "snap", "u": [row(PRIEST, 10, 0), row(BEAR, 30, 0)]})
        cues = raidmap.cues(trace, -10000, 25000)
        self.assertTrue(any("\\move(" in c.text and c.start == 10000 for c in cues))

    def test_the_boss_and_the_camera(self):
        trace = pull({"t": 0, "e": "snap", "u": [row(PRIEST, 0, 0), row(BOSS, 20, 0), row(CAMERA, 0, 5)]},
                     {"t": 300, "e": "snap", "u": [row(PRIEST, 0, 0), row(BOSS, 20, 0, 90), row(CAMERA, 0, 5)]})
        text = "".join(c.text for c in raidmap.cues(trace, -10000, 25000))
        self.assertIn("Lord Marrowgar", text)
        self.assertIn(raidmap.BOSS_MARK, text)
        self.assertNotIn("Arcane", text)
        self.assertNotIn("Frost", text)

    def test_a_dead_bot_turns_grey(self):
        trace = pull({"t": 0, "e": "snap", "u": [row(PRIEST, 0, 0, 0), row(BEAR, 30, 0)]})
        cues = raidmap.cues(trace, -10000, 25000)
        grey = raidmap.ass_colour(raidmap.DEAD_COLOUR)
        self.assertTrue(any(grey in c.text and "Holy" in c.text for c in cues))

    def test_no_snapshots_draw_no_map(self):
        self.assertEqual(raidmap.cues(pull(), -10000, 25000), [])


if __name__ == "__main__":
    unittest.main()
