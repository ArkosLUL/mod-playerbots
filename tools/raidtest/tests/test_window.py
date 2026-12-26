"""The window: its jobs file, the scheduler (priority, one run per pool, the raid cap, a pool retried or
skipped, a job failing alone), per-job heads, failures that stop the window, and the load line. SOAP,
docker, git, DC's run log and the trace corpus are stood in for.

    python -m unittest discover -s tools/raidtest/tests
"""
from __future__ import annotations

import datetime
import io
import json
import pathlib
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

import dc as dcmod  # noqa: E402
import pools  # noqa: E402
import pulls  # noqa: E402
import raidtest  # noqa: E402
import report  # noqa: E402
import server  # noqa: E402
import soap  # noqa: E402
import window  # noqa: E402
from pulls import TraceFacts  # noqa: E402
from test_pulls import write_trace  # noqa: E402

UTC = datetime.timezone.utc
HEAD = datetime.datetime(2026, 11, 21, 12, 0, tzinfo=UTC)
OLD = HEAD - datetime.timedelta(days=1)
BETWEEN = HEAD - datetime.timedelta(hours=6)
AFTER = HEAD + datetime.timedelta(hours=1)
MORNING = datetime.datetime(2026, 11, 21, 6, 0, tzinfo=UTC)
RESET = datetime.datetime(2026, 11, 21, 14, 0, tzinfo=UTC)
T0 = int(HEAD.timestamp() * 1000) + 3_600_000
HEADS = {"HEAD": ("abc1234", HEAD), "old1234": ("old1234", OLD), "2026-11-20T12:00": ("given", OLD)}
# scenario: (boss, map)
SCENARIOS = {"uld-xt002": ("xt-002", 603), "uld-ignis": ("ignis", 603), "totc-beasts": ("northrend-beasts", 649)}
DIFF_IDS = {"10n": 0, "25n": 1, "10h": 2, "25h": 3}


def job(scenario: str, **extra) -> dict:
    boss, map_id = SCENARIOS[scenario]
    out = {"boss": boss, "scenario": scenario, "raid": "uld" if map_id == 603 else "toc"}
    out.update(extra)
    return out


XT, IGNIS, BEASTS = "uld-xt002", "uld-ignis", "totc-beasts"


class FakeCorpus:
    """`read` lists every trace handed out, the way the real corpus reads a trace in full."""

    def __init__(self, boss: str):
        self.boss = boss
        self.traces: list[TraceFacts] = []
        self.read: list[pathlib.Path] = []

    def history_start(self, *_) -> None:
        return None

    def rescan(self) -> None:
        pass

    def flush(self) -> None:
        pass

    def facts(self, path):
        return next(t for t in self.traces if t.path == path)

    def in_instance(self, map_id, instance, start, end, built_after_ms=None):
        found = [t for t in self.traces if t.instance == instance and start <= t.start_ms <= end
                 and (built_after_ms is None or t.built.timestamp() * 1000 > built_after_ms)]
        self.read += [t.path for t in found]
        return sorted(found, key=lambda t: t.start_ms)


class FakeServer:
    """SOAP and DC's run log. A run stays in `.dc test status` for `length[(scenario, pool)]` or
    `length[scenario]` status calls (default one), then writes its record and one trace per pull. Starting a
    pool that is already running is recorded in `overlap`. `setup_fail`, `bad`, `engaged` and `closed` (the
    instance closes during the run's last pull) count down per (scenario, pool)."""

    def __init__(self, corpora: dict[str, FakeCorpus]):
        self.corpora = corpora
        self.records: list[dict] = []
        self.commands: list[str] = []
        self.runs: list[tuple[str, str]] = []
        self.going: dict[str, dict] = {}
        self.length: dict[str | tuple[str, str], int] = {}
        self.bad: dict[tuple[str, str], int] = {}
        self.engaged: dict[tuple[str, str], int] = {}
        self.closed: dict[tuple[str, str], int] = {}
        self.refuse: dict[tuple[str, str], str] = {}
        self.setup_fail: dict[tuple[str, str], int] = {}
        self.lose: set[tuple[str, str]] = set()
        self.built = AFTER
        self.gaps = [250, 250]
        self.now = T0
        self.instance = 100
        self.serial = 0
        self.most = 0
        self.overlap: list[str] = []

    def call(self, command: str) -> str:
        self.commands.append(command)
        if command.startswith(".dc test start"):
            _, _, _, scenario, roster, diff, count = command.split()
            pool, diff, count = roster.split("=")[1], diff.split("=")[1], int(count.split("=")[1])
            if (scenario, pool) in self.refuse:
                return self.refuse[(scenario, pool)]
            if any(run["pool"] == pool for run in self.going.values()):
                self.overlap.append(pool)
            self.serial += 1
            run_id = f"tr-20261121-1400{self.serial:02d}-{self.serial}"
            self.runs.append((run_id, pool))
            self.going[run_id] = {"pool": pool, "scenario": scenario, "diff": diff, "pulls": count,
                                  "left": self.length.get((scenario, pool), self.length.get(scenario, 1)),
                                  "start": self.now}
            self.most = max(self.most, len(self.going))
            return f"Test run started: {run_id} {scenario} {diff} [Setup] elapsed 0s, pool {pool}"
        if command == dcmod.STATUS_COMMAND:
            self.now += 600_000
            for run_id, run in list(self.going.items()):
                run["left"] -= 1
                if run["left"] <= 0:
                    del self.going[run_id]
                    self.finish(run_id, run)
            if not self.going:
                return "no test runs active"
            return f"{len(self.going)} test runs active (max unlimited):" + "".join(
                f"\n  {run_id} {run['scenario']} {run['diff']} [Monitoring] elapsed 30s"
                for run_id, run in self.going.items())
        if command.startswith(".dc test stop"):
            run_id = command.split()[-1]
            run = self.going.pop(run_id, None)
            if run:
                self.finish(run_id, run, stopped=True)
            return f"stopping {run_id}"
        return ""

    def finish(self, run_id: str, run: dict, stopped: bool = False) -> None:
        key = (run["scenario"], run["pool"])
        if key in self.lose:
            return
        boss, map_id = SCENARIOS[run["scenario"]]
        self.instance += 1
        failing = not stopped and self.setup_fail.get(key, 0) > 0
        if failing:
            self.setup_fail[key] -= 1
        count = 0 if stopped or failing else run["pulls"]
        closing = count > 0 and self.closed.get(key, 0) > 0
        if closing:
            self.closed[key] -= 1
        entries = []
        for index in range(count):
            begin = run["start"] + 60_000 + index * 100_000
            valid = self.bad.get(key, 0) <= 0
            self.bad[key] = self.bad.get(key, 0) - 1
            cut = closing and index == count - 1
            self.corpora[boss].traces.append(TraceFacts(
                path=pathlib.Path(f"{map_id}_{self.instance}_{boss}_{begin}.ndjson"), encounter=boss,
                built=self.built, diff=DIFF_IDS[run["diff"]], warnings=[] if valid else [("raid-dead", "dead")],
                hardmode=True, start_ms=begin, end_ms=begin + 60_000, outcome="mapgone" if cut else "wipe",
                closed=True, map_id=map_id, instance=self.instance, snap_gaps=list(self.gaps)))
            kind = "engaged" if self.engaged.get(key, 0) > 0 else "step"
            self.engaged[key] = self.engaged.get(key, 0) - 1
            entries.append({"n": index + 1, "startMs": begin, "endMs": begin + 60_000,
                            "outcome": "disabled" if cut else "wipe", "start": kind})
        result = "stopped" if stopped else ("setup_failed:login" if failing else "success")
        reason = "bots never logged in" if failing else ""
        if closing:
            result, reason = "disabled", "run disabled: Left the dungeon — dungeon clear disabled."
        self.records.append({
            "runId": run_id, "pool": run["pool"], "scenario": run["scenario"], "mapId": map_id,
            "instanceId": 0 if failing else self.instance, "difficulty": run["diff"],
            "result": result, "failReason": reason,
            "startedAtMs": run["start"], "endedAtMs": run["start"] + 60_000 + count * 100_000,
            "bossPulls": entries})

    def seed(self, scenario: str, pool: str, built: datetime.datetime, diff: str = "25n",
             at: int | None = None) -> None:
        """A finished run with one valid pull, started after its binary was built like any real one."""
        start = at or int(built.timestamp() * 1000) + 600_000 + len(self.records) * 1_000_000
        saved, self.built, self.now = (self.built, self.now), built, start
        run_id = f"tr-20261120-0900{len(self.records):02d}-{len(self.records)}"
        self.finish(run_id, {"pool": pool, "scenario": scenario, "diff": diff, "pulls": 1, "start": self.now})
        self.built, self.now = saved

    def read(self) -> str:
        return "\n".join(json.dumps(record) for record in self.records)


