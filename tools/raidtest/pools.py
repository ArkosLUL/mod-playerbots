"""Which roster pool and DC run each trace belongs to, and the valid pulls each pool has on either side
of HEAD.

A trace belongs to a run when it was recorded in the run's instance while the run was going. The pools'
runs of one boss overlap in time but never share an instance, so the instance id keeps them apart; the
time window keeps apart two runs that got the same instance id at different times.

A pull whose boss engaged before DC's start step never counts, whatever its trace says: DC drops the
pre-pull refresh then, so the raid goes in on the last pull's mana, cooldowns and Exhaustion. Records
from before DC's schema 18 don't say how a pull started, so those count as before. A pull cut off by
`.dc test stop` never counts either: its trace ends in a reset that reads like a finished pull. Nor does a
pull whose instance closed mid-pull, as at the server's instance reset: its trace ends `mapgone`, or DC
disabled the run for "Left the dungeon" with the pull still open. A kill before the close counts.
"""
from __future__ import annotations

import datetime
import re
from dataclasses import dataclass

import dc
from pulls import DIFF_IDS, Corpus, TraceFacts, match_traces

POOLS_PER_RAID = {"uld": 30, "toc": 30, "os": 30, "eoe": 30, "iccn": 30, "icch": 30, "rsn": 30, "rsh": 30,
                  "naxx": 30}
BORROWED_POOLS = {"naxx": "os"}
POOLS_PER_DESIGN = 10
# Ulduar's hard modes come from the server's toggles, so its default is 25n
DEFAULT_DIFF = {"uld": "25n", "toc": "25h", "os": "25n", "eoe": "25n", "iccn": "25n", "icch": "25h", "rsn": "25n",
                "rsh": "25h", "naxx": "25n"}
# don't let 10h through for naxx, on its map the server opens the level 60 raid for 40 players
RAID_DIFFS = {"naxx": ("10n", "25n")}
SLACK_MS = 60_000
COMPOSITIONS = "ABC"


def pool_name(raid: str, number: int) -> str:
    return f"{BORROWED_POOLS.get(raid, raid)}{number}"


def pool_names(raid: str, count: int | None = None) -> list[str]:
    return [pool_name(raid, number) for number in range(1, (count or POOLS_PER_RAID[raid]) + 1)]


def diff_refusal(raid: str, diff: str) -> str:
    allowed = RAID_DIFFS.get(raid, dc.DIFFS)
    return "" if diff in allowed else f"diff must be one of {', '.join(allowed)} for {raid}"


def composition(pool: str) -> str:
    match = re.fullmatch(r"[a-z]+(\d+)", pool)
    if not match or int(match.group(1)) < 1:
        return ""
    return COMPOSITIONS[(int(match.group(1)) - 1) % len(COMPOSITIONS)]


def by_design(pools: list[str]) -> dict[str, list[str]]:
    out: dict[str, list[str]] = {}
    for pool in pools:
        out.setdefault(composition(pool), []).append(pool)
    return out


def design_quota(pools: list[str], per_design: int | None = None) -> int | None:
    quota = per_design or POOLS_PER_DESIGN
    return quota if any(len(mine) > quota for mine in by_design(pools).values()) else None


def short_designs(counted: dict[str, list[TraceFacts]], pools: list[str], wanted: int, quota: int | None,
                  skipped=()) -> dict[str, int]:
    out = {}
    for design, mine in by_design([pool for pool in pools if pool not in skipped]).items():
        need = len(mine) if quota is None else min(quota, len(mine))
        full = sum(1 for pool in mine if len(counted.get(pool, [])) >= wanted)
        if full < need:
            out[design] = need - full
    return out


def pick(counted: dict[str, list[TraceFacts]], wanted: int, quota: int | None) -> dict[str, list[TraceFacts]]:
    if quota is None:
        return counted
    keep: set[str] = set()
    for mine in by_design([pool for pool, facts in counted.items() if facts]).values():
        mine.sort(key=lambda pool: (min(len(counted[pool]), wanted), counted[pool][0].start_ms or 0), reverse=True)
        keep.update(mine[:quota])
    return {pool: facts for pool, facts in counted.items() if pool in keep}


