#!/usr/bin/env python3
"""Read an Instructor Razuvious pull from a RaidObs trace: controllers, turns, Understudies, support, deaths.

    instructor_razuvious.py <file>            every section
    instructor_razuvious.py <file> --phases   says the fight has one phase
    instructor_razuvious.py <file> --control  who controlled, when the first control stood, each renewal
    instructor_razuvious.py <file> --turns    how fast each taunt followed its call, how long he was loose and on whom
    instructor_razuvious.py <file> --studies  the lowest health of each Understudy, and which were spares
    instructor_razuvious.py <file> --support  his health at the first taunt, Heroism, Jagged Knives, buttons
    instructor_razuvious.py <file> --tanks    who held the boss, anyone but a tank by name
    instructor_razuvious.py <file> --deaths   what killed the raid and when
    instructor_razuvious.py <file> --summary  the banner and every section but the tanks

What the generic views miss here:

- **`razuvious.holder` should be an Understudy**, a creature a bot controls. From the first taunt on, every
  second on a player is a hole in the turns, tanks included.
- **`razuvious.turn` names the controller who was called**, and empties when his taunt has landed.
- **A renewal shows as the duty "cast control"** after the first control: the Understudy is loose until it ends.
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

ENCOUNTER = "instructor-razuvious"
TITLE = "Instructor Razuvious"
HOLDER_KEY = "razuvious.holder"
OPENED_KEY = "razuvious.opened"
FIRST_KEY = "razuvious.first"
SECOND_KEY = "razuvious.second"
FIRST_STUDY_KEY = "razuvious.firststudy"
SECOND_STUDY_KEY = "razuvious.secondstudy"
TURN_KEY = "razuvious.turn"
STUDY_HEALER_KEY = "razuvious.studyhealer"
DEFENSIVE_KEY = "razuvious.defensive"
DUTY_KEY = "razuvious.duty"
READER = Reader(ENCOUNTER, TITLE, holders=((HOLDER_KEY, TITLE),))
SUMMARY = ("control", "turns", "studies", "support", "deaths")

NPC_RAZUVIOUS = 16061
NPC_UNDERSTUDY = 16803
HOLDING = ("control", "guard")
RECASTING = "cast control"
LATE_MS = 1500
DEAD_PCT = 3.0
JAGGED_KNIFE = 55550
HEROISM = (2825, 32182)


def opened_at(trace: Trace) -> int | None:
    return next((start for value, start, _ in rs.steps(trace, OPENED_KEY) if value == "1"), None)


def renewals(trace: Trace) -> list[tuple[int, int, int]]:
    """(controller, from, to) for each time a controller cast again after it had an Understudy."""
    found = []
    for guid, spans in rs.values_by_bot(trace, DUTY_KEY).items():
        held = False
        for value, start, stop in spans:
            held = held or value in HOLDING
            if held and value == RECASTING:
                found.append((guid, start, stop))
    return sorted(found, key=lambda row: row[1])


def lowest_health(trace: Trace, guid: int) -> float:
    return min((row[5] for rec in trace.of("snap") for row in rec["u"] if row[0] == guid and len(row) > 5), default=100.0)


def health_at(trace: Trace, entry: int, when: int) -> float | None:
    """The last health a snapshot showed for a creature of this entry up to `when`."""
    seen = None
    for rec in trace.of("snap"):
        if rec["t"] > when:
            break
        seen = next((row[5] for row in rec["u"] if trace.entries.get(row[0]) == entry and len(row) > 5), seen)
    return seen


def show_control(trace: Trace) -> None:
    if not READER.live(trace):
        return
    seats = [[(int(value), start) for value, start, _ in rs.steps(trace, key) if value != rs.NOBODY]
             for key in (FIRST_KEY, SECOND_KEY)]
    print("controllers: " + ("; ".join(" then ".join(f"{rs.who(trace, guid)} at {clock(start)}" for guid, start in seat)
                                       for seat in seats if seat) or f"no {FIRST_KEY} note"))
    starts = [(start, guid) for guid, spans in rs.values_by_bot(trace, DUTY_KEY).items()
              for value, start, _ in spans if value in HOLDING]
    print("first control: " + (f"{clock(min(starts)[0])} by {rs.who(trace, min(starts)[1])}" if starts else "never"))
    again = renewals(trace)
    away = [stop - start for _, start, stop in again]
    print(f"renewals: {len(again) or 'none'}" + (f"; without an Understudy {statistics.median(away) / 1000:.1f} s at the "
                                                 f"median, {max(away) / 1000:.1f} s at most" if away else ""))
    for guid, start, stop in again:
        print(f"  {clock(start)}  {rs.who(trace, guid)} for {(stop - start) / 1000:.1f} s")


def show_turns(trace: Trace) -> None:
    if not READER.live(trace):
        return
    opened = opened_at(trace)
    if opened is None:
        print("first taunt: never")
        return
    print(f"first taunt: {clock(opened)}")
    calls = [(int(value), start, stop) for value, start, stop in rs.steps(trace, TURN_KEY)
             if value != rs.NOBODY and start >= opened]
    order = " ".join(rs.who(trace, guid).split(" ")[0] for guid, _, _ in calls)
    print(f"turns called: {len(calls) or 'none'}" + (f"; {order}" if calls else ""))
    for guid, start, stop in calls:
        if stop - start > LATE_MS:
            print(f"  {clock(start)}  {rs.who(trace, guid)} took {(stop - start) / 1000:.1f} s")
    loose: collections.Counter = collections.Counter()
    spans = []
    for value, start, stop in rs.steps(trace, HOLDER_KEY):
        start = max(start, opened)
        if start < stop and (value == rs.NOBODY or is_player(int(value))):
            loose["nobody" if value == rs.NOBODY else rs.who(trace, int(value))] += stop - start
            spans.append((start, stop, value))
    print("loose after the first taunt: " + (f"{sum(loose.values()) / 1000:.1f} s; " + ", ".join(
        f"{name} {spent / 1000:.1f} s" for name, spent in loose.most_common()) if loose else "never"))
    for start, stop, value in spans:
        if value != rs.NOBODY and stop - start > LATE_MS:
            print(f"  {clock(start)}  on {rs.who(trace, int(value))} for {(stop - start) / 1000:.1f} s")


def show_studies(trace: Trace) -> None:
    if not READER.live(trace):
        return
    paired = {int(value) for key in (FIRST_STUDY_KEY, SECOND_STUDY_KEY)
              for value, _, _ in rs.steps(trace, key) if value != rs.NOBODY}
    seen = sorted(rs.creatures(trace, {NPC_UNDERSTUDY}))
    if not seen:
        print("Understudies: none seen")
        return
    low = {guid: lowest_health(trace, guid) for guid in seen}
    print(f"Understudies: {len(seen)}, {sum(health < DEAD_PCT for health in low.values())} died; " + ", ".join(
        f"{'controlled' if guid in paired else 'spare'} down to {low[guid]:.0f}%" for guid in seen))


def show_support(trace: Trace) -> None:
    if not READER.live(trace):
        return
    opened = opened_at(trace)
    health = health_at(trace, NPC_RAZUVIOUS, opened) if opened is not None else None
    heroism = next((rec["t"] for rec in trace.of("cast") if rec.get("sp") in HEROISM), None)
    print(f"his health at the first taunt: {f'{health:.1f}%' if health is not None else 'not seen'}; Heroism at "
          f"{clock(heroism) if heroism is not None else 'never'}")
    healers = {guid for guid, spans in rs.values_by_bot(trace, STUDY_HEALER_KEY).items()
               if any(value == "1" for value, _, _ in spans)}
    print("healed the Understudies: " + (", ".join(sorted(rs.who(trace, guid) for guid in healers)) or "nobody"))
    knives = collections.Counter(rec["d"] for rec in trace.of("dmg")
                                 if rec.get("sp") == JAGGED_KNIFE and is_player(rec.get("d")))
    print("Jagged Knife hits: " + (f"{sum(knives.values())} on {len(knives)} players" if knives else "none"))
    rs.show_moments(trace, DEFENSIVE_KEY, "buttons of players he hit")


SECTIONS = (*READER.sections[:1],
            ("control", "who controlled, when the first control stood, each renewal", show_control),
            ("turns", "how fast each taunt followed its call, how long he was loose and on whom", show_turns),
            ("studies", "the lowest health of each Understudy, and which were spares", show_studies),
            ("support", "his health at the first taunt, Heroism, Jagged Knives, buttons", show_support),
            *READER.sections[1:])


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
