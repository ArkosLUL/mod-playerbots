#!/usr/bin/env python3
"""Read a Malygos pull from a RaidObs trace: Arcane Breath, who held him, Power Spark pools, the speed
kill, the guide.

    malygos.py <file>            every section
    malygos.py <file> --summary  the banner, each breath that reached past the main tank, his aggro
    malygos.py <file> --guide    one line per settled phase-one tactic, pass or FAIL against its rule
    malygos.py --ahead --window <file>...  phase one's breaths on the tank over window reports or traces

What the generic views miss here:

- **A breath is a death sentence for the stack, five seconds late.** Arcane Breath (60072 at 25,
  56272 at 10) is a 60 degree, 40 yd cone on his victim that leaves a 5 s aura; when it runs out the
  carrier explodes (61079 / 56279) on every ally within 10 yd. The deaths land on the explosion, so
  `--breath` reads them back to the cast, its victim and its carriers, summons such as Treants included.
- **His victim is the cone's direction.** `--aggro` lists each phase-one stretch someone other than
  the main tank held him, and whether that holder made it to the flank spot.
- **A spark corpse is a +50% damage pool.** 55852 on the corpse pulses 55849 within 8 yd for 60 s;
  `--sparks` says where each corpse came to rest and how many damage dealers it buffed.
- **The speed kill is another phase one.** With `cfg.hardmode["malygos-speed-kill"]` on, `--speed`
  follows each spark, by the side of the main tank it came from, through its grips (how clear of him each
  flew) and Banishes and names the release, the burn and his health when the adds come. It also names the
  held sparks spent to free a warlock (`swap`) and the ground sparks lost while a Banish was renewed ahead
  of a Vortex, with and without a new Chains of Ice, the grips a pet's stun hit in flight, his health and
  place at the second Vortex, and when each spark held away from the pool spot at its landing was gripped, in
  seconds after he landed; `--guide` adds its rules and reads the flank from its own places. After the burn the ranged fight the adds from the pools: `--speed` ends with when the last
  Nexus Lord and the last add died, the ranged's time in three pools or more, who died meanwhile, and how
  long he lived in phase three. A pull that fell back to the normal phase one says why and is read by the
  normal rules.
- **Treants, Army of the Dead and Shadowfiend wait for the Nexus Lords.** One that stands in his breath
  blows up on the raid, so `--guide` fails any cast before the Lords are there.
- Phase one runs from his first lost health point to 50%. Samples above Z 270 are the Vortex.
"""
from __future__ import annotations

import bisect
import collections
import math
import pathlib
import re
import statistics
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from raidobs.cli import run_sections  # noqa: E402
from raidobs.geometry import Unknown, frames, guids_of_entry, radius, track  # noqa: E402
from raidobs.healing import Judge, judged_row, judged_window, show_judged  # noqa: E402
from raidobs.hits import health_left, left_text  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, is_player, notes  # noqa: E402

ENCOUNTER = "malygos"
BRAKE_KEY = "malygos.brake"
SPOT_KEY = "malygos.spot"
SPEED_PREFIX = "malygos.sk."
SPEED_KEYS = tuple(SPEED_PREFIX + key for key in (
    "step", "hold", "free", "grip", "miss", "kill", "leak", "lost", "release", "spent", "cd", "burn", "half", "adds",
    "out", "back", "told", "pets"))
PROBE_KEYS = (BRAKE_KEY, SPOT_KEY) + SPEED_KEYS
SPEED_SETTING = "malygos-speed-kill"

NPC_MALYGOS = 28859
NPC_POWER_SPARK = 30084
NPC_NEXUS_LORD = 30245
NPC_SCION = 30249

BREATH = (60072, 56272)
EXPLOSION = (61079, 56279)
POOL_PULSE = 55849
TRICKS = 57934
MISDIRECTION = 34477
DEATH_GRIP = 49576
CHAINS_OF_ICE = 45524
PET_STUNS = {30151, 30153, 30194, 30195, 30197, 30198, 47995, 47996, 47481, 52825, 53148, 61685}
GRIP_STUN_MS = 800
LUST = (2825, 32182)
SUMMONS = {33831: "Treants", 42650: "Army of the Dead", 34433: "Shadowfiend"}
HUNTER = 3
DEATH_KNIGHT = 6

CENTRE = (754.395, 1301.27)
LANDING_ANGLES = (-2.3729, 0.8117, 2.3467, -0.7783)
VORTEX_Z = 270.0
P2_HEALTH = 50.5
BREATH_HALF_ANGLE = math.radians(30)
BREATH_RANGE = 40.0
EXPLOSION_RADIUS = 10.0
POOL_RADIUS = 8.0
MELEE_REACH = 22.8
FLANK_NEAR = 6.0
FLANK_SHARE = 0.85
FLANK_REACH_MS = 5000
AGGRO_MIN_MS = 2000
POOL_SHARE = 0.75
POOL_WINDOW_MS = 12000
POOL_REST_MS = 10000
REST_EPS = 0.5
REFRESH_MS = 600
REFRESH_SHARE = 0.9
RENEW_MS = 6000
RENEW_LOST = 4.0
CHAINS_LEAD_MS = 300
LUST_MS = 3000
FULL_WARLOCKS = 3
FULL_POOLS = 4
NEVER_RAN_MS = 2000
ADDS_POOLS_MS = (2000, 28000)
ADDS_POOLS = 3
ADDS_OPEN_MS = 50000
P3_LANDED_Z = 262.0
P3_START_MS = 6000
SPARK_BUFF = 12.0
TANK_SETTLED_MS = 8000


def constant(name: str, fallback: float) -> float:
    try:
        return radius(name)
    except Unknown:
        return fallback


STACK_OFFSET = constant("MALYGOS_STACK_OFFSET", 12.0)
FLANK_LATERAL = constant("MALYGOS_FLANK_LATERAL", 24.0)
POOL_SHIFT = constant("POWER_SPARK_POOL_SHIFT", 5.0)
POOL_STACK_REACH = constant("POWER_SPARK_POOL_STACK_REACH", 25.0)
POOL_CLEARANCE = constant("POWER_SPARK_POOL_CLEARANCE", 15.0)
MAINTANK_OFFSET = constant("MALYGOS_MAINTANK_OFFSET", 46.0)
SPEED_TANK = constant("SPEED_KILL_TANK_OFFSET", 23.0)
SPEED_POOL = constant("SPEED_KILL_POOL_OFFSET", -20.0)
SPEED_FLANK = constant("SPEED_KILL_FLANK_LATERAL", -25.0)
SPEED_STOP = constant("SPEED_KILL_STOP_HEALTH_PCT", 55.0)
SPEED_ANY_POOLS_MS = 5 * 60 * 1000


def dist(a, b) -> float:
    return math.hypot(a[0] - b[0], a[1] - b[1])


def wrap(angle: float) -> float:
    return (angle + math.pi) % (2 * math.pi) - math.pi


def mine(trace: Trace) -> bool:
    return (trace.header.get("boss") == ENCOUNTER or bool(guids_of_entry(trace, NPC_MALYGOS))) and \
        trace.header.get("map") in (None, 616)


def boss_of(trace: Trace) -> int | None:
    guids = sorted(guids_of_entry(trace, NPC_MALYGOS))
    return guids[0] if guids else None


def cached(trace: Trace, key: str, build):
    store = trace.__dict__.setdefault("_malygos", {})
    if key not in store:
        store[key] = build()
    return store[key]


