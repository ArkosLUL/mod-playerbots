#!/usr/bin/env python3
"""Read a Thaddius pull from a RaidObs trace: the split, both adds, the crossing, the charges, what killed the raid.

    thaddius.py <file>             every section
    thaddius.py <file> --phases    Stalagg and Feugen, transition, Thaddius
    thaddius.py <file> --lead      when damage started, who held back for the tank's threat
    thaddius.py <file> --split     who stood at his staging place at the pull; each add's platform, tank and half
    thaddius.py <file> --adds      when each add fell or rose again, the holds and what they cost
    thaddius.py <file> --crossing  who was on his ground when he woke
    thaddius.py <file> --charges   per Polarity Shift: walks to the camps, late ones, late casts, flights
    thaddius.py <file> --burst     when the hold on cooldowns ended and what came first
    thaddius.py <file> --tanks     who held the boss, Stalagg and Feugen, anyone but a tank by name
    thaddius.py <file> --deaths    what killed the raid and when, by phase
    thaddius.py <file> --summary   the banner and every section but the tanks

What the generic views miss here:

- **`thaddius.holder` starts with him.** Who had Stalagg and Feugen comes off the snapshots.
- **A felled add lies at 0% and gets up at 100%** when the other one stands 5 s longer.
- **Magnetic Pull changes both tanks every 20 s**, and the raid's owners with them, so "his own tank" is the
  owner at that moment.
- **His berserk runs from his own activation**, 6 min, and not from the pull.
"""
from __future__ import annotations

import collections
import pathlib
import statistics
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from bosses.naxxramas import Reader, creature_row, show_burst, sightings  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.geometry import dist2, frames  # noqa: E402
from raidobs.trace import Trace, clock, roster_guids  # noqa: E402

ENCOUNTER = "thaddius"
TITLE = "Thaddius"
PHASE_KEY = "thaddius.phase"
PHASES = {"1": "Stalagg and Feugen", "2": "transition", "3": "Thaddius"}
HOLDER_KEY = "thaddius.holder"
SEEN = ((15929, "Stalagg"), (15930, "Feugen"))
LEADS = (("thaddius.stalagg", "Stalagg"), ("thaddius.feugen", "Feugen"))
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),), creatures=SEEN, leads=LEADS)
SUMMARY = ("phases", "lead", "split", "adds", "crossing", "charges", "burst", "deaths")

SIDE_KEY = "thaddius.side"
HELD_KEY = "thaddius.held"
CAMP_KEY = "thaddius.camp"
BURST_KEY = "thaddius.burst"

Add = collections.namedtuple("Add", "side name entries tank_key stage platform")
ADDS = (Add("1", "Stalagg", {15929, 351001}, "thaddius.stalaggtank", (3422.97, -2959.07), (3436.14, -2919.98)),
        Add("2", "Feugen", {15930, 351002}, "thaddius.feugentank", (3480.12, -3017.49), (3522.94, -3002.60)))
STAGED_YARDS = 6.0
PLATFORM_YARDS = 25.0
REACH_YARDS = 40.0
NOTED_MS = 1000

HIS_PLACE = (3512.19, -2928.58)
GROUND_YARDS = 60.0
GROUND_Z = (299.0, 308.0)
POLARITY_SHIFT = 28089
SHIFT_MS = 3000
CAMPS = {"minus": (3508.29, -2920.12), "plus": (3519.74, -2931.69), "minus far": (3504.47, -2916.15),
         "plus far": (3524.24, -2935.92)}
CAMP_YARDS = 3.5
CAMP_NOTED_MS = 700
LATE_MS = 5000
LATE_CAST_MS = 1000
FLIGHTS = frozenset({"flee", "flee with pet", "runaway", "avoid aoe", "move random", "combat formation move"})


class Halves:
    """Who belongs to which add at a moment: the raid's owners first, then the side each player was given."""

    def __init__(self, trace: Trace):
        self.raid = roster_guids(trace)
        self.sides = rs.values_by_bot(trace, SIDE_KEY)
        self.tanks = {add.side: rs.steps(trace, add.tank_key) for add in ADDS}

    def owner(self, add: Add, when: int) -> int:
        value = rs.value_at(self.tanks[add.side], max(when, NOTED_MS))
        return int(value) if value.isdigit() else 0

    def of(self, add: Add, when: int) -> set[int]:
        owned = {self.owner(other, when): other.side for other in ADDS}
        return {guid for guid in self.raid
                if owned.get(guid, rs.value_at(self.sides.get(guid, []), max(when, NOTED_MS))) == add.side}