class FakeClock:
    def __init__(self):
        self.now = 0.0

    def __call__(self) -> float:
        return self.now

    def sleep(self, seconds: float) -> None:
        self.now += seconds


class WindowTest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.dir = pathlib.Path(folder.name)
        self.lock = self.dir / "locks" / "server"
        self.rendered = []
        patches = [
            mock.patch.object(raidtest, "resolve_since", side_effect=lambda repo, since: HEADS.get(since)),
            mock.patch.object(raidtest, "render", side_effect=lambda state, run, out, **_: self.rendered.append(state)),
            mock.patch.dict(pools.POOLS_PER_RAID, {"uld": 3, "toc": 3}),
            mock.patch.object(server, "dirty_trees", return_value=[]),
            mock.patch.object(server, "build", return_value=0),
            mock.patch.object(server, "restart", return_value=(0, "2026-11-21T13:00:00Z", True)),
            mock.patch.object(server, "wait_ready", return_value=True),
            mock.patch.object(server, "container_id", return_value="c1 2026-11-21T13:00:00Z"),
            mock.patch.object(server, "reset_hour",
                              return_value=(14, "AC_INSTANCE_RESET_TIME_HOUR=14 in ac-worldserver")),
        ]
        for patch in patches:
            patch.start()
            self.addCleanup(patch.stop)
        self.corpora = {boss: FakeCorpus(boss) for boss, _ in SCENARIOS.values()}
        self.server = FakeServer(self.corpora)
        self.clock = FakeClock()
        self.sleep = self.clock.sleep
        self.wall = MORNING.timestamp()
        self.spawned: list[tuple[list[str], int]] = []

    def spawn(self, command, **kwargs):
        self.spawned.append((command, len(self.server.commands)))
        process = mock.Mock()
        process.wait.return_value = 0
        return process

    def window(self, jobs, *extra: str) -> int:
        path = self.dir / "jobs.json"
        path.write_text(json.dumps(jobs), encoding="utf-8")
        with mock.patch.object(soap, "read_env", side_effect=soap.SoapError("no .env")):
            args = raidtest.parse_args(["window", "--jobs", str(path), "--lock", str(self.lock), *extra])
        self.out, self.log = io.StringIO(), io.StringIO()
        self.at: list[tuple[str, float]] = []

        def call(command):
            self.at.append((command, self.clock.now))
            return self.server.call(command)

        deps = raidtest.Deps(call=call, clock=self.clock, now=lambda: self.wall + self.clock.now,
                             sleep=lambda seconds: self.sleep(seconds), out=self.out, log=self.log,
                             spawn=self.spawn, board=getattr(self, "board", None))
        with mock.patch.object(raidtest, "Corpus", side_effect=lambda boss: self.corpora[boss]), \
                mock.patch.object(dcmod, "read_log", side_effect=lambda path: self.server.read()):
            return raidtest.run_window(args, deps)

    def started(self) -> list[tuple[str, str]]:
        return [(command.split()[3], command.split()[4].split("=")[1])
                for command in self.server.commands if command.startswith(".dc test start")]

    def start_times(self, scenario: str, pool: str) -> list[float]:
        prefix = f".dc test start {scenario} roster={pool} "
        return [when for command, when in self.at if command.startswith(prefix)]

    def started_ids(self) -> list[str]:
        return [run_id for run_id, _ in self.server.runs]

    def stops(self) -> list[str]:
        return [command.split()[-1] for command in self.server.commands if command.startswith(".dc test stop")]

    def state(self, number: int):
        return self.rendered[number - 1]

    def counted(self, number: int) -> dict[str, int]:
        return {pool: len(found) for pool, found in self.state(number).counted.items()}

    def header_row(self, number: int) -> str:
        return next(line for line in self.out.getvalue().splitlines() if line.startswith(f"| {number} |"))

    def test_jobs_run_in_priority_order(self):
        self.assertEqual(self.window([job(XT, label="polish"), job(IGNIS, label="check")]), 0)
        self.assertEqual(self.started(), [(XT, "uld1"), (XT, "uld2"), (XT, "uld3"),
                                          (IGNIS, "uld1"), (IGNIS, "uld2"), (IGNIS, "uld3")])
        self.assertEqual(self.server.commands[3], dcmod.STATUS_COMMAND)
        self.assertEqual(self.counted(1), {"uld1": 1, "uld2": 1, "uld3": 1})
        self.assertEqual(self.counted(2), {"uld1": 1, "uld2": 1, "uld3": 1})
        self.assertEqual([state.label for state in self.rendered], ["job 1, polish", "job 2, check"])
        self.assertFalse(self.lock.exists())
        server.build.assert_called_once()

    def test_a_pool_is_free_for_other_jobs_once_its_run_leaves_status(self):
        self.server.bad = {(XT, "uld1"): 1}
        self.assertEqual(self.window([job(XT, pools=["uld1"]), job(IGNIS)]), 0)
        self.assertEqual(self.started(), [(XT, "uld1"), (IGNIS, "uld2"), (IGNIS, "uld3"),
                                          (IGNIS, "uld1"), (XT, "uld1")])
        status_calls = [i for i, c in enumerate(self.server.commands) if c == dcmod.STATUS_COMMAND]
        ignis_uld1 = self.server.commands.index(".dc test start uld-ignis roster=uld1 diff=25n pulls=1")
        self.assertEqual(ignis_uld1, status_calls[0] + 1)

    def test_a_pool_two_raids_share_runs_one_of_them_at_a_time(self):
        jobs = [job(XT, raid="os", pools=["os1", "os2"]), job(IGNIS, raid="naxx", pools=["os1", "os3"])]
        self.assertEqual(self.window(jobs), 0)
        self.assertEqual(self.started(), [(XT, "os1"), (XT, "os2"), (IGNIS, "os3"), (IGNIS, "os1")])
        self.assertEqual(self.server.overlap, [])

    def test_a_job_waits_for_its_own_run_to_be_read(self):
        self.server.bad = {(XT, "uld1"): 1}
        self.assertEqual(self.window([job(XT, pools=["uld1"])]), 0)
        self.assertEqual(self.started(), [(XT, "uld1"), (XT, "uld1")])
        second = [i for i, c in enumerate(self.server.commands) if c.startswith(".dc test start")][1]
        self.assertGreaterEqual(self.clock.now, raidtest.SETTLE_S)
        self.assertEqual(self.server.overlap, [])
        self.assertGreater(second, self.server.commands.index(dcmod.STATUS_COMMAND))

    def test_a_member_still_held_by_the_last_run_is_waited_for(self):
        replies = iter(["Test run not started: pool member 'Uldxaa' is logged in"])
        original = self.server.call

        def held(command):
            if command.startswith(".dc test start"):
                reply = next(replies, None)
                if reply:
                    self.server.commands.append(command)
                    return reply
            return original(command)

        self.server.call = held
        self.assertEqual(self.window([job(XT, pools=["uld1"])]), 0)
        self.assertEqual(self.started(), [(XT, "uld1"), (XT, "uld1")])
        self.assertEqual(len(self.server.runs), 1)

    def test_a_member_held_through_every_retry_fails_a_one_pool_job(self):
        self.server.refuse = {(XT, "uld1"): "Test run not started: pool member 'Uldxaa' is logged in"}
        self.assertEqual(self.window([job(XT, pools=["uld1"])]), 3)
        self.assertIn("every pool was skipped, uld1 after 3 tries failed before a pull", self.state(1).stopped)
        self.assertIn("is logged in", self.state(1).stopped)
        self.assertGreaterEqual(self.clock.now, 3 * 60 + 3 * window.BACKOFF_S)

    def test_a_pull_whose_boss_engaged_first_is_pulled_again(self):
        self.server.engaged = {(XT, "uld1"): 1}
        self.assertEqual(self.window([job(XT, pools=["uld1"])]), 0)
        self.assertEqual(self.started(), [(XT, "uld1"), (XT, "uld1")])
        rows = self.state(1).rows
        self.assertEqual([row.engaged_first for row in rows], [True, False])
        self.assertEqual(self.state(1).counted["uld1"], [rows[1].trace])
        self.assertEqual(report.verdict(rows[0], "25n", HEAD), "no: the boss engaged before the start step, no refresh")
        self.assertIn("| uld1 1/2 |", self.header_row(1))

    def test_a_pull_whose_instance_closed_is_pulled_again(self):
        self.server.closed = {(XT, "uld1"): 1}
        self.assertEqual(self.window([job(XT, pools=["uld1"])]), 0)
        self.assertEqual(self.started(), [(XT, "uld1"), (XT, "uld1")])
        rows = self.state(1).rows
        self.assertEqual([(row.trace.outcome, row.left_dungeon, row.instance_closed) for row in rows],
                         [("mapgone", True, True), ("wipe", False, False)])
        self.assertEqual(self.state(1).counted["uld1"], [rows[1].trace])
        self.assertEqual(report.verdict(rows[0], "25n", HEAD), "no: the instance closed mid-pull")
        self.assertIn("| uld1 1/2 |", self.header_row(1))

    def at_wall(self, scenario: str, pool: str) -> list[datetime.datetime]:
        return [datetime.datetime.fromtimestamp(self.wall + when, UTC) for when in self.start_times(scenario, pool)]

    def test_no_run_starts_that_could_still_be_pulling_at_the_instance_reset(self):
        self.wall = (RESET - datetime.timedelta(minutes=10)).timestamp()
        self.assertEqual(self.window([job(XT)]), 0)
        server.reset_hour.assert_called_once()
        first = min(when for pool in ("uld1", "uld2", "uld3") for when in self.at_wall(XT, pool))
        self.assertGreaterEqual(first, RESET + datetime.timedelta(seconds=window.RESET_AFTER_S))
        self.assertLess(first, RESET + datetime.timedelta(seconds=window.RESET_AFTER_S + window.POLL_S + 1))
        log = self.log.getvalue()
        self.assertIn("the server resets instances at 14:00 UTC (AC_INSTANCE_RESET_TIME_HOUR=14 in ac-worldserver)",
                      log)
        self.assertEqual(log.count("instance reset at 14:00 UTC starts until 14:01 UTC"), 1)
        self.assertIn("Runs that could still be pulling at the instance reset at 14:00 UTC waited, the first from "
                      "13:50, until 14:01 UTC.", self.out.getvalue())
        self.assertEqual(self.counted(1), {"uld1": 1, "uld2": 1, "uld3": 1})

    def test_a_run_that_ends_before_the_reset_starts_while_one_asking_more_pulls_waits(self):
        self.wall = (RESET - datetime.timedelta(minutes=30)).timestamp()
        self.assertEqual(self.window([job(XT, pools=["uld1"]), job(IGNIS, pools=["uld2"], pulls=2)]), 0)
        self.assertEqual(self.at_wall(XT, "uld1"), [RESET - datetime.timedelta(minutes=30)])
        (ignis,) = self.at_wall(IGNIS, "uld2")
        self.assertGreaterEqual(ignis, RESET + datetime.timedelta(seconds=window.RESET_AFTER_S))
        self.assertIn("job 2 (ignis 25n): no run that could still be pulling at the instance reset at 14:00 UTC "
                      "starts until 14:01 UTC", self.log.getvalue())

    def test_a_pool_whose_job_waits_for_the_reset_goes_to_a_later_job(self):
        self.wall = (RESET - datetime.timedelta(minutes=30)).timestamp()
        self.assertEqual(self.window([job(IGNIS, pools=["uld1"], pulls=2), job(XT, pools=["uld1"])]), 0)
        self.assertEqual(self.started(), [(XT, "uld1"), (IGNIS, "uld1")])
        self.assertGreaterEqual(self.at_wall(IGNIS, "uld1")[0],
                                RESET + datetime.timedelta(seconds=window.RESET_AFTER_S))

    def test_a_pool_runs_one_run_at_a_time(self):
        self.server.length = {XT: 4}
        self.assertEqual(self.window([job(XT, pools=["uld1"]), job(IGNIS, pools=["uld1", "uld2"])]), 0)
        self.assertEqual(self.started(), [(XT, "uld1"), (IGNIS, "uld2"), (IGNIS, "uld1")])
        self.assertEqual(self.server.overlap, [])
        ignis_uld1 = [i for i, c in enumerate(self.server.commands) if c.startswith(".dc test start uld-ignis")][1]
        self.assertGreaterEqual(self.server.commands[:ignis_uld1].count(dcmod.STATUS_COMMAND), 4)

    def test_the_raid_cap_holds_across_both_raids(self):
        self.assertEqual(self.window([job(XT), job(BEASTS)], "--max-raids", "2"), 0)
        self.assertEqual(self.server.most, 2)
        self.assertEqual(self.started(), [(XT, "uld1"), (XT, "uld2"), (XT, "uld3"),
                                          (BEASTS, "toc1"), (BEASTS, "toc2"), (BEASTS, "toc3")])
        self.assertIn("at most 2 DC runs in flight at once (cap 2)", self.out.getvalue())

    def test_both_raids_run_at_once_by_default(self):
        self.assertEqual(self.window([job(XT), job(BEASTS)]), 0)
        self.assertEqual(self.server.most, 6)
        self.assertTrue(all(c.startswith(".dc test start") for c in self.server.commands[:6]))
        self.assertIn("diff=25h", self.server.commands[3])

    def test_at_most_six_runs_start_per_poll(self):
        with mock.patch.dict(pools.POOLS_PER_RAID, {"uld": 8}):
            self.assertEqual(self.window([job(XT)]), 0)
        starts = [index for index, command in enumerate(self.server.commands) if command.startswith(".dc test start")]
        self.assertEqual(starts[:6], list(range(6)))
        self.assertEqual(self.server.commands[6], dcmod.STATUS_COMMAND)
        self.assertEqual(sorted(pool for _, pool in self.started()), sorted(f"uld{n}" for n in range(1, 9)))

    def test_a_refused_start_is_retried(self):
        original = self.server.call

        def stray(command):
            if command.startswith(f".dc test start {XT} roster=uld2 ") and self.clock.now < 90:
                self.server.commands.append(command)
                return "Test run not started: pool member 'Uldxbb' is logged in"
            return original(command)

        self.server.call = stray
        self.assertEqual(self.window([job(XT), job(IGNIS)]), 0)
        refused, retried = self.start_times(XT, "uld2")[-2:]
        self.assertGreaterEqual(retried - refused, window.BACKOFF_S)
        self.assertEqual([scenario for scenario, pool in self.started() if pool == "uld2"][-2:], [XT, IGNIS])
        self.assertIn("job 1 (xt-002 25n): uld2 rests 60 s, then retry 1 of 2: DC refused `.dc test start uld-xt002 "
                      "roster=uld2 diff=25n pulls=1`: Test run not started: pool member 'Uldxbb' is logged in",
                      self.log.getvalue())
        self.assertEqual(self.stops(), [])
        self.assertEqual(self.counted(1), {"uld1": 1, "uld2": 1, "uld3": 1})
        self.assertEqual(self.counted(2), {"uld1": 1, "uld2": 1, "uld3": 1})
        self.assertIn("| done | uld1 1/1, uld2 1/1, uld3 1/1 | - |", self.header_row(1))

    def test_a_run_without_a_pull_is_retried_and_the_retry_pulls(self):
        self.server.setup_fail = {(XT, "uld2"): 1}
        self.assertEqual(self.window([job(XT)]), 0)
        self.assertEqual(self.started(), [(XT, "uld1"), (XT, "uld2"), (XT, "uld3"), (XT, "uld2")])
        failed, retried = self.start_times(XT, "uld2")
        self.assertGreaterEqual(retried - failed, raidtest.SETTLE_S + window.BACKOFF_S)
        self.assertIn(f"job 1 (xt-002 25n): uld2 rests 60 s, then retry 1 of 2: {self.started_ids()[1]} on uld2 "
                      "ended setup_failed:login without a pull: bots never logged in", self.log.getvalue())
        self.assertEqual(self.counted(1), {"uld1": 1, "uld2": 1, "uld3": 1})
        self.assertIsNone(self.state(1).stopped)
        self.assertIn("| done | uld1 1/1, uld2 1/1, uld3 1/1 | - |", self.header_row(1))

    def test_a_pool_whose_retries_fail_is_skipped_and_its_job_still_ends_done(self):
        self.server.setup_fail = {(XT, "uld2"): 3}
        self.assertEqual(self.window([job(XT), job(IGNIS)]), 0)
        self.assertEqual(self.started().count((XT, "uld2")), 3)
        self.assertEqual(self.counted(1), {"uld1": 1, "uld2": 0, "uld3": 1})
        self.assertEqual(self.counted(2), {"uld1": 1, "uld2": 1, "uld3": 1})
        last = [record["runId"] for record in self.server.records if record["result"] == "setup_failed:login"][-1]
        reason = (f"3 tries failed before a pull, the last: {last} on uld2 ended setup_failed:login without a pull: "
                  "bots never logged in")
        log = self.log.getvalue()
        self.assertIn("job 1 (xt-002 25n): uld2 rests 60 s, then retry 1 of 2: ", log)
        self.assertIn("job 1 (xt-002 25n): uld2 rests 120 s, then retry 2 of 2: ", log)
        self.assertIn(f"job 1 (xt-002 25n): skips uld2 after {reason}", log)
        self.assertIn(f"| done | uld1 1/1, uld2 0/0, uld3 1/1 | uld2: {reason} |", self.header_row(1))
        self.assertIn("| done | uld1 1/1, uld2 1/1, uld3 1/1 | - |", self.header_row(2))
        self.assertIsNone(self.state(1).stopped)
        self.assertIn(f"uld2 skipped: {reason}", self.state(1).notes)
        self.assertNotIn("The cap ran out first", report.headline(self.state(1)))

    def test_a_run_lost_without_a_record_is_retried_then_skipped(self):
        self.server.lose = {(XT, "uld3")}
        self.assertEqual(self.window([job(XT), job(IGNIS)]), 0)
        self.assertEqual(self.started().count((XT, "uld3")), 3)
        self.assertEqual(self.stops(), [])
        self.assertIn("| uld3: 3 tries failed before a pull, the last: ", self.header_row(1))
        self.assertIn("on uld3 left .dc test status without a record in DC's run log |", self.header_row(1))
        self.assertEqual(self.counted(2), {"uld1": 1, "uld2": 1, "uld3": 1})

    def test_a_skipped_pool_rests_before_the_next_job_takes_it(self):
        self.server.refuse = {(XT, "uld2"): "Test run not started: no roster pool 'uld2'"}
        self.assertEqual(self.window([job(XT), job(IGNIS)]), 0)
        self.assertEqual(self.started().count((XT, "uld2")), 3)
        skipped, taken = self.start_times(XT, "uld2")[-1], self.start_times(IGNIS, "uld2")[0]
        self.assertGreaterEqual(taken - skipped, window.BACKOFF_S)
        self.assertIn("| done | uld1 1/1, uld2 0/0, uld3 1/1 | uld2: 3 tries failed before a pull, the last: "
                      "DC refused", self.header_row(1))
        self.assertEqual(self.counted(2), {"uld1": 1, "uld2": 1, "uld3": 1})

    def test_a_job_whose_first_three_pools_fail_before_a_pull_fails(self):
        self.server.setup_fail = {(XT, pool): 9 for pool in ("uld1", "uld2", "uld3")}
        self.assertEqual(self.window([job(XT), job(IGNIS)]), 3)
        self.assertEqual([pool for scenario, pool in self.started() if scenario == XT], ["uld1", "uld2", "uld3"])
        self.assertIn("each of its first 3 pools (uld1, uld2, uld3) failed before a pull and no run of it reached "
                      "one; the last: ", self.state(1).stopped)
        self.assertIn("| failed: each of its first 3 pools", self.header_row(1))
        self.assertIsNone(self.state(2).stopped)
        self.assertEqual(self.counted(2), {"uld1": 1, "uld2": 1, "uld3": 1})

    def test_a_going_run_that_pulls_saves_a_job_whose_first_three_pools_failed(self):
        self.server.setup_fail = {(XT, pool): 1 for pool in ("uld1", "uld2", "uld3")}
        self.server.length = {(XT, "uld4"): 30}
        with mock.patch.dict(pools.POOLS_PER_RAID, {"uld": 4}):
            self.assertEqual(self.window([job(XT)]), 0)
        log = self.log.getvalue()
        self.assertIn("job 1 (xt-002 25n): each of its first 3 pools failed before a pull, so it starts no new run "
                      "until its 1 other run(s) are read", log)
        read = log.index(f"{self.started_ids()[3]} on uld4 ended success with 1 pull(s)")
        self.assertEqual((log[:read].count("started on uld1"), log.count("started on uld1")), (1, 2))
        self.assertEqual(self.counted(1), {"uld1": 1, "uld2": 1, "uld3": 1, "uld4": 1})

    def test_a_lost_run_after_a_restart_stops_the_window(self):
        self.server.lose = {(XT, "uld3")}
        self.server.length = {BEASTS: 30}
        ids = iter(["c1 2026-11-21T13:00:00Z"])
        server.container_id.side_effect = lambda run: next(ids, "c2 2026-11-21T15:00:00Z")
        self.assertEqual(self.window([job(XT), job(BEASTS)]), 3)
        toc_runs = [run_id for run_id, pool in self.server.runs if pool.startswith("toc")]
        self.assertEqual(len(toc_runs), 3)
        self.assertEqual(sorted(self.stops()), sorted(toc_runs))
        self.assertIn("crashed", self.state(1).stopped)
        self.assertIn("| stopped |", self.header_row(2))
        self.assertIn("**Stopped:**", self.out.getvalue())
        self.assertFalse(self.lock.exists())

    def test_soap_going_down_stops_every_run(self):
        original = self.server.call

        def refused(command):
            if command == dcmod.STATUS_COMMAND:
                self.server.commands.append(command)
                raise soap.SoapAuthError("SOAP refused the account in .env (HTTP 403)")
            return original(command)

        self.server.call = refused
        self.assertEqual(self.window([job(XT), job(BEASTS)]), 3)
        self.assertEqual(sorted(self.stops()), sorted(self.started_ids()))
        self.assertEqual(len(self.stops()), 6)
        self.assertIn("HTTP 403", self.state(1).stopped)
        self.assertFalse(self.lock.exists())

    def test_a_server_gone_quiet_stops_the_window(self):
        original = self.server.call

        def gone(command):
            if command == dcmod.STATUS_COMMAND:
                raise soap.SoapUnavailable("no SOAP answer from the worldserver: refused")
            return original(command)

        self.server.call = gone
        self.assertEqual(self.window([job(XT)]), 3)
        self.assertEqual(len(self.stops()), 3)
        self.assertIn("may have crashed", self.state(1).stopped)
        self.assertGreaterEqual(self.clock.now, window.DOWN_AFTER_S)

    def test_an_interrupt_stops_and_awaits_every_run(self):
        self.server.length = {XT: 3}

        def interrupt(seconds):
            raise KeyboardInterrupt

        self.sleep = interrupt
        self.assertEqual(self.window([job(XT)]), 3)
        self.assertEqual(len(self.stops()), 3)
        self.assertEqual(self.server.commands[-1], dcmod.STATUS_COMMAND)
        self.assertEqual(self.server.going, {})
        self.assertEqual([run.result for _, run in self.state(1).runs], ["stopped"] * 3)
        self.assertEqual(self.state(1).stopped, "interrupted")

    def test_a_stopped_run_that_writes_no_record_is_named(self):
        self.server.length = {XT: 3}
        self.server.lose = {(XT, "uld2")}

        def interrupt(seconds):
            raise KeyboardInterrupt

        self.sleep = interrupt
        self.assertEqual(self.window([job(XT)]), 3)
        lost = self.started_ids()[1]
        self.assertIn(f"Ended with no record in DC's run log when the window gave up the server: {lost} "
                      "(job 1 (xt-002 25n) on uld2).", self.out.getvalue())

    def test_a_driver_that_never_gets_online_stops_every_run(self):
        self.server.refuse = {(BEASTS, "toc1"): "The test driver is logging in, retry in a few seconds."}
        self.assertEqual(self.window([job(XT), job(BEASTS)]), 3)
        self.assertEqual([pool for _, pool in self.server.runs], ["uld1", "uld2", "uld3"])
        self.assertEqual(sorted(self.stops()), sorted(self.started_ids()))
        self.assertIn("**Stopped:** the DC test driver never got online", self.out.getvalue())
        self.assertFalse(self.lock.exists())

    def test_per_job_head(self):
        self.server.built = BETWEEN
        self.server.seed(IGNIS, "uld1", OLD - datetime.timedelta(hours=1))
        self.assertEqual(self.window([job(XT), job(IGNIS, head="old1234")]), 3)
        self.assertIn("the running build predates abc1234", self.state(1).stopped)
        self.assertEqual(self.counted(1), {"uld1": 0, "uld2": 0, "uld3": 0})
        self.assertIsNone(self.state(2).stopped)
        self.assertEqual(self.counted(2), {"uld1": 1, "uld2": 1, "uld3": 1})
        self.assertEqual({pool: len(found) for pool, found in self.state(2).baseline.items()},
                         {"uld1": 1, "uld2": 0, "uld3": 0})
        self.assertEqual((self.state(2).head_sha, self.state(2).head_time), ("old1234", OLD))
        self.assertIn("| `old1234` | done |", self.header_row(2))

    def test_a_build_before_a_head_fails_every_job_with_that_head_at_once(self):
        self.server.built = BETWEEN
        self.server.length = {IGNIS: 30}
        self.assertEqual(self.window([job(XT), job(IGNIS), job(BEASTS, head="old1234")]), 3)
        ignis = [run_id for (run_id, _), (scenario, _) in zip(self.server.runs, self.started()) if scenario == IGNIS]
        self.assertEqual(self.started()[:6], [(XT, "uld1"), (XT, "uld2"), (XT, "uld3"),
                                              (BEASTS, "toc1"), (BEASTS, "toc2"), (BEASTS, "toc3")])
        self.assertEqual(sorted(self.stops()), sorted(ignis))
        self.assertIn("the running build predates abc1234", self.state(2).stopped)
        self.assertIsNone(self.state(3).stopped)
        self.assertEqual(self.counted(3), {"toc1": 1, "toc2": 1, "toc3": 1})

    def test_a_timestamp_head_reaches_the_report_as_given(self):
        self.server.built = BETWEEN
        self.assertEqual(self.window([job(XT, head="2026-11-20T12:00")]), 0)
        self.assertEqual(self.state(1).head_sha, "2026-11-20T12:00")
        self.assertIn("| `2026-11-20T12:00` | done |", self.header_row(1))

    def test_a_job_whose_pools_already_count_starts_nothing(self):
        for pool in ("uld1", "uld2", "uld3"):
            self.server.seed(XT, pool, AFTER)
        self.assertEqual(self.window([job(XT), job(IGNIS)]), 0)
        self.assertEqual(self.started(), [(IGNIS, "uld1"), (IGNIS, "uld2"), (IGNIS, "uld3")])
        self.assertIn("| done | uld1 1/0, uld2 1/0, uld3 1/0 |", self.header_row(1))

    def test_a_stray_trace_from_another_scenarios_run_neither_satisfies_nor_spoils_a_pool(self):
        self.server.seed(IGNIS, "uld1", AFTER)
        ignis = self.server.records[-1]
        opened = ignis["bossPulls"][0]["endMs"] - 500
        stray = TraceFacts(path=pathlib.Path(f"603_{ignis['instanceId']}_xt-002_{opened}.ndjson"), encounter="xt-002",
                           built=AFTER, diff=1, warnings=[], hardmode=True, start_ms=opened, end_ms=opened + 800,
                           outcome="reset", closed=True, map_id=603, instance=ignis["instanceId"])
        self.corpora["xt-002"].traces.append(stray)
        self.assertEqual(self.window([job(XT, pools=["uld1"])]), 0)
        self.assertEqual(self.started(), [(XT, "uld1")])
        own = [row.trace for row in self.state(1).rows]
        self.assertEqual(self.state(1).counted["uld1"], own)
        self.assertNotIn(stray, [facts for _, facts in self.state(1).history])
        self.assertIn("| done | uld1 1/1 |", self.header_row(1))

    def test_a_cap_that_runs_out(self):
        self.server.bad = {(XT, "uld2"): 5}
        self.assertEqual(self.window([job(XT)]), 1)
        self.assertEqual(self.started(), [(XT, "uld1"), (XT, "uld2"), (XT, "uld3"), (XT, "uld2")])
        self.assertIn("uld2: the cap of 2 pulls ran out with 0 valid.", self.state(1).notes)
        self.assertIn("| cap ran out | uld1 1/1, uld2 0/2, uld3 1/1 |", self.header_row(1))

    def test_more_pulls_per_pool(self):
        self.assertEqual(self.window([job(XT, pools=["uld1"], pulls=2, cap=3)]), 0)
        self.assertEqual(self.server.commands[0], ".dc test start uld-xt002 roster=uld1 diff=25n pulls=2")

    def per_design(self, number: int) -> dict[str, int]:
        found = {pool for pool, facts in self.state(number).counted.items() if facts}
        return {design: len(mine) for design, mine in pools.by_design(sorted(found)).items()}

    def test_two_jobs_of_one_raid_run_at_once_on_disjoint_pools_with_sixty_pools(self):
        self.server.length = {XT: 20, IGNIS: 20}
        with mock.patch.dict(pools.POOLS_PER_RAID, {"uld": 60}):
            self.assertEqual(self.window([job(XT), job(IGNIS)], "--max-raids", "120"), 0)
        self.assertEqual([pool for scenario, pool in self.started() if scenario == XT],
                         [f"uld{n}" for n in range(1, 31)])
        self.assertEqual([pool for scenario, pool in self.started() if scenario == IGNIS],
                         [f"uld{n}" for n in range(31, 61)])
        self.assertEqual(self.server.most, 60)
        self.assertEqual(self.server.overlap, [])
        self.assertEqual(self.per_design(1), {"A": 10, "B": 10, "C": 10})
        self.assertEqual(self.per_design(2), {"A": 10, "B": 10, "C": 10})
        self.assertIn("| done | uld1 1/1, uld2 1/1, ", self.header_row(1))
        self.assertIn("| done | uld31 1/1, uld32 1/1, ", self.header_row(2))
        self.assertNotIn("uld31", self.header_row(1))
        self.assertIn("A job that names no pools counts 10 pools per design", self.out.getvalue())

    def test_a_job_finishes_on_ten_pools_per_design_and_replaces_a_pool_whose_cap_ran_out(self):
        self.server.bad = {(XT, "uld1"): 2}
        folder = self.dir / "w"
        with mock.patch.dict(pools.POOLS_PER_RAID, {"uld": 60}):
            self.assertEqual(self.window([job(XT)], "--max-raids", "120", "--report-dir", str(folder)), 0)
        started = self.started()
        self.assertEqual(started.count((XT, "uld1")), 2)
        self.assertEqual(sorted({pool for _, pool in started}, key=lambda pool: int(pool[3:])),
                         [f"uld{n}" for n in range(1, 32)])
        self.assertEqual(len(started), 32)
        row = self.header_row(1)
        self.assertIn("| done | uld1 0/2, uld2 1/1, ", row)
        self.assertIn(", uld30 1/1, uld31 1/1 |", row)
        (command, _), = self.spawned
        self.assertEqual(command[command.index("--per-design") + 1], "10")
        self.assertEqual(command[command.index("--pools") + 1], ",".join(f"uld{n}" for n in range(1, 61)))

    def test_a_pool_left_out_of_the_designs_ten_still_shows_its_valid_pulls(self):
        self.server.seed(XT, "uld1", AFTER)
        self.server.bad = {(XT, "uld1"): 9}
        with mock.patch.dict(pools.POOLS_PER_RAID, {"uld": 60}):
            self.assertEqual(self.window([job(XT, pulls=2, cap=3)], "--max-raids", "120"), 0)
        self.assertEqual(self.started().count((XT, "uld1")), 3)
        self.assertNotIn("uld1", self.state(1).counted)
        self.assertEqual(self.per_design(1), {"A": 10, "B": 10, "C": 10})
        self.assertIn("| done | uld1 1/3, uld2 2/2, ", self.header_row(1))
        self.assertIn("uld1: the cap of 3 pulls ran out with 1 valid.", self.state(1).notes)

    def test_with_spare_pools_a_job_takes_a_free_pool_of_the_design_while_a_failed_one_rests(self):
        self.server.setup_fail = {(XT, "uld2"): 1}
        with mock.patch.dict(pools.POOLS_PER_RAID, {"uld": 60}):
            self.assertEqual(self.window([job(XT)], "--max-raids", "120"), 0)
        started = self.started()
        self.assertEqual((started.count((XT, "uld2")), started.count((XT, "uld32")), len(started)), (1, 1, 31))
        self.assertIn("job 1 (xt-002 25n): uld2 rests 60 s, then retry 1 of 2: ", self.log.getvalue())
        self.assertIn("| done | uld1 1/1, uld2 0/0, uld3 1/1, ", self.header_row(1))
        self.assertEqual(self.per_design(1), {"A": 10, "B": 10, "C": 10})

    def test_with_thirty_pools_a_job_pulls_every_pool_and_no_other_as_before(self):
        self.server.bad = {(XT, "uld1"): 2}
        folder = self.dir / "w"
        with mock.patch.dict(pools.POOLS_PER_RAID, {"uld": 30}):
            self.assertEqual(self.window([job(XT), job(IGNIS)], "--report-dir", str(folder)), 1)
        xt = [pool for scenario, pool in self.started() if scenario == XT]
        self.assertEqual(xt, [f"uld{n}" for n in range(1, 31)] + ["uld1"])
        self.assertEqual(sorted(pool for scenario, pool in self.started() if scenario == IGNIS),
                         sorted(f"uld{n}" for n in range(1, 31)))
        self.assertIn("| cap ran out | uld1 0/2, uld2 1/1, ", self.header_row(1))
        self.assertIn("| done | uld1 1/1, ", self.header_row(2))
        self.assertNotIn("names no pools", self.out.getvalue())
        self.assertFalse(any("--per-design" in command for command, _ in self.spawned))

    def test_a_job_that_names_its_pools_pulls_each_of_them(self):
        named = [f"uld{n}" for n in range(1, 41)]
        with mock.patch.dict(pools.POOLS_PER_RAID, {"uld": 60}):
            self.assertEqual(self.window([job(XT, pools=named)], "--max-raids", "120"), 0)
        self.assertEqual(sorted(pool for _, pool in self.started()), sorted(named))
        self.assertEqual(self.per_design(1), {"A": 14, "B": 13, "C": 13})

    def test_start_up_reads_no_trace_older_than_the_jobs_head(self):
        self.server.seed(XT, "uld1", OLD)
        before_head = self.corpora["xt-002"].traces[-1].path
        self.server.seed(XT, "uld2", BETWEEN, at=T0 - 600_000)
        stale_binary = self.corpora["xt-002"].traces[-1].path
        self.server.seed(XT, "uld3", AFTER)
        counts = self.corpora["xt-002"].traces[-1].path
        self.assertEqual(self.window([job(XT)], "--report-dir", str(self.dir / "w")), 0)
        read = self.corpora["xt-002"].read
        self.assertNotIn(before_head, read)
        self.assertNotIn(stale_binary, read)
        self.assertIn(counts, read)
        self.assertEqual(self.started(), [(XT, "uld1"), (XT, "uld2")])
        self.assertIn("| done | uld1 1/1, uld2 1/1, uld3 1/0 |", self.header_row(1))

    def test_skip_rebuild(self):
        self.assertEqual(self.window([job(XT)], "--skip-rebuild"), 0)
        server.build.assert_not_called()
        server.dirty_trees.assert_not_called()
        self.assertIn("not rebuilt (--skip-rebuild)", self.out.getvalue())

    def test_failed_build_stops_before_any_run(self):
        server.build.return_value = 1
        self.assertEqual(self.window([job(XT), job(BEASTS)]), 3)
        self.assertEqual(self.server.commands, [])
        server.restart.assert_not_called()
        text = self.out.getvalue()
        self.assertIn("the rebuild did not finish", text)
        self.assertIn("**Stopped:** the worldserver build failed", text)
        self.assertIn("| stopped |", self.header_row(2))
        self.assertFalse(self.lock.exists())

    def test_dirty_tree_refuses(self):
        server.dirty_trees.return_value = ["core: modified src/x.cpp"]
        self.assertEqual(self.window([job(XT)]), 2)
        self.assertEqual(self.server.commands, [])
        server.build.assert_not_called()
        self.assertIn("- core: modified src/x.cpp", self.out.getvalue())
        self.assertFalse(self.lock.exists())

    def test_lock_held(self):
        self.lock.mkdir(parents=True)
        (self.lock / "owner").write_text("a cycle\n", encoding="utf-8")
        self.assertEqual(self.window([job(XT)]), 2)
        self.assertEqual(self.server.commands, [])
        self.assertTrue(self.lock.exists())

    def test_bad_jobs_file_refuses_before_the_lock(self):
        self.assertEqual(self.window([job(XT, pull=1)]), 2)
        self.assertIn("unknown field pull", self.log.getvalue())
        self.assertFalse(self.lock.parent.exists())

    def test_unknown_head_refuses(self):
        self.assertEqual(self.window([job(XT, head="nosuch")]), 2)
        self.assertIn("cannot resolve nosuch (job 1", self.log.getvalue())

    def test_each_job_report_starts_as_soon_as_the_job_is_finished(self):
        self.server.length = {IGNIS: 30}
        folder = self.dir / "window28"
        self.assertEqual(self.window([job(XT, label="polish"), job(IGNIS, pools=["uld1"]),
                                      job(XT, diff="10n", pools=["uld2"])], "--report-dir", str(folder)), 0)
        self.assertEqual(self.rendered, [])
        (xt, at_xt), (xt10, _), (ignis, at_ignis) = self.spawned
        self.assertLess(at_xt, len(self.server.commands) - 1)
        self.assertLess(at_xt, at_ignis)
        self.assertEqual(xt[2:6], ["report", "--boss", "xt-002", "--raid"])
        self.assertIn("--runs", xt)
        self.assertEqual(xt[xt.index("--pools") + 1], "uld1,uld2,uld3")
        self.assertEqual(xt[xt.index("--head") + 1], "abc1234")
        self.assertEqual(xt[xt.index("--scenario") + 1], XT)
        self.assertEqual(xt[xt.index("--out") + 1], str(folder / "window28-xt-002-25n-job1.md"))
        self.assertEqual(xt10[xt10.index("--out") + 1], str(folder / "window28-xt-002-10n-job3.md"))
        self.assertEqual(ignis[ignis.index("--out") + 1], str(folder / "window28-ignis.md"))
        text = self.out.getvalue()
        self.assertIn("\n# Job reports\n", text)
        self.assertIn(f"- job 2 (ignis 25n): `{folder / 'window28-ignis.md'}`", text)
        self.assertLess(text.index("# Job reports"), text.index("# Window load"))

    def test_a_window_with_reports_ends_with_the_board(self):
        self.board = self.dir / "board"
        self.assertEqual(self.window([job(XT)], "--report-dir", str(self.dir / "w")), 0)
        text = self.out.getvalue()
        self.assertLess(text.index("# Job reports"), text.index("# Board: every boss's next step"))
        self.assertLess(text.index("# Board"), text.index("# Window load"))

    def test_only_a_trial_jobs_report_is_told_so(self):
        self.assertEqual(self.window([job(XT, trial=True), job(IGNIS)], "--report-dir", str(self.dir / "w")), 0)
        self.assertEqual({command[command.index("--scenario") + 1]: "--trial" in command
                          for command, _ in self.spawned}, {XT: True, IGNIS: False})

    def test_a_failed_job_still_gets_its_report(self):
        self.server.refuse = {(XT, pool): "Test run not started: unknown dungeon 'uld-xt002'"
                              for pool in ("uld1", "uld2", "uld3")}
        self.assertEqual(self.window([job(XT)], "--report-dir", str(self.dir / "w")), 3)
        (command, _), = self.spawned
        notes = [command[i + 1] for i, part in enumerate(command) if part == "--note"]
        self.assertTrue(any(note.startswith("The job failed: each of its first 3 pools") for note in notes))

    def test_a_report_names_its_skipped_pools(self):
        self.server.setup_fail = {(XT, "uld2"): 3}
        self.assertEqual(self.window([job(XT)], "--report-dir", str(self.dir / "w")), 0)
        (command, _), = self.spawned
        notes = [command[i + 1] for i, part in enumerate(command) if part == "--note"]
        self.assertTrue(any(note.startswith("uld2 skipped: 3 tries failed before a pull, the last: ")
                            for note in notes))

    def test_a_report_carries_the_cap_note(self):
        self.server.bad = {(XT, "uld2"): 5}
        self.assertEqual(self.window([job(XT)], "--report-dir", str(self.dir / "w")), 1)
        (command, _), = self.spawned
        self.assertIn("uld2: the cap of 2 pulls ran out with 0 valid.",
                      [command[i + 1] for i, part in enumerate(command) if part == "--note"])

    def test_at_most_two_reports_run_at_once(self):
        processes, peaks = [], []

        def spawn(command, **kwargs):
            done_at = self.clock.now + 10_000
            process = mock.Mock()
            process.poll.side_effect = lambda: None if self.clock.now < done_at else 0
            process.wait.return_value = 0
            peaks.append(1 + sum(1 for other in processes if other.poll() is None))
            processes.append(process)
            self.spawned.append((command, len(self.server.commands)))
            return process

        self.spawn = spawn
        self.assertEqual(self.window([job(XT, pools=["uld1"]), job(IGNIS, pools=["uld2"]),
                                      job(XT, diff="10n", pools=["uld3"])], "--report-dir", str(self.dir / "w")), 0)
        self.assertEqual(len(self.spawned), 3)
        self.assertEqual(max(peaks), 2)
        self.assertIn("its report waits until fewer than 2 are running", self.log.getvalue())

    def test_reports_are_awaited_after_the_lock_is_released(self):
        held = []

        def spawn(command, **kwargs):
            process = mock.Mock()
            process.wait.side_effect = lambda timeout: held.append(self.lock.exists()) or 0
            return process

        self.spawn = spawn
        self.assertEqual(self.window([job(XT)], "--report-dir", str(self.dir / "w")), 0)
        self.assertEqual(held, [False])

    def test_a_report_folder_with_old_reports_refuses_before_the_lock(self):
        folder = self.dir / "w"
        folder.mkdir()
        (folder / "w-xt-002.md").write_text("old", encoding="utf-8")
        self.assertEqual(self.window([job(XT)], "--report-dir", str(folder)), 2)
        self.assertIn("already holds reports", self.log.getvalue())
        self.assertEqual(self.server.commands, [])
        self.assertFalse(self.lock.parent.exists())

    def test_an_unusable_report_folder_refuses_before_the_lock(self):
        blocker = self.dir / "w"
        blocker.write_text("a file, not a folder", encoding="utf-8")
        self.assertEqual(self.window([job(XT)], "--report-dir", str(blocker / "sub")), 2)
        self.assertIn("can't use --report-dir", self.log.getvalue())
        self.assertFalse(self.lock.parent.exists())

    def test_a_stop_file_starts_no_new_runs_and_lets_the_going_ones_finish(self):
        stop = self.dir / "window.stop"
        original = self.server.call

        def call(command):
            if command == dcmod.STATUS_COMMAND:
                stop.touch()
            return original(command)

        self.server.call = call
        self.server.length = {XT: 3}
        folder = self.dir / "w"
        self.assertEqual(self.window([job(XT), job(IGNIS)], "--stop-file", str(stop), "--report-dir", str(folder)), 1)
        self.assertEqual(self.started(), [(XT, "uld1"), (XT, "uld2"), (XT, "uld3")])
        self.assertEqual(self.stops(), [])
        self.assertIn("| done | uld1 1/1, uld2 1/1, uld3 1/1 |", self.header_row(1))
        self.assertIn("| cut short | uld1 0/0, uld2 0/0, uld3 0/0 |", self.header_row(2))
        self.assertIn(f"{stop} appeared: starting no new runs, 3 going finish", self.log.getvalue())
        self.assertIn(f"The window started no new runs once `{stop}` appeared.", self.out.getvalue())
        (ignis, _), (xt, _) = self.spawned
        notes = {command[command.index("--boss") + 1]: [command[i + 1] for i, part in enumerate(command)
                                                        if part == "--note"] for command in (ignis, xt)}
        self.assertTrue(any(note.startswith("No new run started once") for note in notes["ignis"]))
        self.assertFalse(any(note.startswith("No new run started once") for note in notes["xt-002"]))

    def test_a_stop_file_that_exists_already_refuses_before_the_lock(self):
        stop = self.dir / "window.stop"
        stop.touch()
        self.assertEqual(self.window([job(XT)], "--stop-file", str(stop)), 2)
        self.assertIn("exists already", self.log.getvalue())
        self.assertEqual(self.server.commands, [])
        self.assertFalse(self.lock.parent.exists())

    def test_header_and_load_line(self):
        self.server.gaps = [250] * 17 + [260, 300, 450]
        self.assertEqual(self.window([job(XT, label="polish")]), 0)
        text = self.out.getvalue()
        self.assertTrue(text.startswith("# Raid test window\n"))
        self.assertIn("Build HEAD `abc1234` committed", text)
        self.assertIn("rebuilt for this window", text)
        self.assertIn("| 1 | polish | xt-002 | 25n | `abc1234` | done | uld1 1/1, uld2 1/1, uld3 1/1 |", text)
        load = text.split("\n# Window load\n", 1)[1]
        self.assertIn("RaidObs snapshot gaps over 3 traces (60 gaps, cadence 250 ms): mean 263 ms, p95 300, "
                      "p99 450, max 450, 3 over 400 ms; at most 3 DC runs in flight at once (cap 30).", load)


