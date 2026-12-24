#!/usr/bin/env python3
"""Read a Saviana Ragefire pull from a RaidObs trace: flights, beacons, Enrages, what killed the raid.

    saviana_ragefire.py <file>            every section
    saviana_ragefire.py <file> --phases   ground and air, and how well the bots' own air test matched
    saviana_ragefire.py <file> --tanks    who held her and for how long, anyone but a tank by name
    saviana_ragefire.py <file> --beacons  each Conflagration: carriers with their slots, bystanders it caught
    saviana_ragefire.py <file> --enrages  each Enrage: the Fire Novas that came out of it
    saviana_ragefire.py <file> --deaths   what killed the raid and when, by phase
    saviana_ragefire.py <file> --cheats   the cheat keys that fired
    saviana_ragefire.py <file> --summary  the banner, phases and deaths

What the generic views miss here:

- **`sav.phase` is her react state**, passive from takeoff to landing. The bots go by `IsLevitating`
  instead, `sav.levitating` here, which the core also rewrites from her height as she moves: a gap
  between the two is time the bots spent in the wrong phase.
- **A blast is 74456 landing on a player when the beacon ends.** Everyone it lands on burns those
  around him, so a bystander caught is one more source and not one more hit.
- **`sav.beacon` and `sav.airslot` are slots counted from 1**, `0` a slot given up. Two carriers on
  one slot stand on one spot.
- **An Enrage's end is in no record**, since auras on a creature are never written. Left alone it makes
  five Fire Novas, so fewer means it was removed, or she or the pull ended first.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace, clock  # noqa: E402

ENCOUNTER = "saviana-ragefire"
PHASE_KEY = "sav.phase"
LEVITATING_KEY = "sav.levitating"
HOLDER_KEY = "sav.holder"
BEACON_SLOT_KEY = "sav.beacon"
PHASES = {"1": "ground", "2": "air"}

SPELL_FLAME_BEACON = 74453
SPELL_CONFLAGRATION_BLAST = 74456
SPELL_ENRAGE = 78722
FIRE_NOVAS = (78723, 78724)
WAVE_GAP_MS = 3000
BLAST_SLACK_MS = 1500
ENRAGE_MS = 10000
NOVA_SLACK_MS = 500
FULL_NOVAS = 5


def live(trace: Trace) -> bool:
    return rs.is_pull(trace, ENCOUNTER)


def air_test_gap(trace: Trace) -> tuple[int, int]:
    air = [(start, stop) for value, start, stop in rs.steps(trace, PHASE_KEY) if value == "2"]
    lifted = [(start, stop) for value, start, stop in rs.steps(trace, LEVITATING_KEY) if value == "1"]
    both = sum(rs.overlap(first, second) for first in air for second in lifted)
    return (sum(stop - start for start, stop in air) - both, sum(stop - start for start, stop in lifted) - both)


def beacon_waves(trace: Trace) -> list[dict]:
    slots = rs.values_by_bot(trace, BEACON_SLOT_KEY)
    marks = sorted((start, stop, guid) for guid, spans in rs.aura_spans(trace, SPELL_FLAME_BEACON).items()
                   for start, stop in spans)
    waves: list[dict] = []
    for start, stop, guid in marks:
        if not waves or start - waves[-1]["t"] > WAVE_GAP_MS:
            waves.append({"t": start, "until": stop, "carriers": {}, "caught": []})
        wave = waves[-1]
        wave["until"] = max(wave["until"], stop)
        wave["carriers"][guid] = next((value for value, begin, end in reversed(slots.get(guid, []))
                                       if value != "0" and begin < stop and end > start), "-")
    blasts = sorted((rec["t"], rec.get("d")) for rec in trace.of("aura")
                    if rec.get("sp") == SPELL_CONFLAGRATION_BLAST and not rec.get("r"))
    for when, guid in blasts:
        wave = next((wave for wave in reversed(waves) if wave["t"] <= when), None)
        if (wave and when <= wave["until"] + BLAST_SLACK_MS and guid not in wave["carriers"]
                and guid not in wave["caught"]):
            wave["caught"].append(guid)
    return waves


def enrages(trace: Trace) -> list[tuple[int, int]]:
    casts = sorted(rec["t"] for rec in trace.of("cast") if rec.get("sp") == SPELL_ENRAGE)
    novas = {rec["t"] for rec in trace.of("dmg") if rec.get("sp") in FIRE_NOVAS}
    rows = []
    for start in casts:
        times = sorted(when for when in novas if start <= when <= start + ENRAGE_MS + NOVA_SLACK_MS)
        rows.append((start, sum(1 for index, when in enumerate(times)
                                if index == 0 or when - times[index - 1] > NOVA_SLACK_MS)))
    return rows


def show_banner(trace: Trace) -> None:
    rs.show_banner(trace, ENCOUNTER, "Saviana Ragefire", (PHASE_KEY, LEVITATING_KEY, HOLDER_KEY))


def show_phases(trace: Trace) -> None:
    if not live(trace):
        return
    rs.show_phases(trace, PHASE_KEY, PHASES)
    missed, phantom = air_test_gap(trace)
    print(f"  the bots' air test missed {missed / 1000:.1f} s in the air and read air for "
          f"{phantom / 1000:.1f} s on the ground")


def show_tanks(trace: Trace) -> None:
    if live(trace):
        rs.show_holders(trace, HOLDER_KEY, "held Saviana")


def show_beacons(trace: Trace) -> None:
    if not live(trace):
        return
    waves = beacon_waves(trace)
    print(f"beacon waves: {len(waves)}")
    for wave in waves:
        carriers = ", ".join(f"{trace.name(guid)} slot {slot}" for guid, slot in wave["carriers"].items())
        caught = ", ".join(trace.name(guid) for guid in wave["caught"]) or "nobody"
        print(f"  {clock(wave['t'])}  {carriers}; caught {caught}")
        taken = [slot for slot in wave["carriers"].values() if slot != "-"]
        for slot in sorted({slot for slot in taken if taken.count(slot) > 1}):
            print(f"    slot {slot} taken {taken.count(slot)} times")


def show_enrages(trace: Trace) -> None:
    if not live(trace):
        return
    rows = enrages(trace)
    print(f"enrages: {len(rows)}")
    for start, novas in rows:
        print(f"  {clock(start)}  {novas} of {FULL_NOVAS} Fire Nova(s)")


def show_deaths(trace: Trace) -> None:
    if live(trace):
        rs.show_deaths(trace, PHASE_KEY, PHASES)


def show_cheats(trace: Trace) -> None:
    if live(trace):
        rs.show_cheats(trace, ENCOUNTER)


SECTIONS = (
    ("phases", "ground and air, and how well the bots' own air test matched", show_phases),
    ("tanks", "who held her and for how long, anyone but a tank by name", show_tanks),
    ("beacons", "each Conflagration: carriers with their slots, bystanders it caught", show_beacons),
    ("enrages", "each Enrage: the Fire Novas that came out of it", show_enrages),
    ("deaths", "what killed the raid and when, by phase", show_deaths),
    ("cheats", "the cheat keys that fired", show_cheats),
)

SUMMARY = ("phases", "deaths")


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
