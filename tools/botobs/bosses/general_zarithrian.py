#!/usr/bin/env python3
"""Read a General Zarithrian pull from a RaidObs trace: Flamecallers, tank swaps, what killed the raid.

    general_zarithrian.py <file>            every section
    general_zarithrian.py <file> --adds     each stretch with Flamecallers alive, and how long it took to clear
    general_zarithrian.py <file> --tanks    who held Zarithrian and for how long, anyone but a tank by name
    general_zarithrian.py <file> --armor    Cleave Armor stacks on both tanks at every change of holder
    general_zarithrian.py <file> --deaths   what killed the raid and when, by phase
    general_zarithrian.py <file> --cheats   the cheat keys that fired
    general_zarithrian.py <file> --summary  the banner, adds and deaths

What the generic views miss here:

- **He has no phase of his own.** `zar.phase` says whether a Flamecaller lives within 150 yd of him, read
  every half second. A wave spawns about 11 s before it reaches the raid, so a span opens on the walk in.
- **Cleave Armor 74367 deals no damage**, so no damage view shows it: -20% armor a stack, 30 s, and the
  swap is judged by the stacks the old holder left with and the new one came with.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace, clock  # noqa: E402

ENCOUNTER = "general-zarithrian"
PHASE_KEY = "zar.phase"
HOLDER_KEY = "zar.holder"
PHASES = {"1": "no adds", "2": "Flamecallers up"}

SPELL_CLEAVE_ARMOR = 74367


def live(trace: Trace) -> bool:
    return rs.is_pull(trace, ENCOUNTER)


def armor_at(trace: Trace, guid: int, when: int) -> int:
    stacks = 0
    for rec in trace.of("aura"):
        if rec["t"] > when:
            break
        if rec.get("sp") == SPELL_CLEAVE_ARMOR and rec.get("d") == guid:
            stacks = 0 if rec.get("r") else rec.get("st", 1)
    return stacks


def swaps(trace: Trace) -> list[dict]:
    held = [(int(value), start) for value, start, _ in rs.steps(trace, HOLDER_KEY) if value != rs.NOBODY]
    return [{"t": start, "old": old, "new": new, "old_stacks": armor_at(trace, old, start),
             "new_stacks": armor_at(trace, new, start)}
            for (old, _), (new, start) in zip(held, held[1:]) if old != new]


def worst_armor(trace: Trace) -> tuple[int, int, int] | None:
    rows = [(rec.get("st", 1), rec["t"], rec.get("d")) for rec in trace.of("aura")
            if rec.get("sp") == SPELL_CLEAVE_ARMOR and not rec.get("r")]
    return max(rows, key=lambda row: (row[0], -row[1])) if rows else None


def show_banner(trace: Trace) -> None:
    rs.show_banner(trace, ENCOUNTER, "General Zarithrian", (PHASE_KEY, HOLDER_KEY))


def show_adds(trace: Trace) -> None:
    if not live(trace):
        return
    spans = [(start, stop) for value, start, stop in rs.steps(trace, PHASE_KEY) if value == "2"]
    print(f"stretches with Flamecallers up: {len(spans)}")
    for start, stop in spans:
        still = "  still up at the end" if stop == rs.pull_end(trace) else ""
        print(f"  {clock(start)}  for {(stop - start) / 1000:.1f} s{still}")


def show_tanks(trace: Trace) -> None:
    if live(trace):
        rs.show_holders(trace, HOLDER_KEY, "held Zarithrian")


def show_armor(trace: Trace) -> None:
    if not live(trace):
        return
    worst = worst_armor(trace)
    if worst is None:
        print("Cleave Armor: no stack recorded")
        return
    print(f"Cleave Armor: worst {worst[0]} stack(s) on {rs.who(trace, worst[2])} at {clock(worst[1])}")
    for swap in swaps(trace):
        print(f"  {clock(swap['t'])}  {trace.name(swap['old'])} ({swap['old_stacks']}) -> "
              f"{trace.name(swap['new'])} ({swap['new_stacks']})")


def show_deaths(trace: Trace) -> None:
    if live(trace):
        rs.show_deaths(trace, PHASE_KEY, PHASES)


def show_cheats(trace: Trace) -> None:
    if live(trace):
        rs.show_cheats(trace, ENCOUNTER)


SECTIONS = (
    ("adds", "each stretch with Flamecallers alive, and how long it took to clear", show_adds),
    ("tanks", "who held Zarithrian and for how long, anyone but a tank by name", show_tanks),
    ("armor", "Cleave Armor stacks on both tanks at every change of holder", show_armor),
    ("deaths", "what killed the raid and when, by phase", show_deaths),
    ("cheats", "the cheat keys that fired", show_cheats),
)

SUMMARY = ("adds", "deaths")


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
