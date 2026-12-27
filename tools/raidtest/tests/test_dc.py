"""DC's console replies, its run records, and the start and wait loops.

    python -m unittest discover -s tools/raidtest/tests
"""
from __future__ import annotations

import json
import pathlib
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

import dc  # noqa: E402


class FakeClock:
    def __init__(self):
        self.now = 0.0

    def __call__(self) -> float:
        return self.now

    def sleep(self, seconds: float) -> None:
        self.now += seconds


class Down(Exception):
    pass


def scripted(replies):
    """A SOAP stand-in answering from a list; an exception instance in the list is raised."""
    sent = []

    def call(command: str) -> str:
        sent.append(command)
        reply = replies.pop(0) if len(replies) > 1 else replies[0]
        if isinstance(reply, BaseException):
            raise reply
        return reply

    return call, sent


class CommandTest(unittest.TestCase):
    def test_start(self):
        self.assertEqual(dc.start_command("uld-xt002", "uld2", "25n", 1),
                         ".dc test start uld-xt002 roster=uld2 diff=25n pulls=1")

    def test_start_rejects_bad_values(self):
        with self.assertRaises(ValueError):
            dc.start_command("x", "uld1", "25", 3)
        with self.assertRaises(ValueError):
            dc.start_command("x", "uld1", "25n", 0)
        for pool in ("Uld1", "1uld", "uld-1", "uldtoc1", ""):
            with self.assertRaises(ValueError, msg=pool):
                dc.start_command("x", pool, "25n", 1)

    def test_pool_names_dc_accepts(self):
        self.assertTrue(all(dc.valid_pool(pool) for pool in ("uld1", "toc3", "u", "abcdef")))
        self.assertFalse(any(dc.valid_pool(pool) for pool in ("abcdefg", "uld_1", "toc 1")))

    def test_stop(self):
        self.assertEqual(dc.stop_command("tr-20261121-120000"), ".dc test stop tr-20261121-120000")


class StartReplyTest(unittest.TestCase):
    def test_started(self):
        reply = "Test run started: tr-20261121-120102-3 uld-xt002 [Setup] elapsed 0s, bosses 0/1"
        self.assertEqual(dc.parse_start_reply(reply), ("started", "tr-20261121-120102-3"))

    def test_started_without_the_usual_id(self):
        self.assertEqual(dc.parse_start_reply("Test run started: run7 uld [Setup]"), ("started", "run7"))

    def test_pending(self):
        for reply in ("test driver 'Dcdriver' is logging in — retry in a few seconds",
                      "test driver 'Dcdriver' was just created and is still being written to the database"
                      " — retry in a few seconds",
                      "created the test driver character 'Dcdriver' — it is logging in — retry in a few seconds"):
            self.assertEqual(dc.parse_start_reply(reply)[0], "pending", reply)

    def test_refused(self):
        for reply in ("Test run not started: unknown dungeon 'x' — see .dc test list",
                      "Test run not started: max concurrent test runs reached (1) — .dc test stop <run> first",
                      "DungeonClear is disabled"):
            self.assertEqual(dc.parse_start_reply(reply), ("refused", reply))

    def test_not_started_never_reads_as_started(self):
        reply = "Test run not started: tr-20261121-120102 is still tearing down"
        self.assertEqual(dc.parse_start_reply(reply)[0], "refused")


class StatusTest(unittest.TestCase):
    def test_run_active(self):
        status = "1 test run active (max 1):\n  tr-20261121-120102 uld-xt002 [Monitoring] elapsed 30s"
        self.assertTrue(dc.run_active(status, "tr-20261121-120102"))
        self.assertFalse(dc.run_active("no test runs active", "tr-20261121-120102"))

    def test_a_longer_id_is_another_run(self):
        status = "1 test run active (max 2):\n  tr-20261121-120102-12 uld-xt002 [Monitoring] elapsed 30s"
        self.assertFalse(dc.run_active(status, "tr-20261121-120102-1"))
        self.assertFalse(dc.run_active(status, "tr-20261121-120102"))
        self.assertTrue(dc.run_active(status, "tr-20261121-120102-12"))


