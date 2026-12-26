"""Pairing traces with DC runs and pools: parallel runs told apart by instance, an instance id reused at
another time, and each pool counted and baselined only against itself.

    python -m unittest discover -s tools/raidtest/tests
"""
from __future__ import annotations

import datetime
import pathlib
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

import dc  # noqa: E402
import pools  # noqa: E402
import pulls  # noqa: E402
from pools import (Ledger, composition, design_quota, diff_refusal, pick, pool_name, pool_names,  # noqa: E402
                   rows_for_run, short_designs)
from pulls import Corpus, TraceFacts  # noqa: E402
from test_pulls import HEAD, isolate_cache, ms, write_trace  # noqa: E402


def at(minutes: float) -> datetime.datetime:
    return HEAD + datetime.timedelta(minutes=minutes)


def record(run_id: str, pool: str, instance: int, start: float, end: float, pulls=None, map_id: int = 603) -> dict:
    """A DC run record; start, end and the pull windows in minutes after HEAD. A pull's optional fourth
    field is DC's `start`, which records before schema 18 leave out."""
    out = {"runId": run_id, "pool": pool, "mapId": map_id, "instanceId": instance, "difficulty": "25n",
           "result": "success", "failReason": "", "startedAtMs": ms(at(start)), "endedAtMs": ms(at(end)),
           "bossPulls": []}
    if pulls is not None:
        out["bossPulls"] = [{"n": n, "startMs": ms(at(a)), "endMs": ms(at(b)) if b else 0, "outcome": outcome,
                             **({"start": kind[0]} if kind else {})}
                            for n, (a, b, outcome, *kind) in enumerate(pulls, 1)]
    return out


class PoolNamesTest(unittest.TestCase):
    def test_thirty_pools_per_raid(self):
        self.assertEqual(pool_names("uld"), [f"uld{number}" for number in range(1, 31)])
        self.assertEqual(pool_names("toc"), [f"toc{number}" for number in range(1, 31)])
        self.assertEqual(pool_names("os"), [f"os{number}" for number in range(1, 31)])
        self.assertEqual(pool_names("eoe"), [f"eoe{number}" for number in range(1, 31)])
        self.assertEqual(pool_names("iccn"), [f"iccn{number}" for number in range(1, 31)])
        self.assertEqual(pool_names("icch"), [f"icch{number}" for number in range(1, 31)])
        self.assertEqual(pool_names("rsn"), [f"rsn{number}" for number in range(1, 31)])
        self.assertEqual(pool_names("rsh"), [f"rsh{number}" for number in range(1, 31)])
        self.assertTrue(all(dc.valid_pool(pool) for raid in ("iccn", "icch", "rsn", "rsh")
                            for pool in pool_names(raid)))
        self.assertEqual(pool_names("uld", 2), ["uld1", "uld2"])

    def test_naxxramas_has_pools_of_its_own(self):
        self.assertEqual(pool_names("naxx"), [f"naxx{number}" for number in range(1, 31)])
        self.assertEqual(pool_name("naxx", 31), "naxx31")
        self.assertTrue(all(dc.valid_pool(pool) for pool in pool_names("naxx")))
        self.assertEqual([composition(pool) for pool in pool_names("naxx")], list("ABC" * 10))

    def test_naxxramas_runs_at_10n_and_25n_only(self):
        self.assertEqual([diff for diff in dc.DIFFS if not diff_refusal("naxx", diff)], ["10n", "25n"])
        self.assertIn("10n, 25n for naxx", diff_refusal("naxx", "10h"))
        for raid in dc.RAIDS:
            self.assertEqual(diff_refusal(raid, pools.DEFAULT_DIFF[raid]), "", raid)
            if raid != "naxx":
                self.assertFalse(any(diff_refusal(raid, diff) for diff in dc.DIFFS), raid)

    def test_pool_n_copies_design_n_minus_one_mod_three(self):
        self.assertEqual([composition(pool) for pool in pool_names("uld")], list("ABC" * 10))
        self.assertEqual([composition(pool) for pool in pool_names("toc")], list("ABC" * 10))
        self.assertEqual([composition(pool) for pool in pool_names("os")], list("ABC" * 10))
        self.assertEqual([composition(pool) for pool in pool_names("icch")], list("ABC" * 10))
        self.assertEqual([composition(pool) for pool in pool_names("rsh")], list("ABC" * 10))
        self.assertEqual((composition("uld0"), composition("lab"), composition("x9")), ("", "", "C"))


