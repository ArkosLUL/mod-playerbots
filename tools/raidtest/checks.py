#!/usr/bin/env python3
"""Rank the guide checks a boss's pulls failed by what each failure cost.

    checks.py <report.md> ...       the counted pulls of one boss's reports
    checks.py --jobs 4 <report.md>  read four pulls at once (default 1 while raids run, else 8)

A cost is measured where the boss reader has check_costs(trace): damage lost per check, given in seconds of the
pull. Without one, a check is only compared between the pulls that failed it and the pulls that held it.
"""
from __future__ import annotations

import argparse
import importlib
import os
import pathlib
import re
import sys
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor
from dataclasses import dataclass, field

from pulls import LOG_ROOT, Trace, TraceFacts, boss_reader, read_facts
from raidobs.checks import FAIL, NONE, guide_checks, has_checks
from score import cell, meets_done_rule, middle, minutes, newest_build, table
from server import LOCK_DIR

TITLE = re.compile(r"^# Raid test: (\S+) (\S+)", re.MULTILINE)
COUNTED = re.compile(r"^\| \d+ \| (\S+)(?: \(\w\))? \|.*\| counts \| (\S+\.ndjson) \|$", re.MULTILINE)
SIDE_MIN = 5
BELOW_NORMAL = 0x00004000


@dataclass
class Read:
    facts: TraceFacts
    verdicts: dict[str, str]
    seconds: dict[str, float]


@dataclass
class Check:
    name: str
    failing: list[Read] = field(default_factory=list)
    holding: list[Read] = field(default_factory=list)

    def cleared(self, boss: str, side: list[Read]) -> float:
        return sum(meets_done_rule(boss, read.facts) for read in side) / len(side)

    def gap(self, boss: str) -> float | None:
        if min(len(self.failing), len(self.holding)) < SIDE_MIN:
            return None
        return self.cleared(boss, self.holding) - self.cleared(boss, self.failing)

    @property
    def cost_s(self) -> float | None:
        return middle(read.seconds.get(self.name) for read in self.failing)


def low_priority() -> None:
    if os.name == "nt":
        import ctypes
        ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), BELOW_NORMAL)
    else:
        os.nice(10)


def read_pull(boss: str, path: pathlib.Path) -> Read:
    reader = importlib.import_module(f"bosses.{boss_reader(boss).stem}")
    trace = Trace(path)
    facts = read_facts(path)
    lost = reader.check_costs(trace) if hasattr(reader, "check_costs") else {}
    dealt, ms = facts.damage.get("dealt", 0), facts.damage.get("ms", 0)
    seconds = {name: ms / 1000 * damage / (dealt + damage) for name, damage in lost.items() if dealt + damage}
    return Read(facts, guide_checks(reader, trace), seconds)


def checks_of(reads: list[Read]) -> list[Check]:
    out: dict[str, Check] = {}
    for read in reads:
        for name, verdict in read.verdicts.items():
            check = out.setdefault(name, Check(name))
            if verdict != NONE:
                (check.failing if verdict == FAIL else check.holding).append(read)
    return [check for check in out.values() if check.failing]


def ranked(checks: list[Check], boss: str) -> list[Check]:
    def key(check: Check) -> tuple:
        cost, gap = check.cost_s, check.gap(boss)
        return cost is None, -(cost or 0), gap is None, -(gap or 0), -len(check.failing)

    return sorted(checks, key=key)


def render(boss: str, diff: str, reads: list[Read]) -> str:
    checks = ranked(checks_of(reads), boss)
    lines = [f"## Failed checks by cost: {boss} {diff}, {len(reads)} pulls\n"]
    if not checks:
        return "\n".join([*lines, "No pull failed a check."])
    lines.append("Measured cost: the seconds of the pull the failure took, an upper limit, median of the pulls that failed "
                 "it. The two comparisons are leads, not costs: a pull already falling apart fails checks too. "
                 f"They need {SIDE_MIN} pulls on each side. A check without a measured cost is not a harmless one.\n")
    rows = []
    for check in checks:
        clears = times = "-"
        if check.gap(boss) is not None:
            clears = f"{check.cleared(boss, check.failing):.0%} / {check.cleared(boss, check.holding):.0%}"
            pace = [middle(read.facts.duration_ms for read in side if read.facts.outcome == "kill")
                    for side in (check.failing, check.holding)]
            times = f"{minutes(pace[0])} / {minutes(pace[1])}"
        cost = "not measured" if check.cost_s is None else f"{check.cost_s:.1f} s"
        rows.append([cell(check.name), f"{len(check.failing)} of {len(check.failing) + len(check.holding)}", cost, clears,
                     times])
    return "\n".join([*lines, *table(["check", "pulls failing it", "measured cost", "clear rate, failing / holding",
                                      "kill time, failing / holding"], rows)])


def pulls_in(text: str) -> list[tuple[str, str]]:
    return COUNTED.findall(text)


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("reports", nargs="+", type=pathlib.Path)
    parser.add_argument("--jobs", type=int, default=1 if LOCK_DIR.exists() else min(8, os.cpu_count() or 1))
    parser.add_argument("--traces", type=pathlib.Path, default=LOG_ROOT)
    args = parser.parse_args(argv)

    wanted: dict[tuple[str, str], dict[str, str]] = defaultdict(dict)
    for report in args.reports:
        text = report.read_text(encoding="utf-8")
        title = TITLE.search(text)
        if not title:
            print(f"{report} is no raid test report of one boss", file=sys.stderr)
            return 2
        wanted[title.groups()].update({trace: pool for pool, trace in pulls_in(text)})
    failed = 0
    with ProcessPoolExecutor(max(1, args.jobs), initializer=low_priority) as pool:
        for (boss, diff), traces in wanted.items():
            reader = boss_reader(boss)
            if reader is None or not has_checks(importlib.import_module(f"bosses.{reader.stem}")):
                print(f"{boss} has no guide checks.\n")
                continue
            going = {name: pool.submit(read_pull, boss, args.traces / name) for name in traces}
            reads = []
            for name, future in going.items():
                try:
                    reads.append((traces[name], future.result()))
                except Exception as exc:
                    failed += 1
                    print(f"could not read {name}: {type(exc).__name__}: {exc}", file=sys.stderr)
            newest = {id(facts) for _, facts in newest_build([(pool_name, read.facts) for pool_name, read in reads])}
            print(render(boss, diff, [read for _, read in reads if id(read.facts) in newest]) + "\n")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.exit(main(sys.argv[1:]))
