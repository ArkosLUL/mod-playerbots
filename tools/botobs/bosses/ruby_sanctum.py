#!/usr/bin/env python3
"""Views the Ruby Sanctum readers share: phase steps, who held what, places, targets, deaths, cheats.

Not a reader of its own: `baltharus_the_warborn.py`, `saviana_ragefire.py`, `general_zarithrian.py`,
`halion.py` and `rs_trash.py` build on it. Every phase, holder and duty comes off the encounter's own
probes; who a creature was on comes off the snapshots.
"""
from __future__ import annotations

import collections
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses.obsidian_sanctum import is_pull, pull_end, show_banner, values_by_bot  # noqa: E402, F401
from raidobs.encounter import prefix_matches_boss  # noqa: E402
from raidobs.geometry import dist2, frames  # noqa: E402
from raidobs.probes import latch_spans  # noqa: E402
from raidobs.trace import Trace, cheat_uses, clock, combat_deaths, notes, roster_guids  # noqa: E402

NOBODY = "0"
UNSET = frozenset({"-", "0", "idle", "covered", "none"})
SNAP_HEALTH = 5
SNAP_TARGET = 7
SNAP_GAP_MS = 1000
RARELY_THERE = 0.5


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


def value_seconds(trace: Trace, key: str) -> dict[int, collections.Counter]:
    spent: dict[int, collections.Counter] = {}
    for guid, spans in values_by_bot(trace, key).items():
        counts = spent.setdefault(guid, collections.Counter())
        for value, start, stop in spans:
            counts[value] += (stop - start) / 1000
    return spent


def moments(trace: Trace, key: str) -> list[tuple[int, int, str]]:
    return sorted((start, guid, value) for guid, spans in values_by_bot(trace, key).items()
                  for value, start, _ in spans if value not in UNSET)


def show_moments(trace: Trace, key: str, label: str) -> None:
    rows = moments(trace, key)
    print(f"{label}: {len(rows) or 'none'}")
    for when, guid, value in rows:
        print(f"  {clock(when)}  {who(trace, guid)}: {value}")


def show_calls(trace: Trace, key: str) -> None:
    rows = notes(trace, key)
    if rows:
        print(f"calls to a human tank: {len(rows)}")
        for rec in rows:
            print(f"  {clock(rec['t'])}  {rec.get('txt')}")


def show_duties(trace: Trace, key: str, names: dict[str, str]) -> None:
    duties = values_by_bot(trace, key)
    if not duties:
        print(f"tank duties: no {key} note")
        return
    print("tank duties:")
    for guid in sorted(duties, key=trace.name):
        print(f"  {who(trace, guid)}: " + ", ".join(
            f"{names.get(value, value)} {clock(start)}-{clock(stop)}"
            for value, start, stop in duties[guid] if value not in UNSET))


def show_places(trace: Trace, key: str) -> None:
    rows = []
    for guid, spent in value_seconds(trace, key).items():
        placed = spent["held"] + spent["walk"]
        if placed:
            rows.append((spent["held"] / placed, placed, guid))
    if not rows:
        print(f"places: no bot had one ({key})")
        return
    share = sum(there * placed for there, placed, _ in rows) / sum(placed for _, placed, _ in rows)
    print(f"places: {len(rows)} bot(s) had one, on it {share:.0%} of that time")
    for there, placed, guid in sorted(rows):
        if there < RARELY_THERE:
            print(f"  {who(trace, guid)} on it {there:.0%} of {placed:.0f} s")


def show_targets(trace: Trace, key: str) -> None:
    tanks: collections.Counter = collections.Counter()
    others: collections.Counter = collections.Counter()
    for guid, spent in value_seconds(trace, key).items():
        (tanks if trace.role(guid) == "tank" else others).update(spent)
    if not tanks and not others:
        print(f"targets: no {key} note")
        return
    for label, spent in (("damage dealers", others), ("tanks", tanks)):
        if spent:
            print(f"targets, {label}: "
                  + ", ".join(f"{value} {seconds:.0f} s" for value, seconds in spent.most_common()))


def creatures(trace: Trace, entries) -> dict[int, dict]:
    """Per creature of these entries: first and last snapshot alive, last health, seconds on each target."""
    found: dict[int, dict] = {}
    before = None
    for snap in frames(trace):
        when = snap["t"]
        if when < 0:
            continue
        step = min(when - before, SNAP_GAP_MS) if before is not None else 0
        previous, before = before, when
        for row in snap.get("u", []):
            if trace.entries.get(row[0]) not in entries or len(row) <= SNAP_TARGET or row[SNAP_HEALTH] <= 0:
                continue
            rec = found.setdefault(row[0], {"first": when, "last": when, "held": collections.Counter()})
            if row[SNAP_TARGET]:
                rec["held"][row[SNAP_TARGET]] += step / 1000 if rec["last"] == previous else 0
            rec["last"], rec["health"] = when, float(row[SNAP_HEALTH])
    return found


def held_by(trace: Trace, held: collections.Counter) -> str:
    return ", ".join(f"{who(trace, guid)} {seconds:.0f} s" for guid, seconds in held.most_common()) or "nobody seen"


def alive_at(trace: Trace, when: int) -> dict[int, list]:
    """The living rows of the last snapshot at or before `when`, by guid."""
    snap = next((snap for snap in reversed(frames(trace)) if snap["t"] <= when), None)
    return {row[0]: row for row in (snap or {}).get("u", []) if len(row) > SNAP_HEALTH and row[SNAP_HEALTH] > 0}


def gap(rows: dict[int, list], first: int, second: int) -> float | None:
    if first not in rows or second not in rows:
        return None
    return dist2(rows[first][1:3], rows[second][1:3])


def nearest_player(trace: Trace, rows: dict[int, list], guid: int) -> tuple[int, float] | None:
    gaps = [(gap(rows, guid, other), other) for other in roster_guids(trace) - {guid} if other in rows]
    return (min(gaps)[1], min(gaps)[0]) if gaps and guid in rows else None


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