def show_split(trace: Trace) -> None:
    if not READER.live(trace):
        return
    halves, start = Halves(trace), rs.alive_at(trace, 0)
    if not halves.sides:
        print(f"split: no {SIDE_KEY} note")
        return
    counts, strays = [], []
    for add in ADDS:
        half = halves.of(add, 0) & set(start)
        off = {guid: dist2(start[guid][1:3], add.stage) for guid in half}
        counts.append(f"{add.name} {sum(gap <= STAGED_YARDS for gap in off.values())} of {len(half)}")
        strays += [f"  {rs.who(trace, guid)} {gap:.0f} yd off" for guid, gap in off.items() if gap > STAGED_YARDS]
    print("\n".join(["staged at the pull: " + ", ".join(counts), *sorted(strays)]))
    show_platforms(trace, halves)


def show_platforms(trace: Trace, halves: Halves) -> None:
    phases = rs.steps(trace, PHASE_KEY)
    for add in ADDS:
        seen = home = own = members = near = 0
        for when, rows in sightings(trace, add.entries):
            row = creature_row(trace, rows, add.entries)
            if rs.value_at(phases, max(when, NOTED_MS)) != "1" or row[rs.SNAP_HEALTH] <= 0:
                continue
            seen += 1
            home += dist2(row[1:3], add.platform) <= PLATFORM_YARDS
            own += bool(row[rs.SNAP_TARGET]) and row[rs.SNAP_TARGET] == halves.owner(add, when)
            half = [rows[guid] for guid in halves.of(add, when) if guid in rows and rows[guid][rs.SNAP_HEALTH] > 0]
            members += len(half)
            near += sum(dist2(member[1:3], row[1:3]) <= REACH_YARDS for member in half)
        print(f"{add.name}: " + (f"on his platform {home / seen:.0%}, on his own tank {own / seen:.0%}, "
                                 f"his half within {REACH_YARDS:.0f} yd {near / max(1, members):.0%}"
                                 if seen else "never seen"))


def falls(trace: Trace, add: Add) -> tuple[list[int], list[int]]:
    fell, rose, before = [], [], 100.0
    for when, rows in sightings(trace, add.entries):
        health = float(creature_row(trace, rows, add.entries)[rs.SNAP_HEALTH])
        if before > 0 >= health:
            fell.append(when)
        elif before <= 0 < health:
            rose.append(when)
        before = health
    return fell, rose


def health_at(trace: Trace, add: Add, when: int) -> float:
    row = creature_row(trace, rs.alive_at(trace, when), add.entries)
    return float(row[rs.SNAP_HEALTH]) if row else 0.0


def show_adds(trace: Trace) -> None:
    if not READER.live(trace):
        return
    histories = {add.name: falls(trace, add) for add in ADDS}
    for name, (fell, rose) in histories.items():
        print(f"{name}: fell {', '.join(map(clock, fell)) or 'never'}; got up again {len(rose)}x")
    last = [fell[-1] for fell, _ in histories.values() if fell]
    if len(last) == len(ADDS):
        print(f"last falls {abs(last[0] - last[1]) / 1000:.1f} s apart, 5 s are allowed")
    holds = [(add, start, stop) for value, start, stop in rs.steps(trace, HELD_KEY) for add in ADDS
             if value == add.side]
    print(f"holds: {len(holds) or 'none'}")
    for add, start, stop in holds:
        print(f"  {clock(start)}  on {add.name} for {(stop - start) / 1000:.1f} s, "
              f"{health_at(trace, add, start):.1f}% to {health_at(trace, add, stop):.1f}%")


def grounded(row: list) -> bool:
    on_it = dist2(row[1:3], HIS_PLACE) <= GROUND_YARDS and GROUND_Z[0] < row[3] < GROUND_Z[1]
    return on_it and row[rs.SNAP_HEALTH] > 0


