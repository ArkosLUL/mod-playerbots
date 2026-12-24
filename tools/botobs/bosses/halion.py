#!/usr/bin/env python3
"""Read a Halion pull from a RaidObs trace: phases, realms, corporeality, the cutter, what killed the raid.

    halion.py <file>                 every section
    halion.py <file> --phases        physical realm, twilight realm, both at once
    halion.py <file> --tanks         who held each dragon, anyone but a tank by name
    halion.py <file> --realms        who crossed and when, and who never stood in the realm it was given
    halion.py <file> --corporeality  the step in both realms: time at each, every change
    halion.py <file> --cutter        each Twilight Cutter: how long it fired, whom it hit
    halion.py <file> --deaths        what killed the raid and when, by phase and realm
    halion.py <file> --cheats        the cheat keys that fired
    halion.py <file> --summary       the banner, phases, corporeality and deaths

What the generic views miss here:

- **Two dragons share one name and one boss state.** Halion stays in combat, stunned, through phase two,
  so nothing in the state or the pull record marks a phase; `hal.phase` does (2 is his changed
  display, 3 both dragons up).
- **Corporeality is an aura on a creature, which no trace records.** `hal.corpphys` and `hal.corptwi` are
  the steps the bots read, 0 to 10 with 5 balanced, written only in phase three. Each dragon wears 10 minus
  the other's step. A dragon above 5 deals and takes more, and hitting it harder than the other brings
  its step down.
- **`hal.realm` is per bot, and only a living bot in the fight writes it.** `hal.side` is the realm the
  phase-three split gave a bot, `1` physical and `2` twilight; tanks get none.
- **The cutter's beam is no unit and no cast on anyone.** `hal.cutter` is 1 while an orb pulses, from the
  first bot tick that saw it.
"""
from __future__ import annotations

import collections
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths  # noqa: E402

ENCOUNTER = "halion"
PHASE_KEY = "hal.phase"
REALM_KEY = "hal.realm"
SIDE_KEY = "hal.side"
PHYSICAL_STEP_KEY = "hal.corpphys"
TWILIGHT_STEP_KEY = "hal.corptwi"
PHYSICAL_HOLDER_KEY = "hal.tank"
TWILIGHT_HOLDER_KEY = "hal.twitank"
CUTTER_KEY = "hal.cutter"
PROBE_KEYS = (PHASE_KEY, REALM_KEY, PHYSICAL_HOLDER_KEY, CUTTER_KEY)
PHASES = {"1": "phase 1", "2": "phase 2 (twilight)", "3": "phase 3 (both realms)"}
SIDES = {"1": "physical", "2": "twilight"}

CUTTER_HITS = (74769, 77844, 77845, 77846)
BALANCED = 5
MIRROR = 10
STEP_LAG_MS = 1000


def live(trace: Trace) -> bool:
    return rs.is_pull(trace, ENCOUNTER)


def realm_at(trace: Trace, guid: int, when: int) -> str:
    return rs.value_at(rs.values_by_bot(trace, REALM_KEY).get(guid, []), when)


def crossings(trace: Trace) -> list[tuple[int, int, str]]:
    return sorted((start, guid, value) for guid, spans in rs.values_by_bot(trace, REALM_KEY).items()
                  for value, start, _ in spans[1:])


def never_on_side(trace: Trace) -> list[tuple[int, str]]:
    realms = rs.values_by_bot(trace, REALM_KEY)
    rows = []
    for guid, spans in rs.values_by_bot(trace, SIDE_KEY).items():
        value, given, _ = spans[-1]
        wanted = SIDES.get(value)
        if wanted and not any(realm == wanted and stop > given for realm, _, stop in realms.get(guid, [])):
            rows.append((guid, wanted))
    return sorted(rows, key=lambda row: trace.name(row[0]))


def step_seconds(trace: Trace, key: str) -> dict[int, int]:
    held: collections.Counter = collections.Counter()
    for value, start, stop in rs.steps(trace, key):
        held[int(value)] += stop - start
    return dict(sorted(held.items()))


def out_of_step_ms(trace: Trace) -> int:
    twilight = rs.steps(trace, TWILIGHT_STEP_KEY)
    total = 0
    for value, start, stop in rs.steps(trace, PHYSICAL_STEP_KEY):
        for other, begin, end in twilight:
            shared = rs.overlap((start, stop), (begin, end))
            if int(value) + int(other) != MIRROR and shared > STEP_LAG_MS:
                total += shared
    return total


