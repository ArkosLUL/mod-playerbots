#!/usr/bin/env python3
"""Read an Auriaya pull from a RaidObs trace: the Sentries reaching the off-tank, their kills, deaths.

    auriaya.py <file>             every section
    auriaya.py <file> --summary   the opening, the Sentries, who fell and the deaths by mechanic
    auriaya.py <file> --opening   when the Sentries reach the off-tank, in what form and behind what

What the generic views miss here:

- **The off-tank is the first tank to write `auriaya.sentry`.** The main tank writes it only once no
  off-tank is left alive.
- **A form put on before the pull has no aura row.** A bear is read from its power type instead: rage.
- **A Sentry can stand idle in the room.** One without a target holds every damage dealer while an
  off-tank lives, so the longest stretch with a living Sentry on nobody is the raid's own wait.
- **A bot or a Sentry can fall under the floor** (z -27.7) and stay there; nothing reaches it or is held
  by it. The walk that throws a bot down has a goal at that same height, whether or not he falls. `auriaya
  floor reach hold` refuses such a `reach melee`, `reach spell` or heal walk, a `veto` row a stretch.
"""
from __future__ import annotations

import collections
import pathlib
import sys

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from raidobs.cli import run_sections  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.geometry import dist2, frames, guids_of_entry  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, notes  # noqa: E402

ENCOUNTER = "auriaya"

NPC_AURIAYA = 33515
NPC_SENTRY = 34014
NPC_DEFENDER = 34035
NPC_ESSENCE = 34098

CLASS_DRUID = 11
POWER_RAGE = 1

SPELL_NATURES_GRASP = 53312
DEFENSIVES = {871: "Shield Wall", 12976: "Last Stand", 498: "Divine Protection", 61336: "Survival Instincts",
              22812: "Barkskin", 22842: "Frenzied Regeneration", 48792: "Icebound Fortitude",
              55233: "Vampiric Blood"}

CONTACT_YD = 8.0
FLOOR_Z = 400.0
OPENING_MS = 40000
FIRST_HITS = 3
SENTRY_WALK = "auriaya sentry taunt action"
FLOOR_HOLD = "auriaya floor reach hold"
SENTRY_BURST = "auriaya.burst"


def mine(trace: Trace) -> bool:
    return encounter_of(trace) == ENCOUNTER


def show_banner(trace: Trace) -> None:
    print(f"Auriaya  {trace.path.name}")
    if not mine(trace):
        print("  not an Auriaya pull, every section below reads empty")
        return
    ends = trace.of("end")
    out = ends[-1].get("out", "?") if ends else "?"
    when = f" at {clock(ends[-1]['t'])}" if ends else ""
    print(f"  outcome {out}{when}, {len(combat_deaths(trace))} death(s)")


def off_tank(trace: Trace) -> int | None:
    return next((rec["g"] for rec in notes(trace, "auriaya.sentry") if trace.role(rec["g"]) == "tank"), None)


def rows_of(trace: Trace, guid: int) -> list[tuple[int, list]]:
    return [(snap["t"], row) for snap in frames(trace) for row in snap.get("u", []) if row[0] == guid]


def sentry_hits(trace: Trace, guid: int) -> list[dict]:
    sentries = guids_of_entry(trace, NPC_SENTRY)
    return [rec for rec in trace.of("dmg", "abs") if rec.get("d") == guid and rec.get("s") in sentries]


def contact(trace: Trace, guid: int) -> int | None:
    """When the Sentries reach him: the first one on him within reach, or its first hit if that is earlier."""
    sentries = guids_of_entry(trace, NPC_SENTRY)
    first_hit = next((rec["t"] for rec in sentry_hits(trace, guid)), None)
    for snap in frames(trace):
        if first_hit is not None and snap["t"] >= first_hit:
            break
        rows = {row[0]: row for row in snap.get("u", [])}
        tank = rows.get(guid)
        if tank is None or snap["t"] < 0:
            continue
        for sentry in sentries & rows.keys():
            row = rows[sentry]
            if row[5] > 0 and row[7] == guid and dist2(row[1:3], tank[1:3]) <= CONTACT_YD:
                return snap["t"]
    return first_hit


def in_bear_form(trace: Trace, guid: int, when: int) -> bool | None:
    """None for anybody but a druid, or where nothing was sampled."""
    if trace.classes.get(guid) != CLASS_DRUID:
        return None
    seen = None
    for t, row in rows_of(trace, guid):
        if seen is not None and t > when:
            break
        if len(row) > 12:
            seen = row[12] == POWER_RAGE
    return seen


