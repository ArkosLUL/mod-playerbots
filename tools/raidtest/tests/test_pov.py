from __future__ import annotations

import argparse
import contextlib
import dataclasses
import io
import json
import os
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
        self.assertEqual(pov.overhead_point("halion", "1,2.5,-3", 20.0), ((1.0, 2.5, -3.0), 20.0))

    def test_the_recorder_always_names_the_height_it_draws_the_marks_for(self):
        self.assertEqual(pov.overhead_point("halion", None, None), (None, pov.OVERHEAD_HEIGHT))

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

        camera = pov.overhead_camera(self.trace(), None, 40.0, (15.0, 88.4, 359.55), query)
        self.assertEqual((camera.x, camera.y, round(camera.z, 2), camera.o, camera.distance),
                         (-401.37, 2211.14, 82.08, 0.5, 15.0))
        self.assertAlmostEqual(camera.pitch, 1.5428, places=3)
        self.assertAlmostEqual(camera.yaw, 6.2753, places=3)
        self.assertIn("id = 36612 AND map = 631", asked[0])

    def test_a_given_point_wins_over_the_spawn(self):
        camera = pov.overhead_camera(self.trace(), (1.0, 2.0, 3.0), 10.0, (15.0, 90.0, 0.0), lambda sql: [])
        self.assertEqual((camera.x, camera.y, camera.z, camera.o), (1.0, 2.0, 13.0, 0.0))

    def test_no_saved_view_or_spawn_means_no_marks(self):
        self.assertIsNone(pov.overhead_camera(self.trace(), (1.0, 2.0, 3.0), 10.0, None))
        self.assertIsNone(pov.overhead_camera(self.trace(), None, 10.0, (15.0, 88.4, 0.0), lambda sql: []))


class PullTrace(unittest.TestCase):
    START = 1_800_000_000_000

    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = pathlib.Path(folder.name)

    def write(self, ts: int, closed_ms: int) -> pathlib.Path:
        path = self.root / "pull.ndjson"
        records = [{"v": 20, "e": "hdr", "ts": ts, "map": 631, "roster": [
                       {"g": 11, "n": "Holly", "c": 5, "s": 1, "r": "heal"}]},
                   {"t": 0, "e": "pull", "boss": "lord-marrowgar", "src": "bossstate"},
                   {"t": 300, "e": "snap", "u": [[11, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0]]},
                   {"t": 60000, "e": "end", "out": "kill"}]
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        os.utime(path, ns=(closed_ms * 1_000_000, closed_ms * 1_000_000))
        return path


class TraceStart(PullTrace):
    def start(self, ts: int, closed_ms: int) -> int:
        return pov.trace_start_ms(pov.Trace(self.write(ts, closed_ms)))

    def test_a_start_in_milliseconds_is_taken_as_it_is(self):
        self.assertEqual(self.start(self.START + 7, self.START + 61000), self.START + 7)

    def test_a_start_cut_to_the_second_is_filled_in_from_the_closing_time(self):
        self.assertEqual(self.start(self.START, self.START + 60000 + 640), self.START + 640)

    def test_a_file_touched_later_or_earlier_moves_it_by_less_than_a_second(self):
        self.assertEqual(self.start(self.START, self.START + 9_000_000), self.START + 999)
        self.assertEqual(self.start(self.START, self.START), self.START)


class RecordArgs(unittest.TestCase):
    def parse(self, raid: str, *extra: str):
        return pov.parse_args(["record", "--boss", "b", "--scenario", "s", "--camera", "Cam", "--raid", raid, *extra])

    def test_each_raid_films_on_its_recording_pool(self):
        self.assertEqual((self.parse("icch").pool, self.parse("icch").diff), ("icch31", "25h"))
        self.assertEqual((self.parse("naxx").pool, self.parse("naxx").diff), ("naxx31", "25n"))

    def test_naxxramas_has_no_heroic_to_film(self):
        with self.assertRaises(SystemExit), mock.patch("sys.stderr", io.StringIO()):
            self.parse("naxx", "--diff", "10h")


