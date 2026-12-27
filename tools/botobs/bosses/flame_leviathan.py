#!/usr/bin/env python3
"""Score a Flame Leviathan pull from a RaidObs trace."""
from __future__ import annotations

import bisect
import collections
import math
import pathlib
import statistics
import sys

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from raidobs import geometry  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.probes import holder_spans, latch_spans  # noqa: E402
from raidobs.trace import Trace, clock, death_records, roster_guids  # noqa: E402

BOSS_ENTRY = 33113
RETICLE_ENTRY = 33108           # Hodir's Fury's reticle
FURY_STRIKE_ENTRY = 33212       # summoned overhead when the fuse runs out
HAMMER_ENTRIES = {33364, 33365}

SIEGE, DEMOLISHER, CHOPPER = 33060, 33109, 33062
# creature_model_info.CombatReach, which is what WorldObject::GetObjectSize returns.
VEHICLE_SIZE = {SIEGE: 7.7, DEMOLISHER: 2.25, CHOPPER: 1.0}
VEHICLE_NAME = {SIEGE: "siege", DEMOLISHER: "demolisher", CHOPPER: "chopper"}
DEFAULT_OBJECT_SIZE = 0.389     # DEFAULT_WORLD_OBJECT_SIZE, a dynamic object's own size
# a snapshot's power is a percent of these, never energy
ENERGY_POOL = {SIEGE: 100.0, DEMOLISHER: 50.0, CHOPPER: 100.0}

BOSS_REACH = 15.0
RAM_RADIUS = 25.0
RAM_CAST_RANGE = 15.0           # boss_flame_leviathan.cpp: IsWithinCombatRange(victim, 15.0f)
RAM_SPELL = 62376
RAM_HIT_WINDOW_MS = 1000        # a blast's dmg rows land within this of its cast
RAM_HIT_LEAD_MS = 50            # and can be written a few ms before the cast row itself
ELECTROSHOCK_RADIUS = 25.0      # cone radius; the cone adds his reach, so 40 yd from his centre
VENT_RUSH_LEAD_MS = 5000        # ULDUAR_FL_VENT_RUSH_LEAD_MS
VENT_APPROACH_LEAD_MS = 2000    # ULDUAR_FL_VENT_APPROACH_LEAD_MS, when the reserve leaves its hold
RAM_CONE_RADIUS = geometry.radius("ULDUAR_FL_RAM_CONE_RADIUS")
RAM_CONE_HALF_DEG = 50.0        # ULDUAR_FL_RAM_CONE_HALF_ANGLE, in degrees
FIRE_CANNON_MIN = geometry.radius("ULDUAR_FL_FIRE_CANNON_MIN_RANGE")
# spell_thorims_hammer: full damage inside HAMMER_RADIUS, then base / max(dist - 6, 1). So a strike
# reaches every hull on the map and only the circle is dodgeable; the rest is a floor.
HAMMER_FALLOFF_FLOOR = 6.0
HAMMER_SPELL = 62912            # what npc_thorims_hammer casts at the mark
FURY_RADIUS = geometry.radius("ULDUAR_FL_FURY_RADIUS")
HAMMER_RADIUS = geometry.radius("ULDUAR_FL_HAMMER_RADIUS")
INFERNO_RADIUS = geometry.radius("ULDUAR_FL_INFERNO_RADIUS")
HAZARD_MARGIN = geometry.radius("ULDUAR_FL_TOWER_HAZARD_MARGIN")
FURY_ARMED_MS = 6500            # ULDUAR_FL_FURY_ARMED_MS
FURY_STRIKE_WINDOW_MS = 4000    # how long after 33212 appears a 62297 row still belongs to it
SPELL_FURY_STUN = 62297

ADD_ENTRIES = {33387: "Writhing Lasher", 34275: "Ward of Life"}
# 62947 -> 33387 DurationIndex 1 and 62907 -> 34275 DurationIndex 27. An add gone after exactly this long
# timed out, which it only does with npc_freya_ward_summon unbound or its despawn type overwritten.
ADD_SUMMON_MS = {33387: 10000, 34275: 3000}
ADD_TIMEOUT_SLACK_MS = 700
LASH_SPELL = 65062

VENT_TICK = 63847               # SPELL_FLAME_VENTS_TRIGGER, one cast per tick of the 62396 channel
VENT_TICKS_FULL = 11            # what a channel that runs its whole 10 s emits
VENT_GAP_MS = 4000              # ticks are ~1 s apart, so a longer gap is a new channel

INFERNO_SPELL = 62910           # the ground fire, a dynamic object rather than a creature

SPEED_NOTE = "fl.speed"         # the gunner's Increased Speed landed on its demolisher
SPEED_CARRY_MS = 10000          # one from just before the span is still carrying the escape

GRAB_CRATE = 62482
CRATE_CREDIT_SPELL = 62496      # cast once per Grab Crate hit, repeats on the same crate included
CRATE_DESPAWN_MS = 1300         # spell_vehicle_grab_pyrite's despawn delay
CRATE_CREDIT = 25
GRAB_LIMIT = 30
TOP_UP_MS = 20000
FULL_ENERGY = 40
CRATE_GRAB_RANGE = geometry.radius("ULDUAR_FL_CRATE_GRAB_RANGE")
LIFT_NOTE = "fl.lift"           # "<lift guid counter> <x> <y>", a gunner's rocket and where it was aimed
BARREL_RANGE = 70.0
BARREL_COST = 5
BARREL_STATES = ("burst", "refresh", "hold", "dry", "fail", "not boss")
LOSS_WINDOW_MS = 10000          # Blue Pyrite's duration: whatever stopped the refresh happened inside it
LAPSE_SLACK_MS = 100            # two landings this much over the duration apart still refreshed it
LAPSE_STACKS = 5                # a stack worth keeping: fewer cost the raid little
LAPSE_DRIVE_MS = (5000, 1000)   # before the loss: when a barrel would have had to leave to save the stack
PASS_NOTE = "fl.pass"           # "<stacks> <ms left> <yd> [turn]", a barrel thrown while kiting or dodging
PASS_FLIGHT_MS = 5000           # ULDUAR_FL_PYRITE_FLIGHT_TIMEOUT_MS
PASS_FRONT_DEG = 60.0           # half of CAST_ANGLE_IN_FRONT
PASS_RANGE = (10.0, BARREL_RANGE)

STAND_FROM_MS = 9000            # before that they drive up from the staging line
STAND_STILL_YD = 1.0            # yd/s
GUN_WATCH_FROM_MS = 25000
LOAD_FUEL_MS = 30000             # how long after its gunner left a demolisher's fuel is watched

CANNON_HIT, PYRITE_TICK, BARREL_HIT = 62357, 68605, 62489
HITS_LOGGED_PER_MIN = 20

DRIVE_ACTION = "flame leviathan drive"
VENT_ACTION = "flame leviathan interrupt vents"
RUSH_SPEED = 20.0               # yd/s: no hull drives this fast, so a faster step is a Steam Rush
RUSH_COST = 40                  # ULDUAR_FL_STEAM_RUSH_COST
RUSH_COOLDOWN_MS = 15000        # Steam Rush 62346's own cooldown
PURSUED_FLAP_MS = 1500
PURSUED_NOTE_LAG_MS = 5000      # fl.pursued lands up to ~4 s after the aura it names
REVERSAL_WINDOW_MS = 1000       # a dodge leg turning back on the last one this soon is flipping sides
REVERSAL_DEG = 120.0

# The four NPC_FREYA_WARD_TARGET spawn points, boss_flame_leviathan.cpp SummonTowerHelpers.
ARENA_CORNERS = [(159.4, 64.1), (382.9, 74.0), (374.0, -141.0), (157.7, -140.3)]
CORNER_STANDOFF = geometry.radius("ULDUAR_FL_CORNER_STANDOFF")
CORNER_HOLD_RADIUS = geometry.radius("ULDUAR_FL_CORNER_HOLD_RADIUS")
POSTED_YD = 15.0                # a siege hull this close to its post point is holding it
SPAWN_YD = 10.0                 # measured spawns land 0-7.6 yd from the corner point
WAVE_WINDOW_MS = 3000
WARD_WAVE_MS = 32400            # npc_freya_ward's repeat, so a post that clears inside it is ready for the next
KNOCKBACK_YD = 10.0             # an add moving this far inside a second was thrown

# Weapon bands off Spell.dbc, as (vehicle entry, min, max, label). A cone is scored on range alone,
# so the cone rows are an upper bound; facing is the action's problem, not this table's.
WEAPON_BANDS = [
    (SIEGE, 10.0, 70.0, "siege turret, Fire Cannon"),
    (SIEGE, 0.0, 15.0, "siege driver, Ram cone"),
    (DEMOLISHER, 0.0, 50.0, "demo gunner, Mortar"),
    (DEMOLISHER, 10.0, 70.0, "demo driver, Hurl Boulder"),
    (DEMOLISHER, 0.0, 15.0, "demo driver, Ram cone"),
    (CHOPPER, 0.0, 35.0, "chopper, Sonic Horn cone"),
]
SPLASH_YD = 20.0                # Fire Cannon and Hurl Boulder, EffectRadiusIndex 9
MELEE_YD = 8.0                  # close enough for Lash (0-5 yd) plus a snapshot's worth of travel
ATTRITION_WINDOW_MS = 5000
CREW_YD = 8.0

# keep in step with Seat in FlameLeviathanCommon.h, fl.seat writes its raw values
SEAT_NAMES = {"0": "gone", "1": "siege driver", "2": "siege gunner", "3": "demolisher driver",
              "4": "demolisher gunner", "5": "catapult", "6": "his seat", "7": "chopper driver",
              "8": "chopper passenger", "9": "on foot"}
ON_HIS_SEAT, ON_FOOT, CHOPPER_PASSENGER, DEMO_GUNNER = "6", "9", "8", "4"
SIEGE_GUNNER = "2"
CHOPPER_DRIVER, CATAPULT = "7", "5"
RIDE_BRANCHES = {"pickup": ("pickup", "pickup:detour"), "ferry": ("ferry", "ferry:detour")}
BOUNCE_MS = 4000
LOAD_SPELL = 64414
GUN_LOSS_LOOKBACK_MS = 4000
GRAB_RACE_MS = 2000
STACKED_LOAD_MS = 300
CREW_TIERS = ("rider", "hunter", "other")
ABOARD_MS = 500
GUN_SEAT_WATCH_MS = 30000
LAND_WINDOW_MS = 3000
JUMP_NOTE_MS = 1000
FIRST_AID_KIT = 64660

TURRET_ENTRY = 33142
HUNTER_CLASS = 3
TURRET_SPOTS = {"rear-left": (0.6, 3.0), "rear-right": (0.6, -3.0),
                "front-left": (4.0, 1.6), "front-right": (4.0, -1.6)}
RIDER_BEHIND_TURRET = 1.2
SET_FACING_DEG = 45.0
CAST_ARC_DEG = 90.0
BOSS_MOVED_YD = 0.5
RIDER_CAP = {True: 2, False: 1}  # keep in step with ULDUAR_FL_RIDER_CAP_25 and _10
HOOKSHOT_AURA = 62336
RAM_DEBUFF_MS = 20000
KITE_GATES = ("in his Ram range", "out of range, Ram debuff on", "out of range, no debuff")
KITE_WALL_INSET = geometry.radius("ULDUAR_FL_KITE_WALL_INSET")
KITE_CORNER_CHAMFER = geometry.radius("ULDUAR_FL_KITE_CORNER_CHAMFER")
KITE_NODE_YD = 0.6
KITE_TOWARD_DEG = 60.0
KITE_PASS_YD = 30.0
KITE_WATCH_MS = 6000
KITE_NEAR_YD = 90.0
KITE_START_MS = 4000
KITE_CLOSING_YD = 8.0
STALL_WINDOW_MS = 4000
STALL_YD = 8.0
OPENING_MS = 5000
GUN_YD = 3.0
GUNNER_LOOKBACK_MS = 180000


def pick(seq, quantile):
    return seq[min(int(len(seq) * quantile), len(seq) - 1)]


def arena_centre() -> tuple[float, float]:
    """ArenaCentre: the mean of the four corners."""
    return (sum(x for x, _ in ARENA_CORNERS) / len(ARENA_CORNERS),
            sum(y for _, y in ARENA_CORNERS) / len(ARENA_CORNERS))


def post_point(index: int) -> tuple[float, float]:
    """CornerPostPoint: ULDUAR_FL_CORNER_STANDOFF in from the corner, toward the centre."""
    cx, cy = arena_centre()
    x, y = ARENA_CORNERS[index]
    length = math.hypot(cx - x, cy - y) or 1.0
    return x + (cx - x) / length * CORNER_STANDOFF, y + (cy - y) / length * CORNER_STANDOFF


def inferno_reach(radius: float, entry: int) -> float:
    """How far from a patch centre a hull of this entry burns: both object sizes are added."""
    return radius + DEFAULT_OBJECT_SIZE + VEHICLE_SIZE.get(entry, 0.0)


def bar_energy(entry: int, percent: float) -> float:
    return percent * ENERGY_POOL[entry] / 100.0


class Frame:
    """One snapshot, split by what each row is."""

    def __init__(self, snap, ents, roster):
        self.t = snap["t"]
        self.boss = None        # (x, y, o, target)
        self.boss_hp = None
        self.hulls = {}         # guid -> (x, y, hp, entry, moving, energy or None, orientation)
        self.bots = {}          # guid -> (x, y, hp)
        self.adds = {}          # guid -> (x, y, hp, target)
        self.reticles = {}      # guid -> (x, y)
        self.strikes = set()    # Hodir's Fury strike NPCs present
        self.hammers = []       # (x, y)
        self.fires = [(row[1], row[2], row[4] or INFERNO_RADIUS)
                      for row in (snap.get("hz") or []) if row[0] == INFERNO_SPELL]

        for row in snap.get("u", []):
            guid, entry = row[0], ents.get(row[0])
            # Columns 7 and 8 arrived in v8 and 12-13 in v13, so a short row is an older trace, not a
            # malformed one. Reading past its end takes down every view in this file at once.
            if entry == BOSS_ENTRY:
                self.boss = (row[1], row[2], row[4], row[7] if len(row) > 7 else 0)
                self.boss_hp = row[5]
            elif entry in VEHICLE_SIZE:
                self.hulls[guid] = (row[1], row[2], row[5], entry, row[8] if len(row) > 8 else 0,
                                    bar_energy(entry, row[13]) if len(row) > 13 else None, row[4])
            elif entry in ADD_ENTRIES:
                self.adds[guid] = (row[1], row[2], row[5], row[7] if len(row) > 7 else 0)
            elif entry == RETICLE_ENTRY:
                self.reticles[guid] = (row[1], row[2])
            elif entry == FURY_STRIKE_ENTRY:
                self.strikes.add(guid)
            elif entry in HAMMER_ENTRIES:
                self.hammers.append((row[1], row[2]))
            elif guid in roster:
                self.bots[guid] = (row[1], row[2], row[5])


class Fight:
    """Everything the views share, built once per trace."""

    def __init__(self, trace: Trace):
        self.trace = trace
        self.roster = roster_guids(trace)
        self.frames = [frame for frame in (Frame(snap, trace.entries, self.roster)
                                           for snap in trace.of("snap") if snap["t"] >= 0) if frame.boss]
        self.times = [frame.t for frame in self.frames]
        self.end = self.times[-1] if self.times else 0
        self.deaths: dict[int, int] = {}
        for rec in death_records(trace):
            self.deaths.setdefault(rec["g"], rec["t"])
        self.pursued = pursued_spans(trace, self)
        self._crews = None
        self._drivers = None
        self._hull_life = None

    def frame_at(self, when: int, tol: int = 1500):
        """The last frame at or before `when`, if it is no older than `tol`."""
        index = bisect.bisect_right(self.times, when) - 1
        if index < 0 or when - self.times[index] > tol:
            return None
        return self.frames[index]

    def frame_after(self, when: int, tol: int = 400):
        """The first frame at or after `when`, if it is no later than `tol`."""
        index = bisect.bisect_left(self.times, when)
        if index >= len(self.frames) or self.times[index] - when > tol:
            return None
        return self.frames[index]

    def pursued_at(self, when: int):
        for guid, start, stop in self.pursued:
            if start <= when < stop:
                return guid
        return None

    def hull_life(self) -> dict[int, dict]:
        """guid -> {entry, first, gone, died}: `gone` is the first frame at 0 hp, or the last sighting."""
        if self._hull_life is None:
            life: dict[int, dict] = {}
            for frame in self.frames:
                for guid, (_x, _y, hp, entry, _mv, _pw, _o) in frame.hulls.items():
                    cell = life.setdefault(guid, {"entry": entry, "first": frame.t, "gone": None, "last": frame.t})
                    cell["last"] = frame.t
                    if hp <= 0 and cell["gone"] is None:
                        cell["gone"] = frame.t
            for cell in life.values():
                cell["died"] = cell["gone"] is not None or cell["last"] < self.end - 1000
                cell["gone"] = cell["gone"] if cell["gone"] is not None else cell["last"]
            self._hull_life = life
        return self._hull_life

    def crews(self) -> dict[int, int]:
        """bot -> the hull it rode most in the first minute, by proximity."""
        if self._crews is None:
            seen: dict[int, collections.Counter] = collections.defaultdict(collections.Counter)
            for frame in self.frames:
                if frame.t > 60000:
                    break
                for bot, (bx, by, _hp) in frame.bots.items():
                    near = geometry.nearest((bx, by), {g: (h[0], h[1]) for g, h in frame.hulls.items() if h[2] > 0})
                    if near and near[1] <= CREW_YD:
                        seen[bot][near[0]] += 1
            self._crews = {bot: counts.most_common(1)[0][0] for bot, counts in seen.items() if counts}
        return self._crews

    def drivers(self) -> dict[int, int]:
        """hull -> the bot whose drive moves were issued from it."""
        if self._drivers is None:
            votes: dict[int, collections.Counter] = collections.defaultdict(collections.Counter)
            for rec in self.trace.of("move"):
                if rec.get("by") != DRIVE_ACTION:
                    continue
                frame = self.frame_at(rec["t"])
                bot = frame.bots.get(rec.get("g")) if frame else None
                if not bot:
                    continue
                near = geometry.nearest((bot[0], bot[1]), {g: (h[0], h[1]) for g, h in frame.hulls.items()})
                if near and near[1] <= CREW_YD:
                    votes[near[0]][rec["g"]] += 1
            self._drivers = {hull: counts.most_common(1)[0][0] for hull, counts in votes.items()}
        return self._drivers


def fight(trace: Trace) -> Fight:
    cached = getattr(trace, "_fl_fight", None)
    if cached is None:
        cached = Fight(trace)
        trace._fl_fight = cached
    return cached


def pursued_spans(trace: Trace, fl: Fight) -> list[tuple[int, int, int]]:
    """`(hull, start, stop)` per Pursued span, from `fl.pursued`, with the same hull coming back inside
    PURSUED_FLAP_MS merged into one span. Falls back to the boss's target column."""
    spans: list[list[int]] = []
    for held, start, stop in latch_spans(trace, "fl.pursued", fl.end):
        if not held.isdigit() or held == "0":
            continue
        guid = int(held)
        if spans and spans[-1][0] == guid and start - spans[-1][2] <= PURSUED_FLAP_MS:
            spans[-1][2] = stop
        else:
            spans.append([guid, start, stop])
    if spans:
        return [tuple(span) for span in spans]

    for frame in fl.frames:
        target = frame.boss[3]
        if target not in frame.hulls:
            continue
        if spans and spans[-1][0] == target and frame.t - spans[-1][2] <= PURSUED_FLAP_MS:
            spans[-1][2] = frame.t
        else:
            spans.append([target, frame.t, frame.t])
    return [tuple(span) for span in spans]


def value_at(spans, when: int, default=None):
    for held, start, stop in spans or ():
        if start <= when < stop:
            return held
    return default


def edge_gap(hull, boss) -> float:
    return math.hypot(hull[0] - boss[0], hull[1] - boss[1]) - BOSS_REACH - VEHICLE_SIZE[hull[3]]


def as_guid(value) -> int:
    """A guid note payload as an int, 0 for none."""
    return int(value) if value and str(value).isdigit() else 0


