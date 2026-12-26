#!/usr/bin/env python3
"""Read a Four Horsemen pull from a RaidObs trace: when each fell, baiters, marks, Holy Wrath, zones, support.

    four_horsemen.py <file>            every section
    four_horsemen.py <file> --phases   says the fight has one phase
    four_horsemen.py <file> --falls    when each horseman fell, the front pair against its limit
    four_horsemen.py <file> --baiters  who stood at the rear pair, each swap, the volleys nobody being there cost
    four_horsemen.py <file> --marks    the highest stack of each mark, and how often a fourth one landed
    four_horsemen.py <file> --wrath    how far each Holy Wrath jumped, who stood at Zeliek
    four_horsemen.py <file> --zones    who took damage from a Void Zone
    four_horsemen.py <file> --support  Heroism against the tanks' hold, Baron's tanks, tank buttons
    four_horsemen.py <file> --tanks    who held each of the four, anyone but a tank by name
    four_horsemen.py <file> --deaths   what killed the raid and when
    four_horsemen.py <file> --summary  the banner and every section but the tanks

What the generic views miss here:

- **Only Zeliek and Blaumeux have a holder probe.** A bot in a corner holds each, so a player who is no tank
  is right there. Thane and Baron come off the snapshots.
- **Unyielding Pain and Condemnation mean nobody stood within 45 yd of that boss**, never bad luck.
- **A swap is right when the marks it shows are three and none**: `horsemen.turn` counts them.
"""
from __future__ import annotations

import collections
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from bosses.naxxramas import Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, is_player  # noqa: E402

ENCOUNTER = "four-horsemen"
TITLE = "Four Horsemen"
ZELIEK_KEY = "horsemen.zeliek"
BLAUMEUX_KEY = "horsemen.blaumeux"
FIRST_KEY = "horsemen.first"
SECOND_KEY = "horsemen.second"
TURN_KEY = "horsemen.turn"
FILLER_KEY = "horsemen.filler"
RESTING_KEY = "horsemen.resting"
HEAP_KEY = "horsemen.heap"
BARON_TANK_KEY = "horsemen.barontank"
HOLD_KEY = "horsemen.tankshold"
DEFENSIVE_KEY = "horsemen.defensive"
HOLDERS = ((ZELIEK_KEY, "Sir Zeliek"), (BLAUMEUX_KEY, "Lady Blaumeux"))
SEEN = ((16064, "Thane Korth'azz"), (30549, "Baron Rivendare"))
READER = Reader(ENCOUNTER, TITLE, holders=HOLDERS, creatures=SEEN)
SUMMARY = ("falls", "baiters", "marks", "wrath", "zones", "support", "deaths")

HORSEMEN = {16064: "Thane", 30549: "Baron", 16065: "Lady", 16063: "Sir"}
FRONT = ("Thane", "Baron")
FRONT_LIMIT_MS = 75000
MARKS = {28832: "Thane", 28834: "Baron", 28833: "Lady", 28835: "Sir"}
PUNISHING = {57381: "Lady", 57377: "Sir"}
HARD_MARK = 4
WRATH = (28883, 57466)
SAME_WRATH_MS = 1000
CONSUMPTION = 28865
HEROISM = (2825, 32182)


def falls(trace: Trace) -> dict[str, int]:
    """When each horseman was last seen alive, for those who were gone before the pull ended or fell with it."""
    ends = trace.of("end")
    killed = bool(ends) and ends[-1].get("out") == "kill"
    fell = {}
    for guid, seen in rs.creatures(trace, set(HORSEMEN)).items():
        if killed or seen["last"] < rs.pull_end(trace) - 2 * rs.SNAP_GAP_MS:
            fell[HORSEMEN[trace.entries[guid]]] = seen["last"]
    return fell


