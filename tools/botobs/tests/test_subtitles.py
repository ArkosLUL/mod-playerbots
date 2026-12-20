from __future__ import annotations

import json
import pathlib
import sys
import tempfile
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from raidobs import subtitles  # noqa: E402
from raidobs.subtitles import Chapter, Line  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

HEALER, TANK, HEALER2, CAMERA = 11, 12, 13, 99
BOSS = (1 << 32) | 500
BONE_STORM, FLASH, SPIKE, SMITE = 69076, 48785, 69057, 48123


def load(*records: dict) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / "pull.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


def row(guid: int, hp: int) -> list:
    return [guid, 0.0, 0.0, 0.0, 0.0, hp, 100, 0, 0, 0, 0, 0, 0, 100]


def pull(*extra: dict) -> Trace:
    return load(
        {"v": 19, "e": "hdr", "ts": 1_800_000_000_000, "roster": [
            {"g": HEALER, "n": "Healy", "c": 2, "r": "heal"},
            {"g": TANK, "n": "Tanky", "c": 1, "r": "tank"},
            {"g": HEALER2, "n": "Mendy", "c": 5, "r": "heal"},
            {"g": CAMERA, "n": "Camera", "c": 8, "r": "ranged", "h": 1},
        ]},
        {"e": "unit", "g": BOSS, "en": 36612, "n": "Lord Marrowgar", "b": 1, "mhp": 1000},
        {"e": "spell", "sp": BONE_STORM, "n": "Bone Storm"},
        {"e": "spell", "sp": FLASH, "n": "Flash of Light"},
        {"e": "spell", "sp": SPIKE, "n": "Bone Spike Graveyard"},
        {"e": "spell", "sp": SMITE, "n": "Smite"},
        {"t": -5000, "e": "snap", "u": [row(BOSS, 100), row(HEALER, 100), row(HEALER2, 100)]},
        {"t": 0, "e": "pull", "boss": "lord-marrowgar", "src": "bossstate"},
        {"t": 0, "e": "note", "g": CAMERA, "k": "raid.pov", "txt": f"follow {HEALER}"},
        {"t": 0, "e": "note", "g": TANK, "k": "lm.phase", "txt": "1"},
        {"t": 0, "e": "note", "g": HEALER, "k": "lm.phase", "txt": "1"},
        {"t": 1000, "e": "snap", "u": [row(BOSS, 90), row(HEALER, 80), row(HEALER2, 100)]},
        {"t": 1500, "e": "cast", "s": HEALER, "sp": FLASH, "tgt": TANK, "ct": 1500},
        {"t": 3000, "e": "heal", "s": HEALER, "d": TANK, "sp": FLASH, "a": 9000, "oh": 0, "hp": 90},
        {"t": 3500, "e": "heal", "s": HEALER, "d": HEALER, "sp": FLASH, "a": 9000, "oh": 0, "hp": 90},
        {"t": 4000, "e": "move", "g": HEALER, "k": "point", "x": 1, "y": 2, "z": 3, "by": "avoid storm"},
        {"t": 4200, "e": "move", "g": HEALER, "k": "point", "x": 1, "y": 2, "z": 3, "by": "avoid storm",
         "r": "dup"},
        {"t": 4500, "e": "move", "g": HEALER, "k": "point", "x": 5, "y": 2, "z": 3, "by": "spread",
         "r": "nopath"},
        {"t": 5000, "e": "cast", "s": BOSS, "sp": BONE_STORM, "ct": 3000},
        {"t": 6000, "e": "note", "g": TANK, "k": "lm.phase", "txt": "2"},
        {"t": 6000, "e": "note", "g": HEALER, "k": "lm.phase", "txt": "2"},
        {"t": 7000, "e": "death", "g": HEALER, "killer": BOSS, "blow": [BOSS, 20000],
         "rewind": [[6500, BOSS, 0, 3000], [7000, BOSS, SPIKE, 20000]]},
        {"t": 7000, "e": "snap", "u": [row(BOSS, 70), row(HEALER, 0), row(HEALER2, 60)]},
        {"t": 10000, "e": "note", "g": CAMERA, "k": "raid.pov", "txt": f"follow {HEALER2}"},
        {"t": 10500, "e": "cast", "s": HEALER2, "sp": SMITE, "tgt": BOSS, "ct": 2000},
        {"t": 20000, "e": "end", "out": "wipe"},
        *extra,
    )


class CameraSpans(unittest.TestCase):
    def test_a_handoff_and_overhead_are_both_changes(self):
        trace = pull({"t": 15000, "e": "note", "g": CAMERA, "k": "raid.pov", "txt": "free 1,2,3"},
                     {"t": 16000, "e": "note", "g": CAMERA, "k": "raid.pov", "txt": "none"})
        self.assertEqual(subtitles.camera_spans(trace), [(0, HEALER), (10000, HEALER2), (15000, None)])


