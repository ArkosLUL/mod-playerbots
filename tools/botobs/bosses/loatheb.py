#!/usr/bin/env python3
"""Read a Loatheb pull from a RaidObs trace: spores and their buff, heals against Necrotic Aura, Doom, cooldowns.

    loatheb.py <file>            every section
    loatheb.py <file> --phases   says the fight has one phase; melee out of reach
    loatheb.py <file> --spores   per spore who led it, who hit it, where it died, how many of its group got the buff
    loatheb.py <file> --auras    per Necrotic Aura the tank's lowest health, his button, what the window healed
    loatheb.py <file> --doom     per Inevitable Doom who shed it and the raid cooldown over it
    loatheb.py <file> --burst    cooldowns against each player's first buff, and Heroism
    loatheb.py <file> --tanks    who held the boss, anyone but a tank by name
    loatheb.py <file> --deaths   what killed the raid and when
    loatheb.py <file> --summary  the banner and every section but the tanks

What the generic views miss here:

- **A spore's death is its own cast of Fungal Creep.** The trace has no damage to it, so who hit it is read off the
  casts aimed at it, else off who had it as target.
- **Nothing heals during Necrotic Aura**, so only heals in the 3 s between two of them count, and a heal cast into it
  leaves no row.
- **`loatheb.holder` is his victim.** Only a spore dying on the main tank resets his threat.
"""
from __future__ import annotations

import collections
import dataclasses
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from bosses.naxxramas import DAMAGE_COOLDOWNS, HEROISM, Reader, show_burst, show_melee_reach  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.geometry import dist2, frames  # noqa: E402
from raidobs.trace import Trace, clock, notes, roster_guids  # noqa: E402

ENCOUNTER = "loatheb"
TITLE = "Loatheb"
HOLDER_KEY = "loatheb.holder"
READER = Reader(ENCOUNTER, TITLE, holders=((HOLDER_KEY, TITLE),))
SUMMARY = ("phases", "spores", "auras", "doom", "burst", "deaths")

ENTRIES = {16011, 351020}
SPORES = {16286, 351066}
FUNGAL_CREEP = 29232
NECROTIC_AURA = 55593
DOOMS = (29204, 55052)
ESCAPES = {45438, 642, 31224}
DOOM_COVERS = {64205, 31821, 51052}
TANK_SAVES = {33206, 47788, 6940}

DUE_KEY = "loatheb.spore.due"
OPEN_KEY = "loatheb.spore.open"
LEADER_KEY = "loatheb.spore.leader"
JOB_KEY = "loatheb.job"
DEFENSIVE_KEY = "loatheb.defensive"
HEROISM_KEY = "loatheb.heroism.free"
GROUPS = {"1": ("A", (2917.2, -4000.0)), "2": ("B", (2902.8, -4000.0)), "3": ("C", (2909.0, -3982.0))}

BUFF_LAG_MS = 700
AIMED_MS = 3000
MELEE_YARDS = 8.83
AURA_MS = 17000
WINDOW_MS = 3000
SAME_MS = 5000


@dataclasses.dataclass
class Spore:
    guid: int
    born: int
    row: list
    died: int | None = None
    held_by: list[int] = dataclasses.field(default_factory=list)
    aimed_by: list[int] = dataclasses.field(default_factory=list)


def show_phases(trace: Trace) -> None:
    READER.show_phases(trace)
    if READER.live(trace):
        show_melee_reach(trace, ENTRIES, MELEE_YARDS)


def spores(trace: Trace) -> list[Spore]:
    found: dict[int, Spore] = {}
    raid = roster_guids(trace)
    for snap in frames(trace):
        rows = [row for row in snap.get("u", []) if len(row) > rs.SNAP_TARGET]
        targets = collections.defaultdict(list)
        for row in rows:
            if row[0] in raid:
                targets[row[rs.SNAP_TARGET]].append(row[0])
        for row in rows:
            if snap["t"] < 0 or trace.entries.get(row[0]) not in SPORES or row[rs.SNAP_HEALTH] <= 0:
                continue
            spore = found.setdefault(row[0], Spore(row[0], snap["t"], row))
            spore.row, spore.held_by = row, targets[row[0]]
    for rec in trace.of("cast"):
        if rec.get("sp") == FUNGAL_CREEP and rec.get("s") in found:
            found[rec["s"]].died = rec["t"]
    for spore in found.values():
        end = spore.died if spore.died is not None else rs.pull_end(trace)
        spore.aimed_by = [rec for rec in trace.of("cast") if rec.get("tgt") == spore.guid and rec.get("s") in raid
                          and end - AIMED_MS <= rec["t"] <= end]
    return sorted(found.values(), key=lambda spore: spore.born)


