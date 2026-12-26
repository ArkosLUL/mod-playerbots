#!/usr/bin/env python3
"""Score a Mimiron pull from a RaidObs trace: who walked, what for, and what it cost."""
from __future__ import annotations

import bisect
import collections
import math
import pathlib
import re
import statistics
import sys

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from raidobs.cli import run_sections  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.geometry import anchor, dist2, frames, guids_of_entry, radius, track  # noqa: E402
from raidobs.probes import emitted_keys, silent_keys  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, death_records, notes, roster_guids  # noqa: E402

NPC_LEVIATHAN_MKII = 33432
NPC_VX001 = 33651
NPC_FROST_BOMB = 34149
NPC_AERIAL_COMMAND_UNIT = 33670
NPC_ASSAULT_BOT = 34057
NPC_JUNK_BOT = 33855
NPC_EMERGENCY_FIRE_BOT = 34147
NPC_FLAMES_SPREAD = 34121
NPC_BOMB_BOT = 33836

SPELL_RAPID_BURST = 63382
SPELL_RAPID_BURST_HITS = (64531, 64532, 63387, 64019)
SPELL_HEAT_WAVE = 64533
SPELL_FLAMES = 64566
SPELL_FROST_BOMB = 64623
SPELL_FROST_BOMB_EXPLOSIONS = (64626, 65333)
SPELL_SPINNING_UP = 63414
SPELL_ROCKET_STRIKE = (64402, 65034)
SPELL_WATER_SPRAY = 64619
SPELL_DEAFENING_SIREN = 64616
SPELL_FROST_RESISTANCE_AURA = (19888, 19897, 19898, 27152, 48945)
SPELL_LASER_BARRAGE = 63293
SPELL_MINE_EXPLOSIONS = (63009, 66351)
SPELL_BOMB_BOT_BLAST = 63801
SPELL_PLASMA_BALL_P4 = 65647
SPELL_SHOCK_BLAST = 63631
SPELL_HAND_PULSE = (64348, 64352, 64536, 64537)
SPELL_SELF_REPAIR = 64383
SPELL_DIVINE_SACRIFICE = 64205
SPELL_DIVINE_GUARDIAN = 70940
# Raid cooldowns for --heal's events, off the caster's cast record. Heroism and Bloodlust share one name:
# a raid only ever has one of them, and which one says nothing but the faction.
COOLDOWN_EVENTS = {64205: "guardian", 64843: "hymn", 31821: "mastery", 10060: "PI", 33206: "painsup",
                   32182: "lust", 2825: "lust",
                   **{rank: "tranq" for rank in (740, 8918, 9862, 9863, 26983, 48446, 48447)}}

FORMATION = "mimiron arc spread action"
BOMB_DODGE = "mimiron frost bomb action"
BURST_STEP = "mimiron rapid burst action"
FLAMES_DODGE = "mimiron dodge flames action"
FIREBOT_STEP = "mimiron fire bot action"
FIREBOT_AOE_GUARD = "mimiron fire bot aoe guard"
BOMB_BOT_STEP = "mimiron bomb bot action"
BOMB_TANK_HOLD = "mimiron bomb tank hold action"
BOMB_TANK_TAUNT = "mimiron bomb bot taunt action"
BOMB_TANK_SLOT = "p3bomb"
BEAR_FORMS = (5487, 9634)
TAUNT_SPELLS = {355: "taunt", 6795: "growl", 56222: "dark command", 62124: "hand of reckoning",
                49576: "death grip", 31790: "righteous defense"}
BOMB_TANK_DISTANCE = radius("ULDUAR_MIMIRON_BOMB_TANK_DISTANCE")
SHOCK_ESCAPE = "mimiron shock blast action"
BOMB_BOT_REFUSED = re.compile(r"bombbot(\d+)")
BOMB_BOT_AIM_LEAD_MS = 300
BOMB_BOT_KILL_MS = 300
SIREN_TAUNT_LEAD_MS = 500

# Read from the source so a retune shows up here without a second edit.
BOMB_RADIUS = radius("ULDUAR_MIMIRON_FROST_BOMB_RADIUS")
BOMB_STAND = radius("ULDUAR_MIMIRON_FROST_BOMB_STAND_RADIUS")
BOMB_CLEARANCE = radius("ULDUAR_MIMIRON_FROST_BOMB_CLEARANCE")
BOMB_WIDE_DEG = 90
BOMB_FLEE = re.compile(r"frostbomb(?: fire| far| lean)? (ok|fallback)(?: ([+-]\d+))?")
BOMB_FIRE_SWEEP = "frostbomb fire ok"
BOMB_FAR_SWEEP = "frostbomb far ok"
BOMB_LEAN = "frostbomb lean ok"
P4_BOMB_DEATHS_MS = 20000
SHOCK_REACH = radius("ULDUAR_MIMIRON_SHOCK_BLAST_SAFE_DIST")
SHOCK_LEG_MS = 6000
CLUMP_SCREEN_HALF = math.radians(45.0)
CLUMP_BAND_INNER_DEG = 30.0
CLUMP_BAND_OUTER_DEG = 90.0
SPRAY_FLEE = re.compile(r"spray(?:\+(\d+))? (\w+)")
SPRAY_LENGTH = radius("ULDUAR_MIMIRON_FIREBOT_SPRAY_LENGTH")
SPRAY_HALF_WIDTH = radius("ULDUAR_MIMIRON_FIREBOT_SPRAY_HALF_WIDTH")
SPRAY_REACH = radius("ULDUAR_MIMIRON_FIREBOT_SPRAY_REACH")
# Inside this the beams hit at any bearing.
BARRAGE_BOUNDARY = radius("ULDUAR_MIMIRON_BARRAGE_BOUNDARY")
# How long before a spray hit the victim is checked against the lanes: time enough to step out.
SPRAY_LEAD_MS = 1000
# The Aerial Command Unit rests at z 379.3 hovering and lands on 364.3, so anything above this is in
# the air whatever the Magnetic Core latch says.
ACU_FLOOR_Z = 366.3
# How far back a landing looks for the uses that fed it: 64436 reaches the unit about 4 s after the use,
# and a banked second core goes in within a second of the first.
CORE_LANDING_LOOKBACK_MS = 12000

# ULDUAR_MIMIRON_RAPID_BURST_HALF_ANGLE is an expression the source parser does not read.
BURST_HALF_ANGLE = math.radians(30.0)
BURST_WINDOW_MS = 3400  # the 3 s aura plus the last tick landing
AIM_LOOKAHEAD_MS = 500
# Spinning Up's 4 s channel plus the 10 s barrage, and the stretch after it in which the frozen
# event map unloads Heat Wave, Rocket Strike and Frost Bomb within a few seconds of each other.
SPIN_WINDOW_MS = 14500
SPIN_AFTER_MS = 15000
SPRAY_NOTE_MS = 3000
SPRAY_CAST_LEAD_MS = 500
FLAMES_LOCK_MS = 2000
SPRAY_LOCK_EPISODE_MS = 1500
SPRAY_LOCK_HIT_MS = 2000
DEATH_HIT_MS = 300
WALK_BACK_MS = 2500
WALK_BACK_MOVERS = ("reach melee", "set behind", "mimiron approach target action", "reach spell",
                    "reach party member to heal", "follow")
FLEE_NOTE_LAG_MS = 50
# Unit::GetMeleeRange against VX-001: its combat reach of 8, a player's 1.5, plus 4/3.
MELEE_RANGE = 10.83
FUSE_MS = 10000
BOMB_STORM_MS = FUSE_MS + 6000
# 64623's 2 s cast plus the flight to the node it picked.
LANDING_MS = 6000
# In casting range of VX-001 centre to centre: AiPlayerbot.SpellDistance 28.5, its 8 yd reach, a
# player's 1.5.
VX_REACH = 38.0

PHASE_NAMES = {"1": "P1", "2": "P2", "3": "P3", "4": "P4", "5": "H", "0": "Z"}
ROLES = ("heal", "ranged", "melee", "tank")
BUCKET_MS = 2500
ATTRIBUTE_MS = 6000
LEG_GAP_MS = 8000
FORMATION_CAUSE_MS = 10000
SAMPLE_MS = 250
# A snapshot gap past this is a hole in the trace, and weighs one ordinary sample.
HOLE_MS = 1000
# Fire dodge legs closer together than this are one dodge: the ladder re-issues within a tick or two.
DODGE_GAP_MS = 1500
# A dodge counts as burned when a Flames tick landed on the bot this long before it. Ticks come ~1 s apart.
BURNED_LOOKBACK_MS = 2000
# How near a detour note and its formation leg sit: both are written by the same action pass.
NOTE_MOVE_MS = 300
CAST_CUT_REPEAT_MS = 1000

ROOM_CENTRE = anchor("ULDUAR_MIMIRON_ROOM_CENTER")[:2]
SPREAD_TOLERANCE = radius("ULDUAR_MIMIRON_SPREAD_TOLERANCE")
FLAMES_BURN_RADIUS = radius("ULDUAR_MIMIRON_FLAMES_BURN_RADIUS")
# MimironHandoverStep, as the `mimiron.handover` latch writes it.
HANDOVER_STEPS = {"1": "hold", "2": "late", "3": "walk in", "4": "pocket"}
# Mimiron boards VX-001 this long before phase 2: where the walk in starts when no step was written.
WALK_IN_LEAD_MS = 12750

NPC_FLAMES_INITIAL = 34363
POCKET_STEP = "4"
WALK_IN_STEP = "3"
POCKET_NOTE = re.compile(r"(-?\d+),(-?\d+) (\d+) fire")
POCKET_REACH = 24.0
CENTRE_CLEAR = 20.0
NEXT_PHASE_FIRE_MS = 30000

POCKET_NORTH = anchor("ULDUAR_MIMIRON_POCKET_NORTH")[:2]
PHASE1_TANK_SPOT = anchor("ULDUAR_MIMIRON_PHASE1_TANK_SPOT")[:2]
OPENING_STEP = "5"
WEST_REACH = 40.0
WEST_LATER_MS = 10000
TANK_SPOT_REACH = 8.0
WAVE_MS = 2000
OPENING_FIRE_MS = 40000

NPC_PROXIMITY_MINE = 34362
MINE_STEP = "mimiron proximity mine action"
MINE_TRIGGER = radius("ULDUAR_MIMIRON_MINE_TRIGGER_RADIUS")
MINE_UNDERFOOT = radius("ULDUAR_MIMIRON_MINE_UNDERFOOT_RADIUS")
MINE_LEG_CLEARANCE = radius("ULDUAR_MIMIRON_MINE_LEG_CLEARANCE")
MINE_CLEARANCE = radius("ULDUAR_MIMIRON_MINE_CLEARANCE")
# A mine hit on a moving bot goes to its last accepted leg when that leg is this recent.
MINE_MOVER_MS = 4000
STANDING = "standing"
OLDER_LEG = "an older leg"
MINE_LOOKBACK_MS = 500
# Keep in step with ULDUAR_MIMIRON_BARRAGE_HALF_ANGLE + _MARGIN by hand, the source parser can't read them.
BARRAGE_CLEARANCE = math.radians(52.0 + 15.0)
SWEEP_STALE_MS = 500

REGEN_RISE = 3.0
REPAIR_FLOOR = 1.0

HEAL_DISTANCE = 38.5
PLAYER_COMBAT_REACH = 1.5
HEAL_REACH = HEAL_DISTANCE + 2 * PLAYER_COMBAT_REACH
PULSE_GROUP_MS = 400
PULSE_KILL_MS = 50
ESCAPE_SETTLE_MS = 3000
ESCAPE_LOOKBACK_MS = 6000
DRY_MANA_PCT = 10.0

PACE_PARTS = ("MK II", "VX-001", "ACU")
PACE_STEP_MS = 30000
PACE_START_PCT = 25.0
PACE_BAND_PCT = 2.0
ACU_ON_CHASSIS = 1.0
SPELL_MAGNETIC_CORE_USE = 64444
REPAIR_CAST_MS = 15000
REPAIR_SPAN_MS = 30000

FLOOR_Z = anchor("ULDUAR_MIMIRON_ROOM_CENTER")[2]
FLOOR_TOLERANCE = radius("ULDUAR_MIMIRON_FLOOR_TOLERANCE")
ABOVE_RISE = 5.0
ABOVE_MS = 3000

WEDGE_FIRST_ROW = radius("ULDUAR_MIMIRON_PHASE3_MIN_RADIUS")
WEDGE_SPACING = radius("ULDUAR_MIMIRON_PHASE3_SPACING")
FLAMES_RADIUS = radius("ULDUAR_MIMIRON_FLAMES_RADIUS")
SPREAD_RANGE_MARGIN = radius("ULDUAR_MIMIRON_SPREAD_RANGE_MARGIN")
SPELL_DISTANCE = 28.5
WEDGE_HALF_ANGLE = math.radians(60.0)
WEDGE_SETTLE_LOOK_MS = 3000
WEDGE_LATER_MS = 10000
WEDGE_AFTER_MS = 25000
CONE_MATE_SAMPLE_MS = 1000
WEDGE_NOTE = re.compile(r"(reaim|fire|keep) (-?\d+)(?: (\d+)>(\d+))?")

SLOT = re.compile(r"(\S+) (\d+)/(\d+) (-?\d+),(-?\d+),(-?\d+)")
P2_MELEE_SLOT = "p2melee"
WEDGE_SLOT = "hmwedge"

SPELL_HYMN_OF_HOPE = 64901
SPELL_SHADOWFIEND = 34433
MANA_OPENS = ("P2", "P3", "P4")

SPELL_ROCKET_STRIKE_DAMAGE = 63041
ROCKET_FLEE = re.compile(r"(rocket(?: fire)?) (ok|fallback|unsafe|none|locked)")
ROCKET_FUSE_MS = 6000

BEAMS_OFF_MS = 14000
GUARDIAN_AT_ONCE_MS = 500
GUARDIAN_MS = 6000
SACRIFICE_LOW_MS = 12000
SACRIFICE_DEATH_MS = 15000
STORM_LOW_MS = 50000
STORM_HIGH_MS = 80000

MELEE_REACH = 9.0
SHOCK_CAST_MS = 4000
SHOCK_CLEAR = 16.0
SHOCK_WATCH_MS = 14000
FLOOR_STAY_MS = 1500
STEP_MAX = 12.0


def pull_end(trace: Trace) -> int:
    ends = trace.of("end")
    if ends:
        return ends[-1]["t"]
    return trace.records[-1].get("t", 0) if trace.records else 0


def phases(trace: Trace) -> list[tuple[int, int, str]]:
    """`(start, stop, label)` per stretch the `mimiron.phase` latch held one value."""
    marks: list[tuple[int, str]] = []
    for rec in notes(trace, "mimiron.phase"):
        value = str(rec.get("txt", ""))
        if not marks or marks[-1][1] != value:
            marks.append((rec["t"], value))

    end = pull_end(trace)
    seen: collections.Counter = collections.Counter()
    out = []
    for index, (when, value) in enumerate(marks):
        stop = marks[index + 1][0] if index + 1 < len(marks) else end
        label = PHASE_NAMES.get(value, value)
        seen[label] += 1
        if label in ("H", "Z"):
            label = f"{label}{seen[label]}"
        elif seen[label] > 1:
            # Views key on the label, so a phase that comes round twice needs its own name or its deaths
            # and yards count twice. The first keeps its plain name, so span_of("P4") still finds it.
            label += chr(ord("a") + seen[label] - 1)
        out.append((when, stop, label))
    return out


def phase_at(spans, when: int) -> str:
    for start, stop, label in spans:
        if start <= when < stop:
            return label
    if spans and when >= spans[-1][1]:
        return spans[-1][2]
    return "pre"


def span_of(spans, label: str):
    return next(((start, stop) for start, stop, name in spans if name == label), None)


def weights(snaps: list[dict]):
    """`(snap, ms)` per snapshot but the last, weighted by the gap to the next one."""
    for index in range(len(snaps) - 1):
        gap = snaps[index + 1]["t"] - snaps[index]["t"]
        yield snaps[index], SAMPLE_MS if gap > HOLE_MS else gap


def living(row) -> bool:
    return len(row) > 5 and row[5] > 0


def moving(row) -> bool:
    return len(row) > 8 and bool(row[8])


def casting(row) -> bool:
    return len(row) > 10 and bool(row[10])


class Samples:
    """Each snapshot's rows by guid, built on first ask, so views can look a time up by bisecting."""

    def __init__(self, trace: Trace):
        self.snaps = frames(trace)
        self.stamps = [snap["t"] for snap in self.snaps]
        self._rows: dict[int, dict[int, list]] = {}

    def rows(self, index: int) -> dict[int, list]:
        if index not in self._rows:
            self._rows[index] = {row[0]: row for row in self.snaps[index].get("u", [])}
        return self._rows[index]

    def before(self, when: int) -> dict[int, list]:
        """Every row of the last snapshot at or before `when`."""
        index = bisect.bisect_right(self.stamps, when) - 1
        return self.rows(index) if index >= 0 else {}

    def window(self, low: int, high: int):
        start = bisect.bisect_left(self.stamps, low)
        stop = bisect.bisect_left(self.stamps, high)
        return [self.rows(index) for index in range(start, stop)]


def accepted_moves(trace: Trace) -> dict[int, list[dict]]:
    """Per roster bot, the moves that reached a MotionMaster, in time order."""
    roster = roster_guids(trace)
    out: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok") == 1 and rec.get("g") in roster:
            out[rec["g"]].append(rec)
    return out


def missing_probes(trace: Trace) -> list[str]:
    return [key for key, _, _ in silent_keys(emitted_keys(trace), encounter_of(trace))]


def show_banner(trace: Trace) -> None:
    end = pull_end(trace)
    outcome = trace.of("end")[-1].get("out", "?") if trace.of("end") else "no end record"
    encounter = encounter_of(trace)
    print(f"{encounter}  {outcome} at {clock(end)}  {len(combat_deaths(trace))} death(s)")
    if encounter != "mimiron":
        print("  not a Mimiron pull, every section below reads empty")
        return

    gone = missing_probes(trace)
    print("all mimiron.* probes present" if not gone else f"probes absent from this trace: {', '.join(gone)}")


# --------------------------------------------------------------------------------------------- phases

def deaths_by_phase(trace: Trace) -> dict[str, list[dict]]:
    spans = phases(trace)
    out: dict[str, list[dict]] = collections.defaultdict(list)
    for rec in combat_deaths(trace):
        out[phase_at(spans, rec["t"])].append(rec)
    return out


def show_phases(trace: Trace) -> None:
    print("PHASES")
    spans = phases(trace)
    if not spans:
        print("  no mimiron.phase rows")
        return

    dead = deaths_by_phase(trace)
    resets = sum(1 for rec in death_records(trace) if rec.get("cause") == "reset")
    for start, stop, label in spans:
        rows = dead.get(label, [])
        print(f"  {label:4} {clock(start)} .. {clock(stop)}  {(stop - start) / 1000:6.1f} s  {len(rows):2} dead")
        for rec in rows:
            blow = rec.get("blow") or [0, 0]
            print(f"         {clock(rec['t'])}  {trace.name(rec['g'])[:14]:14} {trace.role(rec['g']):6}"
                  f"  by {trace.name(rec.get('killer'))} ({blow[1] if len(blow) > 1 else 0})")
    if resets:
        print(f"  plus {resets} to the wipe command")


# ----------------------------------------------------------------------------------------------- heal

def role_shares(trace: Trace, low: int, high: int) -> dict[str, dict[str, float]]:
    """Per role, the share of living time spent moving and casting between `low` and `high`."""
    roster = roster_guids(trace)
    alive: collections.Counter = collections.Counter()
    walked: collections.Counter = collections.Counter()
    cast: collections.Counter = collections.Counter()
    for snap, ms in weights(frames(trace)):
        if not low <= snap["t"] < high:
            continue
        for row in snap.get("u", []):
            if row[0] not in roster or not living(row):
                continue
            role = trace.role(row[0])
            alive[role] += ms
            walked[role] += ms if moving(row) else 0
            cast[role] += ms if casting(row) else 0
    return {role: {"moving": walked[role] / alive[role], "casting": cast[role] / alive[role],
                   "seconds": alive[role] / 1000.0}
            for role in alive}


def intake(trace: Trace, low: int, high: int) -> collections.Counter:
    roster = roster_guids(trace)
    out: collections.Counter = collections.Counter()
    for rec in trace.of("dmg"):
        if low <= rec["t"] < high and rec.get("d") in roster:
            out[rec.get("sp", 0)] += rec.get("a", 0)
    return out


