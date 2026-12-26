"""A test window: a list of jobs pulled on one build, each roster pool running one DC run at a time.

Job order is priority. Whenever a pool is free it takes the earliest job that still wants pulls on it,
and max_raids caps the DC runs in flight across both raids, of which at most START_BATCH start per poll.
A job wants pulls on a pool until the pool has `pulls` valid pulls from runs of the job's scenario built
after the job's head, or has run `cap` pulls in this window. A job that names no pools needs that on only
POOLS_PER_DESIGN pools of each roster design, taken from whichever of its raid's pools are free: a
design's other pools stop being wanted while that many are filled or running the job. With at most that
many pools per design this is every pool, as for a job that names its pools; with more, several jobs of
one raid run side by side. A refused start, or a run that ends without a pull or without a record, is a
try that failed before a pull: once it is read, no job starts on that pool for BACKOFF_S times the job's
failed tries there, then the job tries it again unless another pool filled its place meanwhile; once its
RETRIES retries failed too the job skips the pool, which then rests BACKOFF_S before another job takes it.
Another job may take the pool between the run leaving status and being read, as with any pool. The job
fails as a whole once each of the first FIRST_POOLS pools it tried has failed so and none of its runs, the
going ones read in first, reached a pull, or once every pool of it is skipped. A build older than a job's
head fails every job whose head it predates. No run starts that could still be pulling when raid instances
reset, at the container's Instance.ResetTimeHour UTC on a day the window doesn't know, so it holds daily: a
run asking for n pulls waits from n times RESET_PULL_S before that hour until RESET_AFTER_S after it, its
pool meanwhile going to a later job whose run fits. SOAP going away or a crash raises Stop, and every run
still going is stopped first.

The jobs file is a JSON list of objects:

    boss      RaidObs trace slug (required)
    scenario  DC scenario token (required)
    raid      uld, toc, os, eoe, iccn, icch, rsn, rsh or naxx (required)
    pools     list of roster pools, each pulled; default POOLS_PER_DESIGN pools of each design out of
              <raid>1 to <raid>N, N being POOLS_PER_RAID
    diff      10n, 10h, 25n or 25h, default 25n for uld, os, eoe, iccn, rsn and naxx, 25h for toc, icch and
              rsh; naxx takes only 10n and 25n
    pulls     valid pulls wanted per pool, default 1
    cap       most pulls per pool, default 2
    head      commit-ish whose later builds count, default the window's --head
    label     free text such as polish, confirm or check-10
    trial     true keeps the report off the board: pulls with a setting changed, to compare
"""
from __future__ import annotations

import datetime
import functools
import json
import pathlib
from dataclasses import dataclass, field
from typing import Callable

import dc
import soap
from pools import (DEFAULT_DIFF, Ledger, PullRow, by_design, composition, design_quota, diff_refusal, pool_names,
                   rows_for_run)
from pulls import Corpus
from report import State
from server import Stop

FIELDS = ("boss", "scenario", "raid", "pools", "diff", "pulls", "cap", "head", "label", "trial")
POLL_S = 10.0
START_BATCH = 6
# SOAP silent this long while runs are going reads as a crash
DOWN_AFTER_S = 180.0
# DC writes the record as the run leaves status; past this the run is taken as lost
RECORD_WAIT_S = 120.0
STOP_WAIT_S = 300.0
RETRIES = 2
BACKOFF_S = 60.0
FIRST_POOLS = 3
DAY_S = 86_400
RESET_PULL_S = 22 * 60
RESET_AFTER_S = 60


