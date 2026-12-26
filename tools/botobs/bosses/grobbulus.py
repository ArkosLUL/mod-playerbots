#!/usr/bin/env python3
"""Read a Grobbulus pull from a RaidObs trace: stops, injections, clouds, Slime Spray, slimes, cooldowns.

    grobbulus.py <file>               every section
    grobbulus.py <file> --phases      says the fight has one phase
    grobbulus.py <file> --stops       how fast he left each cloud of his, how far from the middle he stood
    grobbulus.py <file> --injections  per injection: way to the spot, who was near, how it ended, who was hit
    grobbulus.py <file> --clouds      damage taken in clouds, by role and by name
    grobbulus.py <file> --spray       who stood in the Slime Spray
    grobbulus.py <file> --slimes      how long the Fallout Slimes lived and whom they were on
    grobbulus.py <file> --burst       when the hold on damage cooldowns ended
    grobbulus.py <file> --buttons     the tank's buttons before a Slime Spray
    grobbulus.py <file> --tanks       who held the boss, anyone but a tank by name
    grobbulus.py <file> --deaths      what killed the raid and when
    grobbulus.py <file> --summary     the banner and every section but the tanks

What the generic views miss here:

- **An injection blasts when it ends, by a dispel too**, and leaves a cloud at the player's feet.
- **`grobbulus.spot` is the injected bot's own place**, `0` once the injection is gone.
"""
from __future__ import annotations

import collections
import pathlib
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from bosses.naxxramas import Reader, aura_spans, creature_row, show_burst, sightings  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.geometry import dist2  # noqa: E402
from raidobs.trace import Trace, clock, roster_guids  # noqa: E402

ENCOUNTER = "grobbulus"
TITLE = "Grobbulus"
HOLDER_KEY = "grobbulus.holder"
READER = Reader(ENCOUNTER, TITLE, holders=((HOLDER_KEY, TITLE),))
SUMMARY = ("phases", "stops", "injections", "clouds", "spray", "slimes", "burst", "buttons", "deaths")

ENTRIES = {15931, 351003}
SLIMES = {16290, 351067}
SPOT_KEY = "grobbulus.spot"
BURST_KEY = "grobbulus.burst"
BUTTON_KEY = "grobbulus.defensive"
CLOUD_CAST = 28240
INJECTION = 28169
BLAST = 28206
CLOUDS = (28241, 54363)
SLIME_CLOUDS = (28153, 54368)
SPRAYS = (28157, 54364)
CURES = {528, 526, 1152, 4987, 51886}

MIDDLE = (3281.23, -3310.38)
OFF_CLOUD_YARDS = 12.0
AT_SPOT_YARDS = 2.5
BLAST_YARDS = 20.0
AROUND_MS = 1000
STILL_YARDS = 0.5


def show_stops(trace: Trace) -> None:
    if not READER.live(trace):
        return
    him = [(when, creature_row(trace, rows, ENTRIES)) for when, rows in sightings(trace, ENTRIES)]
    drops = [rec["t"] for rec in trace.of("cast") if rec.get("sp") == CLOUD_CAST
             and trace.entries.get(rec.get("s")) in ENTRIES]
    waits = []
    for drop in drops:
        path = [(when, row) for when, row in him if when >= drop]
        off = next((when for when, row in path if dist2(row[1:3], path[0][1][1:3]) >= OFF_CLOUD_YARDS), None)
        waits.append((drop, off - drop if off is not None else None))
    left = [wait / 1000 for _, wait in waits if wait is not None]
    stood = [dist2(row[1:3], MIDDLE) for (_, before), (_, row) in zip(him, him[1:])
             if dist2(before[1:3], row[1:3]) <= STILL_YARDS]
    print(f"clouds of his: {len(drops) or 'none'}"
          + (f", {OFF_CLOUD_YARDS:.0f} yd off after {sum(left) / len(left):.1f} s on average, {max(left):.1f} s at worst"
             if left else ""))
    if stood:
        stood.sort()
        print(f"he stood {stood[len(stood) // 2]:.0f} yd from the middle ({stood[0]:.0f} to {stood[-1]:.0f})")
    for drop, wait in waits:
        if wait is None:
            print(f"  {clock(drop)}  never left it")


def spot_at(trace: Trace, guid: int, start: int, stop: int) -> tuple[float, float] | None:
    for rec in trace.of("note"):
        if rec.get("k") == SPOT_KEY and rec.get("g") == guid and start <= rec["t"] <= stop:
            numbers = re.findall(r"-?\d+(?:\.\d+)?", str(rec.get("txt", "")))
            if len(numbers) >= 2:
                return float(numbers[0]), float(numbers[1])
    return None