def defensives_up(trace: Trace, guid: int, when: int) -> list[int]:
    up: list[int] = []
    for rec in trace.of("aura"):
        if rec["t"] > when:
            break
        if rec.get("d") != guid or rec.get("sp") not in DEFENSIVES:
            continue
        if rec["sp"] in up:
            up.remove(rec["sp"])
        if not rec.get("r"):
            up.append(rec["sp"])
    return up


def first_defensive(trace: Trace, guid: int) -> dict | None:
    return next((rec for rec in trace.of("aura") if rec.get("d") == guid and rec.get("sp") in DEFENSIVES
                 and not rec.get("r")), None)


def opening(trace: Trace) -> dict | None:
    guid = off_tank(trace)
    if guid is None:
        return None
    when = contact(trace, guid)
    fallen = next((t for t, row in rows_of(trace, guid) if row[3] < FLOOR_Z), None)
    grasp = next((rec["t"] for rec in trace.of("cast") if rec.get("s") == guid and rec.get("sp") == SPELL_NATURES_GRASP
                  and rec["t"] <= OPENING_MS), None)
    died = next((death["t"] for death in combat_deaths(trace) if death["g"] == guid), None)
    return {
        "g": guid, "contact": when, "fallen": fallen, "grasp": grasp, "died": died,
        "bear_at_pull": in_bear_form(trace, guid, 0),
        "bear_at_contact": in_bear_form(trace, guid, when) if when is not None else None,
        "up": defensives_up(trace, guid, when) if when is not None else [],
        "first_up": first_defensive(trace, guid),
        "hits": [(rec["t"], rec.get("a", 0)) for rec in sentry_hits(trace, guid) if rec["e"] == "dmg"][:FIRST_HITS],
    }


def form_word(bear: bool | None) -> str:
    return "not sampled" if bear is None else "bear" if bear else "no bear form"


def show_opening(trace: Trace) -> None:
    print("THE SENTRIES REACH THE OFF-TANK")
    if not mine(trace):
        return
    seen = opening(trace)
    if seen is None:
        print("  no off-tank wrote auriaya.sentry")
        return
    guid = seen["g"]
    if seen["contact"] is None:
        print(f"  {trace.name(guid)}: never")
    else:
        print(f"  {trace.name(guid)} at {clock(seen['contact'])}")
        if trace.classes.get(guid) == CLASS_DRUID:
            print(f"  form: {form_word(seen['bear_at_pull'])} at the pull, {form_word(seen['bear_at_contact'])} then")
        up = ", ".join(DEFENSIVES[spell] for spell in seen["up"])
        late = seen["first_up"]
        if not up and late is not None:
            up = f"none, the first is {DEFENSIVES[late['sp']]} at {clock(late['t'])}"
        print(f"  defensive up: {up or 'none all pull'}")
    if seen["hits"]:
        print("  first hits: " + ", ".join(f"{amount:,} at {clock(t)}" for t, amount in seen["hits"]))
    if seen["grasp"] is not None:
        print(f"  Nature's Grasp at {clock(seen['grasp'])}")
    if seen["fallen"] is not None:
        print(f"  UNDER THE FLOOR from {clock(seen['fallen'])}")
    print(f"  died {clock(seen['died'])}" if seen["died"] is not None else "  lived")


def sentry_last_seen(trace: Trace) -> list[int]:
    """When each Sentry was last sampled alive, which is its death unless the pull ended first."""
    sentries = guids_of_entry(trace, NPC_SENTRY)
    seen: dict[int, int] = {}
    for snap in frames(trace):
        for row in snap.get("u", []):
            if row[0] in sentries and row[5] > 0:
                seen[row[0]] = snap["t"]
    return sorted(seen.values())


def longest_idle(trace: Trace) -> tuple[int, int]:
    """The longest stretch with one living Sentry on nobody once any of them has a target: (length, start)."""
    sentries = guids_of_entry(trace, NPC_SENTRY)
    began: dict[int, int] = {}
    best = (0, 0)
    engaged = False
    for snap in frames(trace):
        rows = [row for row in snap.get("u", []) if row[0] in sentries]
        engaged = engaged or any(row[7] for row in rows)
        if not engaged:
            continue
        for row in rows:
            if row[5] <= 0 or row[7]:
                began.pop(row[0], None)
                continue
            start = began.setdefault(row[0], snap["t"])
            best = max(best, (snap["t"] - start, start), key=lambda stretch: stretch[0])
    return best


