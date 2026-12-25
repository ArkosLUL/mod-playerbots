from __future__ import annotations

import datetime
import json
import pathlib
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

import retention  # noqa: E402

NOW = datetime.datetime(2026, 12, 25, 12, 0)


class Folder(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = pathlib.Path(folder.name)

    def film(self, boss: str, days: float, diff: str = "25h", view: str = "overhead", mp4: bool = True,
             size: int = 100) -> str:
        date = (NOW - datetime.timedelta(days=days)).strftime("%Y%m%d-%H%M")
        folder = self.root / f"{boss}-{diff}-{date}-{view}"
        folder.mkdir()
        (folder / "pull1.mkv").write_bytes(b"x" * size)
        if mp4:
            (folder / "pull1.mp4").write_bytes(b"x" * size)
        (folder / "index.json").write_text(json.dumps({
            "boss": boss, "diff": diff, "view": view, "date": date,
            "pulls": [{"file": "pull1.mkv", "mp4": "pull1.mp4" if mp4 else ""}]}), encoding="utf-8")
        return folder.name

    def names(self) -> set[str]:
        return {path.name for path in self.root.iterdir()}

    def prune(self, **kwargs) -> list[str]:
        return retention.prune(self.root, NOW, **kwargs)


class PerBoss(Folder):
    def test_a_boss_keeps_its_five_newest(self):
        films = [self.film("sindragosa", hours / 24) for hours in range(8)]
        other = self.film("rotface", 2)
        self.prune()
        self.assertEqual(self.names(), {*films[:5], other})

    def test_the_newest_two_of_each_view_take_their_places_first(self):
        above = [self.film("the-lich-king", hours / 24) for hours in range(6)]
        ranged = [self.film("the-lich-king", 1 + hours / 24, view="ranged") for hours in range(3)]
        normal = self.film("the-lich-king", 2, diff="25n")
        self.prune()
        self.assertEqual(self.names(), {*above[:2], *ranged[:2], normal})

    def test_with_more_views_than_places_the_newest_of_each_goes_before_any_second(self):
        views = ("overhead", "tank", "heal", "ranged")
        first = [self.film("sartharion", hours / 24, view=view) for hours, view in enumerate(views)]
        second = [self.film("sartharion", 1 + hours / 24, view=view) for hours, view in enumerate(views)]
        self.prune()
        self.assertEqual(self.names(), {*first, second[0]})

    def test_a_marked_one_stays_and_takes_no_place(self):
        marked = [self.film("sindragosa", 2 + hours / 24) for hours in range(5)]
        for name in marked:
            (self.root / name / retention.KEEP).touch()
        fresh = self.film("sindragosa", 0)
        self.prune()
        self.assertEqual(self.names(), {*marked, fresh})


class Mkvs(Folder):
    def left(self, name: str) -> set[str]:
        return {path.name for path in (self.root / name).iterdir()} - {"index.json", retention.KEEP}

    def test_an_mkv_goes_after_three_days_and_the_mp4_stays(self):
        old, fresh = self.film("rotface", 3.1), self.film("rotface", 2.9)
        self.prune()
        self.assertEqual(self.left(old), {"pull1.mp4"})
        self.assertEqual(self.left(fresh), {"pull1.mkv", "pull1.mp4"})

    def test_the_only_video_of_a_pull_stays(self):
        old = self.film("rotface", 9, mp4=False)
        self.prune()
        self.assertEqual(self.left(old), {"pull1.mkv"})

    def test_a_marked_recording_keeps_its_mkv(self):
        old = self.film("rotface", 9)
        (self.root / old / retention.KEEP).touch()
        self.prune()
        self.assertEqual(self.left(old), {"pull1.mkv", "pull1.mp4"})


class Limit(Folder):
    def test_over_the_limit_the_oldest_go_but_never_the_newest_two(self):
        films = [self.film("rotface", hours / 24, size=10_000) for hours in range(4)]
        lone = self.film("malygos", 2, size=10_000)
        with mock.patch.object(retention, "MAX_BYTES", 85_000):
            self.prune()
        self.assertEqual(self.names(), {*films[:3], lone})

    def test_what_may_not_go_is_reported(self):
        lone = self.film("malygos", 2, size=10_000)
        with mock.patch.object(retention, "MAX_BYTES", 5_000):
            lines = self.prune()
        self.assertEqual(self.names(), {lone})
        self.assertIn("over the", lines[-1])

    def test_the_mkvs_that_go_count_before_any_recording_does(self):
        films = [self.film("rotface", 4 + hours / 24, size=10_000) for hours in range(3)]
        with mock.patch.object(retention, "MAX_BYTES", 35_000):
            self.prune()
        self.assertEqual(self.names(), set(films))


class Careful(Folder):
    def test_a_dry_run_deletes_nothing(self):
        films = {self.film("sindragosa", 4 + hours / 24) for hours in range(7)}
        lines = self.prune(dry=True)
        self.assertEqual(self.names(), films)
        self.assertEqual(sum(line.startswith("would delete") for line in lines), 2 + 5)
        self.assertTrue(all((self.root / name / "pull1.mkv").exists() for name in films))

    def test_anything_that_is_no_finished_recording_is_left_alone(self):
        (self.root / "_live").mkdir()
        running = self.root / "sindragosa-25h-20261201-1200-overhead"
        running.mkdir()
        (running / "raw.mkv").write_bytes(b"x")
        (self.root / "holiday.mp4").write_bytes(b"x")
        with mock.patch.object(retention, "MAX_BYTES", 0):
            self.assertEqual(self.prune(), [])
        self.assertEqual(self.names(), {"_live", running.name, "holiday.mp4"})

    def test_one_that_is_playing_stays_whole(self):
        films = [self.film("sindragosa", hours / 24) for hours in range(6)]
        with mock.patch.object(pathlib.Path, "rename", side_effect=PermissionError(13, "in use")):
            lines = self.prune()
        self.assertEqual(self.names(), set(films))
        self.assertEqual(lines, [f"kept {films[5]} for now: in use"])


if __name__ == "__main__":
    unittest.main()
