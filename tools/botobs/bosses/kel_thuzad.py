#!/usr/bin/env python3
"""Read a Kel'Thuzad pull from a RaidObs trace: phases, adds, interrupts, his four mechanics, Guardians, deaths.

    kel_thuzad.py <file>               every section
    kel_thuzad.py <file> --phases      adds, fight, Guardians, below 45%
    kel_thuzad.py <file> --adds        what touched the raid in phase one, who held the abominations
    kel_thuzad.py <file> --interrupts  each Frostbolt that landed, how fast the others were answered
    kel_thuzad.py <file> --blasts      each Frost Blast: the frozen, the first heal, the dead
    kel_thuzad.py <file> --detonate    each Detonate Mana that hit somebody
    kel_thuzad.py <file> --fissures    who was hit by a Shadow Fissure
    kel_thuzad.py <file> --chains      each chained player: who controlled it, how fast, for how long
    kel_thuzad.py <file> --guardians   how long until each Guardian was on its tank, area spells cast meanwhile
    kel_thuzad.py <file> --support     Heroism, raid cooldowns, tank buttons
    kel_thuzad.py <file> --moving      how much of phase two each role walked
    kel_thuzad.py <file> --tanks       who held the boss, anyone but a tank by name
    kel_thuzad.py <file> --deaths      what killed the raid and when, by phase
    kel_thuzad.py <file> --summary     the banner and every section but the tanks

What the generic views miss here:

- **`kel.phase` 1 is 228 s of adds**, with him 34 yd from the middle, out of reach and on nobody.
- **3 is a health band**: at 45% the Guardians of Icecrown start to come.
- **`kel.interrupter` names one bot per Frostbolt**; a second name inside one cast means that the first one failed.
"""
from __future__ import annotations

import collections
import pathlib
import statistics
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from bosses.naxxramas import Reader, aura_spans  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.geometry import dist2, frames  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, roster_guids  # noqa: E402

ENCOUNTER = "kel-thuzad"
TITLE = "Kel'Thuzad"
PHASE_KEY = "kel.phase"
ADDS, FIGHT, GUARDIANS = "123"
PHASES = {ADDS: "adds", FIGHT: "fight", GUARDIANS: "Guardians, below 45%"}
HOLDER_KEY = "kel.holder"
INTERRUPTER_KEY = "kel.interrupter"
BOLT_OPEN_KEY = "kel.boltopen"
RESCUE_KEY = "kel.rescue"
GUARDIAN_TANK_KEY = "kel.guardiantank"
SAVER_KEY = "kel.raidsaver"
DEFENSIVE_KEY = "kel.defensive"
READER = Reader(ENCOUNTER, TITLE, PHASE_KEY, PHASES, holders=((HOLDER_KEY, TITLE),))
SUMMARY = ("phases", "adds", "interrupts", "blasts", "detonate", "fissures", "chains", "guardians", "support",
           "moving", "deaths")

DARK_BLAST = frozenset({28457, 55714})
SOLDIERS, ABOMINATIONS, WEAVERS, GUARDIAN_ENTRIES = ({16427, 351073}, {16428, 351074}, {16429, 351075}, {16441, 351076})
BOLT = frozenset({28478, 55802})
BOLT_MS, BOLT_FLIES_MS = 2000, 1500
INTERRUPTS = frozenset({1766, 6552, 72, 47528, 57994, 34490, 2139, 47476, 19647})
FROST_BLAST = 27808
SAME_BLAST_MS = 4000
DETONATE, DETONATE_HIT = 27819, 27820
FISSURE, FISSURE_HIT = 27810, 27812
CHAINS = 28410
SAME_CHAINS_MS = 5000
CONTROL = frozenset({33786, 10308, 51514, 12826, 20066, 6215, 2094})
HEROISM = frozenset({2825, 32182})
AREA_SPELLS = frozenset({42926, 42940, 48467, 58434, 47820, 53023, 47836})
WALKED_YARDS_A_SECOND = 1.0
LANDS_MS = 1500


