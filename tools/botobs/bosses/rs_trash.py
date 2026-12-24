#!/usr/bin/env python3
"""Read a Ruby Sanctum trash pull from a RaidObs trace: the pack, its tanks, shouts, Flame Waves, deaths.

    rs_trash.py <file>               every section
    rs_trash.py <file> --pack        which pack, how long it took, each mob: how long it lived, whom it was on
    rs_trash.py <file> --tanks       each tank's duty
    rs_trash.py <file> --shouts      each Rallying Shout: the mobs in the Commander's reach and under it
    rs_trash.py <file> --waves       each Flame Wave: cut or not, by whom, whom it hit; Scorches landed
    rs_trash.py <file> --places      how long each tank stood on its place
    rs_trash.py <file> --targets     what the resolver had the bots on
    rs_trash.py <file> --defensives  tank buttons, disarms, calls to a human tank
    rs_trash.py <file> --deaths      what killed the raid and when, by phase
    rs_trash.py <file> --summary     the banner, pack, shouts and deaths

What the generic views miss here:

- **No boss state opens this trace.** The trash tick calls `MarkPull` once a bot and a Charscale fight, so it
  ends `idle` 30 s after combat, `wipe`, or `mapgone` when the test tool closes the instance, never `kill`.
  `pull_outcome` judges it: `kill` when every mob that fought is gone, dead mobs leave the snapshots at once.
- **A sleeping pack is in the snapshots too**, up to 150 yd out. Only a mob that ever had a target counts here.
- **`rs.pack` is the letter in `docs/raids/ruby-sanctum/trash.md`**, `?` when no mob has a known spawn. It
  names the pack that came first; a second pack that joins shows in the mob list only.
- **`rs.near` counts pack mobs within 20 yd of the Commander**, the reach of his shout, `rs.rally` the mobs that
  carry it. Auras on creatures are in no other record.
- **A Flame Wave is `cut` when the Invoker stops casting before its 2.5 s are over.** A wave that went off and
  hit nobody was stepped out of.
"""
from __future__ import annotations

import collections
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, roster_guids  # noqa: E402

ENCOUNTER = "rs-trash"
PACK_KEY = "rs.pack"
PHASE_KEY = "rs.phase"
NEAR_KEY = "rs.near"
RALLY_KEY = "rs.rally"
DUTY_KEY = "rs.duty"
STAND_KEY = "rs.stand"
STEP_KEY = "rs.step"
TARGET_KEY = "rs.target"
KICK_KEY = "rs.kick"
DISARM_KEY = "rs.disarm"
DEFENSIVE_KEY = "rs.defensive"
CALLS = "rs.humancall"
PHASES = {"1": "pick-up", "2": "pack", "3": "Commander left"}
DUTIES = {"1": "pack", "2": "Commander or second mob", "3": "free"}

UNKNOWN_PACK = "?"
MOBS = {40417: "Invoker", 40419: "Assaulter", 40421: "Elite", 40423: "Commander"}
SPELL_RALLYING_SHOUT = 75414
SPELL_FLAME_WAVE = 75413
SCORCHES = (75412, 75419)
SNAP_CASTING = 10
WAVE_CAST_MS = 2500
WAVE_FULL_MS = 2100
WAVE_LAND_MS = 4000
SCORCH_LAND_MS = 3500
SHOUT_LAND_MS = 3000


def live(trace: Trace) -> bool:
    return rs.is_pull(trace, ENCOUNTER)


def pack_mobs(trace: Trace) -> dict[int, dict]:
    """The Charscales that fought, by guid; `alive` when the last snapshot still has one."""
    snaps = rs.frames(trace)
    end = snaps[-1]["t"] if snaps else 0
    return {guid: {**seen, "alive": seen["last"] >= end}
            for guid, seen in rs.creatures(trace, MOBS).items() if seen["held"]}


def recorded_end(trace: Trace) -> str:
    ends = trace.of("end")
    return ends[-1].get("out", "?") if ends else "?"


