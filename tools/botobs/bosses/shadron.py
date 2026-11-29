#!/usr/bin/env python3
"""Score a solo Shadron pull from a RaidObs trace: realm squad, burst hold, targets, defensives, deaths.

    shadron.py <file>               every section
    shadron.py <file> --realm       the portal squad, why each member entered or stayed out, the Gift's span
    shadron.py <file> --portal      squad walks to the portal over 10 s or never in, with the closest stand
    shadron.py <file> --burst       when the burst window was held for Gift of Twilight
    shadron.py <file> --targets     where the resolver sent the damage dealers: skull, disciple or drake
    shadron.py <file> --opener      each damage dealer's opener hold or release
    shadron.py <file> --defensives  the tanks' buttons under 40% and calls to a human tank
    shadron.py <file> --deaths      every death with its killer
    shadron.py <file> --summary     the banner, realm and deaths

What the generic views miss here, and what this reads instead:

- **He is immune while Gift of Twilight 57835 is up**, until the squad kills his disciple in the
  realm: a pull with no `enter` realm call cannot end in a kill.
- **`shadron.burst` is per bot**, written whenever a bot asks the burst window: `held` while he is
  immune, `open` otherwise.
- **The Gift's span is his 57835 cast to the squad's first `notworth` after it**: aura rows on a
  creature are never recorded, and a squad bot left outside turns `notworth` once the Gift drops.
- **A squad bot is in once its own Twilight Shift 57620 lands**, not on its `enter` call: the call is
  the decision to go, and a bot parked outside the portal's use box keeps deciding. The box is display
  1327's extents at the portal's size 2 grown by 5.5 yd, unrotated: 5.5 yd east and west, 10 yd north
  and south.
"""
from __future__ import annotations

import math
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import obsidian_sanctum as os_common  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace, clock, notes  # noqa: E402

ENCOUNTER = "shadron"
TARGET_KEY = "shadron.target"
REALM_KEY = "shadron.realm"
SQUAD_KEY = "shadron.squad"
BURST_KEY = "shadron.burst"
DEFENSIVE_KEY = "shadron.defensive"

SPELL_GIFT_OF_TWILIGHT = 57835
SPELL_TWILIGHT_SHIFT = 57620
ENTER_ACTION = "shadron enter twilight portal"
PORTAL = (3351.78, 517.138, 99.162)
PORTAL_USE_BOX = ((-5.5, -9.9654, -7.8236), (5.5, 9.9654, 15.5228))
PORTAL_WAIT_MS = 10000

PROBE_KEYS = (TARGET_KEY, REALM_KEY, SQUAD_KEY, os_common.OPENER_KEY)


def live(trace: Trace) -> bool:
    return os_common.is_pull(trace, ENCOUNTER)


def gift_spans(trace: Trace) -> list[tuple[int, int | None]]:
    casts = sorted(rec["t"] for rec in trace.of("cast") if rec.get("sp") == SPELL_GIFT_OF_TWILIGHT)
    drops = [rec["t"] for rec in notes(trace, REALM_KEY) if rec.get("txt") == "notworth"]
    spans: list[tuple[int, int | None]] = []
    for index, up in enumerate(casts):
        until = casts[index + 1] if index + 1 < len(casts) else None
        down = min((when for when in drops if when > up and (until is None or when < until)), default=None)
        spans.append((up, down))
    return spans


def in_use_box(x: float, y: float, z: float) -> bool:
    offset = (x - PORTAL[0], y - PORTAL[1], z - PORTAL[2])
    low, high = PORTAL_USE_BOX
    return all(low[axis] <= offset[axis] <= high[axis] for axis in range(3))


