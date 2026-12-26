"""The board: what each boss needs next, kept between windows.

    python -m unittest discover -s tools/raidtest/tests
"""
from __future__ import annotations

import contextlib
import dataclasses
import datetime
import io
import pathlib
import subprocess
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

import board  # noqa: E402
from report import State  # noqa: E402
from test_score import BUILT, damage, pull, raid, tens  # noqa: E402

NOW = datetime.datetime(2026, 12, 25, 18, 0, tzinfo=datetime.timezone.utc)
HOUR = datetime.timedelta(hours=1)


def state_of(pulls, boss: str = "sindragosa", built: datetime.datetime = BUILT) -> State:
    counted: dict[str, list] = {}
    for index, (pool, facts) in enumerate(pulls):
        counted.setdefault(pool, []).append(
            dataclasses.replace(facts, built=built, path=pathlib.Path(f"/logs/{index}.ndjson")))
    return State(boss, "25h", "abc1234", built, 1, pools=list(counted), counted=counted)


class Board(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.folder = pathlib.Path(folder.name) / "board"
        patch = mock.patch.object(board, "folder_of", return_value=pathlib.Path("/src/Sindragosa"))
        patch.start()
        self.addCleanup(patch.stop)

    def record(self, pulls, now: datetime.datetime = NOW, scenario: str = "icc-sindragosa", **state) -> None:
        board.record(state_of(pulls, **state), scenario, "w1.md", self.folder, now)

    def row(self) -> board.Row:
        return board.rows_in(self.folder)[0]

    def shown(self, now: datetime.datetime = NOW, commit: str = "", code: int = 0) -> str:
        out = io.StringIO()
        board.show(self.folder, now, out, lambda command, **_: subprocess.CompletedProcess(command, code, commit, ""))
        return out.getvalue()

    def command(self, *argv: str) -> int:
        with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
            return board.main(["--board", str(self.folder), *argv])

    def test_a_report_files_its_steps_and_the_board_lists_them(self):
        self.record(tens(9, 5, 9))
        self.assertEqual([name for name, _ in self.row().steps], ["fix"])
        text = self.shown(NOW + 3 * HOUR)
        self.assertIn("## A lane can start", text)
        self.assertIn("| sindragosa 25h (icc-sindragosa) | `fix` for 3 h | - | A 9/10, B 5/10, C 9/10", text)

    def test_another_raids_rosters_are_a_gear_test(self):
        for scenario, raid in (("icc-festergut", "iccn"), ("icc-festergut", "icch"), ("totc-beasts", "toc"),
                               ("rs-halion", "rsh"), ("naxx-gluth", "naxx"), ("os-shadron", "os"),
                               ("uld-hodir", "uld"), ("eoe-malygos", "eoe")):
            self.assertTrue(board.on_own_rosters(scenario, raid), scenario)
        for scenario, raid in (("icc-festergut", "uld"), ("icc-festergut", "toc"), ("uld-assembly", "os")):
            self.assertFalse(board.on_own_rosters(scenario, raid), scenario)

    def test_a_step_asked_again_keeps_its_first_time_and_a_newer_build_drops_the_note(self):
        self.record(tens(9, 5, 9))
        self.assertEqual(self.command("note", "sindragosa", "25h", "lane r40 runs"), 0)
        self.record(tens(9, 5, 9), NOW + HOUR)
        self.assertEqual((self.row().note, self.row().since["fix"]), ("lane r40 runs", NOW.isoformat()))
        self.record(tens(9, 4, 9), NOW + 2 * HOUR, built=BUILT + HOUR)
        self.assertEqual((self.row().note, self.row().since["fix"]), ("", NOW.isoformat()))

    def test_a_few_pulls_on_a_newer_build_do_not_hide_an_open_step(self):
        self.record(tens(9, 5, 9))
        self.record(tens(2, 2, 2, pulls=2), NOW + HOUR, built=BUILT + HOUR)
        self.assertEqual([name for name, _ in self.row().steps], ["fix"])
        self.assertIn("6 pulls on a newer build, too few to judge", self.shown())

    def test_a_report_of_an_older_build_or_without_pulls_changes_nothing(self):
        self.record(tens(9, 5, 9))
        self.record(tens(10, 10, 10), built=BUILT - HOUR)
        self.record([], built=BUILT + HOUR)
        self.assertEqual(self.row().clears.split(";")[0], "A 9/10, B 5/10, C 9/10")

    def test_two_scenarios_of_a_boss_are_two_rows(self):
        self.record(tens(9, 5, 9), scenario="uld-yogg")
        self.record(tens(9, 9, 9), scenario="uld-yogg-alone")
        self.assertEqual(len(board.rows_in(self.folder)), 2)
        self.assertEqual(self.command("note", "sindragosa", "25h", "x"), 2)
        self.assertEqual(self.command("note", "sindragosa", "25h", "x", "--scenario", "uld-yogg"), 0)
        self.assertEqual({row.scenario: row.note for row in board.rows_in(self.folder)},
                         {"uld-yogg": "x", "uld-yogg-alone": ""})

    def test_a_long_wait_is_called_out_until_a_note_explains_it(self):
        self.record(tens(9, 5, 9))
        late = NOW + 30 * HOUR
        self.assertNotIn("without a lane or a note", self.shown(NOW + 23 * HOUR))
        self.assertIn("**Over 24 h without a lane or a note: sindragosa 25h (icc-sindragosa).**", self.shown(late))
        self.command("note", "sindragosa", "25h", "after the Lich King")
        self.assertNotIn("without a lane or a note", self.shown(late))
        self.assertIn("after the Lich King", self.shown(late))

    def test_new_code_asks_for_pulls_before_the_next_lane(self):
        self.record(tens(9, 5, 9))
        text = self.shown(commit="1234567 fix(Raid/ICC): Something\n")
        self.assertNotIn("## A lane can start", text)
        self.assertIn("## New code since the judged pulls", text)
        self.assertIn("| `fix` for 0 h | 1234567 fix(Raid/ICC): Something | - |", text)
        self.assertIn("## A lane can start", self.shown(commit="noise", code=128))
        self.record(tens(8, 7, 9), NOW + HOUR, built=BUILT + HOUR)
        self.assertIn("| `pull` for 0 h | 1234567 |", self.shown(NOW + HOUR, commit="1234567"))

    def test_a_boss_short_of_the_bar_comes_before_one_that_should_die_faster(self):
        self.record(tens(10, 10, 10), boss="anub-arak", scenario="")
        self.record(tens(9, 5, 9), NOW + HOUR)
        text = self.shown(NOW + 2 * HOUR)
        self.assertLess(text.index("sindragosa"), text.index("anub-arak"))

    def test_kills_with_more_seconds_to_win_come_first(self):
        slow = raid(*([pull(damage=damage(walking=250)) for _ in range(10)] for _ in range(3)))
        self.record(tens(10, 10, 10), boss="hodir", scenario="")
        self.record(slow, NOW + HOUR)
        self.assertEqual(sorted(row.gain_s for row in board.rows_in(self.folder)), [0, 60])
        text = self.shown(NOW + 2 * HOUR)
        self.assertLess(text.index("sindragosa"), text.index("hodir"))

    def test_what_the_user_closed_stays_closed_until_it_is_opened(self):
        self.record(tens(10, 10, 10))
        self.assertEqual(self.command("close", "sindragosa", "25h", " "), 2)
        self.assertEqual(self.command("close", "sindragosa", "25h", "decision 440"), 0)
        self.record(tens(10, 10, 9), NOW + HOUR, built=BUILT + HOUR)
        text = self.shown()
        self.assertNotIn("## A lane can start", text)
        self.assertIn("Closed by the user: sindragosa 25h (icc-sindragosa) (decision 440).", text)
        self.assertEqual(self.command("open", "sindragosa", "25h"), 0)
        self.assertIn("## A lane can start", self.shown())

    def test_pulls_and_done_have_their_own_lists(self):
        self.record(tens(8, 7, 9))
        quick = raid(*([pull(seconds=190) for _ in range(20)] for _ in range(3)))
        self.record(quick, boss="val-kyr-twins", scenario="")
        text = self.shown()
        self.assertIn("## More pulls\n\n- sindragosa 25h (icc-sindragosa): 10 more a design on this build", text)
        self.assertIn("\nDone: val-kyr-twins 25h.", text)

    def test_an_empty_board_says_so(self):
        self.assertIn("Empty: the next window's reports fill it.", self.shown())


if __name__ == "__main__":
    unittest.main()
