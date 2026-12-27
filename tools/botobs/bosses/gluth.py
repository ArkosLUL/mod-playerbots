#!/usr/bin/env python3
"""Read a Gluth pull from a RaidObs trace: tank swaps, zombies, Enrage, Decimate, cooldowns.

    gluth.py <file>             every section
    gluth.py <file> --phases    fight, Decimate stun
    gluth.py <file> --lead      when damage started, who held back for the tank's threat
    gluth.py <file> --swaps     each change of tank and the wounds behind it
    gluth.py <file> --zombies   who had them, the slows, what he ate and healed from it
    gluth.py <file> --enrage    how long each Enrage stood and who removed it
    gluth.py <file> --decimate  the tank after it, the zombies killed and eaten
    gluth.py <file> --burst     cooldowns in and after the hold before Decimate
    gluth.py <file> --tanks     who held the boss, anyone but a tank by name
    gluth.py <file> --deaths    what killed the raid and when, by phase
    gluth.py <file> --summary   the banner and every section but the tanks

What the generic views miss here:

- **`gluth.phase` 2 is his own 3 s stun**, which begins with the Decimate damage. The Zombie Chow it weakens reach
  him well after it.
- **He heals 5% of his health per zombie he eats.** The trace has no heal for it: a zombie that vanishes beside him
  alive while he casts Zombie Chow Search was eaten.
"""
from __future__ import annotations

import collections
import dataclasses
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from bosses.naxxramas import DAMAGE_COOLDOWNS, Reader, creature_row  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.geometry import dist2, frames  # noqa: E402
from raidobs.trace import Trace, clock, roster_guids  # noqa: E402

ENCOUNTER = "gluth"
TITLE = "Gluth"
PHASE_KEY = "gluth.phase"
PHASES = {"1": "fight", "2": "Decimate"}
HOLDER_KEY = "gluth.holder"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),), leads=(("gluth", TITLE),))
SUMMARY = ("phases", "lead", "swaps", "zombies", "enrage", "decimate", "burst", "deaths")

ENTRIES = {15932, 351004}
ZOMBIES = {16360, 351069}
WOUNDS_KEY = "gluth.wounds"
KITER_KEY = "gluth.kiter"
HELD_KEY = "gluth.burst.held"
CHOW_SEARCH = 28404
ENRAGES = (28371, 54427)
DECIMATES = (28374, 54426)
TRANQUILIZING_SHOT = 19801
SLOWS = {2484: "Earthbind Totem", 13809: "Frost Trap"}

LOW_PCT = 10.0
HEAL_PCT = 5
EATEN_YARDS = 26.0
EATEN_MS = 600
CIRCLE_MIDDLE = (3282.0, -3157.0)
CIRCLE_YARDS = 15.0
STUN_MS = 3000
TANK_WATCH_MS = 10000
SAFE_PCT = 60.0


@dataclasses.dataclass
class Zombie:
    seen: list[tuple[int, list]]
    eaten: int | None = None

    @property
    def last(self) -> int:
        return self.seen[-1][0]

    def health(self, when: int) -> float:
        rows = [row for at, row in self.seen if at <= when]
        return float(rows[-1][rs.SNAP_HEALTH]) if rows else 100.0


def zombies(trace: Trace) -> list[Zombie]:
    found: dict[int, Zombie] = {}
    him: dict[int, list] = {}
    for snap in frames(trace):
        rows = {row[0]: row for row in snap.get("u", []) if len(row) > rs.SNAP_TARGET}
        boss = creature_row(trace, rows, ENTRIES)
        for guid, row in rows.items():
            if snap["t"] >= 0 and trace.entries.get(guid) in ZOMBIES and row[rs.SNAP_HEALTH] > 0:
                found.setdefault(guid, Zombie([])).seen.append((snap["t"], row))
                him[guid] = boss
    meals = [rec["t"] for rec in trace.of("cast") if rec.get("sp") == CHOW_SEARCH]
    for guid, zombie in found.items():
        close = him[guid] and dist2(him[guid][1:3], zombie.seen[-1][1][1:3]) <= EATEN_YARDS
        zombie.eaten = next((when for when in meals if close and 0 <= when - zombie.last <= EATEN_MS), None)
    return list(found.values())