def entry_walks(trace: Trace) -> list[dict]:
    squad = set(os_common.members_of(trace, SQUAD_KEY))
    walks: list[dict] = []
    open_walks: dict[int, dict] = {}
    shifted: set[int] = set()
    for rec in trace.records:
        event = rec.get("e")
        guid = rec.get("d") if event == "aura" else rec.get("g")
        if event == "aura" and rec.get("sp") == SPELL_TWILIGHT_SHIFT:
            if rec.get("r"):
                shifted.discard(guid)
                continue
            shifted.add(guid)
            walk = open_walks.pop(guid, None)
            if walk is not None:
                walk["in"] = rec["t"]
                walks.append(walk)
        elif event == "move" and rec.get("by") == ENTER_ACTION and guid in squad and guid not in shifted:
            open_walks.setdefault(guid, {"guid": guid, "from": rec["t"], "in": None, "closest": None})
        elif event == "note" and rec.get("k") == REALM_KEY and rec.get("txt") == "notworth":
            walk = open_walks.pop(guid, None)
            if walk is not None:
                walks.append(walk)
        elif event == "snap":
            for row in rec.get("u", []):
                walk = open_walks.get(row[0]) if len(row) > 3 else None
                if walk is None:
                    continue
                gap = math.dist(row[1:3], PORTAL[:2])
                if walk["closest"] is None or gap < walk["closest"][0]:
                    walk["closest"] = (gap, row[1] - PORTAL[0], row[2] - PORTAL[1], in_use_box(*row[1:4]))
    walks.extend(open_walks.values())
    return sorted(walks, key=lambda walk: walk["from"])


def first_shifts(trace: Trace) -> dict[int, int]:
    squad = set(os_common.members_of(trace, SQUAD_KEY))
    first: dict[int, int] = {}
    for rec in trace.of("aura"):
        guid = rec.get("d")
        if rec.get("sp") == SPELL_TWILIGHT_SHIFT and not rec.get("r") and guid in squad:
            first[guid] = min(first.get(guid, rec["t"]), rec["t"])
    return first


def show_banner(trace: Trace) -> None:
    os_common.show_banner(trace, ENCOUNTER, "solo Shadron", PROBE_KEYS)


def show_realm(trace: Trace) -> None:
    if not live(trace):
        return
    squad = os_common.members_of(trace, SQUAD_KEY)
    print(f"portal squad: {len(squad)}" + (": " + ", ".join(trace.name(guid) for guid in squad) if squad else ""))
    os_common.show_tally(trace, REALM_KEY, "realm calls")
    end = os_common.pull_end(trace)
    for up, down in gift_spans(trace):
        until = f"down {clock(down)}" if down is not None else "still up at the end"
        print(f"Gift of Twilight: up {clock(up)}, {until} ({((down if down is not None else end) - up) / 1000:.1f} s)")
    first_in = first_shifts(trace)
    if squad:
        times = sorted(first_in.values())
        print(f"squad shifted: {len(first_in)} of {len(squad)}"
              + (f", first {clock(times[0])}, last {clock(times[-1])}" if times else ""))


def show_portal(trace: Trace) -> None:
    if not live(trace):
        return
    slow = [walk for walk in entry_walks(trace)
            if walk["in"] is None or walk["in"] - walk["from"] > PORTAL_WAIT_MS]
    print(f"walks to the portal over {PORTAL_WAIT_MS // 1000} s or never in: {len(slow)}")
    for walk in slow:
        got = f"in at {clock(walk['in'])}" if walk["in"] is not None else "never in"
        stand = ""
        if walk["closest"] is not None:
            gap, east, north, inside = walk["closest"]
            stand = (f"; closest {gap:.1f} yd at {east:+.1f} east {north:+.1f} north, "
                     + ("inside" if inside else "outside") + " the use box")
        print(f"  {trace.name(walk['guid'])} ({trace.role(walk['guid'])}) from {clock(walk['from'])}, {got}{stand}")


def show_burst(trace: Trace) -> None:
    if live(trace):
        os_common.show_tally(trace, BURST_KEY, "burst window")


def show_targets(trace: Trace) -> None:
    if live(trace):
        os_common.show_targets(trace, TARGET_KEY)


def show_opener(trace: Trace) -> None:
    if live(trace):
        os_common.show_opener(trace)


def show_defensives(trace: Trace) -> None:
    if live(trace):
        os_common.show_tally(trace, DEFENSIVE_KEY, "tank buttons")


def show_deaths(trace: Trace) -> None:
    if live(trace):
        os_common.show_deaths(trace)


SECTIONS = (
    ("realm", "the portal squad, why each member entered or stayed out, the Gift's span", show_realm),
    ("portal", "squad walks to the portal over 10 s or never in, with the closest stand", show_portal),
    ("burst", "when the burst window was held for Gift of Twilight", show_burst),
    ("targets", "where the resolver sent the damage dealers: skull, disciple or drake", show_targets),
    ("opener", "each damage dealer's opener hold or release", show_opener),
    ("defensives", "the tanks' buttons under 40%% and calls to a human tank", show_defensives),
    ("deaths", "every death with its killer", show_deaths),
)


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, ("realm", "deaths"))


if __name__ == "__main__":
    sys.exit(main())
