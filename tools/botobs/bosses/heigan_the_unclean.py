#!/usr/bin/env python3
"""Read a Heigan the Unclean pull from a RaidObs trace: phases, dance, ledge, casts, fever, cooldowns, deaths.

    heigan_the_unclean.py <file>            every section
    heigan_the_unclean.py <file> --phases   slow dance, fast dance
    heigan_the_unclean.py <file> --lead     when damage started, who held back for the tank's threat
    heigan_the_unclean.py <file> --dance    who stood in an erupting section, cloud hits, speed buttons
    heigan_the_unclean.py <file> --ledge    per fast dance when the ranged were clear of the cloud, at place 1, back up
    heigan_the_unclean.py <file> --casts    casts per role in each dance, and just before an eruption; melee out of reach
    heigan_the_unclean.py <file> --fever    per Decrepit Fever who had it and for how long
    heigan_the_unclean.py <file> --pack     Aspect of the Pack against the fast dance, dazes
    heigan_the_unclean.py <file> --burst    cooldowns while held, per role, and Heroism
    heigan_the_unclean.py <file> --tanks    who held the boss, anyone but a tank by name, tank buttons
    heigan_the_unclean.py <file> --deaths   what killed the raid and when, by phase
    heigan_the_unclean.py <file> --summary  the banner and every section but the tanks

What the generic views miss here:

- **`heigan.phase` is the dance the raid's own clock runs on**: 90 s slow with him in the arena, 45 s fast
  with him on his ledge. He is on nobody in the fast one.
- **The floor casts the eruptions, never the boss**, so their times come from the clock: slow at 15 s and
  every 10 s, fast at 7 s and every 4 s. The safe place goes 1, 2, 3, 4, 3, 2, 1.
- **A trace holds no eruption damage**: the server logs a game object's hits past the hook that records them.
  A hit is read off the health a raider in an erupting section loses at that moment.
- **Positions come off the snapshots**, so an arrival is right to about half a second.
"""
from __future__ import annotations

import collections
import pathlib
import statistics
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from bosses.naxxramas import (DAMAGE_COOLDOWNS, HEROISM, Reader, aura_spans, first_use,  # noqa: E402
                              show_melee_reach)
from raidobs.cli import run_sections  # noqa: E402
from raidobs.geometry import dist2, frames  # noqa: E402
from raidobs.trace import Trace, clock, notes, roster_guids  # noqa: E402

ENCOUNTER = "heigan-the-unclean"
TITLE = "Heigan the Unclean"
PHASE_KEY = "heigan.phase"
PHASES = {"1": "slow dance", "2": "fast dance"}
HOLDER_KEY = "heigan.holder"
HELD_KEYS = {"melee": "heigan.burst.held.melee", "ranged": "heigan.burst.held.ranged"}
BUTTON_KEY = "heigan.defensive"
HURRY_KEY = "heigan.hurry"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),), leads=(("heigan", TITLE),))
SUMMARY = ("phases", "lead", "dance", "ledge", "casts", "fever", "pack", "burst", "deaths")

ENTRIES = {15936, 351005}
CLOUD, PACK, DAZED = 30122, 13159, 1604
FEVERS = (29998, 55011)
PLACES = ((2794.9, -3668.1), (2775.5, -3674.4), (2762.3, -3684.6), (2756.0, -3704.0))
LEDGE = (2794.3, -3706.7)
ROUND = (0, 1, 2, 3, 2, 1)
SECTIONS_FROM = (2796.0, -3707.0)
SECTION_EDGES = ((2724.0, -3685.0), (2749.0, -3647.0), (2771.0, -3637.0))
SECTION_MARGIN = 1.0
ERUPTIONS = {"1": (15000, 10000, 8), "2": (7000, 4000, 10)}

HIT_PCT = 10.0
HIT_MS = 1000
CLOUD_YARDS = 21.0
MELEE_YARDS = 10.33
AT_PLACE_YARDS = 5.0
ON_LEDGE_YARDS = 6.0
LEDGE_YARDS = 13.0
LEAVES_MS = 10000
BEFORE_MS = 2500
SAME_MS = 5000


def eruptions(trace: Trace) -> list[tuple[int, int]]:
    found = []
    for value, start, stop in rs.steps(trace, PHASE_KEY):
        first, every, count = ERUPTIONS.get(value, (0, 0, 0))
        found += [(start + first + index * every, ROUND[index % len(ROUND)]) for index in range(count)
                  if start + first + index * every < stop]
    return found


def section(spot) -> int:
    """The place whose section of the floor this spot is on, cut as in `instance_naxxramas.cpp`."""
    x, y = spot[0] - SECTIONS_FROM[0], spot[1] - SECTIONS_FROM[1]
    if y < SECTION_MARGIN:
        return 3
    if x > -SECTION_MARGIN:
        return 0
    return next((3 - index for index, (edge_x, edge_y) in enumerate(SECTION_EDGES)
                 if y / x > (edge_y - SECTIONS_FROM[1]) / (edge_x - SECTIONS_FROM[0])), 0)