def reset_hold(now: float, hour: int, pulls: int) -> int | None:
    after = now - RESET_AFTER_S
    reset = int(after // DAY_S * DAY_S) + hour * 3600
    if reset <= after:
        reset += DAY_S
    return reset if now > reset - pulls * RESET_PULL_S else None


def utc(seconds: float) -> str:
    return datetime.datetime.fromtimestamp(seconds, datetime.timezone.utc).strftime("%H:%M")


@dataclass
class Job:
    number: int
    boss: str
    scenario: str
    raid: str
    pools: list[str]
    diff: str
    pulls: int
    cap: int
    head: str
    label: str = ""
    quota: int | None = None
    trial: bool = False
    head_sha: str = ""
    head_time: datetime.datetime | None = None
    corpus: Corpus | None = None
    ledger: Ledger | None = None
    state: State | None = None
    pulled: dict[str, int] = field(default_factory=dict)
    failed: str | None = None
    cut: str | None = None
    reported: bool = False
    tried: list[str] = field(default_factory=list)
    misses: dict[str, int] = field(default_factory=dict)
    last_miss: str = ""
    skipped: dict[str, str] = field(default_factory=dict)
    reached_pull: bool = False

    @property
    def name(self) -> str:
        return f"job {self.number} ({' '.join(part for part in (self.label, self.boss, self.diff) if part)})"

    @functools.cached_property
    def designs(self) -> dict[str, list[str]]:
        return by_design(self.pools)

    def valid(self, pool: str) -> int:
        return len(self.ledger.counted(pool, self.head_time))

    def first_pools_missed(self) -> bool:
        first = self.tried[:FIRST_POOLS]
        return not self.reached_pull and len(first) == FIRST_POOLS and all(pool in self.misses for pool in first)

    def skip_notes(self) -> list[str]:
        return [f"{pool} skipped: {self.skipped[pool]}" for pool in self.pools if pool in self.skipped]

    def wants(self, pool: str, held: set[str] | frozenset[str] = frozenset()) -> int:
        """How many pulls to ask DC for on `pool` now, 0 once the pool is done for this job. `held` are the
        pools running this job, or about to."""
        if self.failed or pool in self.skipped or self.first_pools_missed():
            return 0
        valid, pulled = self.valid(pool), self.pulled.get(pool, 0)
        if valid >= self.pulls or pulled >= self.cap or not self.room(pool, held):
            return 0
        return min(self.pulls - valid, self.cap - pulled)

    def room(self, pool: str, held: set[str] | frozenset[str]) -> bool:
        if self.quota is None:
            return True
        mine = [name for name in self.designs.get(composition(pool), []) if name not in self.skipped]
        taken = sum(1 for name in mine if name in held or self.valid(name) >= self.pulls)
        return taken < min(self.quota, len(mine))


def _text(entry: dict, key: str, where: str, default: str | None = None) -> str:
    value = entry.get(key, default)
    if not isinstance(value, str) or not value.strip():
        raise ValueError(f"{where}: {key} must be a non-empty string")
    return value.strip()


def _count(entry: dict, key: str, where: str, default: int) -> int:
    value = entry.get(key, default)
    # JSON true is an int to Python
    if isinstance(value, bool) or not isinstance(value, int) or value < 1:
        raise ValueError(f"{where}: {key} must be a whole number of at least 1")
    return value


def parse_jobs(data, default_head: str) -> list[Job]:
    if not isinstance(data, list) or not data:
        raise ValueError("a jobs file holds a non-empty JSON list of jobs")
    jobs = []
    for number, entry in enumerate(data, 1):
        where = f"job {number}"
        if not isinstance(entry, dict):
            raise ValueError(f"{where} is not a JSON object")
        unknown = sorted(set(entry) - set(FIELDS))
        if unknown:
            raise ValueError(f"{where}: unknown field {', '.join(unknown)}; a job takes {', '.join(FIELDS)}")
        boss = _text(entry, "boss", where)
        scenario = _text(entry, "scenario", where)
        if len(scenario.split()) != 1:
            raise ValueError(f"{where}: scenario must be one DC token")
        raid = entry.get("raid")
        if raid not in dc.RAIDS:
            raise ValueError(f"{where}: raid must be one of {', '.join(dc.RAIDS)}")
        pools = entry.get("pools", pool_names(raid))
        if not isinstance(pools, list) or not pools or \
                not all(isinstance(pool, str) and dc.valid_pool(pool) for pool in pools):
            raise ValueError(f"{where}: pools must be a non-empty list of pool names, each a lowercase letter "
                             "then up to 5 lowercase letters or digits")
        if len(set(pools)) != len(pools):
            raise ValueError(f"{where}: a pool is named twice")
        diff = entry.get("diff", DEFAULT_DIFF[raid])
        if diff not in dc.DIFFS:
            raise ValueError(f"{where}: diff must be one of {', '.join(dc.DIFFS)}")
        if refusal := diff_refusal(raid, diff):
            raise ValueError(f"{where}: {refusal}")
        pulls = _count(entry, "pulls", where, 1)
        cap = _count(entry, "cap", where, 2)
        if cap < pulls:
            raise ValueError(f"{where}: cap {cap} can't be below pulls {pulls}")
        label = entry.get("label", "")
        if not isinstance(label, str):
            raise ValueError(f"{where}: label must be a string")
        trial = entry.get("trial", False)
        if not isinstance(trial, bool):
            raise ValueError(f"{where}: trial must be true or false")
        jobs.append(Job(number, boss, scenario, raid, list(pools), diff, pulls, cap,
                        _text(entry, "head", where, default_head), label.strip(),
                        None if "pools" in entry else design_quota(pools), trial))
    return jobs


def load_jobs(path: str | pathlib.Path, default_head: str) -> list[Job]:
    try:
        # PowerShell 5.1 writes UTF-8 with a BOM, json.loads chokes on it
        data = json.loads(pathlib.Path(path).read_text(encoding="utf-8-sig"))
    except json.JSONDecodeError as exc:
        raise ValueError(f"{path} is not valid JSON: {exc}") from None
    return parse_jobs(data, default_head)


@dataclass
class Flight:
    run_id: str
    job: Job
    pool: str
    ended_at: float | None = None


class Window:
    """Runs the jobs to the end. Each job needs its corpus, ledger, state, head and pulled filled in."""

    def __init__(self, jobs: list[Job], max_raids: int, deps, read_records: Callable[[], list[dict]],
                 crashed: Callable[[], bool], settle_s: float, poll_s: float = POLL_S,
                 job_done: Callable[[Job], None] | None = None, stop_file: pathlib.Path | None = None,
                 reset_hour: int | None = None):
        self.jobs = jobs
        self.max_raids = max_raids
        self.deps = deps
        self.read_records = read_records
        self.crashed = crashed
        self.settle_s = settle_s
        self.poll_s = poll_s
        self.job_done = job_done
        self.stop_file = stop_file
        self.stop_seen: str | None = None
        self.reset_hour = reset_hour
        self.resets_waited: set[int] = set()
        self.flights: dict[str, Flight] = {}
        self.resting: dict[str, float] = {}
        self.most_in_flight = 0
        self.notes: list[str] = []
        self._down_since: float | None = None

    def say(self, text: str) -> None:
        print(text, file=self.deps.log, flush=True)

    def going(self) -> list[Flight]:
        return [flight for flight in self.flights.values() if flight.ended_at is None]

    @staticmethod
    def names(flights: list[Flight]) -> str:
        return ", ".join(f"{flight.run_id} ({flight.job.name} on {flight.pool})" for flight in flights)

    def run(self) -> None:
        try:
            self.refresh(self.read_records())
            while True:
                self.start_free_pools()
                self.report_finished()
                if not self.flights:
                    if all(job.reported for job in self.jobs):
                        return
                    self.deps.sleep(self.poll_s)
                    continue
                self.poll()
                if not self.collect():
                    self.deps.sleep(self.poll_s)
        except BaseException:
            self.stop_all()
            raise

    def refresh(self, records: list[dict]) -> None:
        for job in self.jobs:
            job.ledger.load(records)

    def stopping(self) -> bool:
        if self.stop_seen is None and self.stop_file is not None and self.stop_file.exists():
            self.stop_seen = f"No new run started once `{self.stop_file}` appeared, so this job got fewer pulls " \
                             "than it asked for."
            self.say(f"{self.stop_file} appeared: starting no new runs, {len(self.going())} going finish")
            self.notes.append(f"The window started no new runs once `{self.stop_file}` appeared.")
        return self.stop_seen is not None

    def waits_for_reset(self, job: Job, count: int) -> bool:
        if self.reset_hour is None:
            return False
        now = self.deps.now()
        reset = reset_hold(now, self.reset_hour, count)
        if reset is None:
            return False
        if reset not in self.resets_waited:
            self.resets_waited.add(reset)
            until = utc(reset + RESET_AFTER_S)
            self.say(f"{job.name}: no run that could still be pulling at the instance reset at {utc(reset)} UTC "
                     f"starts until {until} UTC")
            self.notes.append(f"Runs that could still be pulling at the instance reset at {utc(reset)} UTC waited, "
                              f"the first from {utc(now)}, until {until} UTC.")
        return True

    def runs_of(self, job: Job) -> int:
        return sum(1 for flight in self.flights.values() if flight.job is job)

    def held(self, job: Job) -> set[str]:
        return {flight.pool for flight in self.flights.values() if flight.job is job}

    def finished(self, job: Job) -> bool:
        if self.runs_of(job):
            return False
        return bool(job.failed) or not any(job.wants(pool) for pool in job.pools) or self.stop_seen is not None

    def report_finished(self) -> None:
        for job in self.jobs:
            if job.failed is None and job.first_pools_missed() and not self.runs_of(job):
                self.fail(job, f"each of its first {FIRST_POOLS} pools ({', '.join(job.tried[:FIRST_POOLS])}) failed "
                               f"before a pull and no run of it reached one; the last: {job.last_miss}")
            if not job.reported and self.finished(job):
                job.reported = True
                if self.stop_seen and any(job.wants(pool) for pool in job.pools):
                    job.cut = self.stop_seen
                if self.job_done:
                    self.job_done(job)

    def plan(self) -> list[tuple[Job, str, int]]:
        """(job, pool, pulls) to start now: each free pool to the earliest job that wants it, jobs in
        order, until the raid cap is reached. A pool is free once its run has left status and its rest after
        a failed try is over; the job that ran it waits until that run is read, the other jobs don't."""
        if self.stopping():
            return []
        now = self.deps.clock()
        resting = {pool for pool, until in self.resting.items() if until > now}
        taken = {flight.pool for flight in self.going()} | resting
        unread = {(id(flight.job), flight.pool) for flight in self.flights.values() if flight.ended_at is not None}
        room = self.max_raids - len(self.going())
        starts: list[tuple[Job, str, int]] = []
        for job in self.jobs:
            held = self.held(job)
            for pool in job.pools:
                if len(starts) >= room:
                    return starts
                if pool in taken or (id(job), pool) in unread:
                    continue
                count = job.wants(pool, held)
                if count and not self.waits_for_reset(job, count):
                    taken.add(pool)
                    held.add(pool)
                    starts.append((job, pool, count))
        return starts

    def start_free_pools(self) -> None:
        started = 0
        while started < START_BATCH and (starts := self.plan()):
            for job, pool, count in starts[:START_BATCH - started]:
                if job.wants(pool, self.held(job)):
                    before = len(self.flights)
                    self.start(job, pool, count)
                    started += len(self.flights) - before

    def start(self, job: Job, pool: str, count: int) -> None:
        command = dc.start_command(job.scenario, pool, job.diff, count)
        if pool not in job.tried:
            job.tried.append(pool)
        try:
            run_id = dc.start_run(self.deps.call, command, self.deps.clock, self.deps.sleep,
                                  (soap.SoapUnavailable,))
        except dc.DriverOffline as exc:
            raise Stop(f"the DC test driver never got online: {exc}") from None
        except dc.StartRefused as exc:
            self.missed(job, pool, f"DC refused `{command}`: {exc}")
            return
        self.flights[run_id] = Flight(run_id, job, pool)
        self.most_in_flight = max(self.most_in_flight, len(self.going()))
        self.say(f"{job.name}: {run_id} started on {pool} for up to {count} pull(s)")

    def fail(self, job: Job, reason: str) -> None:
        if job.failed is None:
            job.failed = reason
            self.say(f"{job.name} failed, its other pools stop taking it: {reason}")

    def rest(self, pool: str, seconds: float) -> None:
        self.resting[pool] = max(self.resting.get(pool, 0.0), self.deps.clock() + seconds)

    def missed(self, job: Job, pool: str, reason: str) -> None:
        if job.failed:
            return
        held = job.first_pools_missed()
        misses = job.misses[pool] = job.misses.get(pool, 0) + 1
        job.last_miss = reason
        if misses > RETRIES:
            self.rest(pool, BACKOFF_S)
            job.skipped[pool] = f"{misses} tries failed before a pull, the last: {reason}"
            self.say(f"{job.name}: skips {pool} after {job.skipped[pool]}")
            if all(name in job.skipped for name in job.pools):
                self.fail(job, f"every pool was skipped, {pool} after {job.skipped[pool]}")
                return
        else:
            wait = BACKOFF_S * misses
            self.rest(pool, wait)
            self.say(f"{job.name}: {pool} rests {wait:.0f} s, then retry {misses} of {RETRIES}: {reason}")
        if not held and job.first_pools_missed() and self.runs_of(job):
            self.say(f"{job.name}: each of its first {FIRST_POOLS} pools failed before a pull, so it starts no new "
                     f"run until its {self.runs_of(job)} other run(s) are read")

    def poll(self) -> None:
        """Mark every run that left .dc test status as ended."""
        going = self.going()
        if not going:
            return
        try:
            status = self.deps.call(dc.STATUS_COMMAND)
        except soap.SoapUnavailable as exc:
            now = self.deps.clock()
            if self._down_since is None:
                self._down_since = now
            if now - self._down_since >= DOWN_AFTER_S:
                raise Stop(f"the worldserver stopped answering during {', '.join(f.run_id for f in going)}: "
                           f"{exc}; it may have crashed") from None
            return
        self._down_since = None
        now = self.deps.clock()
        for flight in going:
            if not dc.run_active(status, flight.run_id):
                flight.ended_at = now

    def collect(self) -> bool:
        """Read in every ended run whose traces have had time to close. True when any was read."""
        now = self.deps.clock()
        due = [flight for flight in self.flights.values()
               if flight.ended_at is not None and now - flight.ended_at >= self.settle_s]
        if not due:
            return False
        records = self.read_records()
        runs = {flight.run_id: dc.find_run(records, flight.run_id) for flight in due}
        found = [(flight, runs[flight.run_id]) for flight in due if runs[flight.run_id]]
        lost = [flight for flight in due if not runs[flight.run_id] and now - flight.ended_at >= RECORD_WAIT_S]
        if not found and not lost:
            return False
        if lost and self.crashed():
            raise Stop(f"{', '.join(flight.run_id for flight in lost)} left .dc test status without a record "
                       "and the worldserver restarted meanwhile: it crashed")

        self.refresh(records)
        for flight, run in found:
            del self.flights[flight.run_id]
            self.judge(flight, run, self.take(flight, run))
        for flight in lost:
            del self.flights[flight.run_id]
            self.missed(flight.job, flight.pool, f"{flight.run_id} on {flight.pool} left .dc test status without "
                                                 "a record in DC's run log")
        return True

    def take(self, flight: Flight, run: dc.Run) -> list[PullRow]:
        job = flight.job
        run.pool = run.pool or flight.pool
        rows = rows_for_run("test", run, job.corpus)
        job.state.runs.append(("test", run))
        job.state.rows += rows
        job.pulled[flight.pool] = job.pulled.get(flight.pool, 0) + len(rows)
        self.say(f"{job.name}: {run.run_id} on {flight.pool} ended {run.result or '?'} with {len(rows)} pull(s)")
        return rows

    def judge(self, flight: Flight, run: dc.Run, rows: list[PullRow]) -> None:
        job = flight.job
        if not rows:
            reason = f": {run.fail_reason}" if run.fail_reason else ""
            self.missed(job, flight.pool, f"{run.run_id} on {flight.pool} ended {run.result or 'without a verdict'} "
                                          f"without a pull{reason}")
            return
        job.reached_pull = True
        built = [row.trace.built for row in rows if row.trace and row.trace.built]
        if not any(when < job.head_time for when in built):
            return
        # any job whose head is newer than this build would just burn a round per pool finding the same
        oldest = min(built)
        for other in self.jobs:
            if other.head_time > oldest and other.failed is None:
                self.fail(other, f"the running build predates {other.head_sha}, so none of its pulls can count")
                for going in self.going():
                    if going.job is other:
                        self.stop(going)

    def stop(self, flight: Flight) -> None:
        try:
            self.deps.call(dc.stop_command(flight.run_id))
            self.say(f"{flight.job.name}: stopped {flight.run_id} on {flight.pool}")
        except Exception as exc:
            self.say(f"{flight.job.name}: could not stop {flight.run_id} on {flight.pool}: {exc}")

    def stop_all(self) -> None:
        """Stop every run still going and wait for them to leave status, so the lock is released on a quiet
        server; then read in whatever ended. Best effort, since SOAP may be what failed."""
        try:
            going = self.going()
            for flight in going:
                self.stop(flight)
            deadline = self.deps.clock() + STOP_WAIT_S
            unread = ""
            while going:
                try:
                    status = self.deps.call(dc.STATUS_COMMAND)
                except Exception as exc:
                    unread = f" (status unreadable: {exc})"
                    break
                for flight in going:
                    if not dc.run_active(status, flight.run_id):
                        flight.ended_at = self.deps.clock()
                going = self.going()
                if not going or self.deps.clock() >= deadline:
                    break
                self.deps.sleep(self.poll_s)
            if going:
                self.notes.append(f"Not seen to leave .dc test status when the window gave up the server{unread}: "
                                  + self.names(going) + ".")
            records = self.read_records()
            for corpus in {id(flight.job.corpus): flight.job.corpus for flight in self.flights.values()}.values():
                corpus.rescan()
            for flight in list(self.flights.values()):
                run = dc.find_run(records, flight.run_id) if flight.ended_at is not None else None
                if run is not None:
                    del self.flights[flight.run_id]
                    self.take(flight, run)
            unrecorded = [flight for flight in self.flights.values() if flight.ended_at is not None]
            if unrecorded:
                self.notes.append("Ended with no record in DC's run log when the window gave up the server: "
                                  + self.names(unrecorded) + ".")
        except Exception as exc:
            self.say(f"while stopping the window: {type(exc).__name__}: {exc}")
