#!/usr/bin/env python3
"""Read a Gothik the Harvester pull from a RaidObs trace: the gate, his landings, kicks, support, deaths.

    gothik_the_harvester.py <file>            every section
    gothik_the_harvester.py <file> --phases   waves, Gothik down
    gothik_the_harvester.py <file> --gate     when the gate opened, how long the pile held, marks and volleys
    gothik_the_harvester.py <file> --sides    each landing: his health, who took him, when the ranged stepped across
    gothik_the_harvester.py <file> --kicks    how many Shadow Bolts landed, who was asked to stop them
    gothik_the_harvester.py <file> --support  Heroism, how long Death Plague stood, tank buttons
    gothik_the_harvester.py <file> --tanks    who held the boss, anyone but a tank by name
    gothik_the_harvester.py <file> --deaths   what killed the raid and when, by phase
    gothik_the_harvester.py <file> --summary  the banner and every section but the tanks

What the generic views miss here:

- **`gothik.phase` 1 is the waves**, with him on his balcony and on nobody. In 2 he fights, and
  changes sides every 20 s until 30%.
- **A landing the raid didn't follow costs his whole 20 s**: his health stands still in that row, and the
  ranged count stays low.
- **Only a player with Shadow Mark takes a rider's volley**, so marks off the tanks explain the volley hits.
"""
from __future__ import annotations

import collections
import pathlib
import statistics
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from bosses.naxxramas import Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace, clock, is_player  # noqa: E402

ENCOUNTER = "gothik-the-harvester"
TITLE = "Gothik the Harvester"
PHASE_KEY = "gothik.phase"
PHASES = {"1": "waves", "2": "Gothik down"}
HOLDER_KEY = "gothik.holder"
GATE_KEY = "gothik.gate"
PILE_KEY = "gothik.pile"
LANDINGS_KEY = "gothik.landings"
DEAD_SIDE_KEY = "gothik.deadside"
SIDE_KEY = "gothik.side"
DUTY_KEY = "gothik.duty"
KICKER_KEY = "gothik.kicker"
DEFENSIVE_KEY = "gothik.defensive"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),))
SUMMARY = ("phases", "gate", "sides", "kicks", "support", "deaths")

NPC_GOTHIK = 16060
SETTLE_MS = 4000
SHADOW_BOLT = (29317, 56405)
VOLLEY = (27831, 55638)
SHADOW_MARK = 27825
DEATH_PLAGUE = (55604, 55645)
HEROISM = (2825, 32182)


def down_at(trace: Trace) -> int | None:
    return next((start for value, start, _ in rs.steps(trace, PHASE_KEY) if value == "2"), None)


def hits(trace: Trace, spells: tuple[int, ...]) -> list[dict]:
    return [rec for rec in trace.of("dmg") if rec.get("sp") in spells and is_player(rec.get("d"))]


def health_at(trace: Trace, entry: int, when: int) -> float | None:
    """The last health a snapshot showed for a creature of this entry up to `when`."""
    seen = None
    for rec in trace.of("snap"):
        if rec["t"] > when:
            break
        seen = next((row[5] for row in rec["u"] if trace.entries.get(row[0]) == entry and len(row) > 5), seen)
    return seen


def show_gate(trace: Trace) -> None:
    if not READER.live(trace):
        return
    opened = next((start for value, start, _ in rs.steps(trace, GATE_KEY) if value == "1"), None)
    print(f"gate opened: {clock(opened) if opened is not None else 'never'}")
    piles = [(start, stop) for value, start, stop in rs.steps(trace, PILE_KEY) if value == "1"]
    print("tanks at the gate: " + (", ".join(f"{clock(start)}-{clock(stop)}" for start, stop in piles) or "never"))
    marked: collections.Counter = collections.Counter()
    for guid, spans in rs.aura_spans(trace, SHADOW_MARK).items():
        if is_player(guid) and trace.role(guid) != "tank":
            marked[guid] = len(spans)
    print("Shadow Mark off the tanks: " + (f"{sum(marked.values())}; " + ", ".join(
        f"{rs.who(trace, guid)} {count}" for guid, count in marked.most_common()) if marked else "none"))
    volleys = hits(trace, VOLLEY)
    print("rider volley hits: " + (f"{len(volleys)} on {len({rec['d'] for rec in volleys})} players" if volleys else "none"))