def cutter_rows(trace: Trace) -> list[dict]:
    hits = [rec for rec in trace.of("dmg") if rec.get("sp") in CUTTER_HITS]
    rows = []
    for value, start, stop in rs.steps(trace, CUTTER_KEY):
        if value != "1":
            continue
        caught = collections.Counter(rec.get("d") for rec in hits if start - STEP_LAG_MS <= rec["t"] <= stop)
        rows.append({"start": start, "stop": stop, "hit": caught})
    return rows


def show_banner(trace: Trace) -> None:
    rs.show_banner(trace, ENCOUNTER, "Halion", PROBE_KEYS)


def show_phases(trace: Trace) -> None:
    if live(trace):
        rs.show_phases(trace, PHASE_KEY, PHASES)


def show_tanks(trace: Trace) -> None:
    if not live(trace):
        return
    rs.show_holders(trace, PHYSICAL_HOLDER_KEY, "held Halion")
    rs.show_holders(trace, TWILIGHT_HOLDER_KEY, "held Twilight Halion")


def show_realms(trace: Trace) -> None:
    if not live(trace):
        return
    phases = rs.steps(trace, PHASE_KEY)
    rows = crossings(trace)
    print(f"realm crossings: {len(rows)}")
    for when, guid, realm in rows:
        phase = rs.value_at(phases, when)
        print(f"  {clock(when)}  {rs.who(trace, guid)} to {realm}, {PHASES.get(phase, phase)}")
    sides = collections.Counter(SIDES.get(spans[-1][0], spans[-1][0])
                                for spans in rs.values_by_bot(trace, SIDE_KEY).values())
    if sides:
        print("phase-three split: " + ", ".join(f"{side} {count}" for side, count in sorted(sides.items())))
        for guid, wanted in never_on_side(trace):
            print(f"  {rs.who(trace, guid)} never stood in the {wanted} realm")


def show_corporeality(trace: Trace) -> None:
    if not live(trace):
        return
    steps = rs.steps(trace, PHYSICAL_STEP_KEY)
    if not steps:
        print(f"corporeality: no {PHYSICAL_STEP_KEY} note, so no phase three")
        return
    for key, label in ((PHYSICAL_STEP_KEY, "physical"), (TWILIGHT_STEP_KEY, "twilight")):
        print(f"{label} step: " + ", ".join(f"{value} for {ms / 1000:.1f} s"
                                            for value, ms in step_seconds(trace, key).items()))
    print("  physical: " + ", ".join(f"{clock(start)} {value}" for value, start, _ in steps))
    worst = max((int(value) for value, _, _ in steps), key=lambda value: abs(value - BALANCED))
    print(f"  furthest from {BALANCED}: {worst}")
    off = out_of_step_ms(trace)
    if off:
        print(f"  the two steps did not mirror each other for {off / 1000:.1f} s")


def show_cutter(trace: Trace) -> None:
    if not live(trace):
        return
    rows = cutter_rows(trace)
    print(f"cutters: {len(rows)}")
    for row in rows:
        hit = ", ".join(f"{trace.name(guid)} x{count}" for guid, count in row["hit"].most_common()) or "nobody"
        print(f"  {clock(row['start'])}  for {(row['stop'] - row['start']) / 1000:.1f} s, hit {hit}")


def show_deaths(trace: Trace) -> None:
    if not live(trace):
        return
    rs.show_deaths(trace, PHASE_KEY, PHASES)
    realms = collections.Counter(realm_at(trace, death.get("g"), death["t"]) for death in combat_deaths(trace))
    if realms:
        print("  last realm noted: " + ", ".join(f"{realm} {count}" for realm, count in realms.most_common()))


def show_cheats(trace: Trace) -> None:
    if live(trace):
        rs.show_cheats(trace, ENCOUNTER)


SECTIONS = (
    ("phases", "physical realm, twilight realm, both at once", show_phases),
    ("tanks", "who held each dragon, anyone but a tank by name", show_tanks),
    ("realms", "who crossed and when, and who never stood in the realm it was given", show_realms),
    ("corporeality", "the step in both realms: time at each, every change", show_corporeality),
    ("cutter", "each Twilight Cutter: how long it fired, whom it hit", show_cutter),
    ("deaths", "what killed the raid and when, by phase and realm", show_deaths),
    ("cheats", "the cheat keys that fired", show_cheats),
)

SUMMARY = ("phases", "corporeality", "deaths")


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
