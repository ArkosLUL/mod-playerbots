#!/usr/bin/env python3
"""Read a General Zarithrian pull from a RaidObs trace: the pull, adds, tank swaps, Roars, what killed the raid.

    general_zarithrian.py <file>               every section
    general_zarithrian.py <file> --pull        who he took first, who stood too near him, who was locked out
    general_zarithrian.py <file> --adds        each wave: when it landed, how long it lived, who held it, its Novas
    general_zarithrian.py <file> --tanks       who held Zarithrian, each tank's duty, anyone but a tank by name
    general_zarithrian.py <file> --armor       Cleave Armor stacks on both tanks at every change of holder
    general_zarithrian.py <file> --roars       each Intimidating Roar: the answer, whom he turned on
    general_zarithrian.py <file> --places      how long each bot stood on its place
    general_zarithrian.py <file> --targets     what the resolver had the bots on
    general_zarithrian.py <file> --defensives  tank buttons, calls to a human tank
    general_zarithrian.py <file> --deaths      what killed the raid and when, by phase
    general_zarithrian.py <file> --summary     the banner, adds, armor and deaths

What the generic views miss here:

- **`zar.phase` is what the raid does**: 1 no add in the fight, 2 adds first, 3 he is at 10% or less and the
  raid burns him past any wave. An add counts from the moment it fights, about 11 s after it spawns.
- **The pull is read off the snapshots before it**, since no probe reaches a trace that isn't open yet. The
  flame walls shut behind the pull 7 yd north of his spawn, so whoever stands north of him is locked out.
- **Cleave Armor 74367 deals no damage**, so no damage view shows it: -20% armor a stack, 30 s, and the
  swap is judged by the stacks the old holder left with and the new one came with. A swap at 2 is the plan.
- **`zar.roar` is 1 from 8 s before a Roar is due**, which is when the ward and the totem go out.
- **A lone paladin tank clears himself**: `zar.shield` reads taunt, on, off.
"""
from __future__ import annotations

import collections
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.geometry import dist2  # noqa: E402
from raidobs.trace import Trace, clock, roster_guids  # noqa: E402

ENCOUNTER = "general-zarithrian"
PHASE_KEY = "zar.phase"
HOLDER_KEY = "zar.holder"
ADDS_KEY = "zar.adds"
ARMOR_KEY = "zar.armor"
DUTY_KEY = "zar.duty"
STAND_KEY = "zar.stand"
TARGET_KEY = "zar.target"
DEFENSIVE_KEY = "zar.defensive"
FEAR_KEY = "zar.fear"
SHIELD_KEY = "zar.shield"
CALLS = "zar.humancall"
PHASES = {"1": "no adds", "2": "adds up", "3": "burn"}
DUTIES = {"1": "Zarithrian", "2": "adds"}

SPAWN = (3049.7, 528.1)
KEEP_OFF_YD = 28.0
PLATFORM = (3013.4, 529.5)
PLATFORM_YD = 70.0

NPC_FLAMECALLER = 39814
SPELL_CLEAVE_ARMOR = 74367
SPELL_ROAR = 74384
BLAST_NOVAS = (74392, 74393)
SWAP_STACKS = 2
SAME_WAVE_MS = 15000
ROAR_LEAD_MS = 9000
ROAR_MS = 6000


def live(trace: Trace) -> bool:
    return rs.is_pull(trace, ENCOUNTER)


def armor_at(trace: Trace, guid: int, when: int) -> int:
    stacks = 0
    for rec in trace.of("aura"):
        if rec["t"] > when:
            break
        if rec.get("sp") == SPELL_CLEAVE_ARMOR and rec.get("d") == guid:
            stacks = 0 if rec.get("r") else rec.get("st", 1)
    return stacks


def swaps(trace: Trace) -> list[dict]:
    held = [(int(value), start) for value, start, _ in rs.steps(trace, HOLDER_KEY) if value != rs.NOBODY]
    return [{"t": start, "old": old, "new": new, "old_stacks": armor_at(trace, old, start),
             "new_stacks": armor_at(trace, new, start)}
            for (old, _), (new, start) in zip(held, held[1:]) if old != new]