def jobs_at(trace: Trace, when: int) -> dict[int, str]:
    latest: dict[int, str] = {}
    for rec in notes(trace, JOB_KEY):
        if rec["t"] <= when:
            latest[rec.get("g")] = str(rec.get("txt", ""))
    return latest


def buffed_by(trace: Trace, died: int) -> set[int]:
    raid = roster_guids(trace)
    return {rec["d"] for rec in trace.of("aura") if rec.get("sp") == FUNGAL_CREEP and not rec.get("r")
            and rec.get("d") in raid and 0 <= rec["t"] - died <= BUFF_LAG_MS}


def killers(trace: Trace, spore: Spore) -> str:
    if spore.aimed_by:
        last = spore.aimed_by[-1]
        return f"{trace.name(last['s'])} ({trace.spell(last['sp'])})"
    return ", ".join(trace.name(guid) for guid in spore.held_by) or "nobody seen"


def show_spores(trace: Trace) -> None:
    if not READER.live(trace):
        return
    pack = spores(trace)
    if not pack:
        print("spores: none")
        return
    due_steps, open_steps, lead_steps = (rs.steps(trace, key) for key in (DUE_KEY, OPEN_KEY, LEADER_KEY))
    lines, got, wanted = [], 0, 0
    for spore in pack:
        end = spore.died if spore.died is not None else rs.pull_end(trace)
        group = next((value for value, start, _ in due_steps if spore.born - 500 <= start <= end and value in GROUPS), "")
        name, place = GROUPS.get(group, ("?", None))
        leaders = [int(value) for value, start, _ in lead_steps if spore.born - 500 <= start <= end
                   and value.isdigit() and int(value)]
        opened = next((start for value, start, _ in open_steps if value == "1" and spore.born <= start <= end), None)
        line = f"  {clock(spore.born)}  due {name}, led by {trace.name(leaders[-1]) if leaders else 'nobody'}, "
        if spore.died is None:
            lines.append(line + "never killed")
            continue
        buffed, jobs = buffed_by(trace, spore.died), jobs_at(trace, spore.died)
        due = {guid for guid, job in jobs.items() if job == f"group {name}"}
        got, wanted = got + len(buffed & due), wanted + min(len(due), 5)
        spot = (f"{dist2(spore.row[1:3], place):.1f} yd from its place" if place
                else f"at {spore.row[1]:.0f}, {spore.row[2]:.0f}")
        late = "" if opened is None else f", free after {(opened - spore.born) / 1000:.1f} s"
        early = ", killed before it was free" if place and opened is None else ""
        tanks = [trace.name(guid) for guid in buffed if trace.role(guid) == "tank"]
        lines.append(line + f"killed after {(spore.died - spore.born) / 1000:.1f} s {spot} by {killers(trace, spore)}"
                     f"{late}{early}; buff on {len(buffed)}, {len(buffed & due)} of {len(due)} due"
                     + (f", TANK {', '.join(tanks)}" if tanks else ""))
    print(f"spores: {len(pack)}, {sum(spore.died is not None for spore in pack)} killed, "
          f"the buff reached {got} of {wanted} due players")
    print("\n".join(lines))


def starts_of(trace: Trace, spells) -> list[int]:
    raid, starts = roster_guids(trace), []
    for rec in trace.of("aura"):
        fresh = rec.get("sp") in spells and rec.get("d") in raid and not rec.get("r")
        if fresh and (not starts or rec["t"] - starts[-1] > SAME_MS):
            starts.append(rec["t"])
    return starts


def lowest_tank(trace: Trace, start: int, stop: int) -> str:
    holders, low = rs.steps(trace, HOLDER_KEY), None
    for snap in frames(trace):
        if not start <= snap["t"] < stop:
            continue
        holder = rs.value_at(holders, snap["t"])
        for row in snap.get("u", []):
            if str(row[0]) == holder and len(row) > rs.SNAP_HEALTH and trace.role(row[0]) == "tank":
                low = min(100.0 if low is None else low, float(row[rs.SNAP_HEALTH]))
    return "tank not seen" if low is None else f"tank down to {low:.0f}%"


