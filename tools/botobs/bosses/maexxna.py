#!/usr/bin/env python3
"""Read a Maexxna pull from a RaidObs trace: phases, cocoons, Web Sprays, falls, tanks, deaths.

    maexxna.py <file>             every section
    maexxna.py <file> --phases    above 30%, Frenzy, below 30%
    maexxna.py <file> --cocoons   each cocoon: where it stood, how long it held, who shot it
    maexxna.py <file> --sprays    each Web Spray: the tank's health, cover and poison, the spiderlings left
    maexxna.py <file> --floor     when the raid opened fire; who fell below the floor
    maexxna.py <file> --tanks     who held the boss, anyone but a tank by name
    maexxna.py <file> --deaths    what killed the raid and when, by phase
    maexxna.py <file> --summary   the banner and every section but the tanks

What the generic views miss here:

- **`maexxna.phase` is a health band**, the one under which she casts her Frenzy.
- **A cocoon can hang on the wall.** Its third coordinate tells: the floor there is at 295 to 305, a hanging one
  is above 310. It stands as long as its player carries the Web Wrap stun, 60 s if nobody breaks it.
- **The room is a bowl over nothing.** A bot below 285 has fallen through it and is out of the fight.
"""
from __future__ import annotations

import pathlib
import statistics
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from bosses.naxxramas import Reader, aura_spans  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.geometry import frames  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, roster_guids  # noqa: E402

ENCOUNTER = "maexxna"
TITLE = "Maexxna"
PHASE_KEY = "maexxna.phase"
PHASES = {"1": "above 30%", "2": "Frenzy, below 30%"}
HOLDER_KEY = "maexxna.holder"
CREW_KEY = "maexxna.crew"
OPENED_KEY = "maexxna.opened"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),))
SUMMARY = ("phases", "cocoons", "sprays", "floor", "deaths")

WEB_WRAP = (28622,)
COCOONS = frozenset({16486, 30183, 351079})
SETTLED_MS = 1000
DIED_WITHIN_MS = 500

WEB_SPRAY = (29484, 54125)
SPRAY_MS = 6000
NECROTIC_POISON = (54121, 28776)
SPIDERLINGS = frozenset({17055, 29279, 351088})
COVER = (12976, 871, 498, 22812, 22842, 61336, 55233, 48792, 33206, 47788, 6940)
FLOOR_Z = 285.0


def died_inside(trace: Trace, guid: int, stop: int) -> bool:
    return any(death.get("g") == guid and abs(death["t"] - stop) <= DIED_WITHIN_MS for death in combat_deaths(trace))


def first_shot(trace: Trace, crew: set[int], start: int, stop: int) -> int | None:
    return next((rec["t"] for rec in trace.of("cast")
                 if start <= rec["t"] <= stop and rec.get("s") in crew
                 and trace.entries.get(rec.get("tgt")) in COCOONS), None)


def show_cocoons(trace: Trace) -> None:
    if not READER.live(trace):
        return
    wraps = sorted(aura_spans(trace, WEB_WRAP), key=lambda row: row[1])
    if not wraps:
        print("cocoons: nobody was wrapped")
        return
    died = [died_inside(trace, guid, stop) for guid, _, stop in wraps]
    held = [stop - start for (_, start, stop), dead in zip(wraps, died) if not dead]
    freed = (f"the others held {statistics.median(held) / 1000:.1f} s at the median, {max(held) / 1000:.1f} s at most"
             if held else "nobody was freed")
    print(f"cocoons: {len(wraps)}, {sum(died)} died inside; {freed}")
    duties = rs.values_by_bot(trace, CREW_KEY)
    for (guid, start, stop), dead in zip(wraps, died):
        crew = {bot for bot, spans in duties.items()
                if any(value == str(guid) and rs.overlap((begin, end), (start, stop)) for value, begin, end in spans)}
        row = rs.alive_at(trace, min(start + SETTLED_MS, stop)).get(guid)
        where = "at ({:.0f}, {:.0f}, {:.0f})".format(*row[1:4]) if row else "unseen"
        shot = first_shot(trace, crew, start, stop)
        print(f"  {clock(start)}  {rs.who(trace, guid)} {where} "
              f"{'died' if dead else 'free'} after {(stop - start) / 1000:.1f} s, crew "
              + (", ".join(sorted(trace.name(bot) for bot in crew)) or "none")
              + (f", first shot after {(shot - start) / 1000:.1f} s" if shot is not None else ", no shot"))