def tracks(trace: Trace) -> dict[int, list[tuple[int, tuple[float, float], float]]]:
    """(time, spot, health percent) of each raider while alive."""
    raid, found = roster_guids(trace), collections.defaultdict(list)
    for snap in frames(trace):
        for row in snap.get("u", []):
            if len(row) > rs.SNAP_TARGET and row[0] in raid:
                found[row[0]].append((snap["t"], (row[1], row[2]), row[rs.SNAP_HEALTH]))
    return found


def seen_at(track, when: int) -> tuple[int, tuple[float, float], float]:
    return min(track, key=lambda seen: abs(seen[0] - when))


def show_dance(trace: Trace) -> None:
    if not READER.live(trace):
        return
    walked, landed = tracks(trace), eruptions(trace)
    away, caught = 0, []
    for when, place in landed:
        for guid, track in walked.items():
            seen_ms, spot, health = seen_at(track, when)
            if (abs(seen_ms - when) > HIT_MS or health <= 0 or section(spot) == place
                    or dist2(spot, LEDGE) <= LEDGE_YARDS):
                continue
            away += 1
            before = max((seen for seen in track if seen[0] <= when), default=(when, spot, health))[2]
            lost = before - min((seen[2] for seen in track if when < seen[0] <= when + HIT_MS), default=before)
            if lost >= HIT_PCT:
                caught.append(f"  {clock(when)}  {rs.who(trace, guid)}, {dist2(spot, PLACES[place]):.0f} yd from "
                              f"place {place + 1}, {lost:.0f}% health")
    print(f"eruptions: {len(landed)}, {away} times a raider stood in an erupting section, {len(caught)} hit")
    print("\n".join(caught), end="\n" if caught else "")
    hits = [rec for rec in trace.of("dmg") if rec.get("sp") == CLOUD and rec.get("d") in walked]
    print(f"cloud hits: {len(hits) or 'none'}" + (f" on {len({rec['d'] for rec in hits})} players" if hits else ""))
    for rec in hits:
        spot = seen_at(walked[rec["d"]], rec["t"])[1]
        print(f"  {clock(rec['t'])}  {rs.who(trace, rec['d'])}, {dist2(spot, LEDGE):.0f} yd from the ledge")
    hurried = [f"{clock(rec['t'])} {trace.name(rec.get('g'))} {rec.get('txt', '')}" for rec in notes(trace, HURRY_KEY)]
    print("speed buttons: " + (", ".join(hurried) or "none"))


def last_of(trace: Trace, times: dict[int, int | None], start: int) -> str:
    missing = [trace.name(guid) for guid, when in times.items() if when is None]
    seen = {guid: when for guid, when in times.items() if when is not None}
    if not seen:
        return "nobody"
    guid = max(seen, key=seen.get)
    return (f"the last at {(seen[guid] - start) / 1000:+.1f} s ({trace.name(guid)})"
            + (f", NEVER {', '.join(missing)}" if missing else ""))


def show_ledge(trace: Trace) -> None:
    if not READER.live(trace):
        return
    walked = {guid: track for guid, track in tracks(trace).items() if trace.role(guid) in ("ranged", "heal")}
    fast = [(start, stop) for value, start, stop in rs.steps(trace, PHASE_KEY) if value == "2"]
    if not fast:
        print("ledge: no fast dance")
        return
    for start, stop in fast:
        alive = {guid: [seen for seen in track if start - LEAVES_MS <= seen[0]] for guid, track in walked.items()
                 if any(start <= when < stop and health > 0 for when, _, health in track)}

        def first(track, reached) -> int | None:
            return next((when for when, spot, _ in track if reached(when, spot)), None)

        clear = {guid: first(track, lambda when, spot: when >= start - LEAVES_MS / 2
                             and dist2(spot, LEDGE) > CLOUD_YARDS) for guid, track in alive.items()}
        there = {guid: first(track, lambda _, spot: dist2(spot, PLACES[0]) <= AT_PLACE_YARDS)
                 for guid, track in alive.items()}
        print(f"fast dance {clock(start)}: clear of the cloud {last_of(trace, clear, start)}, it starts at +1.0 s; "
              f"at place 1 {last_of(trace, there, start)}, first eruption at +7.0 s")
        if rs.pull_end(trace) - stop >= LEAVES_MS:
            back = {guid: first(track, lambda when, spot: when >= stop - SAME_MS
                                and dist2(spot, LEDGE) <= ON_LEDGE_YARDS) for guid, track in alive.items()}
            print(f"  back on the ledge {last_of(trace, back, stop)}, counted from the slow dance")