def show_crossing(trace: Trace) -> None:
    if not READER.live(trace):
        return
    begin = next((start for value, start, _ in rs.steps(trace, PHASE_KEY) if value == "2"), None)
    if begin is None:
        print("crossing: both adds never fell")
        return
    wakes = next((start for value, start, _ in rs.steps(trace, PHASE_KEY) if value == "3"), None)
    raid, landed = roster_guids(trace), {}
    for snap in frames(trace):
        if snap["t"] < begin or (wakes is not None and snap["t"] > wakes + LATE_MS):
            continue
        for row in snap.get("u", []):
            if row[0] in raid and len(row) > rs.SNAP_HEALTH and grounded(row):
                landed.setdefault(row[0], snap["t"])
    alive = {guid for guid in rs.alive_at(trace, begin) if guid in raid}
    late = [guid for guid in alive if guid not in landed or (wakes is not None and landed[guid] > wakes)]
    order = sorted(landed, key=landed.get)
    woke = f"he woke {(wakes - begin) / 1000:.1f} s after the second fall" if wakes is not None else "he never woke"
    print(f"crossing: {len(alive) - len(late)} of {len(alive)} on his ground in time, {woke}")
    if order:
        print(f"  first {rs.who(trace, order[0])} after {(landed[order[0]] - begin) / 1000:.1f} s, "
              f"last {rs.who(trace, order[-1])} after {(landed[order[-1]] - begin) / 1000:.1f} s")
    for guid in sorted(late, key=trace.name):
        print(f"  late: {rs.who(trace, guid)}")


def camp_walks(trace: Trace, camps, lands: int) -> dict[int, int | None]:
    """Per living charged bot the milliseconds from the landing to its camp; None when it never got there."""
    want = {guid: CAMPS[value] for guid, spans in camps.items()
            if (value := rs.value_at(spans, lands + CAMP_NOTED_MS)) in CAMPS}
    came: dict[int, int | None] = {guid: None for guid in want if guid in rs.alive_at(trace, lands)}
    for snap in frames(trace):
        if not lands <= snap["t"] <= lands + 2 * LATE_MS:
            continue
        for row in snap.get("u", []):
            if row[0] in came and came[row[0]] is None and len(row) > 2 and \
                    dist2(row[1:3], want[row[0]]) <= CAMP_YARDS:
                came[row[0]] = snap["t"] - lands
    return came


def show_charges(trace: Trace) -> None:
    if not READER.live(trace):
        return
    raid, camps = roster_guids(trace), rs.values_by_bot(trace, CAMP_KEY)
    shifts = [rec["t"] + SHIFT_MS for rec in trace.of("cast") if rec.get("sp") == POLARITY_SHIFT and rec.get("ct")]
    begin = next((start for value, start, _ in rs.steps(trace, PHASE_KEY) if value == "3"), None)
    fled = collections.Counter(rec["a"] for rec in trace.of("act")
                               if begin is not None and rec["t"] >= begin and rec.get("a") in FLIGHTS
                               and rec.get("vd") == "OK")
    rows, lates = [], 0
    for lands in shifts:
        came = camp_walks(trace, camps, lands)
        late = [guid for guid, spent in came.items() if spent is None or spent > LATE_MS]
        spent = [ms for ms in came.values() if ms is not None]
        casts = [rec for rec in trace.of("cast") if rec.get("s") in raid
                 and lands - SHIFT_MS <= rec["t"] <= lands and rec["t"] + rec.get("ct", 0) > lands + LATE_CAST_MS]
        lates += len(late)
        rows.append(f"  {clock(lands)}  {len(came)} charged, at their camp after "
                    + (f"{statistics.median(spent) / 1000:.1f} s at the median, {max(spent) / 1000:.1f} s at most"
                       if spent else "no walk seen")
                    + f", {len(casts)} cast(s) ran over"
                    + (", late: " + ", ".join(sorted(map(trace.name, late))) if late else ""))
    print(f"Polarity Shifts: {len(shifts) or 'none'}"
          + (f", {lates} walk(s) over {LATE_MS / 1000:.0f} s" if shifts else ""))
    print("".join(f"{row}\n" for row in rows), end="")
    print("flights in his phase: " + (", ".join(f"{name} x{count}" for name, count in fled.most_common()) or "none"))


def show_cooldowns(trace: Trace) -> None:
    if READER.live(trace):
        show_burst(trace, BURST_KEY)


SECTIONS = (*READER.sections[:1],
            ("split", "who stood at his staging place at the pull; each add's platform, tank and half", show_split),
            ("adds", "when each add fell or rose again, the holds and what they cost", show_adds),
            ("crossing", "who was on his ground when he woke", show_crossing),
            ("charges", "per Polarity Shift: walks to the camps, late ones, late casts, flights", show_charges),
            ("burst", "when the hold on cooldowns ended and what came first", show_cooldowns),
            *READER.sections[1:])


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