def worst_armor(trace: Trace) -> tuple[int, int, int] | None:
    rows = [(rec.get("st", 1), rec["t"], rec.get("d")) for rec in trace.of("aura")
            if rec.get("sp") == SPELL_CLEAVE_ARMOR and not rec.get("r")]
    return max(rows, key=lambda row: (row[0], -row[1])) if rows else None


def opening(trace: Trace) -> dict | None:
    rows = rs.alive_at(trace, 0)
    raid = {guid: row for guid, row in rows.items() if guid in roster_guids(trace)}
    if not raid:
        return None
    first = next((int(value) for value, _, _ in rs.steps(trace, HOLDER_KEY) if value != rs.NOBODY), None)
    return {
        "first": first,
        "near": sorted((round(dist2(row[1:3], SPAWN)), guid) for guid, row in raid.items()
                       if dist2(row[1:3], SPAWN) < KEEP_OFF_YD and guid != first),
        "out": sorted((guid for guid, row in raid.items()
                       if row[1] > SPAWN[0] or dist2(row[1:3], PLATFORM) > PLATFORM_YD), key=trace.name),
    }


def add_waves(trace: Trace) -> list[dict]:
    end = rs.frames(trace)[-1]["t"] if rs.frames(trace) else 0
    landings = [start for value, start, _ in rs.steps(trace, ADDS_KEY) if value != "0"]
    waves: list[dict] = []
    for guid, seen in sorted(rs.creatures(trace, {NPC_FLAMECALLER}).items(), key=lambda item: item[1]["first"]):
        if not waves or seen["first"] - waves[-1]["t"] > SAME_WAVE_MS:
            waves.append({"t": seen["first"], "adds": [], "last": 0, "alive": 0, "held": collections.Counter()})
        wave = waves[-1]
        wave["adds"].append(guid)
        wave["last"] = max(wave["last"], seen["last"])
        wave["alive"] += seen["last"] >= end
        wave["held"].update(seen["held"])
    for wave in waves:
        wave["landed"] = next((start for start in landings if wave["t"] <= start <= wave["last"]), None)
        wave["novas"] = sorted(rec["t"] for rec in trace.of("cast")
                               if rec.get("sp") in BLAST_NOVAS and rec.get("s") in wave["adds"])
        wave["hit"] = sum(1 for rec in trace.of("dmg")
                          if rec.get("sp") in BLAST_NOVAS and rec.get("s") in wave["adds"])
    return waves


def roars(trace: Trace) -> list[dict]:
    answers = rs.moments(trace, FEAR_KEY)
    holders = rs.steps(trace, HOLDER_KEY)
    rows = []
    for cast in trace.of("cast"):
        if cast.get("sp") != SPELL_ROAR:
            continue
        start = cast["t"]
        rows.append({
            "t": start, "holder": int(rs.value_at(holders, start) if holders else 0),
            "answers": [(guid, what) for when, guid, what in answers if start - ROAR_LEAD_MS <= when <= start + ROAR_MS],
            "feared": {rec.get("d") for rec in trace.of("aura") if rec.get("sp") == SPELL_ROAR and not rec.get("r")
                       and start <= rec["t"] <= start + ROAR_MS},
            "turned": [int(value) for value, begin, _ in holders
                       if start < begin <= start + ROAR_MS and value != rs.NOBODY
                       and trace.role(int(value)) != "tank"]})
    return rows


def show_banner(trace: Trace) -> None:
    rs.show_banner(trace, ENCOUNTER, "General Zarithrian", (PHASE_KEY, HOLDER_KEY))


def show_pull(trace: Trace) -> None:
    if not live(trace):
        return
    seen = opening(trace)
    if seen is None:
        print("pull: no snapshot before it")
        return
    print(f"pull: first on {rs.who(trace, seen['first']) if seen['first'] else 'nobody noted'}")
    print(f"  nearer to him than {KEEP_OFF_YD:.0f} yd: "
          + (", ".join(f"{rs.who(trace, guid)} {yards} yd" for yards, guid in seen["near"]) or "nobody else"))
    print("  north of him or off the platform as the walls shut: "
          + (", ".join(rs.who(trace, guid) for guid in seen["out"]) or "nobody"))