def show_injections(trace: Trace) -> None:
    if not READER.live(trace):
        return
    raid = roster_guids(trace)
    seen = [(when, {guid: row for guid, row in rows.items() if guid in raid and row[rs.SNAP_HEALTH] > 0})
            for when, rows in sightings(trace, ENTRIES)]
    spans = sorted((span for span in aura_spans(trace, (INJECTION,)) if span[2] < rs.pull_end(trace)),
                   key=lambda span: span[1])
    rows, bad, cured = [], 0, 0
    for guid, start, stop in spans:
        spot = spot_at(trace, guid, start - AROUND_MS, stop)
        there = next((when for when, bodies in seen if spot and start <= when <= stop and guid in bodies
                      and dist2(bodies[guid][1:3], spot) <= AT_SPOT_YARDS), None)
        last = next((bodies for when, bodies in reversed(seen) if when <= stop and guid in bodies), {})
        near = sum(other != guid and dist2(row[1:3], last[guid][1:3]) <= BLAST_YARDS for other, row in last.items())
        cure = next((rec for rec in trace.of("cast") if rec.get("sp") in CURES and rec.get("tgt") == guid
                     and abs(stop - rec["t"]) <= AROUND_MS), None)
        hit = {rec["d"] for rec in trace.of("dmg") if rec.get("sp") == BLAST and rec.get("d") in raid
               and rec["d"] != guid and abs(rec["t"] - stop) <= AROUND_MS}
        bad += bool(hit)
        cured += cure is not None
        rows.append(f"  {clock(start)}  {rs.who(trace, guid)}: "
                    + (f"at the spot after {(there - start) / 1000:.1f} s" if there is not None
                       else "never at the spot" if spot else "no spot")
                    + (f", cured by {trace.name(cure['s'])}" if cure else ", ran out")
                    + f" after {(stop - start) / 1000:.1f} s, {near} within {BLAST_YARDS:.0f} yd, {len(hit)} hit")
    print(f"injections: {len(rows) or 'none'}" + (f", {cured} cured, {bad} hit somebody else" if rows else ""))
    print("".join(f"{row}\n" for row in rows), end="")


def taken(trace: Trace, spells) -> tuple[collections.Counter, collections.Counter]:
    raid, amounts, hits = roster_guids(trace), collections.Counter(), collections.Counter()
    for rec in trace.of("dmg"):
        if rec.get("sp") in spells and rec.get("d") in raid:
            amounts[rec["d"]] += rec.get("a", 0)
            hits[rec["d"]] += 1
    return amounts, hits


def by_role(trace: Trace, counts: collections.Counter) -> collections.Counter:
    roles: collections.Counter = collections.Counter()
    for guid, count in counts.items():
        roles[trace.role(guid)] += count
    return roles


def show_clouds(trace: Trace) -> None:
    if not READER.live(trace):
        return
    for label, spells in (("clouds", CLOUDS), ("slimes' own clouds", SLIME_CLOUDS)):
        amounts, _ = taken(trace, spells)
        print(f"damage in {label}: " + (", ".join(f"{role} {amount / 1000:.0f}k" for role, amount
                                                  in by_role(trace, amounts).most_common()) or "none"))
        if amounts and spells is CLOUDS:
            print("  most: " + ", ".join(f"{rs.who(trace, guid)} {amount / 1000:.0f}k"
                                         for guid, amount in amounts.most_common(4)))


def show_spray(trace: Trace) -> None:
    if not READER.live(trace):
        return
    casts = [rec for rec in trace.of("cast") if rec.get("sp") in SPRAYS]
    _, hits = taken(trace, SPRAYS)
    print(f"Slime Sprays: {len(casts) or 'none'}, hits: "
          + (", ".join(f"{role} {count}" for role, count in by_role(trace, hits).most_common()) or "none"))
    wrong = [f"{rs.who(trace, guid)} x{count}" for guid, count in hits.most_common() if trace.role(guid) != "tank"]
    if wrong:
        print("  no tank: " + ", ".join(wrong))


def show_slimes(trace: Trace) -> None:
    if not READER.live(trace):
        return
    found = [slime for slime in rs.creatures(trace, SLIMES).values() if slime["first"] >= 0]
    if not found:
        print("slimes: none")
        return
    lives = [(slime["last"] - slime["first"]) / 1000 for slime in found]
    held: collections.Counter = collections.Counter()
    for slime in found:
        held.update(slime["held"])
    print(f"slimes: {len(found)}, alive {sum(lives) / len(lives):.1f} s on average, {max(lives):.1f} s at worst")
    print("  on: " + (", ".join(f"{'pet' if role == '?' else role} {seconds:.0f} s" for role, seconds
                               in by_role(trace, held).most_common()) or "nobody seen"))


def show_cooldowns(trace: Trace) -> None:
    if READER.live(trace):
        show_burst(trace, BURST_KEY)


def show_buttons(trace: Trace) -> None:
    if not READER.live(trace):
        return
    pressed = [rec for rec in trace.of("note") if rec.get("k") == BUTTON_KEY]
    print(f"tank's buttons: {len(pressed) or 'none'}")
    for rec in pressed:
        print(f"  {clock(rec['t'])}  {rs.who(trace, rec['g'])}: {rec['txt']}")


SECTIONS = (*READER.sections[:1],
            ("stops", "how fast he left each cloud of his, how far from the middle he stood", show_stops),
            ("injections", "per injection: way to the spot, who was near, how it ended, who was hit", show_injections),
            ("clouds", "damage taken in clouds, by role and by name", show_clouds),
            ("spray", "who stood in the Slime Spray", show_spray),
            ("slimes", "how long the Fallout Slimes lived and whom they were on", show_slimes),
            ("burst", "when the hold on damage cooldowns ended", show_cooldowns),
            ("buttons", "the tank's buttons before a Slime Spray", show_buttons),
            *READER.sections[1:])


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