def show_sentries(trace: Trace) -> None:
    print("SENTRIES")
    if not mine(trace):
        return
    snaps = frames(trace)
    over = snaps[-1]["t"] if snaps else 0
    ends = sentry_last_seen(trace)
    if not ends:
        print("  none sampled")
        return
    print("  dead at " + ", ".join("the end alive" if t >= over else clock(t) for t in ends))
    length, start = longest_idle(trace)
    if length:
        print(f"  longest with a living one on nobody: {length / 1000:.0f}s from {clock(start)}")
    cast = collections.Counter(str(note.get("txt")) for note in notes(trace, SENTRY_BURST))
    print("  cooldowns on them: " + (", ".join(f"{name} {count}" for name, count in cast.most_common()) or "none"))


def under_floor(trace: Trace, guids) -> dict[int, tuple[int, int, float]]:
    """By unit, when it was first and last sampled alive under the floor, and for how many seconds in all."""
    out: dict[int, tuple[int, int, float]] = {}
    before = None
    for snap in frames(trace):
        for row in snap.get("u", []):
            if row[0] not in guids or row[3] >= FLOOR_Z or row[5] <= 0:
                continue
            first, last, seconds = out.get(row[0], (snap["t"], snap["t"], 0.0))
            out[row[0]] = (first, snap["t"], seconds + ((snap["t"] - before) / 1000 if last == before else 0.0))
        before = snap["t"]
    return out


def show_floor(trace: Trace) -> None:
    print("UNDER THE FLOOR")
    if not mine(trace):
        return
    fallen = under_floor(trace, trace.roles.keys())
    for guid, (first, last, seconds) in sorted(fallen.items(), key=lambda item: item[1]):
        print(f"  {trace.name(guid)} ({trace.role(guid)}) {clock(first)} .. {clock(last)}, {seconds:.0f}s")
    for guid, (first, last, seconds) in sorted(under_floor(trace, guids_of_entry(trace, NPC_SENTRY)).items()):
        print(f"  a Sentry {clock(first)} .. {clock(last)}, {seconds:.0f}s")
    walks = [rec for rec in trace.of("move") if rec.get("k") == "point" and rec.get("z") is not None]
    low = collections.Counter(rec.get("by") for rec in walks if rec["z"] < FLOOR_Z)
    by = "".join(f", {name} {count}" for name, count in low.most_common())
    held = sum(1 for rec in trace.of("veto") if rec.get("m") == FLOOR_HOLD)
    print(f"  bots {len(fallen)}, {sum(seconds for *_, seconds in fallen.values()):.0f}s together; "
          f"walks aimed there {sum(low.values())} of {len(walks)}{by}; reach walks held {held}")


def mechanic(trace: Trace, death: dict) -> str:
    killer = trace.entries.get(death.get("killer"))
    rewind = sorted(death.get("rewind") or [], key=lambda row: row[0])
    spell_id = rewind[-1][2] if rewind else 0
    spell = (trace.spells.get(spell_id) or f"spell {spell_id}") if spell_id else "melee"
    who = {NPC_AURIAYA: "Auriaya", NPC_SENTRY: "Sentry", NPC_DEFENDER: "Feral Defender",
           NPC_ESSENCE: "Seeping Essence"}.get(killer) or trace.name(death.get("killer"))
    return f"{who} {spell}"


def show_deaths(trace: Trace) -> None:
    print("DEATHS BY MECHANIC")
    if not mine(trace):
        return
    counts: dict[str, list[dict]] = collections.defaultdict(list)
    for death in combat_deaths(trace):
        counts[mechanic(trace, death)].append(death)
    if not counts:
        print("  none")
    for name, deaths in sorted(counts.items(), key=lambda item: -len(item[1])):
        roles = collections.Counter(trace.role(death["g"]) for death in deaths)
        print(f"  {len(deaths):3d}  {name}, first at {clock(deaths[0]['t'])} "
              f"({', '.join(f'{role} {n}' for role, n in roles.most_common())})")


SECTIONS = (
    ("opening", "when the Sentries reach the off-tank, his form, the defensive up, his first hits and death",
     show_opening),
    ("sentries", "when each Sentry died, the longest any stood on nobody, the cooldowns spent on them",
     show_sentries),
    ("floor", "bots and Sentries under the floor and for how long, walks aimed there and reach walks held",
     show_floor),
    ("deaths", "deaths by mechanic", show_deaths),
)

SUMMARY = ("opening", "sentries", "floor", "deaths")


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
