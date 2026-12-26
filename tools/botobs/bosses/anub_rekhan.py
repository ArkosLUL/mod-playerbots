#!/usr/bin/env python3
"""Read an Anub'Rekhan pull from a RaidObs trace: phases, Locust Swarms, tanks, what killed the raid.

    anub_rekhan.py <file>            every section
    anub_rekhan.py <file> --phases   normal, swarm cast, Locust Swarm
    anub_rekhan.py <file> --swarms   per swarm: the tank's lead, the aspect, the guard at the wall, who was hit
    anub_rekhan.py <file> --tanks    who held the boss, anyone but a tank by name
    anub_rekhan.py <file> --deaths   what killed the raid and when, by phase
    anub_rekhan.py <file> --summary  the banner, phases, swarms and deaths

What the generic views miss here:

- **The keys say `rekhan`**, since `anub` is Anub'arak's in the Trial of the Crusader.
- **`rekhan.phase` 3 is the 3 s cast, 2 the Locust Swarm on him.** The tank leaves on 3; the raid is already on
  its way 3 s before every cast but the first.
- **A swarm hits every 2 s from 2 s after it is up**, 25 yd round him at 10 players and 30 yd at more. Who
  wears 28786 or 54022 was hit.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from bosses.naxxramas import Reader  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.geometry import dist2, track  # noqa: E402
from raidobs.trace import Trace, clock  # noqa: E402

ENCOUNTER = "anub-rekhan"
TITLE = "Anub'Rekhan"
PHASE_KEY = "rekhan.phase"
PHASES = {"1": "normal", "3": "swarm cast", "2": "Locust Swarm"}
HOLDER_KEY = "rekhan.holder"
SWARMS_KEY = "rekhan.swarms"
PACK_KEY = "rekhan.pack"
DUTY_KEY = "rekhan.duty"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),))
SUMMARY = ("phases", "swarms", "deaths")

NORMAL, UP = "1", "2"
KITING = ("kite", "ahead")
GUARD_WALL = "guard wall"
SWARM_DEBUFFS = (28786, 54022)
BOSS_ENTRIES = frozenset({15956, 351009})
TEN_PLAYERS = 0


def swarm_reach(trace: Trace) -> float:
    return 25.0 if trace.header.get("diff") == TEN_PLAYERS else 30.0


def swarm_spans(trace: Trace) -> list[tuple[int, int, int]]:
    """(cast, up, over) per swarm; up is over for one the fight ended before."""
    phases = rs.steps(trace, PHASE_KEY)
    casts = [start for value, start, _ in rs.steps(trace, SWARMS_KEY) if value != "0"]
    spans = []
    for cast in casts:
        over = next((start for value, start, _ in phases if value == NORMAL and start > cast), rs.pull_end(trace))
        up = next((start for value, start, _ in phases if value == UP and cast <= start < over), over)
        spans.append((cast, up, over))
    return spans


def duty_time(trace: Trace, names: tuple[str, ...], begin: int, over: int) -> dict[int, tuple[int, int]]:
    """Per bot with one of these duties in the window: its first moment in it and the ms it held."""
    found = {}
    for guid, spans in rs.values_by_bot(trace, DUTY_KEY).items():
        held = [(max(start, begin), min(stop, over)) for value, start, stop in spans
                if value in names and start < over and stop > begin]
        if held:
            found[guid] = (held[0][0], sum(stop - start for start, stop in held))
    return found


def closest(trace: Trace, guid: int, begin: int, over: int) -> float | None:
    bosses = {unit for unit, entry in trace.entries.items() if entry in BOSS_ENTRIES}
    rows = track(trace, bosses | {guid})
    boss = next((dict((when, (x, y)) for when, x, y in rows[unit]) for unit in bosses if unit in rows), {})
    gaps = [dist2((x, y), boss[when]) for when, x, y in rows.get(guid, []) if begin <= when < over and when in boss]
    return min(gaps, default=None)


def swarm_hits(trace: Trace, begin: int, over: int) -> list[int]:
    hit = {rec.get("d") for rec in trace.of("aura")
           if rec.get("sp") in SWARM_DEBUFFS and not rec.get("r") and begin <= rec["t"] <= over}
    return sorted(hit & rs.roster_guids(trace), key=trace.name)


def show_swarms(trace: Trace) -> None:
    if not READER.live(trace):
        return
    spans = swarm_spans(trace)
    print(f"swarms: {len(spans) or 'none'}")
    for index, (cast, up, over) in enumerate(spans, 1):
        print(f"  {index}: cast {clock(cast)}, up {clock(up)}-{clock(over)}")
        kiters = duty_time(trace, KITING, cast, over)
        for guid, (left, _) in kiters.items():
            gap = closest(trace, guid, up, over)
            print(f"     tank {rs.who(trace, guid)} left {(left - cast) / 1000:.1f} s after the cast, closest "
                  + (f"{gap:.0f} yd" if gap is not None else "unseen") + f", the swarm reaches {swarm_reach(trace):.0f}")
        if not kiters:
            print("     no bot tank kited him")
        packs = [(int(value), rs.overlap((start, stop), (cast, over)))
                 for value, start, stop in rs.steps(trace, PACK_KEY) if value != rs.NOBODY]
        carried = [f"{rs.who(trace, guid)} {held / 1000:.0f} s" for guid, held in packs if held]
        print("     Aspect of the Pack: " + (", ".join(carried) or "nobody"))
        walls = duty_time(trace, (GUARD_WALL,), cast, over)
        print("     guard tank at the wall: "
              + (", ".join(f"{rs.who(trace, guid)} {held / 1000:.0f} s" for guid, (_, held) in walls.items()) or "nobody"))
        hit = swarm_hits(trace, up, over)
        print(f"     hit by the swarm: {len(hit) or 'nobody'}"
              + (" (" + ", ".join(rs.who(trace, guid) for guid in hit) + ")" if hit else ""))


SECTIONS = (*READER.sections[:1],
            ("swarms", "per swarm: the tank's lead, the aspect, the guard at the wall, who was hit", show_swarms),
            *READER.sections[1:])


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