class DeathCause(unittest.TestCase):
    def test_the_killing_blow_names_the_spell(self):
        death = pull().of("death")[0]
        self.assertEqual(subtitles.death_cause(pull(), death), "Bone Spike Graveyard")

    def test_a_melee_blow_names_the_killer(self):
        trace = pull()
        death = {"g": HEALER, "killer": BOSS, "blow": [BOSS, 3000], "rewind": [[6500, BOSS, 0, 3000]]}
        self.assertEqual(subtitles.death_cause(trace, death), "melee from Lord Marrowgar")

    def test_an_own_blow_with_no_spell_is_the_environment(self):
        death = {"g": HEALER, "killer": HEALER, "blow": [HEALER, 500], "rewind": []}
        self.assertEqual(subtitles.death_cause(pull(), death), "fall or environment")


class RaidLines(unittest.TestCase):
    def test_a_phase_every_bot_notes_reads_once(self):
        self.assertEqual(subtitles.phase_lines(pull()), [Line(0, "phase 1"), Line(6000, "phase 2")])

    def test_raid_lines_carry_boss_casts_deaths_and_the_handoff(self):
        trace = pull()
        texts = [line.text for line in subtitles.raid_lines(trace, subtitles.camera_spans(trace))]
        self.assertIn("Lord Marrowgar casts Bone Storm (3.0s)", texts)
        self.assertIn("Healy died: Bone Spike Graveyard", texts)
        self.assertIn("camera on Mendy", texts)

    def test_the_camera_never_appears_among_the_deaths(self):
        trace = pull({"t": 8000, "e": "death", "g": CAMERA, "killer": BOSS, "blow": [BOSS, 1], "rewind": []})
        self.assertEqual([d.name for d in subtitles.deaths(trace, -10000)], ["Healy"])


class BotLines(unittest.TestCase):
    def test_casts_heals_and_moves_without_the_repeats(self):
        lines = subtitles.bot_lines(pull(), HEALER, -10000, 10000)
        self.assertEqual([line.text for line in lines], [
            "casts Flash of Light on Tanky",
            "Flash of Light on self",
            "move: avoid storm",
            "move: spread REFUSED (nopath)",
        ])


class Holding(unittest.TestCase):
    def test_a_line_gives_way_to_newer_ones_after_its_minimum(self):
        lines = [Line(0, "a"), Line(100, "b"), Line(200, "c"), Line(5000, "d")]
        self.assertEqual(subtitles.held(lines, 1500, 4000, 2), [
            (0, 1500, "a"), (100, 4100, "b"), (200, 4200, "c"), (5000, 9000, "d"),
        ])


class Cues(unittest.TestCase):
    def test_times_are_video_time_from_the_clip_start(self):
        trace = pull()
        clip_from, clip_to = subtitles.clip_window(trace)
        self.assertEqual((clip_from, clip_to), (-10000, 25000))
        cue_list = subtitles.cues(trace, clip_from, clip_to)
        storm = next(c for c in cue_list if "Bone Storm" in c.text)
        self.assertEqual((storm.start, storm.style), (15000, "Raid"))
        self.assertTrue(storm.text.startswith("Lord Marrowgar 90%  |  phase 1\\N"))

    def test_the_raid_header_carries_the_phase_once(self):
        cue_list = subtitles.cues(pull(), -10000, 25000)
        raid = next(c for c in cue_list if c.style == "Raid" and c.start <= 16500 < c.end)
        self.assertEqual(raid.text.count("phase"), 1)
        self.assertIn("phase 2", raid.text)

    def test_the_bot_header_follows_the_camera_and_shows_death(self):
        trace = pull()
        cue_list = [c for c in subtitles.cues(trace, -10000, 25000) if c.style == "Bot"]
        at = {c.start: c.text for c in cue_list}
        self.assertEqual(at[0], "Healy (heal)")
        self.assertTrue(at[5000].endswith("Healy (heal)  100%"))
        dead = next(c for c in cue_list if c.start <= 17500 < c.end)
        self.assertTrue(dead.text.endswith("Healy (heal)  dead"))
        self.assertTrue(cue_list[-1].text.endswith("Mendy (heal)  60%"))

    def test_the_ass_file_has_both_regions(self):
        text = subtitles.ass(subtitles.cues(pull(), -10000, 25000))
        self.assertIn("Style: Raid,", text)
        self.assertIn("Style: Bot,", text)
        self.assertIn("Dialogue: 0,0:00:15.00,", text)

    def test_ass_time_is_centiseconds(self):
        self.assertEqual(subtitles.ass_time(3_723_456), "1:02:03.45")


class Chapters(unittest.TestCase):
    def test_pull_phase_and_death_chapters_in_video_time(self):
        self.assertEqual(subtitles.chapters(pull(), -10000), [
            Chapter(0, "Pre-pull"),
            Chapter(10000, "0:10 Pull"),
            Chapter(16000, "0:16 phase 2"),
            Chapter(17000, "0:17 Healy died: Bone Spike Graveyard"),
        ])

    def test_ffmetadata_closes_each_chapter_at_the_next(self):
        text = subtitles.ffmetadata([Chapter(0, "a=b"), Chapter(5000, "c")], 9000)
        self.assertIn("START=0\nEND=5000\ntitle=a\\=b\n", text)
        self.assertTrue(text.endswith("START=5000\nEND=9000\ntitle=c\n"))


if __name__ == "__main__":
    unittest.main()