def record(run_id: str, **extra) -> dict:
    base = {"schema": 15, "runId": run_id, "result": "success", "failReason": "", "startedAtMs": 1000,
            "endedAtMs": 9000,
            # the trash governor's log, which is not a boss pull list
            "pulls": [{"t": 3, "entry": 33113, "predicted": 1, "observed": 1, "advanced": True}]}
    base.update(extra)
    return base


class RecordTest(unittest.TestCase):
    def test_find_run_takes_the_last_record(self):
        records = [record("tr-1", result="wipe"), record("tr-1", result="success")]
        self.assertEqual(dc.find_run(records, "tr-1").result, "success")
        self.assertIsNone(dc.find_run(records, "tr-9"))

    def test_governor_log_is_not_a_pull_list(self):
        self.assertIsNone(dc.find_run([record("tr-1")], "tr-1").pulls)

    def test_pull_list(self):
        pulls = [{"startMs": 1000, "endMs": 4000, "outcome": "wipe"},
                 {"startMs": 5000, "endMs": 9000, "outcome": "kill"}]
        run = dc.find_run([record("tr-1", bossPulls=pulls)], "tr-1")
        self.assertEqual([(p.start_ms, p.end_ms, p.outcome) for p in run.pulls],
                         [(1000, 4000, "wipe"), (5000, 9000, "kill")])
        self.assertEqual(run.pulls[0].duration_ms, 3000)

    def test_pull_list_under_the_old_key_with_other_field_names(self):
        pulls = [{"startedAtMs": 1000, "endedAtMs": 4000, "result": "kill"}]
        run = dc.find_run([record("tr-1", pulls=pulls)], "tr-1")
        self.assertEqual(run.pulls[0].outcome, "kill")

    def test_pull_without_outcome(self):
        run = dc.run_of(record("tr-1", attempts=[{"start": 1, "end": 2}]))
        self.assertEqual(run.pulls[0].outcome, "?")
        self.assertEqual((run.pulls[0].start_ms, run.pulls[0].start), (1, ""))

    def test_how_a_pull_started(self):
        pulls = [{"n": 1, "startMs": 1000, "endMs": 4000, "outcome": "wipe", "start": "engaged"},
                 {"n": 2, "startMs": 5000, "endMs": 9000, "outcome": "kill", "start": "step"}]
        run = dc.find_run([record("tr-1", bossPulls=pulls)], "tr-1")
        self.assertEqual([(p.start_ms, p.start, p.engaged_first) for p in run.pulls],
                         [(1000, "engaged", True), (5000, "step", False)])

    def test_a_record_before_schema_18_does_not_say_how_a_pull_started(self):
        run = dc.find_run([record("tr-1", bossPulls=[{"startMs": 1000, "endMs": 4000, "outcome": "kill"}])], "tr-1")
        self.assertEqual(run.pulls[0].start, "")
        self.assertFalse(run.pulls[0].engaged_first)

    def test_only_the_pull_open_when_dc_left_the_dungeon_was_cut(self):
        pulls = [{"n": 1, "startMs": 1000, "endMs": 4000, "outcome": "wipe", "start": "step"},
                 {"n": 2, "startMs": 5000, "endMs": 9000, "outcome": "disabled", "start": "step"}]
        left = "run disabled: Left the dungeon — dungeon clear disabled. — killed by Lord Marrowgar"
        run = dc.run_of(record("tr-1", result="disabled", failReason=left, bossPulls=pulls))
        self.assertTrue(run.left_dungeon)
        self.assertEqual([run.left_dungeon_during(pull) for pull in run.pulls], [False, True])
        other = dc.run_of(record("tr-2", result="disabled", failReason="run disabled: the raid died", bossPulls=pulls))
        self.assertFalse(other.left_dungeon)
        self.assertEqual([other.left_dungeon_during(pull) for pull in other.pulls], [False, False])

    def test_pool_fields(self):
        run = dc.run_of(record("tr-1", pool="uld2", mapId=603, instanceId=41, bossPulls=[]))
        self.assertEqual((run.pool, run.map_id, run.instance_id), ("uld2", 603, 41))
        self.assertIsNone(run.pulls)

    def test_record_without_pool_fields(self):
        run = dc.run_of({"runId": "tr-1", "instanceId": None})
        self.assertEqual((run.pool, run.instance_id), ("", 0))

    def test_pool_runs_keep_the_last_record_of_the_named_pools(self):
        records = [record("tr-1", pool="uld1", result="wipe"), record("tr-2", pool="toc1"),
                   record("tr-3", pool=""), record("tr-4", pool="uld3"), record("tr-1", pool="uld1", result="kill")]
        runs = dc.pool_runs(records, ["uld1", "uld2", "uld3"])
        self.assertEqual([(run.run_id, run.result) for run in runs], [("tr-1", "kill"), ("tr-4", "success")])


