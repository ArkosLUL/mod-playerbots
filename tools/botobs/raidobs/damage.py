"""Where a pull's damage dealers lost damage.

Every step between two snapshots is one kind of time: working (standing on a target and hitting it, on a
boss or on adds) or one of LOSSES. A loss is the damage the bot would have dealt in that time at its own
working rate, less what it did deal, so its dots and pets count for it. It is an upper limit: a mechanic
forces part of it. Time riding a vehicle is left out, since a trace credits its damage to nobody.
"""
from __future__ import annotations

import statistics
from collections import defaultdict

from .trace import Trace, roster_guids

EVENTS = frozenset({"snap"})
DEALERS = ("melee", "ranged")
DEAD, STOPPED, UNTARGETED, WALKING, IDLE = LOSSES = ("dead", "raid stopped", "no target", "walking", "idle")
ON_BOSS, ON_ADDS = WORKING = ("on the boss", "on adds")

HEALTH, TARGET, MOVING, CASTING, DEALT = 5, 7, 8, 10, 11
STEP_LIMIT_MS = 2000
IDLE_MS = 3000
STOPPED_SHARE = 0.2
RATE_MIN_MS = 5000
VEHICLE_TAG = 3
CURVE_STEP_MS = 10_000


def steps_of(trace: Trace, stop_ms: int) -> tuple[dict[int, list[tuple]], dict[int, int]]:
    """guid -> (t, ms, damage, target, moving, casting) of every living step of a roster member on foot from the
    pull to stop_ms, read off the row the step starts with; and guid -> ms spent riding."""
    roster = roster_guids(trace)
    last: dict[int, tuple] = {}
    riders: set = set()
    out = defaultdict(list)
    ridden: dict[int, int] = defaultdict(int)
    for snap in trace.of("snap"):
        when = snap["t"]
        if not 0 <= when <= stop_ms:
            continue
        rode, riders = riders, {trace.owners.get(row[0]) for row in snap.get("u", []) if row[0] >> 32 == VEHICLE_TAG}
        for row in snap.get("u", []):
            guid = row[0]
            if guid not in roster or len(row) <= DEALT:
                continue
            before = last.get(guid)
            last[guid] = (when, row)
            if before is None:
                continue
            start, old = before
            if guid in rode:
                ridden[guid] += when - start
            elif old[HEALTH] > 0 and 0 < when - start <= STEP_LIMIT_MS:
                out[guid].append((start, when - start, max(0, row[DEALT] - old[DEALT]), old[TARGET],
                                  bool(old[MOVING]), bool(old[CASTING])))
    return out, ridden


def stopped_seconds(steps: dict[int, list[tuple]]) -> set[int]:
    """The seconds in which under a fifth of the living damage dealers hit anything, a second either side counted."""
    living: dict[int, set] = defaultdict(set)
    hitting: dict[int, set] = defaultdict(set)
    for guid, mine in steps.items():
        for start, _, gained, *_ in mine:
            second = start // 1000
            living[second].add(guid)
            if gained:
                for near in (second - 1, second, second + 1):
                    hitting[near].add(guid)
    return {second for second, alive in living.items() if len(hitting[second] & alive) < STOPPED_SHARE * len(alive)}


def silent_steps(mine: list[tuple]) -> set[int]:
    """Indexes of the steps inside a stretch of IDLE_MS or more without damage, or a cast under way."""
    out: set[int] = set()
    run: list[int] = []
    for index, (_, _, gained, _, _, casting) in enumerate([*mine, (0, 0, 1, 0, False, False)]):
        if not gained and not casting:
            run.append(index)
            continue
        if sum(mine[quiet][1] for quiet in run) >= IDLE_MS:
            out.update(run)
        run = []
    return out


def damage_of(trace: Trace, stop_ms: int) -> dict:
    """`ms` read, the raid's damage `dealt`, and per role of the damage dealers `n`, `time` in ms and `lost`
    damage by kind; {} without a damage dealer's damage."""
    steps, ridden = steps_of(trace, stop_ms)
    dealers = {guid: trace.role(guid) for guid in roster_guids(trace)
               if trace.role(guid) in DEALERS and guid not in trace.humans}
    mine = {guid: steps.get(guid, []) for guid in dealers}
    stopped = stopped_seconds(mine)
    time = {guid: defaultdict(int) for guid in dealers}
    gained = {guid: defaultdict(int) for guid in dealers}
    for guid, rows in mine.items():
        silent = silent_steps(rows)
        for index, (start, ms, damage, target, moving, _) in enumerate(rows):
            kind = (STOPPED if start // 1000 in stopped else UNTARGETED if not target else WALKING if moving
                    else IDLE if index in silent else ON_BOSS if target in trace.bosses else ON_ADDS)
            time[guid][kind] += ms
            gained[guid][kind] += damage
        time[guid][DEAD] = max(0, stop_ms - ridden[guid] - sum(time[guid].values()))

    rates = {}
    for guid in dealers:
        working = sum(time[guid][kind] for kind in WORKING)
        if working >= RATE_MIN_MS:
            rates[guid] = sum(gained[guid][kind] for kind in WORKING) / working
    if not any(rates.values()):
        return {}
    roles = {}
    for role in DEALERS:
        ours = [guid for guid in dealers if dealers[guid] == role]
        known = [rates[guid] for guid in ours if guid in rates]
        usual = statistics.median(known) if known else 0.0
        roles[role] = {
            "n": len(ours),
            "time": {kind: sum(time[guid][kind] for guid in ours) for kind in (*WORKING, *LOSSES)},
            "lost": {kind: round(sum(max(0.0, time[guid][kind] * rates.get(guid, usual) - gained[guid][kind])
                                     for guid in ours)) for kind in LOSSES},
        }
    on_foot = stop_ms - max(ridden[guid] for guid in dealers)
    return {"ms": on_foot, "dealt": sum(row[2] for rows in steps.values() for row in rows), "roles": roles}


def health_curve(trace: Trace, guids: set[int], stop_ms: int) -> list[float]:
    """The bosses' mean health in %, each at its lowest so far, every CURVE_STEP_MS from the pull to stop_ms."""
    lows = dict.fromkeys(guids, 100.0)
    curve: list[float] = []
    if not lows:
        return curve
    for snap in trace.of("snap"):
        when = snap["t"]
        if not 0 <= when <= stop_ms:
            continue
        while len(curve) * CURVE_STEP_MS <= when:
            curve.append(round(statistics.fmean(lows.values()), 1))
        for row in snap.get("u", []):
            if row[0] in lows and len(row) > HEALTH:
                lows[row[0]] = min(lows[row[0]], float(row[HEALTH]))
    return curve