def boss_track(trace: Trace) -> list[tuple]:
    def build():
        boss = boss_of(trace)
        if boss is None:
            return []
        return track(trace, {boss}, ("t", "x", "y", "z", "o", "target", "hp")).get(boss, [])
    return cached(trace, "boss", build)


def boss_at(trace: Trace, when: int):
    rows = boss_track(trace)
    stamps = cached(trace, "boss_t", lambda: [row[0] for row in rows])
    index = bisect.bisect_right(stamps, when)
    return rows[index - 1] if index else None


def speed_kill_on(trace: Trace) -> bool:
    toggles = (trace.header.get("cfg") or {}).get("hardmode") or {}
    return mine(trace) and bool(toggles.get(SPEED_SETTING))


def speed_notes(trace: Trace, key: str) -> list[dict]:
    def build():
        out = []
        for rec in notes(trace, SPEED_PREFIX + key):
            text = str(rec.get("txt"))
            row = {"t": rec["t"], "g": rec.get("g"), "txt": text}
            row.update(re.findall(r"(\w+)=(.*?)(?= \w+=|$)", text))
            out.append(row)
        return out
    return cached(trace, f"sk_{key}", build)


def speed_kill_ran(trace: Trace) -> bool:
    return speed_kill_on(trace) and bool(speed_notes(trace, "step")) and not speed_notes(trace, "back")


def phase_one(trace: Trace) -> tuple[int, int] | None:
    def build():
        rows = boss_track(trace)
        start = next((row[0] for row in rows if row[0] >= 0 and row[6] < 100.0), None)
        if start is None:
            return None
        adds = guids_of_entry(trace, NPC_NEXUS_LORD) | guids_of_entry(trace, NPC_SCION)
        end = next((row[0] for row in rows if row[0] > start and row[6] <= P2_HEALTH), None)
        for snap in frames(trace):
            if end is not None and snap["t"] >= end:
                break
            if snap["t"] > start and any(row[0] in adds for row in snap.get("u", [])):
                end = snap["t"]
                break
        if end is None:
            ends = trace.of("end")
            end = ends[-1]["t"] if ends else (rows[-1][0] if rows else start)
        return start, end
    return cached(trace, "p1", build)


def in_p1(trace: Trace, when: int) -> bool:
    window = phase_one(trace)
    return bool(window) and window[0] <= when < window[1]


def players(trace: Trace) -> set[int]:
    return {guid for guid in trace.roles if is_player(guid)}


def main_tank(trace: Trace) -> int | None:
    def build():
        window = phase_one(trace)
        tanks = [guid for guid in players(trace) if trace.role(guid) == "tank"]
        if not tanks:
            return None
        held = collections.Counter(row[5] for row in boss_track(trace)
                                   if window and window[0] <= row[0] < window[1])
        return max(sorted(tanks), key=lambda guid: held.get(guid, 0))
    return cached(trace, "mt", build)


def is_stacker(trace: Trace, guid: int) -> bool:
    role = trace.role(guid)
    return role in ("melee", "heal") or (role == "ranged" and trace.classes.get(guid) != HUNTER)


def positions(trace: Trace) -> list[tuple[int, dict]]:
    def build():
        roster = players(trace)
        out = []
        for snap in frames(trace):
            rows = {row[0]: (row[1], row[2], row[3], row[5]) for row in snap.get("u", [])
                    if len(row) > 5 and row[0] in roster}
            out.append((snap["t"], rows))
        return out
    return cached(trace, "pos", build)


def frame_at(trace: Trace, when: int) -> dict:
    rows = positions(trace)
    stamps = cached(trace, "pos_t", lambda: [row[0] for row in rows])
    index = bisect.bisect_right(stamps, when)
    return rows[index - 1][1] if index else {}


def stack_centre(trace: Trace, when: int):
    spots = [(x, y) for guid, (x, y, z, hp) in frame_at(trace, when).items()
             if hp > 0 and z < VORTEX_Z and is_stacker(trace, guid)]
    if not spots:
        return None
    return statistics.median(x for x, _ in spots), statistics.median(y for _, y in spots)


def speed_bearing(trace: Trace) -> float | None:
    def build():
        window = phase_one(trace)
        tank = main_tank(trace)
        if not window or tank is None:
            return None
        spots = [rows[tank] for t, rows in positions(trace) if window[0] + TANK_SETTLED_MS <= t < window[1]
                 and tank in rows and rows[tank][2] < VORTEX_Z and rows[tank][3] > 0]
        if not spots:
            return None
        bearing = math.atan2(statistics.median(spot[1] for spot in spots) - CENTRE[1],
                             statistics.median(spot[0] for spot in spots) - CENTRE[0])
        return min((angle + math.pi * 1.25 for angle in LANDING_ANGLES), key=lambda side: abs(wrap(bearing - side)))
    return cached(trace, "speed_bearing", build)


def layout(trace: Trace):
    def build():
        window = phase_one(trace)
        row = boss_at(trace, window[0]) if window else None
        if not row:
            return None
        bearing = math.atan2(row[2] - CENTRE[1], row[1] - CENTRE[0])
        angle = min(LANDING_ANGLES, key=lambda candidate: abs(wrap(bearing - candidate)))
        ux, uy = math.cos(angle), math.sin(angle)

        def spot(offset: float, lateral: float = 0.0):
            return CENTRE[0] + ux * offset - uy * lateral, CENTRE[1] + uy * offset + ux * lateral
        if speed_kill_ran(trace):
            bearing = speed_bearing(trace)
            if bearing is None:
                return None
            ux, uy = math.cos(bearing), math.sin(bearing)
            return {"tank": spot(SPEED_TANK), "stack": spot(SPEED_POOL), "flank": spot(0.0, SPEED_FLANK)}
        return {"tank": spot(MAINTANK_OFFSET), "stack": spot(STACK_OFFSET), "flank": spot(STACK_OFFSET, FLANK_LATERAL)}
    return cached(trace, "layout", build)


def who(trace: Trace, guid: int) -> str:
    return f"{trace.name(guid)} ({trace.role(guid)})"


def roles_of(trace: Trace, guids) -> str:
    counts = collections.Counter(trace.role(guid) for guid in guids)
    return ", ".join(f"{role} {n}" for role, n in counts.most_common())


def breaths(trace: Trace) -> list[dict]:
    def build():
        boss = boss_of(trace)
        mt = main_tank(trace)
        auras = [rec for rec in trace.of("aura") if rec.get("sp") in BREATH and not rec.get("r")]
        blasts = [rec for rec in trace.of("cast") if rec.get("sp") in EXPLOSION]
        hits = [rec for rec in trace.of("dmg") if rec.get("sp") in EXPLOSION and is_player(rec.get("d"))]
        dead = collections.Counter()
        for death in combat_deaths(trace):
            spells = [row[2] for row in death.get("rewind") or [] if len(row) >= 4]
            if spells and spells[-1] in EXPLOSION:
                dead[death["t"]] += 1
        out = []
        for cast in trace.of("cast"):
            if cast.get("s") != boss or cast.get("sp") not in BREATH:
                continue
            t = cast["t"]
            row = boss_at(trace, t + 1000)
            victim = row[5] if row else 0
            carriers = sorted({rec["d"] for rec in auras if t <= rec["t"] <= t + 2000})
            booms = [rec for rec in blasts if rec.get("s") in carriers and t + 3000 <= rec["t"] <= t + 8000]
            boom_t = min((rec["t"] for rec in booms), default=t + 6000)
            pets = sorted({rec["s"] for rec in blasts
                           if not is_player(rec.get("s")) and t + 3000 <= rec["t"] <= t + 8000})
            centre = stack_centre(trace, boom_t)
            out_of_stack = []
            for carrier in carriers:
                if carrier == mt or not is_player(carrier):
                    continue
                spot = frame_at(trace, boom_t).get(carrier)
                if spot and centre:
                    out_of_stack.append((carrier, dist(spot, centre)))
            bystanders = sorted({rec["d"] for rec in hits if t + 3000 <= rec["t"] <= t + 8000
                                 and rec["d"] not in carriers and trace.role(rec["d"]) != "tank"})
            died = sum(n for when, n in dead.items() if t + 3000 <= when <= t + 9000)
            out.append({"t": t, "victim": victim, "carriers": carriers, "pets": pets, "bystanders": bystanders,
                        "spread": out_of_stack, "died": died, "p1": in_p1(trace, t)})
        return out
    return cached(trace, "breaths", build)


