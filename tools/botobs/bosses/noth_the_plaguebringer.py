#!/usr/bin/env python3
"""Read a Noth the Plaguebringer pull from a RaidObs trace: phases, blinks, curses, adds, cooldowns, deaths.

    noth_the_plaguebringer.py <file>            every section
    noth_the_plaguebringer.py <file> --phases   ground, balcony
    noth_the_plaguebringer.py <file> --blinks   per blink who had him next, how long the raid held fire, Cripple removed
    noth_the_plaguebringer.py <file> --curses   per curse how many were removed in time and how fast
    noth_the_plaguebringer.py <file> --adds     per wave when a tank had each add and when it died
    noth_the_plaguebringer.py <file> --kicks    Plagued Guardians' Arcane Explosions: cast, landed, kicked by whom
    noth_the_plaguebringer.py <file> --burst    cooldowns against the balcony, and Heroism
    noth_the_plaguebringer.py <file> --tanks    who held the boss, tank buttons
    noth_the_plaguebringer.py <file> --deaths   what killed the raid and when, by phase
    noth_the_plaguebringer.py <file> --summary  the banner and every section but the tanks

What the generic views miss here:

- **`noth.phase` 2 is his balcony**, 70 s after every 110 s on the ground. He cannot be hit there, and he
  goes berserk as he comes down the third time, 9 min in.
- **25 and 40 players: he wipes his threat list every 30 s on the ground.** Neither his Blink nor its Cripple
  has a cast, so a blink is read off the first Cripple on a raider.
- **Who an add was on** comes off the snapshots, so a time to the tank is right to about half a second.
"""
from __future__ import annotations

import collections
import pathlib
import statistics
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from bosses.naxxramas import DAMAGE_COOLDOWNS, HEROISM, Reader, aura_spans, first_use, sightings  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace, clock, notes, roster_guids  # noqa: E402

ENCOUNTER = "noth-the-plaguebringer"
TITLE = "Noth the Plaguebringer"
PHASE_KEY = "noth.phase"
PHASES = {"1": "ground", "2": "balcony"}
HOLDER_KEY = "noth.holder"
HOLD_KEY = "noth.blink.hold"
HELD_KEY = "noth.burst.held"
CASTS_KEY = "noth.guardian.casts"
BUTTON_KEY = "noth.defensive"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),))
SUMMARY = ("phases", "blinks", "curses", "adds", "kicks", "burst", "deaths")

CRIPPLES = (29212, 54814)
CURSES = (29213, 54835)
WRATHS = {29214, 54836}
EXPLOSIONS = {54890, 54891}
MASS_DISPEL = 32375
KICKS = {1766, 6552, 72, 47528, 57994, 34490, 2139, 47476}
ADDS = {16981: "guardian", 351085: "guardian", 16983: "champion", 351086: "champion", 16984: "warrior",
        351087: "warrior"}

SAME_MS = 5000
CURSE_MS = 9800
AFTER_BLINK_MS = 10000


def waves(spans: list[tuple[int, int, int]]) -> list[list[tuple[int, int, int]]]:
    found: list[list[tuple[int, int, int]]] = []
    for span in sorted(spans, key=lambda span: span[1]):
        if found and span[1] - found[-1][0][1] < SAME_MS:
            found[-1].append(span)
        else:
            found.append([span])
    return found


def median_s(spans) -> str:
    return f"{statistics.median(stop - start for _, start, stop in spans) / 1000:.1f} s"


def show_blinks(trace: Trace) -> None:
    if not READER.live(trace):
        return
    blinks = waves(aura_spans(trace, CRIPPLES))
    if not blinks:
        print("blinks: none")
        return
    print(f"blinks: {len(blinks)}")
    holders, holds = rs.steps(trace, HOLDER_KEY), rs.steps(trace, HOLD_KEY)
    for blink in blinks:
        start = blink[0][1]
        had = [(int(value), max(begin, start), end) for value, begin, end in holders
               if value.isdigit() and end > start and begin < start + AFTER_BLINK_MS]
        others = [(guid, begin, min(end, start + AFTER_BLINK_MS)) for guid, begin, end in had
                  if guid and trace.role(guid) != "tank"]
        held = next((end - begin for value, begin, end in holds if value == "1" and begin - SAME_MS <= start < end), None)
        dispels = [rec for rec in trace.of("cast") if rec.get("sp") == MASS_DISPEL
                   and start <= rec["t"] < start + AFTER_BLINK_MS]
        print(f"  {clock(start)}  " + (f"raid held fire {held / 1000:.1f} s" if held is not None else "no hold")
              + "; " + (", ".join(f"on {rs.who(trace, guid)} {(end - begin) / 1000:.1f} s" for guid, begin, end in others)
                        or "never off a tank")
              + f"; Cripple on {len(blink)} for {median_s(blink)}, on tanks for "
              + (median_s(tanks) if (tanks := [span for span in blink if trace.role(span[0]) == "tank"]) else "0.0 s")
              + (", Mass Dispel by " + ", ".join(trace.name(rec["s"]) for rec in dispels) if dispels
                 else ", no Mass Dispel"))