def show_casts(trace: Trace) -> None:
    if not READER.live(trace):
        return
    landed = [when for when, _ in eruptions(trace)]
    spans = rs.steps(trace, PHASE_KEY)
    casts = collections.Counter()
    for rec in trace.of("cast"):
        role = trace.role(rec["s"]) if rec.get("s") in roster_guids(trace) and not rec.get("tr") else None
        phase = rs.value_at(spans, rec["t"]) if role and rec["t"] >= 0 else ""
        if phase in PHASES:
            before = any(0 < when - rec["t"] <= BEFORE_MS for when in landed)
            casts[role, phase, before] += 1
    if not casts:
        print("casts: none")
        return
    heads = collections.Counter(trace.role(guid) for guid in roster_guids(trace))
    seconds = collections.Counter()
    for value, start, stop in spans:
        ran_up = sum(min(BEFORE_MS, when - start) for when in landed if start < when <= stop) / 1000
        seconds[value, True] += ran_up
        seconds[value, False] += (stop - start) / 1000 - ran_up
    print("casts per player and minute, and in the last 2.5 s before an eruption")
    for role in ("tank", "melee", "ranged", "heal"):
        rates = [f"{PHASES[phase]} " + " / ".join(
            f"{60 * casts[role, phase, before] / (heads[role] * seconds[phase, before]):.0f}" for before in (False, True)
            if seconds[phase, before]) for phase in PHASES if heads[role] and seconds[phase, False]]
        if rates:
            print(f"  {role:<7}" + ", ".join(rates))
    slow = [(start, stop) for value, start, stop in spans if value == "1"]
    show_melee_reach(trace, ENTRIES, MELEE_YARDS, slow, " in the slow dance")


def show_fever(trace: Trace) -> None:
    if not READER.live(trace):
        return
    casts: list[list[tuple[int, int, int]]] = []
    for span in sorted(aura_spans(trace, FEVERS), key=lambda span: span[1]):
        if casts and span[1] - casts[-1][0][1] < SAME_MS:
            casts[-1].append(span)
        else:
            casts.append([span])
    print(f"fevers: {len(casts) or 'none'}")
    for cast in casts:
        tanks = [f"{trace.name(guid)} {(stop - start) / 1000:.1f} s" for guid, start, stop in cast
                 if trace.role(guid) == "tank"]
        others = [stop - start for guid, start, stop in cast if trace.role(guid) != "tank"]
        print(f"  {clock(cast[0][1])}  tanks " + (", ".join(tanks) or "clean")
              + (f"; {len(others)} others, off after {statistics.median(others) / 1000:.1f} s at the median, "
                 f"the last after {max(others) / 1000:.1f} s" if others else "; nobody else"))


def show_pack(trace: Trace) -> None:
    if not READER.live(trace):
        return
    fast = [(start, stop) for value, start, stop in rs.steps(trace, PHASE_KEY) if value == "2"]
    carried = {guid for rec in trace.of("cast") if rec.get("sp") == PACK for guid in [rec.get("s")]}
    spans = [span for span in aura_spans(trace, (PACK,)) if span[0] in carried]
    outside = [span for span in spans if not any(start <= span[1] and span[2] <= stop for start, stop in fast)]
    dazed = sum(1 for rec in trace.of("aura") if rec.get("sp") == DAZED and not rec.get("r")
                and rec.get("d") in roster_guids(trace))
    print("pack: " + (", ".join(f"{trace.name(guid)} {clock(start)}-{clock(stop)}" for guid, start, stop in spans)
                      or "none") + f"; {len(outside)} reached outside the fast dance, {dazed} dazes")


def show_cooldowns(trace: Trace) -> None:
    if not READER.live(trace):
        return
    raid = roster_guids(trace)
    lust = first_use(trace, HEROISM)
    for role, key in HELD_KEYS.items():
        roles = ("melee", "tank") if role == "melee" else ("ranged", "heal")
        held = [(start, stop) for value, start, stop in rs.steps(trace, key) if value == "1"]
        uses = [rec for rec in trace.of("cast") if rec.get("sp") in DAMAGE_COOLDOWNS and rec.get("s") in raid
                and trace.role(rec["s"]) in roles and rec["t"] >= 0]
        inside = sum(any(start <= rec["t"] < stop for start, stop in held) for rec in uses)
        print(f"burst, {role}: {len(uses)} cooldowns, {inside} while held; held "
              + (", ".join(f"{clock(start)}-{clock(stop)}" for start, stop in held) or "never"))
    print("Heroism: " + (clock(lust["t"]) if lust else "none"))


def show_buttons(trace: Trace) -> None:
    READER.show_tanks(trace)
    if not READER.live(trace):
        return
    uses = [f"{clock(rec['t'])} {trace.name(rec.get('g'))} {rec.get('txt', '')}" for rec in notes(trace, BUTTON_KEY)
            if rec.get("txt")]
    print("tank buttons: " + (", ".join(uses) or "none"))


SECTIONS = (*READER.sections[:2],
            ("dance", "who stood in an erupting section, cloud hits, speed buttons", show_dance),
            ("ledge", "when the ranged left the ledge and came back", show_ledge),
            ("casts", "casts per role in each dance and before an eruption", show_casts),
            ("fever", "per Decrepit Fever who had it and for how long", show_fever),
            ("pack", "Aspect of the Pack against the fast dance, dazes", show_pack),
            ("burst", "cooldowns while held, per role, and Heroism", show_cooldowns),
            ("tanks", "who held the boss, tank buttons", show_buttons),
            *READER.sections[3:])


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