def show_breath(trace: Trace) -> None:
    print("ARCANE BREATH  each cast past the main tank: victim, carriers, where they blew up, who it caught")
    if not mine(trace):
        return
    mt = main_tank(trace)
    rows = breaths(trace)
    clean = [row for row in rows if set(row["carriers"]) <= {mt} and not row["bystanders"] and not row["pets"]]
    print(f"  {len(rows)} breath(s), {len(clean)} on the main tank alone")
    for row in rows:
        if row in clean:
            continue
        victim = who(trace, row["victim"]) if row["victim"] else "nobody"
        mark = "" if row["victim"] == mt else ", NOT the main tank"
        others = [guid for guid in row["carriers"] if guid != mt]
        print(f"  {clock(row['t'])} on {victim}{mark}: {len(row['carriers'])} carrier(s)"
              + (f" ({roles_of(trace, others)} past the tank)" if others else ""))
        if row["spread"]:
            near = [f"{trace.name(guid)} {gap:.0f}" for guid, gap in sorted(row["spread"], key=lambda item: item[1])]
            print(f"    yd from the stack at the blast: {', '.join(near[:6])}{' ...' if len(near) > 6 else ''}")
        if row["pets"]:
            print(f"    summons blew up: {', '.join(trace.name(guid) for guid in row['pets'])}")
        if row["bystanders"] or row["died"]:
            print(f"    blast caught {len(row['bystanders'])} bystander(s), {row['died']} died to it")


def aggro_runs(trace: Trace) -> list[dict]:
    def build():
        window = phase_one(trace)
        mt = main_tank(trace)
        flank = (layout(trace) or {}).get("flank")
        if not window:
            return []
        runs: list[dict] = []
        current = None
        for row in boss_track(trace):
            if not window[0] <= row[0] < window[1]:
                continue
            victim = row[5]
            if victim and victim != mt and is_player(victim):
                if current and current["guid"] == victim and row[0] - current["end"] < 1500:
                    current["end"] = row[0]
                else:
                    current = {"guid": victim, "start": row[0], "end": row[0]}
                    runs.append(current)
            else:
                current = None
        tricks = [rec for rec in trace.of("cast") if rec.get("sp") == TRICKS]
        redirects = [rec for rec in trace.of("cast") if rec.get("sp") == MISDIRECTION]
        for run in runs:
            guid, start = run["guid"], run["start"]
            run["tricks"] = sum(1 for rec in tricks if rec.get("tgt") == guid and start - 30000 <= rec["t"] <= start)
            run["md"] = sum(1 for rec in redirects if rec.get("tgt") == guid and start - 30000 <= rec["t"] <= start)
            run["reached"] = None
            if flank:
                for t, rows in positions(trace):
                    if t < start - 250 or t > max(run["end"], start + FLANK_REACH_MS):
                        continue
                    spot = rows.get(guid)
                    if spot and dist(spot, flank) <= FLANK_NEAR:
                        run["reached"] = t - start
                        break
        return runs
    return cached(trace, "aggro", build)


def show_aggro(trace: Trace) -> None:
    print("AGGRO  phase-one stretches someone other than the main tank held him, and the walk to the flank")
    if not mine(trace):
        return
    window = phase_one(trace)
    if not window:
        print("  he never lost health: no phase one")
        return
    mt = main_tank(trace)
    print(f"  phase one {clock(window[0])}-{clock(window[1])}, main tank {trace.name(mt) if mt else '?'}")
    runs = aggro_runs(trace)
    if not runs:
        print("  nobody else held him")
    for run in runs:
        took = run["end"] - run["start"]
        reached = "never reached the flank" if run["reached"] is None else f"at the flank +{run['reached'] / 1000:.1f} s"
        why = ", ".join(part for part in (f"Tricks x{run['tricks']}" if run["tricks"] else "",
                                          f"Misdirection x{run['md']}" if run["md"] else "") if part)
        print(f"  {clock(run['start'])} {who(trace, run['guid'])} {took / 1000:.1f} s, {reached}"
              + (f", {why} on him in the 30 s before" if why else ""))


def spark_rests(trace: Trace) -> list[dict]:
    def build():
        sparks = guids_of_entry(trace, NPC_POWER_SPARK)
        tracks = track(trace, sparks, ("t", "x", "y"))
        grips = {}
        for rec in trace.of("cast"):
            if rec.get("sp") == DEATH_GRIP and rec.get("tgt") in sparks:
                grips.setdefault(rec["tgt"], (rec["t"], rec["s"]))
        pulses = collections.defaultdict(dict)
        for rec in trace.of("aura"):
            if rec.get("sp") == POOL_PULSE and not rec.get("r") and is_player(rec.get("d")):
                pulses[rec.get("s")].setdefault(rec["d"], rec["t"])
        out = []
        for guid, samples in sorted(tracks.items()):
            if len(samples) < 3:
                continue
            last = samples[-1]
            rest = samples[-1][0]
            for t, x, y in reversed(samples):
                if math.hypot(x - last[1], y - last[2]) > REST_EPS:
                    break
                rest = t
            if last[0] - rest < POOL_REST_MS or not in_p1(trace, rest):
                continue
            out.append({"guid": guid, "spawn": samples[0][0], "rest": rest, "spot": (last[1], last[2]),
                        "grip": grips.get(guid), "buffed": pulses.get(guid, {})})
        return out
    return cached(trace, "sparks", build)


def pool_eligible(trace: Trace, pool: dict) -> tuple[set[int], set[int]]:
    rest = pool["rest"]
    grippers = {rec["s"] for rec in trace.of("cast")
                if rec.get("sp") == DEATH_GRIP and rest - 10000 <= rec["t"] <= rest + POOL_WINDOW_MS}
    rows = frame_at(trace, rest + 1000)
    casters, melee = set(), set()
    for guid, (x, y, z, hp) in rows.items():
        if hp <= 0 or guid in grippers:
            continue
        role = trace.role(guid)
        if role == "ranged" and trace.classes.get(guid) != HUNTER:
            casters.add(guid)
        elif role == "melee":
            melee.add(guid)
    return casters, melee