def drive_branch_at(fl: Fight):
    """`(hull, t) -> fl.drive branch` of the bot driving that hull, or "no bot driver"."""
    drives = holder_spans(fl.trace, "fl.drive", fl.end)
    drivers = fl.drivers()

    def branch(hull: int, when: int) -> str:
        bot = drivers.get(hull)
        return value_at(drives.get(bot), when, "-") if bot else "no bot driver"
    return branch


def first_within(track: list[tuple[int, float]], reach: float) -> int | None:
    """The first `t` of `[(t, distance)]` at or inside `reach`."""
    return next((when for when, distance in track if distance <= reach), None)


def first_rush(points: list[tuple[int, float, float]]) -> int | None:
    """The first `t` of `[(t, x, y)]` a hull leaves faster than any hull drives: a Steam Rush."""
    rushes = rush_times(points)
    return rushes[0] if rushes else None


def rush_times(points: list[tuple[int, float, float]], gap_ms: int = 1500) -> list[int]:
    """Every `t` of `[(t, x, y)]` a charge starts, one per charge however many frames it spans."""
    out: list[int] = []
    for (t0, x0, y0), (t1, x1, y1) in zip(points, points[1:]):
        dt = (t1 - t0) / 1000.0
        if 0 < dt <= 0.4 and math.hypot(x1 - x0, y1 - y0) / dt > RUSH_SPEED:
            if not out or t0 - out[-1] > gap_ms:
                out.append(t0)
    return out


def rush_ready(power: list[tuple[int, float]], rushes: list[int], start: int, stop: int,
               cost: float = RUSH_COST, cooldown_ms: int = RUSH_COOLDOWN_MS) -> int | None:
    """The first `t` of a power track `[(t, energy)]` inside `[start, stop]` a siege engine could have
    charged: the energy for it, and no charge in the cooldown before."""
    for when, energy in power:
        if not start <= when <= stop or energy is None or energy < cost:
            continue
        if any(0 <= when - rush < cooldown_ms for rush in rushes):
            continue
        return when
    return None


def reversed_legs(legs: list[tuple[int, float, float]], window_ms: int = REVERSAL_WINDOW_MS,
                  min_deg: float = REVERSAL_DEG) -> int:
    """How many of one hull's legs `[(t, dx, dy)]`, in order, point more than `min_deg` away from the
    leg before and were issued within `window_ms` of it: a dodge flipping sides of what it dodges."""
    count = 0
    for (t0, x0, y0), (t1, x1, y1) in zip(legs, legs[1:]):
        if t1 - t0 > window_ms:
            continue
        turn = abs((math.degrees(math.atan2(y1, x1) - math.atan2(y0, x0)) + 180.0) % 360.0 - 180.0)
        if turn > min_deg:
            count += 1
    return count


def branch_turnbacks(legs: list[tuple[int, float, float, str]], window_ms: int = REVERSAL_WINDOW_MS,
                     min_deg: float = REVERSAL_DEG) -> dict[str, list[int]]:
    out: dict[str, list[int]] = collections.defaultdict(lambda: [0, 0])
    for index, (when, dx, dy, branch) in enumerate(legs):
        out[branch][0] += 1
        if index and reversed_legs([legs[index - 1][:3], (when, dx, dy)], window_ms, min_deg):
            out[branch][1] += 1
    return dict(out)


def wave_repeats(loads: list[tuple[int, int]], starts: list[int]) -> tuple[int, int]:
    waves: dict[int, set[int]] = collections.defaultdict(set)
    for when, demolisher in loads:
        waves[bisect.bisect_right(starts, when)].add(demolisher)
    repeats = chances = 0
    for wave, sent in waves.items():
        if wave - 1 in waves:
            chances += len(sent)
            repeats += len(sent & waves[wave - 1])
    return repeats, chances


def kite_runs(spans, merge_ms: int = PURSUED_FLAP_MS) -> list[list[int]]:
    runs: list[list[int]] = []
    for value, start, stop in spans or ():
        if not str(value).startswith("kite"):
            continue
        if runs and start - runs[-1][1] <= merge_ms:
            runs[-1][1] = max(runs[-1][1], stop)
        else:
            runs.append([start, stop])
    return runs


def run_off_him(start: tuple[float, float], later: tuple[float, float],
                boss: tuple[float, float]) -> float | None:
    dx, dy = later[0] - start[0], later[1] - start[1]
    if math.hypot(dx, dy) < 1.0:
        return None
    off = math.atan2(dy, dx) - math.atan2(boss[1] - start[1], boss[0] - start[0])
    return abs(math.degrees((off + math.pi) % (2 * math.pi) - math.pi))


def stalled_ms(track: list[tuple[int, float, float]], window_ms: int = STALL_WINDOW_MS,
               min_net: float = STALL_YD) -> int:
    total = 0
    back = 0
    for index in range(1, len(track)):
        when, x, y = track[index]
        while track[back][0] < when - window_ms:
            back += 1
        if when - track[back][0] >= window_ms - 500 and math.hypot(x - track[back][1], y - track[back][2]) < min_net:
            total += when - track[index - 1][0]
    return total


def gunner_label(seat: str | None, aboard: bool, dead: bool) -> str:
    if dead:
        return "dead"
    if seat == DEMO_GUNNER:
        return "on its gun" if aboard else "another gun"
    return SEAT_NAMES.get(seat, "none seen") if seat else "none seen"


def vent_window(channels, when: int, lead_ms: int = VENT_RUSH_LEAD_MS) -> str:
    """`chan` inside a Flame Vents channel, `pre` in the `lead_ms` before one, else `-`: the stretch
    the vent reserve dodges by different rules."""
    for start, stop, _ticks in channels:
        if start <= when <= stop:
            return "chan"
        if start - lead_ms <= when < start:
            return "pre"
    return "-"


def side_of_him(boss: tuple[float, float, float], point: tuple[float, float]) -> str:
    """`front`, `flank` or `rear`: where `point` sits against his heading, split at 60 and 120 degrees."""
    off = off_cone_deg(boss, point)
    return "front" if off < 60.0 else ("flank" if off < 120.0 else "rear")


def outside_him(boss: tuple[float, float], point: tuple[float, float]) -> bool:
    """Whether `point` is further from the arena centre than he is: the long way round his circle."""
    cx, cy = arena_centre()
    return math.hypot(point[0] - cx, point[1] - cy) > math.hypot(boss[0] - cx, boss[1] - cy)


def move_outcomes(moves: list[dict]) -> dict[str, list[int]]:
    """`{priority: [issued, refused "wait"]}` over `move` records. `IsWaitingForLastMove` refuses a move
    that is not strictly above the one in flight; other refusals are left out."""
    out: dict[str, list[int]] = {}
    for rec in moves:
        cell = out.setdefault(rec.get("pr", "?"), [0, 0])
        if rec.get("ok") == 1:
            cell[0] += 1
        elif rec.get("r") == "wait":
            cell[1] += 1
    return out


# -------------------------------------------------------------------------------------------- --hulls

CAUSES = ("Mimiron's Inferno", "Thorim's Hammer", "Battering Ram, pursued", "Battering Ram, sphere",
          "adds within 8 yd", "Flame Vents", "nothing positional (Missile Barrage, turrets)")


def vent_channels(trace: Trace):
    """Flame Vents channels as (start, end, ticks). Electroshock is the only thing that ends one early."""
    ticks = sorted(rec["t"] for rec in trace.of("cast") if rec.get("sp") == VENT_TICK)
    out, cur = [], []
    for t in ticks:
        if cur and t - cur[-1] > VENT_GAP_MS:
            out.append((cur[0], cur[-1], len(cur)))
            cur = []
        cur.append(t)
    if cur:
        out.append((cur[0], cur[-1], len(cur)))
    return out


def hull_losses(fl: Fight):
    """Hull health points lost per snapshot interval, by first matching cause: (by cause, by hull and
    cause, hull-seconds by cause)."""
    channels = vent_channels(fl.trace)
    by_cause: collections.Counter = collections.Counter()
    by_hull: dict[int, collections.Counter] = collections.defaultdict(collections.Counter)
    seconds: collections.Counter = collections.Counter()
    for prev, frame in zip(fl.frames, fl.frames[1:]):
        dt = frame.t - prev.t
        if not 0 < dt <= 1500:
            continue
        venting = any(start - 1000 <= frame.t <= stop + 1000 for start, stop, _ in channels)
        pursued = fl.pursued_at(frame.t)
        victim = prev.hulls.get(pursued)
        boss = prev.boss
        for guid, now in frame.hulls.items():
            was = prev.hulls.get(guid)
            if not was or was[2] <= 0:
                continue
            drop = max(0.0, was[2] - now[2])
            x, y, _hp, entry = was[:4]
            size = VEHICLE_SIZE[entry]
            in_ram_range = victim and math.hypot(victim[0] - boss[0], victim[1] - boss[1]) <= (
                BOSS_REACH + RAM_CAST_RANGE + VEHICLE_SIZE[victim[3]] + 3)
            if any(math.hypot(x - fx, y - fy) <= inferno_reach(r, entry) for fx, fy, r in prev.fires):
                cause = CAUSES[0]
            elif any(math.hypot(x - hx, y - hy) <= HAMMER_RADIUS + 3 for hx, hy in prev.hammers):
                cause = CAUSES[1]
            elif guid == pursued and in_ram_range:
                cause = CAUSES[2]
            elif victim and in_ram_range and math.hypot(x - victim[0], y - victim[1]) <= RAM_RADIUS + size:
                cause = CAUSES[3]
            elif any(math.hypot(x - a[0], y - a[1]) <= MELEE_YD + size for a in prev.adds.values() if a[2] > 0):
                cause = CAUSES[4]
            elif venting:
                cause = CAUSES[5]
            else:
                cause = CAUSES[6]
            by_cause[cause] += drop
            by_hull[guid][cause] += drop
            seconds[cause] += dt / 1000.0
    return by_cause, by_hull, seconds


def show_hulls(trace: Trace) -> int:
    fl = fight(trace)
    life = fl.hull_life()
    print("Hulls: what took their health, who rode them, and how each Pursued escape went\n")
    if not life:
        print("  no vehicle rows in this trace")
        return 0

    by_cause, by_hull, seconds = hull_losses(fl)
    total = sum(by_cause.values())
    died = sum(1 for cell in life.values() if cell["died"])
    print(f"  hulls seen {len(life)}, died {died}; hull health lost {total:.0f} points ({total / 100:.1f} hulls)")
    print("\n  share of hull health lost, first matching cause per snapshot interval:")
    for cause, lost in by_cause.most_common():
        rate = 5 * lost / seconds[cause] if seconds[cause] else 0.0
        print(f"     {cause:44s} {100 * lost / total:5.1f}%   {rate:5.2f} pts/5 s over {seconds[cause]:5.0f} hull-s")

    # ---- by spell, off the v13 hull dmg rows ------------------------------------------------------
    maxhp = trace.maxhp
    hits = [rec for rec in trace.of("dmg") if rec.get("d") in life]
    if hits:
        spent = sum(by_hull[guid][cause] * maxhp.get(guid, 0) / 100.0
                    for guid in by_hull for cause in by_hull[guid])
        by_spell = collections.Counter()
        for rec in hits:
            by_spell[rec.get("sp")] += rec.get("a", 0)
        logged = sum(by_spell.values())
        cover = f"{100 * logged / spent:.0f}% of the health lost" if spent else "hull max health unknown"
        print(f"\n  hull damage by spell ({len(hits)} dmg rows, {logged:,} damage, {cover}):")
        for spell, amount in by_spell.most_common(10):
            print(f"     {trace.spell(spell):40s} {100 * amount / logged:5.1f}%")

        # Thorim's Hammer hits every hull on the map, so split the circle from the falloff: only the
        # circle is dodgeable, the rest is a floor.
        strikes = [rec for rec in hits if rec.get("sp") == HAMMER_SPELL]
        if strikes:
            direct = 0
            implied = []
            for rec in strikes:
                frame = fl.frame_at(rec["t"])
                hull = frame.hulls.get(rec["d"]) if frame else None
                gap = min((math.hypot(hull[0] - hx, hull[1] - hy) for hx, hy in frame.hammers),
                          default=math.inf) if hull and frame.hammers else math.inf
                if gap <= HAMMER_RADIUS:
                    direct += 1
                elif gap < math.inf:
                    implied.append(rec.get("a", 0) / hammer_share(gap))
            print(f"\n  Thorim's Hammer: {direct} inside the {HAMMER_RADIUS:.0f} yd circle, {len(implied)} falloff"
                  f" (damage / max(dist - {HAMMER_FALLOFF_FLOOR:.0f}, 1), so every hull on the map is hit)")
            if implied:
                # The trace doesn't say which mark fired, so the nearest is a guess and this is a scale,
                # not a figure.
                print(f"     the falloff hits scale to a direct one of roughly"
                      f" {statistics.median(implied):,.0f}")
    else:
        print("\n  no hull dmg rows: a pre-v13 trace, so the causes above are positional only")

    # ---- per hull ---------------------------------------------------------------------------------
    crews = fl.crews()
    riders: dict[int, list[int]] = collections.defaultdict(list)
    for bot, hull in crews.items():
        riders[hull].append(bot)
    print(f"\n  {'hull':>6s} {'class':10s} {'gone':>9s}  {'top causes':52s} crew")
    for guid, cell in sorted(life.items(), key=lambda kv: kv[1]["gone"]):
        top = ", ".join(f"{cause.split(',')[0].split(' (')[0]} {lost:.0f}" for cause, lost in by_hull[guid].most_common(2))
        gone = clock(cell["gone"]) if cell["died"] else "alive"
        crew = " ".join(trace.name(bot) for bot in sorted(riders[guid], key=trace.name))
        print(f"  {guid & 0xffffffff:6d} {VEHICLE_NAME[cell['entry']]:10s} {gone:>9s}  {top:52s} {crew}")

    # ---- crews on foot ----------------------------------------------------------------------------
    delays, aboard = [], 0
    for bot, hull in crews.items():
        death = fl.deaths.get(bot)
        if death is None or bot in trace.humans:
            continue
        last_on = None
        for frame in fl.frames:
            if frame.t > death:
                break
            spot, ride = frame.bots.get(bot), frame.hulls.get(hull)
            if spot and ride and ride[2] > 0 and math.hypot(spot[0] - ride[0], spot[1] - ride[1]) <= CREW_YD:
                last_on = frame.t
        if last_on is None:
            continue
        delay = (death - last_on) / 1000.0
        if delay <= 0.5:
            aboard += 1
        else:
            delays.append(delay)
    if delays or aboard:
        delays.sort()
        middle = f", median {statistics.median(delays):.1f} s after leaving the hull" if delays else ""
        print(f"\n  bot deaths: {aboard} aboard, {len(delays)} on foot{middle}")

    show_drive_branches(fl)
    show_pursued(fl)
    return 0