def show_adds(trace: Trace) -> None:
    if not live(trace):
        return
    rs.show_phases(trace, PHASE_KEY, PHASES)
    waves = add_waves(trace)
    print(f"add waves: {len(waves)}")
    for wave in waves:
        landed = wave["landed"] if wave["landed"] is not None else wave["t"]
        lived = f"{(wave['last'] - landed) / 1000:.1f} s from landing"
        state = f"{wave['alive']} alive at the end" if wave["alive"] else f"all dead {lived}"
        nova = f"{len(wave['novas'])} Blast Nova(s), {wave['hit']} hit(s)" if wave["novas"] else "no Blast Nova"
        print(f"  {clock(landed)}  {len(wave['adds'])} add(s), {state}, {nova}; on {rs.held_by(trace, wave['held'])}")


def show_tanks(trace: Trace) -> None:
    if live(trace):
        rs.show_holders(trace, HOLDER_KEY, "held Zarithrian")
        rs.show_duties(trace, DUTY_KEY, DUTIES)


def show_armor(trace: Trace) -> None:
    if not live(trace):
        return
    worst = worst_armor(trace)
    if worst is None:
        print("Cleave Armor: no stack recorded")
        return
    print(f"Cleave Armor: worst {worst[0]} stack(s) on {rs.who(trace, worst[2])} at {clock(worst[1])}")
    late = sum(stop - start for value, start, stop in rs.steps(trace, ARMOR_KEY) if int(value) > SWAP_STACKS)
    print(f"  {late / 1000:.1f} s on a tank with more than {SWAP_STACKS}")
    for swap in swaps(trace):
        print(f"  {clock(swap['t'])}  {trace.name(swap['old'])} ({swap['old_stacks']}) -> "
              f"{trace.name(swap['new'])} ({swap['new_stacks']})")
    if rs.moments(trace, SHIELD_KEY):
        rs.show_moments(trace, SHIELD_KEY, "a lone paladin's shield")


def show_roars(trace: Trace) -> None:
    if not live(trace):
        return
    rows = roars(trace)
    print(f"Intimidating Roars: {len(rows) or 'none'}")
    for row in rows:
        holder = rs.who(trace, row["holder"]) if row["holder"] else "nobody"
        state = "feared" if row["holder"] in row["feared"] else "not feared"
        answers = ", ".join(f"{trace.name(guid)} {what}" for guid, what in row["answers"]) or "none"
        turned = ", ".join(rs.who(trace, guid) for guid in row["turned"]) or "nobody else"
        print(f"  {clock(row['t'])}  on {holder}, {state}; {len(row['feared'])} feared; answers: {answers}; "
              f"turned on {turned}")


def show_places(trace: Trace) -> None:
    if live(trace):
        rs.show_places(trace, STAND_KEY)


def show_targets(trace: Trace) -> None:
    if live(trace):
        rs.show_targets(trace, TARGET_KEY)


def show_defensives(trace: Trace) -> None:
    if live(trace):
        rs.show_moments(trace, DEFENSIVE_KEY, "tank buttons")
        rs.show_calls(trace, CALLS)


def show_deaths(trace: Trace) -> None:
    if live(trace):
        rs.show_deaths(trace, PHASE_KEY, PHASES)


SECTIONS = (
    ("pull", "who he took first, who stood too near him, who was locked out", show_pull),
    ("adds", "each wave: when it landed, how long it lived, who held it, its Novas", show_adds),
    ("tanks", "who held Zarithrian, each tank's duty, anyone but a tank by name", show_tanks),
    ("armor", "Cleave Armor stacks on both tanks at every change of holder", show_armor),
    ("roars", "each Intimidating Roar: the answer, whom he turned on", show_roars),
    ("places", "how long each bot stood on its place", show_places),
    ("targets", "what the resolver had the bots on", show_targets),
    ("defensives", "tank buttons, calls to a human tank", show_defensives),
    ("deaths", "what killed the raid and when, by phase", show_deaths),
)

SUMMARY = ("adds", "armor", "deaths")


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