def ranged_on(trace: Trace, side: str, when: int) -> tuple[int, int]:
    """(on that side, all) of the ranged and healers whose side was noted by `when`."""
    duties, sides = rs.values_by_bot(trace, DUTY_KEY), rs.values_by_bot(trace, SIDE_KEY)
    here = [rs.value_at(spans, when) for guid, spans in sides.items()
            if rs.value_at(duties.get(guid, []), when) in ("ranged", "healer")]
    return sum(value == side for value in here), len(here)


def show_sides(trace: Trace) -> None:
    if not READER.live(trace):
        return
    landings = [(start, stop) for value, start, stop in rs.steps(trace, LANDINGS_KEY) if value not in rs.UNSET]
    print(f"landings: {len(landings) or 'none'}")
    holders, dead = rs.steps(trace, HOLDER_KEY), rs.steps(trace, DEAD_SIDE_KEY)
    for start, stop in landings:
        side = "dead" if rs.value_at(dead, start) == "1" else "living"
        taken = next((max(begin, start) - start for value, begin, end in holders
                      if end > start and begin < stop and value != rs.NOBODY and trace.role(int(value)) == "tank"), None)
        before, after = health_at(trace, NPC_GOTHIK, start), health_at(trace, NPC_GOTHIK, stop)
        health = f"{before:.0f}% to {after:.0f}%" if before is not None and after is not None else "health not seen"
        there, everyone = ranged_on(trace, side, min(start + SETTLE_MS, stop))
        print(f"  {clock(start)}  {side} side for {(stop - start) / 1000:.1f} s, {health}, "
              + (f"on a tank after {taken / 1000:.1f} s" if taken is not None else "never on a tank")
              + f", {there} of {everyone} ranged and healers across after {SETTLE_MS // 1000} s")


def show_kicks(trace: Trace) -> None:
    if not READER.live(trace):
        return
    casts = [rec["t"] for rec in trace.of("cast") if rec.get("sp") in SHADOW_BOLT]
    landed = [rec["t"] for rec in hits(trace, SHADOW_BOLT)]
    print(f"Shadow Bolts: {len(casts)} begun, {len(landed)} landed")
    asked = collections.Counter(int(value) for value, _, _ in rs.steps(trace, KICKER_KEY) if value not in rs.UNSET)
    print("asked to kick: " + (", ".join(f"{rs.who(trace, guid)} {count}" for guid, count in asked.most_common())
                               or "nobody"))


def show_support(trace: Trace) -> None:
    if not READER.live(trace):
        return
    down = down_at(trace)
    heroism = next((rec["t"] for rec in trace.of("cast") if rec.get("sp") in HEROISM), None)
    print(f"he came down at {clock(down) if down is not None else 'never'}; Heroism at "
          f"{clock(heroism) if heroism is not None else 'never'}")
    plagued = [stop - start for spell in DEATH_PLAGUE for guid, spans in rs.aura_spans(trace, spell).items()
               if is_player(guid) for start, stop in spans]
    print("Death Plague: " + (f"{len(plagued)}, {statistics.median(plagued) / 1000:.1f} s at the median, "
                              f"{max(plagued) / 1000:.1f} s at most" if plagued else "none"))
    rs.show_moments(trace, DEFENSIVE_KEY, "tank buttons at the gate")


SECTIONS = (*READER.sections[:1],
            ("gate", "when the gate opened, how long the pile held, marks and volleys", show_gate),
            ("sides", "each landing: his health, who took him, when the ranged stepped across", show_sides),
            ("kicks", "how many Shadow Bolts landed, who was asked to stop them", show_kicks),
            ("support", "Heroism, how long Death Plague stood, tank buttons", show_support),
            *READER.sections[1:])


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