class QuotaTest(unittest.TestCase):
    def facts(self, name: str, minutes: float) -> TraceFacts:
        start = ms(at(minutes))
        return TraceFacts(path=pathlib.Path(name), encounter="xt-002", built=at(1), diff=1, warnings=[],
                          hardmode=True, start_ms=start, end_ms=start + 60_000, outcome="kill", closed=True)

    def test_a_quota_only_once_a_design_has_more_pools_than_it(self):
        self.assertIsNone(design_quota(pool_names("uld", 30)))
        self.assertEqual(design_quota(pool_names("uld", 31)), 10)
        self.assertEqual(design_quota(pool_names("uld", 60)), 10)
        self.assertEqual(design_quota(pool_names("uld", 6), 1), 1)
        self.assertIsNone(design_quota(pool_names("uld", 3), 1))

    def test_pick_keeps_each_designs_fullest_then_newest_pools(self):
        counted = {"uld1": [self.facts("a1", 50)], "uld4": [self.facts("a4", 40), self.facts("a4b", 30)],
                   "uld7": [self.facts("a7", 60)], "uld2": [self.facts("b2", 10)], "uld5": []}
        self.assertEqual(set(pick(counted, 2, 2)), {"uld4", "uld7", "uld2"})
        self.assertEqual(set(pick(counted, 1, 2)), {"uld7", "uld1", "uld2"})
        self.assertIs(pick(counted, 1, None), counted)

    def test_short_designs(self):
        counted = {pool: [self.facts(pool, 10)] for pool in ("uld1", "uld4", "uld7", "uld2")}
        nine = pool_names("uld", 9)
        self.assertEqual(short_designs(counted, nine, 1, 2), {"B": 1, "C": 2})
        self.assertEqual(short_designs(counted, nine, 1, None), {"B": 2, "C": 3})
        self.assertEqual(short_designs(counted, nine, 1, None, {"uld5", "uld8"}), {"C": 3})
        self.assertEqual(short_designs(counted, nine, 2, 1), {"A": 1, "B": 1, "C": 1})


