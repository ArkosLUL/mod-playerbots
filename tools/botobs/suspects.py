#!/usr/bin/env python3
"""List what silently went wrong over several pulls of a boss: bots under the floor, bots two movers
send back and forth, and notes that flicker.

    suspects.py <trace.ndjson> ...       one section per boss the traces fought
    suspects.py --shown 20 <trace> ...   more rows per kind
    suspects.py --json <trace> ...       the same findings for a program

The window report ends with this over its counted pulls.
"""
from __future__ import annotations

import argparse
import json
import os
import pathlib
import sys
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor

from raidobs.suspects import EVENTS, merge, render, suspects
from raidobs.trace import Trace


def read(path: pathlib.Path) -> dict:
    return suspects(Trace(path, EVENTS))


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("traces", nargs="+", type=pathlib.Path)
    parser.add_argument("--shown", type=int, default=6)
    parser.add_argument("--json", action="store_true")
    parser.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 1))
    args = parser.parse_args()

    with ProcessPoolExecutor(max(1, min(args.jobs, len(args.traces)))) as pool:
        pulls = list(pool.map(read, args.traces))
    bosses = defaultdict(list)
    for pull in pulls:
        bosses[pull["boss"]].append(pull)
    if args.json:
        print(json.dumps({boss: merge(mine) for boss, mine in bosses.items()}, indent=1))
        return 0
    for boss, mine in bosses.items():
        print(f"## Silent failures: {boss or 'unknown boss'}, {len(mine)} pull(s)\n\n{render(merge(mine), len(mine), args.shown)}\n")
    return 0


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.exit(main())