def show_auras(trace: Trace) -> None:
    if not READER.live(trace):
        return
    starts = starts_of(trace, (NECROTIC_AURA,))
    if not starts:
        print("Necrotic Auras: none")
        return
    raid = roster_guids(trace)
    healers = {guid for guid in raid if trace.role(guid) == "heal"}
    lines, covered = [], 0
    for number, start in enumerate(starts, 1):
        stop = start + AURA_MS
        buttons = [str(rec.get("txt", "")) for rec in notes(trace, DEFENSIVE_KEY) if start <= rec["t"] < stop]
        buttons += [f"{trace.spell(rec['sp'])} ({trace.name(rec['s'])})" for rec in trace.of("cast")
                    if rec.get("sp") in TANK_SAVES and rec.get("s") in raid and start <= rec["t"] < stop]
        covered += bool(buttons)
        heals = [rec for rec in trace.of("heal") if rec.get("s") in healers and stop <= rec["t"] < stop + WINDOW_MS]
        on_tank = [rec for rec in heals if trace.role(rec.get("d")) == "tank"]
        hits = sum(rec.get("s") in healers and trace.entries.get(rec.get("tgt")) in ENTRIES
                   and start <= rec["t"] < stop for rec in trace.of("cast"))
        lines.append(f"  {number}. {clock(start)}  {lowest_tank(trace, start, stop)}, "
                     f"{', '.join(buttons) or 'no button'}; window healed {sum(rec['a'] for rec in on_tank) / 1000:.0f}k "
                     f"on tanks, {sum(rec['a'] for rec in heals if rec not in on_tank) / 1000:.0f}k on others; "
                     f"{hits} healer casts at him")
    print(f"Necrotic Auras: {len(starts)}, {covered} with a tank button")
    print("\n".join(lines))


def show_doom(trace: Trace) -> None:
    if not READER.live(trace):
        return
    starts = starts_of(trace, DOOMS)
    if not starts:
        print("Inevitable Doom: none")
        return
    raid = roster_guids(trace)
    hits = [rec for rec in trace.of("dmg") if rec.get("sp") in DOOMS]
    resisted = sum(rec.get("rs", 0) for rec in hits)
    whole = resisted + sum(rec.get("a", 0) for rec in hits)
    print(f"Inevitable Doom: {len(starts)}, the first at {clock(starts[0])}; {len(hits)} hits"
          + (f", shadow resistance took {resisted / whole:.0%}" if whole else ""))
    for number, start in enumerate(starts, 1):
        stop = start + 10500
        uses = [f"{trace.name(rec['s'])} {trace.spell(rec['sp'])}" for rec in trace.of("cast")
                if rec.get("s") in raid and rec.get("sp") in ESCAPES | DOOM_COVERS and start <= rec["t"] < stop]
        dead = sum(start <= rec["t"] < stop for rec in trace.of("death"))
        if uses or dead:
            print(f"  {number}. {clock(start)}  {', '.join(uses) or 'nothing used'}"
                  + (f", {dead} died" if dead else ""))


def show_cooldowns(trace: Trace) -> None:
    if not READER.live(trace):
        return
    show_burst(trace, HEROISM_KEY)
    raid, buffs = roster_guids(trace), rs.aura_spans(trace, FUNGAL_CREEP)
    uses = [rec for rec in trace.of("cast") if rec.get("sp") in DAMAGE_COOLDOWNS - HEROISM and rec.get("s") in raid
            and rec["t"] >= 0]
    inside = sum(any(start <= rec["t"] <= stop for start, stop in buffs.get(rec["s"], ())) for rec in uses)
    print(f"damage cooldowns: {len(uses) or 'none'}" + (f", {inside} under the user's own buff" if uses else ""))


SECTIONS = (("phases", "one phase; melee out of reach", show_phases),
            ("spores", "per spore its leader, killer, place and buff", show_spores),
            ("auras", "per Necrotic Aura the tank, his button, the window", show_auras),
            ("doom", "who shed Inevitable Doom, the raid cooldowns over it", show_doom),
            ("burst", "cooldowns against the buff, and Heroism", show_cooldowns),
            *READER.sections[1:])


def main() -> int:
    return run_sections(__doc__, SECTIONS, READER.show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