def hits(trace: Trace, spells: frozenset[int]) -> list[dict]:
    raid = roster_guids(trace)
    return [rec for rec in trace.of("dmg") if rec.get("sp") in spells and rec.get("d") in raid]


def casts(trace: Trace, spells: frozenset[int]) -> list[dict]:
    return [rec for rec in trace.of("cast") if rec.get("sp") in spells]


def waves(spans: list[tuple[int, int, int]], apart: int) -> list[list[tuple[int, int, int]]]:
    found: list[list[tuple[int, int, int]]] = []
    for span in sorted(spans, key=lambda row: row[1]):
        if found and span[1] - found[-1][0][1] <= apart:
            found[-1].append(span)
        else:
            found.append([span])
    return found


def seconds(spans: list[int]) -> str:
    return f"{statistics.median(spans) / 1000:.1f} s at the median, {max(spans) / 1000:.1f} s the longest"


def dead_within(trace: Trace, guid: int, start: int, stop: int) -> bool:
    return any(death["g"] == guid and start <= death["t"] <= stop + SAME_BLAST_MS // 8
               for death in combat_deaths(trace))


def show_adds(trace: Trace) -> None:
    if not READER.live(trace):
        return
    touches = hits(trace, DARK_BLAST)
    blasts = {(rec.get("s"), rec["t"]) for rec in touches}
    counts = ", ".join(f"{len(rs.creatures(trace, entries))} {name}" for entries, name in
                       ((SOLDIERS, "soldiers"), (WEAVERS, "weavers"), (ABOMINATIONS, "abominations")))
    print(f"adds in the snapshots: {counts}; {len(blasts)} soldiers touched the raid")
    held: collections.Counter = collections.Counter()
    for creature in rs.creatures(trace, ABOMINATIONS).values():
        held.update(creature["held"])
    print(f"abominations on: {rs.held_by(trace, held)}")


