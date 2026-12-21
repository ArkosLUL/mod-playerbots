from __future__ import annotations

import argparse
import contextlib
import datetime
import io
import json
import os
import pathlib
import re
import subprocess
import sys
import tempfile
import threading
import unittest
import urllib.error
import urllib.parse
import urllib.request
from unittest import mock

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

import pov  # noqa: E402
import povpage  # noqa: E402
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


class Ranges(unittest.TestCase):
    def test_spans(self):
        self.assertEqual(pov.parse_range("bytes=0-99", 1000), (0, 99))
        self.assertEqual(pov.parse_range("bytes=900-", 1000), (900, 999))
        self.assertEqual(pov.parse_range("bytes=-50", 1000), (950, 999))
        self.assertEqual(pov.parse_range("bytes=990-5000", 1000), (990, 999))

    def test_unsatisfiable(self):
        self.assertIsNone(pov.parse_range("bytes=1000-", 1000))
        self.assertIsNone(pov.parse_range("bytes=-0", 1000))

    def test_anything_else_is_ignored(self):
        for header in ("bytes=0-1,5-6", "items=0-1", "bytes=-"):
            with self.subTest(header=header), self.assertRaises(ValueError):
                pov.parse_range(header, 1000)


class Serve(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        base = pathlib.Path(self.temp.name)
        self.root = base / "raid-pov"
        self.recording("lord-marrowgar-25n-20261220-2100-heal", "lord-marrowgar", "heal", "20261220-2100", "",
                       [["0:21", "Icnrac", "heal", "Bone Slice"]])
        self.recording("lord-marrowgar-25n-20261220-2110-overhead", "lord-marrowgar", "overhead", "20261220-2110",
                       "pull1.mp4", [])
        self.recording("sartharion-25n-20261219-1200-overhead", "sartharion", "overhead", "20261219-1200",
                       "pull1.mp4", [])
        (base / "secret.txt").write_text("keep out", encoding="utf-8")
        self.httpd = pov.make_server(self.root, 0, "127.0.0.1")
        self.thread = threading.Thread(target=self.httpd.serve_forever, daemon=True)
        self.thread.start()
        self.base = f"http://127.0.0.1:{self.httpd.server_address[1]}"

    def recording(self, name: str, boss: str, view: str, date: str, mp4: str, deaths: list) -> None:
        folder = self.root / name
        folder.mkdir(parents=True)
        (folder / "pull1.mkv").write_bytes(bytes(range(256)) * 4)
        (folder / "index.json").write_text(json.dumps({
            "title": f"{boss} 25n, {view} view", "boss": boss, "diff": "25n", "view": view, "date": date,
            "run": "tr-1", "pulls": [{"number": 1, "file": "pull1.mkv", "mp4": mp4, "outcome": "wipe",
                                      "progress": "", "length": "5:36", "deaths": deaths}],
        }), encoding="utf-8")

    def tearDown(self):
        self.httpd.shutdown()
        self.httpd.server_close()
        self.temp.cleanup()

    def get(self, path: str, **headers):
        request = urllib.request.Request(self.base + path, headers=headers)
        return urllib.request.urlopen(request, timeout=10)

    def test_a_range_answers_206_with_that_slice(self):
        with self.get("/lord-marrowgar-25n-20261220-2100-heal/pull1.mkv", Range="bytes=10-19") as reply:
            self.assertEqual(reply.status, 206)
            self.assertEqual(reply.headers["Content-Range"], "bytes 10-19/1024")
            self.assertEqual(reply.headers["Accept-Ranges"], "bytes")
            self.assertEqual(reply.read(), bytes(range(10, 20)))

    def test_a_whole_file_still_says_it_takes_ranges(self):
        with self.get("/lord-marrowgar-25n-20261220-2100-heal/pull1.mkv") as reply:
            self.assertEqual(reply.status, 200)
            self.assertEqual(reply.headers["Accept-Ranges"], "bytes")
            self.assertEqual(len(reply.read()), 1024)

    def body_or_error(self, path: str) -> str:
        try:
            with self.get(path) as reply:
                return reply.read().decode(errors="replace")
        except urllib.error.HTTPError as exc:
            exc.close()
            return f"HTTP {exc.code}"

    def test_nothing_outside_the_root_is_served(self):
        for path in ("/../secret.txt", "/%2e%2e/secret.txt", "/..%5csecret.txt", "/..%5c..%5csecret.txt"):
            with self.subTest(path=path):
                self.assertNotIn("keep out", self.body_or_error(path))

    def test_a_link_out_of_the_root_is_refused(self):
        try:
            os.symlink(pathlib.Path(self.temp.name) / "secret.txt", self.root / "link.txt")
        except OSError:
            self.skipTest("this account can't make symlinks")
        self.assertEqual(self.body_or_error("/link.txt"), "HTTP 404")

    def body(self, path: str) -> str:
        with self.get(path) as reply:
            return reply.read().decode()

    def index(self, name: str, info: object) -> None:
        folder = self.root / name
        folder.mkdir(parents=True, exist_ok=True)
        (folder / "index.json").write_text(json.dumps(info), encoding="utf-8")

    def stream(self, camera: str, title: str) -> None:
        live = self.root / pov.LIVE_DIR / camera
        live.mkdir(parents=True)
        (live / "index.m3u8").write_text("#EXTM3U\n", encoding="utf-8")
        (live / pov.LIVE_TITLE).write_text(title, encoding="utf-8")

    def test_the_page_is_never_cached(self):
        with self.get("/") as reply:
            self.assertEqual(reply.headers["Cache-Control"], "no-store")

    def test_the_front_page_lists_each_boss_with_its_newest_video(self):
        body = self.body("/")
        self.assertIn('<a href="/?boss=lord-marrowgar"><span><b>Lord Marrowgar</b>'
                      '<span class="dim">2 recordings</span>', body)
        self.assertIn("25N overhead view, " + povpage.when("20261220-2110"), body)
        self.assertIn('<b>Sartharion</b><span class="dim">1 recording</span>', body)
        self.assertLess(body.index("Lord Marrowgar"), body.index("Sartharion"))
        self.assertNotIn("pull1", body)
        self.assertNotIn("Live now", body)

    def test_an_empty_folder_says_so(self):
        self.assertIn("No recordings yet", povpage.page([], [], self.base))

    def test_a_boss_page_plays_the_mp4_and_offers_it_to_vlc(self):
        body = self.body("/?boss=lord-marrowgar")
        self.assertIn('href="/?watch=lord-marrowgar-25n-20261220-2110-overhead&amp;pull=1"', body)
        self.assertIn(povpage.vlc_link(f"{self.base}/lord-marrowgar-25n-20261220-2110-overhead/pull1.mp4"), body)
        self.assertIn("<h2>25N overhead view</h2>", body)
        self.assertLess(body.index("overhead view"), body.index("healer view"))
        self.assertNotIn("sartharion", body)

    def test_a_recording_without_an_mp4_plays_its_mkv_in_vlc(self):
        body = self.body("/?boss=lord-marrowgar")
        self.assertIn(povpage.vlc_link(f"{self.base}/lord-marrowgar-25n-20261220-2100-heal/pull1.mkv"), body)
        self.assertNotIn("watch=lord-marrowgar-25n-20261220-2100-heal", body)
        self.assertIn('<time>0:21</time><span class="cause">Bone Slice</span>', body)
        self.assertIn("<b>Icnrac</b> healer", body)

    def test_an_unknown_boss_has_no_recordings(self):
        self.assertIn("No recordings of this boss.", self.body("/?boss=nobody"))

    def test_the_watch_page_plays_the_mp4_by_itself(self):
        body = self.body("/?watch=lord-marrowgar-25n-20261220-2110-overhead&pull=1")
        self.assertIn('<video src="/lord-marrowgar-25n-20261220-2110-overhead/pull1.mp4" controls autoplay muted'
                      ' playsinline', body)
        self.assertIn(povpage.vlc_link(f"{self.base}/lord-marrowgar-25n-20261220-2110-overhead/pull1.mp4"), body)
        self.assertIn('href="/?boss=lord-marrowgar"', body)

    def test_a_death_jumps_to_just_before_it(self):
        self.index("sartharion-25n-20261221-1200-tank", {
            "boss": "sartharion", "view": "tank", "date": "20261221-1200",
            "pulls": [{"number": 2, "mp4": "pull2.mp4", "length": "5:36", "deaths": [
                ["0:03", "Ab", "tank", "melee from Sartharion"], ["1:10", "Cd", "heal", "Flame Breath"],
                ["1:10", "Ef", "ranged", "Flame Breath"], ["1:12", "Gh", "?", "Flame Breath"]]}]})
        body = self.body("/?watch=sartharion-25n-20261221-1200-tank&pull=2")
        self.assertIn('pull=2&amp;t=65" data-t="70"', body)
        self.assertIn('pull=2&amp;t=0" data-t="3"', body)
        self.assertIn('<span class="times">2 died</span>', body)
        self.assertEqual(body.count("data-t="), 3)
        self.assertIn("4 deaths", body)
        self.assertIn('pull=2&amp;t=65" data-t="70"', self.body("/?boss=sartharion"))

    def test_the_start_time_reaches_the_video_only_as_a_number(self):
        path = "/?watch=lord-marrowgar-25n-20261220-2110-overhead&pull=1&t="
        self.assertIn('/pull1.mp4#t=65" controls', self.body(path + "65"))
        self.assertIn('/pull1.mp4" controls', self.body(path + "%22onerror="))

    def test_the_watch_page_steps_to_the_newer_and_older_recording(self):
        self.recording("sartharion-25n-20261220-1200-tank", "sartharion", "tank", "20261220-1200", "pull1.mp4", [])
        newest = "sartharion-25n-20261220-1200-tank"
        oldest = "sartharion-25n-20261219-1200-overhead"
        self.assertIn(f'<a class="button" href="/?watch={oldest}&amp;pull=1">Older</a>',
                      self.body(f"/?watch={newest}"))
        body = self.body(f"/?watch={oldest}")
        self.assertIn(f'<a class="button" href="/?watch={newest}&amp;pull=1">Newer</a>', body)
        self.assertNotIn(">Older<", body)

    def test_a_recording_that_is_gone_says_so(self):
        for query in ("watch=nothing", "watch=lord-marrowgar-25n-20261220-2110-overhead&pull=9"):
            with self.subTest(query=query):
                self.assertIn("This recording is gone.", self.body(f"/?{query}"))

    def test_a_council_shows_each_health_under_the_result(self):
        self.index("council", {"boss": "iron-council", "pulls": [
            {"mp4": "a.mp4", "outcome": "wipe", "progress": "30% (Molgeim 40%, Brundir 50%)"},
            {"mp4": "b.mp4", "outcome": "kill", "progress": "0.2%"},
            {"mp4": "c.mp4", "outcome": "wipe", "progress": "peak 88%"}]})
        body = self.body("/?boss=iron-council")
        self.assertIn('<span class="result">Wipe at 30%</span>', body)
        self.assertIn("Molgeim 40%, Brundir 50%", body)
        self.assertIn('<span class="result kill">Kill</span>', body)
        self.assertIn('<span class="result">Wipe, peak 88%</span>', body)
        self.assertIn("Pull 2: Kill", self.body("/?watch=council&pull=1"))

    def test_missing_and_odd_fields_do_not_break_a_page(self):
        self.index("bare", {})
        self.index("nulls", dict.fromkeys(("title", "boss", "diff", "view", "date", "run", "pulls", "problems")))
        self.index("odd", {"date": 20261220, "problems": ["no trace"], "pulls": [
            {}, 7, None, {"file": "pull4.mkv"}, {"mp4": "pull5.mp4", "camera": [["0:10"]], "length": 5, "deaths": [
                ["1:00"], "junk", ["9:99", None, None, None], ["2:00", "Ab", "tank", "Fire", "more"]]}]})
        self.index("a-list", [1, 2])
        self.assertIn('href="/?boss="', self.body("/"))
        body = self.body("/?boss=")
        self.assertIn("Problem: no trace", body)
        self.assertIn(povpage.vlc_link(f"{self.base}/odd/pull4.mkv"), body)
        self.assertIn("3 deaths, first at 1:00", body)
        self.assertIn("No pull was cut from this recording.", body)
        for number in range(1, 6):
            self.body(f"/?watch=odd&pull={number}")

    def test_text_from_an_index_is_escaped(self):
        bad = "<script>alert('x\"')</script>"
        pull = dict.fromkeys(("number", "file", "mp4", "outcome", "progress", "length"), bad)
        pull |= {"camera": [[bad, bad], [bad, bad]], "deaths": [["0:21", bad, bad, bad], [bad, bad, bad, bad]]}
        self.index("bad", dict.fromkeys(("title", "boss", "view", "diff", "date", "run"), bad)
                   | {"problems": [bad], "pulls": [pull]})
        self.stream("cam", bad)
        for query in ("", "?boss=" + urllib.parse.quote(bad), "?watch=bad", "?live=cam"):
            with self.subTest(query=query):
                body = self.body(f"/{query}")
                self.assertNotIn("<script>alert", body)
                self.assertNotIn("alert('x", body)
                self.assertIn("&lt;script&gt;", body.lower())

    def test_no_page_asks_another_host(self):
        self.stream("raidcamera", "malygos 25n, overhead view")
        for query in ("", "?boss=lord-marrowgar", "?watch=lord-marrowgar-25n-20261220-2110-overhead",
                      "?live=raidcamera"):
            body = self.body(f"/{query}")
            for address in re.findall(r"""(?:src|href|action)="([^"]*)"|url\(([^)]*)\)|@import""", body):
                with self.subTest(query=query, address=address):
                    self.assertRegex(address[0], r"^(/(?!/)|data:|vlc-x-callback://)")

    def test_the_front_page_shows_each_cameras_live_stream(self):
        self.stream("raidrecorder", "the-lich-king 25h, ranged view")
        self.stream("raidcamera", "malygos 25n, overhead view")
        body = self.body("/")
        for camera, name, view in (("raidrecorder", "The Lich King", "25H ranged view"),
                                   ("raidcamera", "Malygos", "25N overhead view")):
            self.assertIn(f'<a class="stream" href="/?live={camera}">', body)
            self.assertIn(f"<b>{name}</b>", body)
            self.assertIn(f"Live now</span> {view}", body)

    def test_the_live_page_plays_the_stream_and_offers_it_to_vlc(self):
        self.stream("raidrecorder", "the-lich-king 25h, ranged view")
        self.stream("raidcamera", "test stream")
        path = f"/{pov.LIVE_DIR}/raidrecorder/index.m3u8"
        body = self.body("/?live=raidrecorder")
        self.assertIn(f'<video src="{path}" controls autoplay muted playsinline', body)
        self.assertIn(povpage.vlc_link(self.base + path), body)
        self.assertIn(f"<code>{self.base}{path}</code>", body)
        self.assertIn('href="/?live=raidcamera">Also live: test stream</a>', body)
        self.assertIn('href="/?boss=the-lich-king"', body)

    def test_a_stream_that_is_over_says_so(self):
        self.assertIn("This stream has ended.", self.body("/?live=raidcamera"))

    def test_writes_are_refused(self):
        request = urllib.request.Request(self.base + "/x", data=b"1", method="POST")
        with self.assertRaises(urllib.error.HTTPError) as caught:
            urllib.request.urlopen(request, timeout=10)
        caught.exception.close()
        self.assertEqual(caught.exception.code, 405)


class PageDates(unittest.TestCase):
    def test_recent_days_are_named(self):
        today = datetime.date(2026, 12, 21)
        for stamp, words in (("20261221-1921", "today 19:21"), ("20261220-0107", "yesterday 01:07"),
                             ("20261219-1200", "Sat 19 Dec 12:00"), ("20251219-1200", "19 Dec 2025 12:00"),
                             ("soon", "soon"), ("", "")):
            with self.subTest(stamp=stamp):
                self.assertEqual(povpage.when(stamp, today), words)

    def test_clocks(self):
        for clock, seconds in (("0:21", 21), ("5:36", 336), ("1:02:03", 3723), ("9:99", None), ("x", None),
                               (None, None)):
            with self.subTest(clock=clock):
                self.assertEqual(povpage.seconds(clock), seconds)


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