class JobsTest(unittest.TestCase):
    def parse(self, *jobs):
        return window.parse_jobs(list(jobs), "HEAD")

    def refused(self, data, message: str) -> None:
        with self.assertRaises(ValueError) as caught:
            window.parse_jobs(data, "HEAD")
        self.assertIn(message, str(caught.exception))

    def test_defaults(self):
        uld, toc = self.parse(job(XT), job(BEASTS))
        self.assertEqual((uld.number, uld.pools, uld.diff, uld.pulls, uld.cap, uld.head, uld.label),
                         (1, [f"uld{n}" for n in range(1, 31)], "25n", 1, 2, "HEAD", ""))
        self.assertEqual((toc.number, toc.pools, toc.diff), (2, [f"toc{n}" for n in range(1, 31)], "25h"))
        (os_job,) = self.parse({"boss": "sartharion", "scenario": "os-sartharion", "raid": "os"})
        self.assertEqual((os_job.pools, os_job.diff), ([f"os{n}" for n in range(1, 31)], "25n"))
        normal, heroic = self.parse({"boss": "festergut", "scenario": "icc-festergut", "raid": "iccn"},
                                    {"boss": "festergut", "scenario": "icc-festergut", "raid": "icch"})
        self.assertEqual((normal.pools, normal.diff), ([f"iccn{n}" for n in range(1, 31)], "25n"))
        self.assertEqual((heroic.pools, heroic.diff), ([f"icch{n}" for n in range(1, 31)], "25h"))
        normal, heroic = self.parse({"boss": "halion", "scenario": "rs-halion", "raid": "rsn"},
                                    {"boss": "halion", "scenario": "rs-halion", "raid": "rsh"})
        self.assertEqual((normal.pools, normal.diff), ([f"rsn{n}" for n in range(1, 31)], "25n"))
        self.assertEqual((heroic.pools, heroic.diff), ([f"rsh{n}" for n in range(1, 31)], "25h"))
        (naxx,) = self.parse({"boss": "patchwerk", "scenario": "naxx-patchwerk", "raid": "naxx"})
        self.assertEqual((naxx.pools, naxx.diff), ([f"naxx{n}" for n in range(1, 31)], "25n"))

    def test_overrides(self):
        (parsed,) = self.parse(job(BEASTS, pools=["toc2"], diff="10h", pulls=2, cap=4, head="abc", label="check-10"))
        self.assertEqual((parsed.pools, parsed.diff, parsed.pulls, parsed.cap, parsed.head, parsed.label),
                         (["toc2"], "10h", 2, 4, "abc", "check-10"))
        self.assertEqual(parsed.name, "job 1 (check-10 northrend-beasts 10h)")

    def test_refusals(self):
        self.refused({"jobs": []}, "non-empty JSON list")
        self.refused([], "non-empty JSON list")
        self.refused(["xt"], "job 1 is not a JSON object")
        self.refused([job(XT), job(XT, pull=2)], "job 2: unknown field pull")
        self.refused([{"scenario": XT, "raid": "uld"}], "boss must be")
        self.refused([{**job(XT), "scenario": "uld xt"}], "one DC token")
        self.refused([job(XT, raid="kara")], "raid must be one of uld, toc, os, eoe, iccn, icch, rsn, rsh, naxx")
        self.refused([job(XT, pools="uld1")], "pools must be")
        self.refused([job(XT, pools=["Uld1"])], "pools must be")
        self.refused([job(XT, pools=["uld1", "uld1"])], "a pool is named twice")
        self.refused([job(XT, diff="25")], "diff must be")
        self.refused([{"boss": "patchwerk", "scenario": "naxx-patchwerk", "raid": "naxx", "diff": "10h"}],
                     "diff must be one of 10n, 25n for naxx")
        self.refused([job(XT, pulls=0)], "pulls must be")
        self.refused([job(XT, pulls=True)], "pulls must be")
        self.refused([job(XT, pulls=3)], "cap 2 can't be below pulls 3")
        self.refused([job(XT, head="")], "head must be")
        self.refused([job(XT, label=3)], "label must be")
        self.refused([job(XT, trial="yes")], "trial must be")

    def test_load_jobs(self):
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "jobs.json"
            path.write_text(json.dumps([job(XT)]), encoding="utf-8")
            self.assertEqual(window.load_jobs(path, "HEAD")[0].scenario, XT)
            path.write_text(json.dumps([job(IGNIS)]), encoding="utf-8-sig")
            self.assertEqual(window.load_jobs(path, "HEAD")[0].scenario, IGNIS)
            path.write_text("[{", encoding="utf-8")
            with self.assertRaises(ValueError):
                window.load_jobs(path, "HEAD")


