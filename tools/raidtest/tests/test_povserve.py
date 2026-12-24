from __future__ import annotations

import datetime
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

RAIDTEST = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(RAIDTEST))

import povpage  # noqa: E402
import povserve  # noqa: E402


class Standalone(unittest.TestCase):
    def test_it_loads_nothing_that_needs_windows(self):
        code = "import sys, povserve; print([m for m in ('pov', 'wowclient', 'server', 'dc') if m in sys.modules])"
        run = subprocess.run([sys.executable, "-c", code], cwd=RAIDTEST, capture_output=True, text=True, timeout=30)
        self.assertEqual((run.returncode, run.stdout.strip()), (0, "[]"), run.stderr)


class Ranges(unittest.TestCase):
    def test_spans(self):
        self.assertEqual(povserve.parse_range("bytes=0-99", 1000), (0, 99))
        self.assertEqual(povserve.parse_range("bytes=900-", 1000), (900, 999))
        self.assertEqual(povserve.parse_range("bytes=-50", 1000), (950, 999))
        self.assertEqual(povserve.parse_range("bytes=990-5000", 1000), (990, 999))

    def test_unsatisfiable(self):
        self.assertIsNone(povserve.parse_range("bytes=1000-", 1000))
        self.assertIsNone(povserve.parse_range("bytes=-0", 1000))

    def test_anything_else_is_ignored(self):
        for header in ("bytes=0-1,5-6", "items=0-1", "bytes=-"):
            with self.subTest(header=header), self.assertRaises(ValueError):
                povserve.parse_range(header, 1000)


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
        self.httpd = povserve.make_server(self.root, 0, "127.0.0.1")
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
        live = self.root / povserve.LIVE_DIR / camera
        live.mkdir(parents=True)
        (live / "index.m3u8").write_text("#EXTM3U\n", encoding="utf-8")
        (live / povserve.LIVE_TITLE).write_text(title, encoding="utf-8")

    def test_a_live_segment_is_called_video(self):
        self.stream("raidrecorder", "Live")
        (self.root / povserve.LIVE_DIR / "raidrecorder" / "index0.ts").write_bytes(b"x")
        with self.get(f"/{povserve.LIVE_DIR}/raidrecorder/index0.ts") as reply:
            self.assertEqual(reply.headers["Content-Type"], "video/mp2t")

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

    def test_the_front_page_groups_the_bosses_by_raid_newest_first(self):
        for name, scenario in (("lord-marrowgar-25n-20261220-2110-overhead", "icc-marrowgar"),
                               ("lord-marrowgar-25n-20261220-2100-heal", "icc-marrowgar"),
                               ("sartharion-25n-20261219-1200-overhead", "os-sartharion")):
            path = self.root / name / "index.json"
            path.write_text(json.dumps({**json.loads(path.read_text(encoding="utf-8")), "scenario": scenario}),
                            encoding="utf-8")
        self.recording("rotface-25h-20261218-1200-overhead", "rotface", "overhead", "20261218-1200", "pull1.mp4", [])
        body = self.body("/")
        order = [body.index(words) for words in ("<h2>Icecrown Citadel</h2>", "<b>Lord Marrowgar</b>",
                                                 "<h2>Obsidian Sanctum</h2>", "<b>Sartharion</b>",
                                                 "<h2>Other raids</h2>", "<b>Rotface</b>")]
        self.assertEqual(order, sorted(order))
        self.assertEqual(body.count("<h2>"), 3)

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
        path = f"/{povserve.LIVE_DIR}/raidrecorder/index.m3u8"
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


if __name__ == "__main__":
    unittest.main()