def line_of(run_id: str, **extra) -> bytes:
    return json.dumps(record(run_id, **extra), ensure_ascii=False).encode() + b"\n"


class RunLogTest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.path = pathlib.Path(folder.name) / "dc_testruns.jsonl"
        self.log = dc.RunLog(str(self.path))

    def append(self, data: bytes) -> None:
        with self.path.open("ab") as handle:
            handle.write(data)

    def ids(self) -> list[str]:
        return [found["runId"] for found in self.log.read()]

    def test_missing_file_is_empty(self):
        self.assertEqual(self.log.read(), [])
        self.append(line_of("tr-1"))
        self.assertEqual(self.ids(), ["tr-1"])
        self.path.unlink()
        self.assertEqual(self.log.read(), [])

    def test_later_reads_parse_only_new_lines(self):
        self.append(line_of("tr-1") + line_of("tr-2"))
        self.assertEqual(self.ids(), ["tr-1", "tr-2"])
        self.append(line_of("tr-3"))
        with mock.patch.object(dc.json, "loads", side_effect=json.loads) as loads:
            self.assertEqual(self.ids(), ["tr-1", "tr-2", "tr-3"])
            self.assertEqual(self.ids(), ["tr-1", "tr-2", "tr-3"])
        self.assertEqual(loads.call_count, 1)

    def test_blank_and_broken_lines_are_skipped(self):
        self.append(line_of("tr-1") + b'\n[1]\n{"runId": "tr-2", "res' + line_of("tr-3") + line_of("tr-4"))
        self.assertEqual(self.ids(), ["tr-1", "tr-4"])

    def test_a_line_still_being_written_comes_with_the_next_read(self):
        line = line_of("tr-2", failReason="Left the dungeon \u2014 dungeon clear disabled.")
        for cut in (1, line.index(b"\xe2") + 1, len(line) - 1):
            with self.subTest(cut=cut):
                self.path.write_bytes(line_of("tr-1") + line[:cut])
                self.assertEqual(self.ids(), ["tr-1"])
                self.append(line[cut:])
                self.assertEqual(self.ids(), ["tr-1", "tr-2"])
                self.assertIn("\u2014", self.log.read()[1]["failReason"])

    def test_a_cut_or_replaced_file_is_read_again(self):
        for name, data, ids in (("shorter", line_of("tr-1"), ["tr-1"]), ("empty", b"", []),
                                ("other start, longer", b"".join(map(line_of, ("tr-5", "tr-6", "tr-7", "tr-8"))),
                                 ["tr-5", "tr-6", "tr-7", "tr-8"]),
                                ("same start, other end", line_of("tr-1") + line_of("tr-2") + line_of("tr-4") * 2,
                                 ["tr-1", "tr-2", "tr-4", "tr-4"])):
            with self.subTest(name):
                self.path.write_bytes(b"".join(map(line_of, ("tr-1", "tr-2", "tr-3"))))
                self.assertEqual(self.ids(), ["tr-1", "tr-2", "tr-3"])
                self.path.write_bytes(data)
                self.assertEqual(self.ids(), ids)

    def test_an_interrupted_read_loses_no_record(self):
        self.append(b"".join(map(line_of, ("tr-1", "tr-2", "tr-3"))))
        with mock.patch.object(dc, "used_part", side_effect=[{"runId": "tr-1"}, KeyboardInterrupt]):
            with self.assertRaises(KeyboardInterrupt):
                self.log.read()
        self.assertEqual(self.ids(), ["tr-1", "tr-2", "tr-3"])

    def test_a_read_gives_the_run_the_whole_record_gives(self):
        shapes = [
            dict(pool="uld2", scenario="uld-xt002", mapId=603, instanceId=41, diag={"big": 1}, poolMembers=["Ashtank"],
                 bossPulls=[{"n": 1, "startMs": 1000, "endMs": 4000, "outcome": "wipe", "start": "engaged"},
                            {"n": 2, "startMs": 5000, "endMs": 9000, "outcome": "kill", "start": "step"}]),
            dict(attempts=[{"start": 1, "end": 2}]), dict(pulls=[{"startedAtMs": 1, "endedAtMs": 4, "result": "kill"}]),
            dict(bossPulls=[]), dict(pool=None, instanceId=None, result="disabled", failReason="Left the dungeon"), {}]
        whole = [record(f"tr-{number}", **shape) for number, shape in enumerate(shapes)]
        self.append(b"".join(json.dumps(entry).encode() + b"\n" for entry in whole))
        self.assertEqual([dc.run_of(entry) for entry in self.log.read()], [dc.run_of(entry) for entry in whole])
        self.assertNotIn("diag", self.log.read()[0])