def show_curses(trace: Trace) -> None:
    if not READER.live(trace):
        return
    curses = waves(aura_spans(trace, CURSES))
    if not curses:
        print("curses: none")
        return
    spans = [span for wave in curses for span in wave]
    late = [span for span in spans if span[2] - span[1] >= CURSE_MS]
    wrath = {rec.get("d") for rec in trace.of("dmg") if rec.get("sp") in WRATHS}
    print(f"curses: {len(curses)} casts, {len(spans)} players, {len(spans) - len(late)} removed in time; "
          f"{len(wrath)} hit by a curse that ended")
    for wave in curses:
        print(f"  {clock(wave[0][1])}  on {len(wave)}, off after {median_s(wave)} at the median, "
              f"the last after {max(stop - start for _, start, stop in wave) / 1000:.1f} s"
              + "".join(f", NOT REMOVED from {rs.who(trace, span[0])}" for span in wave if span in late))


def show_adds(trace: Trace) -> None:
    if not READER.live(trace):
        return
    raid = roster_guids(trace)
    tanks = {guid for guid in raid if trace.role(guid) == "tank"}
    first, last, tanked = {}, {}, {}
    on: dict[int, collections.Counter] = collections.defaultdict(collections.Counter)
    for when, rows in sightings(trace, ADDS):
        for guid, row in rows.items():
            if trace.entries.get(guid) not in ADDS or row[rs.SNAP_HEALTH] <= 0:
                continue
            first.setdefault(guid, when)
            last[guid] = when
            victim = row[rs.SNAP_TARGET]
            on[guid][victim] += 1
            if victim in tanks:
                tanked.setdefault(guid, when)
    if not first:
        print("adds: none")
        return
    print(f"adds: {len(first)}")
    end, order = rs.pull_end(trace), sorted(first, key=first.get)
    groups: list[list[int]] = []
    for guid in order:
        if groups and first[guid] - first[groups[-1][0]] < SAME_MS:
            groups[-1].append(guid)
        else:
            groups.append([guid])
    for group in groups:
        kinds = collections.Counter(ADDS[trace.entries[guid]] for guid in group)
        print(f"  {clock(first[group[0]])}  " + ", ".join(f"{count} {kind}" for kind, count in kinds.items()) + ": "
              + "; ".join(
                  (f"tank after {(tanked[guid] - first[guid]) / 1000:.1f} s" if guid in tanked else "NEVER ON A TANK")
                  + f", mostly on {rs.who(trace, on[guid].most_common(1)[0][0])}, "
                  + (f"alive at the end, {(end - first[guid]) / 1000:.0f} s" if end - last[guid] < 1500
                     else f"dead after {(last[guid] - first[guid]) / 1000:.0f} s") for guid in group))


def show_kicks(trace: Trace) -> None:
    if not READER.live(trace):
        return
    raid = roster_guids(trace)
    landed = {rec["t"] // 200 for rec in trace.of("dmg") if rec.get("sp") in EXPLOSIONS}
    kicks = [rec for rec in trace.of("cast") if rec.get("sp") in KICKS and rec.get("s") in raid
             and ADDS.get(trace.entries.get(rec.get("tgt"))) == "guardian"]
    casts = [int(rec["txt"]) for rec in notes(trace, CASTS_KEY) if str(rec.get("txt", "")).isdigit()]
    if not (landed or kicks or casts):
        print("guardian casts: none")
        return
    who = collections.Counter(rec["s"] for rec in kicks)
    print(f"guardian casts: {max(casts, default=0)}, {len(landed)} landed, {len(kicks)} kicks"
          + (" by " + ", ".join(f"{trace.name(guid)} {count}" for guid, count in who.most_common()) if who else ""))


def show_cooldowns(trace: Trace) -> None:
    if not READER.live(trace):
        return
    raid = roster_guids(trace)
    held = [(start, stop) for value, start, stop in rs.steps(trace, HELD_KEY) if value == "1"]
    uses = [rec for rec in trace.of("cast") if rec.get("sp") in DAMAGE_COOLDOWNS and rec.get("s") in raid
            and rec["t"] >= 0]
    inside = [rec for rec in uses if any(start <= rec["t"] < stop for start, stop in held)]
    lust = first_use(trace, HEROISM)
    print(f"burst: {len(uses)} cooldowns, {len(inside)} while held; held "
          + (", ".join(f"{clock(start)}-{clock(stop)}" for start, stop in held) or "never")
          + "; Heroism " + (clock(lust["t"]) if lust else "none"))


def show_buttons(trace: Trace) -> None:
    READER.show_tanks(trace)
    if not READER.live(trace):
        return
    uses = [f"{clock(rec['t'])} {trace.name(rec.get('g'))} {rec.get('txt', '')}" for rec in notes(trace, BUTTON_KEY)
            if rec.get("txt")]
    print("tank buttons: " + (", ".join(uses) or "none"))


SECTIONS = (*READER.sections[:1],
            ("blinks", "per blink who had him, the hold, Cripple removed", show_blinks),
            ("curses", "per curse how many were removed and how fast", show_curses),
            ("adds", "per wave when a tank had each add and when it died", show_adds),
            ("kicks", "guardians' Arcane Explosions cast, landed, kicked", show_kicks),
            ("burst", "cooldowns against the balcony, and Heroism", show_cooldowns),
            ("tanks", "who held the boss, tank buttons", show_buttons),
            *READER.sections[2:])


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