def heal_rows(trace: Trace, label: str = "P2") -> list[dict]:
    """One row per 2.5 s of the phase: raid health, healers walking and casting, damage in by its three
    big sources, effective healing out, and what was cast or died inside it."""
    span = span_of(phases(trace), label)
    if not span:
        return []
    low, high = span
    roster = roster_guids(trace)
    heals = {guid for guid in roster if trace.role(guid) == "heal"}
    buckets: dict[int, dict] = collections.defaultdict(lambda: {
        "hp": [], "heal_rows": 0, "heal_moving": 0, "heal_casting": 0, "in": 0, "heat": 0, "burst": 0,
        "fire": 0, "healed": 0, "events": []})

    for snap in frames(trace):
        if not low <= snap["t"] < high:
            continue
        row_bucket = buckets[(snap["t"] - low) // BUCKET_MS]
        for row in snap.get("u", []):
            if row[0] not in roster or not living(row):
                continue
            row_bucket["hp"].append(row[5])
            if row[0] in heals:
                row_bucket["heal_rows"] += 1
                row_bucket["heal_moving"] += moving(row)
                row_bucket["heal_casting"] += casting(row)

    events = {SPELL_FROST_BOMB: "BOMB", SPELL_SPINNING_UP: "spinup", SPELL_HEAT_WAVE: "heatwave"}
    events.update({spell: "rocket" for spell in SPELL_ROCKET_STRIKE})
    events.update(COOLDOWN_EVENTS)
    for rec in trace.records:
        when = rec.get("t", 0)
        if not low <= when < high:
            continue
        bucket = buckets[(when - low) // BUCKET_MS]
        kind = rec.get("e")
        if kind == "dmg" and rec.get("d") in roster:
            amount = rec.get("a", 0)
            bucket["in"] += amount
            spell = rec.get("sp")
            if spell == SPELL_HEAT_WAVE:
                bucket["heat"] += amount
            elif spell in SPELL_RAPID_BURST_HITS:
                bucket["burst"] += amount
            elif spell == SPELL_FLAMES:
                bucket["fire"] += amount
        elif kind == "heal" and rec.get("d") in roster:
            bucket["healed"] += rec.get("a", 0) - rec.get("oh", 0)
        elif kind == "cast" and rec.get("sp") in events:
            bucket["events"].append(events[rec["sp"]])
        elif kind == "death" and rec.get("g") in roster and rec.get("cause") != "reset":
            bucket["events"].append(trace.name(rec["g"]))

    rows = []
    for index in sorted(buckets):
        bucket = buckets[index]
        rows.append({
            "t": low + index * BUCKET_MS,
            "hp": statistics.mean(bucket["hp"]) if bucket["hp"] else None,
            "heal_moving": bucket["heal_moving"] / bucket["heal_rows"] if bucket["heal_rows"] else None,
            "heal_casting": bucket["heal_casting"] / bucket["heal_rows"] if bucket["heal_rows"] else None,
            **{key: bucket[key] for key in ("in", "heat", "burst", "fire", "healed", "events")},
        })
    return rows


def show_heal(trace: Trace) -> None:
    print("HEAL (phase 2)")
    span = span_of(phases(trace), "P2")
    if not span:
        print("  no phase 2 in this pull")
        return

    low, high = span
    taken = intake(trace, low, high)
    total = sum(taken.values())
    print(f"  {clock(low)} .. {clock(high)}, {total:,} taken:"
          + ", ".join(f" {trace.spell(spell)} {amount / total * 100:.0f}%"
                      for spell, amount in taken.most_common(4) if total))
    shares = role_shares(trace, low, high)
    print("  " + "   ".join(f"{role} moving {shares[role]['moving'] * 100:.1f}% casting "
                            f"{shares[role]['casting'] * 100:.1f}%" for role in ROLES if role in shares))

    def pct(value):
        return "  -" if value is None else f"{value * 100:3.0f}"

    print(f"\n  {'time':9} {'hp':>5}  heal mov/cast  {'taken':>8} (heat burst fire)  {'healed':>8}  events")
    for row in heal_rows(trace):
        hp = f"{row['hp']:5.1f}" if row["hp"] is not None else "    -"
        print(f"  {clock(row['t'])} {hp}     {pct(row['heal_moving'])}/{pct(row['heal_casting'])}"
              f"      {row['in']:8,} ({row['heat'] // 1000:3}k {row['burst'] // 1000:3}k {row['fire'] // 1000:3}k)"
              f"  {row['healed']:8,}  {' '.join(row['events'])}")


# ----------------------------------------------------------------------------------------------- walk

def walk_table(trace: Trace) -> dict[tuple[str, str], dict]:
    """Per (phase, role): living ms, moving ms, and the moving ms by the mover that started each walk."""
    spans = phases(trace)
    roster = roster_guids(trace)
    moves = accepted_moves(trace)
    stamps = {guid: [rec["t"] for rec in recs] for guid, recs in moves.items()}
    out: dict[tuple[str, str], dict] = collections.defaultdict(
        lambda: {"alive": 0, "moving": 0, "by": collections.Counter()})

    for snap, ms in weights(frames(trace)):
        label = phase_at(spans, snap["t"])
        for row in snap.get("u", []):
            guid = row[0]
            if guid not in roster or not living(row):
                continue
            cell = out[(label, trace.role(guid))]
            cell["alive"] += ms
            if not moving(row):
                continue
            cell["moving"] += ms
            mover = "?"
            index = bisect.bisect_right(stamps.get(guid, []), snap["t"]) - 1
            if index >= 0 and snap["t"] - stamps[guid][index] <= ATTRIBUTE_MS:
                mover = moves[guid][index].get("by", "?")
            cell["by"][mover] += ms
    return out


def show_walk(trace: Trace) -> None:
    print("WALK")
    table = walk_table(trace)
    if not table:
        print("  nothing sampled")
        return

    for _, _, label in phases(trace):
        if label[0] not in "PH":
            continue
        for role in ROLES:
            cell = table.get((label, role))
            if not cell or not cell["alive"]:
                continue
            top = ", ".join(f"{mover} {ms / cell['alive'] * 100:.0f}%" for mover, ms in cell["by"].most_common(5)
                            if ms / cell["alive"] >= 0.01)
            print(f"  {label:3} {role:6} moving {cell['moving'] / cell['alive'] * 100:4.1f}% of"
                  f" {cell['alive'] / 1000:5.0f} bot-s  {top}")
    print("\n  '?' is walking with no accepted move of the bot's own inside 6 s: a human, or a chase")


# ---------------------------------------------------------------------------------------------- flips

def legs(trace: Trace) -> dict[int, list[dict]]:
    """Per bot, accepted moves with a mover's back-to-back repeats inside 8 s folded into one leg."""
    out: dict[int, list[dict]] = {}
    for guid, recs in accepted_moves(trace).items():
        folded: list[dict] = []
        for rec in recs:
            if folded and folded[-1].get("by") == rec.get("by") and rec["t"] - folded[-1]["t"] < LEG_GAP_MS:
                folded[-1] = rec
                continue
            folded.append(rec)
        out[guid] = folded
    return out


def flip_counts(trace: Trace) -> collections.Counter:
    """(phase, "a <-> b") for every leg that went back to the mover two legs before it."""
    spans = phases(trace)
    out: collections.Counter = collections.Counter()
    for folded in legs(trace).values():
        for index in range(2, len(folded)):
            first, middle, last = folded[index - 2], folded[index - 1], folded[index]
            if (first.get("by") == last.get("by") and middle.get("by") != last.get("by")
                    and last["t"] - first["t"] < 2 * LEG_GAP_MS):
                pair = " <-> ".join(sorted((last.get("by", "?"), middle.get("by", "?"))))
                out[(phase_at(spans, last["t"]), pair)] += 1
    return out


def formation_yards(trace: Trace) -> dict[tuple[str, str], list]:
    """(phase, what came before) -> [legs, yards] for every accepted formation leg a ranged bot or
    healer walked, from where it stood to where it was sent."""
    spans = phases(trace)
    samples = Samples(trace)
    out: dict[tuple[str, str], list] = collections.defaultdict(lambda: [0, 0.0])
    for guid, recs in accepted_moves(trace).items():
        if trace.role(guid) not in ("ranged", "heal"):
            continue
        previous = None
        for rec in recs:
            if rec.get("by") == FORMATION:
                row = samples.before(rec["t"]).get(guid)
                if row:
                    if previous is None:
                        cause = "(nothing before)"
                    elif previous.get("by") == FORMATION:
                        cause = "(formation again)"
                    elif rec["t"] - previous["t"] < FORMATION_CAUSE_MS:
                        cause = previous.get("by", "?")
                    else:
                        cause = "(nothing inside 10 s)"
                    cell = out[(phase_at(spans, rec["t"]), cause)]
                    cell[0] += 1
                    cell[1] += dist2((row[1], row[2]), (rec["x"], rec["y"]))
            previous = rec
    return out


def show_flips(trace: Trace) -> None:
    print("FLIPS")
    counts = flip_counts(trace)
    yards = formation_yards(trace)
    labels = [label for _, _, label in phases(trace) if label[0] in "PH"]
    if not counts and not yards:
        print("  no accepted moves")
        return

    for label in labels:
        pairs = sorted(((n, pair) for (where, pair), n in counts.items() if where == label), reverse=True)[:6]
        if pairs:
            print(f"  {label:3} A-B-A  " + "; ".join(f"{pair} {n}" for n, pair in pairs))
        walked = sorted(((cell[1], cell[0], cause) for (where, cause), cell in yards.items() if where == label),
                        reverse=True)
        if walked:
            total = sum(row[0] for row in walked)
            print(f"      formation walked {total:.0f} yd, after: "
                  + "; ".join(f"{cause} {yd:.0f} yd/{n}" for yd, n, cause in walked[:6]))


# ---------------------------------------------------------------------------------------------- burst

def burst_rows(trace: Trace) -> list[dict]:
    """One row per Rapid Burst: the carrier's ticks, and every other living bot inside or outside the
    60 degree cone VX-001 held on the carrier, with its ticks and whether it stepped."""
    roster = roster_guids(trace)
    vx = guids_of_entry(trace, NPC_VX001)
    samples = Samples(trace)
    hits: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("sp") in SPELL_RAPID_BURST_HITS:
            hits[rec.get("d")].append(rec["t"])
    steps = {guid: [rec["t"] for rec in recs if rec.get("by") == BURST_STEP]
             for guid, recs in accepted_moves(trace).items()}

    rows = []
    for cast in trace.of("cast"):
        if cast.get("sp") != SPELL_RAPID_BURST:
            continue
        when = cast["t"]
        units = samples.before(when)
        boss = next((units[guid] for guid in vx if guid in units), None)
        aim = next((frame[cast.get("tgt")] for frame in samples.window(when - SAMPLE_MS, when + AIM_LOOKAHEAD_MS)
                    if cast.get("tgt") in frame), None)
        if not boss or not aim:
            continue

        carrier = cast.get("tgt")
        if carrier not in roster:
            carrier = min((guid for guid, unit in units.items() if guid in roster and living(unit)),
                          key=lambda guid: dist2((units[guid][1], units[guid][2]), (aim[1], aim[2])), default=None)
        centreline = math.atan2(aim[2] - boss[2], aim[1] - boss[1])
        row = {"t": when, "carrier": carrier, "carrier_ticks": 0, "cone": [], "outside": []}
        for guid, unit in units.items():
            if guid not in roster or not living(unit):
                continue
            ticks = sum(1 for hit in hits.get(guid, []) if when <= hit < when + BURST_WINDOW_MS)
            if guid == row["carrier"]:
                row["carrier_ticks"] = ticks
                continue
            bearing = math.atan2(unit[2] - boss[2], unit[1] - boss[1])
            off = abs((bearing - centreline + math.pi) % (2 * math.pi) - math.pi)
            stepped = any(when - 300 <= step < when + 3000 for step in steps.get(guid, []))
            row["cone" if off < BURST_HALF_ANGLE else "outside"].append((guid, ticks, stepped))
        rows.append(row)
    return rows


def burst_group(trace: Trace, guid) -> str:
    return "melee" if trace.role(guid) in ("melee", "tank") else "ranged"


def burst_cross(trace: Trace, rows: list[dict]) -> collections.Counter:
    """Rapid Burst ticks keyed by (carrier group, victim group), melee and tanks against ranged and
    healers: a bot in the other group's line takes every burst aimed at that group."""
    ticks: collections.Counter = collections.Counter()
    for row in rows:
        side = burst_group(trace, row["carrier"])
        ticks[(side, side)] += row["carrier_ticks"]
        for guid, count, _ in row["cone"] + row["outside"]:
            ticks[(side, burst_group(trace, guid))] += count
    return ticks


def clump_of(index: int, count: int) -> str:
    return "a" if index < (count + 1) // 2 else "b"


def melee_burst_rows(trace: Trace, rows: list[dict]) -> list[dict]:
    slots: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in notes(trace, "mimiron.slot"):
        found = SLOT.match(str(rec.get("txt", "")))
        if found and found.group(1) == P2_MELEE_SLOT:
            slots[rec["g"]].append((rec["t"], clump_of(int(found.group(2)), int(found.group(3)))))

    def clump_at(guid: int, when: int) -> str | None:
        held = slots.get(guid, [])
        index = bisect.bisect_right(held, (when, "z")) - 1
        return held[index][1] if index >= 0 else None

    out = []
    for row in rows:
        if burst_group(trace, row["carrier"]) != "melee":
            continue
        melee = [(row["carrier"], row["carrier_ticks"])] + [
            (guid, ticks) for guid, ticks, _ in row["cone"] + row["outside"] if burst_group(trace, guid) == "melee"]
        hit = [guid for guid, ticks in melee if ticks]
        clumps = {clump_at(guid, row["t"]) for guid in hit} - {None}
        out.append({"t": row["t"], "alive": len(melee), "hit": len(hit), "clumps": clumps})
    return out


def wedge_slots(trace: Trace) -> dict[int, list[tuple[int, float, float]]]:
    out: dict[int, list[tuple[int, float, float]]] = collections.defaultdict(list)
    for rec in sorted(notes(trace, "mimiron.slot"), key=lambda rec: rec["t"]):
        found = SLOT.match(str(rec.get("txt", "")))
        if found and found.group(1) == WEDGE_SLOT:
            out[rec["g"]].append((rec["t"], float(found.group(4)), float(found.group(5))))
    return out


def wedge_centre(slots: dict[int, list[tuple[int, float, float]]], units: dict[int, list], boss,
                 when: int) -> float | None:
    x = y = 0.0
    for guid, held in slots.items():
        unit = units.get(guid)
        index = bisect.bisect_right(held, (when, math.inf, math.inf)) - 1
        if not unit or not living(unit) or index < 0:
            continue
        _, slot_x, slot_y = held[index]
        bearing = math.atan2(slot_y - boss[2], slot_x - boss[1])
        x += math.cos(bearing)
        y += math.sin(bearing)
    return math.atan2(y, x) if x or y else None


def on_wedge_half(point, boss, centre: float) -> bool:
    bearing = math.atan2(point[1] - boss[2], point[0] - boss[1])
    return abs((bearing - centre + math.pi) % (2 * math.pi) - math.pi) < math.pi / 2


def wedge_half_bursts(trace: Trace, rows: list[dict]) -> dict:
    slots = wedge_slots(trace)
    samples = Samples(trace)
    vx = guids_of_entry(trace, NPC_VX001)
    out = {"judged": 0, "half": 0, "ranged_ticks": 0}
    for row in rows:
        if burst_group(trace, row["carrier"]) != "melee":
            continue
        units = samples.before(row["t"])
        boss = next((units[guid] for guid in vx if guid in units), None)
        carrier = units.get(row["carrier"])
        centre = wedge_centre(slots, units, boss, row["t"]) if boss else None
        if not carrier or centre is None:
            continue
        out["judged"] += 1
        if on_wedge_half((carrier[1], carrier[2]), boss, centre):
            out["half"] += 1
            out["ranged_ticks"] += sum(ticks for guid, ticks, _ in row["cone"] + row["outside"]
                                       if burst_group(trace, guid) == "ranged")
    return out


def show_burst(trace: Trace) -> None:
    print("BURST")
    rows = burst_rows(trace)
    if not rows:
        print("  no Rapid Burst cast with VX-001 and its carrier sampled")
        return

    def mean_ticks(members):
        return sum(ticks for _, ticks, _ in members) / len(members) if members else 0.0

    cone = [member for row in rows for member in row["cone"]]
    outside = [member for row in rows for member in row["outside"]]
    carrier = [row["carrier_ticks"] for row in rows]
    total = sum(carrier) + sum(ticks for _, ticks, _ in cone + outside)
    print(f"  {len(rows)} casts, {total} hits, {total / len(rows):.1f} a cast")
    print(f"  carrier   {len(carrier):4} bot-casts  {sum(carrier) / len(carrier):4.2f} ticks each")
    stepped = [member for member in cone if member[2]]
    still = [member for member in cone if not member[2]]
    if stepped:
        print(f"  cone step {len(stepped):4} bot-casts  {mean_ticks(stepped):4.2f} ticks each")
    print(f"  cone      {len(still):4} bot-casts  {mean_ticks(still):4.2f} ticks each"
          + ("  (stood still)" if stepped else ""))
    print(f"  outside   {len(outside):4} bot-casts  {mean_ticks(outside):4.2f} ticks each")

    cross = burst_cross(trace, rows)
    pairs = (("melee", "melee"), ("melee", "ranged"), ("ranged", "melee"), ("ranged", "ranged"))
    crossed = cross[("melee", "ranged")] + cross[("ranged", "melee")]
    print("  carrier -> victim ticks  " + "  ".join(f"{a}>{b} {cross[(a, b)]}" for a, b in pairs)
          + f"  cross {crossed * 100 / max(sum(cross.values()), 1):.0f}%")

    melee = melee_burst_rows(trace, rows)
    if melee:
        share = statistics.median(row["hit"] / row["alive"] for row in melee)
        both = sum(1 for row in melee if len(row["clumps"]) > 1)
        print(f"  melee-carried {len(melee)} casts: melee and tanks hit a median"
              f" {statistics.median(row['hit'] for row in melee):g} of"
              f" {statistics.median(row['alive'] for row in melee):g} ({share * 100:.0f}%),"
              f" both p2melee clumps in {both}")

    half = wedge_half_bursts(trace, rows)
    if half["judged"]:
        print(f"  melee-carried casts from the wedge's half of VX-001 {half['half']} of {half['judged']}:"
              f" ranged and healer ticks {half['ranged_ticks']}")


# ----------------------------------------------------------------------------------------------- bomb

def bomb_rows(trace: Trace) -> list[dict]:
    """One row per Frost Bomb cast, keyed off the bomb's first sample: the 10 s fuse starts at the summon,
    not the cast. A cast with no bomb after it summoned nothing."""
    roster = roster_guids(trace)
    spans = phases(trace)
    vx = guids_of_entry(trace, NPC_VX001)
    bombs = guids_of_entry(trace, NPC_FROST_BOMB)
    samples = Samples(trace)
    blasts = [rec for rec in trace.of("dmg") if rec.get("sp") in SPELL_FROST_BOMB_EXPLOSIONS]
    moves = accepted_moves(trace)
    dodges = [rec for recs in moves.values() for rec in recs if rec.get("by") == BOMB_DODGE]
    escapes: dict[int, list[tuple[int, bool]]] = collections.defaultdict(list)
    fire_sweeps = []
    far_sweeps = []
    lean_sweeps = []
    for rec in notes(trace, "mimiron.flee"):
        match = BOMB_FLEE.match(str(rec.get("txt", "")))
        if match:
            escapes[rec["g"]].append((rec["t"], bool(match.group(2)) and abs(int(match.group(2))) > BOMB_WIDE_DEG))
            if str(rec.get("txt", "")).startswith(BOMB_FIRE_SWEEP):
                fire_sweeps.append(rec["t"])
            if str(rec.get("txt", "")).startswith(BOMB_FAR_SWEEP):
                far_sweeps.append(rec["t"])
            if str(rec.get("txt", "")).startswith(BOMB_LEAN):
                lean_sweeps.append(rec["t"])
    heals = [guid for guid in roster if trace.role(guid) == "heal"]
    mkii = guids_of_entry(trace, NPC_LEVIATHAN_MKII)
    shock_hits = [rec for rec in trace.of("dmg") if rec.get("sp") == SPELL_SHOCK_BLAST and rec.get("d") in roster]
    pulse_hits = [rec for rec in trace.of("dmg") if rec.get("sp") in SPELL_HAND_PULSE and rec.get("d") in roster]
    pulse_deaths = [rec["t"] for rec in combat_deaths(trace) if any(
        hit["d"] == rec["g"] and 0 <= rec["t"] - hit["t"] <= PULSE_KILL_MS for hit in pulse_hits)]
    wedge = wedge_slots(trace)
    clumps: dict[int, list[tuple[int, float, float]]] = collections.defaultdict(list)
    for rec in sorted(notes(trace, "mimiron.slot"), key=lambda rec: rec["t"]):
        found = SLOT.match(str(rec.get("txt", "")))
        if found and found.group(1) == P2_MELEE_SLOT and int(found.group(3)) > 1:
            clumps[rec["g"]].append((rec["t"], float(found.group(4)), float(found.group(5)),
                                     clump_of(int(found.group(2)), int(found.group(3)))))
    melee_bursts = melee_burst_rows(trace, burst_rows(trace))

    sampled = {}
    for index, snap in enumerate(samples.snaps):
        for guid in bombs:
            if guid not in sampled and guid in samples.rows(index):
                row = samples.rows(index)[guid]
                sampled[guid] = (snap["t"], row[1], row[2])

    rows = []
    for cast in trace.of("cast"):
        if cast.get("sp") != SPELL_FROST_BOMB:
            continue
        when = cast["t"]
        row = {"t": when, "seen": None, "spot": None, "inside": collections.Counter(), "moving": 0.0,
               "casting": 0.0, "out_of_reach": 0, "hits": 0, "escapes": 0, "short_stand": 0,
               "short_clearance": 0, "walk_ins": collections.Counter(), "vx_moved": 0.0, "wide": 0,
               "wide_hits": 0, "sides": collections.Counter(), "band": 0, "fire_sweeps": 0, "far_sweeps": 0,
               "bearings": collections.defaultdict(list), "storm_casts": 0, "storm_both": 0,
               "phase4": phase_at(spans, when).startswith("P4"), "phase2": phase_at(spans, when).startswith("P2"),
               "leans": 0, "unreached": collections.Counter(), "healer_seats": [],
               "pulse_dead": 0, "fuse_pulses": 0, "fuse_victims": 0, "shock_legs": 0, "shock_hits": 0}
        rows.append(row)
        if row["phase4"]:
            for rec in dodges:
                if not when <= rec["t"] <= when + LANDING_MS + FUSE_MS:
                    continue
                units = samples.before(rec["t"])
                unit = units.get(rec["g"])
                chassis = next((units[guid] for guid in mkii if guid in units and living(units[guid])), None)
                if not unit or not chassis:
                    continue
                start, centre = (unit[1], unit[2]), (chassis[1], chassis[2])
                if (dist2(start, centre) >= SHOCK_REACH
                        and off_segment(start, (rec["x"], rec["y"]), centre) < SHOCK_REACH):
                    row["shock_legs"] += 1
                    row["shock_hits"] += any(hit["d"] == rec["g"] and rec["t"] <= hit["t"] <= rec["t"] + SHOCK_LEG_MS
                                             for hit in shock_hits)
        first = min((found for found in sampled.values() if when <= found[0] <= when + LANDING_MS),
                    default=None)
        if not first:
            continue

        seen, spot = first[0], (first[1], first[2])
        row["seen"], row["spot"] = seen, spot
        for guid, unit in samples.before(seen).items():
            if guid in roster and living(unit) and dist2((unit[1], unit[2]), spot) < BOMB_RADIUS:
                row["inside"][trace.role(guid)] += 1

        rows_seen = walked = cast_rows = 0
        for units in samples.window(seen, seen + FUSE_MS):
            for guid, unit in units.items():
                if guid in roster and living(unit) and trace.role(guid) in ("ranged", "heal"):
                    rows_seen += 1
                    walked += moving(unit)
                    cast_rows += casting(unit)
        row["moving"] = walked / rows_seen if rows_seen else 0.0
        row["casting"] = cast_rows / rows_seen if rows_seen else 0.0

        end_units = samples.before(seen + FUSE_MS)
        boss = next((end_units[guid] for guid in vx if guid in end_units), None)
        if boss:
            row["out_of_reach"] = sum(
                1 for guid, unit in end_units.items()
                if guid in roster and living(unit) and trace.role(guid) in ("ranged", "heal")
                and dist2((unit[1], unit[2]), (boss[1], boss[2])) > VX_REACH)

        start_units = samples.before(seen)
        start_boss = next((start_units[guid] for guid in vx if guid in start_units), None)
        if boss and start_boss:
            row["vx_moved"] = dist2((start_boss[1], start_boss[2]), (boss[1], boss[2]))

        for guid, recs in moves.items():
            for rec in recs:
                if not seen <= rec["t"] <= seen + FUSE_MS or rec.get("by") == BOMB_DODGE:
                    continue
                unit = samples.before(rec["t"]).get(guid)
                if not unit:
                    continue
                stood = dist2((unit[1], unit[2]), spot)
                if off_segment((unit[1], unit[2]), (rec["x"], rec["y"]), spot) < min(stood, BOMB_STAND):
                    row["walk_ins"][rec.get("by", "?")] += 1

        fused = [rec for rec in blasts if seen <= rec["t"] <= seen + FUSE_MS + 1500]
        row["hits"] = len(fused)
        row["wide"] = sum(1 for legs in escapes.values() for at, wide in legs
                          if wide and when <= at <= seen + FUSE_MS + 500)
        for rec in fused:
            last = [wide for at, wide in escapes.get(rec.get("d"), []) if when <= at <= rec["t"]]
            row["wide_hits"] += bool(last) and last[-1]
        row["fire_sweeps"] = sum(1 for at in fire_sweeps if when <= at <= seen + FUSE_MS + 500)
        row["far_sweeps"] = sum(1 for at in far_sweeps if when <= at <= seen + FUSE_MS + 500)
        for rec in dodges:
            if when <= rec["t"] <= seen + FUSE_MS + 500:
                landed = dist2((rec["x"], rec["y"]), spot)
                row["escapes"] += 1
                row["short_stand"] += landed < BOMB_STAND
                row["short_clearance"] += landed < BOMB_CLEARANCE
                landed = escape_side(trace, samples, vx, wedge, clumps, spans, rec)
                if landed:
                    side, clump, off_back, band = landed
                    row["sides"][side] += 1
                    row["band"] += band
                    row["bearings"][clump].append(off_back)
        if row["phase2"]:
            storm = [burst for burst in melee_bursts if seen <= burst["t"] <= seen + BOMB_STORM_MS]
            row["storm_casts"] = len(storm)
            row["storm_both"] = sum(1 for burst in storm if len(burst["clumps"]) == 2)
            centre = wedge_centre(wedge, end_units, boss, seen + FUSE_MS) if boss else None
            if centre is not None:
                row["healer_seats"] = sorted(
                    (round(math.degrees((math.atan2(unit[2] - boss[2], unit[1] - boss[1]) - centre + math.pi)
                                        % (2 * math.pi) - math.pi)),
                     round(dist2((unit[1], unit[2]), (boss[1], boss[2]))))
                    for unit in (end_units.get(heal) for heal in heals) if unit and living(unit))
        if row["phase2"] or row["phase4"]:
            row["leans"] = sum(1 for at in lean_sweeps if when <= at <= seen + FUSE_MS + 500)
            for guid, unit in end_units.items():
                if guid not in roster or not living(unit):
                    continue
                wet = [end_units[heal] for heal in heals if heal != guid and heal in end_units
                       and living(end_units[heal]) and end_units[heal][6] >= DRY_MANA_PCT]
                if wet and min(dist2((heal[1], heal[2]), (unit[1], unit[2])) for heal in wet) > HEAL_REACH:
                    row["unreached"]["melee and tanks" if trace.role(guid) in ("melee", "tank") else "the rest"] += 1
        if row["phase4"]:
            row["pulse_dead"] = sum(1 for at in pulse_deaths if when <= at < when + P4_BOMB_DEATHS_MS)
            casts: list[set] = []
            last = None
            fused_pulses = sorted((hit for hit in pulse_hits if seen <= hit["t"] < seen + FUSE_MS),
                                  key=lambda hit: hit["t"])
            for hit in fused_pulses:
                if last is None or hit["t"] - last >= PULSE_GROUP_MS:
                    casts.append(set())
                    last = hit["t"]
                casts[-1].add(hit["d"])
            row["fuse_pulses"] = len(casts)
            row["fuse_victims"] = sum(len(victims) for victims in casts)
    return rows


def in_clump_band(off_back: float, own_off_back: float) -> bool:
    return off_back * own_off_back > 0 and CLUMP_BAND_INNER_DEG <= abs(off_back) <= CLUMP_BAND_OUTER_DEG


def escape_side(trace: Trace, samples: Samples, vx, wedge, clumps, spans,
                rec) -> tuple[str, str, float, bool] | None:
    if trace.role(rec["g"]) not in ("melee", "tank") or not phase_at(spans, rec["t"]).startswith("P2"):
        return None
    units = samples.before(rec["t"])
    boss = next((units[guid] for guid in vx if guid in units), None)
    held = [slot for slot in clumps.get(rec["g"], []) if slot[0] <= rec["t"]]
    centre = wedge_centre(wedge, units, boss, rec["t"]) if boss else None
    if centre is None or not held:
        return None
    back = centre + math.pi
    bearing = math.atan2(rec["y"] - boss[2], rec["x"] - boss[1])
    off_back = math.degrees((bearing - back + math.pi) % (2 * math.pi) - math.pi)
    clump = held[-1][3]
    if on_wedge_half((rec["x"], rec["y"]), boss, centre):
        return "wedge", clump, off_back, False
    own = math.atan2(held[-1][2] - boss[2], held[-1][1] - boss[1])
    own_off_back = math.degrees((own - back + math.pi) % (2 * math.pi) - math.pi)
    other = 2.0 * back - own
    if abs((bearing - other + math.pi) % (2 * math.pi) - math.pi) < CLUMP_SCREEN_HALF:
        return "other clump", clump, off_back, False
    return "own side", clump, off_back, in_clump_band(off_back, own_off_back)


def clump_spread(bearings: dict[str, list[float]]) -> tuple[float, float, float] | None:
    if not bearings.get("a") or not bearings.get("b"):
        return None
    means = []
    for clump in ("a", "b"):
        values = [math.radians(value) for value in bearings[clump]]
        means.append(math.degrees(math.atan2(sum(math.sin(value) for value in values),
                                             sum(math.cos(value) for value in values))))
    return means[0], means[1], abs((means[0] - means[1] + 180.0) % 360.0 - 180.0)


def show_bomb(trace: Trace) -> None:
    print("BOMB")
    rows = bomb_rows(trace)
    if not rows:
        print("  no Frost Bomb cast")
        return

    for row in rows:
        if row["seen"] is None:
            print(f"  {clock(row['t'])}  cast, no bomb sampled after it")
            if row["shock_legs"]:
                print(f"            phase 4: escape legs into the MK II's Shock Blast reach {row['shock_legs']},"
                      f" Shock Blast hits on them {row['shock_hits']}")
            continue
        inside = ", ".join(f"{role} {n}" for role, n in row["inside"].most_common())
        print(f"  {clock(row['t'])}  bomb {(row['seen'] - row['t']) / 1000:.1f} s after the cast; inside"
              f" {BOMB_RADIUS:.0f} yd: {sum(row['inside'].values())} ({inside or 'nobody'})")
        print(f"            ranged and healers over the fuse: moving {row['moving'] * 100:.0f}%, casting"
              f" {row['casting'] * 100:.0f}%, {row['out_of_reach']} out of VX-001's reach at the blast;"
              f" blast hits {row['hits']}")
        if row["escapes"]:
            print(f"            {row['escapes']} escapes, {row['short_stand']} under {BOMB_STAND:.0f} yd,"
                  f" {row['short_clearance']} under {BOMB_CLEARANCE:.0f}")
        if row["sides"] or row["fire_sweeps"] or row["far_sweeps"]:
            sides = ", ".join(f"{side} {row['sides'][side]}" for side in ("own side", "other clump", "wedge"))
            print(f"            phase 2 melee and tank escape legs: {sides}, own band {row['band']};"
                  f" fire sweeps {row['fire_sweeps']}, far sweeps {row['far_sweeps']}")
        spread = clump_spread(row["bearings"])
        if spread or row["storm_casts"]:
            apart = (f"clump escapes a {spread[0]:+.0f}, b {spread[1]:+.0f} deg off VX-001's back,"
                     f" {spread[2]:.0f} apart; " if spread else "")
            print(f"            {apart}melee-carried bursts in the {BOMB_STORM_MS // 1000} s from the bomb"
                  f" {row['storm_casts']}, both clumps in {row['storm_both']}")
        if row["wide"] or row["wide_hits"]:
            print(f"            escape legs past {BOMB_WIDE_DEG} deg off straight away {row['wide']},"
                  f" blast hits on a bot whose last escape was one {row['wide_hits']}")
        walk_ins = ", ".join(f"{by} {n}" for by, n in row["walk_ins"].most_common())
        print(f"            walks into the live bomb {sum(row['walk_ins'].values())}"
              f"{f' ({walk_ins})' if walk_ins else ''}; VX-001 moved {row['vx_moved']:.0f} yd over the fuse")
        unreached = ", ".join(f"{who} {row['unreached'][who]}" for who in ("melee and tanks", "the rest"))
        if row["phase2"] and row["escapes"]:
            seats = ", ".join(f"{off:+d}@{yd}" for off, yd in row["healer_seats"])
            print(f"            phase 2: escapes leaning to the healers {row['leans']}; out of every healer's reach at"
                  f" the blast: {unreached}; healers off the wedge centre at the blast {seats or 'none'}")
        if row["phase4"]:
            victims = row["fuse_victims"] / row["fuse_pulses"] if row["fuse_pulses"] else 0.0
            print(f"            phase 4: escapes leaning to the MK II's target {row['leans']}; out of every healer's"
                  f" reach at the blast: {unreached}; Hand Pulse over the fuse {row['fuse_pulses']} casts,"
                  f" {victims:.1f} hit a cast; Hand Pulse deaths in the {P4_BOMB_DEATHS_MS // 1000} s from"
                  f" the cast {row['pulse_dead']}; escape legs into the MK II's Shock Blast reach"
                  f" {row['shock_legs']}, Shock Blast hits on them {row['shock_hits']}")
    print(f"\n  a walk-in is an accepted leg, any mover but the bomb's own escape, that ran deeper inside"
          f" {BOMB_STAND:.0f} yd of the bomb than the bot stood; an escape past {BOMB_WIDE_DEG} deg is a"
          f" 'frostbomb ok' note with that bearing, a leg that passes closer to the bomb than it starts; a phase 2"
          f" escape leg lands on the wedge's half of VX-001, within 45 deg of the other p2melee clump's bearing"
          f" or on its own side, its own band {CLUMP_BAND_INNER_DEG:.0f}-{CLUMP_BAND_OUTER_DEG:.0f} deg off VX-001's"
          f" back on that side; a fire sweep is a 'frostbomb fire ok' note, an escape that kept its sector"
          f" screens by landing nearer fire or in a Rapid Burst cone its leg outlasts, and a far sweep a"
          f" 'frostbomb far ok' note, an escape with no spot in its band that took the one farthest in bearing"
          f" from the other clump's slot; a clump's escapes are the"
          f" circular mean bearing of its legs by each bot's last p2melee slot, and a Rapid Burst cone spans 60 deg;"
          f" a phase 4 leaning escape is a 'frostbomb lean ok' note, one whose fan centred on the bearing from the"
          f" bomb to the MK II's target (a lean fallback ran straight away), a phase 2 one a melee or tank escape"
          f" whose band sweep started from the bearing to the healers' centre, and a bot is out of reach with no"
          f" other healer at {DRY_MANA_PCT:.0f}% mana"
          f" within {HEAL_REACH} yd; a healer's seat is its bearing in deg off the hmwedge slots' mean bearing"
          f" round VX-001 @ its yards off VX-001; a leg into the MK II's Shock Blast reach is a phase 4 escape leg"
          f" that starts {SHOCK_REACH:.0f} yd or more off the MK II and passes within {SHOCK_REACH:.0f} yd of it, and a hit on it"
          f" a Shock Blast within {SHOCK_LEG_MS // 1000} s of the leg")


# ---------------------------------------------------------------------------------------------- slots

def slot_churn(trace: Trace) -> dict[str, dict]:
    """Per phase, how each bot's `mimiron.slot` changed: new shape, new count (a death or a return), new
    index, or the same index moved (the shape slid), with the yards it moved to the note's whole yard."""
    spans = phases(trace)
    last: dict[int, tuple] = {}
    out: dict[str, dict] = collections.defaultdict(
        lambda: {"new": 0, "count": [], "index": [], "anchor": []})
    for rec in notes(trace, "mimiron.slot"):
        found = SLOT.match(str(rec.get("txt", "")))
        guid = rec["g"]
        if not found:
            last.pop(guid, None)
            continue
        now = (found.group(1), int(found.group(2)), int(found.group(3)),
               float(found.group(4)), float(found.group(5)))
        before = last.get(guid)
        last[guid] = now
        cell = out[phase_at(spans, rec["t"])]
        if not before or before[0] != now[0]:
            cell["new"] += 1
            continue
        moved = dist2(before[3:5], now[3:5])
        if before[2] != now[2]:
            cell["count"].append(moved)
        elif before[1] != now[1]:
            cell["index"].append(moved)
        else:
            cell["anchor"].append(moved)
    return out


def show_slots(trace: Trace) -> None:
    print("SLOTS")
    churn = slot_churn(trace)
    if not churn:
        print("  no mimiron.slot rows")
        return

    for _, _, label in phases(trace):
        cell = churn.get(label)
        if not cell:
            continue
        parts = [f"new {cell['new']}"]
        for kind in ("count", "index", "anchor"):
            moved = cell[kind]
            if moved:
                parts.append(f"{kind} {len(moved)} (median {statistics.median(moved):.1f} yd,"
                             f" over 5 yd {sum(1 for yd in moved if yd > 5)})")
        print(f"  {label:4} " + "  ".join(parts))


# ----------------------------------------------------------------------------------------------- spin

def raid_hp(units: dict[int, list], roster) -> float | None:
    alive = [unit[5] for guid, unit in units.items() if guid in roster and living(unit)]
    return statistics.mean(alive) if alive else None


def dealt_between(samples: Samples, roster, low: int, high: int) -> int:
    """What the raid put into everything that is not a raid member, off snap.u[11]'s running total."""
    first, last = samples.before(low), samples.before(high)
    total = 0
    for guid in roster:
        was, now = first.get(guid), last.get(guid)
        if was and now and len(was) > 11 and len(now) > 11:
            total += max(now[11] - was[11], 0)
    return total


def spin_rows(trace: Trace) -> list[dict]:
    """One row per Spinning Up cast: the 14.5 s window in which only the fire touches the raid, and the
    15 s after it, when every overdue event fires."""
    roster = roster_guids(trace)
    vx = guids_of_entry(trace, NPC_VX001)
    spans = phases(trace)
    samples = Samples(trace)
    moves = accepted_moves(trace)

    rows = []
    for cast in trace.of("cast"):
        if cast.get("sp") != SPELL_SPINNING_UP:
            continue

        start = cast["t"]
        stop = start + SPIN_WINDOW_MS
        after = stop + SPIN_AFTER_MS
        row = {
            "t": start, "phase": phase_at(spans, start),
            "before": role_shares(trace, start - SPIN_WINDOW_MS, start),
            "inside": role_shares(trace, start, stop),
            "dealt_before": dealt_between(samples, roster, start - SPIN_WINDOW_MS, start),
            "dealt_inside": dealt_between(samples, roster, start, stop),
            "melee_rows": 0, "melee_in_range": 0, "fire": 0, "beam": 0, "boundary": 0, "deaths": [],
            "heal_mines": 0,
            "hp_before": raid_hp(samples.before(stop), roster),
            "hp_after": raid_hp(samples.before(after), roster),
            "taken": 0, "healed": 0, "legs": 0, "yards": 0.0,
            "heal_moving": role_shares(trace, stop, after).get("heal", {}).get("moving"),
        }
        rows.append(row)

        for units in samples.window(start, stop):
            boss = next((units[guid] for guid in vx if guid in units), None)
            for guid, unit in units.items():
                if guid not in roster or not living(unit) or trace.role(guid) != "melee":
                    continue
                row["melee_rows"] += 1
                if boss and dist2((unit[1], unit[2]), (boss[1], boss[2])) <= MELEE_RANGE:
                    row["melee_in_range"] += 1

        # Off combat_deaths, like the phases section: a trace can carry the same death twice.
        row["deaths"] = [trace.name(rec["g"]) for rec in combat_deaths(trace)
                         if start <= rec["t"] < stop]

        for rec in trace.records:
            when = rec.get("t", 0)
            kind = rec.get("e")
            if start <= when < stop:
                if kind == "dmg" and rec.get("d") in roster and rec.get("sp") == SPELL_FLAMES:
                    row["fire"] += rec.get("a", 0)
                elif (kind == "dmg" and rec.get("d") in roster and rec.get("sp") in SPELL_MINE_EXPLOSIONS
                      and trace.role(rec["d"]) == "heal"):
                    row["heal_mines"] += rec.get("a", 0)
                elif kind == "dmg" and rec.get("d") in roster and rec.get("sp") == SPELL_LASER_BARRAGE:
                    row["beam"] += 1
                    units = samples.before(when)
                    boss = next((units[guid] for guid in vx if guid in units), None)
                    victim = units.get(rec["d"])
                    if boss and victim and dist2((victim[1], victim[2]), (boss[1], boss[2])) < BARRAGE_BOUNDARY:
                        row["boundary"] += 1
            elif stop <= when < after:
                if kind == "dmg" and rec.get("d") in roster:
                    row["taken"] += rec.get("a", 0)
                elif kind == "heal" and rec.get("d") in roster:
                    row["healed"] += rec.get("a", 0) - rec.get("oh", 0)

        for guid, recs in moves.items():
            if trace.role(guid) not in ("ranged", "heal"):
                continue
            for rec in recs:
                if stop <= rec["t"] < after and rec.get("by") == FORMATION:
                    unit = samples.before(rec["t"]).get(guid)
                    if unit:
                        row["legs"] += 1
                        row["yards"] += dist2((unit[1], unit[2]), (rec["x"], rec["y"]))
    return rows


def show_spin(trace: Trace) -> None:
    print("SPIN")
    rows = spin_rows(trace)
    if not rows:
        print("  no Spinning Up cast")
        return

    def share(shares, role, key):
        return f"{shares[role][key] * 100:3.0f}%" if role in shares else "   -"

    for row in rows:
        gap = row["dealt_inside"] - row["dealt_before"]
        print(f"  {clock(row['t'])} {row['phase']:4} window {SPIN_WINDOW_MS / 1000:.1f} s:"
              f" raid dealt {row['dealt_inside']:,} against {row['dealt_before']:,} in the 14.5 s"
              f" before ({gap:+,})")
        print("            " + "  ".join(
            f"{role} moving {share(row['inside'], role, 'moving')}"
            f"/{share(row['before'], role, 'moving')}"
            f" casting {share(row['inside'], role, 'casting')}"
            f"/{share(row['before'], role, 'casting')}"
            for role in ROLES if role in row["inside"]))
        melee = row["melee_in_range"] / row["melee_rows"] * 100 if row["melee_rows"] else 0.0
        print(f"            melee within {MELEE_RANGE:.1f} yd of VX-001 {melee:3.0f}% of the window;"
              f" fire {row['fire'] // 1000}k; mines on healers {row['heal_mines'] // 1000}k;"
              f" beam ticks {row['beam']},"
              f" {row['boundary']} inside {BARRAGE_BOUNDARY:.1f} yd of VX-001; {len(row['deaths'])} dead"
              + (f" ({', '.join(row['deaths'])})" if row["deaths"] else ""))
        hp = ("    -" if row["hp_before"] is None or row["hp_after"] is None
              else f"{row['hp_before']:.0f} -> {row['hp_after']:.0f}")
        moved = "   -" if row["heal_moving"] is None else f"{row['heal_moving'] * 100:3.0f}%"
        print(f"            the 15 s after: raid hp {hp}, taken {row['taken']:,},"
              f" healed {row['healed']:,}, healers moving {moved},"
              f" formation {row['legs']} legs / {row['yards']:.0f} yd")
    print("\n  'inside/before' is the window against the 14.5 s before it")


# ----------------------------------------------------------------------------------------------- fire

def slot_point(slot_notes: list[dict], guid: int, when: int):
    """The `(x, y)` the bot's last `mimiron.slot` note at or before `when` named, or None."""
    point = None
    for rec in slot_notes:
        if rec["t"] > when:
            break
        if rec.get("g") == guid:
            match = SLOT.match(str(rec.get("txt", "")))
            point = (float(match.group(4)), float(match.group(5))) if match else None
    return point


def cast_cuts(trace: Trace) -> list[tuple[int, int, bool, int]]:
    cuts = []
    last: dict[tuple[int, bool], int] = {}
    for rec in sorted(notes(trace, "mimiron.castcut"), key=lambda rec: rec["t"]):
        words = str(rec.get("txt", "")).split()
        spray = "spray" in words[1:]
        key = (rec.get("g"), spray)
        previous = last.get(key)
        last[key] = rec["t"]
        if previous is not None and rec["t"] - previous < CAST_CUT_REPEAT_MS:
            continue
        cuts.append((rec["t"], int(words[0]) if words and words[0].isdigit() else 0, spray, rec.get("g")))
    return cuts


def fire_rows(trace: Trace) -> dict[str, dict]:
    """Per phase: fire dodges against the Flames ticks behind them, where the dodges went relative to the
    bot's target, the ladder's fallbacks, the casts cut for the dodge, the formation legs
    `mimiron.approach` named, and Flames damage by role."""
    roster = roster_guids(trace)
    spans = phases(trace)
    samples = Samples(trace)
    flames = guids_of_entry(trace, NPC_FLAMES_SPREAD)

    def blank() -> dict:
        return {"dodges": 0, "burned": 0, "full_unburned": 0, "judged": 0, "farther": 0, "closer": 0,
                "fallbacks": 0, "fallback_legs": 0, "fallback_burning": 0, "cuts": collections.Counter(),
                "approach": collections.Counter(), "detour_extra": [], "fire": collections.Counter(),
                "wedge_judged": 0, "wedge_half": 0}

    rows: dict[str, dict] = collections.defaultdict(blank)
    slots = wedge_slots(trace)
    vx = guids_of_entry(trace, NPC_VX001)

    ticks: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("sp") == SPELL_FLAMES and rec.get("d") in roster:
            ticks[rec["d"]].append(rec["t"])
            rows[phase_at(spans, rec["t"])]["fire"][trace.role(rec["d"])] += rec.get("a", 0)

    moves = accepted_moves(trace)
    for guid, recs in moves.items():
        last = None
        for rec in recs:
            if rec.get("by") != FLAMES_DODGE:
                continue
            if last is not None and rec["t"] - last < DODGE_GAP_MS:
                last = rec["t"]
                continue
            last = rec["t"]

            row = rows[phase_at(spans, rec["t"])]
            row["dodges"] += 1
            stamps = ticks.get(guid, [])
            index = bisect.bisect_right(stamps, rec["t"]) - 1
            burned = index >= 0 and rec["t"] - stamps[index] <= BURNED_LOOKBACK_MS
            row["burned"] += int(burned)

            units = samples.before(rec["t"])
            me = units.get(guid)
            if not me:
                continue
            if not burned and me[5] >= 90.0:
                row["full_unburned"] += 1
            boss = next((units[unit] for unit in vx if unit in units), None)
            if boss and trace.role(guid) in ("melee", "tank") and phase_at(spans, rec["t"]) == "P2":
                centre = wedge_centre(slots, units, boss, rec["t"])
                if centre is not None:
                    row["wedge_judged"] += 1
                    row["wedge_half"] += int(on_wedge_half((rec["x"], rec["y"]), boss, centre))
            target = units.get(me[7]) if len(me) > 7 and me[7] else None
            if not target:
                continue
            was = dist2((me[1], me[2]), (target[1], target[2]))
            now = dist2((rec["x"], rec["y"]), (target[1], target[2]))
            row["judged"] += 1
            row["farther"] += int(now - was > 1.0)
            row["closer"] += int(was - now > 1.0)

    for rec in notes(trace, "mimiron.flee"):
        text = str(rec.get("txt", "")).split()
        if len(text) < 2 or not text[0].startswith("flames+") or text[1] != "fallback":
            continue
        row = rows[phase_at(spans, rec["t"])]
        row["fallbacks"] += 1
        leg = next((m for m in moves.get(rec.get("g"), []) if m.get("by") == FLAMES_DODGE
                    and abs(m["t"] - rec["t"]) <= NOTE_MOVE_MS), None)
        if not leg:
            continue
        row["fallback_legs"] += 1
        units = samples.before(leg["t"] + 1)
        row["fallback_burning"] += int(any(dist2((leg["x"], leg["y"]), (unit[1], unit[2])) < FLAMES_BURN_RADIUS
                                           for guid, unit in units.items() if guid in flames and living(unit)))

    for when, spell, spray, _ in cast_cuts(trace):
        if not spray:
            rows[phase_at(spans, when)]["cuts"][trace.spell(spell)] += 1

    slot_notes = notes(trace, "mimiron.slot")
    for rec in notes(trace, "mimiron.approach"):
        kind = str(rec.get("txt", "")).split(" ")[0]
        row = rows[phase_at(spans, rec["t"])]
        row["approach"][kind] += 1
        if kind != "detour":
            continue

        guid = rec.get("g")
        leg = next((m for m in moves.get(guid, []) if m.get("by") == FORMATION
                    and abs(m["t"] - rec["t"]) <= NOTE_MOVE_MS), None)
        me = samples.before(rec["t"]).get(guid)
        slot = slot_point(slot_notes, guid, rec["t"])
        if leg and me and slot:
            here, waypoint = (me[1], me[2]), (leg["x"], leg["y"])
            row["detour_extra"].append(dist2(here, waypoint) + dist2(waypoint, slot) - dist2(here, slot))
    return rows


def show_fire(trace: Trace) -> None:
    print("FIRE")
    rows = fire_rows(trace)
    order = [label for _, _, label in phases(trace) if label in rows]
    if not order:
        print("  no fire dodge, formation detour or Flames tick")
        return

    for label in order:
        row = rows[label]
        dodges = row["dodges"]
        burned = f"{row['burned'] / dodges * 100:.0f}%" if dodges else "-"
        print(f"  {label:4} dodges {dodges}: burned in the {BURNED_LOOKBACK_MS / 1000:.0f} s before {burned},"
              f" unburned at >=90% hp {row['full_unburned']};"
              f" ended farther from target {row['farther']}, closer {row['closer']} of {row['judged']}")
        if row["fallbacks"] or row["cuts"]:
            cuts = ", ".join(f"{spell} {count}" for spell, count in row["cuts"].most_common())
            print(f"       fallbacks {row['fallbacks']}, {row['fallback_burning']} of {row['fallback_legs']} legs"
                  f" ended in a burn; casts cut for the dodge: {cuts or 'none'}")
        if row["wedge_judged"]:
            print(f"       melee and tank dodges ending on the wedge's half of VX-001 {row['wedge_half']}"
                  f" of {row['wedge_judged']}")
        extra = sorted(row["detour_extra"])
        detour = (f" (extra median {statistics.median(extra):.1f} yd, max {extra[-1]:.1f})" if extra else "")
        kinds = ", ".join(f"{kind} {count}" for kind, count in sorted(row["approach"].items()))
        print(f"       formation legs: {kinds or 'none noted'}{detour}")
        fire = row["fire"]
        print(f"       Flames {sum(fire.values()) // 1000}k: "
              + "  ".join(f"{role} {fire[role] // 1000}k" for role in ROLES if fire[role]))
    print(f"\n  'burned' means a Flames tick on the bot inside {BURNED_LOOKBACK_MS / 1000:.0f} s before the dodge;"
          " legs within 1 yd of where they started count neither way; a fallback leg ended in a burn when it"
          f" stopped within {FLAMES_BURN_RADIUS:.1f} yd of a live Flames (Spread)")


# -------------------------------------------------------------------------------------------- handover

def handover_rows(trace: Trace) -> list[dict]:
    """One row per phase 1 to 2 handover: when each step started, the hold band picked, how far the bots
    stood from the room centre, which bots were on a phase 2 slot when phase 2 began, bot healer mana
    across it, the drinks that went out, the raid's Flames damage and deaths. A human is left out of
    the positions and the mana: the handover never moves him."""
    spans = phases(trace)
    roster = roster_guids(trace)
    bots = roster - trace.humans
    samples = Samples(trace)
    slot_notes = notes(trace, "mimiron.slot")
    rows = []
    for index, (_, p1_end, label) in enumerate(spans):
        # A blip of the phase latch splits phase 1 into P1, Z, P1b: the handover follows the last part.
        if not label.startswith("P1"):
            continue
        after = next(((start, name) for start, _, name in spans[index + 1:] if name.startswith("P")), None)
        if not after or after[1] != "P2":
            continue
        low, high = p1_end, after[0]

        steps: dict[str, int] = {}
        for rec in notes(trace, "mimiron.handover"):
            value = str(rec.get("txt", ""))
            if low <= rec["t"] <= high and value in HANDOVER_STEPS:
                steps.setdefault(value, rec["t"])
        hold = next((str(rec.get("txt", "")) for rec in notes(trace, "mimiron.hold") if low <= rec["t"] <= high),
                    None)

        def spread(when: int) -> tuple[float, float] | None:
            units = samples.before(when)
            far = sorted(dist2((row[1], row[2]), ROOM_CENTRE) for guid, row in units.items()
                         if guid in bots and living(row))
            return (statistics.median(far), far[-1]) if far else None

        walk_in = steps.get("3", high - WALK_IN_LEAD_MS)
        at_p2 = samples.before(high)
        living_at_p2 = [guid for guid, row in at_p2.items() if guid in bots and living(row)]
        # Only slots handed out in the handover: a phase 1 one left standing is no phase 2 slot.
        handed = [rec for rec in slot_notes if low <= rec["t"] <= high]
        slotted = on_slot = 0
        for guid in living_at_p2:
            last = next((str(rec.get("txt", "")) for rec in reversed(handed) if rec.get("g") == guid), "")
            point = slot_point(handed, guid, high)
            if point is None or last.startswith("hmhold"):
                continue
            slotted += 1
            on_slot += int(dist2((at_p2[guid][1], at_p2[guid][2]), point) <= SPREAD_TOLERANCE)

        start_units = samples.before(low)
        mana = [(start_units[guid][6], at_p2[guid][6]) for guid in sorted(bots)
                if trace.role(guid) == "heal" and guid in start_units and guid in at_p2]
        drinks = [(trace.name(rec["g"]), (rec["t"] - low) / 1000.0) for rec in trace.of("act")
                  if rec.get("a") in ("drink", "eat") and rec.get("vd") == "OK" and low <= rec["t"] < high]
        fire = sum(rec.get("a", 0) for rec in trace.of("dmg")
                   if rec.get("sp") == SPELL_FLAMES and rec.get("d") in roster and low <= rec["t"] < high)
        dead = [rec for rec in combat_deaths(trace) if low <= rec["t"] < high]

        rows.append({"span": (low, high), "steps": steps, "hold": hold,
                     "spread": {"P1 end": spread(low), "+10 s": spread(low + 10000),
                                "walk in": spread(walk_in), "P2": spread(high)},
                     "living": len(living_at_p2), "slotted": slotted, "on_slot": on_slot,
                     "mana": mana, "drinks": drinks, "fire": fire, "dead": dead})
    return rows


def show_handover(trace: Trace) -> None:
    print("HANDOVER")
    rows = handover_rows(trace)
    if not rows:
        print("  no phase 1 to 2 handover in this pull")
        return

    for row in rows:
        low, high = row["span"]
        print(f"  {clock(low)} .. {clock(high)}  {(high - low) / 1000:.1f} s")
        if row["steps"]:
            print("    steps: " + ", ".join(
                f"{HANDOVER_STEPS[value]} +{(when - low) / 1000:.1f} s" for value, when in sorted(
                    row["steps"].items(), key=lambda item: item[1]))
                  + (f"  (walk in {(high - row['steps']['3']) / 1000:.1f} s before P2)" if "3" in row["steps"] else ""))
            print(f"    hold band: {row['hold'] or 'not noted'}")
        else:
            print("    no steps: not Firefighter, or a build without the handover hold")
        print("    bots from the room centre, median/max yd: " + ", ".join(
            f"{name} {cell[0]:.0f}/{cell[1]:.0f}" for name, cell in row["spread"].items() if cell))
        print(f"    on a phase 2 slot at P2: {row['on_slot']} of {row['living']} living bots"
              f" ({row['slotted']} with a slot)")
        if row["mana"]:
            print("    healer mana: " + "/".join(f"{before:.0f}" for before, _ in row["mana"]) + " -> "
                  + "/".join(f"{after:.0f}" for _, after in row["mana"]))
        print(f"    drinks {len(row['drinks'])}: "
              + (", ".join(f"{name} +{when:.1f}" for name, when in row["drinks"]) or "none"))
        print(f"    Flames {row['fire'] // 1000}k, {len(row['dead'])} dead")


def seed_landings(trace: Trace) -> list[tuple[int, float, float]]:
    first = {guid: samples[0] for guid, samples in
             track(trace, guids_of_entry(trace, NPC_FLAMES_INITIAL)).items() if samples}
    return sorted(first.values())


def live_flames(units: dict[int, list], flames: set[int]) -> list[tuple[int, float, float]]:
    return [(guid, row[1], row[2]) for guid, row in units.items() if guid in flames and living(row)]


def pocket_rows(trace: Trace) -> list[dict]:
    spans = phases(trace)
    roster = roster_guids(trace)
    bots = roster - trace.humans
    samples = Samples(trace)
    flames = guids_of_entry(trace, NPC_FLAMES_SPREAD)
    born = {guid: samples[0][0] for guid, samples in track(trace, flames, cols=("t",)).items() if samples}
    landings = seed_landings(trace)
    tank_spots = [rec["t"] for rec in notes(trace, "mimiron.tankspot")]

    def in_pocket(units: dict[int, list], pocket) -> tuple[int, int]:
        alive = [row for guid, row in units.items() if guid in bots and living(row)]
        return sum(dist2((row[1], row[2]), pocket) <= POCKET_REACH for row in alive), len(alive)

    def fire_on_raid(low: int, high: int) -> int:
        return sum(rec.get("a", 0) for rec in trace.of("dmg")
                   if rec.get("sp") == SPELL_FLAMES and rec.get("d") in roster and low <= rec["t"] < high)

    rows = []
    for index, (low, high, label) in enumerate(spans):
        if not label.startswith("H") or any(name.startswith("P4") for _, _, name in spans[:index]):
            continue
        before = next((name for _, _, name in reversed(spans[:index]) if name.startswith("P")), "")
        after = next(((start, name) for start, _, name in spans[index + 1:] if name.startswith("P")), None)
        if before[:2] not in ("P2", "P3") or not after:
            continue

        steps: dict[str, int] = {}
        for rec in notes(trace, "mimiron.handover"):
            value = str(rec.get("txt", ""))
            if low <= rec["t"] <= high and value in (POCKET_STEP, WALK_IN_STEP):
                steps.setdefault(value, rec["t"])
        picked = None
        if POCKET_STEP in steps:
            picked = next((POCKET_NOTE.match(str(rec.get("txt", "")))
                           for rec in reversed(notes(trace, "mimiron.pocket")) if rec["t"] <= steps[POCKET_STEP]),
                          None)
        pocket = (float(picked.group(1)), float(picked.group(2))) if picked else None
        seed_wait = next((rec["t"] for rec in notes(trace, "mimiron.seedwait")
                          if low <= rec["t"] <= high and str(rec.get("txt", "")) == "1"), None)

        seeds = []
        for when, x, y in landings:
            if not low <= when < high:
                continue
            seed = {"at": when - low, "centre": dist2((x, y), ROOM_CENTRE), "pocket": None, "bots": None}
            if pocket:
                seed["pocket"] = dist2((x, y), pocket)
                seed["bots"] = in_pocket(samples.before(when), pocket)
            seeds.append(seed)

        walk_in = steps.get(WALK_IN_STEP, high)
        opening = live_flames(samples.before(after[0]), flames)
        near = [guid for guid, x, y in opening if dist2((x, y), ROOM_CENTRE) <= CENTRE_CLEAR]
        rows.append({"span": (low, high), "label": label, "next": after[1][:2], "steps": steps,
                     "pocket": pocket, "picked_fire": int(picked.group(3)) if picked else None,
                     "seed_wait": seed_wait - low if seed_wait is not None else None,
                     "at_walk_in": in_pocket(samples.before(walk_in), pocket) if pocket else None,
                     "seeds": seeds, "centre_fire": len(near), "live_fire": len(opening),
                     "centre_laid": sum(born.get(guid, 0) >= low for guid in near),
                     "fire": fire_on_raid(low, high),
                     "fire_after": fire_on_raid(after[0], after[0] + NEXT_PHASE_FIRE_MS),
                     "tank_spot_moves": sum(after[0] <= when < after[0] + NEXT_PHASE_FIRE_MS
                                            for when in tank_spots)})
    return rows


def show_pocket(trace: Trace) -> None:
    print("POCKET")
    rows = pocket_rows(trace)
    if not rows:
        print("  no phase 2 to 3 or phase 3 to 4 handover in this pull")
        return

    for row in rows:
        low, high = row["span"]
        print(f"  {row['label']:3} {clock(low)} .. {clock(high)}  {(high - low) / 1000:.1f} s  (to {row['next']})")
        steps = row["steps"]
        if steps:
            print("    steps: " + ", ".join(
                f"{'pocket' if value == POCKET_STEP else 'walk in'} +{(when - low) / 1000:.1f} s"
                for value, when in sorted(steps.items(), key=lambda item: item[1])))
        else:
            print("    no pocket step: not Firefighter, adds alive throughout, or a build without the pocket")
        if row["seed_wait"] is not None:
            print(f"    held past the walk in cue from +{row['seed_wait'] / 1000:.1f} s for a seed wave due")
        if row["pocket"]:
            x, y = row["pocket"]
            print(f"    pocket {x:.0f},{y:.0f}, {row['picked_fire']} fire at the pick; bots in it at the walk in"
                  f" {row['at_walk_in'][0]} of {row['at_walk_in'][1]}")
        for seed in row["seeds"]:
            where = f"{seed['centre']:.0f} yd from the centre"
            if seed["pocket"] is not None:
                inside, alive = seed["bots"]
                where += (f", {seed['pocket']:.0f} yd from the pocket"
                          f" ({'in' if seed['pocket'] <= POCKET_REACH else 'out'}; bots in it {inside} of {alive})")
            print(f"    seed +{seed['at'] / 1000:.1f} s: {where}")
        if not row["seeds"]:
            print("    no seed landed in the handover")
        print(f"    live Flames as {row['next']} opened: {row['centre_fire']} of {row['live_fire']} within"
              f" {CENTRE_CLEAR:.0f} yd of the centre, {row['centre_laid']} of those laid in the handover")
        moves = f"; phase 4 tank spot moves {row['tank_spot_moves']}" if row["next"] == "P4" else ""
        print(f"    Flames on the raid {row['fire'] // 1000}k in the handover, {row['fire_after'] // 1000}k in"
              f" {row['next']}'s first {NEXT_PHASE_FIRE_MS // 1000} s{moves}")
    print(f"\n  a seed is in the pocket within {POCKET_REACH:.0f} yd of it, and so is a bot")


def opening_rows(trace: Trace) -> dict | None:
    spans = phases(trace)
    p1 = span_of(spans, "P1")
    if not p1:
        return None

    roster = roster_guids(trace)
    bots = roster - trace.humans
    samples = Samples(trace)

    def alive(units: dict[int, list]) -> list[list]:
        return [row for guid, row in units.items() if guid in bots and living(row)]

    def near(units: dict[int, list], point, reach: float) -> tuple[int, int]:
        rows = alive(units)
        return sum(dist2((row[1], row[2]), point) <= reach for row in rows), len(rows)

    steps: dict[str, int] = {}
    for rec in notes(trace, "mimiron.handover"):
        value = str(rec.get("txt", ""))
        if rec["t"] < p1[0] and value in (POCKET_STEP, OPENING_STEP):
            steps.setdefault(value, rec["t"])

    landings = [seed for seed in seed_landings(trace) if seed[0] < p1[1]]
    wave = [seed for seed in landings if seed[0] - landings[0][0] <= WAVE_MS] if landings else []
    first = wave[0][0] if wave else None

    left: list[int] = []
    if first is not None:
        start = bisect.bisect_left(samples.stamps, first)
        inside = {guid for guid, row in samples.before(first).items()
                  if guid in bots and living(row) and dist2((row[1], row[2]), POCKET_NORTH) <= POCKET_REACH}
        for index in range(start, len(samples.stamps)):
            if not inside or samples.stamps[index] >= p1[1]:
                break
            for guid, row in samples.rows(index).items():
                if guid in inside and dist2((row[1], row[2]), POCKET_NORTH) > POCKET_REACH:
                    left.append(samples.stamps[index] - first)
                    inside.discard(guid)

    mk = track(trace, guids_of_entry(trace, NPC_LEVIATHAN_MKII), cols=("t", "x", "y", "target"))
    rows = next(iter(mk.values()), [])
    victim = next(((when, target) for when, _, _, target in rows if when > 0 and target in roster), None)
    at_spot = next((when for when, x, y, _ in rows
                    if when > 0 and dist2((x, y), PHASE1_TANK_SPOT) <= TANK_SPOT_REACH), None)

    def fire(low: int, high: int) -> int:
        return sum(rec.get("a", 0) for rec in trace.of("dmg")
                   if rec.get("sp") == SPELL_FLAMES and rec.get("d") in roster and low <= rec["t"] < high)

    pre = samples.before(-1) if samples.stamps and samples.stamps[0] < 0 else None
    return {"p1": p1, "steps": steps,
            "pre": near(pre, POCKET_NORTH, POCKET_REACH) if pre else None,
            "wave": [(when, dist2((x, y), POCKET_NORTH)) for when, x, y in wave],
            "at_seed": near(samples.before(first), POCKET_NORTH, POCKET_REACH) if first is not None else None,
            "left": left,
            "victim": (victim[0], trace.role(victim[1])) if victim else None, "at_spot": at_spot,
            "west": (near(samples.before(p1[0]), PHASE1_TANK_SPOT, WEST_REACH),
                     near(samples.before(p1[0] + WEST_LATER_MS), PHASE1_TANK_SPOT, WEST_REACH)),
            "fire_open": fire(0, OPENING_FIRE_MS), "fire_p1": fire(0, p1[1]),
            "fire_dead": sum(killing_spell(death) == SPELL_FLAMES
                             for death in combat_deaths(trace) if death["t"] < p1[1])}


def show_opening(trace: Trace) -> None:
    print("OPENING")
    row = opening_rows(trace)
    if not row:
        print("  no phase 1 in this pull")
        return

    def count(cell) -> str:
        return f"{cell[0]} of {cell[1]}" if cell else "no pre-roll"

    print(f"  in the north pocket before the pull {count(row['pre'])}")
    names = {POCKET_STEP: "pocket", OPENING_STEP: "walk to phase 1"}
    steps = sorted(row["steps"].items(), key=lambda item: item[1])
    print("  steps: " + (", ".join(f"{names[value]} +{when / 1000:.1f} s" for value, when in steps)
                         or "none: not Firefighter, or a build without the opening pocket"))
    if row["wave"]:
        first = row["wave"][0][0]
        inside = sum(gap <= POCKET_REACH for _, gap in row["wave"])
        print(f"  first wave +{first / 1000:.1f} s: {inside} of {len(row['wave'])} seeds in the pocket ("
              + ", ".join(f"{gap:.0f}" for _, gap in row["wave"]) + f" yd off it); bots in it {count(row['at_seed'])}")
        if row["left"]:
            print(f"  left the pocket: {len(row['left'])} bots, median +{statistics.median(row['left']) / 1000:.1f} s"
                  " after the first seed")
    else:
        print("  no seed before phase 1 ended: not Firefighter")
    low, high = row["p1"]
    victim = (f"first on a {row['victim'][1]} at +{row['victim'][0] / 1000:.1f} s" if row["victim"]
              else "no roster target")
    spot = f"+{row['at_spot'] / 1000:.1f} s" if row["at_spot"] is not None else "never"
    print(f"  MK II up +{low / 1000:.1f} s, {victim}; at the tank spot {spot}")
    wake, later = row["west"]
    print(f"  bots within {WEST_REACH:.0f} yd of the tank spot: {count(wake)} at the wake,"
          f" {count(later)} {WEST_LATER_MS // 1000} s later")
    print(f"  Flames on the raid {row['fire_open'] // 1000}k in the first {OPENING_FIRE_MS // 1000} s,"
          f" {row['fire_p1'] // 1000}k to phase 1's end at {clock(high)}; {row['fire_dead']} Flames deaths")
    print(f"\n  a seed or bot is in the pocket within {POCKET_REACH:.0f} yd of {POCKET_NORTH[0]:.0f},"
          f"{POCKET_NORTH[1]:.0f}")


# ------------------------------------------------------------------------------------------------ mines

def off_segment(start, end, point) -> float:
    """Ground distance from `point` to the walk from `start` to `end`."""
    dx, dy = end[0] - start[0], end[1] - start[1]
    length_sq = dx * dx + dy * dy
    along = 0.0 if length_sq <= 0 else ((point[0] - start[0]) * dx + (point[1] - start[1]) * dy) / length_sq
    along = min(1.0, max(0.0, along))
    return dist2(point, (start[0] + along * dx, start[1] + along * dy))


def mine_mover(recs: list[dict], stamps: list[int], when: int, row) -> str:
    """What was moving the bot when a mine hit it: its last accepted leg if recent, else standing."""
    if not row or not moving(row):
        return STANDING
    index = bisect.bisect_right(stamps, when) - 1
    if index >= 0 and when - recs[index]["t"] <= MINE_MOVER_MS:
        return recs[index].get("by", "?")
    return OLDER_LEG


def mine_group(trace: Trace, guid: int) -> str:
    return "melee" if trace.role(guid) in ("melee", "tank") else "ranged"


def barrage_band(sweeps: list[dict], stamps: list[int], when: int, spot) -> str:
    index = bisect.bisect_right(stamps, when) - 1
    if index < 0 or when - stamps[index] > SWEEP_STALE_MS:
        return "none"
    sweep = sweeps[index]
    two_pi = 2 * math.pi
    bearing = math.atan2(spot[1] - sweep["y"], spot[0] - sweep["x"])
    cw = (sweep["lead"] - bearing) % two_pi
    grown = min(sweep["sweep"], two_pi - 2 * BARRAGE_CLEARANCE)
    return "clear" if grown + BARRAGE_CLEARANCE < cw < two_pi - BARRAGE_CLEARANCE else "band"


def mine_rows(trace: Trace) -> dict[str, dict]:
    """Per phase: Proximity Mine hits, damage and kills by what was moving the bot, per mover the
    accepted legs whose straight line passed a live mine, passed two or more, or ended beside one, and
    the mine steps with how many began at the trigger radius or farther from the nearest live mine. The
    line is what the bots screen; the walk follows the navmesh and can stray off it."""
    roster = roster_guids(trace)
    spans = phases(trace)
    samples = Samples(trace)
    mine_guids = guids_of_entry(trace, NPC_PROXIMITY_MINE)
    moves = accepted_moves(trace)
    stamps = {guid: [rec["t"] for rec in recs] for guid, recs in moves.items()}
    sweeps = sorted((rec for rec in trace.of("haz") if rec.get("shape") == "sweep"), key=lambda rec: rec["t"])
    sweep_stamps = [rec["t"] for rec in sweeps]

    def blank() -> dict:
        return {"hits": collections.Counter(), "damage": collections.Counter(), "kills": collections.Counter(),
                "legs": collections.defaultdict(lambda: [0, 0, 0, 0]), "steps": [0, 0, 0],
                "underfoot": collections.Counter()}

    rows: dict[str, dict] = collections.defaultdict(blank)

    def mover(guid: int, when: int) -> str:
        return mine_mover(moves.get(guid, []), stamps.get(guid, []), when, samples.before(when).get(guid))

    for rec in trace.of("dmg"):
        if rec.get("sp") in SPELL_MINE_EXPLOSIONS and rec.get("d") in roster:
            row = rows[phase_at(spans, rec["t"])]
            by = mover(rec["d"], rec["t"])
            row["hits"][by] += 1
            row["damage"][by] += rec.get("a", 0)
            if by != STANDING:
                continue
            me = samples.before(rec["t"] - MINE_LOOKBACK_MS).get(rec["d"])
            mine = samples.before(rec["t"]).get(rec.get("s"))
            if not me or not mine:
                continue
            group = mine_group(trace, rec["d"])
            reach = MINE_UNDERFOOT if group == "melee" else MINE_TRIGGER
            if dist2((me[1], me[2]), (mine[1], mine[2])) < reach:
                row["underfoot"][(group, barrage_band(sweeps, sweep_stamps, rec["t"], (me[1], me[2])))] += 1

    for rec in combat_deaths(trace):
        if rec.get("g") in roster and trace.entries.get(rec.get("killer")) == NPC_PROXIMITY_MINE:
            rows[phase_at(spans, rec["t"])]["kills"][mover(rec["g"], rec["t"])] += 1

    for guid, recs in moves.items():
        for rec in recs:
            units = samples.before(rec["t"])
            me = units.get(guid)
            if not me or not living(me):
                continue
            start, end = (me[1], me[2]), (rec["x"], rec["y"])
            mines = [(row[1], row[2]) for key, row in units.items() if key in mine_guids and living(row)]
            if rec.get("by") == MINE_STEP and mines:
                steps = rows[phase_at(spans, rec["t"])]["steps"]
                steps[0] += 1
                steps[1] += int(min(dist2(start, m) for m in mines) >= MINE_TRIGGER)
                steps[2] += int(mine_group(trace, guid) == "melee")
            if dist2(start, end) < 1.0:
                continue
            # Mines the bot already stands by are left out, as the bots' own leg test does.
            passed = [m for m in mines if dist2(start, m) >= MINE_LEG_CLEARANCE
                      and off_segment(start, end, m) < MINE_LEG_CLEARANCE]
            tally = rows[phase_at(spans, rec["t"])]["legs"][rec.get("by", "?")]
            tally[0] += 1
            tally[1] += int(len(passed) >= 1)
            tally[2] += int(len(passed) >= 2)
            tally[3] += int(any(dist2(end, m) < MINE_CLEARANCE for m in mines))
    return rows


def show_mines(trace: Trace) -> None:
    print("MINES")
    rows = mine_rows(trace)
    order = [label for _, _, label in phases(trace) if label in rows]
    shown = False
    for label in order:
        row = rows[label]
        legs = {by: tally for by, tally in row["legs"].items() if tally[1] or tally[3]}
        if not row["hits"] and not legs and not row["steps"][0]:
            continue
        shown = True
        total = sum(row["damage"].values())
        print(f"  {label:4} hits {sum(row['hits'].values())} for {total // 1000}k,"
              f" killing blows {sum(row['kills'].values())}; mine steps {row['steps'][0]} (melee"
              f" {row['steps'][2]}), {row['steps'][1]} of them from {MINE_TRIGGER:.1f} yd or farther")
        for by, count in row["hits"].most_common():
            kills = f", {row['kills'][by]} killed" if row["kills"][by] else ""
            print(f"       {by:44} {count:3} hits {row['damage'][by] // 1000:4}k{kills}")
        underfoot = row["underfoot"]
        if underfoot:
            parts = [f"{group} {sum(n for (g, _), n in underfoot.items() if g == group)}"
                     f" (barrage band {underfoot[(group, 'band')]}, clear of it {underfoot[(group, 'clear')]})"
                     for group in ("ranged", "melee")]
            print(f"       standing inside the dodge radius: {', '.join(parts)}")
        for by, (count, over, over2, ends) in sorted(legs.items()):
            print(f"       legs {by:39} {over:3} of {count:4} passed a mine, {over2} two or more,"
                  f" {ends} ended beside one")
    if not shown:
        print("  no mine hit and no leg past a live mine")
        return
    print(f"\n  'passed' is the straight line within {MINE_LEG_CLEARANCE:.1f} yd of a live mine the bot did not"
          f" start beside; 'beside' is within {MINE_CLEARANCE:.1f} yd; a hit belongs to the bot's last leg"
          f" when it is moving and the leg is under {MINE_MOVER_MS / 1000:.0f} s old; a mine step's distance is"
          f" ground distance to the nearest live mine in the snapshot before it; a standing hit is inside the"
          f" dodge radius when the bot stood within {MINE_TRIGGER:.1f} yd (melee and tanks {MINE_UNDERFOOT:.1f})"
          f" of that mine {MINE_LOOKBACK_MS / 1000:.1f} s before, and the band is the barrage's swept band then")


# ------------------------------------------------------------------------------------------------- p3

def spray_lanes(units: dict[int, list], firebot: int, flames: set[int]) -> list[tuple[float, float, float]]:
    """`(x, y, facing)` of each line this fire bot can spray down next, as the C++ hazard read builds them:
    its live facing, and the lane toward its nearest spread flame from where its walk there stops."""
    row = units.get(firebot)
    if not row or not living(row):
        return []

    lanes = [(row[1], row[2], row[4])]
    here = (row[1], row[2])
    near = min(((unit[1], unit[2]) for guid, unit in units.items() if guid in flames and living(unit)),
               key=lambda spot: dist2(spot, here), default=None)
    if near is not None:
        facing = math.atan2(near[1] - here[1], near[0] - here[0])
        walk = max(dist2(near, here) - SPRAY_REACH, 0.0)
        lanes.append((here[0] + walk * math.cos(facing), here[1] + walk * math.sin(facing), facing))
    return lanes


def in_spray_lane(lane: tuple[float, float, float], point) -> bool:
    dx, dy = point[0] - lane[0], point[1] - lane[1]
    ahead = dx * math.cos(lane[2]) + dy * math.sin(lane[2])
    side = dy * math.cos(lane[2]) - dx * math.sin(lane[2])
    return 0.0 <= ahead < SPRAY_LENGTH and abs(side) < SPRAY_HALF_WIDTH


def core_ledger(trace: Trace, low: int, high: int) -> dict:
    """Magnetic Cores from `mimiron.corestep`: taken, spent, never spent, how long each sat in the bags
    before it went down (first in, first out per carrier), and how many a chain spent."""
    bags: dict[int, collections.deque] = collections.defaultdict(collections.deque)
    held: list[int] = []
    looted = used = chained = 0
    for rec in notes(trace, "mimiron.corestep"):
        if not low <= rec["t"] < high:
            continue
        step = str(rec.get("txt", ""))
        if step in ("loot", "loot-second"):
            looted += 1
            bags[rec.get("g")].append(rec["t"])
        elif step == "use":
            used += 1
            if bags[rec.get("g")]:
                held.append(rec["t"] - bags[rec.get("g")].popleft())
        elif step == "chain":
            chained += 1
    return {"looted": looted, "used": used, "lost": looted - used, "held": held, "chained": chained}


def p3_rows(trace: Trace) -> dict:
    """Phase 3: how long each Emergency Fire Bot lived and how much of the raid shot it, what Water Spray
    cost, and how much faster the Aerial Command Unit dies on the floor than in the air."""
    span = span_of(phases(trace), "P3")
    if not span:
        return {}

    low, high = span
    roster = roster_guids(trace)
    samples = Samples(trace)
    bots = guids_of_entry(trace, NPC_EMERGENCY_FIRE_BOT)
    assaults = guids_of_entry(trace, NPC_ASSAULT_BOT)
    junk = guids_of_entry(trace, NPC_JUNK_BOT)
    acu = guids_of_entry(trace, NPC_AERIAL_COMMAND_UNIT)

    firebots: dict[int, dict] = {}
    seen_assault: dict[int, list] = {}
    alive_counts: list[int] = []
    junk_counts: list[int] = []
    acu_z: list[tuple[int, float]] = []
    bot_rows = aimed = junk_aimed = assault_aimed = 0
    for index, snap in enumerate(samples.snaps):
        when = snap["t"]
        if not low <= when < high:
            continue

        units = samples.rows(index)
        living_bots = [guid for guid in bots if guid in units and living(units[guid])]
        alive_counts.append(len(living_bots))
        for guid in living_bots:
            cell = firebots.setdefault(guid, {"first": when, "last": when, "hp": 100.0, "aimed": 0})
            cell["last"] = when
            cell["hp"] = units[guid][5]

        for guid in assaults:
            if guid in units and living(units[guid]):
                seen_assault.setdefault(guid, [when, when])[1] = when

        junk_counts.append(sum(1 for guid in junk if guid in units and living(units[guid])))
        row = next((units[guid] for guid in acu if guid in units), None)
        if row:
            acu_z.append((when, row[3]))

        for guid, unit in units.items():
            if guid not in roster or not living(unit) or guid in trace.humans:
                continue
            bot_rows += 1
            target = unit[7] if len(unit) > 7 else 0
            junk_aimed += target in junk
            assault_aimed += target in assaults
            if target in bots:
                aimed += 1
                if target in firebots:
                    firebots[target]["aimed"] += 1

    hits = [rec for rec in trace.of("dmg")
            if low <= rec["t"] < high and rec.get("d") in roster and rec.get("sp") == SPELL_WATER_SPRAY]
    spray = sum(rec.get("a", 0) for rec in hits)
    resisted = sum(rec.get("rs", 0) for rec in hits)

    frost: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("aura"):
        if rec.get("sp") in SPELL_FROST_RESISTANCE_AURA:
            frost[rec.get("d")].append(rec)

    # The lane test takes the source off the damage record: casts are not logged for every fire bot.
    flames = guids_of_entry(trace, NPC_FLAMES_SPREAD)
    on_aura = in_lane = 0
    for rec in hits:
        applied = [aura for aura in frost.get(rec["d"], []) if aura["t"] <= rec["t"]]
        if applied and not max(applied, key=lambda aura: aura["t"]).get("r"):
            on_aura += 1

        units = samples.before(rec["t"] - SPRAY_LEAD_MS)
        victim = units.get(rec["d"])
        if victim and any(in_spray_lane(lane, (victim[1], victim[2]))
                          for lane in spray_lanes(units, rec.get("s"), flames)):
            in_lane += 1

    spray_deaths = sum(1 for rec in combat_deaths(trace)
                       if low <= rec["t"] < high
                       and trace.entries.get(rec.get("killer")) == NPC_EMERGENCY_FIRE_BOT)

    # `mimiron.core` latches 1 while a core has the unit on the floor, 0 when it climbs back.
    windows: list[tuple[int, int]] = []
    start = None
    for rec in notes(trace, "mimiron.core"):
        if str(rec.get("txt", "")) == "1" and start is None:
            start = rec["t"]
        elif str(rec.get("txt", "")) == "0" and start is not None:
            windows.append((start, rec["t"]))
            start = None
    if start is not None:
        windows.append((start, high))

    def acu_hp(when: int):
        units = samples.before(when)
        row = next((units[guid] for guid in acu if guid in units), None)
        return row[5] if row else None

    def drop(begin: int, end: int) -> float:
        was, now = acu_hp(begin), acu_hp(end)
        return was - now if was is not None and now is not None else 0.0

    # Off Z, not the latch: a second core in a live window replaces the aura, that removal runs the lift-off,
    # and the unit climbs back out of reach with the new aura on, still latched.
    def floor_seconds(begin: int, end: int) -> float:
        inside = [z for when, z in acu_z if begin <= when <= end]
        if not inside:
            return 0.0

        return (end - begin) / 1000.0 * sum(1 for z in inside if z <= ACU_FLOOR_Z) / len(inside)

    uses = [rec["t"] for rec in notes(trace, "mimiron.corestep")
            if low <= rec["t"] < high and str(rec.get("txt", "")) == "use"]
    landings = [{"span": (begin, stop), "floor": floor_seconds(begin, stop),
                 "drop": drop(begin, stop),
                 "cores": sum(1 for when in uses
                              if begin - CORE_LANDING_LOOKBACK_MS <= when <= stop)}
                for begin, stop in windows]

    grounded_ms = sum(stop - begin for begin, stop in windows)
    grounded_drop = sum(drop(begin, stop) for begin, stop in windows)
    air = []
    mark = low
    for begin, stop in windows:
        air.append((mark, begin))
        mark = stop
    air.append((mark, high))

    return {
        "span": span,
        "firebots": firebots,
        "alive_mean": statistics.mean(alive_counts) if alive_counts else 0.0,
        "alive_max": max(alive_counts) if alive_counts else 0,
        "aimed_share": aimed / bot_rows if bot_rows else 0.0,
        "aimed_seconds": aimed * SAMPLE_MS / 1000.0,
        "spray": spray,
        "spray_deaths": spray_deaths,
        "spray_hits": len(hits),
        "spray_resisted": resisted / (spray + resisted) if spray + resisted else 0.0,
        "spray_on_aura": on_aura,
        "spray_in_lane": in_lane,
        "cores": core_ledger(trace, low, high),
        "landings": landings,
        "junk_seen": len(junk),
        "junk_mean": statistics.mean(junk_counts) if junk_counts else 0.0,
        "junk_max": max(junk_counts) if junk_counts else 0,
        "junk_aimed": junk_aimed,
        "assault_aimed": assault_aimed,
        "assaults": sorted((stamps[1] - stamps[0]) for stamps in seen_assault.values()),
        "coresteps": collections.Counter(
            str(rec.get("txt", "")) for rec in notes(trace, "mimiron.corestep")
            if low <= rec["t"] < high),
        "grounded": (grounded_ms, grounded_drop),
        "airborne": (sum(stop - begin for begin, stop in air),
                     sum(drop(begin, stop) for begin, stop in air)),
    }


def show_p3(trace: Trace) -> None:
    print("P3")
    rows = p3_rows(trace)
    if not rows:
        print("  no phase 3 in this pull")
        return

    low, high = rows["span"]
    print(f"  {clock(low)} .. {clock(high)}, {(high - low) / 1000:.0f} s")
    print(f"  fire bots {rows['alive_mean']:.1f} alive on average, {rows['alive_max']} at most,"
          f" {len(rows['firebots'])} seen; the raid aimed at one for {rows['aimed_seconds']:.0f}"
          f" bot-s ({rows['aimed_share'] * 100:.1f}% of the phase)")
    for guid, cell in sorted(rows["firebots"].items(), key=lambda item: item[1]["first"]):
        print(f"      {clock(cell['first'])} .. {clock(cell['last'])}"
              f"  {(cell['last'] - cell['first']) / 1000:5.1f} s  ended at {cell['hp']:3.0f}%"
              f"  aimed at {cell['aimed'] * SAMPLE_MS / 1000:5.1f} bot-s")
    print(f"  Water Spray {rows['spray']:,} into the raid, {rows['spray_deaths']} dead to a fire bot")
    if rows["spray_hits"]:
        print(f"      {rows['spray_hits']} hits, {rows['spray_resisted'] * 100:.0f}% resisted,"
              f" {rows['spray_on_aura']} on a Frost Resistance Aura holder, {rows['spray_in_lane']}"
              f" standing in a spray lane {SPRAY_LEAD_MS / 1000:.0f} s before")

    lived = rows["assaults"]
    if lived:
        print(f"  Assault Bots {len(lived)}, alive {statistics.median(lived) / 1000:.0f} s median,"
              f" {min(lived) / 1000:.0f} to {max(lived) / 1000:.0f} s")
    if rows["junk_seen"]:
        print(f"  Junk Bots {rows['junk_seen']} seen, {rows['junk_mean']:.1f} alive on average,"
              f" {rows['junk_max']} at most; the raid aimed at one for"
              f" {rows['junk_aimed'] * SAMPLE_MS / 1000:.0f} bot-s against"
              f" {rows['assault_aimed'] * SAMPLE_MS / 1000:.0f} on Assault Bots")
    if rows["coresteps"]:
        print("  core steps: " + ", ".join(f"{step} {n}" for step, n in rows["coresteps"].most_common()))
    cores = rows["cores"]
    if cores["looted"]:
        held = "/".join(f"{ms / 1000:.0f}" for ms in cores["held"]) or "-"
        print(f"  cores looted {cores['looted']}, used {cores['used']}, never spent {cores['lost']};"
              f" held {held} s before use; {cores['chained']} spent by a chain")

    for landing in rows["landings"]:
        begin, stop = landing["span"]
        print(f"      {clock(begin)} .. {clock(stop)}  {(stop - begin) / 1000:4.1f} s latched,"
              f" {landing['floor']:4.1f} s on the floor, {landing['cores']} core(s) in,"
              f" unit down {landing['drop']:.1f} points")

    floor = sum(landing["floor"] for landing in rows["landings"])
    for label, (ms, points) in (("grounded", rows["grounded"]), ("airborne", rows["airborne"])):
        rate = points / (ms / 1000.0) if ms else 0.0
        tail = f", {floor:.0f} s of it on the floor" if label == "grounded" else ""
        print(f"  {label:9} {ms / 1000:5.0f} s of the phase, unit down {points:5.1f} points"
              f" ({rate:.2f} %/s){tail}")


def junk_rows(trace: Trace) -> dict:
    span = span_of(phases(trace), "P3")
    junk = set(guids_of_entry(trace, NPC_JUNK_BOT))
    if not span or not junk:
        return {}

    low, high = span
    roster = roster_guids(trace)
    tanks = {}
    for rec in notes(trace, "mimiron.slot"):
        slot = str(rec.get("txt", "")).split(" ", 1)[0]
        if slot in ("p3tank", BOMB_TANK_SLOT) and rec["t"] < high:
            tanks.setdefault(slot, rec["g"])
    main, off = tanks.get("p3tank"), tanks.get(BOMB_TANK_SLOT)

    def who(guid) -> str:
        if not guid:
            return "none"
        if guid == main:
            return "main tank"
        if guid == off:
            return "off-tank"
        return trace.role(guid) if guid in roster else "other"

    acu = set(guids_of_entry(trace, NPC_AERIAL_COMMAND_UNIT))
    assaults = set(guids_of_entry(trace, NPC_ASSAULT_BOT))

    def kind(guid) -> str:
        if guid in junk:
            return "Junk Bot"
        if guid in acu:
            return "ACU"
        if guid in assaults:
            return "Assault Bot"
        return "other" if guid else "none"

    samples = Samples(trace)
    victims: collections.Counter = collections.Counter()
    aim: collections.Counter = collections.Counter()
    melee_ms = melee_junk_ms = 0
    alive: list[int] = []
    for snap, ms in weights(samples.snaps):
        if not low <= snap["t"] < high:
            continue
        units = {row[0]: row for row in snap.get("u", [])}
        living_junk = [units[guid] for guid in junk if guid in units and living(units[guid])]
        alive.append(len(living_junk))
        for row in living_junk:
            victims[who(row[7] if len(row) > 7 else 0)] += ms
        tank = units.get(main)
        if tank and living(tank):
            aim[kind(tank[7] if len(tank) > 7 else 0)] += ms
        for guid, row in units.items():
            if guid in roster and guid not in (main, off) and trace.role(guid) == "melee" and living(row):
                melee_ms += ms
                melee_junk_ms += ms * (len(row) > 7 and row[7] in junk)

    taken: collections.Counter = collections.Counter()
    for rec in trace.of("dmg"):
        if low <= rec["t"] < high and rec.get("s") in junk and rec.get("d") in roster:
            taken[who(rec["d"])] += rec.get("a", 0)
    dead = collections.Counter(who(rec["g"]) for rec in combat_deaths(trace)
                               if low <= rec["t"] < high and rec.get("killer") in junk)

    taunts: collections.Counter = collections.Counter()
    for rec in trace.of("cast"):
        if rec.get("s") == main and rec.get("sp") in TAUNT_SPELLS and low <= rec["t"] < high:
            row = samples.before(rec["t"]).get(rec.get("tgt"))
            taunts[(kind(rec.get("tgt")), who(row[7] if row and len(row) > 7 else 0))] += 1

    return {"span": span, "main": main, "seen": len(junk), "alive_mean": statistics.mean(alive) if alive else 0.0,
            "alive_max": max(alive, default=0), "victims": victims, "taken": taken, "dead": dead, "aim": aim,
            "taunts": taunts, "melee_junk": melee_junk_ms / melee_ms if melee_ms else None}


def show_junk(trace: Trace) -> None:
    print("JUNK BOTS")
    rows = junk_rows(trace)
    if not rows:
        print("  no phase 3 Junk Bot in this pull")
        return

    low, high = rows["span"]

    def shares(counter: collections.Counter) -> str:
        total = sum(counter.values()) or 1
        return ", ".join(f"{key} {value * 100 / total:.0f}%" for key, value in counter.most_common())

    print(f"  P3 {clock(low)} .. {clock(high)}: {rows['seen']} seen, {rows['alive_mean']:.1f} alive on average,"
          f" {rows['alive_max']} at most")
    print(f"  on: {shares(rows['victims'])}")
    taken = ", ".join(f"{key} {value // 1000}k" for key, value in rows["taken"].most_common())
    dead = ", ".join(f"{key} {count}" for key, count in rows["dead"].most_common())
    print(f"  dealt: {taken or 'nothing'}; dead to one: {dead or 'none'}")
    if rows["main"]:
        print(f"  main tank {trace.name(rows['main'])} aimed at: {shares(rows['aim']) or 'nothing'}")
        taunts = ", ".join(f"{target} off {victim} {count}" for (target, victim), count in rows["taunts"].most_common())
        print(f"  his taunts: {taunts or 'none'}")
    if rows["melee_junk"] is not None:
        print(f"  melee aimed at a Junk Bot {rows['melee_junk'] * 100:.0f}% of their living phase 3")


def siren_silences(trace: Trace, roster) -> list[tuple[int, int]]:
    spans: list[tuple[int, int]] = []
    since: dict[int, int] = {}
    for rec in sorted(trace.of("aura"), key=lambda rec: rec["t"]):
        if rec.get("sp") != SPELL_DEAFENING_SIREN or rec.get("d") not in roster:
            continue
        if not rec.get("r"):
            since.setdefault(rec["d"], rec["t"])
        elif rec["d"] in since:
            spans.append((since.pop(rec["d"]), rec["t"]))
    end = pull_end(trace)
    return spans + [(start, end) for start in since.values()]


def firebot_rows(trace: Trace) -> list[dict]:
    spans = phases(trace)
    first = next((index for index, (_, _, label) in enumerate(spans) if label == "P3"), None)
    if first is None:
        return []

    roster = roster_guids(trace)
    samples = Samples(trace)
    bots = guids_of_entry(trace, NPC_EMERGENCY_FIRE_BOT)
    hits = [rec for rec in trace.of("dmg")
            if rec.get("d") in roster and rec.get("sp") in (SPELL_FLAMES, SPELL_WATER_SPRAY)]
    spray_killed = [(rec["g"], rec["t"]) for rec in combat_deaths(trace)
                    if trace.entries.get(rec.get("killer")) == NPC_EMERGENCY_FIRE_BOT]
    spray_deaths = [when for _, when in spray_killed]
    sirens = [rec["t"] for rec in trace.of("aura")
              if rec.get("sp") == SPELL_DEAFENING_SIREN and rec.get("d") in roster and not rec.get("r")]
    silences = siren_silences(trace, roster)
    holds = [rec["t"] for rec in trace.of("veto") if rec.get("m") == FIREBOT_AOE_GUARD]
    moves = accepted_moves(trace)
    steps = [rec["t"] for recs in moves.values() for rec in recs if rec.get("by") == FIREBOT_STEP]
    sweeps = sorted(rec["t"] for rec in trace.of("haz") if rec.get("shape") == "sweep")
    windows = []
    for rec in trace.of("cast"):
        if rec.get("sp") != SPELL_SPINNING_UP:
            continue
        stop = rec["t"] + SPIN_WINDOW_MS
        swept = [when for when in sweeps if rec["t"] <= when < stop]
        windows.append((rec["t"], swept[-1] + 1 if swept else stop))
    spray_notes: dict[int, list[int]] = collections.defaultdict(list)
    stuck_notes: dict[int, list[int]] = collections.defaultdict(list)
    locked_notes: dict[int, list[int]] = collections.defaultdict(list)
    flee_times: dict[int, list[int]] = collections.defaultdict(list)
    flee_texts: dict[int, list[str]] = collections.defaultdict(list)
    for rec in notes(trace, "mimiron.flee"):
        text = str(rec.get("txt", ""))
        flee_times[rec["g"]].append(rec["t"])
        flee_texts[rec["g"]].append(text)
        match = SPRAY_FLEE.match(text)
        if match:
            spray_notes[rec["g"]].append(rec["t"])
            if match.group(2) == "unsafe":
                stuck_notes[rec["g"]].append(rec["t"])
            elif match.group(2) == "locked" and not match.group(1):
                locked_notes[rec["g"]].append(rec["t"])

    forced = {guid: [rec for rec in recs if rec.get("pr") == "forced"] for guid, recs in moves.items()}
    forced_times = {guid: [rec["t"] for rec in recs] for guid, recs in forced.items()}

    def behind_flames(guid: int, when: int) -> bool:
        index = bisect.bisect_right(forced_times.get(guid, []), when) - 1
        if index < 0:
            return False
        leg = forced[guid][index]
        return leg.get("by") == FLAMES_DODGE and when - leg["t"] < FLAMES_LOCK_MS

    flames_locked_notes: dict[int, list[int]] = collections.defaultdict(list)
    flames_locks: dict[int, list[int]] = collections.defaultdict(list)
    for guid, times in locked_notes.items():
        for when in times:
            if not behind_flames(guid, when):
                continue
            previous = flames_locked_notes[guid]
            if not previous or when - previous[-1] >= SPRAY_LOCK_EPISODE_MS:
                flames_locks[guid].append(when)
            previous.append(when)

    spray_cuts = [(when, guid) for when, _, spray, guid in cast_cuts(trace) if spray]

    def mid_cast(hit: dict) -> bool:
        row = samples.before(hit["t"] - SPRAY_CAST_LEAD_MS).get(hit["d"])
        return bool(row) and casting(row)

    def flames_locked(guid: int, at: int) -> bool:
        return any(0 <= at - when <= SPRAY_LOCK_HIT_MS for when in flames_locked_notes[guid])

    def spray_step(guid: int, when: int) -> str | None:
        index = bisect.bisect_right(flee_times[guid], when + FLEE_NOTE_LAG_MS) - 1
        match = SPRAY_FLEE.match(flee_texts[guid][index]) if index >= 0 else None
        if not match or match.group(2) not in ("ok", "fallback"):
            return None
        return match.group(1) or ""

    walkbacks: dict[int, list[int]] = collections.defaultdict(list)
    ladder_legs: list[tuple[int, str]] = []
    for guid, recs in moves.items():
        spray_steps = []
        for rec in recs:
            rung = spray_step(guid, rec["t"]) if rec.get("by") == FIREBOT_STEP else None
            if rung is not None:
                spray_steps.append(rec["t"])
                if rung:
                    ladder_legs.append((rec["t"], rung))
        for rec in recs:
            if rec.get("by") in WALK_BACK_MOVERS and any(
                    0 < rec["t"] - when <= WALK_BACK_MS for when in spray_steps):
                walkbacks[guid].append(rec["t"])

    def in_barrage(when: int) -> bool:
        return any(start <= when < stop for start, stop in windows)

    def silent(hit: dict) -> bool:
        return not any(hit["t"] - SPRAY_NOTE_MS <= when <= hit["t"] for when in spray_notes[hit["d"]])

    def walked_back(guid: int, at: int) -> bool:
        return any(0 <= at - when <= SPRAY_NOTE_MS for when in walkbacks[guid])

    def stuck(guid: int, at: int) -> bool:
        return any(0 <= at - when <= SPRAY_NOTE_MS for when in stuck_notes[guid])

    rows = []
    for low, high, label in spans[first:]:
        counts: list[int] = []
        seen: set[int] = set()
        alive: set[int] = set()
        aimed = 0
        for units in samples.window(low, high):
            alive = {guid for guid in bots if guid in units and living(units[guid])}
            counts.append(len(alive))
            seen |= alive
            for guid, unit in units.items():
                if guid in roster and guid not in trace.humans and living(unit) and len(unit) > 7:
                    aimed += unit[7] in bots

        inside = [rec for rec in hits if low <= rec["t"] < high]
        flames = [rec.get("a", 0) for rec in inside if rec["sp"] == SPELL_FLAMES]
        spray = [rec.get("a", 0) for rec in inside if rec["sp"] == SPELL_WATER_SPRAY]
        barrage_hits = [rec for rec in inside if rec["sp"] == SPELL_WATER_SPRAY and in_barrage(rec["t"])]
        walked = [rec for rec in inside if rec["sp"] == SPELL_WATER_SPRAY and walked_back(rec["d"], rec["t"])]
        stranded = [rec for rec in inside if rec["sp"] == SPELL_WATER_SPRAY and stuck(rec["d"], rec["t"])]
        cast_hits = [rec for rec in inside if rec["sp"] == SPELL_WATER_SPRAY and mid_cast(rec)]
        locked = [rec for rec in inside if rec["sp"] == SPELL_WATER_SPRAY and flames_locked(rec["d"], rec["t"])]
        killed = {(guid, when) for guid, when in spray_killed if low <= when < high}

        def deadly(recs: list[dict]) -> int:
            return sum(1 for rec in recs if any(guid == rec["d"] and abs(when - rec["t"]) <= DEATH_HIT_MS
                                                for guid, when in killed))

        rows.append({
            "label": label, "span": (low, high),
            "open": counts[0] if counts else 0, "close": counts[-1] if counts else 0,
            "mean": statistics.mean(counts) if counts else 0.0, "max": max(counts, default=0),
            "seen": len(seen), "gone": len(seen - alive),
            "flames": sum(flames), "flames_ticks": len(flames),
            "spray": sum(spray), "spray_hits": len(spray),
            "spray_deaths": sum(1 for when in spray_deaths if low <= when < high),
            "siren": sum(1 for when in sirens if low <= when < high),
            "silenced": sum(max(0, min(stop, high) - max(start, low)) for start, stop in silences) / 1000.0,
            "aimed": aimed * SAMPLE_MS / 1000.0,
            "aoe_holds": sum(1 for when in holds if low <= when < high),
            "steps": sum(1 for when in steps if low <= when < high),
            "barrage_s": sum(max(0, min(stop, high) - max(start, low)) for start, stop in windows) / 1000.0,
            "barrage_spray_hits": len(barrage_hits),
            "barrage_spray_deaths": sum(1 for when in spray_deaths if low <= when < high and in_barrage(when)),
            "barrage_spray_silent": sum(1 for rec in barrage_hits if silent(rec)),
            "barrage_steps": sum(1 for when in steps if low <= when < high and in_barrage(when)),
            "walkbacks": sum(1 for times in walkbacks.values() for when in times if low <= when < high),
            "walkback_spray_hits": len(walked),
            "walkback_spray_deaths": sum(1 for guid, when in spray_killed
                                         if low <= when < high and walked_back(guid, when)),
            "stuck": sum(1 for times in stuck_notes.values() for when in times if low <= when < high),
            "stuck_spray_hits": len(stranded),
            "stuck_spray_deaths": sum(1 for guid, when in spray_killed if low <= when < high and stuck(guid, when)),
            "ladder": collections.Counter(rung for when, rung in ladder_legs if low <= when < high),
            "spray_cuts": sum(1 for when, _ in spray_cuts if low <= when < high),
            "cast_spray_hits": len(cast_hits), "cast_spray_deaths": deadly(cast_hits),
            "flames_locks": sum(1 for times in flames_locks.values() for when in times if low <= when < high),
            "locked_spray_hits": len(locked), "locked_spray_deaths": deadly(locked),
        })
    return rows


def show_firebots(trace: Trace) -> None:
    print("FIREBOTS")
    rows = firebot_rows(trace)
    if not rows:
        print("  no phase 3 in this pull")
        return

    for row in rows:
        low, high = row["span"]
        seconds = max((high - low) / 1000.0, 0.001)
        print(f"  {row['label']:4} {clock(low)} .. {clock(high)}  {seconds:5.1f} s  fire bots open {row['open']},"
              f" close {row['close']}, {row['mean']:.1f} alive on average, {row['max']} at most,"
              f" {row['seen']} seen, {row['gone']} gone")
        print(f"       Flames {row['flames'] // 1000}k ({row['flames'] / seconds / 1000:.1f}k/s,"
              f" {row['flames_ticks']} ticks); Water Spray {row['spray_hits']} hits {row['spray'] // 1000}k,"
              f" {row['spray_deaths']} dead; Deafening Siren {row['siren']} on, {row['silenced']:.0f} raid-s silenced")
        print(f"       raid aimed at a fire bot {row['aimed']:.0f} bot-s; splash guard holds {row['aoe_holds']};"
              f" spray or siren steps {row['steps']}")
        print(f"       walk-backs after a spray step {row['walkbacks']}; Water Spray hits after one"
              f" {row['walkback_spray_hits']}, {row['walkback_spray_deaths']} dead")
        ladder = ", ".join(f"+{rung} {count}"
                           for rung, count in sorted(row["ladder"].items(), key=lambda kv: int(kv[0])))
        print(f"       spray escapes refused on every rung {row['stuck']}; Water Spray hits after one"
              f" {row['stuck_spray_hits']}, {row['stuck_spray_deaths']} dead; ladder legs {ladder or 'none'}")
        print(f"       casts cut for a spray lane {row['spray_cuts']}; Water Spray hits mid-cast"
              f" {row['cast_spray_hits']}, {row['cast_spray_deaths']} dead; spray escapes locked behind a flames"
              f" leg {row['flames_locks']}, hits after one {row['locked_spray_hits']},"
              f" {row['locked_spray_deaths']} dead")
        if row["barrage_s"]:
            print(f"       in barrage windows ({row['barrage_s']:.0f} s): Water Spray {row['barrage_spray_hits']} hits,"
                  f" {row['barrage_spray_deaths']} dead, {row['barrage_spray_silent']} with no spray note before;"
                  f" spray or siren steps {row['barrage_steps']}")
    print("\n  'gone' fire bots were alive in the phase and not at its end; holds are the guard's veto rows,"
          " which latch per action, so they count episodes, not ticks; a barrage window runs from Spinning"
          " Up's cast to the cone's last sweep row (or"
          f" {SPIN_WINDOW_MS / 1000:.1f} s without them), and 'no spray note' means the victim wrote none in"
          f" the {SPRAY_NOTE_MS / 1000:.0f} s before the hit; a walk-back is an accepted {', '.join(WALK_BACK_MOVERS)}"
          f" leg within {WALK_BACK_MS / 1000:.1f} s of the same bot's spray step (an accepted fire bot leg whose"
          f" last flee note reads 'spray ok' or 'spray fallback', or 'spray+N' for a ladder rung N yd out),"
          f" and a hit after one lands within {SPRAY_NOTE_MS / 1000:.0f} s of it; an escape refused on every"
          " rung is the last rung's 'unsafe' note ('spray+N unsafe', 'spray unsafe' before the ladder),"
          " written about once a tick while the bot stands in the lane; a hit mid-cast is one whose victim"
          f" was casting in the snapshot {SPRAY_CAST_LEAD_MS} ms before it; an escape locked behind a flames"
          f" leg is a 'spray locked' note ({SPRAY_LOCK_EPISODE_MS / 1000:.1f} s apart count once) whose bot's"
          f" last accepted forced leg was the flames dodge's under {FLAMES_LOCK_MS / 1000:.0f} s before, and a"
          f" hit after one lands within {SPRAY_LOCK_HIT_MS / 1000:.0f} s of it")


def unreach_rows(trace: Trace) -> dict:
    samples = Samples(trace)
    end = pull_end(trace)
    spans = phases(trace)
    mkii = guids_of_entry(trace, NPC_LEVIATHAN_MKII)
    steps = [rec for rec in notes(trace, "mimiron.flee") if rec.get("txt", "").startswith("unreach")]

    marks = sorted(notes(trace, "mimiron.unreach"), key=lambda rec: rec["t"])
    latched = []
    for index, rec in enumerate(marks):
        victim = int(rec.get("txt") or 0)
        if not victim:
            continue
        stop = marks[index + 1]["t"] if index + 1 < len(marks) else end
        health = [row[5] for units in samples.window(rec["t"], stop + 1)
                  for guid, row in units.items() if guid in mkii]
        mine = [step for step in steps if step.get("g") == victim and rec["t"] <= step["t"] <= stop]
        latched.append({"span": (rec["t"], stop), "phase": phase_at(spans, rec["t"]), "victim": victim,
                        "health": (health[0], max(health), health[-1]) if health else None,
                        "steps": len(mine), "ok": sum(1 for step in mine if " ok " in f"{step['txt']} ")})

    rises = []
    last: dict[int, float] = {}
    for index, snap in enumerate(samples.snaps):
        for guid, row in samples.rows(index).items():
            if guid not in mkii:
                continue
            before = last.get(guid)
            if before is not None and before >= REPAIR_FLOOR and row[5] - before > REGEN_RISE:
                rises.append({"t": snap["t"], "phase": phase_at(spans, snap["t"]), "from": before, "to": row[5]})
            last[guid] = row[5]

    return {"probed": bool(marks), "latched": latched, "rises": rises}


def show_unreach(trace: Trace) -> None:
    print("UNREACH")
    rows = unreach_rows(trace)
    if not rows["probed"]:
        print("  no mimiron.unreach latch: a build before it")
    elif not rows["latched"]:
        print("  the MK II never flagged anyone unreachable")
    for span in rows["latched"]:
        begin, stop = span["span"]
        health = span["health"]
        hp = f"MK II {health[0]:.1f} -> max {health[1]:.1f} -> {health[2]:.1f}" if health else "MK II unsampled"
        print(f"  {clock(begin)} .. {clock(stop)}  {(stop - begin) / 1000:5.1f} s  {span['phase']:4}"
              f" {trace.name(span['victim'])[:14]:14} {hp}; unreach steps {span['ok']} ok of {span['steps']}")

    print(f"  MK II health rises off the repair floor: {len(rows['rises'])}")
    for rise in rows["rises"]:
        print(f"      {clock(rise['t'])}  {rise['phase']:4} {rise['from']:5.1f} -> {rise['to']:5.1f}")


def bombbot_rows(trace: Trace) -> dict:
    roster = roster_guids(trace)
    samples = Samples(trace)
    bombs = guids_of_entry(trace, NPC_BOMB_BOT)
    if not bombs:
        return {}

    lives: dict[int, dict] = {}
    for index, snap in enumerate(samples.snaps):
        units = samples.rows(index)
        for guid in bombs:
            row = units.get(guid)
            if row and living(row):
                cell = lives.setdefault(guid, {"first": snap["t"], "last": snap["t"], "hp": row[5]})
                cell["last"] = snap["t"]
                cell["hp"] = row[5]

    killers = {(rec["g"], rec["t"]) for rec in combat_deaths(trace) if rec.get("killer") in bombs}
    blasts: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("sp") == SPELL_BOMB_BOT_BLAST and rec.get("s") in bombs and rec.get("d") in roster:
            blasts[rec["s"]].append(rec)

    victims = collections.Counter()
    for guid, hits in blasts.items():
        units = samples.before(hits[0]["t"] - BOMB_BOT_AIM_LEAD_MS)
        chased = units[guid][7] if guid in units and len(units[guid]) > 7 else 0
        seen = set()
        for rec in hits:
            if rec["d"] in seen:
                continue
            seen.add(rec["d"])
            kind = "chased" if rec["d"] == chased else "collateral"
            victims[kind] += 1
            if any(guid_t[0] == rec["d"] and abs(guid_t[1] - rec["t"]) <= BOMB_BOT_KILL_MS for guid_t in killers):
                victims[kind + " dead"] += 1
        if guid in lives:
            lives[guid]["victims"] = len(seen)
            lives[guid]["chased"] = chased

    legs = []
    steps = collections.Counter()
    for rec in trace.of("move"):
        if rec.get("by") != BOMB_BOT_STEP or rec.get("ok") != 1 or rec.get("g") not in roster:
            continue
        units = samples.before(rec["t"])
        me = units.get(rec["g"])
        if not me:
            continue
        legs.append(math.dist((me[1], me[2]), (rec["x"], rec["y"])))
        near = [units[guid] for guid in bombs if guid in units and living(units[guid])]
        nearest = min(near, key=lambda row: math.dist((row[1], row[2]), (me[1], me[2])), default=None)
        steps["chased" if nearest and nearest[7] == rec["g"] else "bystander"] += 1

    outcomes = collections.Counter()
    screened = 0
    for rec in notes(trace, "mimiron.flee"):
        text = str(rec.get("txt", ""))
        if text.startswith("bombbot kite "):
            outcomes["kite " + text.split()[2]] += 1
        elif text.startswith("bombbot "):
            outcomes["step " + text.split()[1]] += 1
        else:
            refused = BOMB_BOT_REFUSED.search(text)
            screened += int(refused.group(1)) if refused else 0

    return {"lives": lives, "victims": victims, "legs": legs, "steps": steps, "outcomes": outcomes,
            "screened": screened, **bomb_tank_rows(trace, samples, lives)}


def bomb_tank_rows(trace: Trace, samples: Samples, lives: dict[int, dict]) -> dict:
    roster = roster_guids(trace)
    tanks = {rec["g"] for rec in notes(trace, "mimiron.slot") if str(rec.get("txt", "")).startswith(BOMB_TANK_SLOT)}

    taunts: dict[int, dict] = {}
    for rec in trace.of("cast"):
        guid = rec.get("tgt")
        if rec.get("sp") in TAUNT_SPELLS and guid in lives and rec.get("s") in roster and guid not in taunts:
            taunts[guid] = {"by": rec["s"], "spell": TAUNT_SPELLS[rec["sp"]], "after": rec["t"] - lives[guid]["first"]}

    gaps = []
    for guid, cell in lives.items():
        if cell.get("chased") not in tanks:
            continue
        units = samples.before(cell["first"])
        tank = samples.before(cell["last"]).get(cell["chased"])
        if guid in units and tank:
            gaps.append(math.dist((units[guid][1], units[guid][2]), (tank[1], tank[2])))

    spacing = []
    span = span_of(phases(trace), "P3")
    acu = guids_of_entry(trace, NPC_AERIAL_COMMAND_UNIT)
    if span and tanks:
        for units in samples.window(*span):
            unit = next((units[guid] for guid in acu if guid in units), None)
            for guid in tanks:
                if unit and guid in units and living(units[guid]):
                    spacing.append(math.dist((units[guid][1], units[guid][2]), (unit[1], unit[2])))

    holds = sum(1 for rec in trace.of("act")
                if rec.get("a") == BOMB_TANK_HOLD and rec.get("vd") == "OK" and rec.get("g") in tanks)
    tries = [rec for rec in trace.of("act") if rec.get("a") == BOMB_TANK_TAUNT and rec.get("g") in tanks]
    verdicts = collections.Counter(rec.get("vd") for rec in tries)
    bear = {guid: share for guid in tanks if (share := bear_form_share(trace, guid, span)) is not None}
    return {"tanks": tanks, "taunts": taunts, "gaps": gaps, "spacing": spacing, "holds": holds,
            "verdicts": verdicts, "bear": bear, **siren_rows(trace, tanks, span, tries, lives, taunts)}


def siren_rows(trace: Trace, tanks: set, span, tries: list[dict], lives: dict[int, dict],
               taunts: dict[int, dict]) -> dict:
    changes = {guid: aura_changes(trace, guid, (SPELL_DEAFENING_SIREN,)) for guid in tanks}
    silenced = {guid: share for guid in tanks if (share := aura_share(changes[guid], span)) is not None}
    failed = [rec for rec in tries if rec.get("vd") == "FAILED"]
    refused = [rec for rec in failed if aura_on(changes[rec["g"]], rec["t"])]

    bombs = set(lives)
    blows = collections.Counter(rec.get("killer") for rec in combat_deaths(trace) if rec.get("killer") in bombs)
    left = [guid for guid, cell in lives.items()
            if not (guid in taunts and taunts[guid]["by"] in tanks)
            and any(cell["first"] - SIREN_TAUNT_LEAD_MS <= rec["t"] <= cell["last"] for rec in refused)]
    hit = sum(max(lives[guid].get("victims", 0) - (lives[guid].get("chased") in tanks), 0) for guid in left)
    return {"silenced": silenced, "failed": len(failed), "refused": len(refused), "left": len(left),
            "left_hit": hit, "left_dead": sum(blows[guid] for guid in left)}


def aura_changes(trace: Trace, guid: int, spells) -> list[tuple[int, bool, int]]:
    return [(rec["t"], rec.get("r") == 0, rec.get("s")) for rec in trace.of("aura")
            if rec.get("d") == guid and rec.get("sp") in spells]


def aura_spans(changes: list[tuple[int, bool, int]], start: int, stop: int) -> list[tuple[int, int]]:
    first: dict = {}
    for _, on, source in changes:
        first.setdefault(source, on)
    active = {source for source, on in first.items() if not on}
    spans = []
    since = start if active else None
    for when, on, source in changes:
        if when >= stop:
            break
        if on:
            active.add(source)
        else:
            active.discard(source)
        when = max(when, start)
        if active and since is None:
            since = when
        elif not active and since is not None:
            if when > since:
                spans.append((since, when))
            since = None
    if since is not None and stop > since:
        spans.append((since, stop))
    return spans


def aura_on(changes: list[tuple[int, bool, int]], when: int) -> bool:
    return bool(aura_spans(changes, when, when + 1))


def bear_form_share(trace: Trace, guid: int, span) -> float | None:
    return aura_share(aura_changes(trace, guid, BEAR_FORMS), span)


def aura_share(changes: list[tuple[int, bool, int]], span) -> float | None:
    if not changes or not span or span[1] <= span[0]:
        return None

    start, stop = span
    return sum(end - begin for begin, end in aura_spans(changes, start, stop)) / (stop - start)


def show_bombbots(trace: Trace) -> None:
    print("BOMBBOTS")
    rows = bombbot_rows(trace)
    if not rows:
        print("  no Bomb Bot in this pull")
        return

    lives = rows["lives"]
    exploded = sum(1 for cell in lives.values() if cell.get("victims"))
    print(f"  {len(lives)} Bomb Bots, {exploded} exploded, {len(lives) - exploded} killed or never reached anyone")
    for guid, cell in sorted(lives.items(), key=lambda item: item[1]["first"]):
        tail = (f"  blew up on {trace.name(cell['chased'])[:10]} and {cell['victims'] - 1} more"
                if cell.get("victims") else "")
        print(f"      {clock(cell['first'])} .. {clock(cell['last'])}  {(cell['last'] - cell['first']) / 1000:4.1f} s"
              f"  ended at {cell['hp']:3.0f}%{tail}")
    victims = rows["victims"]
    print(f"  blast victims: chased {victims['chased']} ({victims['chased dead']} dead),"
          f" collateral {victims['collateral']} ({victims['collateral dead']} dead)")
    legs = rows["legs"]
    if legs:
        print(f"  step-outs: {len(legs)} legs ({rows['steps']['bystander']} bystander, {rows['steps']['chased']}"
              f" chased), median {statistics.median(legs):.1f} yd, longest {max(legs):.1f}")
    if rows["outcomes"]:
        print("  flee notes: " + ", ".join(f"{key} {n}" for key, n in sorted(rows["outcomes"].items())))
    print(f"  other dodges refused a spot in a blast {rows['screened']} times")

    taunts = rows["taunts"]
    by_tank = [cell for cell in taunts.values() if cell["by"] in rows["tanks"]]
    after = f", median {statistics.median(c['after'] for c in by_tank):.0f} ms after first seen" if by_tank else ""
    print(f"  taunted {len(taunts)} of {len(lives)} ({len(by_tank)} by the bomb tank{after}); blew up on the bomb tank"
          f" {sum(1 for cell in lives.values() if cell.get('chased') in rows['tanks'])} of {exploded}")
    for name, count in collections.Counter(f"{trace.name(c['by'])[:10]} {c['spell']}" for c in taunts.values()).items():
        print(f"      {name} x{count}")
    if rows["tanks"]:
        spacing = rows["spacing"]
        near = sum(1 for d in spacing if BOMB_TANK_DISTANCE - 2 <= d <= BOMB_TANK_DISTANCE + 2)
        gaps = ", ".join(f"{gap:.0f}" for gap in rows["gaps"]) or "-"
        print(f"  bomb tank {', '.join(trace.name(g)[:10] for g in rows['tanks'])}: from the ACU median"
              f" {statistics.median(spacing) if spacing else 0:.1f} yd, within 2 yd of {BOMB_TANK_DISTANCE:.0f}"
              f" {near / len(spacing) * 100 if spacing else 0:.0f}% of phase 3; spawn to him at his blasts {gaps} yd;"
              f" target drops {rows['holds']}")
        verdicts = ", ".join(f"{vd} {n}" for vd, n in sorted(rows["verdicts"].items())) or "none"
        bear = "".join(f"; {trace.name(g)[:10]} in a bear form {share * 100:.0f}% of phase 3"
                       for g, share in rows["bear"].items())
        print(f"  bomb tank taunt action: {verdicts}{bear}")
        silenced = ", ".join(f"{trace.name(g)[:10]} {share * 100:.0f}%" for g, share in rows["silenced"].items())
        print(f"  under Deafening Siren: silenced {silenced or 'never'} of phase 3; taunts failed under it"
              f" {rows['refused']} of {rows['failed']} failed; bombs left untaunted after one {rows['left']},"
              f" {rows['left_hit']} hit besides a tank, {rows['left_dead']} dead")
    print("\n  'chased' is the bomb's target in the snapshot before the blast; a step-out is chased when the nearest"
          " bomb was after the bot itself; the bomb tank is whoever held a p3bomb slot")


def acutank_rows(trace: Trace) -> list[dict]:
    roster = roster_guids(trace)
    samples = Samples(trace)
    acu = guids_of_entry(trace, NPC_AERIAL_COMMAND_UNIT)
    parts = {**{guid: "ACU" for guid in acu},
             **{guid: "VX-001" for guid in guids_of_entry(trace, NPC_VX001)},
             **{guid: "MK II" for guid in guids_of_entry(trace, NPC_LEVIATHAN_MKII)}}
    main = next((rec["g"] for rec in notes(trace, "mimiron.slot")
                 if str(rec.get("txt", "")).startswith("p4tank")), None)
    off = {guid for guid in roster if trace.role(guid) == "tank" and guid != main}

    def who(guid: int) -> str:
        if guid in off:
            return "off-tank"
        if guid == main:
            return "main tank"
        return trace.role(guid) if guid in roster else "none"

    rows = []
    for low, high, label in phases(trace):
        if not label.startswith("P4"):
            continue
        targeted = collections.Counter()
        aim = collections.Counter()
        for units in samples.window(low, high):
            for guid, unit in units.items():
                if guid in acu and living(unit) and len(unit) > 7:
                    targeted[who(unit[7])] += 1
                elif guid in off and living(unit) and len(unit) > 7:
                    aim[parts.get(unit[7], "other")] += 1
        balls = collections.Counter()
        damage = collections.Counter()
        for rec in trace.of("dmg"):
            if rec.get("sp") == SPELL_PLASMA_BALL_P4 and rec.get("d") in roster and low <= rec["t"] < high:
                balls[who(rec["d"])] += 1
                damage[who(rec["d"])] += rec.get("a", 0)
        dead = collections.Counter(who(rec["g"]) for rec in combat_deaths(trace)
                                   if rec.get("killer") in acu and low <= rec["t"] < high)
        rows.append({"label": label, "span": (low, high), "targeted": targeted, "aim": aim,
                     "balls": balls, "damage": damage, "dead": dead})
    return rows


def show_acutank(trace: Trace) -> None:
    print("ACU TANK")
    rows = acutank_rows(trace)
    if not rows:
        print("  no phase 4 in this pull")
        return

    def shares(counter: collections.Counter) -> str:
        total = sum(counter.values())
        return ", ".join(f"{key} {count / total * 100:.0f}%" for key, count in counter.most_common()) if total else "-"

    for row in rows:
        low, high = row["span"]
        print(f"  {row['label']:4} {clock(low)} .. {clock(high)}  ACU target: {shares(row['targeted'])}")
        print(f"       off-tank aim: {shares(row['aim'])}")
        balls = ", ".join(f"{key} {count} for {row['damage'][key] // 1000}k"
                          for key, count in row["balls"].most_common())
        dead = ", ".join(f"{key} {count}" for key, count in row["dead"].most_common())
        print(f"       Plasma Ball: {balls or 'none'}; killed by the ACU: {dead or 'none'}")
    print("\n  shares are of snapshots; the main tank is whoever took a p4tank slot, every other roster tank is"
          " an off-tank")


def p4pace_rows(trace: Trace) -> dict:
    span = span_of(phases(trace), "P4")
    if not span:
        return {}

    low, high = span
    names = {**{guid: "MK II" for guid in guids_of_entry(trace, NPC_LEVIATHAN_MKII)},
             **{guid: "VX-001" for guid in guids_of_entry(trace, NPC_VX001)},
             **{guid: "ACU" for guid in guids_of_entry(trace, NPC_AERIAL_COMMAND_UNIT)}}
    roster = roster_guids(trace)
    samples = Samples(trace)
    first = bisect.bisect_left(samples.stamps, low)
    last = bisect.bisect_left(samples.stamps, high)

    def part_hp(units: dict[int, list]) -> dict[str, float]:
        return {names[guid]: unit[5] for guid, unit in units.items() if guid in names and living(unit)}

    start = None
    for index in range(first, last):
        hp = part_hp(samples.rows(index))
        if len(hp) == len(PACE_PARTS) and min(hp.values()) > PACE_START_PCT:
            start = index
            break
    if start is None:
        return {"span": span, "marks": []}

    begin = samples.stamps[start]
    casts = sorted((rec["t"], names[rec["s"]]) for rec in trace.of("cast")
                   if rec.get("sp") == SPELL_SELF_REPAIR and rec.get("s") in names and rec["t"] > begin)
    opened = next((when for when, _ in casts if when < high), None)
    repairs = [(when, name) for when, name in casts if opened is not None and opened <= when < opened + REPAIR_SPAN_MS]
    end = opened if opened is not None else high
    stop = max(bisect.bisect_right(samples.stamps, end) - 1, start)

    cores = [rec["t"] for rec in trace.of("cast")
             if rec.get("sp") == SPELL_MAGNETIC_CORE_USE and low <= rec["t"] < high]
    marks = []
    heights = []
    landed = None
    aimed: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
    dealt: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
    lagging: collections.Counter = collections.Counter()
    due = begin
    for index in range(start, stop + 1):
        units = samples.rows(index)
        when = samples.stamps[index]
        hp = part_hp(units)
        if when >= due or index == stop:
            due = when + PACE_STEP_MS
            alive = collections.Counter(trace.role(guid) for guid in roster
                                        if guid in units and living(units[guid]))
            marks.append((when, hp, alive["ranged"], alive["melee"]))
        chassis = next((unit for guid, unit in units.items() if names.get(guid) == "MK II"), None)
        acu = next((unit for guid, unit in units.items() if names.get(guid) == "ACU"), None)
        if chassis and acu:
            heights.append(acu[3] - chassis[3])
            if landed is None and cores and when > cores[0] and acu[3] - chassis[3] < ACU_ON_CHASSIS:
                landed = when
        behind = len(hp) == len(PACE_PARTS) and hp["ACU"] <= min(hp["MK II"], hp["VX-001"]) - PACE_BAND_PCT
        if index == stop:
            break

        ahead = samples.rows(index + 1)
        gap = samples.stamps[index + 1] - when
        weight = SAMPLE_MS if gap > HOLE_MS else gap
        for guid in roster:
            unit = units.get(guid)
            if not unit or not living(unit) or len(unit) <= 11:
                continue
            aim = names.get(unit[7])
            key = "ACU" if aim == "ACU" else ("pair" if aim else "other")
            role = trace.role(guid)
            aimed[role][key] += weight
            if behind and key == "ACU":
                lagging[role] += weight
            later = ahead.get(guid)
            if later and len(later) > 11:
                dealt[role][key] += max(0, later[11] - unit[11])

    seconds = max((samples.stamps[stop] - begin) / 1000.0, 0.001)
    loss = {name: (marks[0][1].get(name, 0.0) - marks[-1][1].get(name, 0.0)) / seconds for name in PACE_PARTS}
    acu_max = next((trace.maxhp[guid] for guid, name in names.items() if name == "ACU" and trace.maxhp.get(guid)),
                   None)
    return {"span": span, "begin": begin, "end": samples.stamps[stop], "repairs": repairs, "marks": marks,
            "loss": loss, "acu_hps": loss["ACU"] * acu_max / 100.0 if acu_max else None,
            "height": statistics.median(heights) if heights else None, "aimed": aimed, "dealt": dealt,
            "lagging": lagging, "cores": cores, "landed": landed}


def show_p4pace(trace: Trace) -> None:
    print("P4 PACE")
    rows = p4pace_rows(trace)
    if not rows:
        print("  no phase 4 in this pull")
        return

    low, high = rows["span"]
    if not rows["marks"]:
        print(f"  P4 {clock(low)} .. {clock(high)}: the three parts never all read above {PACE_START_PCT:.0f}%")
        return

    height = f"; the ACU {rows['height']:.1f} yd above the chassis" if rows["height"] is not None else ""
    print(f"  P4 {clock(low)} .. {clock(high)}: {clock(rows['begin'])} to {clock(rows['end'])},"
          f" {(rows['end'] - rows['begin']) / 1000:.1f} s{height}")
    print(f"    {'time':9} " + " ".join(f"{name:>6}" for name in PACE_PARTS) + "  ranged  melee")
    for when, hp, ranged, melee in rows["marks"]:
        print(f"    {clock(when):9} " + " ".join(f"{hp.get(name, 0.0):6.1f}" for name in PACE_PARTS)
              + f"  {ranged:6}  {melee:5}")
    acu = f" ({rows['acu_hps'] / 1000:.1f}k)" if rows["acu_hps"] is not None else ""
    print("  lost per second: " + ", ".join(f"{name} {rows['loss'][name]:.2f}%" for name in PACE_PARTS) + acu)
    for key, label in (("ACU", "the ACU"), ("pair", "MK II or VX-001")):
        parts = []
        for role in ("ranged", "melee", "tank"):
            total = sum(rows["aimed"][role].values())
            spent = rows["aimed"][role][key]
            if total and spent:
                parts.append(f"{role} {spent / total * 100:.0f}% ({rows['dealt'][role][key] / spent:.1f}k/s)")
        print(f"  aimed at {label}: {', '.join(parts) or 'nobody'}")
    behind = [f"{role} {rows['lagging'][role] / sum(rows['aimed'][role].values()) * 100:.0f}%"
              for role in ("ranged", "melee", "tank") if rows["lagging"][role]]
    print(f"  aimed at the ACU {PACE_BAND_PCT:.0f} or more points under both others: {', '.join(behind) or 'nobody'}")
    if rows["cores"]:
        landed = f", the ACU on the chassis from {clock(rows['landed'])}" if rows["landed"] else ""
        print(f"  Magnetic Core: {', '.join(clock(when) for when in rows['cores'])}{landed}")
    print(f"  Self Repair: {repair_window(rows['repairs'])}")
    print(f"\n  the span runs from the first snapshot with all three parts above {PACE_START_PCT:.0f}% to the first"
          f" Self Repair; k/s is everything the role dealt while aimed there, splash included, per bot; melee reach"
          f" is 3D, so a part hovering over the chassis takes no melee swings; Magnetic Core lists each cast in"
          f" phase 4; Self Repair lists each part's cast within {REPAIR_SPAN_MS // 1000} s of the first, and phase 4"
          f" ends only if all three start inside the first's {REPAIR_CAST_MS // 1000} s cast")


def repair_window(repairs: list[tuple[int, str]]) -> str:
    if not repairs:
        return "none before the end"

    opened, first = repairs[0]
    listed = ", ".join([f"{first} {clock(opened)}"] +
                       [f"{name} +{(when - opened) / 1000:.1f} s" for when, name in repairs[1:]])
    late = repairs[-1][0] - opened - REPAIR_CAST_MS
    if late > 0:
        return f"{listed}; the last {late / 1000:.1f} s past the first's cast"
    if len({name for _, name in repairs}) < len(PACE_PARTS):
        return f"{listed}; the rest never followed"
    return f"{listed}; all three inside the first's cast"


def pulse_rows(trace: Trace) -> list[dict]:
    roster = roster_guids(trace)
    heals = [guid for guid in roster if trace.role(guid) == "heal"]
    samples = Samples(trace)
    mkii = guids_of_entry(trace, NPC_LEVIATHAN_MKII)
    vx = guids_of_entry(trace, NPC_VX001)
    heals_in = [rec for rec in trace.of("heal") if rec.get("d") in roster]
    escapes_by = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok") == 1 and rec.get("by") == SHOCK_ESCAPE and rec.get("g") in roster:
            escapes_by[rec["g"]].append(rec["t"])
    hits = sorted((rec for rec in trace.of("dmg")
                   if rec.get("sp") in SPELL_HAND_PULSE and rec.get("d") in roster), key=lambda rec: rec["t"])

    rows = []
    for low, high, label in phases(trace):
        if not label.startswith("P4"):
            continue
        pulses: list[list[dict]] = []
        for rec in hits:
            if not low <= rec["t"] < high:
                continue
            if pulses and rec["t"] - pulses[-1][0]["t"] < PULSE_GROUP_MS:
                pulses[-1].append(rec)
            else:
                pulses.append([rec])
        healer_hits = collections.Counter()
        for pulse in pulses:
            struck = len({rec["d"] for rec in pulse if rec["d"] in heals})
            if struck:
                healer_hits[struck] += 1

        casts = sorted(rec["t"] for rec in trace.of("cast")
                       if rec.get("sp") == SPELL_SHOCK_BLAST and rec.get("s") in mkii and low <= rec["t"] < high)
        escaped = with_mana = in_reach = unreached = 0
        nearest: list[float] = []
        gaps: list[float] = []
        escape_pulse = escape_healed = 0
        for cast in casts:
            read = cast + ESCAPE_SETTLE_MS
            units = samples.before(read)
            healers = [units[guid] for guid in heals
                       if guid in units and living(units[guid]) and units[guid][6] >= DRY_MANA_PCT]
            for guid in roster:
                unit = units.get(guid)
                if (trace.role(guid) != "melee" or not unit or not living(unit) or
                        not any(cast <= when <= read for when in escapes_by.get(guid, []))):
                    continue
                apart = [math.dist(healer[1:3], unit[1:3]) for healer in healers]
                reach = sum(1 for gap in apart if gap <= HEAL_REACH)
                escaped += 1
                with_mana += len(healers)
                in_reach += reach
                unreached += reach == 0
                if apart:
                    nearest.append(min(apart))
                    gaps += apart
                stop = cast + ESCAPE_LOOKBACK_MS
                escape_pulse += sum(rec.get("a", 0) for rec in hits if rec["d"] == guid and cast <= rec["t"] < stop)
                escape_healed += sum(rec.get("a", 0) - rec.get("oh", 0) for rec in heals_in
                                     if rec["d"] == guid and cast <= rec["t"] < stop)

        deaths = collections.Counter()
        for rec in combat_deaths(trace):
            if not low <= rec["t"] < high or not any(
                    hit["d"] == rec["g"] and 0 <= rec["t"] - hit["t"] <= PULSE_KILL_MS for hit in hits):
                continue
            after = any(0 <= rec["t"] - when <= ESCAPE_LOOKBACK_MS for when in escapes_by.get(rec["g"], []))
            deaths[(trace.role(rec["g"]), after)] += 1

        healer_radius: list[float] = []
        short = None
        for index in range(bisect.bisect_left(samples.stamps, low), bisect.bisect_left(samples.stamps, high)):
            units = samples.rows(index)
            boss = next((units[guid] for guid in vx if guid in units), None)
            if boss:
                healer_radius += [math.dist(units[guid][1:3], boss[1:3]) for guid in heals
                                  if guid in units and living(units[guid])]
            wet = sum(1 for guid in heals if guid in units and living(units[guid]) and units[guid][6] >= DRY_MANA_PCT)
            if short is None and len(heals) >= 2 and wet <= len(heals) - 2:
                short = samples.stamps[index]
        pulse_deaths = [rec["t"] for rec in combat_deaths(trace) if low <= rec["t"] < high and any(
            hit["d"] == rec["g"] and 0 <= rec["t"] - hit["t"] <= PULSE_KILL_MS for hit in hits)]

        rows.append({"label": label, "span": (low, high), "pulses": len(pulses), "healer_hits": healer_hits,
                     "casts": len(casts), "escaped": escaped, "with_mana": with_mana, "in_reach": in_reach,
                     "unreached": unreached, "deaths": deaths,
                     "nearest": statistics.median(nearest) if nearest else None,
                     "gap": statistics.mean(gaps) if gaps else None,
                     "healer_radius": statistics.median(healer_radius) if healer_radius else None,
                     "healers": len(heals), "short": short, "pulse_dead": len(pulse_deaths),
                     "short_dead": sum(1 for when in pulse_deaths if short is not None and when >= short),
                     "pulse_taken": sum(rec.get("a", 0) for rec in hits if low <= rec["t"] < high),
                     "healed": sum(rec.get("a", 0) - rec.get("oh", 0) for rec in heals_in if low <= rec["t"] < high),
                     "escape_pulse": escape_pulse, "escape_healed": escape_healed})
    return rows


def show_pulse(trace: Trace) -> None:
    print("PULSE")
    rows = pulse_rows(trace)
    if not rows:
        print("  no phase 4 in this pull")
        return

    for row in rows:
        low, high = row["span"]
        struck = ", ".join(f"{count} x{pulses}" for count, pulses in sorted(row["healer_hits"].items()))
        radius_text = "-" if row["healer_radius"] is None else f"{row['healer_radius']:.1f} yd"
        print(f"  {row['label']:4} {clock(low)} .. {clock(high)}  Hand Pulse {row['pulses']}; healers hit by one that"
              f" hit a healer: {struck or 'none'}; healers off VX-001 median {radius_text}")
        print(f"       Hand Pulse on the raid {row['pulse_taken'] // 1000}k against {row['healed'] // 1000}k healed")
        if row["escaped"]:
            n = row["escaped"]
            print(f"       Shock Blast {row['casts']}, melee escapes {n}: healers with mana {row['with_mana'] / n:.2f},"
                  f" in heal reach {row['in_reach'] / n:.2f}, none in reach {row['unreached']}")
            nearest = "-" if row["nearest"] is None else f"{row['nearest']:.1f}"
            gap = "-" if row["gap"] is None else f"{row['gap']:.1f}"
            print(f"       escaped melee to healers with mana: nearest median {nearest} yd, mean {gap} yd;"
                  f" Hand Pulse on them {row['escape_pulse'] // 1000}k against {row['escape_healed'] // 1000}k healed"
                  f" in the {ESCAPE_LOOKBACK_MS // 1000} s from the cast")
        else:
            print(f"       Shock Blast {row['casts']}, no melee escape")
        dead = ", ".join(f"{role} {count}{' after its escape' if after else ''}"
                         for (role, after), count in sorted(row["deaths"].items()))
        print(f"       Hand Pulse deaths: {dead or 'none'}")
        if row["short"] is None:
            print(f"       never two of {row['healers']} healers out")
        else:
            print(f"       two of {row['healers']} healers out from {clock(row['short'])}; Hand Pulse deaths after it"
                  f" {row['short_dead']} of {row['pulse_dead']}")
    print(f"\n  an escape is an accepted `{SHOCK_ESCAPE}` leg by a melee bot within {ESCAPE_SETTLE_MS // 1000} s of"
          f" the cast, healers read then at {DRY_MANA_PCT:.0f}% mana or more; heal reach is HealDistance"
          f" {HEAL_DISTANCE} between the two bots' edges, {HEAL_REACH} yd centre to centre; a death is after its"
          f" escape when the bot took one in the {ESCAPE_LOOKBACK_MS // 1000} s before it; healed is effective"
          f" healing (overheal off) landed on the same bots; a healer is out when dead or under"
          f" {DRY_MANA_PCT:.0f}% mana")


def mana_rows(trace: Trace) -> list[dict]:
    spans = phases(trace)
    samples = Samples(trace)
    opens = {label: span_of(spans, label) for label in MANA_OPENS}
    rows = []
    for guid in sorted(roster_guids(trace), key=trace.name):
        if trace.role(guid) != "heal":
            continue
        mana = {}
        for label, span in opens.items():
            unit = samples.before(span[0] + SAMPLE_MS).get(guid) if span else None
            mana[label] = unit[6] if unit and living(unit) else None
        casts = {spell: [(rec["t"], phase_at(spans, rec["t"])) for rec in trace.of("cast")
                         if rec.get("s") == guid and rec.get("sp") == spell]
                 for spell in (SPELL_HYMN_OF_HOPE, SPELL_SHADOWFIEND)}
        rows.append({"guid": guid, "mana": mana, "hymn": casts[SPELL_HYMN_OF_HOPE],
                     "fiend": casts[SPELL_SHADOWFIEND]})
    return rows


def show_mana(trace: Trace) -> None:
    print("MANA")
    rows = mana_rows(trace)
    if not rows:
        print("  no healer in the roster")
        return

    def pct(value) -> str:
        return "   -" if value is None else f"{value:3.0f}%"

    def when(casts) -> str:
        return ", ".join(f"{clock(at)} {label}" for at, label in casts) or "none"

    print("  healer          " + "  ".join(f"{label} open" for label in MANA_OPENS))
    for row in rows:
        print(f"  {trace.name(row['guid'])[:14]:14}  "
              + "  ".join(f"{pct(row['mana'][label]):>7}" for label in MANA_OPENS)
              + f"   Hymn of Hope {when(row['hymn'])}; Shadowfiend {when(row['fiend'])}")
    print("\n  mana is the first snapshot of each phase; a dead healer reads '-'")


def killing_spell(death: dict) -> int | None:
    rewind = sorted(death.get("rewind") or [], key=lambda row: row[0])
    return rewind[-1][2] if rewind and len(rewind[-1]) > 2 else None


def rocket_rows(trace: Trace) -> dict:
    spans = phases(trace)
    outcomes: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
    dodges: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in notes(trace, "mimiron.flee"):
        match = ROCKET_FLEE.match(str(rec.get("txt", "")))
        if not match:
            continue
        outcome = f"{match.group(1)} {match.group(2)}"
        outcomes[phase_at(spans, rec["t"])][outcome] += 1
        dodges[rec.get("g")].append((rec["t"], outcome))

    moves = accepted_moves(trace)
    deaths = []
    for death in combat_deaths(trace):
        if killing_spell(death) != SPELL_ROCKET_STRIKE_DAMAGE:
            continue
        guid, at = death["g"], death["t"]
        ran = [row for row in dodges.get(guid, []) if at - ROCKET_FUSE_MS <= row[0] <= at]
        legs = [rec for rec in moves.get(guid, []) if at - ROCKET_FUSE_MS <= rec["t"] <= at]
        deaths.append({"guid": guid, "t": at, "phase": phase_at(spans, at),
                       "dodge": ran[-1] if ran else None, "mover": legs[-1].get("by") if legs else None})
    order = [label for _, _, label in spans]
    return {"outcomes": sorted(outcomes.items(), key=lambda kv: order.index(kv[0]) if kv[0] in order else -1),
            "deaths": deaths}


def show_rockets(trace: Trace) -> None:
    print("ROCKETS")
    rows = rocket_rows(trace)
    if not rows["outcomes"] and not rows["deaths"]:
        print("  no rocket dodge and no Rocket Strike death")
        return

    for label, counts in rows["outcomes"]:
        print(f"  {label:4} " + ", ".join(f"{what} {n}" for what, n in sorted(counts.items())))
    print(f"  Rocket Strike deaths {len(rows['deaths'])}")
    for row in rows["deaths"]:
        dodge = f"last dodge {clock(row['dodge'][0])} {row['dodge'][1]}" if row["dodge"] else "no rocket dodge"
        print(f"    {clock(row['t'])} {row['phase']:4} {trace.name(row['guid'])[:14]:14} "
              f"{trace.role(row['guid']):6}  {dodge}; last leg {row['mover'] or 'none'}")
    print(f"\n  outcomes count the rocket dodge's mimiron.flee notes, 'rocket fire' being its fire-allowed second"
          f" sweep; a death looks back {ROCKET_FUSE_MS // 1000} s, the marker's fuse and blast, for the dodge"
          f" and the bot's last accepted leg")


def floor_rows(trace: Trace) -> dict:
    roster = roster_guids(trace)
    spans = phases(trace)
    moves = accepted_moves(trace)
    off = collections.Counter(rec.get("by", "?") for recs in moves.values() for rec in recs
                              if rec.get("z") is not None and abs(rec["z"] - FLOOR_Z) > FLOOR_TOLERANCE)
    above: collections.Counter = collections.Counter()
    stretches = []
    runs: dict[int, list] = {}

    def close(guid: int) -> None:
        start, stop, top = runs.pop(guid)
        if stop - start < ABOVE_MS:
            return
        sent = [rec for rec in moves.get(guid, []) if rec["t"] <= start]
        stretches.append({"t": start, "ms": stop - start, "g": guid, "top": top, "phase": phase_at(spans, start),
                          "by": sent[-1].get("by", "?") if sent else None,
                          "to": sent[-1].get("z") if sent else None})

    for snap, ms in weights(frames(trace)):
        seen = set()
        for row in snap.get("u", []):
            guid = row[0]
            if guid not in roster or not living(row) or row[3] <= FLOOR_Z + ABOVE_RISE:
                continue
            seen.add(guid)
            above[trace.role(guid)] += ms
            if guid in runs:
                runs[guid][1] = snap["t"] + ms
                runs[guid][2] = max(runs[guid][2], row[3])
            else:
                runs[guid] = [snap["t"], snap["t"] + ms, row[3]]
        for guid in [guid for guid in runs if guid not in seen]:
            close(guid)
    for guid in list(runs):
        close(guid)
    return {"off": off, "above": above, "stretches": sorted(stretches, key=lambda row: row["t"])}


def show_floor(trace: Trace) -> None:
    print("FLOOR")
    rows = floor_rows(trace)
    off = ", ".join(f"{by} {count}" for by, count in rows["off"].most_common())
    print(f"  moves sent off the floor: {off or 'none'}")
    above = ", ".join(f"{role} {ms / 1000:.1f}" for role, ms in rows["above"].most_common())
    print(f"  bot-seconds above the floor: {above or 'none'}")
    for row in rows["stretches"]:
        sent = "no move before it" if row["by"] is None else f"after {row['by']} to z {row['to']:.1f}"
        print(f"  {clock(row['t'])} {row['phase']:4} {trace.name(row['g']):12} {trace.role(row['g']):6}"
              f" {row['ms'] / 1000:5.1f} s, up to z {row['top']:.1f}, {sent}")
    print(f"\n  off the floor is an accepted move more than {FLOOR_TOLERANCE:g} yd above or below z {FLOOR_Z:g};"
          f" above it is a living bot more than {ABOVE_RISE:g} yd up, and a stretch {ABOVE_MS // 1000} s or more"
          " of it, longer than a knockback, with the last accepted move before it")


def wedge_row_count(count: int) -> int:
    most = 1 + int(max(SPELL_DISTANCE - SPREAD_RANGE_MARGIN - WEDGE_FIRST_ROW, 0.0) / WEDGE_SPACING)
    held = 0
    for rows in range(1, most + 1):
        held += int(2.0 * WEDGE_HALF_ANGLE * (WEDGE_FIRST_ROW + (rows - 1) * WEDGE_SPACING) / WEDGE_SPACING)
        if held >= count:
            return rows
    return most


def wedge_fire(anchor, flames, centre: float, rows: int) -> int:
    outer = WEDGE_FIRST_ROW + (rows - 1) * WEDGE_SPACING
    fire = 0
    for x, y in flames:
        gap = math.hypot(x - anchor[0], y - anchor[1])
        if gap < WEDGE_FIRST_ROW - FLAMES_RADIUS or gap > outer + FLAMES_RADIUS:
            continue
        off = abs((math.atan2(y - anchor[1], x - anchor[0]) - centre + math.pi) % (2 * math.pi) - math.pi)
        if off <= WEDGE_HALF_ANGLE + math.asin(min(1.0, FLAMES_RADIUS / max(gap, FLAMES_RADIUS))):
            fire += 1
    return fire


def wedge_marks(trace: Trace) -> list[dict]:
    out = []
    for rec in sorted(notes(trace, "mimiron.wedge"), key=lambda rec: rec["t"]):
        match = WEDGE_NOTE.match(str(rec.get("txt", "")))
        if match:
            out.append({"t": rec["t"], "kind": match.group(1), "bearing": int(match.group(2)) % 360,
                        "before": int(match.group(3)) if match.group(3) else None,
                        "after": int(match.group(4)) if match.group(4) else None})
    return out


def wedge_rows(trace: Trace) -> list[dict]:
    span = span_of(phases(trace), "P2")
    if not span:
        return []
    low, high = span

    roster = roster_guids(trace)
    back = {guid for guid in roster if trace.role(guid) in ("ranged", "heal")}
    samples = Samples(trace)
    vx = guids_of_entry(trace, NPC_VX001)
    flame_guids = guids_of_entry(trace, NPC_FLAMES_SPREAD)
    marks = wedge_marks(trace)
    sweeps = sorted(rec["t"] for rec in trace.of("haz") if rec.get("shape") == "sweep")

    def fire_at(when: int, centre: float):
        units = samples.before(when)
        boss = next((units[guid] for guid in vx if guid in units), None)
        if not boss:
            return None
        flames = [(units[guid][1], units[guid][2]) for guid in flame_guids if guid in units and living(units[guid])]
        count = sum(1 for guid in back if guid in units and living(units[guid]))
        return wedge_fire((boss[1], boss[2]), flames, centre, wedge_row_count(max(count, 1)))

    rows = []
    for cast in trace.of("cast"):
        if cast.get("sp") != SPELL_SPINNING_UP or not low <= cast["t"] < high:
            continue
        start = cast["t"]
        swept = [when for when in sweeps if start <= when < start + SPIN_WINDOW_MS]
        stop = swept[-1] + 1 if swept else start + SPIN_WINDOW_MS

        prior = [mark for mark in marks if mark["t"] < start]
        reaim = next((mark for mark in marks if start <= mark["t"] < stop and mark["kind"] == "reaim"), None)
        settle = next((mark for mark in marks if start <= mark["t"] < stop + WEDGE_SETTLE_LOOK_MS
                       and mark["kind"] in ("fire", "keep")), None)
        aimed = reaim["bearing"] if reaim else (prior[-1]["bearing"] if prior else 0)
        taken = settle["bearing"] if settle and settle["kind"] == "fire" else aimed
        read = settle["t"] if settle else stop
        later = min(read + WEDGE_LATER_MS, high)

        mates: list[float] = []
        last = None
        for index, when in enumerate(samples.stamps):
            if not stop <= when < min(stop + WEDGE_AFTER_MS, high):
                continue
            if last is not None and when - last < CONE_MATE_SAMPLE_MS:
                continue
            last = when
            units = samples.rows(index)
            boss = next((units[guid] for guid in vx if guid in units), None)
            if not boss:
                continue
            bearings = [math.atan2(units[guid][2] - boss[2], units[guid][1] - boss[1])
                        for guid in back if guid in units and living(units[guid])]
            if len(bearings) > 1:
                mates.append(statistics.mean(
                    sum(1 for other in bearings
                        if abs((other - mine + math.pi) % (2 * math.pi) - math.pi) < BURST_HALF_ANGLE) - 1
                    for mine in bearings))

        after_high = min(stop + WEDGE_AFTER_MS, high)
        flames_taken = sum(rec.get("a", 0) for rec in trace.of("dmg")
                           if rec.get("sp") == SPELL_FLAMES and rec.get("d") in back and stop <= rec["t"] < after_high)
        deaths = [rec["g"] for rec in combat_deaths(trace) if stop <= rec["t"] < after_high]
        healed = sum(rec.get("a", 0) - rec.get("oh", 0) for rec in trace.of("heal")
                     if rec.get("d") in roster and stop <= rec["t"] < after_high)

        turn = abs((taken - aimed + 180) % 360 - 180)
        rows.append({
            "t": start, "stop": stop, "reaim": reaim["bearing"] if reaim else None, "settle": settle,
            "aimed": aimed, "taken": taken, "turn": turn,
            "fire_left": (fire_at(read, math.radians(aimed)), fire_at(later, math.radians(aimed))),
            "fire_taken": (fire_at(read, math.radians(taken)), fire_at(later, math.radians(taken))),
            "mates": statistics.mean(mates) if mates else None,
            "flames": flames_taken, "dead": sum(1 for guid in deaths if guid in back),
            "heal_moving": role_shares(trace, stop, after_high).get("heal", {}).get("moving"),
            "healed": healed,
            "raid_dead": collections.Counter(trace.role(guid) for guid in deaths if guid in roster),
        })
    return rows


def show_wedge(trace: Trace) -> None:
    print("WEDGE")
    rows = wedge_rows(trace)
    if not rows:
        print("  no phase 2 barrage in this pull")
        return

    def pair(values) -> str:
        return " -> ".join("-" if value is None else str(value) for value in values)

    for row in rows:
        settle = row["settle"]
        if settle is None:
            decided = "no settle note (beams ran past phase 2, or a build without it)"
        else:
            decided = (f"{settle['kind']} {settle['bearing']} at {clock(settle['t'])}"
                       f" ({settle['before']}>{settle['after']} burning in its footprint)")
        reaim = "no re-aim" if row["reaim"] is None else f"reaim {row['reaim']}"
        print(f"  {clock(row['t'])} barrage, beams off {clock(row['stop'])}: {reaim}; {decided}; turn {row['turn']}")
        print(f"       live Flames under {row['aimed']} {pair(row['fire_left'])}"
              + ("" if row["taken"] == row["aimed"] else f", under {row['taken']} {pair(row['fire_taken'])}")
              + f" (at the settle, {WEDGE_LATER_MS // 1000} s later)")
        mates = "-" if row["mates"] is None else f"{row['mates']:.1f}"
        print(f"       the {WEDGE_AFTER_MS // 1000} s after the beams: ranged/healer cone-mates {mates},"
              f" Flames on them {row['flames'] // 1000}k, {row['dead']} of them dead")
        moved = "-" if row["heal_moving"] is None else f"{row['heal_moving'] * 100:.0f}%"
        dead = ", ".join(f"{role} {count}" for role, count in sorted(row["raid_dead"].items()))
        print(f"       healers moving {moved}, healed {row['healed'] // 1000}k,"
              f" raid dead {sum(row['raid_dead'].values())}" + (f" ({dead})" if dead else ""))
    print("\n  footprint: the hmwedge rows off VX-001 at +-60 deg, grown by the 5 yd fire screen; the settle note"
          " counts burning nodes, the live counts every living Flames (Spread); cone-mates are the other ranged"
          " and healers inside one's 60 deg Rapid Burst cone off VX-001, 1 s samples; healed is effective healing"
          " (overheal off) landed on the raid")


def sacrifice_casts(trace: Trace, samples: Samples, roster, deaths: list[dict], low: int, high: int,
                    beams_off: int | None) -> list[dict]:
    guardian = [rec for rec in trace.of("aura")
                if rec.get("sp") == SPELL_DIVINE_GUARDIAN and not rec.get("r") and rec.get("d") in roster]
    ended = [rec for rec in trace.of("aura") if rec.get("sp") == SPELL_DIVINE_SACRIFICE and rec.get("r")]
    jobs = notes(trace, "mimiron.sacrifice")

    rows = []
    for cast in trace.of("cast"):
        when, caster = cast["t"], cast.get("s")
        if cast.get("sp") != SPELL_DIVINE_SACRIFICE or not low <= when < high or caster not in roster:
            continue

        def covered(within: int) -> int:
            return len({rec["d"] for rec in guardian
                        if rec.get("s") == caster and 0 <= rec["t"] - when <= within})

        units = samples.before(when)
        health = [seen[caster][5] for seen in samples.window(when, when + SACRIFICE_LOW_MS) if caster in seen]
        note = next((rec for rec in jobs
                     if rec.get("g") == caster and 0 <= rec["t"] - when <= FLEE_NOTE_LAG_MS), None)
        rows.append({
            "t": when, "caster": caster, "after": None if beams_off is None else when - beams_off,
            "slot": str(note.get("txt", "")).split()[0] if note else None,
            "at_once": covered(GUARDIAN_AT_ONCE_MS), "covered": covered(GUARDIAN_MS),
            "alive": sum(1 for guid, unit in units.items() if guid in roster and living(unit)),
            "raid": raid_hp(units, roster),
            "health": units[caster][5] if caster in units else None,
            "lowest": min(health) if health else None,
            "transfer": next((rec["t"] - when for rec in ended if rec.get("d") == caster and rec["t"] >= when), None),
            "died": next((rec["t"] - when for rec in deaths
                          if rec["g"] == caster and 0 <= rec["t"] - when <= SACRIFICE_DEATH_MS), None)})
    return rows


def sacrifice_rows(trace: Trace) -> list[dict]:
    roster = roster_guids(trace)
    samples = Samples(trace)
    fallen = combat_deaths(trace)
    spins = [rec["t"] for rec in trace.of("cast") if rec.get("sp") == SPELL_SPINNING_UP]

    rows = []
    for low, high, label in phases(trace):
        if label not in ("P2", "P4"):
            continue
        if label == "P4":
            high = pull_end(trace) + 1
        spin = next((when for when in spins if low <= when < high), None)
        beams_off = None if spin is None else spin + BEAMS_OFF_MS
        deaths = [rec for rec in fallen if low <= rec["t"] < high]
        rows.append({
            "label": label, "span": (low, high), "beams_off": beams_off,
            "casts": sacrifice_casts(trace, samples, roster, fallen, low, high, beams_off),
            "opening": sum(1 for rec in deaths if beams_off is None or rec["t"] < beams_off),
            "storm": sum(1 for rec in deaths if STORM_LOW_MS <= rec["t"] - low < STORM_HIGH_MS),
            "pulse": sum(1 for rec in deaths if killing_spell(rec) in SPELL_HAND_PULSE)})
    return rows


def show_sacrifice(trace: Trace) -> None:
    print("SACRIFICE")
    rows = sacrifice_rows(trace)
    if not rows:
        print("  no phase 2 or 4 in this pull")
        return

    def pct(value) -> str:
        return "-" if value is None else f"{value:.0f}%"

    for row in rows:
        low = row["span"][0]
        beams = "no Laser Barrage" if row["beams_off"] is None else (
            f"first beams off {clock(row['beams_off'])}, {(row['beams_off'] - low) / 1000:.1f} s in")
        deaths = (f"{row['storm']} dead {STORM_LOW_MS // 1000}-{STORM_HIGH_MS // 1000} s in"
                  if row["label"] == "P2" else
                  f"{row['pulse']} dead to Hand Pulse, {row['opening']} dead before the beams went off")
        print(f"  {row['label']:4} from {clock(low)}: {beams}; {deaths}")
        for cast in row["casts"]:
            when = "" if cast["after"] is None else f" {cast['after'] / 1000:+.1f} s off the beams"
            job = "class cast" if cast["slot"] is None else f"job slot {cast['slot']}"
            transfer = "never off" if cast["transfer"] is None else f"off after {cast['transfer'] / 1000:.1f} s"
            died = "" if cast["died"] is None else f", DIED {cast['died'] / 1000:.1f} s after"
            print(f"       {clock(cast['t'])}{when}, {job}: {trace.name(cast['caster'])}"
                  f" ({trace.role(cast['caster'])}), Divine Guardian on {cast['at_once']} at once,"
                  f" {cast['covered']} of {cast['alive']} in all, raid at {pct(cast['raid'])};"
                  f" transfer {transfer}, caster {pct(cast['health'])}, lowest {pct(cast['lowest'])}{died}")
        if not row["casts"]:
            print("       no Divine Sacrifice")
    print(f"\n  the beams go off {BEAMS_OFF_MS // 1000} s after Spinning Up's cast; lowest is over the"
          f" {SACRIFICE_LOW_MS // 1000} s after the cast, a death within {SACRIFICE_DEATH_MS // 1000} s of it;"
          " phase 4 runs to the end of the pull")


# ----------------------------------------------------------------------------------------------- pace

def yards_walked(trace: Trace, samples: Samples, low: int, high: int) -> collections.Counter:
    """Yards the raid's bots walked in `[low, high)`, by the mover behind each walk."""
    roster = roster_guids(trace) - trace.humans
    moves = accepted_moves(trace)
    stamps = {guid: [rec["t"] for rec in recs] for guid, recs in moves.items()}
    out: collections.Counter = collections.Counter()
    last: dict[int, tuple[float, float]] = {}
    for index in range(bisect.bisect_left(samples.stamps, low), bisect.bisect_left(samples.stamps, high)):
        when, units = samples.stamps[index], samples.rows(index)
        for guid in roster:
            row = units.get(guid)
            if not row or not living(row):
                last.pop(guid, None)
                continue
            was, last[guid] = last.get(guid), (row[1], row[2])
            step = math.dist(was, last[guid]) if was else 0.0
            if not 0.25 < step < STEP_MAX:
                continue
            leg = bisect.bisect_right(stamps.get(guid, []), when) - 1
            known = leg >= 0 and when - stamps[guid][leg] <= ATTRIBUTE_MS
            out[moves[guid][leg].get("by", "?") if known else "?"] += step
    return out


def unit_landings(trace: Trace, samples: Samples, low: int, high: int) -> list[dict]:
    """Each stay of the Aerial Command Unit on the floor in `[low, high)`: seconds into the phase, health
    as it landed and as it rose, and the share of the melee within reach meanwhile."""
    unit = guids_of_entry(trace, NPC_AERIAL_COMMAND_UNIT)
    melee = {guid for guid in roster_guids(trace) - trace.humans if trace.role(guid) == "melee"}
    out: list[dict] = []
    stay = None
    for index in range(bisect.bisect_left(samples.stamps, low), bisect.bisect_left(samples.stamps, high)):
        when, units = samples.stamps[index], samples.rows(index)
        row = next((units[guid] for guid in unit if guid in units), None)
        if not row or row[3] >= ACU_FLOOR_Z:
            stay = None
            continue
        if stay is None:
            stay = {"at": when, "until": when, "from": row[5], "to": row[5], "near": 0, "seen": 0}
        stay["until"], stay["to"] = when, row[5]
        for guid in melee:
            if guid in units and living(units[guid]):
                stay["seen"] += 1
                stay["near"] += math.dist(units[guid][1:3], row[1:3]) <= MELEE_REACH
        if when - stay["at"] >= FLOOR_STAY_MS and stay not in out:
            out.append(stay)
    return [{"after": (stay["at"] - low) / 1000.0, "from": stay["from"], "to": stay["to"],
             "near": stay["near"] / stay["seen"] if stay["seen"] else 0.0} for stay in out]


def shock_rows(trace: Trace, samples: Samples) -> list[dict]:
    """Each Shock Blast against the melee standing in reach as its cast began: seconds until each stood
    `SHOCK_CLEAR` yd off, seconds out of reach, and whom the blast hit."""
    chassis = guids_of_entry(trace, NPC_LEVIATHAN_MKII)
    melee = {guid for guid in roster_guids(trace) - trace.humans if trace.role(guid) == "melee"}
    hits = [(rec["t"], rec["d"]) for rec in trace.of("dmg")
            if rec.get("sp") == SPELL_SHOCK_BLAST and rec.get("d") in roster_guids(trace)]
    out: list[dict] = []
    for rec in trace.of("cast"):
        when = rec["t"]
        if rec.get("sp") != SPELL_SHOCK_BLAST or rec.get("s") not in chassis or (
                out and when - out[-1]["t"] < SHOCK_CAST_MS):
            continue
        off: dict[int, list[tuple[int, float]]] = collections.defaultdict(list)
        for index in range(bisect.bisect_left(samples.stamps, when),
                           bisect.bisect_left(samples.stamps, when + SHOCK_WATCH_MS)):
            units = samples.rows(index)
            row = next((units[guid] for guid in chassis if guid in units), None)
            for guid in melee if row else ():
                if guid in units and living(units[guid]):
                    off[guid].append((samples.stamps[index] - when, math.dist(units[guid][1:3], row[1:3])))
        clear, away = [], []
        for path in off.values():
            if path[0][1] > MELEE_REACH or path[-1][0] < SHOCK_WATCH_MS - HOLE_MS:
                continue
            clear.append(next((ms / 1000.0 for ms, yards in path if yards >= SHOCK_CLEAR), None))
            left = next((ms for ms, yards in path if yards > MELEE_REACH), None)
            if left is not None:
                back = next((ms for ms, yards in path if ms > SHOCK_CAST_MS and yards <= MELEE_REACH), SHOCK_WATCH_MS)
                away.append((back - left) / 1000.0)
        out.append({"t": when, "clear": clear, "away": away,
                    "hits": [guid for at, guid in hits if when <= at < when + SHOCK_CAST_MS + 2000]})
    return out


def pace_rows(trace: Trace) -> dict:
    spans = phases(trace)
    samples = Samples(trace)
    sprays = [rec["t"] for rec in trace.of("dmg")
              if rec.get("sp") == SPELL_WATER_SPRAY and rec.get("d") in roster_guids(trace)]
    span = span_of(spans, "P3")
    phase3 = None
    if span:
        low, high = span
        yards = yards_walked(trace, samples, low, high)
        phase3 = {"span": span, "landings": unit_landings(trace, samples, low, high),
                  "dead": sum(1 for rec in combat_deaths(trace) if low <= rec["t"] < high),
                  "sidestep": yards[FIREBOT_STEP], "walked": sum(yards.values()),
                  "sprayed": sum(1 for when in sprays if low <= when < high)}
    return {"p3": phase3, "sprayed": len(sprays),
            "shock": [{**row, "phase": phase_at(spans, row["t"])} for row in shock_rows(trace, samples)]}


def show_pace(trace: Trace) -> None:
    print("PACE")
    rows = pace_rows(trace)
    phase3 = rows["p3"]
    if phase3:
        low, high = phase3["span"]
        print(f"  P3 {(high - low) / 1000:.0f} s, {phase3['dead']} dead; walked {phase3['walked']:.0f} yd,"
              f" {phase3['sidestep']:.0f} of it fire bot sidesteps; Water Spray hits {phase3['sprayed']},"
              f" {rows['sprayed']} in the whole pull")
        for index, stay in enumerate(phase3["landings"], 1):
            print(f"      landing {index} at {stay['after']:.0f} s: unit {stay['from']:.0f}% to {stay['to']:.0f}%,"
                  f" melee in reach {stay['near'] * 100:.0f}% of it")
    else:
        print("  no phase 3 in this pull")
    for row in rows["shock"]:
        clear = [when for when in row["clear"] if when is not None]
        away = f"out of reach {statistics.mean(row['away']):.1f} s" if row["away"] else "nobody in reach left"
        late = f", the last one clear after {max(clear):.1f} s" if clear else ""
        print(f"  Shock Blast {clock(row['t'])} {row['phase']}: {len(row['clear'])} melee in reach, {away}{late};"
              f" {len(row['hits'])} hit")
    print(f"\n  in reach is {MELEE_REACH:.0f} yd centre to centre, clear is {SHOCK_CLEAR:.0f}; a landing counts from"
          f" {FLOOR_STAY_MS / 1000:.1f} s on the floor")


SECTIONS = (
    ("phases", "phase spans and deaths by phase", show_phases),
    ("heal", "the phase 2 healing race, 2.5 s at a time, cooldowns included", show_heal),
    ("walk", "walking time per phase and role, by mover", show_walk),
    ("flips", "A-B-A between moves, and formation yards by cause", show_flips),
    ("burst", "Rapid Burst carrier, cone and outside ticks, melee/ranged cross", show_burst),
    ("bomb", "Frost Bomb evacuations and where escapes landed", show_bomb),
    ("slots", "formation slot churn per phase", show_slots),
    ("spin", "each Laser Barrage window and the storm after it", show_spin),
    ("fire", "fire dodges against the ticks behind them, where they went, and the formation's detours",
     show_fire),
    ("handover", "the phase 1 to 2 handover: hold band and walk in, where the bots stood, mana and drinks",
     show_handover),
    ("pocket", "the phase 2 to 3 and 3 to 4 handovers: the pocket the raid held, where each seed landed,"
     " and the fire near the room centre as the next phase opened", show_pocket),
    ("opening", "the pull's opening: the raid in the north pocket before the pull and as the first seed wave"
     " landed, when it left, the MK II's pickup, and phase 1's Flames", show_opening),
    ("mines", "Proximity Mine hits and kills by what was moving the bot, legs that passed a live mine, and"
     " standing hits a mine step should have spared, by the barrage band", show_mines),
    ("p3", "phase 3 fire bots, Water Spray, the Junk Bot pile and what each core landing was worth",
     show_p3),
    ("junk", "phase 3 Junk Bots: whom they were on and hit, the main tank's aim and taunts, and the melee aim"
     " at them", show_junk),
    ("unreach", "the MK II's cannot-reach flag: whom it named, for how long, and its health rising under it",
     show_unreach),
    ("firebots", "phase 3 on, per phase: fire bots alive, Flames, Water Spray and Deafening Siren on the raid,"
     " aim at fire bots and the splash guard", show_firebots),
    ("bombbots", "Bomb Bots: how each ended, chased and collateral blast victims, the step-outs and their"
     " length", show_bombbots),
    ("acutank", "phase 4: whom the ACU targeted and hit with Plasma Ball, and what the off-tank aimed at",
     show_acutank),
    ("p4pace", "phase 4 pace: the parts' health every 30 s and their loss rate, the ACU's height over the chassis,"
     " per role the time aimed at the ACU or the pair and what it dealt meanwhile, and at an ACU behind both,"
     " each Magnetic Core and when the ACU landed", show_p4pace),
    ("pulse", "phase 4 Hand Pulse: healers hit per pulse, healers in reach of melee after a Shock Blast"
     " escape and how far, Hand Pulse damage against healing, Hand Pulse deaths after one, and when two"
     " healers were out", show_pulse),
    ("mana", "healer mana as phases 2, 3 and 4 open, and when each Hymn of Hope and Shadowfiend went out",
     show_mana),
    ("rockets", "Rocket Strike: the rocket dodge's outcomes per phase, and each Rocket Strike death with the"
     " dodge and the leg before it", show_rockets),
    ("floor", "moves sent off the room's floor, bot-seconds above it, and each stretch with the move before it",
     show_floor),
    ("wedge", "phase 2 barrages: the re-aim, the move off fire once the beams stop and its turn, Flames under"
     " the wedge before and after, and in the 25 s after the ranged and healers' cones, healers moving, healing"
     " and deaths", show_wedge),
    ("sacrifice", "phases 2 and 4: each Divine Sacrifice against the end of the first Laser Barrage, how many got"
     " Divine Guardian, when the damage transfer came off the caster, his health and death after it, and the storm"
     " and Hand Pulse deaths",
     show_sacrifice),
    ("pace", "phase 3's length, each landing's health and melee reach, fire bot sidestep yards and Water Spray"
     " hits, and per Shock Blast how long melee were out of reach and whom it hit", show_pace),
)
SUMMARY = ("phases",)


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