def pull_outcome(trace: Trace) -> tuple[str, str | None]:
    recorded = recorded_end(trace)
    mobs = pack_mobs(trace)
    roster = roster_guids(trace)
    dead = {death.get("g") for death in combat_deaths(trace)} & roster
    judged = recorded
    if mobs and not any(mob["alive"] for mob in mobs.values()):
        judged = "kill"
    elif len(dead) * 2 > len(roster):
        judged = "wipe"
    return judged, recorded if judged != recorded else None


def pull_progress(trace: Trace) -> tuple[float, str] | None:
    mobs = pack_mobs(trace)
    if not mobs:
        return None
    lows: dict[int, float] = {}
    for snap in rs.frames(trace):
        for row in snap.get("u", []):
            if snap["t"] >= 0 and row[0] in mobs and len(row) > rs.SNAP_HEALTH:
                lows[row[0]] = min(lows.get(row[0], 100.0), float(row[rs.SNAP_HEALTH]))
    pool = {guid: trace.maxhp.get(guid) or 1 for guid in mobs}
    left = sum(pool[guid] * lows[guid] for guid, mob in mobs.items() if mob["alive"]) / sum(pool.values())
    alive = sum(mob["alive"] for mob in mobs.values())
    return left, f"{left:.0f}% of the pack, {alive} of {len(mobs)} mob(s) alive"


def shouts(trace: Trace) -> list[dict]:
    near, rally = rs.steps(trace, NEAR_KEY), rs.steps(trace, RALLY_KEY)
    rows = []
    for cast in trace.of("cast"):
        if cast.get("sp") != SPELL_RALLYING_SHOUT:
            continue
        start = cast["t"]
        rows.append({"t": start, "near": int(rs.value_at(near, start)) if near else None,
                     "under": max((int(value) for value, begin, stop in rally
                                   if begin <= start + SHOUT_LAND_MS and stop > start), default=0)})
    return rows


def casting_ms(trace: Trace, guid: int, spell: int, start: int) -> int:
    seen = [snap["t"] for snap in rs.frames(trace) if start <= snap["t"] <= start + WAVE_CAST_MS + rs.SNAP_GAP_MS
            for row in snap.get("u", []) if row[0] == guid and len(row) > SNAP_CASTING and row[SNAP_CASTING] == spell]
    return seen[-1] - start if seen else 0


def flame_waves(trace: Trace) -> list[dict]:
    kicks = [(when, guid) for when, guid, what in rs.moments(trace, KICK_KEY) if what == "wave"]
    steps = [(when, guid) for when, guid, what in rs.moments(trace, STEP_KEY) if what == "wave"]
    rows = []
    for cast in trace.of("cast"):
        if cast.get("sp") != SPELL_FLAME_WAVE:
            continue
        start = cast["t"]
        window = (start, start + WAVE_CAST_MS)
        rows.append({"t": start, "by": cast.get("s"), "cast": casting_ms(trace, cast.get("s"), SPELL_FLAME_WAVE, start),
                     "kicked": [guid for when, guid in kicks if window[0] <= when <= window[1]],
                     "stepped": {guid for when, guid in steps if window[0] <= when <= window[1]},
                     "hit": sorted({rec.get("d") for rec in trace.of("dmg") if rec.get("sp") == SPELL_FLAME_WAVE
                                    and rec.get("s") == cast.get("s") and start <= rec["t"] <= start + WAVE_LAND_MS},
                                   key=trace.name)})
    return rows


def scorches(trace: Trace) -> tuple[int, int]:
    casts = [(rec["t"], rec.get("s")) for rec in trace.of("cast") if rec.get("sp") in SCORCHES]
    hits = [(rec["t"], rec.get("s")) for rec in trace.of("dmg") if rec.get("sp") in SCORCHES]
    landed = sum(1 for start, by in casts
                 if any(source == by and start <= when <= start + SCORCH_LAND_MS for when, source in hits))
    return len(casts), landed


def show_banner(trace: Trace) -> None:
    if not rs.show_banner(trace, ENCOUNTER, "Ruby Sanctum trash", (PACK_KEY, PHASE_KEY)):
        return
    judged, overruled = pull_outcome(trace)
    print(f"judged: {judged}" + (f" (the end record says {overruled})" if overruled else ""))


