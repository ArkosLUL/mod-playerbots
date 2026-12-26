#!/usr/bin/env python3
"""Read a Patchwerk pull from a RaidObs trace: who took the Hateful Strikes, threat, places, tank buttons, heals.

    patchwerk.py <file>            every section
    patchwerk.py <file> --phases   says the fight has one phase
    patchwerk.py <file> --strikes  who took the Hateful Strikes, anyone but a soaker by name
    patchwerk.py <file> --opener   when each duty reached him, when the raid opened, who was braked for how long
    patchwerk.py <file> --places   where he was held and drifted to, the ranged camp, who stood under the floor
    patchwerk.py <file> --buttons  the soakers' buttons one by one, the saves in his Frenzy
    patchwerk.py <file> --heals    heals ahead and spike answers
    patchwerk.py <file> --burst    when the hold on cooldowns ended and what came first
    patchwerk.py <file> --tanks    who held the boss, anyone but a tank by name
    patchwerk.py <file> --deaths   what killed the raid and when
    patchwerk.py <file> --summary  the banner and every section but the phases and tanks

What the generic views miss here:

- **A soaker is a duty**, not a role: `patchwerk.duty` says `soaker` for a tank, `stand in` for a damage dealer who
  took a dead one's place.
- **The strike list is his threat list in melee reach.** A melee braked for most of the pull is under a soaker who
  makes too little threat, not a slow bot.
"""
from __future__ import annotations

import collections
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from bosses.naxxramas import Reader, creature_row, show_burst, sightings  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.geometry import dist2  # noqa: E402
from raidobs.healing import ahead_line, prediction_row, spike_line  # noqa: E402
from raidobs.trace import Trace, clock, notes, roster_guids  # noqa: E402

ENCOUNTER = "patchwerk"
TITLE = "Patchwerk"
HOLDER_KEY = "patchwerk.holder"
READER = Reader(ENCOUNTER, TITLE, holders=((HOLDER_KEY, TITLE),))
SUMMARY = ("strikes", "opener", "places", "buttons", "heals", "burst", "deaths")

ENTRIES = {16028, 351028}
STRIKES = (28308, 59192)
DUTY_KEY = "patchwerk.duty"
SOAKS = frozenset({"soaker", "stand in"})
OPENED_KEY = "patchwerk.opened"
BRAKE_KEY = "patchwerk.brake"
BURST_KEY = "patchwerk.burst"
REACH_YARDS = 9.0
SETTLED_MS = 10000
FLOOR_BELOW_YARDS = 2.0
FRENZY_PCT = 5.0
SAVES = {33206: "Pain Suppression", 47788: "Guardian Spirit", 6940: "Hand of Sacrifice"}


def duty_at(duties, guid: int, when: int) -> str:
    return rs.value_at(duties.get(guid, []), when)


def show_strikes(trace: Trace) -> None:
    if not READER.live(trace):
        return
    duties, taken, strays = rs.values_by_bot(trace, DUTY_KEY), collections.Counter(), []
    for rec in trace.of("dmg"):
        if rec.get("sp") not in STRIKES:
            continue
        duty = duty_at(duties, rec["d"], rec["t"])
        taken[(rs.who(trace, rec["d"]), duty)] += 1
        if duty not in SOAKS:
            strays.append(f"  {clock(rec['t'])}  {rs.who(trace, rec['d'])} as {duty}: {rec.get('a', 0) / 1000:.1f}k")
    total = sum(taken.values())
    print(f"Hateful Strikes that hit: {total or 'none'}"
          + (f", {len(strays)} on somebody who does not soak" if total else ""))
    print("".join(f"  {name} as {duty}: {count}\n" for (name, duty), count in taken.most_common()), end="")
    if strays:
        print("strays:\n" + "\n".join(strays))