def pool_applies(trace: Trace, pool: dict) -> tuple[bool, bool, str]:
    plan = layout(trace)
    row = boss_at(trace, pool["rest"])
    centre = stack_centre(trace, pool["rest"])
    mt = main_tank(trace)
    tank = frame_at(trace, pool["rest"]).get(mt) if mt else None
    if not plan or not row or not centre:
        return False, False, "no layout"
    spot = pool["spot"]
    boss = (row[1], row[2])
    tank_spot = (tank[0], tank[1]) if tank else plan["tank"]
    if dist(spot, centre) > POOL_STACK_REACH + 2.0:
        return False, False, f"{dist(spot, centre):.0f} yd off the stack"
    if dist(spot, tank_spot) < POOL_CLEARANCE or dist(spot, plan["flank"]) < POOL_CLEARANCE:
        return False, False, "by the tank or the flank"
    to_boss = dist(spot, boss)
    off = abs(wrap(math.atan2(spot[1] - boss[1], spot[0] - boss[0]) -
                   math.atan2(tank_spot[1] - boss[1], tank_spot[0] - boss[0])))
    if to_boss <= BREATH_RANGE and off <= BREATH_HALF_ANGLE + math.radians(10):
        return False, False, "in the breath cone"
    return True, to_boss <= MELEE_REACH + POOL_SHIFT - 2.5, ""


def show_sparks(trace: Trace) -> None:
    print("SPARKS  each phase-one corpse: rest spot, grip, the damage dealers its pool buffed")
    if not mine(trace):
        return
    rests = spark_rests(trace)
    if not rests:
        print("  no spark came to rest in phase one")
    for pool in rests:
        row = boss_at(trace, pool["rest"])
        centre = stack_centre(trace, pool["rest"])
        grip = f"gripped by {trace.name(pool['grip'][1])}" if pool["grip"] else "killed walking"
        to_boss = f"{dist(pool['spot'], (row[1], row[2])):.0f}" if row else "?"
        to_stack = f"{dist(pool['spot'], centre):.0f}" if centre else "?"
        casters, melee = pool_eligible(trace, pool)
        buffed = set(pool["buffed"])
        applies, melee_too, why = pool_applies(trace, pool)
        print(f"  {clock(pool['rest'])} {grip}, {to_boss} yd from him, {to_stack} from the stack: casters "
              f"{len(buffed & casters)}/{len(casters)}, melee {len(buffed & melee)}/{len(melee)} buffed"
              + ("" if applies else f" (no shift owed: {why})")
              + ("" if not applies or melee_too else " (casters only)"))


def brake_spans(trace: Trace) -> dict[int, list[int]]:
    spans: dict[int, list[int]] = collections.defaultdict(lambda: [0, 0])
    opened: dict[int, int] = {}
    end = (trace.of("end") or [{"t": 0}])[-1]["t"]
    for rec in notes(trace, BRAKE_KEY):
        guid = rec.get("g")
        if str(rec.get("txt")) == "1":
            opened.setdefault(guid, rec["t"])
            spans[guid][0] += 1
        elif guid in opened:
            spans[guid][1] += rec["t"] - opened.pop(guid)
    for guid, start in opened.items():
        spans[guid][1] += max(0, end - start)
    return spans


def show_brake(trace: Trace) -> None:
    print("BRAKE  damage dealers held at 90% of the main tank's threat (malygos.brake), and the spot jobs")
    if not mine(trace):
        return
    spans = brake_spans(trace)
    if not spans:
        print("  no brake latched" + ("" if notes(trace, SPOT_KEY) else " (no malygos probes in this trace)"))
    for guid, (count, held) in sorted(spans.items(), key=lambda item: -item[1][1]):
        print(f"  {who(trace, guid)} {count} latch(es), {held / 1000:.1f} s held")
    jobs = collections.Counter(str(rec.get("txt")) for rec in notes(trace, SPOT_KEY))
    if jobs:
        print("  spot jobs taken: " + ", ".join(f"{job} x{n}" for job, n in jobs.most_common()))


def show_tricks(trace: Trace) -> None:
    print("TRICKS  each Tricks of the Trade before phase two, by target")
    if not mine(trace):
        return
    mt = main_tank(trace)
    window = phase_one(trace)
    casts = [rec for rec in trace.of("cast") if rec.get("sp") == TRICKS and (not window or rec["t"] < window[1])]
    if not casts:
        print("  none")
    for rec in casts:
        target = rec.get("tgt")
        mark = "main tank" if target == mt else "NOT the main tank"
        print(f"  {clock(rec['t'])} {trace.name(rec.get('s'))} -> {who(trace, target)} ({mark})")


def spark_story(trace: Trace) -> list[dict]:
    def build():
        sparks: dict[str, dict] = {}
        for key in ("grip", "hold", "free", "miss", "kill", "leak", "lost"):
            for row in speed_notes(trace, key):
                sparks.setdefault(row.get("spark", "?"), {"events": []})["events"].append((row["t"], key, row))
        for spark in sparks.values():
            order = {"free": 0, "grip": 1, "miss": 2, "hold": 3}
            spark["events"].sort(key=lambda event: (event[0], order.get(event[1], 4)))
        return sorted(sparks.values(), key=lambda spark: spark["events"][0][0])
    return cached(trace, "story", build)


def spark_track(trace: Trace, row: dict) -> list[tuple]:
    tracks = cached(trace, "spark_tracks", lambda: track(trace, guids_of_entry(trace, NPC_POWER_SPARK), ("t", "x", "y")))
    return tracks.get(int(row["spark"]), []) if str(row.get("spark", "")).isdigit() else []


def spark_side(trace: Trace, spark: dict) -> str | None:
    rows = spark_track(trace, spark["events"][0][2])
    bearing = speed_bearing(trace)
    if not rows or bearing is None:
        return None
    came = math.atan2(rows[0][2] - CENTRE[1], rows[0][1] - CENTRE[0])
    return "tank" if abs(wrap(came - bearing)) < math.pi / 2 else "pool"


def grip_flight(trace: Trace, event: tuple) -> tuple[float, float] | None:
    when, _, row = event
    rows = [spot for spot in spark_track(trace, row) if spot[0] <= when]
    boss, knight = boss_at(trace, when), frame_at(trace, when).get(row["g"])
    if not rows or not boss or not knight:
        return None
    start, him = rows[-1][1:3], boss[1:3]
    dx, dy = knight[0] - start[0], knight[1] - start[1]
    length = dx * dx + dy * dy
    part = ((him[0] - start[0]) * dx + (him[1] - start[1]) * dy) / length if length else 0.0
    part = max(0.0, min(1.0, part))
    return dist((start[0] + dx * part, start[1] + dy * part), him), dist(start, him)


def spark_event(trace: Trace, event: tuple) -> str:
    when, key, row = event
    where = f"{row.get('dist', '?')} yd"
    if key == "grip":
        flight = grip_flight(trace, event)
        text = f"gripped by {trace.name(row['g'])} from {row.get('from', '?')} yd" \
            + (" to the side place" if row.get("to") == "side" else "") \
            + (f", {flight[0]:.0f} yd clear of him" if flight else "")
    elif key == "hold":
        late = f", {row['late']} ms after the last" if "late" in row else ""
        text = f"banished by {trace.name(row['g'])} at {where} ({row.get('at', '?')}{late})"
    elif key == "free":
        text = f"free at {where} ({row.get('why', '?')}, {row.get('left', '?')} ms left)"
    elif key == "miss":
        text = "grip missed"
    elif key == "kill":
        text = f"killed {row.get('pool', '?')} yd from the pool spot"
    elif key == "leak":
        text = f"REACHED HIM at {row.get('hp', '?')}%" + (" after 50%" if row.get("half") == "1" else "")
    else:
        text = f"gone at {where}"
    return f"{clock(when)} {text}"