def stacks(trace: Trace, spells) -> list[tuple[int, int, int, int]]:
    """(when, player, spell, stack) for each time one of these auras landed or grew on a player."""
    return [(rec["t"], rec["d"], rec["sp"], rec.get("st") or 1) for rec in trace.of("aura")
            if rec.get("sp") in spells and not rec.get("r") and is_player(rec.get("d"))]


def marks_at(trace: Trace, guid: int, when: int) -> int:
    """The highest stack of any mark on this player just before `when`."""
    held: dict[int, int] = {}
    for rec in trace.of("aura"):
        if rec["t"] > when:
            break
        if rec.get("d") == guid and rec.get("sp") in MARKS:
            held[rec["sp"]] = 0 if rec.get("r") else rec.get("st") or 1
    return max(held.values(), default=0)


def chains(trace: Trace) -> list[tuple[int, list[int]]]:
    found: list[tuple[int, list[int]]] = []
    for rec in trace.of("dmg"):
        if rec.get("sp") not in WRATH or not is_player(rec.get("d")):
            continue
        if not found or rec["t"] - found[-1][0] > SAME_WRATH_MS:
            found.append((rec["t"], []))
        found[-1][1].append(rec["d"])
    return found


def show_falls(trace: Trace) -> None:
    if not READER.live(trace):
        return
    fell = falls(trace)
    print("fell: " + (", ".join(f"{name} {clock(when)}" for name, when in sorted(fell.items(), key=lambda row: row[1]))
                      or "none"))
    if all(name in fell for name in FRONT):
        last = max(fell[name] for name in FRONT)
        print(f"front pair down at {clock(last)}, {'within' if last <= FRONT_LIMIT_MS else 'past'} "
              f"the {FRONT_LIMIT_MS // 1000} s limit")
    else:
        print("front pair never fell")