def show_opener(trace: Trace) -> None:
    if not READER.live(trace):
        return
    duties, reached = rs.values_by_bot(trace, DUTY_KEY), {}
    for when, rows in sightings(trace, ENTRIES):
        boss = creature_row(trace, rows, ENTRIES)
        for guid in duties:
            if guid in rows and rows[guid][rs.SNAP_HEALTH] > 0 and dist2(rows[guid][1:3], boss[1:3]) <= REACH_YARDS:
                reached.setdefault(guid, when)
    opened = next((start for value, start, _ in rs.steps(trace, OPENED_KEY) if value == "1"), None)
    print("opened: " + (f"at {clock(opened)}" if opened is not None else f"no {OPENED_KEY} note"))
    for duty in ("main tank", "soaker", "melee"):
        came = sorted((when, trace.name(guid)) for guid, when in reached.items() if duty_at(duties, guid, when) == duty)
        print(f"  {duty} at him: " + (", ".join(f"{name} {clock(when)}" for when, name in came) or "nobody"))
    braked = {guid: sum(stop - start for value, start, stop in spans if value == "1") / 1000
              for guid, spans in rs.values_by_bot(trace, BRAKE_KEY).items()}
    print("braked: " + (", ".join(f"{trace.name(guid)} {seconds:.0f} s" for guid, seconds in
                                  sorted(braked.items(), key=lambda item: -item[1]) if seconds) or "nobody"))


def show_places(trace: Trace) -> None:
    if not READER.live(trace):
        return
    raid, home, drift, low = roster_guids(trace), None, 0.0, {}
    for when, rows in sightings(trace, ENTRIES):
        boss = creature_row(trace, rows, ENTRIES)
        if when >= SETTLED_MS:
            home = home or boss[1:3]
            drift = max(drift, dist2(boss[1:3], home))
        for guid in raid & set(rows):
            if boss[3] - rows[guid][3] > FLOOR_BELOW_YARDS and rows[guid][rs.SNAP_HEALTH] > 0:
                low.setdefault(guid, when)
    if home is None:
        print("held: never seen after the opener")
        return
    camps = [rec.get("txt") for rec in notes(trace, "patchwerk.camp")]
    print(f"held at ({home[0]:.0f}, {home[1]:.0f}), {drift:.0f} yd of drift from then on; "
          f"ranged camp {', '.join(map(str, camps)) or 'never set'}")
    print("under the floor he stands on: " + (", ".join(f"{trace.name(guid)} from {clock(when)}"
                                                       for guid, when in low.items()) or "nobody"))


def show_buttons(trace: Trace) -> None:
    if not READER.live(trace):
        return
    rs.show_moments(trace, "patchwerk.defensive", "soakers' buttons")
    frenzy = next((when for when, rows in sightings(trace, ENTRIES)
                   if creature_row(trace, rows, ENTRIES)[rs.SNAP_HEALTH] <= FRENZY_PCT), None)
    if frenzy is None:
        print("Frenzy: never")
        return
    saves = [f"{SAVES[rec['sp']]} on {trace.name(rec.get('tgt'))} {clock(rec['t'])}" for rec in trace.of("cast")
             if rec.get("sp") in SAVES and rec["t"] >= frenzy]
    print(f"Frenzy from {clock(frenzy)}: " + (", ".join(saves) or "no save"))


def show_heals(trace: Trace) -> None:
    if not READER.live(trace):
        return
    row = prediction_row(trace, "patchwerk.ahead", "patchwerk.spike")
    print(ahead_line([row], max(rs.pull_end(trace) / 60000, 1 / 60)))
    print(spike_line([row]))


def show_cooldowns(trace: Trace) -> None:
    if READER.live(trace):
        show_burst(trace, BURST_KEY)


SECTIONS = (*READER.sections[:1],
            ("strikes", "who took the Hateful Strikes, anyone but a soaker by name", show_strikes),
            ("opener", "when each duty reached him, when the raid opened, who was braked for how long", show_opener),
            ("places", "where he was held and drifted to, the ranged camp, who stood under the floor", show_places),
            ("buttons", "the soakers' buttons one by one, the saves in his Frenzy", show_buttons),
            ("heals", "heals ahead and spike answers", show_heals),
            ("burst", "when the hold on cooldowns ended and what came first", show_cooldowns),
            *READER.sections[1:])


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