class TraceDir(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.dir = pathlib.Path(folder.name)
        isolate_cache(self)
        self.corpus = Corpus("xt-002", [self.dir])

    def trace(self, minutes: float, inst: int, built: float = 20, **extra) -> pathlib.Path:
        return write_trace(self.dir, at(minutes), at(built), inst=inst, **extra)


class PairingTest(TraceDir):
    def test_parallel_runs_get_their_own_instance_traces(self):
        # three pools pulling at once, their traces interleaved in time
        traces = {inst: [self.trace(31 + offset, inst), self.trace(36 + offset, inst)]
                  for inst, offset in ((7, 0.1), (8, 0.0), (9, 0.2))}
        runs = [dc.run_of(record(f"tr-{inst}", f"uld{index}", inst, 30, 40,
                                 [(31, 32, "wipe"), (36, 37.5, "kill")]))
                for index, inst in enumerate((7, 8, 9), 1)]
        for run, inst in zip(runs, (7, 8, 9)):
            rows = rows_for_run("test", run, self.corpus)
            self.assertEqual([row.trace.path for row in rows], traces[inst], inst)
            self.assertEqual([(row.pool, row.number, row.dc_outcome) for row in rows],
                             [(run.pool, 1, "wipe"), (run.pool, 2, "kill")])

    def test_a_reused_instance_id_belongs_to_the_run_of_its_time(self):
        old = self.trace(-600, 7, built=-700)
        new = self.trace(31, 7)
        earlier = dc.run_of(record("tr-old", "uld1", 7, -601, -590, [(-600, -599, "wipe")]))
        later = dc.run_of(record("tr-new", "uld2", 7, 30, 40, [(31, 32, "wipe")]))
        self.assertEqual([row.trace.path for row in rows_for_run("", earlier, self.corpus)], [old])
        self.assertEqual([row.trace.path for row in rows_for_run("", later, self.corpus)], [new])

    def test_a_pull_without_an_end_runs_to_the_end_of_the_run(self):
        path = self.trace(31, 7, length_ms=300_000)
        run = dc.run_of(record("tr-1", "uld1", 7, 30, 40, [(31, None, "stalled")]))
        rows = rows_for_run("", run, self.corpus)
        self.assertEqual(rows[0].window, (ms(at(31)), ms(at(40))))
        self.assertEqual(rows[0].trace.path, path)

    def test_a_pull_with_no_trace_still_gets_a_row(self):
        run = dc.run_of(record("tr-1", "uld1", 7, 30, 40, [(31, 32, "wipe")]))
        rows = rows_for_run("", run, self.corpus)
        self.assertEqual([(row.number, row.trace) for row in rows], [(1, None)])

    def test_record_without_a_pull_list_takes_its_instance_traces(self):
        first, second = self.trace(31, 7), self.trace(35, 7)
        self.trace(35, 8)
        rows = rows_for_run("", dc.run_of(record("tr-1", "uld1", 7, 30, 40)), self.corpus)
        self.assertEqual([row.trace.path for row in rows], [first, second])

    def test_each_row_says_whether_its_own_pull_engaged_first(self):
        first, second = self.trace(31, 7), self.trace(36, 7)
        run = dc.run_of(record("tr-1", "uld1", 7, 30, 40, [(31, 32, "wipe", "step"), (36, 37, "kill", "engaged")]))
        rows = rows_for_run("", run, self.corpus)
        self.assertEqual([(row.trace.path, row.engaged_first) for row in rows], [(first, False), (second, True)])

    def test_a_record_without_a_pull_list_that_left_the_dungeon_marks_its_last_trace(self):
        first, last = self.trace(31, 7, out="wipe"), self.trace(35, 7, out="reset")
        run = dc.run_of(record("tr-1", "uld1", 7, 30, 40) | {
            "result": "disabled", "failReason": "run disabled: Left the dungeon — dungeon clear disabled."})
        rows = rows_for_run("", run, self.corpus)
        self.assertEqual([(row.trace.path, row.left_dungeon) for row in rows], [(first, False), (last, True)])

    def test_setup_failure_has_no_rows(self):
        self.trace(31, 7)
        self.assertEqual(rows_for_run("", dc.run_of(record("tr-1", "uld1", 0, 30, 40)), self.corpus), [])


class LedgerTest(TraceDir):
    def ledger(self, records: list[dict], pools=("uld1", "uld2", "uld3")) -> Ledger:
        ledger = Ledger(self.corpus, list(pools), "25n")
        ledger.load(records)
        return ledger

    def test_baseline_pairs_per_pool(self):
        older = self.trace(-200, 7, built=-400)
        newer = self.trace(-100, 8, built=-400)
        self.trace(-50, 9, built=-400, human=True)
        records = [record("tr-a", "uld1", 7, -201, -190, [(-200, -199, "wipe")]),
                   record("tr-b", "uld1", 8, -101, -90, [(-100, -99, "kill")]),
                   record("tr-c", "uld2", 9, -51, -40, [(-50, -49, "kill")])]
        ledger = self.ledger(records)
        self.assertEqual([f.path for f in ledger.baseline("uld1", HEAD, 3)], [newer, older])
        self.assertEqual([f.path for f in ledger.baseline("uld1", HEAD, 1)], [newer])
        self.assertEqual(ledger.baseline("uld2", HEAD, 3), [])
        self.assertEqual(ledger.baseline("uld3", HEAD, 3), [])

    def test_counted_per_pool_after_head_at_the_difficulty(self):
        good = self.trace(31, 7)
        self.trace(31.2, 8, built=-20)          # binary predates HEAD
        self.trace(31.4, 9, diff=0)             # 10-man
        other = self.trace(31.1, 10)
        records = [record("tr-1", "uld1", 7, 30, 40, [(31, 32, "kill")]),
                   record("tr-2", "uld2", 8, 30, 40, [(31.2, 32, "kill")]),
                   record("tr-3", "uld3", 9, 30, 40, [(31.4, 32, "kill")]),
                   record("tr-4", "toc1", 10, 30, 40, [(31.1, 32, "kill")])]
        ledger = self.ledger(records)
        self.assertEqual([f.path for f in ledger.counted("uld1", HEAD)], [good])
        self.assertEqual(ledger.counted("uld2", HEAD), [])
        self.assertEqual(ledger.counted("uld3", HEAD), [])
        self.assertNotIn(other, [row.trace.path for row in ledger.rows if row.trace])

    def test_a_pull_whose_boss_engaged_first_counts_nowhere(self):
        refreshed, unrefreshed, unsaid = self.trace(31, 7), self.trace(36, 7), self.trace(41, 7)
        base = self.trace(-100, 8, built=-400)
        records = [record("tr-1", "uld1", 7, 30, 45, [(31, 32, "wipe", "step"), (36, 37, "wipe", "engaged"),
                                                      (41, 42, "kill")]),
                   record("tr-0", "uld1", 8, -101, -90, [(-100, -99, "kill", "engaged")])]
        ledger = self.ledger(records)
        self.assertEqual([f.path for f in ledger.counted("uld1", HEAD)], [unsaid, refreshed])
        self.assertEqual(ledger.baseline("uld1", HEAD, 3), [])
        self.assertEqual({row.trace.path for row in ledger.rows if row.trace},
                         {refreshed, unrefreshed, unsaid, base})

    def test_a_pull_stopped_by_dc_test_stop_counts_nowhere(self):
        finished, stopped = self.trace(31, 7), self.trace(36, 8)
        records = [record("tr-1", "uld1", 7, 30, 35, [(31, 32, "kill")]),
                   record("tr-2", "uld1", 8, 35.5, 40, [(36, 39, "aborted")])]
        ledger = self.ledger(records)
        self.assertEqual([f.path for f in ledger.counted("uld1", HEAD)], [finished])
        self.assertEqual([row.aborted for row in ledger.rows], [False, True])
        self.assertIn(stopped, [row.trace.path for row in ledger.rows if row.trace])

    def test_a_pull_whose_instance_closed_counts_nowhere(self):
        left = {"result": "disabled", "failReason": "run disabled: Left the dungeon — dungeon clear disabled."}
        wiped, cut_reset = self.trace(31, 7, out="wipe"), self.trace(36, 7, out="reset")
        mapgone = self.trace(41, 8, out="mapgone")
        killed = self.trace(46, 9)
        bailed = self.trace(51, 10, out="wipe")
        base = self.trace(-100, 11, built=-400, out="mapgone")
        records = [record("tr-1", "uld1", 7, 30, 38, [(31, 32, "wipe"), (36, 37, "disabled")]) | left,
                   record("tr-2", "uld1", 8, 40, 43, [(41, 42, "wipe")]),
                   record("tr-3", "uld1", 9, 45, 48, [(46, 47, "disabled")]) | left,
                   record("tr-4", "uld1", 10, 50, 53, [(51, 52, "disabled")]) |
                   {"result": "disabled", "failReason": "run disabled: the raid died"},
                   record("tr-0", "uld1", 11, -101, -90, [(-100, -99, "wipe")])]
        ledger = self.ledger(records)
        self.assertEqual([f.path for f in ledger.counted("uld1", HEAD)], [bailed, killed, wiped])
        self.assertEqual(ledger.baseline("uld1", HEAD, 3), [])
        closed = {row.trace.path: row.instance_closed for row in ledger.rows}
        self.assertEqual(closed, {wiped: False, cut_reset: True, mapgone: True, killed: False, bailed: False,
                                  base: True})

    def test_a_trace_opened_in_another_scenarios_pull_counts_only_without_a_scenario(self):
        stray = self.trace(31.9, 7, length_ms=800, out="reset")
        own = self.trace(41, 8)
        records = [record("tr-1", "uld1", 7, 30, 33, [(31, 32, "kill")]) | {"scenario": "uld-yogg"},
                   record("tr-2", "uld1", 8, 40, 45, [(41, 42, "kill")]) | {"scenario": "uld-xt002"}]
        ledger = Ledger(self.corpus, ["uld1"], "25n", "uld-xt002")
        ledger.load(records)
        self.assertEqual([f.path for f in ledger.counted("uld1", HEAD)], [own])
        self.assertEqual([f.path for f in self.ledger(records, ["uld1"]).counted("uld1", HEAD)], [own, stray])

    def test_trash_packs_share_a_slug_and_count_by_scenario(self):
        elites = self.trace(31, 7, map_id=724, boss="rs-trash", out="mapgone")
        commander = self.trace(41, 8, map_id=724, boss="rs-trash", out="mapgone")
        records = [record("tr-1", "rsn1", 7, 30, 33, [(31, 32, "kill")], map_id=724) | {"scenario": "rs-trash-g"},
                   record("tr-2", "rsn1", 8, 40, 43, [(41, 42, "kill")], map_id=724) | {"scenario": "rs-trash-b"}]
        self.corpus = Corpus("rs-trash", [self.dir])
        judge = {"pull_outcome": lambda trace: ("kill", "mapgone")}
        with mock.patch.object(pulls, "reader_hook", side_effect=lambda boss, hook: judge.get(hook)):
            ledger = Ledger(self.corpus, ["rsn1"], "25n", "rs-trash-b")
            ledger.load(records)
            self.assertEqual([f.path for f in ledger.counted("rsn1", HEAD)], [commander])
            self.assertEqual([f.path for f in self.ledger(records, ["rsn1"]).counted("rsn1", HEAD)],
                             [commander, elites])

    def test_since_reads_only_the_traces_that_can_count(self):
        self.trace(-100, 7, built=-400)
        self.trace(31, 8, built=-20)
        unknown = write_trace(self.dir, at(36), None, inst=9)
        new = self.trace(41, 10)
        records = [record("tr-a", "uld1", 7, -101, -90, [(-100, -99, "kill")]),
                   record("tr-b", "uld2", 8, 30, 33, [(31, 32, "kill")]),
                   record("tr-c", "uld3", 9, 35, 38, [(36, 37, "kill")]),
                   record("tr-d", "uld1", 10, 40, 43, [(41, 42, "kill")])]
        ledger = Ledger(self.corpus, ["uld1", "uld2", "uld3"], "25n", since=HEAD)
        with mock.patch.object(pulls, "read_facts", wraps=pulls.read_facts) as read:
            ledger.load(records)
        self.assertEqual([call.args[0] for call in read.call_args_list], [unknown, new])
        full = self.ledger(records)
        self.assertEqual([f.path for f in ledger.counted("uld1", HEAD)], [new])
        for pool in ("uld1", "uld2", "uld3"):
            self.assertEqual(ledger.counted(pool, HEAD), full.counted(pool, HEAD))
        self.assertEqual(ledger.baseline("uld1", HEAD, 1), [])
        self.assertEqual(len(full.baseline("uld1", HEAD, 1)), 1)

    def test_a_report_starts_at_the_builds_it_shows(self):
        def build(number: int, count: int, diff: int = 1) -> None:
            for index in range(count):
                self.trace(-1000 * number + index, 20 + index, built=-1000 * number - 10, diff=diff)
        build(6, 2, diff=3)
        for number, count in ((5, 2), (4, 2), (3, 1), (2, 2), (1, 2)):
            build(number, count)

        def start(head: datetime.datetime, before: int) -> datetime.datetime | None:
            return Corpus("xt-002-deconstructor", [self.dir]).history_start(1, head, before)
        with mock.patch.multiple(pulls, HISTORY_BUILDS=2, HISTORY_PULLS=2), \
                mock.patch.object(pulls, "read_facts") as read:
            self.assertEqual(start(HEAD, 1), at(-4010))
            self.assertEqual(start(at(-1500), 2), at(-5010))
            self.assertIsNone(start(HEAD, 4))
        read.assert_not_called()

    def test_a_trace_outside_every_pool_run_counts_for_none(self):
        self.trace(31, 7)
        self.assertEqual(self.ledger([]).counted("uld1", HEAD), [])

    def test_rows_of(self):
        first, second = self.trace(31, 7), self.trace(36, 7)
        ledger = self.ledger([record("tr-1", "uld1", 7, 30, 40, [(31, 32, "wipe"), (36, 37, "kill")])])
        rows = ledger.rows_of(ledger.counted("uld1", HEAD))
        self.assertEqual([(row.run_id, row.number, row.trace.path) for row in rows],
                         [("tr-1", 2, second), ("tr-1", 1, first)])


if __name__ == "__main__":
    unittest.main()
