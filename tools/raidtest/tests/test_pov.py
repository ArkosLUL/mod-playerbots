from __future__ import annotations

import argparse
import contextlib
import io
import json
import pathlib
import subprocess
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

import pov  # noqa: E402
import soap  # noqa: E402


class WatchCommand(unittest.TestCase):
    def test_a_role_view_is_a_seat(self):
        self.assertEqual(pov.watch_command("tr-1", "Cam", "heal"), ".dc test watch tr-1 camera=Cam seat=heal")

    def test_a_bot_view_names_the_bot(self):
        self.assertEqual(pov.watch_command("tr-1", "Cam", "bot:Icnrac"),
                         ".dc test watch tr-1 camera=Cam seat=Icnrac")

    def test_overhead_carries_its_point_and_height(self):
        self.assertEqual(pov.watch_command("tr-1", "Cam", "overhead", (-390.0, 2215.5, 42.0), 35.0),
                         ".dc test watch tr-1 camera=Cam overhead at=-390.00,2215.50,42.00 height=35")

    def test_overhead_without_a_point_leaves_it_to_the_server(self):
        self.assertEqual(pov.watch_command("tr-1", "Cam", "overhead"), ".dc test watch tr-1 camera=Cam overhead")

    def test_views(self):
        self.assertEqual(pov.views_arg("heal, overhead,bot:Ab"), ["heal", "overhead", "bot:Ab"])
        for bad in ("healer", "bot:", ""):
            with self.subTest(bad=bad), self.assertRaises(argparse.ArgumentTypeError):
                pov.views_arg(bad)

    def test_a_typed_point_needs_no_anchor(self):
        self.assertEqual(pov.overhead_point("lord-marrowgar", "1,2.5,-3", 20.0), ((1.0, 2.5, -3.0), 20.0))

    def test_the_recorder_always_names_the_height_it_draws_the_marks_for(self):
        self.assertEqual(pov.overhead_point("lord-marrowgar", None, None), (None, pov.OVERHEAD_HEIGHT))

    def test_a_boss_with_a_checked_frame_brings_its_point_and_height(self):
        self.assertEqual(pov.overhead_point("sartharion", None, None), ((3249.0, 528.5, 59.0, 0.0), 55.0))

    def test_a_typed_point_and_height_win_over_the_checked_frame(self):
        self.assertEqual(pov.overhead_point("sartharion", "1,2,3", 30.0), ((1.0, 2.0, 3.0), 30.0))

    def test_every_checked_frame_names_a_facing_and_a_height(self):
        for boss in pov.OVERHEAD:
            with self.subTest(boss=boss):
                point, height = pov.overhead_point(boss, None, None)
                self.assertEqual(len(point), 4)
                self.assertGreater(height, 0)


class OverheadCamera(unittest.TestCase):
    def trace(self) -> pov.Trace:
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "pull.ndjson"
            records = [{"v": 20, "e": "hdr", "ts": 1, "map": 631, "roster": []},
                       {"e": "unit", "g": (1 << 32) | 5, "en": 36612, "n": "Lord Marrowgar", "b": 1, "mhp": 100},
                       {"t": 0, "e": "pull", "boss": "lord-marrowgar", "src": "bossstate"},
                       {"t": 300, "e": "snap", "u": [[(1 << 32) | 5, 0, 0, 0, 0, 90, 0, 0, 0, 0, 0, 0, 0, 0]]},
                       {"t": 600, "e": "end", "out": "kill"}]
            path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
            return pov.Trace(path)

    def test_it_hangs_above_the_boss_spawn_facing_its_way(self):
        asked = []

        def query(sql):
            asked.append(sql)
            return [["-401.37", "2211.14", "42.08", "0.5"]]

        camera = pov.overhead_camera(self.trace(), None, 40.0, (15.0, 88.4), query)
        self.assertEqual((camera.x, camera.y, round(camera.z, 2), camera.o, camera.distance),
                         (-401.37, 2211.14, 82.08, 0.5, 15.0))
        self.assertAlmostEqual(camera.pitch, 1.5428, places=3)
        self.assertIn("id = 36612 AND map = 631", asked[0])

    def test_a_given_point_wins_over_the_spawn(self):
        camera = pov.overhead_camera(self.trace(), (1.0, 2.0, 3.0), 10.0, (15.0, 90.0), lambda sql: [])
        self.assertEqual((camera.x, camera.y, camera.z, camera.o), (1.0, 2.0, 13.0, 0.0))

    def test_no_saved_view_or_spawn_means_no_marks(self):
        self.assertIsNone(pov.overhead_camera(self.trace(), (1.0, 2.0, 3.0), 10.0, None))
        self.assertIsNone(pov.overhead_camera(self.trace(), None, 10.0, (15.0, 88.4), lambda sql: []))