def renewals(trace: Trace) -> list[dict]:
    """Each Banish renewed ahead of a Vortex with no grip between: yards walked, a new Chains of Ice or none."""
    chains = [rec for rec in trace.of("cast") if rec.get("sp") == CHAINS_OF_ICE]
    rows = []
    for spark in spark_story(trace):
        for (freed, key, row), (held, following, _) in zip(spark["events"], spark["events"][1:]):
            if key != "free" or row.get("why") != "vortex" or following != "hold" or held - freed > RENEW_MS:
                continue
            spots = spark_track(trace, row)
            before = [spot for spot in spots if spot[0] <= freed]
            after = [spot for spot in spots if spot[0] >= held]
            if not before or not after:
                continue
            rows.append({"t": freed, "lost": dist(before[-1][1:3], after[0][1:3]),
                         "chained": any(str(rec.get("tgt")) == row.get("spark")
                                        and freed - CHAINS_LEAD_MS <= rec["t"] <= held for rec in chains)})
    return rows


def grip_stuns(trace: Trace) -> list[dict]:
    """Every Death Grip on a spark: whether it missed, and whether a pet's stun or root hit the spark in flight."""
    stuns = [rec for rec in trace.of("cast") if rec.get("sp") in PET_STUNS]
    rows = []
    for spark in spark_story(trace):
        for when, key, row in spark["events"]:
            if key != "grip":
                continue
            missed = [other for other, kind, _ in spark["events"] if kind == "miss" and when <= other < when + 1000]
            rows.append({"t": when, "missed": bool(missed),
                         "stunned": any(str(rec.get("tgt")) == row.get("spark")
                                        and when <= rec["t"] <= when + GRIP_STUN_MS for rec in stuns)})
    return sorted(rows, key=lambda row: row["t"])


def second_vortex(trace: Trace) -> dict | None:
    """The second Vortex: his health when it starts, his yards from the centre a second before, when it set him down,
    and for each spark then banished away from the pool spot the ms from his first landing to its next grip."""
    steps = [(row["t"], row["txt"].split()[0]) for row in speed_notes(trace, "step")]
    vortexes = [t for t, step in steps if step == "vortex"]
    landed = next((t for t, step in steps if step != "landing"), None)
    if landed is None or len(vortexes) < 2:
        return None
    start = vortexes[1]
    down = next((t for t, step in steps if t > start and step != "vortex"), None)
    at_start, before = boss_at(trace, start), boss_at(trace, start - 1000)
    away = []
    for index, spark in enumerate(spark_story(trace), 1) if down is not None else ():
        past = [event for event in spark["events"] if event[0] <= down]
        if past and past[-1][1] == "hold" and past[-1][2].get("at") == "walk":
            grip = next((when for when, key, _ in spark["events"] if key == "grip" and when > down), None)
            away.append((index, None if grip is None else grip - landed))
    return {"t": start, "hp": at_start[6] if at_start else None,
            "off": dist(before[1:3], CENTRE) if before else None, "down": down, "away": away}


def show_opening(trace: Trace) -> None:
    grips = grip_stuns(trace)
    if grips:
        print(f"  {len(grips)} grip(s), {sum(row['missed'] for row in grips)} missed, "
              f"{sum(row['stunned'] for row in grips)} hit by a pet's stun or root within {GRIP_STUN_MS} ms")
    row = second_vortex(trace)
    if not row or row["hp"] is None or row["off"] is None:
        return
    text = f"  second Vortex {clock(row['t'])} at {row['hp']:.2f}%, he had stood {row['off']:.1f} yd from the centre"
    if row["down"] is not None:
        text += "; held away from the pool spot at its landing: " + (", ".join(
            f"spark {index}, " + ("never gripped" if ms is None else f"gripped {ms / 1000:.1f} s after he landed")
            for index, ms in row["away"]) or "none")
    print(text)


def adds_fight(trace: Trace) -> dict | None:
    """From the moment he turns untouchable (`t`): ms until the last Lord and the last add died, None while one
    lives; the ranged's share of samples in three pools or more; ranged and healer deaths; phase three's start,
    his health there and the ms he then lived."""
    notes_adds = speed_notes(trace, "adds")
    if not notes_adds:
        return None
    begin = notes_adds[0]["t"]
    lords, scions = guids_of_entry(trace, NPC_NEXUS_LORD), guids_of_entry(trace, NPC_SCION)
    pulses = sorted((rec for rec in trace.of("aura") if rec.get("sp") == POOL_PULSE), key=lambda rec: rec["t"])
    ranged = {guid for guid in players(trace) if trace.role(guid) == "ranged"}
    held: dict[int, set] = collections.defaultdict(set)
    seen, stamps, standing, inside, samples = {}, [], 0, 0, 0
    for snap in frames(trace):
        while standing < len(pulses) and pulses[standing]["t"] <= snap["t"]:
            rec = pulses[standing]
            (held[rec["d"]].discard if rec.get("r") else held[rec["d"]].add)(rec.get("s"))
            standing += 1
        since = snap["t"] - begin
        if since < 0:
            continue
        stamps.append(since)
        for unit in snap.get("u", []):
            if unit[5] <= 0:
                continue
            if unit[0] in lords or unit[0] in scions:
                seen[unit[0]] = since
            elif unit[0] in ranged and ADDS_POOLS_MS[0] <= since <= ADDS_POOLS_MS[1]:
                samples += 1
                inside += len(held[unit[0]]) >= ADDS_POOLS

    def last(guids) -> int | None:
        when = max((seen[guid] for guid in guids if guid in seen), default=None)
        return when if when is not None and any(stamp > when for stamp in stamps) else None
    landed = next((row for row in boss_track(trace) if row[0] > begin and row[3] < P3_LANDED_Z), None)
    start = landed[0] + P3_START_MS if landed else None
    ends = trace.of("end")
    killed = ends[-1]["t"] if ends and ends[-1].get("out") == "kill" else None
    at_start = boss_at(trace, start) if start else None
    return {"t": begin, "lord": last(lords), "add": last(lords | scions),
            "pools": inside / samples if samples else None,
            "dead": [death for death in combat_deaths(trace)
                     if begin <= death["t"] < begin + ADDS_OPEN_MS and trace.role(death["g"]) in ("ranged", "heal")],
            "p3": start, "p3_hp": at_start[6] if at_start else None,
            "p3_ms": killed - start if killed is not None and start else None}


def show_adds(trace: Trace) -> None:
    row = adds_fight(trace)
    if not row:
        return

    def after(ms: int | None) -> str:
        return "still up" if ms is None else f"+{ms / 1000:.1f} s"
    share = "n/a" if row["pools"] is None else f"{100 * row['pools']:.0f}%"
    print(f"  adds: last Nexus Lord {after(row['lord'])}, last add {after(row['add'])}; ranged in {ADDS_POOLS}+ pools "
          f"{share} of +{ADDS_POOLS_MS[0] // 1000} to +{ADDS_POOLS_MS[1] // 1000} s; {len(row['dead'])} ranged or "
          f"healer death(s) by +{ADDS_OPEN_MS // 1000} s"
          + (": " + ", ".join(f"{clock(death['t'])} {who(trace, death['g'])}" for death in row["dead"])
             if row["dead"] else ""))
    if row["p3"]:
        print(f"  phase three {clock(row['p3'])} at {row['p3_hp']:.2f}%"
              + (f", killed {row['p3_ms'] / 1000:.1f} s later" if row["p3_ms"] is not None else ""))


