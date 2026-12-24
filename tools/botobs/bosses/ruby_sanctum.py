#!/usr/bin/env python3
"""Views every Ruby Sanctum reader shares: phase steps, who held a dragon, deaths by phase, cheats.

Not a reader of its own: `baltharus_the_warborn.py`, `saviana_ragefire.py`, `general_zarithrian.py` and
`halion.py` build on it. Every phase and holder comes off the encounter's own probes.
"""
from __future__ import annotations

import collections
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.obsidian_sanctum import is_pull, pull_end, show_banner, values_by_bot  # noqa: E402, F401
from raidobs.encounter import prefix_matches_boss  # noqa: E402
from raidobs.probes import latch_spans  # noqa: E402
from raidobs.trace import Trace, cheat_uses, clock, combat_deaths  # noqa: E402

NOBODY = "0"


def who(trace: Trace, guid: int) -> str:
    return f"{trace.name(guid)} ({trace.role(guid)})" + (" human" if guid in trace.humans else "")


def steps(trace: Trace, key: str) -> list[tuple[str, int, int]]:
    return latch_spans(trace, key, pull_end(trace))


def value_at(spans: list[tuple[str, int, int]], when: int) -> str:
    return next((value for value, start, _ in reversed(spans) if start <= when), "-")


def overlap(first: tuple[int, int], second: tuple[int, int]) -> int:
    return max(0, min(first[1], second[1]) - max(first[0], second[0]))


def aura_spans(trace: Trace, spell: int) -> dict[int, list[tuple[int, int]]]:
    spans: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    held: dict[int, int] = {}
    for rec in trace.of("aura"):
        if rec.get("sp") != spell:
            continue
        guid = rec.get("d")
        if not rec.get("r"):
            held.setdefault(guid, rec["t"])
        elif guid in held:
            spans[guid].append((held.pop(guid), rec["t"]))
    for guid, start in held.items():
        spans[guid].append((start, pull_end(trace)))
    return dict(spans)


def killing_blow(trace: Trace, death: dict) -> str:
    rewind = sorted((row for row in death.get("rewind") or [] if len(row) >= 3), key=lambda row: row[0])
    if rewind:
        return f"{trace.spell(rewind[-1][2])} from {trace.name(rewind[-1][1])}"
    if death.get("blow"):
        return f"a blow from {trace.name(death['blow'][0])}"
    return f"no blow recorded, cause {death.get('cause', '?')}"


def death_rows(trace: Trace, phase_key: str, names: dict[str, str]) -> list[dict]:
    phases = steps(trace, phase_key)
    rows = []
    for death in combat_deaths(trace):
        phase = value_at(phases, death["t"])
        rows.append({"t": death["t"], "guid": death.get("g"), "phase": names.get(phase, phase),
                     "blow": killing_blow(trace, death)})
    return rows


def show_phases(trace: Trace, key: str, names: dict[str, str]) -> None:
    spans = steps(trace, key)
    if not spans:
        print(f"phases: no {key} note")
        return
    print("phases: " + ", ".join(f"{names.get(value, value)} {clock(start)}-{clock(stop)}"
                                 for value, start, stop in spans))


def holder_seconds(trace: Trace, key: str) -> collections.Counter:
    held: collections.Counter = collections.Counter()
    for value, start, stop in steps(trace, key):
        held[int(value)] += stop - start
    return held


def show_holders(trace: Trace, key: str, label: str) -> None:
    held = holder_seconds(trace, key)
    if not held:
        print(f"{label}: no {key} note")
        return
    print(f"{label}: " + ", ".join(f"{who(trace, guid) if guid else 'nobody'} {span / 1000:.1f} s"
                                   for guid, span in held.most_common()))
    loose = [(int(value), start, stop) for value, start, stop in steps(trace, key)
             if value != NOBODY and trace.role(int(value)) != "tank"]
    for guid, start, stop in loose:
        print(f"  {clock(start)}  on {who(trace, guid)} for {(stop - start) / 1000:.1f} s")


def show_deaths(trace: Trace, phase_key: str, names: dict[str, str]) -> None:
    rows = death_rows(trace, phase_key, names)
    if not rows:
        print("deaths: none")
        return
    first = rows[0]
    print(f"deaths: {len(rows)}, the first at {clock(first['t'])} in {first['phase']} to {first['blow']}")
    print("  by blow: " + ", ".join(f"{blow} x{count}" for blow, count in
                                   collections.Counter(row["blow"] for row in rows).most_common()))
    for row in rows:
        print(f"  {clock(row['t'])}  {who(trace, row['guid'])} in {row['phase']}: {row['blow']}")


def show_cheats(trace: Trace, encounter: str) -> None:
    rows = sorted(((key, entry) for key, entry in cheat_uses(trace).items()
                   if prefix_matches_boss(key.partition(".")[0], encounter)),
                  key=lambda row: (row[1]["first"], row[0]))
    if not rows:
        print("cheats: none noted")
        return
    print(f"cheats: {len(rows)} kind(s), {sum(entry['n'] for _, entry in rows)} use(s)")
    for key, entry in rows:
        by = ", ".join(f"{trace.name(guid)} {uses}" for guid, uses in
                       sorted(entry["bots"].items(), key=lambda item: (-item[1], trace.name(item[0]))))
        print(f"  {key}  {entry['n']} use(s) from {clock(entry['first'])}  by {by}")