def show_swaps(trace: Trace) -> None:
    if not READER.live(trace):
        return
    wounds, holders = rs.steps(trace, WOUNDS_KEY), rs.steps(trace, HOLDER_KEY)
    if not wounds:
        print(f"swaps: no {WOUNDS_KEY} note")
        return
    rows, before = [], None
    for value, start, _ in holders:
        guid = int(value) if value.isdigit() else 0
        if trace.role(guid) != "tank":
            continue
        if before and guid != before:
            count = rs.value_at(wounds, max(start - 1, 0))
            rows.append(f"  {clock(start)}  {trace.name(before)} with {count or 0} wound(s), then {trace.name(guid)}")
        before = guid
    print(f"swaps: {len(rows) or 'none'}, most wounds on a tank "
          f"{max(int(value) for value, _, _ in wounds if value.isdigit())}")
    print("".join(f"{row}\n" for row in rows), end="")


def show_zombies(trace: Trace) -> None:
    if not READER.live(trace):
        return
    pack = zombies(trace)
    meals = collections.Counter(clock(zombie.eaten) for zombie in pack if zombie.eaten is not None)
    eaten = sum(meals.values())
    print(f"zombies: {len(pack) or 'none'}, he ate {eaten} and healed {eaten * HEAL_PCT}% of his health"
          + (": " + ", ".join(f"{when} x{count}" for when, count in meals.items()) if meals else ""))
    kiters = [(int(value), start, stop) for value, start, stop in rs.steps(trace, KITER_KEY) if value.isdigit()
              and int(value)]
    print("kiter: " + (", ".join(f"{rs.who(trace, guid)} from {clock(start)}" for guid, start, _ in kiters)
                       or "nobody"))
    raid, held, total = roster_guids(trace), collections.Counter(), 0
    for zombie in pack:
        for _, row in zombie.seen:
            if row[rs.SNAP_HEALTH] > LOW_PCT:
                total += 1
                held[row[rs.SNAP_TARGET]] += 1
    if total:
        on_raid = [(guid, count) for guid, count in held.most_common() if guid in raid][:4]
        him = sum(count for guid, count in held.items() if trace.entries.get(guid) in ENTRIES)
        print("healthy ones ran at: " + ", ".join(
            [f"{rs.who(trace, guid)} {count / total:.0%}" for guid, count in on_raid] + [f"him {him / total:.0%}"]))
    show_circle(trace, kiters)


def show_circle(trace: Trace, kiters) -> None:
    if not kiters:
        return
    seen = there = 0
    for snap in frames(trace):
        kiter = next((guid for guid, start, stop in kiters if start <= snap["t"] < stop), None)
        for row in snap.get("u", []):
            if row[0] == kiter and len(row) > rs.SNAP_HEALTH and row[rs.SNAP_HEALTH] > 0:
                seen += 1
                there += dist2(row[1:3], CIRCLE_MIDDLE) <= CIRCLE_YARDS
    raid = roster_guids(trace)
    laid = [f"{SLOWS[rec['sp']]} {clock(rec['t'])} ({trace.name(rec['s'])})" for rec in trace.of("cast")
            if rec.get("sp") in SLOWS and rec.get("s") in raid and rec["t"] >= 0]
    print(f"kiter at the circle: {there / max(1, seen):.0%} of the time; slows: {', '.join(laid) or 'none'}")


def show_enrage(trace: Trace) -> None:
    if not READER.live(trace):
        return
    rages = [rec["t"] for rec in trace.of("cast") if rec.get("sp") in ENRAGES]
    shots = [rec for rec in trace.of("cast") if rec.get("sp") == TRANQUILIZING_SHOT]
    rows = []
    for index, start in enumerate(rages):
        stop = rages[index + 1] if index + 1 < len(rages) else rs.pull_end(trace)
        hits = [rec for rec in shots if start <= rec["t"] < stop]
        rows.append(f"  {clock(start)}  " + (f"off after {(hits[0]['t'] - start) / 1000:.1f} s "
                                             f"({trace.name(hits[0]['s'])}), {len(hits)} shot(s)"
                                             if hits else "nobody removed it"))
    print(f"Enrages: {len(rages) or 'none'}")
    print("".join(f"{row}\n" for row in rows), end="")