class StartRunTest(unittest.TestCase):
    def test_retries_while_the_driver_logs_in(self):
        clock = FakeClock()
        call, sent = scripted(["test driver 'Dcdriver' is logging in — retry in a few seconds", Down("refused"),
                               "Test run started: tr-20261121-120102 uld-xt002 [Setup]"])
        run_id = dc.start_run(call, "cmd", clock, clock.sleep, unavailable=(Down,))
        self.assertEqual(run_id, "tr-20261121-120102")
        self.assertEqual(len(sent), 3)

    def test_gives_up_after_two_minutes(self):
        clock = FakeClock()
        call, sent = scripted(["test driver 'Dcdriver' is logging in — retry in a few seconds"])
        with self.assertRaises(dc.DriverOffline):
            dc.start_run(call, "cmd", clock, clock.sleep)
        self.assertGreaterEqual(clock.now, 120.0)
        self.assertLess(clock.now, 130.0)

    def test_refusal_is_not_retried(self):
        clock = FakeClock()
        call, sent = scripted(["Test run not started: unknown dungeon 'x'"])
        with self.assertRaises(dc.StartRefused):
            dc.start_run(call, "cmd", clock, clock.sleep)
        self.assertEqual(len(sent), 1)

    def test_other_errors_propagate(self):
        clock = FakeClock()
        call, _ = scripted([ValueError("fault")])
        with self.assertRaises(ValueError):
            dc.start_run(call, "cmd", clock, clock.sleep, unavailable=(Down,))


class WaitRunsTest(unittest.TestCase):
    BOTH = ("2 test runs active (max unlimited):\n  tr-1 uld-xt002 25n [Monitoring] elapsed 30s"
            "\n  tr-2 uld-xt002 25n [Monitoring] elapsed 30s")
    SECOND = "1 test run active (max unlimited):\n  tr-2 uld-xt002 25n [Monitoring] elapsed 900s"

    def test_waits_until_every_run_left_status(self):
        clock = FakeClock()
        call, sent = scripted([self.BOTH, Down("blip"), self.SECOND, self.SECOND, "no test runs active"])
        reads = [[record("tr-1")], [record("tr-1"), record("tr-2")]]
        runs = dc.wait_runs(call, ["tr-1", "tr-2"], lambda: reads.pop(0), clock, clock.sleep, unavailable=(Down,))
        self.assertEqual(sorted(runs), ["tr-1", "tr-2"])
        self.assertEqual(sent, [dc.STATUS_COMMAND] * 5)

    def test_server_gone_for_too_long(self):
        clock = FakeClock()
        call, _ = scripted([Down("refused")])
        with self.assertRaises(dc.RunVanished):
            dc.wait_runs(call, ["tr-1", "tr-2"], list, clock, clock.sleep, unavailable=(Down,))

    def test_a_run_that_left_status_without_a_record_is_missing(self):
        clock = FakeClock()
        call, _ = scripted(["no test runs active"])
        runs = dc.wait_runs(call, ["tr-1", "tr-2"], lambda: [record("tr-2")], clock, clock.sleep)
        self.assertEqual(list(runs), ["tr-2"])
        self.assertGreaterEqual(clock.now, 120.0)


if __name__ == "__main__":
    unittest.main()