class ResetHoldTest(unittest.TestCase):
    def hold(self, when: datetime.datetime, hour: int = 14, pulls: int = 1) -> datetime.datetime | None:
        reset = window.reset_hold(when.timestamp(), hour, pulls)
        return None if reset is None else datetime.datetime.fromtimestamp(reset, UTC)

    def test_from_the_longest_pulls_before_the_hour_until_a_minute_after(self):
        second = datetime.timedelta(seconds=1)
        margin = datetime.timedelta(seconds=window.RESET_PULL_S)
        self.assertIsNone(self.hold(RESET - margin))
        self.assertEqual(self.hold(RESET - margin + second), RESET)
        self.assertEqual(self.hold(RESET + datetime.timedelta(seconds=59)), RESET)
        self.assertIsNone(self.hold(RESET + datetime.timedelta(seconds=60)))
        self.assertIsNone(self.hold(MORNING))

    def test_each_pull_a_run_asks_for_adds_the_margin_again(self):
        thirty = RESET - datetime.timedelta(minutes=30)
        self.assertIsNone(self.hold(thirty, pulls=1))
        self.assertEqual(self.hold(thirty, pulls=2), RESET)

    def test_an_hour_past_midnight(self):
        midnight = datetime.datetime(2026, 11, 22, 0, 0, tzinfo=UTC)
        self.assertEqual(self.hold(midnight - datetime.timedelta(minutes=5), hour=0), midnight)
        self.assertEqual(self.hold(midnight + datetime.timedelta(seconds=30), hour=0), midnight)