class Redraw(PullTrace):
    def test_an_old_recording_is_corrected_once_and_only_once(self):
        trace = self.write(self.START, self.START + 60640)
        folder = self.root / "lord-marrowgar-25h-overhead"
        folder.mkdir()
        (folder / "index.json").write_text(json.dumps({
            "title": "t", "boss": "lord-marrowgar", "view": "overhead", "camera": "Cam", "run": "tr-1", "pool": "p",
            "scenario": "s", "date": "d", "problems": [],
            "overhead": {"x": 0.0, "y": 0.0, "z": 40.0, "o": 0.0, "distance": 15.0, "pitch": 1.5428},
            "pulls": [{"number": 1, "file": "pull1.mkv", "mp4": "pull1.mp4", "outcome": "kill", "progress": "",
                       "length": "1:15", "trace": str(trace), "clip_from": -10000, "seek": 5.0}]}), encoding="utf-8")
        (folder / "pull1.mkv").write_bytes(b"video")
        args = pov.parse_args(["subs", str(folder), "--ffmpeg", "ffmpeg.exe"])
        commands = []

        def run(command, **_):
            commands.append(command)
            (folder / command[-1]).write_bytes(b"video")

        fits = []

        def fit(camera, _, pulls):
            fits.append(pulls)
            return dataclasses.replace(camera, distance=2.0)

        with mock.patch.object(pov, "saved_overhead_view", lambda *_: (15.0, 88.4, 359.55)), \
                mock.patch.object(pov, "fit_camera", fit), mock.patch.object(pov.subprocess, "run", run), \
                mock.patch.object(pov.specicons, "files", lambda marks, _: {m: pathlib.Path("i.png") for m in marks}), \
                contextlib.redirect_stderr(io.StringIO()):
            pov.resub(args)
            once = json.loads((folder / "index.json").read_text(encoding="utf-8"))
            schedule = (folder / "pull1.marks.txt").read_text(encoding="utf-8")
            pov.resub(args)
        self.assertEqual((once["pulls"][0]["clip_from"], once["pulls"][0]["start_ms"]), (-10640, self.START + 640))
        self.assertEqual(once["overhead"]["distance"], 2.0)
        self.assertEqual(fits, [[(1, trace, -10640)]])
        self.assertTrue(schedule.startswith("10.840-"))
        self.assertIn("i.png", commands[1])
        self.assertEqual(json.loads((folder / "index.json").read_text(encoding="utf-8")), once)
        self.assertEqual((folder / "pull1.marks.txt").read_text(encoding="utf-8"), schedule)


    def test_a_recording_without_its_mkv_is_refused_untouched(self):
        folder = self.root / "rotface"
        folder.mkdir()
        index = json.dumps({"view": "overhead", "pulls": [{"number": 1, "file": "pull1.mkv", "trace": "gone"}]})
        (folder / "index.json").write_text(index, encoding="utf-8")
        with self.assertRaisesRegex(pov.PovError, "pull1.mkv is gone"):
            pov.resub(pov.parse_args(["subs", str(folder)]))
        self.assertEqual((folder / "index.json").read_text(encoding="utf-8"), index)