def show_drive_branches(fl: Fight) -> None:
    trace = fl.trace
    spans = holder_spans(trace, "fl.drive", fl.end)
    if not spans:
        print("\n  no fl.drive notes: a trace from before the probe")
        return
    print("\n  drive branch share per driver (fl.drive, to the bot's death):")
    for bot, track in sorted(spans.items(), key=lambda kv: trace.name(kv[0])):
        stop = min(fl.deaths.get(bot, fl.end), fl.end)
        held = collections.Counter()
        for value, start, end in track:
            if start < stop:
                held[value] += min(end, stop) - start
        total = sum(held.values())
        if total <= 0:
            continue
        shares = "  ".join(f"{value} {100 * ms / total:.0f}%" for value, ms in held.most_common())
        print(f"     {trace.name(bot):14s} {shares}")

    # A refused re-target leaves the hull driving to a goal up to MaxWaitForMove old.
    life = fl.hull_life()
    hull_of = {bot: hull for hull, bot in fl.drivers().items()}
    by_class: dict[str, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("by") == DRIVE_ACTION and hull_of.get(rec.get("g")) in life:
            by_class[VEHICLE_NAME.get(life[hull_of[rec["g"]]]["entry"], "?")].append(rec)
    if by_class:
        print("\n  drive moves issued / refused 'wait', by hull class and priority:")
        for name, recs in sorted(by_class.items()):
            cells = []
            for priority, (issued, refused) in sorted(move_outcomes(recs).items()):
                if issued + refused:
                    cells.append(f"{priority} {issued}/{refused} ({100 * refused / (issued + refused):.0f}% refused)")
            print(f"     {name:10s} {'  '.join(cells)}")


def pursued_gunner(fl: Fight, seats, hull: int, when: int) -> str:
    gunner = None
    index = bisect.bisect_right(fl.times, when) - 1
    while gunner is None and index >= 0 and fl.frames[index].t >= when - GUNNER_LOOKBACK_MS:
        frame = fl.frames[index]
        ride = frame.hulls.get(hull)
        if ride:
            gunner = next((bot for bot, (bx, by, _hp) in frame.bots.items()
                           if value_at(seats.get(bot), frame.t) == DEMO_GUNNER
                           and math.hypot(bx - ride[0], by - ride[1]) <= GUN_YD), None)
        index -= 1
    if gunner is None:
        return gunner_label(None, False, False)
    frame = fl.frame_at(when)
    spot = frame.bots.get(gunner) if frame else None
    ride = frame.hulls.get(hull) if frame else None
    aboard = bool(spot and ride and math.hypot(spot[0] - ride[0], spot[1] - ride[1]) <= GUN_YD)
    return gunner_label(value_at(seats.get(gunner), when), aboard, fl.deaths.get(gunner, fl.end + 1) <= when)


def show_pursued(fl: Fight) -> None:
    trace = fl.trace
    if not fl.pursued:
        print("\n  no Pursued spans")
        return
    drivers = fl.drivers()
    moves = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("by") == DRIVE_ACTION:
            moves[rec["g"]].append(rec)
    shocks = collections.defaultdict(list)
    for rec in trace.of("act"):
        if rec.get("a") == VENT_ACTION and rec.get("vd") == "OK":
            shocks[rec["g"]].append(rec["t"])
    # The gunner casts Increased Speed, not the driver, so this is keyed by hull rather than by bot.
    crews = fl.crews()
    speeds = collections.defaultdict(list)
    for rec in trace.of("note"):
        if rec.get("k") == SPEED_NOTE and rec["g"] in crews:
            speeds[crews[rec["g"]]].append(rec["t"])

    # The election drops a Pursued engine as the aura lands, and fl.pursued trails the aura by up to ~4 s.
    reserve = latch_spans(trace, "fl.reserve", fl.end)
    seats = holder_spans(trace, "fl.seat", fl.end)

    print("\n  Pursued spans (hull health, first accepted kite move, when a Steam Rush was first ready and")
    print("  when one went out, when the gunner's Increased Speed landed, Electroshocks by its driver,")
    print("  gap from the hull's edge to his at +0/+2/+4 s, where a demolisher's gunner was at the switch;")
    print("  'reserve' held the vent duty at the switch):")
    close_losses = []
    reserve_losses = []
    by_gunner: dict[str, list[float]] = collections.defaultdict(list)
    for hull, start, stop in fl.pursued:
        track = [(f.t, f.hulls[hull], f.boss) for f in fl.frames if start <= f.t <= stop and hull in f.hulls]
        if len(track) < 2 or stop - start < 1500:
            continue
        driver = drivers.get(hull)
        accepted = next((m["t"] for m in moves.get(driver, []) if start <= m["t"] <= stop and m.get("ok") == 1), None)
        rush = ready = None
        if track[0][1][3] == SIEGE:
            rush = first_rush([(t, ride[0], ride[1]) for t, ride, _ in track])
            whole = [(f.t, f.hulls[hull]) for f in fl.frames if hull in f.hulls]
            ready = rush_ready([(t, ride[5]) for t, ride in whole],
                               rush_times([(t, ride[0], ride[1]) for t, ride in whole if t < start]), start, stop)
        fired = sum(1 for t in shocks.get(driver, []) if start <= t <= stop)
        speed = next((t for t in speeds.get(hull, []) if start - SPEED_CARRY_MS <= t <= stop), None)
        gaps = []
        for offset in (0, 2000, 4000):
            frame = fl.frame_after(start + offset)
            ride = frame.hulls.get(hull) if frame and frame.t <= stop else None
            gaps.append(f"{edge_gap(ride, frame.boss):6.1f}" if ride else "     -")
        hp_in, hp_out = track[0][1][2], track[-1][1][2]
        entry = track[0][1][3]
        first_gap = edge_gap(track[0][1], track[0][2])
        if first_gap <= 40:
            close_losses.append(hp_in - hp_out)
        was_reserve = any(as_guid(held) == hull and begin < start and end > start - PURSUED_NOTE_LAG_MS
                          for held, begin, end in reserve)
        if was_reserve:
            reserve_losses.append(hp_in - hp_out)
        gunner = ""
        if entry == DEMOLISHER and seats:
            label = pursued_gunner(fl, seats, hull, start)
            by_gunner[label].append(hp_in - hp_out)
            gunner = f"  gunner {label}"
        take = lambda when: f"+{(when - start) / 1000:.1f}s" if when is not None else "none"  # noqa: E731
        print(f"     {VEHICLE_NAME[entry]:10s} {hull & 0xffffffff:6d} {clock(start):>9s} {(stop - start) / 1000:5.1f}s"
              f"  hp {hp_in:5.1f}->{hp_out:5.1f}  kite {take(accepted):>7s}  ready {take(ready):>7s}"
              f"  rush {take(rush):>7s}  speed {take(speed):>7s}  shocks {fired}"
              f"  gap {' '.join(gaps)}  {trace.name(driver) if driver else '-'}{'  reserve' if was_reserve else ''}{gunner}")
    if by_gunner:
        cells = ", ".join(f"{label} {len(lost)} (median {statistics.median(lost):.0f})"
                          for label, lost in sorted(by_gunner.items(), key=lambda kv: -len(kv[1])))
        print(f"     demolisher spans by where the gunner was, hull health lost: {cells}")
    if close_losses:
        close_losses.sort()
        print(f"     started within 40 yd of his edge: {len(close_losses)} spans, hull health lost median "
              f"{statistics.median(close_losses):.0f} pts, range {close_losses[0]:.0f}-{close_losses[-1]:.0f}")
    if reserve_losses:
        print(f"     Pursued while the vent reserve: {len(reserve_losses)} spans, hull health lost median "
              f"{statistics.median(reserve_losses):.0f} pts")


# ------------------------------------------------------------------------------------------- --pyrite

def crate_duplicates(casts: list[dict], despawn_ms: int = CRATE_DESPAWN_MS) -> dict[str, int]:
    """A Grab Crate ledger from `cast` rows: every grab after the first on the same crate, split by
    whether the same gunner or another one made it, and whether it fell inside the despawn delay."""
    ledger = {"casts": len(casts), "crates": 0, "same": 0, "cross": 0, "later": 0}
    by_crate: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in sorted(casts, key=lambda rec: rec["t"]):
        by_crate[rec.get("tgt")].append(rec)
    ledger["crates"] = len(by_crate)
    for grabs in by_crate.values():
        first = grabs[0]
        for grab in grabs[1:]:
            if grab["t"] - first["t"] > despawn_ms:
                ledger["later"] += 1
            elif grab.get("s") == first.get("s"):
                ledger["same"] += 1
            else:
                ledger["cross"] += 1
    return ledger


def energy_steps(track: list[tuple[int, float]]) -> tuple[int, int]:
    """`(barrels, credits)` off a demolisher's power track `[(t, energy)]`: only barrels spend it and only
    crates refill it. A rise counts once per 25, since the full bar can clip one."""
    barrels = credits = 0
    for (_, before), (_, after) in zip(track, track[1:]):
        delta = after - before
        if delta <= -1.0:
            barrels += max(1, round(-delta / BARREL_COST))
        elif delta >= 1.0:
            credits += max(1, math.ceil(delta / CRATE_CREDIT - 1e-6))
    return barrels, credits


def stack_losses(pyrite, barrel, window_ms: int = LOSS_WINDOW_MS) -> list[tuple[int, int, int, str | None]]:
    """`(t, stacks, landed, cause)` per fall of `fl.pyrite` to 0, `landed` when that stack was reached. The
    cause is the worst `fl.barrel` state in the window before (`dry`, `fail`, `not boss`), else `late`."""
    out = []
    previous, reached = 0, 0
    for value, start, _stop in pyrite:
        count = int(value) if value.isdigit() else 0
        if count == 0 and previous:
            seen = {held for held, begin, stop in barrel or () if begin < start and stop > start - window_ms}
            cause = None
            if seen:
                cause = next((state for state in ("dry", "fail", "not boss") if state in seen), "late")
            out.append((start, previous, reached, cause))
        previous, reached = count, start
    return out


def span_shares(spans, start: int, stop: int) -> dict[str, float]:
    """Share of `[start, stop)` each value held, clipped to the window."""
    held: dict[str, float] = collections.Counter()
    for value, begin, end in spans or ():
        overlap = min(end, stop) - max(begin, start)
        if overlap > 0:
            held[value] += overlap
    return {value: amount / (stop - start) for value, amount in held.items()} if stop > start else {}


def lift_shots(notes: list[dict]) -> dict[str, tuple[int, float, float]]:
    """lift id -> `(t, x, y)` of the earliest `fl.lift` note on it: one lift draws several rockets."""
    shots: dict[str, tuple[int, float, float]] = {}
    for rec in notes:
        parts = str(rec.get("txt", "")).split()
        if len(parts) != 3:
            continue
        try:
            x, y = float(parts[1]), float(parts[2])
        except ValueError:
            continue
        if parts[0] not in shots or rec["t"] < shots[parts[0]][0]:
            shots[parts[0]] = (rec["t"], x, y)
    return shots


def show_pyrite(trace: Trace) -> int:
    fl = fight(trace)
    life = fl.hull_life()
    crews = fl.crews()
    print("Blue Pyrite: stacks per demolisher driver, what stopped them, and what the crates were worth\n")

    stacks = holder_spans(trace, "fl.pyrite", fl.end)
    decisions = holder_spans(trace, "fl.barrel", fl.end)
    if not stacks:
        print("  no fl.pyrite notes in this trace")
    else:
        print(f"  {'driver':14s} {'held':>19s} {'mean':>5s} {'at 10':>6s} {'at 0':>5s} {'worst 0':>8s}"
              f" {'d(boss)':>8s} {'>70 yd':>7s}")
    windows: dict[int, tuple[int, int]] = {}
    areas: dict[int, float] = {}
    for bot, track in sorted(stacks.items(), key=lambda kv: trace.name(kv[0])):
        hull = crews.get(bot)
        stop = min(fl.deaths.get(bot, fl.end), life[hull]["gone"] if hull in life else fl.end, fl.end)
        start = track[0][1]
        windows[bot] = (start, stop)
        span = (stop - start) / 1000.0
        if span <= 0:
            continue
        area = at10 = at0 = worst = run = 0.0
        for value, begin, end in track:
            if begin >= stop:
                break
            seconds = (min(end, stop) - begin) / 1000.0
            count = int(value) if value.isdigit() else 0
            area += count * seconds
            at10 += seconds if count == 10 else 0.0
            if count == 0:
                at0 += seconds
                run += seconds
                worst = max(worst, run)
            else:
                run = 0.0
        areas[bot] = area
        ranges = [math.hypot(f.hulls[hull][0] - f.boss[0], f.hulls[hull][1] - f.boss[1])
                  for f in fl.frames if start <= f.t <= stop and hull in f.hulls]
        far = f"{100 * sum(1 for d in ranges if d > BARREL_RANGE) / len(ranges):6.0f}%" if ranges else "      -"
        middle = f"{statistics.median(ranges):8.0f}" if ranges else "       -"
        print(f"  {trace.name(bot):14s} {clock(start):>9s}-{clock(stop):>9s} {area / span:5.1f} {100 * at10 / span:5.0f}%"
              f" {100 * at0 / span:4.0f}% {worst:7.1f}s {middle} {far}")

    if stacks:
        # The fan swings toward the centre so a demolisher behind him doesn't trail round the outside of
        # his circle; this split is what it has to shrink.
        branch_at = drive_branch_at(fl)
        print("\n  station frames past 70 yd, by where he had the demolisher and whether it was outside his line:")
        for bot in sorted(windows, key=trace.name):
            start, stop = windows[bot]
            hull = crews.get(bot)
            station = far = outside = 0
            sides: collections.Counter = collections.Counter()
            for f in fl.frames:
                ride = f.hulls.get(hull) if start <= f.t <= stop else None
                if not ride or not branch_at(hull, f.t).startswith("station"):
                    continue
                station += 1
                if math.hypot(ride[0] - f.boss[0], ride[1] - f.boss[1]) <= BARREL_RANGE:
                    continue
                far += 1
                sides[side_of_him(f.boss, ride[:2])] += 1
                outside += outside_him(f.boss, ride[:2])
            if not station:
                continue
            split = "  ".join(f"{side} {100 * sides[side] / far:3.0f}%" for side in ("front", "flank", "rear")) if far else ""
            tail = f"  outside {100 * outside / far:3.0f}%" if far else ""
            print(f"     {trace.name(bot):14s} {station:5d} frames, past 70 yd {100 * far / station:3.0f}%  {split}{tail}")

        print("\n  barrel decisions (fl.barrel, share of the driver's time) and energy (v13 power column):")
        print(f"  {'driver':14s}" + "".join(f" {state:>8s}" for state in BARREL_STATES)
              + f" {'barrels/min':>12s} {'energy/100 stack-s':>19s} {'credits':>8s}")
        for bot in sorted(windows, key=trace.name):
            start, stop = windows[bot]
            if stop <= start:
                continue
            hull = crews.get(bot)
            shares = span_shares(decisions.get(bot), start, stop)
            cells = "".join(f" {100 * shares[state]:7.0f}%" if state in shares else f" {'-':>8s}"
                            for state in BARREL_STATES)
            power = [(f.t, f.hulls[hull][5]) for f in fl.frames
                     if start <= f.t <= stop and hull in f.hulls and f.hulls[hull][5] is not None]
            if power:
                barrels, credits = energy_steps(power)
                rate = f"{barrels / ((stop - start) / 60000.0):12.1f}"
                spend = (f"{100 * barrels * BARREL_COST / areas[bot]:19.1f}" if areas.get(bot)
                         else f"{'-':>19s}")
                gained = f"{credits:8d}"
            else:
                rate, spend, gained = f"{'pre-v13':>12s}", f"{'-':>19s}", f"{'-':>8s}"
            print(f"  {trace.name(bot):14s}{cells} {rate} {spend} {gained}")

        # Below 10 the last landing is when the barrels stopped, and the hull often drifts out of range
        # only afterwards. A full stack's last refresh does not show, so that one reads the whole window.
        print(f"\n  stacks lost (fl.pyrite fell to 0), blamed on fl.barrel in the {LOSS_WINDOW_MS // 1000} s before;"
              " d(boss) when the barrels stopped:")
        causes: collections.Counter = collections.Counter()
        for bot in sorted(windows, key=trace.name):
            start, stop = windows[bot]
            hull = crews.get(bot)
            for when, count, landed, cause in stack_losses(stacks[bot], decisions.get(bot)):
                if when > stop:
                    break
                since = landed if count < 10 else when - LOSS_WINDOW_MS
                until = landed + 1000 if count < 10 else when
                ranges = [math.hypot(f.hulls[hull][0] - f.boss[0], f.hulls[hull][1] - f.boss[1])
                          for f in fl.frames if since <= f.t <= until and hull in f.hulls]
                distance = statistics.median(ranges) if ranges else None
                if cause is None:
                    cause = ">70 yd, no probe" if distance is not None and distance > BARREL_RANGE else "unknown, no probe"
                causes[cause] += 1
                shown = f"{distance:5.0f} yd" if distance is not None else "     - "
                print(f"     {trace.name(bot):14s} {clock(when):>9s}  from {count:2d}  {cause:18s} d(boss) {shown}")
        if causes:
            print("     by cause: " + ", ".join(f"{cause} {count}" for cause, count in causes.most_common()))
        else:
            print("     none")

    if stacks and fl.frames:
        print("\n  fleet stacks against boss health per 30 s:")
        for window in range(0, fl.end // 30000 + 1):
            begin, end = window * 30000, (window + 1) * 30000
            samples = []
            for when in range(begin, min(end, fl.end), 1000):
                samples.append(sum(int(value_at(track, when, "0")) if value_at(track, when, "0").isdigit() else 0
                                   for bot, track in stacks.items() if when < windows.get(bot, (0, fl.end))[1]))
            health = [f.boss_hp for f in fl.frames if begin <= f.t < end and f.boss_hp is not None]
            # A wipe resets him to full inside the last window, which is not negative damage.
            if samples and len(health) > 1 and health[-1] <= health[0]:
                print(f"     {begin // 1000:4d}s  stacks {sum(samples) / len(samples):5.1f}"
                      f"   boss {2 * (health[0] - health[-1]):5.2f} %/min")

    # The container falls straight down from the lift, so where it was shot is where the crate lands.
    shots = lift_shots([rec for rec in trace.of("note") if rec.get("k") == LIFT_NOTE])
    print()
    if not shots:
        print("  no fl.lift notes, so where the lifts were shot is unknown")
    else:
        cx, cy = arena_centre()
        from_centre = sorted(math.hypot(x - cx, y - cy) for _, x, y in shots.values())
        covered = 0
        for when, x, y in shots.values():
            frame = fl.frame_at(when)
            covered += bool(frame) and any(h[3] == DEMOLISHER and h[2] > 0 and
                                           math.hypot(h[0] - x, h[1] - y) <= CRATE_GRAB_RANGE
                                           for h in frame.hulls.values())
        print(f"  Mechanolifts shot: {len(shots)}; drop point from the arena centre p25 {pick(from_centre, 0.25):.0f}"
              f"  median {statistics.median(from_centre):.0f}  p75 {pick(from_centre, 0.75):.0f} yd;"
              f" a live demolisher within {CRATE_GRAB_RANGE:.0f} yd of it at the shot: {covered} of {len(shots)}")

    casts = [rec for rec in trace.of("cast") if rec.get("sp") == GRAB_CRATE and rec.get("s") not in trace.humans]
    print()
    if not casts:
        print("  no bot Grab Crate casts")
        return 0
    ledger = crate_duplicates(casts)
    repeats = ledger["same"] + ledger["cross"]
    credits = sum(1 for rec in trace.of("cast") if rec.get("sp") == CRATE_CREDIT_SPELL and rec.get("s") not in trace.humans)
    print(f"  Grab Crate: {ledger['casts']} bot casts on {ledger['crates']} crates, {credits} credits;"
          f" {repeats} repeats inside the {CRATE_DESPAWN_MS} ms despawn, each credited"
          f" (same gunner {ledger['same']}, another {ledger['cross']}); {ledger['later']} later")

    energy = sorted(value for _t, _gunner, value in grab_energy(fl, casts) if value is not None)
    if energy:
        over = sum(1 for value in energy if value > GRAB_LIMIT)
        print(f"  demolisher energy before the grab: median {statistics.median(energy):.0f} of"
              f" {ENERGY_POOL[DEMOLISHER]:.0f}, above {GRAB_LIMIT} {over} of {len(energy)}")
    else:
        print("  no power column: a pre-v13 trace, so energy at the grab is unknown")
    return 0


# -------------------------------------------------------------------------------------------- --energy

def gun_hull(guns, gunner: int, when: int) -> int | None:
    return next((hull for hull, track in guns.items() if value_at(track, when) == str(gunner)), None)


def grab_energy(fl: Fight, casts: list[dict]) -> list[tuple[int, int, float | None]]:
    guns = holder_spans(fl.trace, "fl.gunseat", fl.end)
    out = []
    for rec in casts:
        gunner = rec.get("s", 0)
        hull = gun_hull(guns, gunner, rec["t"]) or fl.crews().get(gunner)
        frame = fl.frame_at(rec["t"])
        ride = frame.hulls.get(hull) if frame else None
        out.append((rec["t"], gunner, ride[5] if ride and ride[3] == DEMOLISHER else None))
    return out


def gunner_ride(track, start: int, end: int) -> tuple[int, bool]:
    empty = next((begin for value, begin, _stop in track or () if value == "0" and begin >= start), None)
    if empty is None:
        return end, False
    back = next((begin for value, begin, _stop in track if value != "0" and begin > empty), None)
    return (back, True) if back is not None else (end, False)


def top_up(when: int, gunner: int, loads: list[tuple[int, int]], window_ms: int = TOP_UP_MS) -> bool:
    return any(who == gunner and 0 <= loaded - when <= window_ms for loaded, who in loads)


def open_since(track, when: int) -> int | None:
    since = None
    for value, begin, stop in track or ():
        since = None if value == "0" else begin if since is None else since
        if begin <= when < stop:
            return since
    return None


def stack_means(tracks, windows) -> tuple[float, float]:
    area = full = total = 0.0
    for bot, (start, stop) in windows.items():
        for value, share in span_shares(tracks.get(bot), start, stop).items():
            seconds = share * (stop - start)
            area += seconds * (int(value) if value.isdigit() else 0)
            full += seconds if value == "10" else 0.0
        total += max(stop - start, 0)
    return (area / total, full / total) if total else (0.0, 0.0)


def pooled_share(tracks, windows, value: str) -> float:
    total = sum(stop - start for start, stop in windows.values())
    held = sum(span_shares(tracks.get(bot), start, stop).get(value, 0.0) * (stop - start)
               for bot, (start, stop) in windows.items())
    return held / total if total else 0.0


def hits_by_target(rows: list[dict], entries: dict[int, int], spell: int) -> collections.Counter:
    out: collections.Counter = collections.Counter()
    for rec in rows:
        entry = entries.get(rec.get("d"))
        if rec.get("sp") == spell:
            out["him" if entry == BOSS_ENTRY else "adds" if entry in ADD_ENTRIES else "other"] += 1
    return out


def lift_openers(notes: list[dict]) -> dict[tuple[int, str], int]:
    first: dict[tuple[int, str], int] = {}
    for rec in notes:
        key = (rec.get("g", 0), str(rec.get("txt", "")).split(" ")[0])
        first[key] = min(first.get(key, rec["t"]), rec["t"])
    return first


def driver_windows(fl: Fight, stacks) -> dict[int, tuple[int, int]]:
    life, crews = fl.hull_life(), fl.crews()
    return {bot: (track[0][1], min(fl.deaths.get(bot, fl.end),
                                   life[crews[bot]]["gone"] if crews.get(bot) in life else fl.end, fl.end))
            for bot, track in stacks.items()}


def show_energy(trace: Trace) -> int:
    fl = fight(trace)
    print("Demolisher energy and what it bought: dry time, stacks, the bar at each crate grab and gunner throw,\n"
          "Fire Cannon hits, who shoots the lifts. The last line is one pull's score, for a loop over many\n")
    stacks = holder_spans(trace, "fl.pyrite", fl.end)
    decisions = holder_spans(trace, "fl.barrel", fl.end)
    windows = {bot: span for bot, span in driver_windows(fl, stacks).items() if span[1] > span[0]}
    minutes = fl.end / 60000.0
    if not windows or not minutes:
        print("  no fl.pyrite notes in this trace")
        return 0

    mean, full = stack_means(stacks, windows)
    dry = pooled_share(decisions, windows, "dry")
    print(f"  all demolishers together: dry {100 * dry:.0f}%, mean stacks {mean:.2f}, at 10 {100 * full:.0f}%")

    loads = [(rec["t"], rec.get("g", 0), as_guid(rec.get("txt"))) for rec in trace.of("note")
             if rec.get("k") == "fl.load"]
    casts = [rec for rec in trace.of("cast") if rec.get("sp") == GRAB_CRATE and rec.get("s") not in trace.humans]
    grabs = [(t, gunner, energy) for t, gunner, energy in grab_energy(fl, casts) if energy is not None]
    crates = crate_duplicates(casts)["crates"]
    bar = ENERGY_POOL[DEMOLISHER]
    spilled = sum(max(energy + CRATE_CREDIT - bar, 0.0) for _t, _g, energy in grabs)
    over = [(t, gunner) for t, gunner, energy in grabs if energy > GRAB_LIMIT]
    fills = sum(1 for t, gunner in over if top_up(t, gunner, [(when, who) for when, who, _d in loads]))
    middle = statistics.median(energy for *_x, energy in grabs) if grabs else 0.0
    waste = 100 * spilled / (CRATE_CREDIT * len(grabs)) if grabs else 0.0
    print(f"  crates taken: {crates} ({crates / minutes:.1f} a minute); energy at the grab median {middle:.0f} of"
          f" {bar:.0f}, at 0: {sum(1 for *_x, energy in grabs if energy < BARREL_COST)}, above {GRAB_LIMIT}:"
          f" {len(over)} of {len(grabs)}, {fills} of them in the {TOP_UP_MS // 1000} s before that gunner's own"
          f" load; {waste:.0f}% of the energy spilled")

    guns = holder_spans(trace, "fl.gunseat", fl.end)
    drivers = fl.drivers()
    slots = latch_spans(trace, "fl.slots", fl.end)
    bars, waits, ride_dry, ride_ms = [], [], 0.0, 0
    print("\n  gunner loads: the demolisher's energy and his stacks as it loaded, then the ride")
    for when, gunner, hull in loads:
        frame = fl.frame_at(when)
        ride = frame.hulls.get(hull) if frame else None
        driver = drivers.get(hull)
        back, seen = gunner_ride(guns.get(hull), when, windows.get(driver, (0, fl.end))[1])
        held = span_shares(decisions.get(driver), when, back)
        energy = ride[5] if ride else None
        if energy is not None:
            bars.append(energy)
        opened = open_since(slots, when)
        if opened is not None:
            waits.append((when - opened) / 1000)
        if back > when:
            ride_dry += held.get("dry", 0.0) * (back - when)
            ride_ms += back - when
        print(f"     {clock(when):>9s}  {trace.name(gunner):14s} off {trace.name(driver) if driver else hull & 0xffffffff:14}"
              f" energy {energy if energy is not None else -1:3.0f}  stacks {value_at(stacks.get(driver), when, '-'):>2s}"
              f"{f'  after {waits[-1]:4.1f} s' if opened is not None else ''}"
              f"  no gunner for {max(back - when, 0) / 1000:5.1f} s{'' if seen else ' (nobody came back)':22s}"
              f" dry {100 * held.get('dry', 0.0):3.0f}%")
    ready = sum(1 for energy in bars if energy >= FULL_ENERGY)
    away = 100 * ride_dry / ride_ms if ride_ms else 0.0
    if bars:
        print(f"     median {statistics.median(bars):.0f}, at {FULL_ENERGY} or more {ready} of {len(bars)}, under"
              f" {CRATE_CREDIT} {sum(1 for energy in bars if energy < CRATE_CREDIT)}; dry {away:.0f}% of the time"
              " without a gunner")
    wait = f"{statistics.mean(waits):.1f} s" if waits else "not logged"
    print(f"     a seat on him waited for its gunner: {f'mean {wait}, longest {max(waits):.1f} s' if waits else wait}")

    rows = trace.of("dmg")
    if hits_by_target(rows, trace.entries, PYRITE_TICK)["him"] >= HITS_LOGGED_PER_MIN * minutes:
        cannon = hits_by_target(rows, trace.entries, CANNON_HIT)
        hits = f"{cannon['him'] / minutes:.0f}/min him {cannon['adds'] / minutes:.0f}/min adds"
        print(f"\n  Fire Cannon hits: {hits}")
    else:
        hits = "not logged"
        print("\n  Fire Cannon hits: this build did not log the hits on him")

    seats = holder_spans(trace, "fl.seat", fl.end)
    shots = [rec for rec in trace.of("note") if rec.get("k") == LIFT_NOTE]
    shooters = collections.Counter(value_at(seats.get(gunner), when)
                                   for (gunner, _lift), when in lift_openers(shots).items())
    lifts = len(lift_shots(shots))
    siege, demo = shooters[SIEGE_GUNNER], shooters[DEMO_GUNNER]
    print(f"  lifts shot at: {lifts}, rockets noted {len(shots)}; gunners that opened on one: siege {siege}, demolisher {demo}")

    lost = sum(1 for cell in fl.hull_life().values() if cell["died"])
    print(f"\n  score: {clock(fl.end)} hulls lost {lost} | dry {100 * dry:.0f}% stacks {mean:.2f} | crates {crates}"
          f" ({crates / minutes:.1f}/min) grab median {middle:.0f} over{GRAB_LIMIT} {len(over)} top-up {fills}"
          f" spilled {waste:.0f}% | loads {len(bars)} median {statistics.median(bars) if bars else 0:.0f}"
          f" full {ready} ride dry {away:.0f}% wait {wait} | cannon {hits} | lift shooters siege {siege} demo {demo}")
    return 0


def pyrite_lapses(landings: list[int], gone: int, window_ms: int = LOSS_WINDOW_MS) -> list[tuple[int, int]]:
    """`(lost at, stacks)` per stack that ran out before `gone`, off the barrels that landed: a driver writes
    no `fl.pyrite` while it kites or dodges, so that note keeps its last value."""
    out, stacks = [], 0
    for at, after in zip(landings, [*landings[1:], None]):
        stacks = min(stacks + 1, 10)
        if after is not None and after - at <= window_ms + LAPSE_SLACK_MS:
            continue
        if at + window_ms < gone:
            out.append((at + window_ms, stacks))
        stacks = 0
    return out


def lapse_kind(track, lost: int) -> str:
    """What the driver did while the stack could still be saved: "kiting", "dodging" or "other"."""
    shares = span_shares(track, lost - LAPSE_DRIVE_MS[0], lost - LAPSE_DRIVE_MS[1])
    kite = sum(share for branch, share in shares.items() if branch.startswith("kite"))
    dodge = sum(share for branch, share in shares.items() if branch.startswith(("hazard", "ram")))
    if kite + dodge < 0.5:
        return "other"
    return "kiting" if kite >= dodge else "dodging"


def pass_open(fl: Fight, hull: int, lost: int, front: bool = True) -> bool:
    """Whether he was in reach of the hull, with energy for a barrel, before that loss, and in front of it
    unless `front` is off."""
    for frame in fl.frames:
        if not lost - LAPSE_DRIVE_MS[0] <= frame.t <= lost - LAPSE_DRIVE_MS[1] or hull not in frame.hulls:
            continue
        x, y, _hp, _entry, _moving, energy, facing = frame.hulls[hull]
        gap = geometry.dist2((x, y), frame.boss)
        if (energy or 0) >= BARREL_COST and PASS_RANGE[0] <= gap <= PASS_RANGE[1] and \
                (not front or off_cone_deg((x, y, facing), frame.boss[:2]) <= PASS_FRONT_DEG):
            return True
    return False


def show_passing(trace: Trace) -> int:
    fl = fight(trace)
    print(f"Pyrite stacks of {LAPSE_STACKS} or more lost, by what the driver did as they ran out, and the barrels\n"
          "thrown in passing. The last line is one pull's score, for a loop over many\n")
    boss = {guid for guid, entry in trace.entries.items() if entry == BOSS_ENTRY}
    landings: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("sp") == BARREL_HIT and rec.get("d") in boss:
            landings[rec["s"]].append(rec["t"])
    if not landings:
        print("  no barrel hit on him in this trace")
        return 0

    drives = holder_spans(trace, "fl.drive", fl.end)
    drivers = fl.drivers()
    lost: collections.Counter = collections.Counter()
    missed = reachable = 0
    for hull, times in sorted(landings.items()):
        cell = fl.hull_life().get(hull)
        for when, stacks in pyrite_lapses(times, min(cell["gone"], fl.end) if cell else fl.end):
            if stacks < LAPSE_STACKS:
                continue
            kind = lapse_kind(drives.get(drivers.get(hull)), when)
            lost[kind] += 1
            if kind == "other":
                continue
            chance = pass_open(fl, hull, when)
            missed += chance
            reachable += kind == "kiting" and pass_open(fl, hull, when, front=False)
            driver = drivers.get(hull)
            print(f"  {clock(when):>9s}  {trace.name(driver) if driver else hull & 0xffffffff:14} {stacks:2d} stacks"
                  f" lost {kind}{', with him in reach and in front' if chance else ''}")

    hulls = {bot: hull for hull, bot in drivers.items()}
    passes = [rec for rec in trace.of("note") if rec.get("k") == PASS_NOTE]
    landed = turned = 0
    for rec in passes:
        hit = next((t for t in landings.get(hulls.get(rec.get("g")), []) if 0 < t - rec["t"] <= PASS_FLIGHT_MS), None)
        landed += hit is not None
        words = rec.get("txt", "").split(" ")
        stacks, left, gap = (words + ["?", "?", "?"])[:3]
        turn = "turn" in words[3:]
        turned += turn
        outcome = "no hit" if hit is None else f"landed {(hit - rec['t']) / 1000:.1f} s later"
        print(f"  {clock(rec['t']):>9s}  {trace.name(rec.get('g')):14} threw {'after a turn' if turn else 'in passing'} at {gap} yd,"
              f" {stacks} stacks with"
              f" {left} ms left: {outcome}")
    life = fl.hull_life()
    rams = sum(1 for rec in trace.of("cast") if rec.get("sp") == RAM_SPELL
               and life.get(rec.get("tgt"), {}).get("entry") == DEMOLISHER)
    print(f"\n  score: {clock(fl.end)} stacks lost kiting {lost['kiting']} dodging {lost['dodging']} (in reach and in"
          f" front {missed}) other {lost['other']} | barrels in passing {len(passes)} landed {landed}"
          f" after a turn {turned} | lost kiting with fuel and in reach {reachable} | Rams at a demolisher {rams}")
    return 0


# ---------------------------------------------------------------------------------------------- --ram

def stacks_at(landings: list[int], when: int, window_ms: int = LOSS_WINDOW_MS) -> int:
    """Blue Pyrite stacks of one demolisher off the barrels that landed: each resets the 10 s, the 10th fills it."""
    last = bisect.bisect_right(landings, when) - 1
    if last < 0 or when - landings[last] > window_ms:
        return 0
    stacks = 1
    while stacks < 10 and last and landings[last] - landings[last - 1] <= window_ms + LAPSE_SLACK_MS:
        stacks += 1
        last -= 1
    return stacks


def regun_waits(loads: list[tuple[int, int, int]], held: dict[int, list[tuple[int, int]]],
                end: int) -> tuple[list[float], int]:
    """Seconds from each load `(t, gunner, demolisher)` until somebody sits at the gun it left, and how many
    loads saw nobody come. `held` is demolisher -> `[(t, gunner at the gun or 0)]`."""
    waits, nobody = [], 0
    for when, gunner, hull in loads:
        after = [(t, holder) for t, holder in held.get(hull, ()) if when < t <= end]
        left = next((index for index, (_t, holder) in enumerate(after) if holder != gunner), len(after))
        back = next((t for t, holder in after[left:] if holder), None)
        if back is None:
            nobody += 1
        else:
            waits.append((back - when) / 1000.0)
    return waits, nobody


def show_stands(trace: Trace) -> int:
    fl = fight(trace)
    print("Where the demolishers stand, how much they drive, how long their guns stay empty and what that costs in\n"
          "Blue Pyrite. A chased demolisher does not count as standing, a dodging one does; a gunner in the\n"
          "catapult is off his gun. The last line is one pull's score\n")
    boss = {guid for guid, entry in trace.entries.items() if entry == BOSS_ENTRY}
    landings: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("sp") == BARREL_HIT and rec.get("d") in boss:
            landings[rec["s"]].append(rec["t"])
    life = {hull: cell for hull, cell in fl.hull_life().items() if cell["entry"] == DEMOLISHER}
    if not life or not fl.end:
        print("  no demolisher in this trace")
        return 0

    drivers, drives = fl.drivers(), holder_spans(trace, "fl.drive", fl.end)
    seats = holder_spans(trace, "fl.seat", fl.end)
    guns = holder_spans(trace, "fl.gunseat", fl.end)
    stuns = held_windows(latch_spans(trace, "fl.shutdown", fl.end))
    held: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    stacks = stack_n = dry_stun = 0.0
    seconds = far = yards = moving = gun_n = empty = 0.0
    last: dict[int, tuple[int, float, float]] = {}
    for frame in fl.frames:
        stunned = any(start <= frame.t < stop for start, stop in stuns)
        for hull, cell in life.items():
            stack_n += 1
            row = frame.hulls.get(hull)
            if not row or row[2] <= 0 or frame.t >= cell["gone"]:
                continue
            count = stacks_at(landings.get(hull, []), frame.t)
            stacks += count
            if stunned and (row[5] or 0) < BARREL_COST:
                dry_stun += 10 - count
            holder = as_guid(value_at(guns.get(hull), frame.t, "0"))
            if holder == hull or value_at(seats.get(holder), frame.t) == CATAPULT:
                holder = 0
            held[hull].append((frame.t, holder))
            if frame.t >= GUN_WATCH_FROM_MS:
                gun_n += 1.0 / len(life)
                empty += holder == 0
            branch = str(value_at(drives.get(drivers.get(hull)), frame.t, "-"))
            before = last.pop(hull, None)
            if branch.startswith("kite") or frame.t < STAND_FROM_MS:
                continue
            last[hull] = (frame.t, row[0], row[1])
            if before and 0 < frame.t - before[0] <= 1000:
                step, gone = (frame.t - before[0]) / 1000.0, math.hypot(row[0] - before[1], row[1] - before[2])
                seconds += step
                yards += gone
                moving += step if gone > STAND_STILL_YD * step else 0.0
                far += step if geometry.dist2(row[:2], frame.boss) > BARREL_RANGE else 0.0

    whys = collections.Counter(str(rec.get("txt")) for rec in trace.of("note") if rec.get("k") == "fl.stand")
    whys.pop("hold", None)
    print("  left its place because (fl.stand): " +
          (", ".join(f"{why} {count}" for why, count in whys.most_common()) or "not logged on this build"))
    loads = [(rec["t"], rec.get("g", 0), as_guid(rec.get("txt"))) for rec in trace.of("note")
             if rec.get("k") == "fl.load"]
    waits, nobody = regun_waits(loads, held, fl.end)
    for (when, gunner, hull) in loads:
        mine, _ = regun_waits([(when, gunner, hull)], held, fl.end)
        print(f"  {clock(when):>9s}  {trace.name(gunner):14s} loaded, next gunner "
              + (f"{mine[0]:.1f} s later" if mine else "never came"))
    short = left_n = left_dry = 0
    for when, _gunner, hull in loads:
        bars = [(frame.t, frame.hulls[hull][5] or 0) for frame in fl.frames
                if when - 1000 <= frame.t <= when + LOAD_FUEL_MS and hull in frame.hulls and frame.hulls[hull][2] > 0]
        before = [bar for t, bar in bars if t <= when]
        short += bool(before) and before[-1] < FULL_ENERGY
        after = [bar for t, bar in bars if t > when]
        left_n += len(after)
        left_dry += sum(bar < BARREL_COST for bar in after)
    gaps = [(b[0] - a[1]) / 1000.0 for a, b in zip(stuns, stuns[1:])]
    lost = sum(1 for cell in fl.hull_life().values() if cell["died"])
    crates = crate_duplicates([rec for rec in trace.of("cast") if rec.get("sp") == GRAB_CRATE])["crates"]
    foot = sum(1 for bot, when in fl.deaths.items() if value_at(seats.get(bot), when - 500) == ON_FOOT)
    share = lambda part, whole: 100.0 * part / whole if whole else 0.0  # noqa: E731
    print(f"\n  score: {clock(fl.end)} stacks {stacks / stack_n:.2f} | station past {BARREL_RANGE:.0f} yd"
          f" {share(far, seconds):.1f}% speed {yards / seconds if seconds else 0:.2f} driving"
          f" {share(moving, seconds):.0f}% | vehicles lost {lost} crates {crates} | guns empty"
          f" {empty / gun_n if gun_n else 0:.2f} regun median {statistics.median(waits) if waits else 0:.1f} s never"
          f" {nobody} of {len(loads)} | dry in a stun {share(dry_stun, 10 * stack_n):.1f}% | stuns {len(stuns)} gap"
          f" median {statistics.median(gaps) if gaps else 0:.1f} s | deaths on foot {foot}"
          f" | loads short of a full bar {short} dry in the {LOAD_FUEL_MS // 1000} s after a load"
          f" {share(left_dry, left_n):.1f}%")
    return 0


def ram_blasts(casts: list[dict], hits: list[dict], window_ms: int = RAM_HIT_WINDOW_MS,
               lead_ms: int = RAM_HIT_LEAD_MS) -> list[tuple[dict, list[dict]]]:
    """Each Battering Ram cast with the hull `dmg` rows it produced: from `lead_ms` before it to
    `window_ms` after, and never into the next cast's lead."""
    casts = sorted(casts, key=lambda rec: rec["t"])
    hits = sorted(hits, key=lambda rec: rec["t"])
    out = []
    for index, cast in enumerate(casts):
        until = cast["t"] + window_ms
        if index + 1 < len(casts):
            until = min(until, casts[index + 1]["t"] - lead_ms - 1)
        out.append((cast, [rec for rec in hits if cast["t"] - lead_ms <= rec["t"] <= until]))
    return out


def blast_kind(target: int, pursued: int, rammed: int) -> str:
    """What a cast was aimed at: the Pursued hull, another hull while someone held Pursued, the
    `fl.ramtarget` victim, or a victim with nobody Pursued that no probe named."""
    if pursued:
        return "pursued" if target == pursued else "other"
    return "victim" if rammed and target == rammed else "no aura"


def blast_roles(blasts, branch_at) -> collections.Counter:
    """Ram damage by `(target | splash, drive branch at the hit)`."""
    roles: collections.Counter = collections.Counter()
    for cast, rows in blasts:
        for rec in rows:
            role = "target" if rec.get("d") == cast.get("tgt") else "splash"
            roles[role, branch_at(rec.get("d"), rec["t"])] += rec.get("a", 0)
    return roles


def show_ram(trace: Trace) -> int:
    fl = fight(trace)
    drivers = fl.drivers()
    stations = holder_spans(trace, "fl.station", fl.end)
    real = collections.Counter()
    per_role = collections.defaultdict(collections.Counter)
    lead_to_victim, lead_to_boss = [], []

    for frame in fl.frames:
        victim = frame.hulls.get(fl.pursued_at(frame.t))
        if not victim:
            continue
        bx, by = frame.boss[0], frame.boss[1]
        # He cannot fire from further out than his own cast test allows.
        if math.hypot(victim[0] - bx, victim[1] - by) > BOSS_REACH + RAM_CAST_RANGE + VEHICLE_SIZE[victim[3]]:
            continue
        for guid, (x, y, hp, entry, _mv, _pw, _o) in frame.hulls.items():
            if hp <= 0 or (x, y) == (victim[0], victim[1]):
                continue
            role = value_at(stations.get(drivers.get(guid)), frame.t) or VEHICLE_NAME[entry]
            # MustClearRam: the vehicle's own size counts.
            danger = math.hypot(x - victim[0], y - victim[1]) <= RAM_RADIUS + VEHICLE_SIZE[entry]
            real[danger] += 1
            per_role[role][danger] += 1
            if role == "tar-lead":
                lead_to_victim.append(math.hypot(x - victim[0], y - victim[1]))
                lead_to_boss.append(math.hypot(x - bx, y - by))

    exposed, scored = real[True], real[True] + real[False]
    print("Battering Ram: a 25 yd sphere on the pursued vehicle\n")
    print(f"  vehicle-frames scored (boss in range to fire) : {scored}")
    if scored:
        print(f"  still inside the blast                        : {exposed} ({100 * exposed / scored:.1f}%)")
    print("\n  by station:")
    print(f"     {'station':12s} {'frames':>9s} {'in blast':>10s}")
    for role in sorted(per_role):
        inside, total = per_role[role][True], per_role[role][True] + per_role[role][False]
        print(f"     {role:12s} {total:9d} {inside:7d} ({100 * inside / total:.1f}%)")
    if lead_to_victim:
        lead_to_victim.sort()
        lead_to_boss.sort()
        inside = sum(1 for d in lead_to_victim if d <= RAM_RADIUS)
        print(f"\n  lead chopper ({len(lead_to_victim)} frames):")
        print(f"     to the boss    p25 {pick(lead_to_boss, .25):5.1f}  median {pick(lead_to_boss, .5):5.1f}"
              f"  p75 {pick(lead_to_boss, .75):5.1f}")
        print(f"     to the victim  p25 {pick(lead_to_victim, .25):5.1f}  median {pick(lead_to_victim, .5):5.1f}"
              f"  p75 {pick(lead_to_victim, .75):5.1f}")
        print(f"     inside the blast: {inside}/{len(lead_to_victim)} = {100 * inside / len(lead_to_victim):.1f}%")

    life = fl.hull_life()
    casts = [rec for rec in trace.of("cast") if rec.get("sp") == RAM_SPELL]
    hits = [rec for rec in trace.of("dmg") if rec.get("sp") == RAM_SPELL and rec.get("d") in life]
    if not casts or not hits:
        print("\n  no Ram casts with hull dmg rows: a pre-v13 trace, so no per-blast list")
        return 0

    pursued_latch = latch_spans(trace, "fl.pursued", fl.end)
    rammed_latch = latch_spans(trace, "fl.ramtarget", fl.end)
    branch_at = drive_branch_at(fl)
    blasts = [(cast, rows) for cast, rows in ram_blasts(casts, hits) if rows]
    kinds: collections.Counter = collections.Counter()
    print(f"\n  every blast that hit a hull ({len(blasts)} of {len(casts)} casts): aimed at, then splash with its"
          " distance to the target")
    for cast, rows in blasts:
        target = cast.get("tgt")
        kind = blast_kind(target, as_guid(value_at(pursued_latch, cast["t"])),
                          as_guid(value_at(rammed_latch, cast["t"])))
        kinds[kind] += 1
        frame = fl.frame_at(cast["t"], 600)
        aim = frame.hulls.get(target) if frame else None
        parts = []
        for rec in rows:
            hull = rec["d"]
            label = f"{VEHICLE_NAME.get(life[hull]['entry'], '?')}/{branch_at(hull, rec['t'])} {rec.get('a', 0) // 1000}k"
            if hull == target:
                parts.insert(0, label)
                continue
            ride = frame.hulls.get(hull) if frame else None
            where = f" @{math.hypot(ride[0] - aim[0], ride[1] - aim[1]):.0f} yd" if ride and aim else ""
            parts.append(f"splash {label}{where}")
        print(f"     {clock(cast['t']):>9s} {kind:8s} {'  '.join(parts)}")
    print("     casts by aim: " + "  ".join(f"{kind} {count}" for kind, count in kinds.most_common()))

    roles = blast_roles(blasts, branch_at)
    total = sum(roles.values())
    if total:
        print("\n  Ram hull damage by role and drive branch:")
        for (role, branch), amount in roles.most_common(12):
            print(f"     {role:7s} {branch:16s} {100 * amount / total:5.1f}%")
    return 0


# --------------------------------------------------------------------------------------------- --fury

STILL_STEP_YD = 0.3


def reticle_phases(track: list[tuple[int, float, float]]) -> list[tuple[bool, int, int, float, float]]:
    """`(still, start, stop, x, y)` runs over one reticle's samples. A step under STILL_STEP_YD between
    samples is still; `x, y` is where the run began."""
    phases: list[list] = []
    for (t0, x0, y0), (t1, x1, y1) in zip(track, track[1:]):
        still = math.hypot(x1 - x0, y1 - y0) < STILL_STEP_YD
        if phases and phases[-1][0] == still:
            phases[-1][2] = t1
        else:
            phases.append([still, t0, t1, x0, y0])
    return [tuple(phase) for phase in phases]


def show_fury(trace: Trace) -> int:
    fl = fight(trace)
    tracks = collections.defaultdict(list)
    strikes: dict[int, int] = {}
    for frame in fl.frames:
        for guid, (x, y) in frame.reticles.items():
            tracks[guid].append((frame.t, x, y))
        for guid in frame.strikes:
            strikes.setdefault(guid, frame.t)

    print("Hodir's Fury: chases a target at 12 yd/s, commits once it stops, strikes 6 s later\n")
    if not tracks:
        print("  no reticle in this trace - the Frost tower was down")
        return 0

    phases = {guid: reticle_phases(track) for guid, track in tracks.items()}
    speeds = []
    for track in tracks.values():
        for (t0, x0, y0), (t1, x1, y1) in zip(track, track[1:]):
            dt = (t1 - t0) / 1000.0
            if 0 < dt <= 0.5 and math.hypot(x1 - x0, y1 - y0) / dt > 1.0:
                speeds.append(math.hypot(x1 - x0, y1 - y0) / dt)
    if speeds:
        speeds.sort()
        print(f"  chase speed: median {statistics.median(speeds):.1f} yd/s, p90 {pick(speeds, .9):.1f}")

    # ---- fuse and strike ------------------------------------------------------------------------
    stun_rows = sorted(rec["t"] for rec in trace.of("dmg", "aura")
                       if rec.get("sp") == SPELL_FURY_STUN and not rec.get("r"))
    fuses, flights, caught = [], [], 0
    for when in sorted(strikes.values()):
        stop = None
        for guid, runs in phases.items():
            for still, start, end, _x, _y in runs:
                if still and start <= when <= end + 500:
                    stop = start if stop is None or start > stop else stop
        if stop is not None:
            fuses.append((when - stop) / 1000.0)
        landed = next((t for t in stun_rows if 0 <= t - when <= FURY_STRIKE_WINDOW_MS), None)
        if landed is not None:
            flights.append(landed - when)
        frame = fl.frame_at(when + (landed - when if landed is not None else 1100), 400)
        spot = None
        for guid, track in tracks.items():
            near = [p for p in track if abs(p[0] - when) <= 500]
            if near:
                spot = (near[0][1], near[0][2])
        if frame and spot:
            caught += sum(1 for h in frame.hulls.values()
                          if h[2] > 0 and math.hypot(h[0] - spot[0], h[1] - spot[1]) <= FURY_RADIUS)
    print(f"  strikes: {len(strikes)}")
    if fuses:
        fuses.sort()
        print(f"     stop to strike NPC : median {statistics.median(fuses):.1f} s, {fuses[0]:.1f}-{fuses[-1]:.1f}")
    if flights:
        flights.sort()
        print(f"     strike NPC to 62297: median {statistics.median(flights):.0f} ms, {flights[0]}-{flights[-1]}")
    print(f"     hulls within {FURY_RADIUS:.0f} yd when it landed: {caught}")

    # ---- the dodge scan -------------------------------------------------------------------------
    def state(guid: int, when: int) -> str:
        for still, start, end, _x, _y in phases[guid]:
            if start <= when <= end:
                if not still:
                    return "chasing"
                return "armed" if when - start <= FURY_ARMED_MS else "spent"
        return "chasing"

    scan = FURY_RADIUS + HAZARD_MARGIN
    frames_by_class = collections.Counter()
    inside = collections.Counter()
    for frame in fl.frames:
        for guid, (x, y, hp, entry, _mv, _pw, _o) in frame.hulls.items():
            if hp <= 0:
                continue
            frames_by_class[entry] += 1
            for reticle, (rx, ry) in frame.reticles.items():
                if math.hypot(x - rx, y - ry) < scan:
                    inside[entry, state(reticle, frame.t)] += 1
                    break
    print(f"\n  hull-frames with a reticle inside the {scan:.0f} yd scan, by what the reticle was doing:")
    print(f"     {'class':10s} {'chasing':>8s} {'armed':>8s} {'spent':>8s}   (share of that class's frames)")
    for entry, name in VEHICLE_NAME.items():
        total = frames_by_class[entry]
        if total:
            cells = "".join(f"{100 * inside[entry, kind] / total:7.1f}%" for kind in ("chasing", "armed", "spent"))
            print(f"     {name:10s} {cells}")
    armed = sum(inside[key] for key in inside if key[1] == "armed")
    scanned = sum(inside.values())
    if scanned:
        print(f"     only 'armed' can hurt: {100 * (scanned - armed) / scanned:.0f}% of scan time was against a"
              f" reticle that could not")

    marks = holder_spans(trace, "fl.fury", fl.end)
    if marks:
        armings = [(end - start) for track in marks.values() for value, start, end in track if value == "1"]
        if armings:
            print(f"\n  fl.fury: {len(armings)} armings, median {statistics.median(armings) / 1000:.1f} s armed")
    return 0


# ------------------------------------------------------------------------------------------ --inferno

def kite_burn_gate(gap: float, since_ram_ms: int | None) -> str:
    if gap <= RAM_CAST_RANGE:
        return KITE_GATES[0]
    if since_ram_ms is not None and since_ram_ms <= RAM_DEBUFF_MS:
        return KITE_GATES[1]
    return KITE_GATES[2]


def show_inferno(trace: Trace) -> int:
    fl = fight(trace)
    bands = [(-1e9, 0.0, "inside its reach"), (0.0, 8.0, "0-8 yd past it"),
             (8.0, 25.0, "8-25 yd"), (25.0, 60.0, "25-60 yd"), (60.0, 1e9, "over 60 yd")]
    lost = collections.defaultdict(float)
    secs = collections.defaultdict(float)
    by_zone = collections.defaultdict(float)
    inside = collections.Counter()
    concurrent = []
    total_lost = 0.0

    def gap(hull, fires):
        return min((math.hypot(hull[0] - fx, hull[1] - fy) - inferno_reach(r, hull[3]) for fx, fy, r in fires),
                   default=math.inf)

    for prev, frame in zip([None] + fl.frames, fl.frames):
        concurrent.append(len(frame.fires))
        for hull in frame.hulls.values():
            if hull[2] > 0:
                inside[VEHICLE_NAME[hull[3]], gap(hull, frame.fires) < 0] += 1
        if prev is None or not 0 < frame.t - prev.t <= 3000:
            continue
        dt = (frame.t - prev.t) / 1000.0
        for guid, now in frame.hulls.items():
            was = prev.hulls.get(guid)
            if not was or was[2] <= 0 or now[2] <= 0:
                continue
            drop = max(0.0, was[2] - now[2])
            distance = gap(was, prev.fires)
            for low, high, label in bands:
                if low <= distance < high:
                    lost[label] += drop
                    secs[label] += dt
                    break
            total_lost += drop
            by_zone["inside" if distance < 0 else ("near" if distance < 8 else "clear")] += drop

    print("Mimiron's Inferno: a walking head drops a 9 yd patch every 2 s, each burning 30 s\n")
    if not concurrent or not max(concurrent):
        print("  no Inferno patches in this trace - the Flame tower was down, or it is a pre-v8 file")
        return 0
    concurrent.sort()
    print(f"  patches on the ground at once: median {pick(concurrent, .5)}  max {concurrent[-1]}")
    print("  reach is the patch radius plus both object sizes: chopper 10.4 yd, demolisher 11.6, siege 17.1")

    print("\n  hull frames inside a patch's reach:")
    for name in VEHICLE_NAME.values():
        hot, cold = inside[name, True], inside[name, False]
        if hot + cold:
            print(f"     {name:12s} {hot:6d} / {hot + cold:6d}  ({100 * hot / (hot + cold):.1f}%)")

    print("\n  hull health lost per 5 s, by distance past the nearest patch's reach:")
    for _, _, label in bands:
        if secs[label] > 1:
            print(f"     {label:18s} {5 * lost[label] / secs[label]:6.2f}   ({secs[label]:.0f} hull-seconds)")
    if total_lost:
        print("\n  share of all hull health lost:")
        for key, label in (("inside", "inside the reach"), ("near", "within 8 yd of it"), ("clear", "clear of it")):
            print(f"     {label:18s} {100 * by_zone[key] / total_lost:5.1f}%")

    # The kite outranks the hazard dodge, so a kiting hull has to steer round the trail on its own. The
    # vent window is split out because the reserve dodges by different rules inside it.
    life = fl.hull_life()
    branch_at = drive_branch_at(fl)
    hits = [rec for rec in trace.of("dmg") if rec.get("sp") == INFERNO_SPELL and rec.get("d") in life]
    if hits:
        channels = vent_channels(trace)
        by_branch: collections.Counter = collections.Counter()
        for rec in hits:
            key = (VEHICLE_NAME[life[rec["d"]]["entry"]], branch_at(rec["d"], rec["t"]), vent_window(channels, rec["t"]))
            by_branch[key] += rec.get("a", 0)
        burned = sum(by_branch.values())
        print(f"\n  Inferno hull damage by hull, drive branch and vent window at the hit ({burned:,} damage;"
              f" pre is the {VENT_RUSH_LEAD_MS // 1000} s before a channel):")
        for (name, branch, window), amount in by_branch.most_common():
            print(f"     {name:10s} {branch:18s} {window:4s} {100 * amount / burned:5.1f}%")

        rams: dict[int, list[int]] = collections.defaultdict(list)
        for rec in trace.of("dmg"):
            if rec.get("sp") == RAM_SPELL and rec.get("d") in life:
                rams[rec["d"]].append(rec["t"])
        gates: collections.Counter = collections.Counter()
        for rec in hits:
            if not branch_at(rec["d"], rec["t"]).startswith("kite"):
                continue
            frame = fl.frame_at(rec["t"], 600)
            hull = frame.hulls.get(rec["d"]) if frame else None
            if not hull:
                continue
            times = sorted(rams.get(rec["d"], []))
            index = bisect.bisect_right(times, rec["t"]) - 1
            since = rec["t"] - times[index] if index >= 0 else None
            gates[kite_burn_gate(edge_gap(hull, frame.boss), since)] += rec.get("a", 0)
        kited = sum(gates.values())
        if kited:
            print(f"\n  Inferno on kiting hulls ({100 * kited / burned:.0f}% of it) by his Battering Ram reach at the"
                  f" hit (a blast's debuff lasts {RAM_DEBUFF_MS // 1000} s):")
            for gate in KITE_GATES:
                print(f"     {gate:30s} {100 * gates[gate] / kited:5.1f}%")

    # DriveTo replaces its own legs, so a dodge that re-plans off whichever patch is nearest can flip
    # sides of the trail every tick. A non-hazard leg in between ends the run.
    hull_of = {bot: hull for hull, bot in fl.drivers().items()}
    runs: dict[int, list[list[tuple[int, float, float]]]] = collections.defaultdict(lambda: [[]])
    legs: collections.Counter = collections.Counter()
    for rec in trace.of("move"):
        hull = hull_of.get(rec.get("g"))
        if rec.get("by") != DRIVE_ACTION or rec.get("ok") != 1 or rec.get("pr") != "forced" or hull not in life:
            continue
        if not branch_at(hull, rec["t"]).startswith("hazard"):
            if runs[hull][-1]:
                runs[hull].append([])
            continue
        frame = fl.frame_at(rec["t"], 600)
        ride = frame.hulls.get(hull) if frame else None
        if ride:
            runs[hull][-1].append((rec["t"], rec["x"] - ride[0], rec["y"] - ride[1]))
            legs[VEHICLE_NAME[life[hull]["entry"]]] += 1
    if legs:
        flips: collections.Counter = collections.Counter()
        for hull, chains in runs.items():
            flips[VEHICLE_NAME[life[hull]["entry"]]] += sum(reversed_legs(chain) for chain in chains)
        print(f"\n  hazard dodge legs turning back on the last one (>{REVERSAL_DEG:.0f} deg within"
              f" {REVERSAL_WINDOW_MS} ms), all hazards:")
        for name in VEHICLE_NAME.values():
            if legs[name]:
                print(f"     {name:12s} {flips[name]:4d} of {legs[name]:4d}")
    return 0


def kite_ring() -> list[tuple[float, float]]:
    centre = arena_centre()

    def towards(origin, to, step):
        dx, dy = to[0] - origin[0], to[1] - origin[1]
        length = math.hypot(dx, dy) or 1.0
        return (origin[0] + dx / length * step, origin[1] + dy / length * step)

    inset = [towards(corner, centre, KITE_WALL_INSET) for corner in ARENA_CORNERS]
    ring = []
    for index, corner in enumerate(inset):
        ring.append(towards(corner, inset[index - 1], KITE_CORNER_CHAMFER))
        ring.append(towards(corner, inset[(index + 1) % len(inset)], KITE_CORNER_CHAMFER))
    return ring


def leg_against_him(hull: tuple[float, float], goal: tuple[float, float],
                    boss: tuple[float, float]) -> tuple[float, float]:
    dx, dy = goal[0] - hull[0], goal[1] - hull[1]
    off = math.atan2(dy, dx) - math.atan2(boss[1] - hull[1], boss[0] - hull[0])
    degrees = abs(math.degrees((off + math.pi) % (2 * math.pi) - math.pi))
    length_sq = dx * dx + dy * dy
    along = 0.0
    if length_sq:
        along = max(0.0, min(1.0, ((boss[0] - hull[0]) * dx + (boss[1] - hull[1]) * dy) / length_sq))
    return degrees, math.hypot(hull[0] + along * dx - boss[0], hull[1] + along * dy - boss[1])


def show_kite(trace: Trace) -> int:
    fl = fight(trace)
    ring = kite_ring()
    branch_at = drive_branch_at(fl)
    drivers = fl.drivers()
    hull_of = {bot: hull for hull, bot in drivers.items()}
    life = fl.hull_life()
    legs = []
    last_node: dict[int, int] = {}
    for rec in sorted(trace.of("move"), key=lambda row: row["t"]):
        hull = hull_of.get(rec.get("g"))
        if rec.get("by") != DRIVE_ACTION or rec.get("ok") != 1 or hull not in life:
            continue
        if not branch_at(hull, rec["t"]).startswith("kite"):
            last_node.pop(hull, None)
            continue
        node = next((index for index, (x, y) in enumerate(ring)
                     if math.hypot(rec["x"] - x, rec["y"] - y) <= KITE_NODE_YD), None)
        if node is None or last_node.get(hull) == node:
            continue
        start = hull not in last_node
        last_node[hull] = node
        frame = fl.frame_at(rec["t"], 600)
        ride = frame.hulls.get(hull) if frame else None
        if not ride:
            continue
        degrees, passes = leg_against_him((ride[0], ride[1]), ring[node], frame.boss)
        gap = math.hypot(ride[0] - frame.boss[0], ride[1] - frame.boss[1])
        closest = gap
        index = bisect.bisect_left(fl.times, rec["t"])
        while index < len(fl.frames) and fl.frames[index].t <= rec["t"] + KITE_WATCH_MS:
            later = fl.frames[index]
            now = later.hulls.get(hull)
            if now and now[2] > 0:
                closest = min(closest, math.hypot(now[0] - later.boss[0], now[1] - later.boss[1]))
            index += 1
        legs.append((rec["t"], hull, start, node, math.hypot(ring[node][0] - ride[0], ring[node][1] - ride[1]),
                     degrees, passes, gap, closest))

    print("Kite legs: each ring node a kiting hull drove for, against his bearing, and how close the straight\n"
          "leg passes his centre\n")
    if not legs:
        print("  no kite legs to a ring node in this trace")
    else:
        past = [leg for leg in legs if leg[5] < KITE_TOWARD_DEG and leg[6] < KITE_PASS_YD]
        print(f"  legs {len(legs)} ({sum(leg[2] for leg in legs)} starts); aimed past him (within"
              f" {KITE_TOWARD_DEG:.0f} deg of his bearing, passing inside {KITE_PASS_YD:.0f} yd of his centre):"
              f" {len(past)}")
        for when, hull, start, node, length, degrees, passes, gap, closest in past:
            print(f"     {clock(when):>9s}  {VEHICLE_NAME[life[hull]['entry']]:10s}"
                  f" {trace.name(drivers.get(hull, 0)):14s} {'start' if start else 'next '} node {node}"
                  f" {length:4.0f} yd, {degrees:3.0f} deg off him, passes {passes:4.1f} yd; gap {gap:5.1f},"
                  f" closest in {KITE_WATCH_MS // 1000} s {closest:5.1f}")
    show_kite_runs(fl)
    return 0


def show_kite_runs(fl: Fight) -> None:
    trace = fl.trace
    drives = holder_spans(trace, "fl.drive", fl.end)
    if not drives:
        return
    life = fl.hull_life()
    branch_at = drive_branch_at(fl)
    starts: list[tuple[float, float]] = []
    reroutes = 0
    stalled = kited = 0
    for hull, bot in fl.drivers().items():
        if hull not in life:
            continue
        reroutes += sum(1 for value, _start, _stop in drives.get(bot, []) if value == "kite:reroute")
        for start, stop in kite_runs(drives.get(bot)):
            stop = min(stop, life[hull]["gone"])
            low, high = bisect.bisect_left(fl.times, start), bisect.bisect_right(fl.times, stop)
            track = [(f.t, f.hulls[hull][0], f.hulls[hull][1]) for f in fl.frames[low:high]
                     if hull in f.hulls and f.hulls[hull][2] > 0]
            if len(track) > 1:
                kited += track[-1][0] - track[0][0]
                stalled += stalled_ms(track)
            first, later = fl.frame_after(start, 600), fl.frame_after(start + KITE_START_MS, 600)
            if start < OPENING_MS or not first or not later or hull not in first.hulls or hull not in later.hulls:
                continue
            ride = first.hulls[hull]
            if math.hypot(ride[0] - first.boss[0], ride[1] - first.boss[1]) > KITE_NEAR_YD:
                continue
            off = run_off_him(ride[:2], later.hulls[hull][:2], first.boss[:2])
            if off is not None:
                starts.append((off, edge_gap(later.hulls[hull], later.boss) - edge_gap(ride, first.boss)))

    hull_of = {bot: hull for hull, bot in fl.drivers().items()}
    chains: dict[int, list[list[tuple[int, float, float]]]] = collections.defaultdict(lambda: [[]])
    for rec in trace.of("move"):
        hull = hull_of.get(rec.get("g"))
        if rec.get("by") != DRIVE_ACTION or rec.get("ok") != 1 or hull not in life:
            continue
        if not branch_at(hull, rec["t"]).startswith("kite"):
            if chains[hull][-1]:
                chains[hull].append([])
            continue
        frame = fl.frame_at(rec["t"], 600)
        ride = frame.hulls.get(hull) if frame else None
        if ride:
            chains[hull][-1].append((rec["t"], rec["x"] - ride[0], rec["y"] - ride[1]))
    legs = sum(len(chain) for runs in chains.values() for chain in runs)
    flips = sum(reversed_legs(chain) for runs in chains.values() for chain in runs)

    print(f"\n  kite starts with him within {KITE_NEAR_YD:.0f} yd (after the opening): {len(starts)}", end="")
    if starts:
        toward = sum(1 for off, _ in starts if off < 90.0)
        closing = sum(1 for _, change in starts if change < -KITE_CLOSING_YD)
        print(f"; the first {KITE_START_MS // 1000} s ran within 90 deg of his bearing {toward}"
              f" ({100 * toward / len(starts):.0f}%), his edge gap changed median"
              f" {statistics.median(change for _, change in starts):+.1f} yd, closing over {KITE_CLOSING_YD:.0f} yd"
              f" {closing}")
    else:
        print()
    print(f"  kite legs turning back on the last one (>{REVERSAL_DEG:.0f} deg within {REVERSAL_WINDOW_MS} ms):"
          f" {flips} of {legs}; reroutes round fire {reroutes}; stalled (under {STALL_YD:.0f} yd net in"
          f" {STALL_WINDOW_MS // 1000} s) {stalled / 1000:.0f} of {kited / 1000:.0f} kiting s")


def show_turns(trace: Trace) -> int:
    fl = fight(trace)
    print("Drive legs turning back on the leg before, by the fl.drive branch that issued them: a hull\n"
          f"dithering in place (>{REVERSAL_DEG:.0f} deg within {REVERSAL_WINDOW_MS} ms)\n")
    if not holder_spans(trace, "fl.drive", fl.end):
        print("  no fl.drive notes: a trace from before the probe")
        return 0
    life = fl.hull_life()
    branch_at = drive_branch_at(fl)
    hull_of = {bot: hull for hull, bot in fl.drivers().items()}
    legs: dict[int, list[tuple[int, float, float, str]]] = collections.defaultdict(list)
    for rec in sorted(trace.of("move"), key=lambda row: row["t"]):
        hull = hull_of.get(rec.get("g"))
        if rec.get("by") != DRIVE_ACTION or rec.get("ok") != 1 or hull not in life or rec["t"] > life[hull]["gone"]:
            continue
        frame = fl.frame_at(rec["t"], 600)
        ride = frame.hulls.get(hull) if frame else None
        if ride:
            legs[hull].append((rec["t"], rec["x"] - ride[0], rec["y"] - ride[1], branch_at(hull, rec["t"])))

    by_branch: dict[str, list[int]] = collections.defaultdict(lambda: [0, 0])
    by_class: dict[str, list[int]] = collections.defaultdict(lambda: [0, 0])
    for hull, seq in legs.items():
        for branch, (count, flips) in branch_turnbacks(seq).items():
            by_branch[branch][0] += count
            by_branch[branch][1] += flips
            by_class[VEHICLE_NAME[life[hull]["entry"]]][0] += count
            by_class[VEHICLE_NAME[life[hull]["entry"]]][1] += flips
    total = sum(flips for _count, flips in by_branch.values())
    print(f"  turn-backs {total} of {sum(count for count, _f in by_branch.values())} drive legs,"
          f" {total / max(fl.end / 60000.0, 1e-9):.0f} a minute; by hull class: "
          + ", ".join(f"{name} {by_class[name][1]} of {by_class[name][0]}" for name in VEHICLE_NAME.values()
                      if by_class[name][0]))
    print("  by branch (turn-backs of legs):")
    for branch, (count, flips) in sorted(by_branch.items(), key=lambda kv: (-kv[1][1], kv[0])):
        print(f"     {branch:18s} {flips:5d} of {count:5d}")
    return 0


# --------------------------------------------------------------------------------------------- --adds

def hammer_share(dist: float) -> float:
    """Share of a full Thorim's Hammer a hull this far from the mark takes, per the falloff in
    spell_thorims_hammer::RecalculateDamage: 1/44 of a direct hit at 50 yd."""
    if dist <= HAMMER_RADIUS:
        return 1.0
    return 1.0 / max(dist - HAMMER_FALLOFF_FLOOR, 1.0)


def off_cone_deg(origin: tuple[float, float, float], point: tuple[float, float]) -> float:
    """Degrees between where `origin` (x, y, orientation) is facing and `point`, 0-180."""
    bearing = math.atan2(point[1] - origin[1], point[0] - origin[0])
    return abs(math.degrees((bearing - origin[2] + math.pi) % (2 * math.pi) - math.pi))


def hold_quality(tracks: dict[int, list[tuple]], fl: Fight) -> list[dict]:
    """Per add: how long a siege engine took to claim it (not the zone-engage's first victim), and whether
    it could then shoot it. `blind` is under FIRE_CANNON_MIN and outside the Ram cone."""
    rows = []
    for guid, track in sorted(tracks.items(), key=lambda kv: kv[1][0][0]):
        spawn = track[0]
        taken = next((p for p in track if p[4] and fl.trace.entries.get(p[4]) == SIEGE), None)
        row = {
            "guid": guid, "spawn": spawn[0], "life": track[-1][0] - spawn[0],
            "took": None if not taken else taken[0] - spawn[0],
            "moved": None if not taken else math.hypot(taken[1] - spawn[1], taken[2] - spawn[2]),
            "frames": 0, "under_floor": 0, "blind": 0, "rate": None,
        }
        if taken:
            held = [p for p in track if p[0] >= taken[0]]
            for point in held:
                frame = fl.frame_at(point[0])
                engine = frame.hulls.get(taken[4]) if frame else None
                if not engine:
                    continue
                gap = math.hypot(point[1] - engine[0], point[2] - engine[1])
                rammable = gap <= RAM_CONE_RADIUS and off_cone_deg(
                    (engine[0], engine[1], engine[6]), (point[1], point[2])) <= RAM_CONE_HALF_DEG
                row["frames"] += 1
                row["under_floor"] += gap < FIRE_CANNON_MIN
                row["blind"] += gap < FIRE_CANNON_MIN and not rammable
            seconds = (held[-1][0] - held[0][0]) / 1000.0
            if seconds > 1:
                row["rate"] = (held[0][3] - held[-1][3]) / seconds
        rows.append(row)
    return rows


def add_tracks(fl: Fight) -> dict[int, list[tuple]]:
    """add guid -> [(t, x, y, hp, target)]"""
    tracks: dict[int, list[tuple]] = collections.defaultdict(list)
    for frame in fl.frames:
        for guid, (x, y, hp, target) in frame.adds.items():
            tracks[guid].append((frame.t, x, y, hp, target))
    return tracks


def add_fates(tracks: dict[int, list[tuple]], entries: dict[int, int], end: int) -> dict[str, list[int]]:
    """Adds still up at the end, gone after exactly their summon duration (`timeout`), dead, or gone at
    full health otherwise (`vanished`). Timeout is tested first: one last seen at 40% can still time out."""
    fates: dict[str, list[int]] = {"died": [], "alive": [], "timeout": [], "vanished": []}
    for guid, track in tracks.items():
        first, last = track[0], track[-1]
        if last[0] >= end - 300:
            fates["alive"].append(guid)
        elif abs(last[0] - first[0] - ADD_SUMMON_MS.get(entries.get(guid), -10 ** 9)) <= ADD_TIMEOUT_SLACK_MS:
            fates["timeout"].append(guid)
        elif last[3] < 90:
            fates["died"].append(guid)
        else:
            fates["vanished"].append(guid)
    return fates


def timed_out(fl: Fight) -> str | None:
    """The despawn diagnosis, when most adds left after exactly their summon duration."""
    tracks = add_tracks(fl)
    if not tracks:
        return None
    fates = add_fates(tracks, fl.trace.entries, fl.end)
    if len(fates["timeout"]) * 2 < len(tracks):
        return None
    return (f"{len(fates['timeout'])} of {len(tracks)} adds left exactly at their summon duration"
            " (3 s Ward of Life, 10 s Lasher).\n  npc_freya_ward_summon is unbound (world DB 2026_09_10_03) or its"
            " TEMPSUMMON_MANUAL_DESPAWN was overwritten (core 4d4ae4f95).\n  Add handling in this pull cannot be"
            " scored.")


def show_adds(trace: Trace) -> int:
    fl = fight(trace)
    tracks = add_tracks(fl)
    print(f"Freya's Ward: four wards at the corners, a wave every {WARD_WAVE_MS / 1000:.1f} s\n")
    if not tracks:
        print("  no adds in this trace - the Tower of Life was down.")
        return 0

    fates = add_fates(tracks, trace.entries, fl.end)
    spans = sorted((track[-1][0] - track[0][0]) / 1000.0 for track in tracks.values())
    print(f"  adds seen {len(tracks)}: died {len(fates['died'])}, alive at the end {len(fates['alive'])},"
          f" timed out at their summon duration {len(fates['timeout'])},"
          f" gone early at full health {len(fates['vanished'])}")
    print(f"  lifespan: median {statistics.median(spans):.1f} s, p25 {pick(spans, .25):.1f}, p75 {pick(spans, .75):.1f}")
    diagnosis = timed_out(fl)
    if diagnosis:
        print(f"\n  {diagnosis}")
        return 0

    # ---- where they spawn, and whether they stay there -------------------------------------------
    corners = collections.Counter()
    wander = []
    for track in tracks.values():
        x0, y0 = track[0][1], track[0][2]
        corners[geometry.nearest((x0, y0), enumerate(ARENA_CORNERS))[0]] += 1
        wander.append(max(math.hypot(p[1] - x0, p[2] - y0) for p in track))
    wander.sort()
    print(f"\n  spawn corner: " + "  ".join(f"{i}:{corners[i]}" for i in range(len(ARENA_CORNERS))))
    print(f"  travelled from spawn: median {pick(wander, .5):.0f} yd  p90 {pick(wander, .9):.0f}  max {wander[-1]:.0f}")
    for band in (10, 30, 80):
        near = sum(1 for w in wander if w <= band)
        print(f"     never left {band:2d} yd of it: {near}/{len(wander)} ({100 * near / len(wander):.0f}%)")

    # ---- population, and how fast one dies -------------------------------------------------------
    buckets = collections.defaultdict(int)
    for frame in fl.frames:
        alive = sum(1 for add in frame.adds.values() if add[2] > 0)
        buckets[frame.t // 20000] = max(buckets[frame.t // 20000], alive)
    print("\n  most alive at once, per 20 s:")
    cells = [f"{k * 20:3d}s:{v}" for k, v in sorted(buckets.items())]
    for start in range(0, len(cells), 10):
        print("     " + "  ".join(cells[start:start + 10]))
    rates = sorted(r for r in ((t[0][3] - t[-1][3]) / ((t[-1][0] - t[0][0]) / 1000.0)
                               for t in tracks.values() if len(t) >= 8 and t[-1][0] - t[0][0] > 5000) if r > 0)
    if rates:
        print(f"  health lost per second: median {pick(rates, .5):.2f}%  ->  median time to kill one add"
              f" {100 / pick(rates, .5):.0f} s")

    # ---- what could have shot them, without anyone moving ----------------------------------------
    in_band = collections.Counter()
    reachable = add_frames = 0
    clump = []
    for frame in fl.frames:
        live = [(a[0], a[1]) for a in frame.adds.values() if a[2] > 0]
        for ax, ay in live:
            add_frames += 1
            clump.append(sum(1 for bx, by in live if math.hypot(ax - bx, ay - by) <= SPLASH_YD))
            covered = False
            for entry, low, high, label in WEAPON_BANDS:
                near = [math.hypot(ax - h[0], ay - h[1]) for h in frame.hulls.values() if h[3] == entry and h[2] > 0]
                if near and low <= min(near) <= high:
                    in_band[label] += 1
                    covered = True
            reachable += covered
    if add_frames:
        print(f"\n  add-frames in a weapon band with nobody moving ({add_frames} scored):")
        for _entry, _low, _high, label in WEAPON_BANDS:
            print(f"     {label:28s} {in_band[label]:6d}  {100 * in_band[label] / add_frames:5.1f}%")
        print(f"     {'>> reachable by something':28s} {reachable:6d}  {100 * reachable / add_frames:5.1f}%")
        clump.sort()
        print(f"  adds inside one {SPLASH_YD:.0f} yd splash: median {pick(clump, .5)}  p75 {pick(clump, .75)}"
              f"  max {clump[-1]}")

    # ---- and what share of the raid's damage taken is theirs? ------------------------------------
    # Players only: from v13 the hulls have dmg rows too, and they would swamp the share.
    taken = collections.Counter()
    for rec in trace.of("dmg"):
        if rec.get("d") in fl.roster:
            taken[rec.get("sp")] += rec.get("a", 0)
    total = sum(taken.values())
    if total:
        print(f"\n  Lash {LASH_SPELL} share of raid damage taken: "
              f"{100 * taken[LASH_SPELL] / total:.1f}% ({taken[LASH_SPELL]:,} of {total:,})")
    return 0


# ------------------------------------------------------------------------------------------ --corners

def ward_waves(tracks: dict[int, list[tuple]]) -> list[tuple[int, int, list[int]]]:
    """`(corner, first seen, adds)` per wave: adds first seen within SPAWN_YD of a corner, grouped while
    they appear inside WAVE_WINDOW_MS of the wave's first."""
    spawned = []
    for guid, track in tracks.items():
        t0, x0, y0 = track[0][:3]
        near = geometry.nearest((x0, y0), enumerate(ARENA_CORNERS))
        if near and near[1] <= SPAWN_YD:
            spawned.append((t0, near[0], guid))
    waves: list[list] = []
    for t0, corner, guid in sorted(spawned):
        wave = next((w for w in waves if w[0] == corner and t0 - w[1] <= WAVE_WINDOW_MS), None)
        if wave:
            wave[2].append(guid)
        else:
            waves.append([corner, t0, [guid]])
    return [tuple(wave) for wave in waves]


def wave_cleared_ms(tracks: dict[int, list[tuple]], adds: list[int], start: int, end: int) -> int | None:
    """When the wave's last add died, from `start`; None while any add was still up at `end` or left at
    full health."""
    last = start
    for guid in adds:
        track = tracks[guid]
        if track[-1][0] >= end - 300 or track[-1][3] >= 90:
            return None
        last = max(last, track[-1][0])
    return last - start


def show_corners(trace: Trace) -> int:
    fl = fight(trace)
    tracks = add_tracks(fl)
    print("Corner containment: each ward wave against the siege engine posted at that corner\n")
    posts = [post_point(i) for i in range(len(ARENA_CORNERS))]

    # ---- arrival at each post after engage -------------------------------------------------------
    arrived: dict[int, tuple[int, int]] = {}
    for frame in fl.frames:
        for guid, (x, y, hp, entry, _mv, _pw, _o) in frame.hulls.items():
            if entry != SIEGE or hp <= 0:
                continue
            for index, (px, py) in enumerate(posts):
                if index not in arrived and math.hypot(x - px, y - py) <= POSTED_YD:
                    arrived[index] = (frame.t, guid)
    print("  first siege engine within 15 yd of each post:")
    for index in range(len(posts)):
        when = arrived.get(index)
        print(f"     post {index}: " + (f"{clock(when[0])} ({when[1] & 0xffffffff})" if when else "never"))

    if not tracks:
        print("\n  no adds in this trace - the Tower of Life was down.")
        return 0
    diagnosis = timed_out(fl)
    if diagnosis:
        print(f"\n  {diagnosis}")

    drives = holder_spans(trace, "fl.drive", fl.end)
    drivers = fl.drivers()
    quality = {row["guid"]: row for row in hold_quality(tracks, fl)}

    print(f"\n  {'wave':>9s} {'post':>4s} {'adds':>4s} {'engine':>7s} {'driving':>8s} {'took':>5s} {'thrown':>6s}"
          f" {'travel':>7s} {'left':>5s} {'kill':>6s} {'clear':>6s} {'hull lost':>9s}")
    manned = first_on_post = total_adds = left_manned = cleared_manned = 0
    for corner, start, adds in ward_waves(tracks):
        px, py = posts[corner]
        frame = fl.frame_at(start)
        engine = None
        if frame:
            near = geometry.nearest((px, py), {g: (h[0], h[1]) for g, h in frame.hulls.items()
                                               if h[3] == SIEGE and h[2] > 0})
            engine = near[0] if near and near[1] <= POSTED_YD else None
        driving = value_at(drives.get(drivers.get(engine)), start, "-") if engine else "-"
        thrown = left = 0
        took = []
        travel, kills = 0.0, []
        for guid in adds:
            track = tracks[guid]
            if quality[guid]["took"] is not None:
                took.append(quality[guid]["took"] / 1000.0)
            for a, b in zip(track, track[1:]):
                if b[0] - a[0] <= 1000 and math.hypot(b[1] - a[1], b[2] - a[2]) > KNOCKBACK_YD:
                    thrown += 1
            travel = max(travel, max(math.hypot(p[1] - track[0][1], p[2] - track[0][2]) for p in track))
            left += any(math.hypot(p[1] - px, p[2] - py) > CORNER_HOLD_RADIUS for p in track)
            if track[-1][3] < 90 and track[-1][0] < fl.end - 300:
                kills.append((track[-1][0] - track[0][0]) / 1000.0)
        lost = "-"
        if engine is not None:
            later = fl.frame_at(min(start + WARD_WAVE_MS, fl.end))
            before, after = frame.hulls[engine][2], later.hulls.get(engine, (0, 0, 0.0))[2] if later else 0.0
            lost = f"{before - after:.0f}"
        cleared = wave_cleared_ms(tracks, adds, start, fl.end)
        total_adds += len(adds)
        if engine is not None:
            manned += 1
            first_on_post += len(took)
            left_manned += left
            cleared_manned += cleared is not None and cleared <= WARD_WAVE_MS
        kill = f"{statistics.median(kills):.0f}s" if kills else "-"
        clear = f"{cleared / 1000.0:.0f}s" if cleared is not None else "-"
        claim = f"{statistics.median(took):.1f}s" if took else "-"
        print(f"  {clock(start):>9s} {corner:4d} {len(adds):4d} {engine & 0xffffffff if engine else '-':>7}"
              f" {driving:>8s} {claim:>5s} {thrown:6d} {travel:6.0f}y {left:5d} {kill:>6s} {clear:>6s} {lost:>9s}")

    waves = len(ward_waves(tracks))
    print(f"\n  waves with an engine on the post: {manned} of {waves}")
    if manned:
        print(f"  manned waves dead before the next ({WARD_WAVE_MS / 1000:.1f} s): {cleared_manned} of {manned}")
    manned_adds = sum(len(adds) for corner, start, adds in ward_waves(tracks)
                      if fl.frame_at(start) and any(h[3] == SIEGE and h[2] > 0 and
                                                    math.hypot(h[0] - posts[corner][0], h[1] - posts[corner][1]) <= POSTED_YD
                                                    for h in fl.frame_at(start).hulls.values()))
    if manned_adds:
        print(f"  adds at a manned post a siege engine took over: {first_on_post} of {manned_adds}")
        print(f"  adds at a manned post that left {CORNER_HOLD_RADIUS:.0f} yd of it: {left_manned} of {manned_adds}")

    # Taking the add is the easy half. Under Fire Cannon's 10 yd floor and outside Ram's cone, a held add
    # is safe from the post and from the fleet too.
    rows = [row for row in quality.values() if row["frames"]]
    if rows:
        frames = sum(row["frames"] for row in rows)
        floor = sum(row["under_floor"] for row in rows)
        blind = sum(row["blind"] for row in rows)
        print(f"\n  once a siege engine holds it ({len(rows)} adds, {frames} frames):")
        print(f"     under Fire Cannon's {FIRE_CANNON_MIN:.0f} yd floor   : {100 * floor / frames:5.1f}%")
        print(f"     and outside its Ram cone too      : {100 * blind / frames:5.1f}%")
        rates = [(row["rate"], row) for row in rows if row["rate"] is not None]
        shot = [rate for rate, row in rates if row["blind"] * 2 < row["frames"]]
        deaf = [rate for rate, row in rates if row["blind"] * 2 >= row["frames"]]
        if shot:
            print(f"     %/s while a gun bears             : {statistics.median(shot):5.1f}  ({len(shot)} adds)")
        if deaf:
            print(f"     %/s while none does               : {statistics.median(deaf):5.1f}  ({len(deaf)} adds)")
    return 0


# -------------------------------------------------------------------------------------------- --vents

def between_channels(points: list[tuple[int, float]], channels, lead_ms: int) -> list[float]:
    """The distances of `[(t, distance)]` lying outside every `[start - lead_ms, stop]` channel window."""
    return [distance for when, distance in points
            if not any(start - lead_ms <= when <= stop for start, stop, _ in channels)]


def show_vents(trace: Trace) -> int:
    fl = fight(trace)
    channels = vent_channels(trace)
    print("Flame Vents: a 10 s channel every 20 s, 11 damage ticks if nothing stops it\n")
    if not channels:
        print("  no 63847 ticks in this trace")
        return 0

    ends = trace.of("end")
    pull_end = ends[-1]["t"] if ends else channels[-1][1] + VENT_GAP_MS + 1
    # A channel the pull ended under is short for a reason that is not an interrupt.
    scored = [c for c in channels if pull_end - c[0] >= VENT_TICKS_FULL * 1000]
    short = [c for c in scored if c[2] < VENT_TICKS_FULL]
    held = sum(c[1] - c[0] for c in channels) / 1000.0
    print(f"  channels seen    : {len(channels)}, {held:.0f} s of channel out of {pull_end / 1000.0:.0f} s")
    print(f"  ticks per channel: {[c[2] for c in channels]}")
    print(f"  cut short        : {len(short)} of {len(scored)} that had room to finish")

    shots = [rec for rec in trace.of("note") if rec.get("k") == "fl.vent"]
    if not shots:
        print("  Electroshock     : no fl.vent notes - nothing fired, or the trace predates the probe")
    else:
        hit = sum(1 for rec in shots if rec.get("txt") == "hit")
        print(f"  Electroshock     : {len(shots)} cast, {hit} stopped the channel")
        unclaimed = []
        for start, stop, ticks in scored:
            if ticks < VENT_TICKS_FULL or any(start - 1500 <= rec["t"] <= stop + 1000 for rec in shots):
                continue
            frame = fl.frame_at(start)
            sieges = [math.hypot(h[0] - frame.boss[0], h[1] - frame.boss[1])
                      for h in frame.hulls.values() if h[3] == SIEGE and h[2] > 0] if frame else []
            if sieges:
                unclaimed.append((start, ticks, len(sieges), min(sieges)))
        print(f"  ran full with nobody firing and a siege engine alive: {len(unclaimed)}")
        for start, ticks, alive, nearest in unclaimed:
            print(f"     {clock(start):>9s}  {ticks:2d} ticks  {alive} alive, nearest {nearest:.1f} yd from his centre")

    reserve = latch_spans(trace, "fl.reserve", fl.end)
    if scored and any(as_guid(held) for held, _, _ in reserve):
        reach = ELECTROSHOCK_RADIUS + BOSS_REACH
        drivers = fl.drivers()
        rushes = [rec for rec in trace.of("note") if rec.get("k") == "fl.rush"]
        branch_at = drive_branch_at(fl)
        forced = [rec for rec in trace.of("move")
                  if rec.get("by") == DRIVE_ACTION and rec.get("pr") == "forced"]
        print(f"\n  the fl.reserve engine per channel (Electroshock reaches {reach:.0f} yd from his centre;"
              " rush is fl.rush, else a step faster than any hull drives):")
        for start, stop, ticks in scored:
            # A second past the last tick, so a channel cut at once still has frames and the shot that cut it.
            hull = as_guid(value_at(reserve, start))
            points = [(f.t, f.hulls[hull], f.boss) for f in fl.frames
                      if start - VENT_RUSH_LEAD_MS - 1000 <= f.t <= stop + 1000 and hull in f.hulls]
            during = [(t, math.hypot(ride[0] - boss[0], ride[1] - boss[1])) for t, ride, boss in points if t >= start]
            if not hull or not during:
                print(f"     {clock(start):>9s}  {ticks:2d} ticks  no reserve hull")
                continue
            driver = drivers.get(hull)
            noted = next((rec["t"] for rec in rushes if rec.get("g") == driver
                          and start - VENT_RUSH_LEAD_MS - 1000 <= rec["t"] <= stop), None)
            rush = noted if noted is not None else first_rush([(t, ride[0], ride[1]) for t, ride, _ in points])
            inside = first_within(during, reach)
            fired = [f"{trace.name(rec['g'])} {rec.get('txt')} +{(rec['t'] - start) / 1000:.1f}s" for rec in shots
                     if start - 1500 <= rec["t"] <= stop + 1000]
            take = lambda when: f"{(when - start) / 1000:+.1f}s" if when is not None else "never"  # noqa: E731
            print(f"     {clock(start):>9s}  {ticks:2d} ticks  {trace.name(driver) if driver else '-':12s}"
                  f"  start {during[0][1]:5.1f}  closest {min(d for _, d in during):5.1f}  in reach {take(inside):>7s}"
                  f"  rush {take(rush):>7s}  {', '.join(fired) or 'no shot'}")

            # What it was doing instead. A hazard branch here explains a lost channel: the dodge outranks
            # the interrupt, and past Electroshock's reach the engine drops the duty.
            dodging = [b for b in (branch_at(hull, t) for t, _ in during) if b.startswith("hazard")]
            lost = rush is not None and any(rush <= rec["t"] <= rush + 1000 and rec.get("g") == driver
                                            for rec in forced)
            if dodging or lost:
                worst = collections.Counter(dodging).most_common(1)
                note = f"{100 * len(dodging) / len(during):.0f}% of the channel in {worst[0][0]}" if worst else ""
                if lost:
                    note = ", ".join(filter(None, [note, "a forced leg overrode the rush within 1 s"]))
                print(f"     {'':>9s}  {'':8s}  {note}")

        # Pursued never lands mid-channel, so between channels is where the reserve is exposed to a switch.
        ram_reach = BOSS_REACH + VEHICLE_SIZE[SIEGE] + RAM_CAST_RANGE
        points = []
        for frame in fl.frames:
            ride = frame.hulls.get(as_guid(value_at(reserve, frame.t)))
            if ride and ride[2] > 0:
                points.append((frame.t, math.hypot(ride[0] - frame.boss[0], ride[1] - frame.boss[1])))
        between = between_channels(points, channels, VENT_APPROACH_LEAD_MS)
        if between:
            inside = sum(1 for distance in between if distance <= ram_reach)
            print(f"\n  the reserve between channels (more than {VENT_APPROACH_LEAD_MS // 1000} s before one): inside"
                  f" Battering Ram's {ram_reach:.1f} yd {100 * inside / len(between):.0f}% of {len(between)} frames,"
                  f" median {statistics.median(between):.1f} yd from his centre")

    # Same window shape as the add attrition, so the two numbers can be read side by side.
    windows = collections.defaultdict(lambda: [None, None, 0, 0])
    for frame in fl.frames:
        under = any(a - 500 <= frame.t <= b + 1500 for a, b, _ in channels)
        for guid, hull in frame.hulls.items():
            cell = windows[(guid, frame.t // ATTRITION_WINDOW_MS)]
            if cell[0] is None:
                cell[0] = hull[2]
            cell[1] = hull[2]
            cell[2] += 1 if under else 0
            cell[3] += 1
    inside, outside = [], []
    for first, last, under, samples in windows.values():
        if samples >= 5:
            (inside if under * 2 >= samples else outside).append(first - last)
    if inside and outside:
        print(f"\n  hull health lost per {ATTRITION_WINDOW_MS // 1000} s:")
        print(f"     while it is channelling: {sum(inside) / len(inside):5.2f}%   ({len(inside)} windows)")
        print(f"     otherwise              : {sum(outside) / len(outside):5.2f}%   ({len(outside)} windows)")
    return 0


def popcount(value: int) -> int:
    return bin(value).count("1")


def turret_changes(spans) -> tuple[list[int], list[int]]:
    kills: list[int] = []
    installs: list[int] = []
    previous = None
    for value, start, _stop in spans:
        mask = int(value) if str(value).isdigit() else 0
        if previous is not None:
            kills += [start] * popcount(previous & ~mask)
            installs += [start] * popcount(mask & ~previous)
        previous = mask
    return kills, installs


def held_windows(spans, value: str = "1") -> list[tuple[int, int]]:
    return [(start, stop) for held, start, stop in spans if held == value]


def hp_rates(points: list[tuple[int, float]], windows: list[tuple[int, int]]) -> tuple[float, float]:
    lost = [0.0, 0.0]
    seconds = [0.0, 0.0]
    for (t0, h0), (t1, h1) in zip(points, points[1:]):
        dt = (t1 - t0) / 1000.0
        if not 0 < dt <= 2.0 or h1 > h0:
            continue
        mid = (t0 + t1) / 2
        side = 0 if any(start <= mid < stop for start, stop in windows) else 1
        lost[side] += h0 - h1
        seconds[side] += dt
    return tuple(lost[i] / seconds[i] if seconds[i] else 0.0 for i in (0, 1))


def throw_records(notes: list[dict]) -> list[tuple[int, int, int, float, float]]:
    out = []
    for rec in notes:
        parts = str(rec.get("txt", "")).split()
        if len(parts) != 3 or not parts[0].isdigit():
            continue
        try:
            out.append((rec["t"], rec.get("g", 0), int(parts[0]), float(parts[1]), float(parts[2])))
        except ValueError:
            continue
    return out


def first_value_after(track, when: int, window_ms: int, wanted: str) -> int | None:
    for held, start, stop in track or ():
        if held == wanted and start <= when + window_ms and stop > when:
            return max(start, when)
    return None


def seat_stays(track, value: str) -> list[tuple[int, int, str]]:
    out = []
    for index, (held, start, stop) in enumerate(track or ()):
        if held == value:
            after = track[index + 1][0] if index + 1 < len(track) else "-"
            out.append((start, stop, after))
    return out


def his_frame(boss: tuple[float, float, float], point: tuple[float, float]) -> tuple[float, float]:
    dx, dy = point[0] - boss[0], point[1] - boss[1]
    return (dx * math.cos(boss[2]) + dy * math.sin(boss[2]), -dx * math.sin(boss[2]) + dy * math.cos(boss[2]))


def seat_label(local: tuple[float, float], rider: bool) -> str:
    shift = RIDER_BEHIND_TURRET if rider else 0.0
    return min(TURRET_SPOTS, key=lambda seat: math.hypot(local[0] - TURRET_SPOTS[seat][0] + shift,
                                                         local[1] - TURRET_SPOTS[seat][1]))


def bearing_deg(origin: tuple[float, float], facing: float, point: tuple[float, float]) -> float:
    off = math.atan2(point[1] - origin[1], point[0] - origin[0]) - facing
    return abs(math.degrees((off + math.pi) % (2 * math.pi) - math.pi))


def seat_bearing(rider_seat: str, turret_seat: str) -> float:
    ahead, left = TURRET_SPOTS[rider_seat]
    return bearing_deg((ahead - RIDER_BEHIND_TURRET, left), 0.0, TURRET_SPOTS[turret_seat])


def bearing_band(degrees: float) -> str:
    if degrees <= SET_FACING_DEG:
        return "ahead"
    return "flank" if degrees <= CAST_ARC_DEG else "behind"


def turn_sample(boss: tuple[float, float, float], moved: bool, rider: tuple[float, float, float],
                turret: tuple[float, float]) -> str | None:
    if bearing_deg((rider[0], rider[1]), boss[2], turret) <= CAST_ARC_DEG:
        return None
    faced = bearing_deg((rider[0], rider[1]), rider[2], turret) <= CAST_ARC_DEG
    return f"{'moving' if moved else 'still'} {'faced' if faced else 'not'}"


def concurrent_max(stays: list[tuple[int, int]]) -> int:
    edges = sorted([(start, 1) for start, _ in stays] + [(stop, -1) for _, stop in stays])
    best = held = 0
    for _when, step in edges:
        held += step
        best = max(best, held)
    return best


def rider_stays(trace: Trace, fl: Fight) -> list[dict]:
    tracks = holder_spans(trace, "fl.seat", fl.end)
    classes = {member["g"]: member.get("c", 0) for member in trace.header.get("roster", [])}
    jumps = collections.defaultdict(list)
    for rec in trace.of("note"):
        if rec.get("k") == "fl.jump":
            jumps[rec.get("g", 0)].append((rec["t"], str(rec.get("txt", ""))))

    stays = []
    for member, track in tracks.items():
        for start, stop, _after in seat_stays(track, ON_HIS_SEAT):
            why = next((txt for t, txt in jumps.get(member, ()) if abs(t - stop) <= JUMP_NOTE_MS), "ejected")
            stays.append({"g": member, "cls": classes.get(member, 0), "start": start, "stop": stop, "end": why,
                          "seat": None, "dealt": collections.Counter(), "secs": collections.Counter(),
                          "turned": collections.Counter()})
    stays.sort(key=lambda stay: stay["start"])

    samples: dict[int, list[tuple[int, int, str | None]]] = collections.defaultdict(list)
    seats: dict[int, collections.Counter] = collections.defaultdict(collections.Counter)
    last = None
    for snap in trace.of("snap"):
        when = snap["t"]
        live = [index for index, stay in enumerate(stays) if stay["start"] <= when < stay["stop"]]
        if not live:
            last = None
            continue
        rows = {row[0]: row for row in snap.get("u", [])}
        boss = next((row for guid, row in rows.items() if trace.entries.get(guid) == BOSS_ENTRY), None)
        if not boss:
            last = None
            continue
        frame = (boss[1], boss[2], boss[4])
        moved = last is not None and math.hypot(frame[0] - last[0], frame[1] - last[1]) > BOSS_MOVED_YD
        last = frame
        for index in live:
            row = rows.get(stays[index]["g"])
            if not row or len(row) <= 11:
                continue
            seats[index][seat_label(his_frame(frame, (row[1], row[2])), rider=True)] += 1
            target = rows.get(row[7]) if trace.entries.get(row[7]) == TURRET_ENTRY else None
            aim = seat_label(his_frame(frame, (target[1], target[2])), rider=False) if target else None
            samples[index].append((when, row[11], aim))
            if target:
                turn = turn_sample(frame, moved, (row[1], row[2], row[4]), (target[1], target[2]))
                if turn:
                    stays[index]["turned"][turn] += 1

    for index, stay in enumerate(stays):
        if not seats[index]:
            continue
        stay["seat"] = seats[index].most_common(1)[0][0]
        for (t0, dealt0, aim), (t1, dealt1, _next) in zip(samples[index], samples[index][1:]):
            if aim is None or not 0 < t1 - t0 <= 3000:
                continue
            band = bearing_band(seat_bearing(stay["seat"], aim))
            stay["dealt"][band] += max(dealt1 - dealt0, 0)
            stay["secs"][band] += (t1 - t0) / 1000.0
    return stays


def turned_line(stays: list[dict]) -> str:
    turned = sum((stay["turned"] for stay in stays), collections.Counter())
    parts = []
    for motion in ("moving", "still"):
        faced, total = turned[f"{motion} faced"], turned[f"{motion} faced"] + turned[f"{motion} not"]
        if total:
            parts.append(f"while he is {motion} {faced}/{total} ({100 * faced / total:.0f}%)")
    return ("riders turned onto a turret behind them (past 90 deg of his heading): " +
            (", ".join(parts) if parts else "no such samples"))


def show_riders(trace: Trace) -> int:
    fl = fight(trace)
    stays = rider_stays(trace, fl)
    cap = RIDER_CAP[trace.header.get("diff") in (1, 3)]
    print("His seats: who rode, which seat, how each stay ended, and the damage each rider dealt by where\n"
          f"its turret sat against his heading (ahead <= {SET_FACING_DEG:.0f} deg, flank <= {CAST_ARC_DEG:.0f},"
          " behind)\n")
    if not stays:
        print("  nobody rode his seats")
        return 0
    for stay in stays:
        rates = "  ".join(f"{band} {stay['dealt'][band] / stay['secs'][band]:6.0f}/s"
                          for band in ("ahead", "flank", "behind") if stay["secs"][band] >= 1.0)
        print(f"     {trace.name(stay['g']):14s} c{stay['cls']:<2d} {stay['seat'] or '?':11s}"
              f" {clock(stay['start']):>9s} for {(stay['stop'] - stay['start']) / 1000:5.1f} s"
              f"  {stay['end']:10s} {rates}")

    totals = {band: (sum(s["dealt"][band] for s in stays), sum(s["secs"][band] for s in stays))
              for band in ("ahead", "flank", "behind")}
    print("\n  riders at once: max " + str(concurrent_max([(s["start"], s["stop"]) for s in stays]))
          + f" (cap {cap}); hunters seated {sum(1 for s in stays if s['cls'] == HUNTER_CLASS)} (want 0)")
    print("  damage dealt at a turret " + ", ".join(
        f"{band} {dealt / secs:,.0f}/s over {secs:.0f} s" for band, (dealt, secs) in totals.items() if secs))
    print("  " + turned_line(stays))
    print("  seats " + ", ".join(f"{seat} {n}" for seat, n in
                                 collections.Counter(s["seat"] or "?" for s in stays).most_common())
          + "; ended " + ", ".join(f"{why} {n}" for why, n in
                                   collections.Counter(s["end"] for s in stays).most_common()))
    unloads = collections.Counter(str(rec.get("txt", "")) for rec in trace.of("note") if rec.get("k") == "fl.unload")
    print("  catapult unloads (fl.unload): " + (", ".join(f"{why} {n}" for why, n in unloads.most_common())
                                                 or "none"))
    return 0


def aura_windows(records, spell: int, end: int) -> dict[int, list[tuple[int, int]]]:
    opened: dict[int, int] = {}
    windows: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in sorted((row for row in records if row.get("sp") == spell), key=lambda row: row["t"]):
        guid = rec.get("d", 0)
        if rec.get("r") == 0:
            opened.setdefault(guid, rec["t"])
        elif guid in opened:
            windows[guid].append((opened.pop(guid), rec["t"]))
    for guid, start in opened.items():
        windows[guid].append((start, end))
    return dict(windows)


def hooked_strandings(jumps: list[tuple[int, int, str]], hooked: dict[int, list[tuple[int, int]]]) -> int:
    return sum(1 for member, when, why in jumps
               if why == "stranded" and any(start <= when <= stop for start, stop in hooked.get(member, ())))


def show_mechanics(trace: Trace) -> int:
    fl = fight(trace)
    print("Catapult, his turrets and the stun: throws, landings, turret kills, Systems Shutdowns, jumps,\n"
          "chopper pickups and heals, the drive back to a gun, crate grabs\n")

    tracks = holder_spans(trace, "fl.seat", fl.end)
    if not tracks:
        print("  no fl.seat notes: a trace from before the catapult work, or a pull nobody boarded")

    loads = [rec for rec in trace.of("note") if rec.get("k") == "fl.load"]
    throws = throw_records([rec for rec in trace.of("note") if rec.get("k") == "fl.throw"])
    landed = 0
    print(f"  catapult: {len(loads)} bot loads (fl.load), {len(throws)} bot throws (fl.throw)")
    for when, driver, passenger, distance, speed in throws:
        seated = first_value_after(tracks.get(passenger), when, LAND_WINDOW_MS, ON_HIS_SEAT)
        landed += seated is not None
        outcome = f"on his seat +{(seated - when) / 1000:.1f} s" if seated is not None else "MISSED"
        print(f"     {clock(when):>9s}  {trace.name(driver):14s} threw {trace.name(passenger):14s}"
              f" {distance:3.0f} yd, he ran {speed:4.1f} yd/s  {outcome}")
    if throws:
        print(f"     landed {landed} of {len(throws)}")
    boarded = sum(1 for track in tracks.values() for held, _s, _e in track if held == ON_HIS_SEAT)
    print(f"  his seats boarded {boarded} times (bots and humans alike, fl.seat 6)")

    turret_spans = latch_spans(trace, "fl.turrets", fl.end)
    kills, installs = turret_changes(turret_spans)
    shutdowns = held_windows(latch_spans(trace, "fl.shutdown", fl.end))
    print(f"\n  turrets killed {len(kills)}, installed again {len(installs)}; Systems Shutdowns {len(shutdowns)}")
    points = [(frame.t, frame.boss_hp) for frame in fl.frames if frame.boss_hp is not None]
    boss = next((guid for guid, entry in trace.entries.items() if entry == BOSS_ENTRY), None)
    maxhp = trace.maxhp.get(boss, 0) if boss else 0
    for start, stop in shutdowns:
        inside, _ = hp_rates([p for p in points if start <= p[0] <= stop], [(start, stop)])
        amount = f"  {inside * maxhp / 100 * (stop - start) / 1000:,.0f} hp" if maxhp else ""
        print(f"     {clock(start):>9s}  {(stop - start) / 1000:4.1f} s  he lost {inside:5.2f}%/s{amount}")
    if shutdowns and points:
        inside, outside = hp_rates(points, shutdowns)
        ratio = f"  ({inside / outside:.2f}x)" if outside else ""
        print(f"     boss health lost: {inside:.2f}%/s inside the stuns, {outside:.2f}%/s outside{ratio}")
    sent = [(rec["t"], as_guid(rec.get("txt"))) for rec in loads if as_guid(rec.get("txt"))]
    if sent:
        drivers = fl.drivers()
        per = collections.Counter(demolisher for _t, demolisher in sent)
        repeats, chances = wave_repeats(sent, [start for start, _stop in shutdowns])
        print("     catapult loads by demolisher (its driver): "
              + ", ".join(f"{trace.name(drivers[d]) if d in drivers else d & 0xffffffff} {n}"
                          for d, n in per.most_common())
              + f"; loading again in the next wave {repeats} of {chances}")

    jumps = collections.defaultdict(list)
    for rec in trace.of("note"):
        if rec.get("k") == "fl.jump":
            jumps[rec.get("g", 0)].append((rec["t"], str(rec.get("txt", ""))))
    jumped = ejected = picked = dead = 0
    own_jumps: list[tuple[int, int, str]] = []
    on_foot: list[float] = []
    print("\n  off his back (fl.seat 6 -> on foot), then on foot until a chopper or a gun took them:")
    for member, track in sorted(tracks.items(), key=lambda kv: trace.name(kv[0])):
        for start, stop, after in seat_stays(track, ON_HIS_SEAT):
            if after != ON_FOOT:
                continue
            why = next((txt for t, txt in jumps.get(member, ()) if abs(t - stop) <= JUMP_NOTE_MS), None)
            own = why is not None
            jumped += own
            ejected += not own
            if own:
                own_jumps.append((member, stop, why))
            walk = next(((s, e, nxt) for s, e, nxt in seat_stays(track, ON_FOOT) if s == stop), None)
            fate = "-"
            if walk:
                fate = SEAT_NAMES.get(walk[2], walk[2])
                if walk[2] in (CHOPPER_PASSENGER, DEMO_GUNNER):
                    picked += 1
                    on_foot.append((walk[1] - walk[0]) / 1000.0)
                elif walk[2] == "0":
                    dead += 1
                fate += f" after {(walk[1] - walk[0]) / 1000:.1f} s"
            print(f"     {trace.name(member):14s} seated {clock(start):>9s} for {(stop - start) / 1000:5.1f} s,"
                  f" {'jumped (' + why + ')' if own else 'ejected'}, then {fate}")
    hooked = hooked_strandings(own_jumps, aura_windows(trace.of("aura"), HOOKSHOT_AURA, fl.end))
    print(f"     jumped {jumped} (stranded with the hookshot still on {hooked}, want 0), ejected {ejected};"
          f" off their feet {picked}"
          + (f" (median {statistics.median(on_foot):.1f} s on foot)" if on_foot else "") + f", died on foot {dead}")
    stays = rider_stays(trace, fl)
    if stays:
        rates = []
        for band in ("ahead", "flank", "behind"):
            secs = sum(s["secs"][band] for s in stays)
            if secs:
                rates.append(f"{band} {sum(s['dealt'][band] for s in stays) / secs:,.0f}/s")
        print(f"     riders at once max {concurrent_max([(s['start'], s['stop']) for s in stays])}"
              f" (cap {RIDER_CAP[trace.header.get('diff') in (1, 3)]}), hunters seated"
              f" {sum(1 for s in stays if s['cls'] == HUNTER_CLASS)}; rider damage at a turret "
              + ", ".join(rates) + " (--riders)")
        print(f"     {turned_line(stays)}")

    pickups = holder_spans(trace, "fl.pickup", fl.end)
    assigned = sum(1 for track in pickups.values() for held, _s, _e in track if held not in ("0", ""))
    rides = [(member, start, stop, after) for member, track in tracks.items()
             for start, stop, after in seat_stays(track, CHOPPER_PASSENGER)]
    reguns = [rec for rec in trace.of("note") if rec.get("k") == "fl.regun"]
    origins = holder_spans(trace, "fl.origin", fl.end)
    home = sum(1 for rec in reguns
               if value_at(origins.get(rec.get("g", 0)), rec["t"]) == str(rec.get("txt", "")))
    back = sum(1 for _m, _s, _e, after in rides if after == DEMO_GUNNER)
    rode = [(stop - start) / 1000.0 for _m, start, stop, after in rides if after == DEMO_GUNNER]
    print(f"\n  choppers: {assigned} pickups assigned (fl.pickup), {len(rides)} rides in a rear seat,"
          f" {back} ended on a demolisher's gun"
          + (f" (median ride {statistics.median(rode):.1f} s)" if rode else ""))
    print(f"     bot hops onto a gun (fl.regun) {len(reguns)}, onto the demolisher that threw them {home}")

    kits = [rec for rec in trace.of("note") if rec.get("k") == "fl.heal"]
    healed = [rec for rec in trace.of("heal") if rec.get("sp") == FIRST_AID_KIT]
    print(f"     First Aid Kit: {len(kits)} bot casts (fl.heal), {len(healed)} heal rows,"
          f" {sum(rec.get('a', 0) - rec.get('oh', 0) for rec in healed):,} healed")

    casts = [rec for rec in trace.of("cast") if rec.get("sp") == GRAB_CRATE]
    ledger = crate_duplicates(casts)
    taken = sum(1 for rec in trace.of("note") if rec.get("k") == "fl.crate" and str(rec.get("txt")) == "1")
    print(f"\n  crate grabs: {ledger['casts']} casts on {ledger['crates']} crates, repeats inside the"
          f" {CRATE_DESPAWN_MS} ms despawn {ledger['same'] + ledger['cross']} (want 0), crates claimed {taken} (fl.crate)")
    return 0


def fire_bounces(seq: list[tuple[int, str]], family: tuple[str, ...], window_ms: int = BOUNCE_MS) -> list[int]:
    return [t1 for (t0, b0), (t1, b1), (t2, b2) in zip(seq, seq[1:], seq[2:])
            if b0 in family and b1 == "hazard:inferno" and b2 in family and t2 - t0 < window_ms]


def gun_seat_state(value: str, demolisher: int, seat_of) -> str | None:
    if value in ("", "0"):
        return None
    if value == str(demolisher):
        return "no gun seat"
    seat = seat_of(int(value)) if value.isdigit() else None
    return None if seat in (DEMO_GUNNER, CATAPULT) else f"held by a bot reading fl.seat {seat}"


def chopper_driver(fl: Fight, seats, member: int, when: int) -> int | None:
    frame = fl.frame_at(when)
    spot = frame.bots.get(member) if frame else None
    if not spot:
        return None
    choppers = {guid: (h[0], h[1]) for guid, h in frame.hulls.items() if h[3] == CHOPPER and h[2] > 0}
    near = geometry.nearest((spot[0], spot[1]), choppers)
    if not near or near[1] > CREW_YD:
        return None
    hx, hy = choppers[near[0]]
    return next((bot for bot, (bx, by, _hp) in frame.bots.items()
                 if value_at(seats.get(bot), frame.t) == CHOPPER_DRIVER and math.hypot(bx - hx, by - hy) <= CREW_YD),
                None)


def gun_seat_losses(track: list[tuple[str, int, int]], demolisher: int) -> list[int]:
    own = str(demolisher)
    return [start for index, (value, start, _stop) in enumerate(track)
            if value == own and (index == 0 or track[index - 1][0] != own)]


def gun_loss_cause(when: int, demolisher: int, loads: list[tuple[int, int, int]], grabs: dict[int, list[int]],
                   load_casts: list[tuple[int, int, int]]) -> str:
    recent = [(t, gunner) for t, gunner, target in loads
              if target == demolisher and when - GUN_LOSS_LOOKBACK_MS <= t <= when]
    if any(0 <= t - grab <= GRAB_RACE_MS for t, gunner in recent for grab in grabs.get(gunner, ())):
        return "grab in flight"
    if any(target == demolisher and caster != gunner and abs(t - loaded) <= STACKED_LOAD_MS
           for t, caster, target in load_casts for loaded, gunner in recent):
        return "two loads"
    return "other"


def crew_tier(role: str, cls: int) -> str:
    if role == "ranged":
        return "hunter" if cls == HUNTER_CLASS else "rider"
    return "other"


def idle_rear_seats(fl: Fight, seats, gun, pickups) -> tuple[int, set[int]]:
    idle_ms, idle_bots, last = 0, set(), None
    for frame in fl.frames:
        step = frame.t - last if last is not None else 0
        last = frame.t
        living = {member: track for member, track in seats.items() if fl.deaths.get(member, fl.end + 1) > frame.t}
        free_gun = any(value_at(track, frame.t) == "0" and frame.hulls.get(demolisher, (0, 0, 0))[2] > 0
                       for demolisher, track in gun.items())
        walking = any(value_at(track, frame.t) == ON_FOOT and value_at(pickups.get(member), frame.t, "0") == "0"
                      for member, track in living.items())
        if free_gun or not walking:
            continue
        riding = [member for member, track in living.items() if value_at(track, frame.t) == CHOPPER_PASSENGER]
        idle_ms += step * len(riding)
        idle_bots.update(riding)
    return idle_ms, idle_bots


def show_gun_seats(trace: Trace, fl: Fight, seats, gun) -> None:
    loads = [(rec["t"], rec.get("g", 0), as_guid(rec.get("txt"))) for rec in trace.of("note") if rec.get("k") == "fl.load"]
    grabs: dict[int, list[int]] = collections.defaultdict(list)
    load_casts = []
    for rec in trace.of("cast"):
        if rec.get("sp") == GRAB_CRATE:
            grabs[rec.get("s", 0)].append(rec["t"])
        elif rec.get("sp") == LOAD_SPELL:
            load_casts.append((rec["t"], rec.get("s", 0), rec.get("tgt", 0)))
    causes = collections.Counter(gun_loss_cause(when, demolisher, loads, grabs, load_casts)
                                 for demolisher, track in gun.items() for when in gun_seat_losses(track, demolisher))
    print(f"  gun seats lost (the core dropped the mechanic seat) {sum(causes.values())}: loaded with its crate grab"
          f" in flight {causes['grab in flight']}, two gunners loading one demolisher {causes['two loads']},"
          f" other {causes['other']} (want 0)")

    classes = {member["g"]: member.get("c", 0) for member in trace.header.get("roster", [])}
    held = collections.Counter()
    for demolisher, track in gun.items():
        for value, start, stop in track:
            holder = as_guid(value)
            if holder in fl.roster:
                held[crew_tier(trace.roles.get(holder, "?"), classes.get(holder, 0))] += stop - start
    total = sum(held.values())
    if total:
        print("  demolisher gun time by holder: " + ", ".join(
            f"{tier} {100.0 * held[tier] / total:.0f}%" for tier in CREW_TIERS))

    idle_ms, idle_bots = idle_rear_seats(fl, seats, gun, holder_spans(trace, "fl.pickup", fl.end))
    drops = collections.Counter()
    for rec in trace.of("note"):
        if rec.get("k") == "fl.drop" and str(rec.get("txt")) == "1":
            seat = value_at(seats.get(rec.get("g", 0)), rec["t"])
            drops["gun" if seat == DEMO_GUNNER else "seat" if seat == CHOPPER_PASSENGER else "other"] += 1
    print(f"  rear seats held with no free gun while a raider on foot had no pickup: {idle_ms / 1000:.0f} s"
          f" ({len(idle_bots)} passengers); told to leave (fl.drop): gunners for a rider {drops['gun']},"
          f" passengers for a raider {drops['seat']}")


def show_rides(trace: Trace) -> int:
    fl = fight(trace)
    print("Chopper legs: on foot to a pickup and a ride back to a gun, split by whether the driver's leg\n"
          "bounced off the Inferno dodge; demolisher gun seats the core holds while nobody sits there\n")
    seats = holder_spans(trace, "fl.seat", fl.end)
    drives: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in trace.of("note"):
        if rec.get("k") == "fl.drive":
            drives[rec.get("g", 0)].append((rec["t"], str(rec.get("txt", ""))))
    bounces = {(driver, kind): fire_bounces(seq, family)
               for driver, seq in drives.items() for kind, family in RIDE_BRANCHES.items()}

    legs: dict[str, dict[str, list[float]]] = {kind: {"clean": [], "bounced": []} for kind in RIDE_BRANCHES}
    stranded = collections.Counter()
    human_rides: list[tuple[float, bool]] = []
    for member, track in seats.items():
        for index, (held, start, stop) in enumerate(track):
            after = track[index + 1][0] if index + 1 < len(track) else None
            if start < OPENING_MS:
                continue
            if held == ON_FOOT and after == CHOPPER_PASSENGER:
                kind, aboard = "pickup", stop + ABOARD_MS
            elif held == CHOPPER_PASSENGER:
                kind, aboard = "ferry", start + ABOARD_MS
            else:
                continue
            driver = chopper_driver(fl, seats, member, aboard)
            if driver is None:
                continue
            if driver in trace.humans:
                if kind == "ferry" and member not in trace.humans:
                    human_rides.append(((stop - start) / 1000.0, after == DEMO_GUNNER))
                continue
            bounced = any(start <= t <= stop for t in bounces.get((driver, kind), ()))
            if kind == "ferry" and after != DEMO_GUNNER:
                ferried = any(start <= t <= stop and branch in RIDE_BRANCHES["ferry"] for t, branch in drives[driver])
                stranded["ferried" if ferried else "no ferry"] += 1
                stranded["bounced"] += ferried and bounced
                continue
            legs[kind]["bounced" if bounced else "clean"].append((stop - start) / 1000.0)

    for kind, label in (("pickup", "on foot to a pickup"), ("ferry", "ride back to a gun")):
        parts = []
        for split in ("clean", "bounced"):
            values = sorted(legs[kind][split])
            parts.append(f"{split} {len(values)}" + (f" median {statistics.median(values):.1f} s,"
                                                     f" p90 {pick(values, 0.9):.1f} s" if values else ""))
        print(f"  {label:20s}: " + "; ".join(parts))
    print(f"  rides that never reached a gun: {stranded['ferried']} with a ferry leg ({stranded['bounced']} of them"
          f" bounced), {stranded['no ferry']} with none")
    if human_rides:
        print(f"  bots riding a chopper a human drives: {len(human_rides)}, longest"
              f" {max(secs for secs, _gun in human_rides):.1f} s, never back on a gun"
              f" {sum(1 for _secs, gun in human_rides if not gun)} (want 0: a human chopper is no pickup)")
    detours = collections.Counter(branch for seq in drives.values() for _t, branch in seq
                                  if branch in ("ferry:detour", "pickup:detour"))
    print(f"  legs bounced: pickup {sum(len(v) for (_d, k), v in bounces.items() if k == 'pickup')},"
          f" ferry {sum(len(v) for (_d, k), v in bounces.items() if k == 'ferry')};"
          f" fire detours taken: pickup {detours['pickup:detour']}, ferry {detours['ferry:detour']}")

    gun = holder_spans(trace, "fl.gunseat", fl.end)
    if not gun:
        print("\n  no fl.gunseat notes: a trace from before the gun seat probe")
        return 0
    show_gun_seats(trace, fl, seats, gun)
    print(f"\n  gun seats the core held for {GUN_SEAT_WATCH_MS // 1000} s or more against the snapshots:")
    shown = 0
    for demolisher, track in sorted(gun.items()):
        for value, start, stop in track:
            if stop - start < GUN_SEAT_WATCH_MS:
                continue
            middle = (start + stop) // 2
            state = gun_seat_state(value, demolisher, lambda bot: value_at(seats.get(bot), middle))
            if state is None:
                continue
            shown += 1
            who = f" ({trace.name(int(value))})" if value.isdigit() and int(value) in fl.roster else ""
            print(f"     {demolisher & 0xffffffff:6d}  {clock(start):>9s}-{clock(stop):>9s}  {state}{who}")
    if not shown:
        print("     none (want none)")
    return 0


SECTIONS = (
    ("mechanics", "catapult throws, his turrets, Systems Shutdowns, jumps, pickups, heals, crate grabs",
     show_mechanics),
    ("riders", "his seats: who rode which seat, how each stay ended, rider damage by turret bearing",
     show_riders),
    ("hulls", "why the vehicles died, crews on foot, drive branches, Pursued escapes", show_hulls),
    ("pyrite", "Blue Pyrite stacks per demolisher, and the crate ledger", show_pyrite),
    ("energy", "dry time, stacks, the bar at each crate grab and gunner throw, cannon hits, one score line",
     show_energy),
    ("passing", "pyrite stacks lost while the driver kited or dodged, barrels thrown in passing, one score line",
     show_passing),
    ("stands", "where demolishers stand and drive, empty guns, the next gunner, gaps between stuns, one score line",
     show_stands),
    ("ram", "Battering Ram exposure only", show_ram),
    ("fury", "Hodir's Fury only", show_fury),
    ("inferno", "Mimiron's Inferno trail only", show_inferno),
    ("kite", "kite legs aimed past him, kite starts against his bearing, turn-backs, reroutes, stalls",
     show_kite),
    ("turns", "drive legs turning back on the leg before, by drive branch and hull class", show_turns),
    ("adds", "Freya's Ward adds only", show_adds),
    ("corners", "corner containment per ward wave", show_corners),
    ("vents", "Flame Vents channels and interrupts only", show_vents),
    ("rides", "chopper pickups and rides back to a gun against the fire, gun seats nobody can board",
     show_rides),
)


def main() -> int:
    return run_sections(__doc__, SECTIONS, summary=("mechanics",))


if __name__ == "__main__":
    sys.exit(main())