def speed_health(row: dict) -> str:
    return f"{clock(row['t'])} at {row.get('hp', '?')}%"


def released_with_any(row: dict) -> bool:
    return int(row.get("after", 0)) >= SPEED_ANY_POOLS_MS


def show_speed(trace: Trace) -> None:
    print("SPEED KILL  its steps, each Power Spark's way to the pool, the release, the burn")
    if not mine(trace):
        return
    if not speed_kill_on(trace):
        print("  setting off")
        return
    for row in speed_notes(trace, "told"):
        print(f"  {clock(row['t'])} told the raid: {row['txt']}")
    for row in speed_notes(trace, "back"):
        print(f"  {speed_health(row)} back to the normal phase one: {row.get('why', '?')}")
    steps = speed_notes(trace, "step")
    if not steps:
        print("  it never ran")
        return
    print("  steps: " + ", ".join(f"{row['txt'].split()[0]} {speed_health(row)}" for row in steps))
    for index, spark in enumerate(spark_story(trace), 1):
        side = spark_side(trace, spark)
        print(f"  spark {index}{f' ({side} side)' if side else ''}: "
              + "; ".join(spark_event(trace, event) for event in spark["events"]))
    swaps = [row["t"] for row in speed_notes(trace, "free") if row.get("why") == "swap"]
    if swaps:
        print(f"  {len(swaps)} held spark(s) spent for a loose one: " + ", ".join(map(clock, swaps)))
    renewed = renewals(trace)
    if renewed:
        lost = [row for row in renewed if row["lost"] >= RENEW_LOST]
        print(f"  {len(renewed)} renewal(s) ahead of a Vortex, {sum(row['chained'] for row in renewed)} with a new "
              f"Chains of Ice, {len(lost)} lost {RENEW_LOST:.0f} yd or more"
              + (": " + ", ".join(f"{clock(row['t'])} {row['lost']:.0f} yd{'' if row['chained'] else ' unchained'}"
                                  for row in lost) if lost else ""))
    show_opening(trace)
    for row in speed_notes(trace, "release"):
        print(f"  release {speed_health(row)}: {row.get('held')} banished on the spot, {row.get('away')} elsewhere, "
              f"{row.get('loose')} loose, {row.get('kept', 0)} left banished, {row.get('pools')} pool(s) up, "
              f"{row.get('warlocks')} warlocks, next Vortex in {row.get('vortex')} ms"
              + (", with any pools after five minutes" if released_with_any(row) else ""))
    for row in speed_notes(trace, "spent"):
        print(f"    {trace.name(row['g'])}: {row.get('cd', '?')} not ready for another {row.get('left', '?')} ms")
    for row in speed_notes(trace, "burn"):
        print(f"  burn {speed_health(row)}: {row.get('pools')} pool(s), {row.get('after')} ms after the release")
    for row in speed_notes(trace, "half"):
        print(f"  50% {speed_health(row)}: {row.get('pools')} pool(s)"
              + ("" if row.get("burning") == "1" else ", BEFORE the burn"))
    for row in speed_notes(trace, "adds"):
        print(f"  untouchable {speed_health(row)}, {row.get('health')} health, {row.get('pools')} pool(s) left")
    show_adds(trace)
    used = collections.Counter(row["txt"] for row in speed_notes(trace, "cd"))
    if used:
        print("  burn cooldowns: " + ", ".join(f"{name} x{n}" for name, n in used.most_common()))


def show_deaths(trace: Trace) -> None:
    print("DEATHS BY MECHANIC")
    if not mine(trace):
        return
    counts = collections.Counter()
    for death in combat_deaths(trace):
        rewind = [row for row in death.get("rewind") or [] if len(row) >= 4]
        counts[trace.spell(rewind[-1][2]) if rewind else "unknown"] += 1
    if not counts:
        print("  none")
    for name, n in counts.most_common():
        print(f"  {n:3d}  {name}")


def guide_pool(trace: Trace) -> tuple[str, str]:
    if speed_kill_ran(trace):
        return "n/a", "the speed kill stacks on its own pool spot"
    applying = []
    for pool in spark_rests(trace):
        applies, melee_too, _ = pool_applies(trace, pool)
        if not applies:
            continue
        casters, melee = pool_eligible(trace, pool)
        window = pool["rest"] + POOL_WINDOW_MS
        buffed = {guid for guid, when in pool["buffed"].items() if when <= window}
        owed = [(len(buffed & casters), len(casters))]
        if melee_too:
            owed.append((len(buffed & melee), len(melee)))
        applying.append((pool, owed))
    if not applying:
        return "n/a", "no corpse the decision shifts anyone into"
    short = [pool for pool, owed in applying if any(total and got < POOL_SHARE * total for got, total in owed)]
    detail = "; ".join(f"{clock(pool['rest'])} " + "+".join(f"{got}/{total}" for got, total in owed)
                       for pool, owed in applying)
    return ("FAIL" if short else "pass"), f"{len(applying)} pool(s): {detail}"


def guide_flank(trace: Trace) -> tuple[str, str]:
    window = phase_one(trace)
    plan = layout(trace)
    mt = main_tank(trace)
    gripping = {rec.get("g") for rec in notes(trace, SPOT_KEY) if str(rec.get("txt")) in ("grip", "forward")} \
        if speed_kill_ran(trace) else set()
    offtanks = [guid for guid in players(trace) if trace.role(guid) == "tank" and guid != mt and guid not in gripping]
    if not window or not plan or not offtanks:
        return "n/a", "no phase one or no off-tank"
    parts, worst = [], 1.0
    for guid in sorted(offtanks):
        near = total = 0
        gaps = []
        for t, rows in positions(trace):
            if not window[0] + 8000 <= t < window[1]:
                continue
            spot = rows.get(guid)
            if not spot or spot[3] <= 0 or spot[2] >= VORTEX_Z:
                continue
            total += 1
            near += dist(spot, plan["flank"]) <= FLANK_NEAR
            centre = stack_centre(trace, t)
            if centre:
                gaps.append(dist(spot, centre))
        share = near / total if total else 0.0
        worst = min(worst, share)
        stack_gap = f", {statistics.median(gaps):.0f} yd off the stack" if gaps else ""
        parts.append(f"{trace.name(guid)} {100 * share:.0f}% on it{stack_gap}")
    return ("pass" if worst >= FLANK_SHARE else "FAIL"), "; ".join(parts)


def guide_threat(trace: Trace) -> tuple[str, str]:
    runs = [run for run in aggro_runs(trace) if trace.role(run["guid"]) in ("melee", "ranged")]
    held = sum(1 for _ in brake_spans(trace))
    if not runs:
        return "pass", f"no damage dealer held him; {held} bot(s) braked"
    names = ", ".join(f"{trace.name(run['guid'])} {clock(run['start'])}" for run in runs[:4])
    return "FAIL", f"{len(runs)} stretch(es): {names}; {held} bot(s) braked"