class CleanUp(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = pathlib.Path(folder.name)
        for day in range(1, 8):
            film = self.root / f"rotface-25h-2020120{day}-1200-overhead"
            film.mkdir()
            (film / "index.json").write_text(json.dumps({
                "boss": "rotface", "diff": "25h", "view": "overhead", "date": f"2020120{day}-1200",
                "pulls": []}), encoding="utf-8")

    def run_main(self, *argv: str) -> tuple[int, str]:
        out = io.StringIO()
        with contextlib.redirect_stderr(out):
            code = pov.main([*argv, "--out", str(self.root)])
        return code, out.getvalue()

    def test_a_dry_run_lists_and_a_real_one_deletes(self):
        code, said = self.run_main("prune", "--dry-run")
        self.assertEqual((code, said.count("would delete"), len(list(self.root.iterdir()))), (0, 2, 7))
        self.run_main("prune")
        self.assertEqual(len(list(self.root.iterdir())), 5)

    def test_a_kept_recording_survives_until_it_is_let_go(self):
        oldest = "rotface-25h-20201201-1200-overhead"
        self.run_main("keep", oldest)
        self.run_main("prune")
        self.assertTrue((self.root / oldest).is_dir())
        self.run_main("keep", oldest, "--off")
        self.run_main("prune")
        self.assertFalse((self.root / oldest).exists())

    def test_keeping_what_is_not_there_is_refused(self):
        code, said = self.run_main("keep", "rotface-25h-19990101-1200-overhead")
        self.assertEqual(code, 2)
        self.assertIn("no recording", said)


class FitCamera(PullTrace):
    CAMERA = pov.overhead.Camera(0.0, 0.0, 40.0, 0.0, 15.0, 1.5428)

    def test_a_pull_that_cannot_be_measured_leaves_it_to_the_next(self):
        trace = self.write(self.START, self.START + 60640)

        def fit(camera, _, video, __):
            if video.name == "pull1.mkv":
                raise pov.eyefit.FitError("too few bots stand still")
            return dataclasses.replace(camera, distance=2.0)

        with contextlib.redirect_stderr(io.StringIO()):
            found = pov.fit_camera(self.CAMERA, self.root, [(1, trace, 0), (2, trace, 0)], fit)
        self.assertEqual(found.distance, 2.0)

    def test_no_measurement_keeps_the_saved_distance_and_says_so(self):
        out = io.StringIO()
        with contextlib.redirect_stderr(out):
            self.assertEqual(pov.fit_camera(self.CAMERA, self.root, []), self.CAMERA)
        self.assertIn("not checked", out.getvalue())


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
        for text in ("raid polish loop orchestrator: w197", "raidtest window: job 5 (raid rebuild hodir 25n): w227"):
            with self.subTest(text=text):
                self.assertEqual(self.owner(text), "")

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
    def shell(self, replies: str):
        shell = mock.MagicMock(stdout=io.StringIO(replies))
        shell.__enter__.return_value = shell
        return mock.Mock(return_value=shell)

    def test_the_tightest_round_trip_wins(self):
        times = iter([100.0, 100.5, 200.0, 200.01])
        popen = self.shell("101000\n203005\n")
        self.assertEqual(pov.container_offset_ms(popen, lambda: next(times), samples=2), 3000)
        self.assertEqual(popen.call_count, 1)

    def test_a_silent_container_is_an_error(self):
        with self.assertRaises(pov.PovError):
            pov.container_offset_ms(self.shell(""), lambda: 0.0)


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


class WatchingSleep(unittest.TestCase):
    def test_a_long_wait_puts_a_lost_overhead_camera_back_every_few_seconds(self):
        sent, sleeps = [], []
        pov.watching_sleep(lambda command: sent.append(command) or "Watching", "Cam", "cmd", sleeps.append)(12.0)
        self.assertEqual(sleeps, [5.0, 5.0, 2.0])
        self.assertEqual(sent, [".revive Cam", "cmd"] * 3)

    def test_a_server_that_does_not_answer_does_not_end_the_wait(self):
        def call(_):
            raise pov.soap.SoapUnavailable("down")
        sleeps = []
        pov.watching_sleep(call, "Cam", "cmd", sleeps.append)(10.0)
        self.assertEqual(sleeps, [5.0, 5.0])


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

    def test_every_icon_is_an_input_moved_by_the_schedule_under_the_text(self):
        marks = [("overlay@dead11", pathlib.Path("grey.png")), ("overlay@bot11", pathlib.Path("holy.png"))]
        command = pov.burn_command(pathlib.Path("ffmpeg.exe"), "pull1", "raw.mkv", "pull1.mp4", 12.5, 200.0, marks)
        inputs = [command[i + 1] for i, part in enumerate(command) if part == "-i"]
        self.assertEqual(inputs, ["raw.mkv", "pull1.chapters.txt", "grey.png", "holy.png"])
        self.assertGreater(command.index("-t"), command.index("holy.png"))
        self.assertEqual(command[command.index("-filter_complex") + 1].split(";"), [
            "[0:v]sendcmd=f=pull1.marks.txt[v0]", "[v0][2:v]overlay@dead11=x=-99:y=-99[v1]",
            "[v1][3:v]overlay@bot11=x=-99:y=-99[v2]", "[v2]ass=pull1.ass[out]"])
        self.assertNotIn("-vf", command)
        self.assertEqual(command[command.index("-map") + 1], "[out]")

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