class LoadTest(unittest.TestCase):
    def test_gaps_from_the_pull_on(self):
        snaps = [{"e": "snap", "t": t, "u": []} for t in (250, 500, 900)]
        with tempfile.TemporaryDirectory() as folder:
            path = write_trace(pathlib.Path(folder), HEAD, OLD,
                               records=[{"e": "snap", "t": -250, "u": []}, *snaps])
            self.assertEqual(pulls.read_facts(path).snap_gaps, [250, 250, 400])

    def facts(self, gaps: list[int]) -> TraceFacts:
        return TraceFacts(path=pathlib.Path("a"), encounter="xt-002", built=None, diff=1, warnings=[],
                          hardmode=None, start_ms=0, end_ms=1, outcome="kill", closed=True, snap_gaps=gaps)

    def test_load_line(self):
        line = report.load_line([self.facts([250] * 98 + [410, 500]), self.facts([])], 4, 6)
        self.assertEqual(line, "RaidObs snapshot gaps over 2 traces (100 gaps, cadence 250 ms): mean 254 ms, "
                               "p95 250, p99 410, max 500, 2 over 400 ms; at most 4 DC runs in flight at once "
                               f"(cap 6). For reference, {report.LOAD_REFERENCE}.")

    def test_no_gaps(self):
        self.assertEqual(report.load_line([], 1, 6), "No snapshot gaps to read in this window's traces; "
                                                     "at most 1 DC run in flight at once (cap 6).")

    def test_percentile_is_nearest_rank(self):
        self.assertEqual(report.percentile([1, 2, 3, 4], 0.5), 2)
        self.assertEqual(report.percentile([7], 0.99), 7)


class WindowArgsTest(unittest.TestCase):
    def parse(self, *argv: str):
        with mock.patch.object(soap, "read_env", side_effect=soap.SoapError("no .env")):
            return raidtest.parse_args(list(argv))

    def test_defaults(self):
        args = self.parse("window", "--jobs", "jobs.json")
        self.assertEqual((args.jobs, args.max_raids, args.head, args.skip_rebuild), ("jobs.json", 30, "HEAD", False))
        self.assertIsInstance(args.core, pathlib.Path)

    def test_max_raids_at_least_one(self):
        with self.assertRaises(SystemExit), mock.patch("sys.stderr", io.StringIO()):
            self.parse("window", "--jobs", "jobs.json", "--max-raids", "0")


if __name__ == "__main__":
    unittest.main()