def guide_tricks(trace: Trace) -> tuple[str, str]:
    window = phase_one(trace)
    mt = main_tank(trace)
    casts = [rec for rec in trace.of("cast") if rec.get("sp") == TRICKS and (not window or rec["t"] < window[1])]
    if not casts:
        return "n/a", "no Tricks of the Trade before phase two"
    stray = [rec for rec in casts if rec.get("tgt") != mt]
    return ("FAIL" if stray else "pass"), f"{len(casts) - len(stray)} on the main tank, {len(stray)} elsewhere"


def guide_carriers(trace: Trace) -> tuple[str, str]:
    mt = main_tank(trace)
    rows = [row for row in breaths(trace) if row["p1"] and (row["pets"] or any(guid != mt for guid in row["carriers"]))]
    if not rows:
        return "n/a", "no breath reached past the main tank"
    inside = sum(1 for row in rows for _, gap in row["spread"] if gap < EXPLOSION_RADIUS)
    caught = sum(len(row["bystanders"]) for row in rows)
    carriers = sum(len(row["spread"]) for row in rows)
    pets = sum(len(row["pets"]) for row in rows)
    verdict = "pass" if not inside and not caught else "FAIL"
    return verdict, (f"{len(rows)} breath(s), {carriers} carrier(s) and {pets} summon(s): {inside} blew up in the "
                     f"stack, {caught} bystander(s) hit")


def guide_aggro(trace: Trace) -> tuple[str, str]:
    runs = [run for run in aggro_runs(trace) if run["end"] - run["start"] >= AGGRO_MIN_MS]
    if not runs:
        return "n/a", f"nobody but the main tank held him {AGGRO_MIN_MS // 1000} s or more"
    late = [run for run in runs if run["reached"] is None or run["reached"] > FLANK_REACH_MS]
    return ("FAIL" if late else "pass"), (f"{len(runs) - len(late)} of {len(runs)} holder(s) reached the flank "
                                          f"by {FLANK_REACH_MS // 1000} s")


def guide_summons(trace: Trace) -> tuple[str, str]:
    lords = guids_of_entry(trace, NPC_NEXUS_LORD)
    there = next((snap["t"] for snap in frames(trace) if any(row[0] in lords for row in snap.get("u", []))), None)
    casts = [rec for rec in trace.of("cast") if rec.get("sp") in SUMMONS and is_player(rec.get("s"))]
    if not casts:
        return "n/a", "none cast"
    early = [rec for rec in casts if there is None or rec["t"] < there]
    names = ", ".join(f"{trace.name(rec['s'])} {SUMMONS[rec['sp']]} {clock(rec['t'])}" for rec in early[:4])
    return ("FAIL" if early else "pass"), f"{len(early)} of {len(casts)} before the Lords" + (f": {names}" if names else "")


def speed_ran(trace: Trace) -> tuple[str, str]:
    back = speed_notes(trace, "back")
    if back:
        verdict = "n/a" if int(back[0].get("at", 0)) < NEVER_RAN_MS else "FAIL"
        return verdict, f"back to the normal phase one {speed_health(back[0])}: {back[0].get('why', '?')}"
    return ("pass", "ran") if speed_notes(trace, "step") else ("n/a", "it never started")


def speed_leaks(trace: Trace) -> tuple[str, str]:
    leaks = [row for row in speed_notes(trace, "leak") if row.get("half") != "1"]
    story = spark_story(trace)
    held = sum(1 for spark in story if any(key == "hold" for _, key, _ in spark["events"]))
    detail = f"{len(story)} spark(s), {held} banished, {len(leaks)} reached him"
    lost = collections.Counter(spark_side(trace, spark) for spark in story
                               if any(key == "leak" and row.get("half") != "1" for _, key, row in spark["events"]))
    came = collections.Counter(spark_side(trace, spark) for spark in story)
    if lost:
        detail += " (" + ", ".join(f"{lost[side]} of {came[side]} from the {side or 'unknown'} side"
                                   for side in sorted(lost, key=str)) + ")"
    return ("FAIL" if leaks else "pass"), detail + (": " + ", ".join(clock(row["t"]) for row in leaks) if leaks else "")


def speed_grips(trace: Trace) -> tuple[str, str]:
    flights = [(event[0], flight) for spark in spark_story(trace) for event in spark["events"] if event[1] == "grip"
               for flight in [grip_flight(trace, event)] if flight]
    if not flights:
        return "n/a", "no spark gripped"
    across = [(when, nearest) for when, (nearest, start) in flights if nearest < min(SPARK_BUFF, start - 1.0)]
    detail = f"{len(flights)} grip(s), {len(across)} past him within {SPARK_BUFF:.0f} yd"
    return ("FAIL" if across else "pass"), \
        detail + (": " + ", ".join(f"{clock(when)} at {nearest:.0f} yd" for when, nearest in across[:4]) if across else "")


def speed_refreshes(trace: Trace) -> tuple[str, str]:
    lags, early = [], 0
    for spark in spark_story(trace):
        ended = None
        for _, key, row in spark["events"]:
            if key == "free":
                early += row.get("why") == "early"
                ended = row if row.get("why") == "end" else None
            elif key == "hold" and ended is not None:
                lags.append(int(row.get("late", 0)))
                ended = None
            elif key == "grip":
                ended = None
    if not lags and not early:
        return "n/a", "no Banish ran out before the release"
    good = sum(1 for lag in lags if lag <= REFRESH_MS)
    detail = f"{good}/{len(lags)} in time"
    if lags:
        detail += f", median {statistics.median(lags):.0f} ms, worst {max(lags)}"
    return ("pass" if not early and good >= REFRESH_SHARE * len(lags) else "FAIL"), detail + f"; {early} ended early"


def speed_release(trace: Trace) -> tuple[str, str]:
    release, half = speed_notes(trace, "release"), speed_notes(trace, "half")
    if not release:
        return "FAIL", "never released"
    late = bool(half) and half[0].get("burning") != "1"
    good = float(release[0].get("hp", 100)) <= SPEED_STOP + 0.5 and not late
    detail = f"released {speed_health(release[0])}" + (", 50% before the burn" if late else "")
    return ("pass" if good else "FAIL"), detail


def speed_pools(trace: Trace) -> tuple[str, str]:
    burn, release = speed_notes(trace, "burn"), speed_notes(trace, "release")
    if not burn:
        return "FAIL", "no burn"
    pools = int(burn[0].get("pools", 0))
    warlocks = int(release[0].get("warlocks", FULL_WARLOCKS)) if release else FULL_WARLOCKS
    need = FULL_POOLS if warlocks >= FULL_WARLOCKS else FULL_POOLS - 1
    return ("pass" if pools >= need else "FAIL"), f"{pools} pool(s), {need} wanted with {warlocks} warlocks" \
        + (", released after five minutes" if release and released_with_any(release[0]) else "")


def speed_cooldowns(trace: Trace) -> tuple[str, str]:
    release = speed_notes(trace, "release")
    if not release:
        return "FAIL", "never released"
    spent = speed_notes(trace, "spent")
    start = release[0]["t"]
    lusts = [rec["t"] for rec in trace.of("cast") if rec.get("sp") in LUST and is_player(rec.get("s"))]
    early = [when for when in lusts if when < start]
    on_time = any(start <= when <= start + LUST_MS for when in lusts)
    text = "Bloodlust " + (f"EARLY {clock(early[0])}" if early else "with it" if on_time else
                           f"{clock(lusts[0])}" if lusts else "never")
    names = ", ".join(f"{trace.name(row['g'])} {row.get('cd', '?')}" for row in spent[:4])
    return ("pass" if on_time and not early and not spent else "FAIL"), \
        f"{len(spent)} still recharging" + (f" ({names})" if names else "") + f"; {text}"


