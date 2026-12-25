#!/usr/bin/env python3
"""Which movement rules made the bots walk, and which of those walks they needed.

    walks.py <trace.ndjson> ...             the rules over these pulls of one boss
    walks.py <report.md> ...                the same over the counted pulls of its reports
    walks.py <trace.ndjson> --rule "<rule>" each walk of one rule

A walk is judged by standing still, see raidobs/walks.py.
"""
from __future__ import annotations

import argparse
import os
import pathlib
import sys
from concurrent.futures import ProcessPoolExecutor

from checks import pulls_in
from pulls import LOG_ROOT, Trace, fought_until, hook_reader, read_facts
from raidobs.corpus import low_priority
from raidobs.walks import VERDICTS, judge_of, rule_rows, share, show_walks
from score import cell, table, walk_lines
from server import LOCK_DIR

REASONS_SHOWN = 3


def rule_table(pulls: list[dict]) -> list[str]:
    rows = []
    for row in rule_rows(pulls):
        total = row["verdicts"].total()
        why = ", ".join(f"{cell(name)} {share(ms, total):.0%}" for name, ms in row["why"].most_common(REASONS_SHOWN))
        rows.append([cell(row["rule"]), row["role"], f"{row['walks'] / len(pulls):.0f}",
                     f"{row['yards'] / row['walks']:.1f}", f"{total / len(pulls) / 1000:.0f}",
                     *(f"{share(row['verdicts'][verdict], total):.0%}" for verdict in VERDICTS),
                     f"{row['lost'] / len(pulls) / 1000:.0f}", why or "-"])
    return table(["rule", "role", "walks a pull", "yards a walk", "s a pull", *VERDICTS, "casting s lost", "needed for"],
                 rows)


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("files", nargs="+", type=pathlib.Path)
    parser.add_argument("--rule", help="list each walk of one rule, one trace only")
    parser.add_argument("--jobs", type=int, default=1 if LOCK_DIR.exists() else min(8, os.cpu_count() or 1))
    parser.add_argument("--traces", type=pathlib.Path, default=LOG_ROOT)
    args = parser.parse_args(argv)

    paths = []
    for path in args.files:
        paths += [path] if path.suffix == ".ndjson" else \
            [args.traces / trace for _, trace in pulls_in(path.read_text(encoding="utf-8"))]
    if args.rule is not None:
        if len(paths) != 1:
            print("--rule reads one trace", file=sys.stderr)
            return 2
        trace = Trace(paths[0])
        facts = read_facts(paths[0])
        stop_ms = fought_until(facts.outcome, facts.death_rows, facts.duration_ms or 0)
        show_walks(judge_of(hook_reader(facts.encounter), trace, stop_ms), args.rule)
        return 0
    with ProcessPoolExecutor(max(1, args.jobs), initializer=low_priority) as pool:
        read = list(pool.map(read_facts, paths))
    bosses = {facts.encounter for facts in read}
    if len(bosses) != 1:
        print(f"these pulls are of {len(bosses)} bosses: {', '.join(sorted(bosses))}", file=sys.stderr)
        return 2
    walking = [facts.walking for facts in read if facts.walking]
    if not walking:
        print("No walking to read.")
        return 0
    print("\n".join([f"## Walks: {bosses.pop()}", *walk_lines(read), "", "Every rule, shares of its walking time:\n",
                     *rule_table(walking)]))
    return 0


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.exit(main(sys.argv[1:]))