def show_pack(trace: Trace) -> None:
    if not live(trace):
        return
    mobs = pack_mobs(trace)
    values = [value for value, _, _ in rs.steps(trace, PACK_KEY)]
    letters = [value for value in values if value != UNKNOWN_PACK] or values[:1]
    print(f"pack: {' then '.join(letters) or f'no {PACK_KEY} note'}")
    if not mobs:
        print("  no Charscale fought")
        return
    kinds = collections.Counter(MOBS[trace.entries[guid]] for guid in mobs)
    start, stop = min(mob["first"] for mob in mobs.values()), max(mob["last"] for mob in mobs.values())
    print("  " + ", ".join(f"{count} {kind}(s)" for kind, count in kinds.most_common())
          + f", fought for {(stop - start) / 1000:.1f} s")
    rs.show_phases(trace, PHASE_KEY, PHASES)
    for guid, mob in sorted(mobs.items(), key=lambda item: item[1]["last"]):
        fate = f"alive at {mob['health']:.0f}%" if mob["alive"] else f"dead at {clock(mob['last'])}"
        print(f"  {MOBS[trace.entries[guid]]} {fate}, on {rs.held_by(trace, mob['held'])}")


def show_tanks(trace: Trace) -> None:
    if live(trace):
        rs.show_duties(trace, DUTY_KEY, DUTIES)


def show_shouts(trace: Trace) -> None:
    if not live(trace):
        return
    rows = shouts(trace)
    print(f"Rallying Shouts: {len(rows) or 'none'}")
    for row in rows:
        near = f"no {NEAR_KEY} note" if row["near"] is None else f"{row['near']} pack mob(s) in reach"
        verdict = f"{row['under']} mob(s) under it" if row["under"] else "nobody under it"
        print(f"  {clock(row['t'])}  {near}, {verdict}")


def show_waves(trace: Trace) -> None:
    if not live(trace):
        return
    rows = flame_waves(trace)
    print(f"Flame Waves: {len(rows) or 'none'}")
    for row in rows:
        cut = f"cut after {row['cast'] / 1000:.1f} s" if row["cast"] < WAVE_FULL_MS else "went off"
        by = f" by {', '.join(trace.name(guid) for guid in row['kicked'])}" if row["kicked"] else ""
        hit = ", ".join(rs.who(trace, guid) for guid in row["hit"]) or "nobody"
        print(f"  {clock(row['t'])}  {cut}{by}; hit {hit}; {len(row['stepped'])} bot(s) stepped out")
    casts, landed = scorches(trace)
    turns = collections.Counter(guid for _, guid, what in rs.moments(trace, KICK_KEY) if what == "scorch")
    print(f"Scorches: {casts} cast, {landed} landed; kicked by "
          + (", ".join(f"{trace.name(guid)} {count}" for guid, count in turns.most_common()) or "nobody"))


def show_places(trace: Trace) -> None:
    if live(trace):
        rs.show_places(trace, STAND_KEY)


def show_targets(trace: Trace) -> None:
    if live(trace):
        rs.show_targets(trace, TARGET_KEY)


def show_defensives(trace: Trace) -> None:
    if live(trace):
        rs.show_moments(trace, DEFENSIVE_KEY, "tank buttons")
        rs.show_moments(trace, DISARM_KEY, "disarms (first or second Elite)")
        rs.show_calls(trace, CALLS)


def show_deaths(trace: Trace) -> None:
    if live(trace):
        rs.show_deaths(trace, PHASE_KEY, PHASES)


SECTIONS = (
    ("pack", "which pack, how long it took, each mob: how long it lived, whom it was on", show_pack),
    ("tanks", "each tank's duty", show_tanks),
    ("shouts", "each Rallying Shout: the mobs in the Commander's reach and under it", show_shouts),
    ("waves", "each Flame Wave: cut or not, by whom, whom it hit; Scorches landed", show_waves),
    ("places", "how long each tank stood on its place", show_places),
    ("targets", "what the resolver had the bots on", show_targets),
    ("defensives", "tank buttons, disarms, calls to a human tank", show_defensives),
    ("deaths", "what killed the raid and when, by phase", show_deaths),
)

SUMMARY = ("pack", "shouts", "deaths")


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