def speed_health_left(trace: Trace) -> tuple[str, str]:
    adds = speed_notes(trace, "adds")
    if not adds:
        return "FAIL", "phase two never came"
    return ("pass" if int(adds[0].get("health", 0)) <= 1 else "FAIL"), \
        f"{adds[0].get('hp')}%, {adds[0].get('health')} health"


def speed_line(trace: Trace) -> str:
    ran, detail = speed_ran(trace)
    if ran != "pass":
        return detail
    return "; ".join(measure(trace)[1] for measure in (speed_leaks, speed_release, speed_pools, speed_health_left))


SPEED_GUIDE = (
    ("speed kill ran", "no fall back to the normal phase one once he landed", speed_ran),
    ("sparks kept from him", "none reaches him before 50%", speed_leaks),
    ("grips clear of him", f"no grip pulls a spark within {SPARK_BUFF:.0f} yd of him", speed_grips),
    ("Banish refreshed in time", f"{100 * REFRESH_SHARE:.0f}% within {REFRESH_MS} ms of the last one's end, none "
                                 "ended early", speed_refreshes),
    ("release before 50%", f"released at {SPEED_STOP:.0f}% or less, burning when he passes 50%", speed_release),
    ("pools at the burn", f"{FULL_POOLS}, or {FULL_POOLS - 1} with two warlocks", speed_pools),
    ("cooldowns in the burn", f"none recharging at the release, Bloodlust within {LUST_MS // 1000} s of it",
     speed_cooldowns),
    ("1 health before phase two", "1 health when he turns untouchable", speed_health_left),
)


GUIDE = (
    ("pool shift", f"{100 * POOL_SHARE:.0f}% of casters, and of melee where in reach, buffed within "
                   f"{POOL_WINDOW_MS // 1000} s of each usable corpse", guide_pool),
    ("off-tank on the flank", f"{100 * FLANK_SHARE:.0f}% of phase one within {FLANK_NEAR:.0f} yd of it", guide_flank),
    ("DPS threat cap", "no damage dealer his victim in phase one", guide_threat),
    ("Tricks on the main tank", "every cast before phase two", guide_tricks),
    ("breath carriers out", f"none blows up within {EXPLOSION_RADIUS:.0f} yd of the stack, no bystander hit",
     guide_carriers),
    ("aggro holders to the flank", f"each holder of {AGGRO_MIN_MS // 1000} s or more within {FLANK_NEAR:.0f} yd "
                                   f"of it by {FLANK_REACH_MS // 1000} s", guide_aggro),
    ("summons for the Lords", "no Treants, Army of the Dead or Shadowfiend before a Nexus Lord is there", guide_summons),
)


def guide_rows(trace: Trace) -> list[tuple[str, str, str, str]]:
    rows = [(name, rule, *measure(trace)) for name, rule, measure in GUIDE]
    if not speed_kill_on(trace):
        return rows
    ran = speed_kill_ran(trace)
    for name, rule, measure in SPEED_GUIDE:
        verdict = measure(trace) if ran or measure is speed_ran else ("n/a", "the speed kill did not run through")
        rows.append((name, rule, *verdict))
    return rows


def show_guide(trace: Trace) -> None:
    print("GUIDE  each settled phase-one tactic: pass or FAIL against its rule [in brackets], then the pull")
    if not mine(trace):
        return
    for name, rule, verdict, measured in guide_rows(trace):
        print(f"  {name:<27} {verdict:<4}  [{rule}] {measured}")


def show_banner(trace: Trace) -> None:
    print(f"Malygos  {trace.path.name}")
    if not mine(trace):
        print("  not a Malygos pull, every section below reads empty")
        return
    ends = trace.of("end")
    out = ends[-1].get("out", "?") if ends else "?"
    when = f" at {clock(ends[-1]['t'])}" if ends else ""
    window = phase_one(trace)
    p1 = f", phase one {clock(window[0])}-{clock(window[1])}" if window else ""
    print(f"  outcome {out}{when}, {len(combat_deaths(trace))} death(s){p1}")
    if speed_kill_on(trace):
        print(f"  speed kill on: {speed_line(trace)}")


def breath_blow(trace: Trace, rec: dict) -> bool:
    return rec.get("sp") in BREATH


def breath_burst(trace: Trace, death: dict) -> bool:
    return 2 * sum(rec["a"] for rec in death["hits"] if rec.get("sp") in BREATH + EXPLOSION) >= death["damage"]


def ahead_own(trace: Trace, row: dict) -> dict:
    tanks = {guid for guid in players(trace) if trace.role(guid) == "tank"}
    left = [health_left(trace, rec) for rec in trace.of("dmg")
            if rec.get("sp") in BREATH and rec.get("d") in tanks and 0 <= rec["t"] - row["start"] < row["ms"]]
    return {"breath_left": [health for health in left if health is not None]}


def ahead_own_lines(rows: list[dict]) -> list[str]:
    return [f"health an Arcane Breath left a tank: {left_text([value for row in rows for value in row['breath_left']])}; "
            f"{AHEAD_WAS['left']}"]


AHEAD_WAS = {"bursts": "was none in 30, speed kill none in 30, at 10 none in 30",
             "kills": "was 29 of 30, speed kill 26, at 10 26",
             "under": "was 7%, speed kill 12%, at 10 6%",
             "mana": "was 74% at +60 s, speed kill 76% and 60%, at 10 77% and 69%",
             "lost": "was 0.20 a pull, speed kill 0.53, at 10 none",
             "left": "was lowest tenth 39%, lowest 21%, speed kill 45% and 18%, at 10 63% and 37%"}
AHEAD = Judge(slug="malygos", title="ARCANE BREATH ON THE TANK (nobody heals ahead here)",
              pulls=r"616_\d+_malygos_\d+\.ndjson", blows="his breaths on a tank", span=phase_one, blow=breath_blow,
              burst=breath_burst, marks=(60, 120), was=AHEAD_WAS, own=ahead_own, lines=ahead_own_lines)


def ahead_row(trace: Trace) -> dict | None:
    return judged_row(trace, AHEAD) if mine(trace) else None


def show_ahead(trace: Trace) -> None:
    if mine(trace):
        show_judged(trace, AHEAD)


SECTIONS = (
    ("breath", "each Arcane Breath past the main tank: victim, carriers, blast spread, bystanders", show_breath),
    ("aggro", "phase-one stretches someone else held him, and the walk to the flank", show_aggro),
    ("sparks", "each phase-one spark corpse: rest spot, grip, damage dealers buffed", show_sparks),
    ("brake", "malygos.brake latches and malygos.spot jobs", show_brake),
    ("ahead", "phase one's breaths on the tank as heals ahead would be judged: tank deaths to them, the health one left; "
     "with --window <reports or traces> the same over a set of pulls", show_ahead),
    ("speed", "the speed kill: steps, each spark's grips and Banishes, release, burn, health left, the adds",
     show_speed),
    ("tricks", "Tricks of the Trade before phase two, by target", show_tricks),
    ("deaths", "deaths by mechanic", show_deaths),
    ("guide", "one line per settled phase-one tactic, pass or fail against its rule", show_guide),
)
SUMMARY = ("breath", "aggro")


def main() -> int:
    if "--window" in sys.argv:
        return judged_window(AHEAD, ahead_row, sys.argv[1:])
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