class ServerBusy(unittest.TestCase):
    def owner(self, text: str | None) -> str:
        with tempfile.TemporaryDirectory() as folder:
            locks = pathlib.Path(folder)
            if text is not None:
                (locks / "server").mkdir()
                if text:
                    (locks / "server" / "owner").write_text(text + "\n", encoding="utf-8")
            return pov.server_busy(locks)

    def test_no_lock_is_free(self):
        self.assertEqual(self.owner(None), "")

    def test_a_running_window_doesnt_block_a_recording(self):
        self.assertEqual(self.owner("raid polish loop orchestrator: w197"), "")

    def test_a_rebuild_or_restart_blocks_it(self):
        for text in ("raid polish loop orchestrator: rebuild for w197", "raid polish loop orchestrator: restart for w1"):
            with self.subTest(text=text):
                self.assertEqual(self.owner(text), text)

    def test_a_lock_still_being_taken_blocks_it(self):
        self.assertTrue(self.owner(""))


class Parallel(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = pathlib.Path(folder.name)

    def args(self, camera: str, pool: str) -> argparse.Namespace:
        return argparse.Namespace(camera=camera, pool=pool, locks=self.root, boss="malygos", views=["overhead"])

    def start(self, camera: str, pool: str, problems: tuple[str, ...] = ("stop here",)) -> tuple[int, int]:
        with mock.patch.object(pov.soap, "Client"), \
                mock.patch.object(pov, "preflight", return_value=list(problems)) as preflight, \
                contextlib.redirect_stderr(io.StringIO()):
            return pov.record(self.args(camera, pool)), preflight.call_count

    def test_another_camera_on_another_pool_may_record(self):
        for lock in pov.recording_locks(self.args("Raidrecorder", "icch31")):
            lock.acquire()
        self.assertEqual(self.start("raidcamera", "eoe31"), (2, 1))

    def test_a_busy_camera_or_pool_is_refused_before_it_is_touched(self):
        for lock in pov.recording_locks(self.args("Raidrecorder", "icch31")):
            lock.acquire()
        for camera, pool in (("raidrecorder", "eoe31"), ("raidcamera", "icch31")):
            with self.subTest(camera=camera, pool=pool):
                self.assertEqual(self.start(camera, pool), (2, 0))
        self.assertEqual(sorted(p.name for p in self.root.iterdir()), ["recording-icch31", "recording-raidrecorder"])

    def test_a_refused_recording_leaves_no_lock(self):
        self.start("raidcamera", "eoe31")
        self.assertEqual(list(self.root.iterdir()), [])

    def test_two_of_the_same_in_one_minute_get_their_own_folder(self):
        self.assertEqual([pov.new_folder(self.root, "malygos").name for _ in range(3)],
                         ["malygos", "malygos-2", "malygos-3"])


class ClipSeek(unittest.TestCase):
    raw = pov.Raw(pathlib.Path("raw.mkv"), t0_us=1_000_000_000_000_000, start_s=0.25, length_s=600.0)

    def test_the_seek_maps_container_time_to_the_file(self):
        pull_ts = 1_000_000_120_000 + 3000
        seek, length, clip_from = pov.clip_seek(self.raw, pull_ts, 3000, -10000, 65000)
        self.assertAlmostEqual(seek, 120 - 10 - 0.25)
        self.assertEqual((length, clip_from), (75.0, -10000))

    def test_a_capture_that_began_late_moves_the_clip_start(self):
        pull_ts = 1_000_000_005_000
        seek, length, clip_from = pov.clip_seek(self.raw, pull_ts, 0, -10000, 20000)
        self.assertEqual(seek, 0.0)
        self.assertEqual(clip_from, -4750)
        self.assertAlmostEqual(length, 24.75)


class ContainerOffset(unittest.TestCase):
    def test_the_tightest_round_trip_wins(self):
        times = iter([100.0, 100.5, 200.0, 200.01])
        replies = iter(["101000", "203005"])

        def run(*_, **__):
            return subprocess.CompletedProcess([], 0, next(replies) + "\n", "")

        self.assertEqual(pov.container_offset_ms(run, lambda: next(times), samples=2), 3000)


class PlaceCamera(unittest.TestCase):
    def test_it_retries_until_the_run_is_watchable(self):
        replies = iter(["", "That run's tank isn't in the world yet", "", "Watching tr-1 (icc-marrowgar)"])
        sleeps, sent = [], []
        reply = pov.place_camera(lambda command: sent.append(command) or next(replies), "Cam", "cmd", lambda: 0.0,
                                 sleeps.append)
        self.assertTrue(reply.startswith("Watching"))
        self.assertEqual(sleeps, [pov.WATCH_EVERY_S])
        self.assertEqual(sent, [".revive Cam", "cmd"] * 2)

    def test_a_missing_camera_stops_at_once(self):
        with self.assertRaises(pov.PovError):
            pov.place_camera(lambda _: "No camera character named 'Cam' is online.", "Cam", "cmd", lambda: 0.0,
                             lambda _: None)

    def test_soap_down_is_retried_until_the_window_closes(self):
        clock = iter([0.0, 700.0])

        def call(_):
            raise soap.SoapUnavailable("refused")

        with self.assertRaises(pov.PovError):
            pov.place_camera(call, "Cam", "cmd", lambda: next(clock), lambda _: None)


class CaptureCommand(unittest.TestCase):
    def test_frames_carry_the_host_clock_from_t0(self):
        capture = pov.Capture(pathlib.Path("ffmpeg.exe"), 4242, pathlib.Path("raw.mkv"), pathlib.Path("_live"))
        command = capture.command(1234)
        graph = command[command.index("-filter_complex") + 1]
        self.assertIn("gfxcapture=hwnd=4242:", graph)
        self.assertIn("setpts='(RTCTIME-1234)/(TB*1000000)'", graph)
        self.assertEqual(command[-1], str(pathlib.Path("_live") / "index.m3u8"))


class BurnCommand(unittest.TestCase):
    def test_the_cut_from_the_capture_paints_the_text_and_keeps_the_chapters(self):
        command = pov.burn_command(pathlib.Path("ffmpeg.exe"), "pull1", "raw.mkv", "pull1.mp4", 12.5, 200.0)
        self.assertLess(command.index("-ss"), command.index("raw.mkv"))
        self.assertEqual(command[command.index("-ss") + 1], "12.500")
        self.assertEqual(command[command.index("-t") + 1], "200.000")
        self.assertEqual(command[command.index("-vf") + 1], "ass=pull1.ass")
        self.assertIn("pull1.chapters.txt", command)
        self.assertEqual(command[command.index("-map_chapters") + 1], "1")
        self.assertEqual(command[-1], "pull1.mp4")

    def test_a_redraw_paints_the_whole_mkv(self):
        command = pov.burn_command(pathlib.Path("ffmpeg.exe"), "pull1", "pull1.mkv", "pull1.resub.mp4")
        self.assertNotIn("-ss", command)
        self.assertNotIn("-t", command)
        self.assertEqual(command[command.index("-i") + 1], "pull1.mkv")
        self.assertEqual(command[-1], "pull1.resub.mp4")


class StillPicture(unittest.TestCase):
    REPORT = ("frame:1713 pts:189667  pts_time:189.667\nlavfi.freezedetect.freeze_start=60.567\n"
              "lavfi.freezedetect.freeze_duration=129.1\nlavfi.freezedetect.freeze_end=189.667\n")

    def test_the_cut_looks_for_a_still_picture(self):
        command = pov.mux_command(pathlib.Path("ffmpeg.exe"), "pull1", 12.5, 200.0, "raw.mkv")
        self.assertIn("freezedetect=", command[command.index("-vf") + 1])
        self.assertIn("file=pull1.still.txt", command[command.index("-vf") + 1])

    def test_a_still_picture_is_a_problem(self):
        still = pov.still_spans(self.REPORT, 266.0)
        self.assertEqual(still, [(60.567, 189.667)])
        clip = pov.PullClip(1, pathlib.Path("t"), "wipe", "70%", 0, 0.0, 266.0, still)
        self.assertEqual(pov.still_problems([clip]), ["pull 1: the picture stands still from 1:00 to 3:09"])

    def test_one_that_never_moves_again_lasts_to_the_end(self):
        self.assertEqual(pov.still_spans(self.REPORT + "lavfi.freezedetect.freeze_start=200\n", 266.0),
                         [(60.567, 189.667), (200.0, 266.0)])

    def test_a_moving_picture_is_no_problem(self):
        self.assertEqual(pov.still_spans("", 266.0), [])
        self.assertEqual(pov.still_problems([pov.PullClip(1, pathlib.Path("t"), "kill", "", 0, 0.0, 266.0)]), [])


class IndexMarkdown(unittest.TestCase):
    def test_deaths_get_their_video_time(self):
        text = pov.index_markdown({
            "title": "lord-marrowgar 25n, heal view", "run": "tr-1", "pool": "iccn31", "scenario": "icc-marrowgar",
            "date": "20261220-2100", "problems": [],
            "pulls": [{"number": 1, "outcome": "wipe", "progress": "boss 12%", "file": "pull1.mkv", "length": "5:36",
                       "camera": [["0:00", "Healy"], ["3:12", "Mendy"]],
                       "deaths": [["0:21", "Icnrac", "heal", "Bone Slice"]]}],
        })
        self.assertIn("## Pull 1: wipe, boss 12%", text)
        self.assertIn("Camera: 0:00 Healy, 3:12 Mendy.", text)
        self.assertIn("| 0:21 | Icnrac | heal | Bone Slice |", text)


if __name__ == "__main__":
    unittest.main()
