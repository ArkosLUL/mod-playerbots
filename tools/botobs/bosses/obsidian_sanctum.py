#!/usr/bin/env python3
"""Views every Obsidian Sanctum reader shares: banner, probe check, deaths, per-key value tallies.

Not a reader of its own: `sartharion.py`, `tenebron.py`, `shadron.py` and `vesperon.py` build on it.
Every section reads the encounter's probes; none re-derives what the C++ already decided.
"""
from __future__ import annotations

import collections
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.probes import emitted_keys, holder_spans, latch_spans, silent_keys  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, notes, roster_guids  # noqa: E402
from raidobs.validity import DIFFICULTY  # noqa: E402

OS_MAP = 615
OPENER_KEY = "os.opener"


def pull_end(trace: Trace) -> int:
    ends = trace.of("end")
    if ends:
        return ends[-1]["t"]
    return trace.records[-1].get("t", 0) if trace.records else 0


def size_label(trace: Trace) -> str:
    return DIFFICULTY.get(trace.header.get("diff"), f"difficulty {trace.header.get('diff')}")


def outcome(trace: Trace) -> str:
    ends = trace.of("end")
    return ends[-1].get("out", "?") if ends else "no end record"


def missing_probes(trace: Trace, encounter: str, probe_keys) -> list[str]:
    emitted = emitted_keys(trace)
    declared = {key for key, _, _ in silent_keys(emitted, encounter)}
    return sorted(declared | {key for key in probe_keys if key not in emitted})


def show_banner(trace: Trace, encounter: str, title: str, probe_keys) -> bool:
    found = encounter_of(trace)
    print(f"{found} {size_label(trace)}  {outcome(trace)} at {clock(pull_end(trace))}  "
          f"{len(combat_deaths(trace))} death(s)")
    if found != encounter:
        print(f"  not a {title} pull, every section below reads empty")
        return False

    humans = sorted(trace.humans & roster_guids(trace), key=trace.name)
    if humans:
        print("humans: " + ", ".join(f"{trace.name(guid)} ({trace.role(guid)})" for guid in humans))
    gone = missing_probes(trace, encounter, probe_keys)
    print(f"probes absent from this trace: {', '.join(gone)}" if gone else f"all {encounter}.* probes present")
    return True


def is_pull(trace: Trace, encounter: str) -> bool:
    return encounter_of(trace) == encounter


def values_by_bot(trace: Trace, key: str) -> dict[int, list[tuple[str, int, int]]]:
    return holder_spans(trace, key, pull_end(trace))


def value_tally(trace: Trace, key: str) -> collections.Counter:
    tally: collections.Counter = collections.Counter()
    for spans in values_by_bot(trace, key).values():
        for value in {value for value, _, _ in spans}:
            tally[value] += 1
    return tally


def value_kind(value: str) -> str:
    head = value.split(" ", 1)[0]
    return "guid" if head.isdigit() else head


def latch_first(trace: Trace, key: str, value: str = "1") -> int | None:
    for held, start, _ in latch_spans(trace, key, pull_end(trace)):
        if held == value:
            return start
    return None


def members_of(trace: Trace, key: str) -> list[int]:
    return sorted({rec.get("g") for rec in notes(trace, key) if str(rec.get("txt")) == "1"}, key=trace.name)


def death_rows(trace: Trace) -> list[dict]:
    return [{"t": death["t"], "guid": death.get("g"), "killer": death.get("killer")}
            for death in combat_deaths(trace)]


def show_tally(trace: Trace, key: str, label: str) -> None:
    tally = value_tally(trace, key)
    if not tally:
        print(f"{label}: no {key} note")
        return
    print(f"{label}: " + ", ".join(f"{value} {count}" for value, count in tally.most_common()))


def show_targets(trace: Trace, key: str) -> None:
    by_bot = values_by_bot(trace, key)
    if not by_bot:
        print(f"targets: no {key} note")
        return
    kinds: collections.Counter = collections.Counter()
    for spans in by_bot.values():
        for value, _, _ in spans:
            kinds[value_kind(value)] += 1
    print(f"targets: {len(by_bot)} bot(s) sent; picks by branch: "
          + ", ".join(f"{kind} {count}" for kind, count in kinds.most_common()))


def show_opener(trace: Trace) -> None:
    show_tally(trace, OPENER_KEY, "opener")


def show_deaths(trace: Trace) -> None:
    rows = death_rows(trace)
    if not rows:
        print("deaths: none")
        return
    print(f"deaths: {len(rows)}")
    for row in rows:
        killer = trace.name(row["killer"]) if row["killer"] else "?"
        print(f"  {clock(row['t'])}  {trace.name(row['guid'])} ({trace.role(row['guid'])}) by {killer}")
