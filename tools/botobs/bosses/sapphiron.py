#!/usr/bin/env python3
"""Read a Sapphiron pull from a RaidObs trace: phases, flights and their Frost Breath, Life Drain, Chill, deaths.

    sapphiron.py <file>            every section
    sapphiron.py <file> --phases   ground, walk home, bolts, hide, landing
    sapphiron.py <file> --lead     when damage started, who held back for the tank's threat
    sapphiron.py <file> --flights  each flight: the blocks, who was in cover at the breath, who died to it
    sapphiron.py <file> --drains   how long Life Drain stayed on the raid
    sapphiron.py <file> --chill    who stood in Chill and for how long
    sapphiron.py <file> --support  who held the frost resistance, who gave the raid cooldown
    sapphiron.py <file> --tanks    who held the boss, anyone but a tank by name
    sapphiron.py <file> --deaths   what killed the raid and when, by phase
    sapphiron.py <file> --summary  the banner and every section but the tanks

What the generic views miss here:

- **Frost Breath lands when phase `hide` ends**: the ice blocks go with it.
- **`sapphiron.cover` is each player's own state while the raid hides**: 1 in his sight, 2 behind a block, 3 still
  attacking (cover is worth nothing then, within 25 yd of him), 4 frozen, which is safe.
"""
from __future__ import annotations

import pathlib
import statistics
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from bosses.naxxramas import Reader, aura_spans, show_time_in  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths  # noqa: E402

ENCOUNTER = "sapphiron"
TITLE = "Sapphiron"
PHASE_KEY = "sapphiron.phase"
GROUND, WALK_HOME, BOLTS, HIDE, LANDING = "12345"
PHASES = {GROUND: "ground", WALK_HOME: "walk home", BOLTS: "bolts", HIDE: "hide", LANDING: "landing"}
HOLDER_KEY = "sapphiron.holder"
BLOCKS_KEY = "sapphiron.blocks"
COVER_KEY = "sapphiron.cover"
SAVER_KEY = "sapphiron.raidsaver"
AURA_KEY = "sapphiron.aura"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),), leads=(("sapphiron", TITLE),))
SUMMARY = ("phases", "lead", "flights", "drains", "chill", "support", "deaths")

FROST_BREATH = frozenset({28524, 29318})
BREATH_LANDS_MS = 1500
IN_COVER, SAFE = "2", ("2", "4")
COVERS = {"1": "in his sight", "3": "attacking"}
LIFE_DRAIN = (28542, 55665)
FULL_DRAIN_MS = 11000
SETTLE_MS = 300
CHILL = (28547, 55699)


def flights(trace: Trace) -> list[dict[str, tuple[int, int]]]:
    """One dict per flight, the span of each of its phases by phase value."""
    found: list[dict[str, tuple[int, int]]] = []
    grounded = True
    for value, start, stop in rs.steps(trace, PHASE_KEY):
        if value != GROUND:
            if grounded:
                found.append({})
            found[-1][value] = (start, stop)
        grounded = value == GROUND
    return found


def breath_deaths(trace: Trace, when: int) -> list[int]:
    return [death["g"] for death in combat_deaths(trace)
            if abs(death["t"] - when) <= BREATH_LANDS_MS
            and any(row[2] in FROST_BREATH for row in death.get("rewind") or [] if len(row) >= 3)]


def show_flights(trace: Trace) -> None:
    if not READER.live(trace):
        return
    rows = flights(trace)
    if not rows:
        print("flights: none")
        return
    covers, blocks = rs.values_by_bot(trace, COVER_KEY), rs.steps(trace, BLOCKS_KEY)
    lines, lost, bare = [], 0, 0
    for number, phases in enumerate(rows, 1):
        begin, end = min(start for start, _ in phases.values()), max(stop for _, stop in phases.values())
        up = [(int(value), start) for value, start, _ in blocks if begin <= start <= end and value not in rs.UNSET]
        lines.append(f"  {number}: from {clock(begin)}, blocks "
                     + (", ".join(f"{count} at {clock(start)}" for count, start in up) or "none"))
        if HIDE not in phases:
            lines.append("     no order to hide")
            continue
        ordered, breath = phases[HIDE]
        reached = (next((start for value, start, stop in spans
                         if value == IN_COVER and stop > ordered + SETTLE_MS and start < breath), None)
                   for spans in covers.values())
        after = sorted(max(0, start - ordered) for start in reached if start is not None)
        lines.append(f"     hide {clock(ordered)}, breath {clock(breath)}; "
                     + (f"in cover after {statistics.median(after) / 1000:.1f} s at the median, "
                        f"{after[-1] / 1000:.1f} s the last" if after else "nobody in cover"))
        open_still = {guid: value for guid, spans in covers.items()
                      if guid in rs.alive_at(trace, breath - 1) and (value := rs.value_at(spans, breath - 1)) not in SAFE}
        dead = breath_deaths(trace, breath)
        lost, bare = lost + len(dead), bare + len(open_still)
        lines.append("     not covered at the breath: " + (", ".join(
            f"{rs.who(trace, guid)} {COVERS.get(value, value)}" for guid, value in sorted(open_still.items())) or "nobody"))
        lines.append("     died to the breath: " + (", ".join(rs.who(trace, guid) for guid in dead) or "nobody"))
    print(f"flights: {len(rows)}; {bare} not covered at a breath, {lost} died to one")
    print("\n".join(lines))


def show_drains(trace: Trace) -> None:
    if not READER.live(trace):
        return
    held = [stop - start for _, start, stop in aura_spans(trace, LIFE_DRAIN)]
    if not held:
        print("Life Drain: none seen")
        return
    print(f"Life Drain: {len(held)}, {statistics.median(held) / 1000:.1f} s on a player at the median, "
          f"{sum(span >= FULL_DRAIN_MS for span in held)} ran to the end")


def show_chill(trace: Trace) -> None:
    if READER.live(trace):
        show_time_in(trace, "Chill", CHILL)


def show_support(trace: Trace) -> None:
    if not READER.live(trace):
        return
    auras = [(start, guid) for guid, spans in rs.values_by_bot(trace, AURA_KEY).items()
             for value, start, _ in spans if value == "frost"]
    print("Frost Resistance Aura: "
          + (", ".join(f"{rs.who(trace, guid)} from {clock(start)}" for start, guid in sorted(auras)) or "no paladin"))
    savers = [(start, int(value)) for value, start, _ in rs.steps(trace, SAVER_KEY) if value not in rs.UNSET]
    print("raid cooldown in a flight: "
          + (", ".join(f"{rs.who(trace, guid)} at {clock(start)}" for start, guid in savers) or "none"))


SECTIONS = (*READER.sections[:1],
            ("flights", "each flight: the blocks, who was in cover at the breath, who died to it", show_flights),
            ("drains", "how long Life Drain stayed on the raid", show_drains),
            ("chill", "who stood in Chill and for how long", show_chill),
            ("support", "who held the frost resistance, who gave the raid cooldown", show_support),
            *READER.sections[1:])


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