@dataclass
class PullRow:
    phase: str
    pool: str
    run_id: str
    number: int
    window: tuple[int, int] | None
    dc_outcome: str
    trace: TraceFacts | None
    engaged_first: bool = False
    left_dungeon: bool = False

    @property
    def aborted(self) -> bool:
        return self.dc_outcome == "aborted"

    @property
    def instance_closed(self) -> bool:
        outcome = self.trace.outcome if self.trace else ""
        return outcome != "kill" and (outcome == "mapgone" or self.left_dungeon)

    def valid(self, diff_id: int) -> bool:
        return (self.trace is not None and self.trace.valid(diff_id) and not self.engaged_first
                and not self.aborted and not self.instance_closed)


def rows_for_run(phase: str, run: dc.Run, corpus: Corpus, built_after_ms: int | None = None) -> list[PullRow]:
    """One row per pull DC logged, each with the trace it produced. A record without a pull list gets
    a row per trace of its instance inside the run instead."""
    traces = []
    if run.instance_id and run.started_ms and run.ended_ms:
        traces = corpus.in_instance(run.map_id, run.instance_id, run.started_ms - SLACK_MS,
                                    run.ended_ms + SLACK_MS, built_after_ms=built_after_ms)
    if run.pulls is not None:
        # DC writes endMs 0 for a pull it never closed
        windows = [(pull.start_ms, pull.end_ms or run.ended_ms or pull.start_ms) for pull in run.pulls]
        matched = match_traces(windows, traces, SLACK_MS)
        return [PullRow(phase, run.pool, run.run_id, index, window, pull.outcome, trace, pull.engaged_first,
                        run.left_dungeon_during(pull))
                for index, (pull, window, trace) in enumerate(zip(run.pulls, windows, matched), 1)]
    return [PullRow(phase, run.pool, run.run_id, index, None, "", trace,
                    left_dungeon=run.left_dungeon and index == len(traces))
            for index, trace in enumerate(traces, 1)]


def _newest_first(facts: list[TraceFacts]) -> list[TraceFacts]:
    return sorted(facts, key=lambda f: f.start_ms or 0, reverse=True)


class Ledger:
    """Every pull the pools' DC runs of one scenario produced (of every scenario without one; with since, only
    those built after it), so each pool is counted and compared only with itself."""

    def __init__(self, corpus: Corpus, pools: list[str], diff: str, scenario: str = "",
                 since: datetime.datetime | None = None):
        self.corpus = corpus
        self.pools = pools
        self.diff_id = DIFF_IDS[diff]
        self.scenario = scenario
        self.since_ms = int(since.timestamp() * 1000) if since else None
        self.rows: list[PullRow] = []
        self._by_pool: dict[str, list[TraceFacts]] | None = None

    def load(self, records: list[dict]) -> None:
        self.corpus.rescan()
        self.rows = [row for run in dc.pool_runs(records, self.pools)
                     if (not self.scenario or run.scenario == self.scenario)
                     and (self.since_ms is None or run.started_ms > self.since_ms)
                     for row in rows_for_run("", run, self.corpus, self.since_ms)]
        self._by_pool = None
        self.corpus.flush()

    def history(self) -> list[tuple[str, TraceFacts]]:
        pairs = [(pool, facts) for pool in self.pools for facts in self._valid(pool)]
        return sorted(pairs, key=lambda pair: pair[1].start_ms or 0, reverse=True)

    def _valid(self, pool: str) -> list[TraceFacts]:
        if self._by_pool is None:
            first: dict[str, dict] = {}
            for row in self.rows:
                if row.trace is not None:
                    first.setdefault(row.pool, {}).setdefault(row.trace.path, row)
            self._by_pool = {name: _newest_first([row.trace for row in rows.values() if row.valid(self.diff_id)])
                             for name, rows in first.items()}
        return self._by_pool.get(pool, [])

    def counted(self, pool: str, head_time: datetime.datetime) -> list[TraceFacts]:
        """The pool's valid pulls built after head_time, newest first."""
        return [facts for facts in self._valid(pool) if facts.built > head_time]

    def baseline(self, pool: str, head_time: datetime.datetime, wanted: int) -> list[TraceFacts]:
        """The pool's newest `wanted` valid pulls built before head_time."""
        return [facts for facts in self._valid(pool) if facts.built < head_time][:wanted]

    def rows_of(self, traces: list[TraceFacts]) -> list[PullRow]:
        paths = [facts.path for facts in traces]
        rows = {row.trace.path: row for row in self.rows if row.trace and row.trace.path in paths}
        return [rows[path] for path in paths if path in rows]