def show_interrupts(trace: Trace) -> None:
    if not READER.live(trace):
        return
    bolts = casts(trace, BOLT)
    if not bolts:
        print("Frostbolts: none")
        return
    landings = [rec["t"] for rec in hits(trace, BOLT)]
    asked, kicks, answers, lines, doubled = rs.steps(trace, INTERRUPTER_KEY), casts(trace, INTERRUPTS), [], [], 0
    for bolt in bolts:
        begin, end = bolt["t"], bolt["t"] + BOLT_MS
        used = [rec for rec in kicks if begin <= rec["t"] <= end]
        doubled += len(used) > 1
        if used:
            answers.append(used[0]["t"] - begin)
        if any(end - LANDS_MS // 8 <= when <= end + BOLT_FLIES_MS for when in landings):
            names = [rs.who(trace, int(value)) for value, start, _ in asked
                     if value not in rs.UNSET and begin <= start <= end]
            lines.append(f"  {clock(begin)} landed; asked " + (", ".join(names) or "nobody") + "; interrupts cast: "
                         + (", ".join(f"{trace.spell(rec['sp'])} by {rs.who(trace, rec['s'])}" for rec in used) or "none"))
    unanswered = sum(value == "1" for value, _, _ in rs.steps(trace, BOLT_OPEN_KEY))
    print(f"Frostbolts: {len(bolts)}, {len(lines)} landed, {doubled} drew more than one interrupt, "
          f"{unanswered} ran out of interrupters; "
          + (f"answered after {seconds(answers)}" if answers else "no interrupt at all"))
    print("\n".join(lines), end="\n" if lines else "")


def show_blasts(trace: Trace) -> None:
    if not READER.live(trace):
        return
    found = waves(aura_spans(trace, (FROST_BLAST,)), SAME_BLAST_MS)
    if not found:
        print("Frost Blast: none")
        return
    heals, lines, dead, total = trace.of("heal"), [], 0, 0
    rescues = rs.moments(trace, RESCUE_KEY)
    for wave in found:
        begin, end = wave[0][1], max(stop for _, _, stop in wave)
        first = [min((rec["t"] - start for rec in heals if rec.get("d") == guid and start <= rec["t"] <= stop),
                     default=None) for guid, start, stop in wave]
        healed = [span for span in first if span is not None]
        lost = [guid for guid, start, stop in wave if dead_within(trace, guid, start, stop)]
        healers = {guid for when, guid, _ in rescues if begin <= when <= end}
        dead, total = dead + len(lost), total + len(wave)
        lines.append(f"  {clock(begin)}  {len(wave)} frozen, {len(healers)} healers sent, first heal "
                     + (f"after {seconds(healed)}" if healed else "never") + "; died: "
                     + (", ".join(rs.who(trace, guid) for guid in lost) or "nobody"))
    print(f"Frost Blast: {len(found)}, {total} frozen, {dead} died frozen")
    print("\n".join(lines))


def show_detonate(trace: Trace) -> None:
    if not READER.live(trace):
        return
    carried, struck = aura_spans(trace, (DETONATE,)), hits(trace, frozenset({DETONATE_HIT}))
    lines = []
    for guid, _, stop in sorted(carried, key=lambda row: row[1]):
        near = {rec["d"] for rec in struck if rec["d"] != guid and stop - LANDS_MS <= rec["t"] <= stop + LANDS_MS}
        if near:
            lines.append(f"  {clock(stop)}  {rs.who(trace, guid)} hit " + ", ".join(rs.who(trace, other)
                                                                                     for other in sorted(near)))
    print(f"Detonate Mana: {len(carried)}, {len(lines)} hit somebody else")
    print("\n".join(lines), end="\n" if lines else "")


def show_fissures(trace: Trace) -> None:
    if not READER.live(trace):
        return
    struck = hits(trace, frozenset({FISSURE_HIT}))
    print(f"Shadow Fissure: {len(casts(trace, frozenset({FISSURE})))} cast, {len(struck)} hits")
    for rec in struck:
        print(f"  {clock(rec['t'])}  {rs.who(trace, rec['d'])}"
              + (", dead" if dead_within(trace, rec["d"], rec["t"], rec["t"]) else ""))


def show_chains(trace: Trace) -> None:
    if not READER.live(trace):
        return
    chained = waves(aura_spans(trace, (CHAINS,)), SAME_CHAINS_MS)
    if not chained:
        print("Chains: none")
        return
    held = {spell: rs.aura_spans(trace, spell) for spell in CONTROL}
    casters = [rec for rec in trace.of("aura") if rec.get("sp") in CONTROL and not rec.get("r")]
    lines, first, shares, dead = [], [], [], 0
    for wave in chained:
        for guid, start, stop in wave:
            spans = [span for by_player in held.values() for span in by_player.get(guid, ())]
            share = sum(rs.overlap(span, (start, stop)) for span in spans) / max(stop - start, 1)
            controls = [rec for rec in casters if rec.get("d") == guid and start <= rec["t"] <= stop]
            lost = dead_within(trace, guid, start, stop)
            dead += lost
            shares.append(share)
            if controls:
                first.append(controls[0]["t"] - start)
            by = ", ".join(f"{trace.spell(rec['sp'])} by {rs.who(trace, rec.get('s'))}" for rec in controls)
            lines.append(f"  {clock(start)}  {rs.who(trace, guid)}: held {share:.0%} of {(stop - start) / 1000:.0f} s, "
                         + (by or "nobody controlled it") + (", died" if lost else ""))
    others = sum(any(start <= death["t"] <= stop for _, start, stop in wave) for death in combat_deaths(trace)
                 for wave in chained if death["g"] not in {guid for guid, _, _ in wave})
    print(f"Chains: {len(chained)}, {len(lines)} players, held {statistics.mean(shares):.0%} of the time, first control "
          + (f"after {seconds(first)}" if first else "never") + f"; {dead} chained and {others} others died")
    print("\n".join(lines))


def show_guardians(trace: Trace) -> None:
    if not READER.live(trace):
        return
    tanks = rs.steps(trace, GUARDIAN_TANK_KEY)
    first: dict[int, int] = {}
    caught: dict[int, int] = {}
    for snap in frames(trace):
        when = snap["t"]
        for row in snap.get("u", []):
            if trace.entries.get(row[0]) not in GUARDIAN_ENTRIES or len(row) <= rs.SNAP_TARGET:
                continue
            first.setdefault(row[0], when)
            if str(row[rs.SNAP_TARGET]) == rs.value_at(tanks, when):
                caught.setdefault(row[0], when - first[row[0]])
    if not first:
        print("Guardians: none seen")
        return
    print(f"Guardians: {len(first)}, {len(caught)} on their tank "
          + (f"after {seconds(list(caught.values()))}" if caught else "ever"))
    held: collections.Counter = collections.Counter()
    for creature in rs.creatures(trace, GUARDIAN_ENTRIES).values():
        held.update(creature["held"])
    print(f"  on: {rs.held_by(trace, held)}")
    area = collections.Counter(trace.spell(rec["sp"]) for rec in casts(trace, AREA_SPELLS)
                               if rec["t"] >= min(first.values()))
    print("  area spells cast meanwhile: " + (", ".join(f"{count} {name}" for name, count in area.most_common()) or "none"))


def show_support(trace: Trace) -> None:
    if not READER.live(trace):
        return
    late = next((start for value, start, _ in rs.steps(trace, PHASE_KEY) if value == GUARDIANS), None)
    print("45% at " + (clock(late) if late is not None else "never") + "; Heroism at "
          + (", ".join(clock(rec["t"]) for rec in casts(trace, HEROISM)) or "never"))
    savers = [(start, int(value)) for value, start, _ in rs.steps(trace, SAVER_KEY) if value not in rs.UNSET]
    print("raid cooldowns: " + (", ".join(f"{rs.who(trace, guid)} at {clock(start)}" for start, guid in savers) or "none"))
    rs.show_moments(trace, DEFENSIVE_KEY, "tank buttons")


def show_moving(trace: Trace) -> None:
    if not READER.live(trace):
        return
    fight = [(start, stop) for value, start, stop in rs.steps(trace, PHASE_KEY) if value != ADDS]
    raid, spent, walked = roster_guids(trace), collections.Counter(), collections.Counter()
    before: dict[int, tuple[int, list]] = {}
    for snap in frames(trace):
        when = snap["t"]
        if not any(start <= when <= stop for start, stop in fight):
            continue
        for row in snap.get("u", []):
            if row[0] not in raid or len(row) <= rs.SNAP_HEALTH or row[rs.SNAP_HEALTH] <= 0:
                continue
            then, spot = before.get(row[0], (when, row[1:3]))
            span = when - then
            if 0 < span <= 2 * rs.SNAP_GAP_MS:
                role = trace.role(row[0])
                spent[role] += span
                walked[role] += span if dist2(spot, row[1:3]) > WALKED_YARDS_A_SECOND * span / 1000 else 0
            before[row[0]] = (when, row[1:3])
    print("on the move after phase one: "
          + (", ".join(f"{role} {walked[role] / spent[role]:.0%}" for role in sorted(spent)) or "no snapshots"))


SECTIONS = (*READER.sections[:1],
            ("adds", "what touched the raid in phase one, who held the abominations", show_adds),
            ("interrupts", "each Frostbolt that landed, how fast the others were answered", show_interrupts),
            ("blasts", "each Frost Blast: the frozen, the first heal, the dead", show_blasts),
            ("detonate", "each Detonate Mana that hit somebody", show_detonate),
            ("fissures", "who was hit by a Shadow Fissure", show_fissures),
            ("chains", "each chained player: who controlled it, how fast, for how long", show_chains),
            ("guardians", "how long until each Guardian was on its tank, area spells cast meanwhile", show_guardians),
            ("support", "Heroism, raid cooldowns, tank buttons", show_support),
            ("moving", "how much of phase two each role walked", show_moving),
            *READER.sections[1:])


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