def show_baiters(trace: Trace) -> None:
    if not READER.live(trace):
        return
    seats = {key: [(int(value), start) for value, start, _ in rs.steps(trace, key) if value != rs.NOBODY]
             for key in (FIRST_KEY, SECOND_KEY)}
    print("baiters: " + ("; ".join(" then ".join(f"{rs.who(trace, guid)} at {clock(start)}" for guid, start in seat)
                                   for seat in seats.values() if seat) or f"no {FIRST_KEY} note"))
    for key, name in HOLDERS:
        first = next((start for value, start, _ in rs.steps(trace, key) if value != rs.NOBODY), None)
        print(f"  first shot at by {name}: " + (clock(first) if first is not None else "nobody"))
    turns = [start for value, start, _ in rs.steps(trace, TURN_KEY) if value != rs.NOBODY]
    print(f"swaps: {len(turns) or 'none'}")
    for when in turns:
        there = [int(rs.value_at(rs.steps(trace, key), when)) for key in seats if seats[key]]
        print(f"  {clock(when)}  marks " + ", ".join(f"{rs.who(trace, guid)} {marks_at(trace, guid, when)}"
                                                    for guid in there if guid))
    fills = [(int(value), start, stop) for value, start, stop in rs.steps(trace, FILLER_KEY) if value != rs.NOBODY]
    for guid, start, stop in fills:
        print(f"replaced at {clock(start)} by {rs.who(trace, guid)}, in reach after {(stop - start) / 1000:.1f} s")
    volleys = collections.defaultdict(set)
    for rec in trace.of("dmg"):
        if rec.get("sp") in PUNISHING:
            volleys[PUNISHING[rec["sp"]]].add(rec["t"] // 1000)
    print("punishing volleys: " + ("; ".join(f"{name} {len(when)} at " + ", ".join(clock(at * 1000)[:-4]
                                                                                 for at in sorted(when))
                                             for name, when in volleys.items()) or "none"))


def show_marks(trace: Trace) -> None:
    if not READER.live(trace):
        return
    rows = stacks(trace, MARKS)
    if not rows:
        print("marks: none seen")
        return
    worst = {}
    for when, guid, spell, stack in rows:
        if stack > worst.get(spell, (0,))[0]:
            worst[spell] = (stack, guid, when)
    print("highest marks: " + ", ".join(f"{MARKS[spell]} {stack} on {rs.who(trace, guid)} at {clock(when)}"
                                        for spell, (stack, guid, when) in worst.items()))
    hard = collections.Counter(guid for _, guid, _, stack in rows if stack >= HARD_MARK)
    print(f"marks from the {HARD_MARK}th on: " + (", ".join(f"{rs.who(trace, guid)} {count}"
                                                          for guid, count in hard.most_common()) or "none"))
    rests = [(guid, start, stop) for guid, spans in rs.values_by_bot(trace, RESTING_KEY).items()
             for value, start, stop in spans if value == "1"]
    print("stepped out: " + (", ".join(f"{rs.who(trace, guid)} {clock(start)} for {(stop - start) / 1000:.0f} s"
                                       for guid, start, stop in sorted(rests, key=lambda row: row[1])) or "nobody"))


def show_wrath(trace: Trace) -> None:
    if not READER.live(trace):
        return
    found = chains(trace)
    dead = [row for row in combat_deaths(trace) if any(f" {spell} from" in rs.killing_blow(trace, row)
                                                       for spell in WRATH)]
    if not found:
        print("Holy Wrath: hit nobody")
        return
    print(f"Holy Wrath: {len(found)} cast, players hit " + ", ".join(str(len(hit)) for _, hit in found)
          + f"; {len(dead)} died to it")
    for when, hit in found:
        if len(hit) > 2:
            print(f"  {clock(when)}  {len(hit)}: " + ", ".join(rs.who(trace, guid) for guid in hit))
    heap = [(start, stop) for spans in rs.values_by_bot(trace, HEAP_KEY).values()
            for value, start, stop in spans if value == "1"]
    print(f"at Zeliek in melee: {max((sum(start <= at < stop for start, stop in heap) for at, _ in heap), default=0)} "
          f"at most, {len(heap)} turns in all")


def show_zones(trace: Trace) -> None:
    if not READER.live(trace):
        return
    hits = collections.Counter(rec["d"] for rec in trace.of("dmg")
                               if rec.get("sp") == CONSUMPTION and is_player(rec.get("d")))
    print("Void Zone hits: " + (f"{sum(hits.values())}; " + ", ".join(
        f"{rs.who(trace, guid)} {count}" for guid, count in hits.most_common(5)) if hits else "none"))


def show_support(trace: Trace) -> None:
    if not READER.live(trace):
        return
    hold = next((start for value, start, _ in rs.steps(trace, HOLD_KEY) if value == "1"), None)
    heroism = next((rec["t"] for rec in trace.of("cast") if rec.get("sp") in HEROISM), None)
    print(f"tanks held the front at {clock(hold) if hold is not None else 'never'}; Heroism at "
          f"{clock(heroism) if heroism is not None else 'never'}")
    print("Baron's tanks: " + (", ".join(f"{rs.who(trace, int(value))} from {clock(start)}"
                                         for value, start, _ in rs.steps(trace, BARON_TANK_KEY)
                                         if value != rs.NOBODY) or f"no {BARON_TANK_KEY} note"))
    rs.show_moments(trace, DEFENSIVE_KEY, "tank buttons")


SECTIONS = (*READER.sections[:1],
            ("falls", "when each horseman fell, the front pair against its limit", show_falls),
            ("baiters", "who stood at the rear pair, each swap, the volleys nobody being there cost", show_baiters),
            ("marks", "the highest stack of each mark, and how often a fourth one landed", show_marks),
            ("wrath", "how far each Holy Wrath jumped, who stood at Zeliek", show_wrath),
            ("zones", "who took damage from a Void Zone", show_zones),
            ("support", "Heroism against the tanks' hold, Baron's tanks, tank buttons", show_support),
            *READER.sections[1:])


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