def tank_after(trace: Trace, when: int) -> str:
    holders, low, safe, at_move = rs.steps(trace, HOLDER_KEY), 100.0, None, None
    for snap in frames(trace):
        since = snap["t"] - when
        if not 0 <= since <= TANK_WATCH_MS:
            continue
        holder = rs.value_at(holders, snap["t"])
        row = next((row for row in snap.get("u", []) if str(row[0]) == holder and len(row) > rs.SNAP_HEALTH), None)
        if not row or trace.role(row[0]) != "tank":
            continue
        health = float(row[rs.SNAP_HEALTH])
        safe = since if safe is None and health >= SAFE_PCT and low < SAFE_PCT else safe
        if since >= STUN_MS:
            at_move = health if at_move is None else at_move
        low = min(low, health)
    return (f"tank at {at_move:.0f}% when he moved, " if at_move is not None else "tank not seen, ") + \
           (f"over {SAFE_PCT:.0f}% after {safe / 1000:.1f} s" if safe is not None else f"never over {SAFE_PCT:.0f}%")


def show_decimate(trace: Trace) -> None:
    if not READER.live(trace):
        return
    casts = [rec["t"] for rec in trace.of("cast") if rec.get("sp") in DECIMATES]
    if not casts:
        print("Decimate: none")
        return
    pack = zombies(trace)
    for index, when in enumerate(casts):
        stop = casts[index + 1] if index + 1 < len(casts) else rs.pull_end(trace)
        low = [zombie for zombie in pack if zombie.last >= when and zombie.health(when + 1000) <= LOW_PCT
               and zombie.seen[0][0] <= when]
        gone = [zombie for zombie in low if zombie.last < stop - EATEN_MS]
        eaten = [zombie.eaten for zombie in gone if zombie.eaten is not None]
        killed = [zombie.last for zombie in gone if zombie.eaten is None]
        print(f"Decimate {clock(when)}: {tank_after(trace, when)}")
        print(f"  low zombies {len(low)}: killed {len(killed)}"
              + (f", the last after {(max(killed) - when) / 1000:.1f} s" if killed else "")
              + f", eaten {len(eaten)}" + (f", the first after {(min(eaten) - when) / 1000:.1f} s" if eaten else ""))


def show_cooldowns(trace: Trace) -> None:
    if not READER.live(trace):
        return
    raid, holds = roster_guids(trace), [(start, stop) for value, start, stop in rs.steps(trace, HELD_KEY)
                                        if value == "1"]
    uses = [rec for rec in trace.of("cast") if rec.get("sp") in DAMAGE_COOLDOWNS and rec.get("s") in raid
            and rec["t"] >= 0]
    print(f"cooldowns used: {len(uses) or 'none'}" + (f", the first at {clock(uses[0]['t'])}" if uses else ""))
    for start, stop in holds:
        inside = sum(start <= rec["t"] < stop for rec in uses)
        after = sum(stop <= rec["t"] < stop + TANK_WATCH_MS for rec in uses)
        print(f"  held {clock(start)}-{clock(stop)}: {inside} used in the hold, {after} in the 10 s after")


SECTIONS = (*READER.sections[:1],
            ("swaps", "each change of tank and the wounds behind it", show_swaps),
            ("zombies", "who had them, the slows, what he ate and healed from it", show_zombies),
            ("enrage", "how long each Enrage stood and who removed it", show_enrage),
            ("decimate", "the tank after it, the zombies killed and eaten", show_decimate),
            ("burst", "cooldowns in and after the hold before Decimate", show_cooldowns),
            *READER.sections[1:])


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