def sprays(trace: Trace) -> list[int]:
    starts: list[int] = []
    for start in sorted(start for _, start, _ in aura_spans(trace, WEB_SPRAY)):
        if not starts or start - starts[-1] > SPRAY_MS:
            starts.append(start)
    return starts


def standing_on(spans: dict[int, dict], spells: tuple[int, ...], guid: int, when: int) -> list[int]:
    return [spell for spell in spells if any(start <= when < stop for start, stop in spans[spell].get(guid, []))]


def show_sprays(trace: Trace) -> None:
    if not READER.live(trace):
        return
    holders, lines, bare, poisoned, overrun = rs.steps(trace, HOLDER_KEY), [], 0, 0, 0
    spans = {spell: rs.aura_spans(trace, spell) for spell in COVER + NECROTIC_POISON}
    for when in sprays(trace):
        holder = rs.value_at(holders, when)
        tank = int(holder) if holder.isdigit() else 0
        rows = rs.alive_at(trace, when)
        lowest = [row[rs.SNAP_HEALTH] for snap in frames(trace) if when <= snap["t"] <= when + SPRAY_MS
                  for row in snap.get("u", []) if row[0] == tank and len(row) > rs.SNAP_HEALTH]
        health = f"{rows[tank][rs.SNAP_HEALTH]:.0f}% to {min(lowest):.0f}%" if tank in rows and lowest else "unseen"
        cover = [trace.spell(spell) for spell in standing_on(spans, COVER, tank, when)]
        poison = standing_on(spans, NECROTIC_POISON, tank, when)
        left = sum(trace.entries.get(guid) in SPIDERLINGS for guid in rows)
        bare, poisoned, overrun = bare + (not cover), poisoned + bool(poison), overrun + bool(left)
        lines.append(f"  {clock(when)}  {rs.who(trace, tank) if tank else 'nobody'} {health}, "
                     f"{', '.join(cover) or 'no cover'}{', Necrotic Poison' if poison else ''}, {left} spiderlings")
    if not lines:
        print("Web Sprays: none")
        return
    print(f"Web Sprays: {len(lines)}; {bare} without cover on the tank, {poisoned} with Necrotic Poison on him, "
          f"{overrun} with spiderlings alive")
    print("\n".join(lines))


def show_floor(trace: Trace) -> None:
    if not READER.live(trace):
        return
    opened = next((start for value, start, _ in rs.steps(trace, OPENED_KEY) if value == "1"), None)
    print("opened fire: " + (f"at {clock(opened)}" if opened is not None else f"no {OPENED_KEY} note"))
    raid, below, falls = roster_guids(trace), set(), []
    for snap in frames(trace):
        for row in snap.get("u", []):
            if row[0] not in raid or len(row) <= rs.SNAP_HEALTH or row[rs.SNAP_HEALTH] <= 0:
                continue
            if row[3] >= FLOOR_Z:
                below.discard(row[0])
            elif row[0] not in below:
                below.add(row[0])
                falls.append((snap["t"], row[0]))
    print(f"below the floor: {len(falls) or 'nobody'}" + "".join(
        f"\n  {clock(when)}  {rs.who(trace, guid)}" for when, guid in falls))


SECTIONS = (*READER.sections[:1],
            ("cocoons", "each cocoon: where it stood, how long it held, who shot it", show_cocoons),
            ("sprays", "each Web Spray: the tank's health, cover and poison, the spiderlings left", show_sprays),
            ("floor", "when the raid opened fire; who fell below the floor", show_floor),
            *READER.sections[1:])


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
