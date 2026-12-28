#!/usr/bin/env python3
"""Read a Halion pull from a RaidObs trace: where the eight minutes went, and what killed the raid.

    halion.py <file>                 every section
    halion.py <file> --clock         damage per phase and realm, adds' share, time lost at 75% and 50%
    halion.py <file> --phases        physical realm, twilight realm, both at once
    halion.py <file> --tanks         who held each dragon, swing sizes, lowest health, cooldowns
    halion.py <file> --cones         Cleaves and breaths on others: who held him; how far each dragon left home
    halion.py <file> --opening       whom Halion was on in the first seconds, each area taunt, who followed the tank in
    halion.py <file> --falls         each tank who fell with a dragon on him: last hits, cooldowns left, whom it took next
    halion.py <file> --meteors       each marker: on whom, whom it hit, whom the flames burned
    halion.py <file> --adds          adds left at each meteor, how long each wave lived, Ember health, Death Grips
    halion.py <file> --carriers      each Combustion and Consumption: slot, stacks, dispel, who was near, who was slowed
    halion.py <file> --realms        who crossed and when, and who never stood in the realm it was given
    halion.py <file> --cutter        each Twilight Cutter: whom it hit, what they did, turns for nothing
    halion.py <file> --covers        Heroism, raid covers, externals, auras, Hand of Freedom
    halion.py <file> --holds         damage and cooldowns held back, and how the living bots spent their steps
    halion.py <file> --corporeality  the step in both realms: time at each, every change
    halion.py <file> --deaths        what killed the raid and when, by phase and realm
    halion.py <file> --guide         the settled tactics, each pass or FAIL, until half the raid is dead
    halion.py <file> --cheats        the cheat keys that fired, none is expected
    halion.py <file> --ahead         heals ahead, spikes and the figures heroic rounds are judged by
    halion.py --ahead --window <window reports or traces>   the same over many pulls, by composition
    halion.py <file> --summary       the banner, clock, cones, falls, adds and deaths

What the generic views miss here:

- **Two dragons share one name and one boss state.** Halion stays in combat, stunned, through phase two,
  so nothing in the state or the pull record marks a phase; `hal.phase` does (2 is his changed
  display, 3 both dragons up).
- **Corporeality is an aura on a creature, which no trace records.** `hal.corpphys` and `hal.corptwi` are
  the steps the bots read, 0 to 10 with 5 balanced, written only in phase three. Each dragon wears 10 minus
  the other's step. A dragon above 5 deals and takes more, and hitting it harder than the other brings
  its step down.
- **`hal.realm` is per bot, and only a living bot in the fight writes it.** A human's realm is read off the
  realm aura instead. `hal.side` is the realm the bots want each player in, `1` physical and `2` twilight.
- **The cutter's beam is no unit and no cast on anyone.** `hal.cutter` is 1 while an orb pulses, from the
  first bot tick that saw it.
- **What weakens a dragon is read off the casts**: Demoralizing Shout and Roar 30 s, Curse of Weakness 120 s and
  Vindication 10 s from each cast, on the dragon it names, else on the one in the caster's realm. The stronger
  Vindication throws the curse off, so that ends there.
- **Damage out is a running total per player.** The clock differences it between snapshots; what went into
  adds comes from the single hits on them, pets and all.
"""
from __future__ import annotations

import bisect
import collections
import math
import pathlib
import statistics
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import ruby_sanctum as rs  # noqa: E402
from raidobs.areas import Area, circle  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.healing import Judge, burst_deaths, judged_row, judged_window, show_judged  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, is_player, notes, roster_guids  # noqa: E402

ENCOUNTER = "halion"
PHASE_KEY = "hal.phase"
REALM_KEY = "hal.realm"
SIDE_KEY = "hal.side"
DUTY_KEY = "hal.duty"
ENTRY_KEY = "hal.entry"
PHYSICAL_STEP_KEY = "hal.corpphys"
TWILIGHT_STEP_KEY = "hal.corptwi"
PHYSICAL_HOLDER_KEY = "hal.tank"
TWILIGHT_HOLDER_KEY = "hal.twitank"
CUTTER_KEY = "hal.cutter"
BEAM_KEY = "hal.beam"
METEOR_KEY = "hal.meteor"
EMBERS_KEY = "hal.embers"
INFERNOS_KEY = "hal.infernos"
GRIP_KEY = "hal.grip"
DISPEL_KEY = "hal.dispel"
EXTERNAL_KEY = "hal.external"
DEFENSIVE = "hal.defensive"
AURA_KEY = "hal.aura"
COVER_KEY = "hal.cover"
FREEDOM_KEY = "hal.freedom"
SHIFT_KEY = "hal.shift"
LUST_KEY = "hal.lust"
LEAD_KEY = "hal.lead"
BURN_KEY = "hal.burn"
HOLD_KEY = "hal.hold"
BURST_KEY = "hal.burst"
BURST_LET_KEY = "hal.burstlet"
BURST_HOLD = "rs halion burst"
WALK_KEY = "hal.walk"
FACE_KEY = "hal.face"
PROBE_KEYS = (PHASE_KEY, REALM_KEY, PHYSICAL_HOLDER_KEY, CUTTER_KEY, DUTY_KEY, WALK_KEY, HOLD_KEY)

PHYSICAL = "physical"
TWILIGHT = "twilight"
PHASES = {"1": "phase 1", "2": "phase 2 (twilight)", "3": "phase 3 (both realms)"}
SIDES = {"1": PHYSICAL, "2": TWILIGHT}
PHYSICAL_TANK = "1"
EMBER_TANK = "2"
CHANGES = {"2": "75%", "3": "50%"}
MARKS = {"1": "the ball", "2": "the tank", "3": "elsewhere"}
COVERS = {"1": "Aura Mastery", "2": "Divine Sacrifice", "4": "Divine Hymn", "5": "Tranquility"}

HALION = 39863
TWILIGHT_HALION = 40142
LIVING_INFERNO = 40681
LIVING_EMBER = 40683
ADDS = (LIVING_INFERNO, LIVING_EMBER)
METEOR_MARKER = 40029

REALM_AURA = 74807
LUSTS = (2825, 32182)
DEATH_GRIP = 49576
SNARES = (75875, 75876)
PALADIN = 2
SHAMAN = 7
DRUID = 11
CUTTER_HITS = (74769, 77844, 77845, 77846)
METEOR_HITS = (74648, 75877, 75878, 75879)
FLAME_HITS = (74712, 75947, 75948, 75949, 74717, 75950, 75951, 75952)
BREATHS = (74525, 74526, 74527, 74528, 74806, 75954, 75955, 75956)
CLEAVE = 74524
TAIL_LASH = 74531
CONES = {CLEAVE: "Cleave", **{spell: "breath" for spell in BREATHS}}
DRAGONS = {HALION: PHYSICAL, TWILIGHT_HALION: TWILIGHT}
DRAGON_PHASES = {PHYSICAL: ("1", "3"), TWILIGHT: ("2", "3")}
EXTERNALS = (33206, 47788, 6940)
AREA_TAUNTS = (1161, 5209)
CONSUMPTION = 74792
DEBUFFS = {
    74562: {"name": "Combustion", "mark": 74567, "blast": 74607, "patch": (74630, 75882, 75883, 75884)},
    CONSUMPTION: {"name": "Consumption", "mark": 74795, "blast": 74799, "patch": (74802, 75874, 75875, 75876)},
}

BERSERK_MS = 480_000
BALANCED = 5
MIRROR = 10
STEP_LAG_MS = 1000
BUCKET_MS = 5000
SETTLED_MS = 30_000
BACK_TO_SPEED = 0.7
METEOR_FALLS_MS = 6500
FLAMES_BURN_MS = 32_000
BLAST_MS = 700
GRIP_CAST_MS = 2500
CHANGE_NEAR_MS = 45_000
GRIP_FLIES_MS = 2000
ROOM = (3156.04, 533.27)
HOME = (3156.0, 533.811)
STRAYED = 6.0
SETTLED_FOR_MS = 10_000
CONE_MS = 60
CONE_ROWS = 6
DEATHS_TOGETHER_MS = 3000
PULL_SETTLES_MS = 15_000
HOME_SHARE = 0.9
LOOSE_MS = 3000
CARRY_MS = 12_500
ENTRY_COVER_MS = 8000
IMPACT_MS = (5500, 6800)
IMPACT_YD = 13.0
LAST_HITS_MS = 4000
HARD_HIT = 5000
TURNS_MS = 20_000
WALKS_BEFORE_MS = 4500
TANK_COOLDOWNS = {
    1: {871: 300, 12975: 180},
    2: {498: 180},
    6: {48707: 45, 48792: 120, 55233: 60},
    11: {22812: 60, 22842: 180, 61336: 180},
}
LUST_LATEST_MS = 20_000
EXTERNAL_CAST_MS = 3000
CUTTER_TAIL_MS = 500
BEAM_DEG_S = 8.22
BEAM_HALF_YD = 2.5
BEAM_YD = 46.0
HEROIC = (2, 3)
SHOUT_TURNS_MS = 3000
OPENING_MS = 9000
OPENING_LOOSE_MS = 600
HEALERS_WITHIN_MS = 6500
CURSE = "Curse of Weakness"
VINDICATION = "Vindication"
WEAKENS = {"Demoralizing Shout": 30_000, "Demoralizing Roar": 30_000, CURSE: 120_000, VINDICATION: 10_000}
PATCH_GAP_MS = 2500
PATCH_SOON_MS = 5000
PATCH_OWN_MS = 3500
PATCH_LONG = 4
INSIDE_AT_MS = 10_000
RAISED_AGAIN_MS = 5000
WALKED = ("stand", "portal", "carry")
TANK_CLASSES = {1: "warrior", 2: "paladin", 6: "death knight", 11: "druid"}
BIG_HIT = 8000
FULL_ENOUGH = 80
CROWD_FORMS_MS = 8000
MELEE_REACH = 24.0
HANDOVER_MS = 25_000
RAID_UP = 20
WAVE_UP = 22
INFERNO_RUNS_MS = 6000
INFERNO_JUDGED_MS = 30_000
HELD_SHARE = 0.8
LAST_WAVE_MS = 470_000
ENTRY_MS = 60_000
ENTRY_LATE_MS = 20_000
STRUCK_MS = 4000
CARRIER_LATE_MS = 8000
OPENING_THREAT = (10_000, 60_000)
BACK_TO_TANK_MS = 20_000
RESTED_MS = 1500
SET_OFF_YD = 0.3
TANK_STOOD_YD = 0.5
BURN_UP = 18
BURN_JUDGED_MS = 30_000
DUSK_SHROUD = (75476, 75483, 75484, 75485, 75486)
SNAP_MANA = 6
SNAP_MOVING = 8
SNAP_DEALT = 11
CROSS_LOOK_MS = 2500
LEFT_SOON_MS = 7000
LEFT_TICKS_MS = 4000
LEFT_JUMP = 45_000
RIGHTEOUS_DEFENSE = 31789
GROUP_HEALS = {"Circle of Healing": 5, "Prayer of Mending": 5, "Chain Heal": SHAMAN, "Wild Growth": DRUID}
SPLIT_SETTLES_MS = 25_000
WAVE_WAKES_MS = 4000
WAVE_COSTS_MS = 40_000
WAVE_COSTLY = 3
WAVE_TAKEN_MS = 14_000
TAKEN_FOR_MS = 2000
OUTLIVED_MS = 2000
TRICKS = 57934
MISDIRECTION = 34477
MISDIRECTION_RUNS = 35079
MISDIRECTED_FROM_MS = 3000
MISDIRECTED_TO_MS = 8000
MISDIRECTED_ENOUGH = 10_000
TANK_PULLS = (48827, 57755, 49909, 49895, 16857)
TANK_PULLS_MS = 3000
CAST_AGAIN_MS = 5000
ARMOR_FROM_MS = 12_000
ARMOR_DEBUFFS = {"Sunder Armor": 30_000, "Devastate": 30_000, "Expose Armor": 24_000, "Acid Spit": 10_000}
MANA_AFTER_MS = 120_000
DRY = 15
GROWN_UP = 21
GROWN_STEP = 8
FAR_STEP = 7
WAVE_LANDS_MS = 8000
WAVE_LOOKED_MS = 3000
WAVE_PROMPT_MS = 4200
WAVE_HIT_MS = 6000
ARRIVES_WITHIN_MS = 21_000
ARRIVES_TO_DIE_MS = 5000
SACRIFICE = 6940
SACRIFICE_MS = 12_500
WAVE_TOGETHER_MS = 5000
WAVE_SETTLES_MS = 6000
EMBER_OLD_MS = 35_000
HEALTH_AT = (20_000, 60_000, 105_000, 240_000)
FIRST_HOLD_MS = 10_000
LATE_PACES = ((360_000, 400_000), (440_000, BERSERK_MS))
LEFT_FROM_MS = 375_000
LEFT_KEY = "hal.left"
LEFT_ALONE_MS = 395_000
PILE_CLEAR_YD = 15.0
INSIDE_DAMAGE = "7"
PACE_LEAST_MS = 15_000
JUDGED_LIGHT = 20185
JUDGED_MS = 20_000


def live(trace: Trace) -> bool:
    return rs.is_pull(trace, ENCOUNTER)


def span_text(spans: dict[str, int]) -> str:
    return ", ".join(f"{name} {ms / 1000:.1f} s" for name, ms in sorted(spans.items(), key=lambda row: -row[1]))


class Realms:
    """Where each player stood: the bots' own probe, the realm aura for a player who writes none."""

    def __init__(self, trace: Trace):
        self.spans = rs.values_by_bot(trace, REALM_KEY)
        self.auras = rs.aura_spans(trace, REALM_AURA)
        self.starts = {guid: [start for _, start, _ in spans] for guid, spans in self.spans.items()}

    def at(self, guid: int, when: int) -> str:
        starts = self.starts.get(guid)
        if starts:
            index = bisect.bisect_right(starts, when) - 1
            return self.spans[guid][index][0] if index >= 0 else "-"
        inside = any(start <= when < stop for start, stop in self.auras.get(guid, []))
        return TWILIGHT if inside else PHYSICAL


def crossings(trace: Trace) -> list[tuple[int, int, str]]:
    return sorted((start, guid, value) for guid, spans in rs.values_by_bot(trace, REALM_KEY).items()
                  for value, start, _ in spans[1:])


def never_on_side(trace: Trace) -> list[tuple[int, str]]:
    realms = rs.values_by_bot(trace, REALM_KEY)
    died = {death.get("g"): death["t"] for death in combat_deaths(trace)}
    rows = []
    for guid, spans in rs.values_by_bot(trace, SIDE_KEY).items():
        value, given, _ = spans[-1]
        wanted = SIDES.get(value)
        if wanted and guid not in died and not any(realm == wanted and stop > given
                                                   for realm, _, stop in realms.get(guid, [])):
            rows.append((guid, wanted))
    return sorted(rows, key=lambda row: trace.name(row[0]))


def step_seconds(trace: Trace, key: str) -> dict[int, int]:
    held: collections.Counter = collections.Counter()
    for value, start, stop in rs.steps(trace, key):
        held[int(value)] += stop - start
    return dict(sorted(held.items()))


def out_of_step_ms(trace: Trace) -> int:
    twilight = rs.steps(trace, TWILIGHT_STEP_KEY)
    total = 0
    for value, start, stop in rs.steps(trace, PHYSICAL_STEP_KEY):
        for other, begin, end in twilight:
            shared = rs.overlap((start, stop), (begin, end))
            if int(value) + int(other) != MIRROR and shared > STEP_LAG_MS:
                total += shared
    return total


def damage_steps(trace: Trace) -> list[tuple[int, int, int]]:
    """`(when, player, damage)` for every rise of a player's running total between two snapshots."""
    last: dict[int, float] = {}
    rows = []
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if len(row) < 12 or not is_player(row[0]):
                continue
            before = last.get(row[0])
            last[row[0]] = row[11]
            if before is not None and row[11] > before:
                rows.append((snap["t"], row[0], row[11] - before))
    return rows


def clock_rows(trace: Trace) -> list[dict]:
    realms = Realms(trace)
    phases = rs.steps(trace, PHASE_KEY)
    done: collections.Counter = collections.Counter()
    into_adds: collections.Counter = collections.Counter()
    for when, guid, amount in damage_steps(trace):
        phase = rs.value_at(phases, when)
        done[phase, realms.at(guid, when)] += amount
    for rec in trace.of("dmg"):
        if trace.entries.get(rec.get("d")) in ADDS:
            into_adds[rs.value_at(phases, rec["t"])] += rec.get("a", 0)
    lasted: collections.Counter = collections.Counter()
    for value, start, stop in phases:
        lasted[value] += stop - start
    rows = []
    for phase, ms in sorted(lasted.items()):
        split = {realm: done[phase, realm] for realm in (PHYSICAL, TWILIGHT)}
        rows.append({"phase": phase, "ms": ms, "total": sum(split.values()), "split": split,
                     "adds": into_adds[phase]})
    return rows


def speed_buckets(trace: Trace, start: int, stop: int) -> list[tuple[int, float]]:
    sums: collections.Counter = collections.Counter()
    for when, _, amount in damage_steps(trace):
        if start <= when < stop:
            sums[(when - start) // BUCKET_MS] += amount
    count = max((stop - start) // BUCKET_MS, 0)
    return [(start + index * BUCKET_MS, sums[index] * 1000 / BUCKET_MS) for index in range(count)]


def change_rows(trace: Trace) -> list[dict]:
    """What each change of phase cost: first blow on the new dragon, the raid in place, back to speed."""
    phases = rs.steps(trace, PHASE_KEY)
    crossed = crossings(trace)
    rows = []
    for index, (value, start, stop) in enumerate(phases):
        if value not in CHANGES or index == 0:
            continue
        buckets = speed_buckets(trace, start, stop)
        settled = [speed for when, speed in buckets if when >= start + SETTLED_MS]
        usual = statistics.median(settled) if settled else 0.0
        back = next((when - start for when, speed in buckets if usual and speed >= BACK_TO_SPEED * usual), None)
        lost = sum(max(usual - speed, 0.0) * BUCKET_MS / 1000 for when, speed in buckets if when < start + SETTLED_MS)
        realm = TWILIGHT if value == "2" else PHYSICAL
        moved = sorted(when for when, _, to in crossed if to == realm and start <= when < stop)
        key = TWILIGHT_HOLDER_KEY if value == "2" else PHYSICAL_HOLDER_KEY
        held = next((begin - start for holder, begin, end in rs.steps(trace, key)
                     if holder != rs.NOBODY and end > start and begin >= start), None)
        rows.append({"phase": value, "start": start, "held": held, "moved": [when - start for when in moved],
                     "back": back, "usual": usual, "lost": lost / usual if usual else 0.0})
    return rows


def boss_health(trace: Trace) -> float | None:
    lowest = None
    bosses = {guid for guid, entry in trace.entries.items() if entry in (HALION, TWILIGHT_HALION)}
    for snap in reversed(trace.of("snap")):
        for row in snap.get("u", []):
            if row[0] in bosses and len(row) > 5 and row[5] > 0:
                lowest = row[5] if lowest is None else min(lowest, row[5])
        if lowest is not None:
            return lowest
    return None


def swings(trace: Trace) -> dict[tuple[str, int], list[float]]:
    """What each tank took in melee swings, by attacker: what landed plus what shields ate."""
    rows: dict[tuple[str, int], list[float]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        guid = rec.get("d")
        if rec.get("sp") or trace.role(guid) != "tank":
            continue
        rows[trace.name(rec.get("s")), guid].append(rec.get("a", 0) + (rec.get("ab") or 0))
    return rows


def dragon_tracks(trace: Trace) -> dict[str, list[tuple[int, list]]]:
    """Each dragon's snapshot rows while he fights in his realm."""
    phases = rs.steps(trace, PHASE_KEY)
    tracks: dict[str, list[tuple[int, list]]] = {PHYSICAL: [], TWILIGHT: []}
    for snap in trace.of("snap"):
        phase = rs.value_at(phases, snap["t"])
        for row in snap.get("u", []):
            realm = DRAGONS.get(trace.entries.get(row[0]))
            if realm and phase in DRAGON_PHASES[realm] and len(row) > rs.SNAP_TARGET:
                tracks[realm].append((snap["t"], row))
    return tracks


def cone_rows(trace: Trace) -> list[dict]:
    """Each Cleave or breath that hit somebody besides a tank, and what its dragon was doing."""
    tracks = dragon_tracks(trace)
    died = {(death.get("g"), death["t"] // CONE_MS) for death in combat_deaths(trace)}
    rows: list[dict] = []
    for rec in trace.of("dmg"):
        name = CONES.get(rec.get("sp"))
        realm = DRAGONS.get(trace.entries.get(rec.get("s")))
        if not name or not realm:
            continue
        last = rows[-1] if rows else None
        if not last or last["realm"] != realm or last["name"] != name or rec["t"] - last["t"] > CONE_MS:
            track = tracks[realm]
            index = bisect.bisect_left([when for when, _ in track], rec["t"]) - 1
            dragon = track[index][1] if index >= 0 else None
            last = {"t": rec["t"], "realm": realm, "name": name, "hit": [], "died": 0,
                    "on": dragon[rs.SNAP_TARGET] if dragon else 0,
                    "off": math.dist(dragon[1:3], HOME) if dragon else None}
            rows.append(last)
        if trace.role(rec["d"]) == "tank":
            continue
        last["hit"].append(rec["d"])
        ticks = rec["t"] // CONE_MS
        last["died"] += any((rec["d"], tick) in died for tick in (ticks, ticks + 1))
    return [row for row in rows if row["hit"]]


def stray_rows(trace: Trace) -> list[dict]:
    """How long each dragon stood off his home, and when he first stayed there for ten seconds."""
    led = rs.steps(trace, LEAD_KEY)
    rows = []
    for realm, track in dragon_tracks(trace).items():
        if not track:
            continue
        offs = [(when, math.dist(row[1:3], HOME)) for when, row in track]
        away = sum(min(after[0] - before[0], rs.SNAP_GAP_MS) for before, after in zip(offs, offs[1:])
                   if before[1] > STRAYED)
        settled = away_since = None
        for when, off in offs:
            if off > STRAYED:
                away_since = None
            elif away_since is None:
                away_since = when
            elif when - away_since >= SETTLED_FOR_MS:
                settled = away_since - offs[0][0]
                break
        rows.append({"realm": realm, "away": away, "of": offs[-1][0] - offs[0][0], "settled": settled,
                     "farthest": max(off for _, off in offs),
                     "led": sum(1 for value, _, _ in led if value in DRAGON_PHASES[realm])})
    return rows


def fall_rows(trace: Trace) -> list[dict]:
    """Each tank who died with a dragon on him: his last hits, the cooldowns he had left, and the dragon's next targets
    until a tank had it again."""
    tracks, cones = dragon_tracks(trace), cone_rows(trace)
    walks = rs.values_by_bot(trace, WALK_KEY)
    rows = []
    for death in combat_deaths(trace):
        guid, when = death.get("g"), death["t"]
        if trace.role(guid) != "tank":
            continue
        for realm, track in tracks.items():
            index = bisect.bisect_right([stamp for stamp, _ in track], when) - 1
            if index < 0 or when - track[index][0] > 2 * rs.SNAP_GAP_MS or track[index][1][rs.SNAP_TARGET] != guid:
                continue
            taken: list[int] = []
            again = None
            for stamp, row in track[index + 1:]:
                target = row[rs.SNAP_TARGET]
                if stamp > when + TURNS_MS:
                    break
                if target and target != guid and trace.role(target) == "tank":
                    again = stamp
                    break
                if target and target != guid and is_player(target) and target not in taken:
                    taken.append(target)
            until = again or when + TURNS_MS
            used = [rec for rec in trace.of("cast") if rec.get("s") == guid and rec["t"] <= when]
            left = [spell for spell, seconds in TANK_COOLDOWNS.get(trace.classes.get(guid), {}).items()
                    if not any(rec.get("sp") == spell and when - rec["t"] < seconds * 1000 for rec in used)]
            rows.append({
                "t": when, "guid": guid, "realm": realm, "left": left, "taken": taken,
                "loose": again - when if again else None,
                "hits": [(rec["t"] - when, rec.get("sp"), rec.get("a", 0)) for rec in trace.of("dmg")
                         if rec["d"] == guid and when - LAST_HITS_MS <= rec["t"] <= when
                         and rec.get("a", 0) >= HARD_HIT],
                "lured": [who for who in taken if any(value == "lure" and start < until and stop > when
                                                      for value, start, stop in walks.get(who, []))],
                "killed": sum(cone["died"] for cone in cones if cone["realm"] == realm and when < cone["t"] <= until
                              and trace.role(cone["on"]) != "tank"),
            })
    return rows


def shout_rows(trace: Trace) -> list[dict]:
    """Each area taunt of a tank, and whether Halion turned on him for it."""
    track = dragon_tracks(trace)[PHYSICAL]
    rows = []
    for rec in trace.of("cast"):
        if rec.get("sp") not in AREA_TAUNTS:
            continue
        before = next((row[rs.SNAP_TARGET] for when, row in reversed(track) if when < rec["t"]), 0)
        rows.append({"t": rec["t"], "by": rec.get("s"), "turned": before != rec.get("s") and any(
            row[rs.SNAP_TARGET] == rec.get("s") for when, row in track if rec["t"] <= when <= rec["t"] + SHOUT_TURNS_MS)})
    return rows


def opening_row(trace: Trace) -> dict:
    """The first seconds: how long Halion was on a player who is no tank, whom his Cleaves hit, who died."""
    track = [(when, row[rs.SNAP_TARGET]) for when, row in dragon_tracks(trace)[PHYSICAL] if when <= OPENING_MS]
    loose = collections.Counter()
    for (start, target), (stop, _) in zip(track, track[1:]):
        if target and is_player(target) and trace.role(target) != "tank":
            loose[target] += stop - start
    return {"loose": loose,
            "hit": sorted({guid for row in cone_rows(trace) if row["t"] <= OPENING_MS for guid in row["hit"]}),
            "died": [death.get("g") for death in combat_deaths(trace) if death["t"] <= OPENING_MS]}


def entry_row(trace: Trace) -> dict | None:
    """The way into the twilight realm at 75%: when the tank was in, and how long after him the others came."""
    phases = rs.steps(trace, PHASE_KEY)
    second = next(((start, stop) for value, start, stop in phases if value == "2"), None)
    ways = [(when, guid) for when, guid, realm in crossings(trace)
            if realm == TWILIGHT and second and second[0] <= when <= second[1]]
    if not ways:
        return None
    first, tank = ways[0]
    after = {role: [when - first for when, guid in ways[1:] if trace.role(guid) in roles]
             for role, roles in (("healers", ("heal",)), ("damage", ("melee", "ranged")))}
    fell = next((death["t"] - first for death in combat_deaths(trace) if death.get("g") == tank and death["t"] >= first), None)
    return {"tank": tank, "t": first, "after": first - second[0], "fell": fell, **after}


def turn_rows(trace: Trace) -> list[dict]:
    """How far the planned facing turned between two volleys, all turns added up, and how much of that it needed."""
    faces = [(start, int(value)) for value, start, _ in rs.steps(trace, FACE_KEY) if value.isdigit()]
    volleys = [(start, stop) for value, start, stop in rs.steps(trace, CUTTER_KEY) if value == "1"]
    rows = []
    for (_, before), (after, _) in zip(volleys, volleys[1:]):
        seen = [face for when, face in faces if when <= before][-1:]
        seen += [face for when, face in faces if before < when <= after - WALKS_BEFORE_MS]
        if seen and after - before > WALKS_BEFORE_MS:
            turns = [(new - old + 180) % 360 - 180 for old, new in zip(seen, seen[1:])]
            rows.append({"t": before, "turned": sum(map(abs, turns)), "net": abs(sum(turns))})
    return rows


def beam_areas(trace: Trace) -> list[Area]:
    """The beams of each volley inside, turned on from the angle the bots read as it began."""
    realms, angles = Realms(trace), rs.steps(trace, BEAM_KEY)
    spacing = 90.0 if trace.header.get("diff") in HEROIC else 180.0

    def swept(start: int, angle: float):
        def covers(point: tuple, when: int) -> bool:
            out = math.dist(point[:2], ROOM)
            beam = angle - BEAM_DEG_S * (when - start) / 1000
            off = (math.degrees(math.atan2(point[1] - ROOM[1], point[0] - ROOM[0])) - beam) % spacing
            return out <= BEAM_YD and out * math.sin(math.radians(min(off, spacing - off))) <= BEAM_HALF_YD
        return covers

    areas = []
    for row in cutter_rows(trace):
        angle = rs.value_at(angles, row["start"])
        if str(angle).isdigit():
            areas.append(Area("Twilight Cutter", row["start"], row["stop"], swept(row["start"], float(angle)),
                              hits=lambda guid, when: realms.at(guid, when) == TWILIGHT))
    return areas


def walk_areas(trace: Trace) -> list[Area]:
    """Where each meteor lands and each beam turns, which the shared grounds do not know."""
    marks: dict[int, tuple[int, tuple[float, float]]] = {}
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if trace.entries.get(row[0]) == METEOR_MARKER:
                marks.setdefault(row[0], (snap["t"], (row[1], row[2])))
    return [circle("Meteor Strike", when + IMPACT_MS[0], when + IMPACT_MS[1], spot, IMPACT_YD)
            for when, spot in marks.values()] + beam_areas(trace)


def external_rows(trace: Trace) -> list[dict]:
    casts = [(rec["t"], rec.get("s")) for rec in trace.of("cast") if rec.get("sp") in EXTERNALS]
    return [{"t": rec["t"], "by": rec.get("g"), "on": rec.get("txt"),
             "cast": any(guid == rec.get("g") and rec["t"] <= when <= rec["t"] + EXTERNAL_CAST_MS
                         for when, guid in casts)}
            for rec in assignments(trace, EXTERNAL_KEY)]


def add_lives(trace: Trace) -> dict[int, dict]:
    adds = {guid for guid, entry in trace.entries.items() if entry in ADDS}
    lives: dict[int, dict] = {}
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if row[0] not in adds or len(row) < 8 or row[5] <= 0:
                continue
            life = lives.setdefault(row[0], {"entry": trace.entries[row[0]], "first": snap["t"], "on": {},
                                             "last": snap["t"]})
            life["on"][row[7]] = life["on"].get(row[7], 0) + snap["t"] - life["last"]
            life["last"] = snap["t"]
            life["hp"] = row[5]
    return lives


def inferno_gap(trace: Trace, ember: int, when: int) -> float | None:
    rows = rs.alive_at(trace, when)
    gaps = [rs.gap(rows, ember, guid) for guid in rows if trace.entries.get(guid) == LIVING_INFERNO]
    return min(gaps) if gaps and ember in rows else None


def ember_tank_after(trace: Trace, ember: int, since: int) -> int | None:
    duties = rs.values_by_bot(trace, DUTY_KEY)
    for snap in trace.of("snap"):
        if snap["t"] < since:
            continue
        row = next((row for row in snap.get("u", []) if row[0] == ember), None)
        if row is None or row[rs.SNAP_HEALTH] <= 0:
            return None
        if rs.value_at(duties.get(row[rs.SNAP_TARGET], []), snap["t"]) == EMBER_TANK:
            return snap["t"] - since
    return None


def grip_rows(trace: Trace) -> list[dict]:
    """Each stray Ember given to a death knight: cast or not, its way from the Inferno, the tank's take-over."""
    casts = [(rec["t"], rec.get("s")) for rec in trace.of("cast") if rec.get("sp") == DEATH_GRIP]
    rows = []
    for rec in assignments(trace, GRIP_KEY):
        when, knight, ember = rec["t"], rec.get("g"), int(rec["txt"])
        cast = next((at for at, guid in casts if guid == knight and when <= at <= when + GRIP_CAST_MS), None)
        row = {"t": when, "by": knight, "cast": cast, "from": None, "to": None, "tank": None}
        if cast is not None:
            row["from"] = inferno_gap(trace, ember, cast)
            row["to"] = inferno_gap(trace, ember, cast + GRIP_FLIES_MS)
            row["tank"] = ember_tank_after(trace, ember, cast)
        rows.append(row)
    return rows


def meteor_marks(trace: Trace) -> list[tuple[str, int, int]]:
    return [(value, start, stop) for value, start, stop in rs.steps(trace, METEOR_KEY) if value in MARKS]


def meteor_rows(trace: Trace) -> list[dict]:
    hits = [rec for rec in trace.of("dmg") if rec.get("sp") in METEOR_HITS]
    flames = [rec for rec in trace.of("dmg") if rec.get("sp") in FLAME_HITS]
    embers, infernos = rs.steps(trace, EMBERS_KEY), rs.steps(trace, INFERNOS_KEY)
    marks = meteor_marks(trace)
    rows = []
    for index, (value, start, _) in enumerate(marks):
        until = marks[index + 1][1] if index + 1 < len(marks) else start + METEOR_FALLS_MS + FLAMES_BURN_MS
        until = min(until, start + METEOR_FALLS_MS + FLAMES_BURN_MS)
        rows.append({
            "t": start, "on": MARKS[value],
            "hit": sorted({rec["d"] for rec in hits if start < rec["t"] <= start + METEOR_FALLS_MS + 1500},
                          key=trace.name),
            "burned": collections.Counter(rec["d"] for rec in flames if start < rec["t"] <= until),
            "embers": rs.value_at(embers, start), "infernos": rs.value_at(infernos, start),
        })
    return rows


def positions(trace: Trace) -> dict[int, tuple[list[int], list[tuple[float, float]]]]:
    tracks: dict[int, tuple[list[int], list[tuple[float, float]]]] = {}
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if len(row) > 3 and is_player(row[0]):
                times, spots = tracks.setdefault(row[0], ([], []))
                times.append(snap["t"])
                spots.append((row[1], row[2]))
    return tracks


def spot_at(tracks, guid: int, when: int) -> tuple[float, float] | None:
    times, spots = tracks.get(guid, ([], []))
    index = bisect.bisect_right(times, when) - 1
    return spots[index] if index >= 0 else None


def carrier_rows(trace: Trace) -> list[dict]:
    tracks = positions(trace)
    dealt = notes(trace, DISPEL_KEY)
    rows = []
    for spell, facts in DEBUFFS.items():
        stacks: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
        for rec in trace.of("aura"):
            if rec.get("sp") == facts["mark"] and not rec.get("r"):
                stacks[rec.get("d")].append((rec["t"], rec.get("st") or 1))
        blasts = [rec for rec in trace.of("dmg") if rec.get("sp") == facts["blast"]]
        for guid, spans in rs.aura_spans(trace, spell).items():
            for start, stop in spans:
                spot = spot_at(tracks, guid, stop)
                named = [rec for rec in dealt if start <= rec["t"] <= stop and str(rec.get("txt")) == str(guid)]
                rows.append({
                    "t": start, "guid": guid, "name": facts["name"], "held": stop - start,
                    "stacks": max((count for when, count in stacks[guid] if start <= when <= stop), default=1),
                    "out": math.dist(spot, ROOM) if spot else None,
                    "by": named[-1].get("g") if named else None,
                    "caught": sorted({rec["d"] for rec in blasts if 0 <= rec["t"] - stop <= BLAST_MS
                                      and rec.get("d") != guid}, key=trace.name),
                    "died": any(death.get("g") == guid and start <= death["t"] <= stop + 100
                                for death in combat_deaths(trace)),
                })
    return sorted(rows, key=lambda row: row["t"])


def snare_rows(trace: Trace) -> list[dict]:
    """How long each player was slowed by a Consumption patch, and what a druid did about it."""
    slowed: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for spell in SNARES:
        for guid, spans in rs.aura_spans(trace, spell).items():
            slowed[guid].extend(spans)
    planned = rs.values_by_bot(trace, SHIFT_KEY)
    rows = []
    for guid, spans in slowed.items():
        why: collections.Counter = collections.Counter()
        for value, start, stop in planned.get(guid, []):
            if value not in ("free", "shift"):
                why[value] += sum(rs.overlap((start, stop), span) for span in spans)
        rows.append({"guid": guid, "druid": trace.classes.get(guid) == DRUID, "times": len(spans),
                     "ms": sum(stop - start for start, stop in spans),
                     "longest": max(stop - start for start, stop in spans),
                     "shifts": sum(value == "shift" for value, _, _ in planned.get(guid, [])),
                     "why": +why})
    return sorted(rows, key=lambda row: -row["ms"])


def patch_ticks(trace: Trace) -> dict[str, collections.Counter]:
    ticks = {}
    for facts in DEBUFFS.values():
        ticks[facts["name"]] = collections.Counter(rec["d"] for rec in trace.of("dmg") if rec.get("sp") in facts["patch"])
    return ticks


def cutter_rows(trace: Trace) -> list[dict]:
    hits = [rec for rec in trace.of("dmg") if rec.get("sp") in CUTTER_HITS]
    walks = rs.values_by_bot(trace, WALK_KEY)
    rows = []
    for value, start, stop in rs.steps(trace, CUTTER_KEY):
        if value != "1":
            continue
        caught = [rec for rec in hits if start - STEP_LAG_MS <= rec["t"] <= stop + CUTTER_TAIL_MS]
        doing = {}
        for rec in caught:
            doing.setdefault(rec["d"], rs.value_at(walks.get(rec["d"], []), rec["t"]))
        rows.append({"start": start, "stop": stop, "hit": collections.Counter(rec["d"] for rec in caught),
                     "doing": doing})
    return rows


def state_share(trace: Trace, key: str) -> dict[str, collections.Counter]:
    phases = rs.steps(trace, PHASE_KEY)
    share: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
    for spans in rs.values_by_bot(trace, key).values():
        for value, start, stop in spans:
            for phase, begin, end in phases:
                share[phase][value] += rs.overlap((start, stop), (begin, end))
    return share


def burst_rows(trace: Trace) -> list[dict]:
    """How long each damage dealer kept his cooldowns around a change, which ones asked, which were let go."""
    held = rs.values_by_bot(trace, BURST_KEY)
    rows = []
    for index, (value, start, _) in enumerate(rs.steps(trace, PHASE_KEY)):
        if value not in CHANGES or index == 0:
            continue
        near = (start - CHANGE_NEAR_MS, start + CHANGE_NEAR_MS)
        kept: dict[str, dict[int, int]] = {"before": {}, "crossing": {}}
        for guid, spans in held.items():
            for why, begin, end in spans:
                ms = rs.overlap((begin, end), near)
                if why in kept and ms:
                    kept[why][guid] = kept[why].get(guid, 0) + ms
        let: dict[tuple, dict] = {}
        for rec in notes(trace, BURST_LET_KEY):
            if rec.get("txt") and near[0] <= rec["t"] <= start:
                let.setdefault((rec.get("g"), rec["txt"]), rec)
        rows.append({"phase": value, "start": start, **kept,
                     "asked": collections.Counter(rec.get("a") for rec in trace.of("veto")
                                                  if rec.get("m") == BURST_HOLD and near[0] <= rec["t"] <= near[1]),
                     "let": list(let.values())})
    return rows


def people(trace: Trace, guids) -> str:
    return ", ".join(trace.name(guid) for guid in guids) or "nobody"


def counted(trace: Trace, counts: collections.Counter) -> str:
    return ", ".join(f"{trace.name(guid)} x{count}" for guid, count in counts.most_common()) or "nobody"


def show_banner(trace: Trace) -> None:
    rs.show_banner(trace, ENCOUNTER, "Halion", PROBE_KEYS)


def show_clock(trace: Trace) -> None:
    if not live(trace):
        return
    rows = clock_rows(trace)
    if not rows:
        print(f"clock: no {PHASE_KEY} note")
        return
    end = rs.pull_end(trace)
    left = boss_health(trace)
    print(f"clock: {clock(end)} of {clock(BERSERK_MS)}" + (f", {left:.0f}% left on the dragon" if left else ""))
    for row in rows:
        seconds = max(row["ms"] / 1000, 0.1)
        line = f"  {PHASES.get(row['phase'], row['phase'])}: {clock(row['ms'])}, {row['total'] / seconds:,.0f} a second"
        if row["phase"] == "3":
            line += " (" + ", ".join(f"{realm} {amount / seconds:,.0f}" for realm, amount in row["split"].items()) + ")"
        if row["adds"]:
            line += f", {row['adds'] / seconds:,.0f} of it into adds"
        print(line)
    for row in change_rows(trace):
        name = CHANGES[row["phase"]]
        held = f"{row['held'] / 1000:.1f} s" if row["held"] is not None else "never"
        moved = row["moved"]
        through = f"{len(moved)} crossed in {moved[0] / 1000:.1f}-{moved[-1] / 1000:.1f} s" if moved else "nobody crossed"
        back = f"back to speed after {row['back'] / 1000:.0f} s" if row["back"] is not None else "never back to speed"
        print(f"  change at {name}: dragon held after {held}, {through}, {back}, "
              f"about {row['lost']:.0f} s of damage lost")


def show_phases(trace: Trace) -> None:
    if live(trace):
        rs.show_phases(trace, PHASE_KEY, PHASES)


def show_tanks(trace: Trace) -> None:
    if not live(trace):
        return
    rs.show_holders(trace, PHYSICAL_HOLDER_KEY, "held Halion")
    rs.show_holders(trace, TWILIGHT_HOLDER_KEY, "held Twilight Halion")
    rows = swings(trace)
    print("tank swings: " + ("none recorded" if not rows else "what landed plus what shields took"))
    for (attacker, guid), sizes in sorted(rows.items(), key=lambda row: -sum(row[1])):
        sizes.sort()
        print(f"  {attacker} on {trace.name(guid)}: {len(sizes)} swings, middle {statistics.median(sizes):,.0f}, "
              f"one in ten over {sizes[int(len(sizes) * 0.9)]:,.0f}, hardest {sizes[-1]:,.0f}")
    breaths = [rec for rec in trace.of("dmg") if rec.get("sp") in BREATHS]
    burned = collections.Counter(rec["d"] for rec in breaths if trace.role(rec["d"]) != "tank")
    if burned:
        print(f"  breath on others: {counted(trace, burned)}")
    lowest: dict[int, tuple[float, int]] = {}
    for rec in trace.of("dmg"):
        if trace.role(rec.get("d")) == "tank" and rec.get("hp") is not None:
            lowest[rec["d"]] = min(lowest.get(rec["d"], (101.0, 0)), (rec["hp"], rec["t"]))
    for guid, (health, when) in sorted(lowest.items(), key=lambda row: row[1]):
        used = collections.Counter(value for value, _, _ in rs.values_by_bot(trace, DEFENSIVE).get(guid, [])
                                   if value not in ("idle", "none", "covered"))
        cooldowns = ", ".join(f"{name} x{count}" for name, count in used.most_common()) or "none"
        print(f"  {trace.name(guid)}: lowest {health:.0f}% at {clock(when)}, own cooldowns {cooldowns}")


def show_cones(trace: Trace) -> None:
    if not live(trace):
        return
    rows = cone_rows(trace)
    print(f"cones on others: {len(rows)}, {sum(row['died'] for row in rows)} deaths")
    for realm in (PHYSICAL, TWILIGHT):
        for name in ("Cleave", "breath"):
            for held in (True, False):
                mine = [row for row in rows if (row["realm"], row["name"]) == (realm, name)
                        and (trace.role(row["on"]) == "tank") == held]
                if mine:
                    print(f"  {realm} {name}, {'on a tank' if held else 'no tank on him'}: {len(mine)}, "
                          f"{sum(len(row['hit']) for row in mine)} hits, {sum(row['died'] for row in mine)} deaths")
    for row in sorted(sorted(rows, key=lambda row: -row["died"])[:CONE_ROWS], key=lambda row: row["t"]):
        if row["died"]:
            off = f", dragon {row['off']:.0f} yd off home" if row["off"] is not None else ""
            holder = rs.who(trace, row["on"]) if row["on"] else "nobody"
            print(f"  {clock(row['t'])}  {row['realm']} {row['name']} hit {len(row['hit'])}, killed {row['died']}, "
                  f"he was on {holder}{off}")
    for row in stray_rows(trace):
        settled = f"first settled after {row['settled'] / 1000:.0f} s" if row["settled"] is not None else "never settled"
        print(f"  {row['realm']} dragon: over {STRAYED:.0f} yd off home {row['away'] / 1000:.0f} of "
              f"{row['of'] / 1000:.0f} s, farthest {row['farthest']:.0f} yd, {settled}, led home {row['led']}x")


def show_opening(trace: Trace) -> None:
    if not live(trace):
        return
    row = opening_row(trace)
    loose = ", ".join(f"{rs.who(trace, guid)} {ms / 1000:.1f} s" for guid, ms in row["loose"].most_common()) or "nobody"
    print(f"opening, until {clock(OPENING_MS)}: Halion on someone who is no tank: {loose}")
    print(f"  his cones hit {people(trace, row['hit']) if row['hit'] else 'nobody else'}, "
          f"dead: {people(trace, row['died']) if row['died'] else 'nobody'}")
    for shout in shout_rows(trace):
        print(f"  {clock(shout['t'])}  area taunt by {rs.who(trace, shout['by'])}, "
              f"Halion {'turned on him' if shout['turned'] else 'stayed'}")
    entry = entry_row(trace)
    if entry:
        came = ", ".join(f"{role} {statistics.median(entry[role]) / 1000:.1f} s" for role in ("healers", "damage") if entry[role])
        fell = f", he fell {entry['fell'] / 1000:.1f} s after it" if entry["fell"] is not None else ""
        print(f"  {clock(entry['t'])}  {rs.who(trace, entry['tank'])} first inside, {entry['after'] / 1000:.1f} s after 75%, "
              f"then in the middle {came or 'nobody'}{fell}")


def show_falls(trace: Trace) -> None:
    if not live(trace):
        return
    rows = fall_rows(trace)
    print(f"tanks who fell with a dragon on them: {len(rows)}")
    for row in rows:
        hits = ", ".join(f"{trace.spell(spell) if spell else 'swing'} {amount:,} at {when / 1000:.1f} s"
                         for when, spell, amount in row["hits"])
        left = ", ".join(trace.spell(spell) for spell in row["left"]) or "none"
        print(f"  {clock(row['t'])}  {rs.who(trace, row['guid'])}, {row['realm']}: {hits or 'no hard hit'}; "
              f"own cooldowns left: {left}")
        back = f"a tank had it after {row['loose'] / 1000:.1f} s" if row["loose"] is not None else "no tank took it"
        print(f"      then on {people(trace, row['taken']) if row['taken'] else 'nobody'}, "
              f"{len(row['lured'])} ran to the tank's place, cones killed {row['killed']}, {back}")


def show_meteors(trace: Trace) -> None:
    if not live(trace):
        return
    rows = meteor_rows(trace)
    print(f"meteors: {len(rows)}")
    for row in rows:
        print(f"  {clock(row['t'])}  on {row['on']}, hit {people(trace, row['hit'])}, "
              f"flames {counted(trace, row['burned'])}")


def show_grips(trace: Trace) -> None:
    rows = grip_rows(trace)
    print(f"  Death Grips on stray Embers: {len(rows) or 'none'}")
    for row in rows:
        line = f"    {clock(row['t'])}  {rs.who(trace, row['by'])}: "
        if row["cast"] is None:
            print(line + "never cast")
            continue
        if row["from"] is not None:
            line += f"from {row['from']:.0f} yd off the Inferno"
            line += f" to {row['to']:.0f} yd, " if row["to"] is not None else ", "
        print(line + (f"the Ember tank had it after {row['tank'] / 1000:.1f} s" if row["tank"] is not None
                      else "the Ember tank never had it"))


def show_adds(trace: Trace) -> None:
    if not live(trace):
        return
    lives = add_lives(trace)
    marks = meteor_rows(trace)
    if not lives and all(row["embers"] in ("0", "-") and row["infernos"] in ("0", "-") for row in marks):
        print("adds: none seen, only 25-man heroic has them")
        return
    print(f"adds: {sum(life['entry'] == LIVING_INFERNO for life in lives.values())} Inferno(s), "
          f"{sum(life['entry'] == LIVING_EMBER for life in lives.values())} Ember(s) seen")
    health = sorted(trace.maxhp[guid] for guid, life in lives.items()
                    if life["entry"] == LIVING_EMBER and guid in trace.maxhp)
    if health:
        print(f"  Ember health {health[0]:,} to {health[-1]:,}")
    for row in marks:
        left = f"{row['embers']} Ember(s) and {row['infernos']} Inferno(s)"
        print(f"  {clock(row['t'])}  next meteor marked with {left} still alive")
    for index, row in enumerate(marks):
        until = marks[index + 1]["t"] if index + 1 < len(marks) else rs.pull_end(trace)
        wave = [life for life in lives.values() if row["t"] < life["first"] <= until]
        for entry, name in ((LIVING_INFERNO, "Inferno"), (LIVING_EMBER, "Embers")):
            mine = [life for life in wave if life["entry"] == entry]
            if not mine:
                continue
            born = min(life["first"] for life in mine)
            gone = max(life["last"] for life in mine)
            line = f"  wave of {clock(row['t'])}: {len(mine)} {name}, the last seen {(gone - born) / 1000:.0f} s after the first"
            if entry == LIVING_INFERNO:
                on = collections.Counter()
                for life in mine:
                    on.update(life["on"])
                held = {trace.name(guid): ms for guid, ms in on.items() if guid}
                line += f", on {span_text(held)}" if held else ""
            print(line)
    show_grips(trace)


def show_snares(trace: Trace) -> None:
    rows = snare_rows(trace)
    for row in (row for row in rows if row["druid"]):
        waited = f", waited: {span_text(row['why'])}" if row["why"] else ""
        print(f"  {rs.who(trace, row['guid'])}, druid, slowed {row['times']}x for {row['ms'] / 1000:.1f} s, "
              f"longest {row['longest'] / 1000:.1f} s, shifted {row['shifts']}x{waited}")
    others = [row for row in rows if not row["druid"]]
    if others:
        times = sum(row["times"] for row in others)
        print(f"  everybody else slowed {times}x, {sum(row['ms'] for row in others) / times / 1000:.1f} s each")


def show_carriers(trace: Trace) -> None:
    if not live(trace):
        return
    rows = carrier_rows(trace)
    print(f"carriers: {len(rows)}")
    for row in rows:
        out = f"{row['out']:.0f} yd out" if row["out"] is not None else "no position"
        end = "died with it" if row["died"] else f"clean after {row['held'] / 1000:.1f} s at {row['stacks']} stack(s), {out}"
        by = f", dispel given to {trace.name(row['by'])}" if row["by"] else ", no dispeller named"
        near = f", blast caught {people(trace, row['caught'])}" if row["caught"] else ""
        print(f"  {clock(row['t'])}  {row['name']} on {rs.who(trace, row['guid'])}: {end}{by}{near}")
    for name, ticks in patch_ticks(trace).items():
        if ticks:
            print(f"  stood in a {name} patch: {counted(trace, ticks)}")
    show_snares(trace)


def show_realms(trace: Trace) -> None:
    if not live(trace):
        return
    phases = rs.steps(trace, PHASE_KEY)
    rows = crossings(trace)
    print(f"realm crossings: {len(rows)}")
    for value, start, _ in rs.steps(trace, ENTRY_KEY):
        if value in ("1", "2"):
            print(f"  {clock(start)}  portal open for {'the twilight tank' if value == '1' else 'the raid'}")
    for when, guid, realm in rows:
        phase = rs.value_at(phases, when)
        print(f"  {clock(when)}  {rs.who(trace, guid)} to {realm}, {PHASES.get(phase, phase)}")
    sides = collections.Counter(SIDES.get(spans[-1][0], spans[-1][0])
                                for spans in rs.values_by_bot(trace, SIDE_KEY).values())
    if sides:
        print("last split: " + ", ".join(f"{side} {count}" for side, count in sorted(sides.items())))
        for guid, wanted in never_on_side(trace):
            print(f"  {rs.who(trace, guid)} never stood in the {wanted} realm")


def show_corporeality(trace: Trace) -> None:
    if not live(trace):
        return
    steps = rs.steps(trace, PHYSICAL_STEP_KEY)
    if not steps:
        print(f"corporeality: no {PHYSICAL_STEP_KEY} note, so no phase three")
        return
    for key, label in ((PHYSICAL_STEP_KEY, PHYSICAL), (TWILIGHT_STEP_KEY, TWILIGHT)):
        print(f"{label} step: " + ", ".join(f"{value} for {ms / 1000:.1f} s"
                                            for value, ms in step_seconds(trace, key).items()))
    print("  physical: " + ", ".join(f"{clock(start)} {value}" for value, start, _ in steps))
    worst = max((int(value) for value, _, _ in steps), key=lambda value: abs(value - BALANCED))
    print(f"  furthest from {BALANCED}: {worst}")
    off = out_of_step_ms(trace)
    if off:
        print(f"  the two steps did not mirror each other for {off / 1000:.1f} s")


def show_cutter(trace: Trace) -> None:
    if not live(trace):
        return
    rows = cutter_rows(trace)
    print(f"cutters: {len(rows)}")
    for row in rows:
        hit = ", ".join(f"{trace.name(guid)} x{count} ({row['doing'].get(guid, '-')})"
                        for guid, count in row["hit"].most_common()) or "nobody"
        print(f"  {clock(row['start'])}  for {(row['stop'] - row['start']) / 1000:.1f} s, hit {hit}")
    turns = turn_rows(trace)
    if turns:
        print(f"  between volleys the plan turned {statistics.median(row['turned'] for row in turns):.0f} deg in the middle, "
              f"{statistics.median(row['turned'] - row['net'] for row in turns):.0f} of it for nothing")


def assignments(trace: Trace, key: str) -> list[dict]:
    """The jobs handed out under a key, without the `0` rows that end them or a held job written again."""
    held: dict[int, str] = {}
    rows = []
    for rec in notes(trace, key):
        value = str(rec.get("txt"))
        if value != rs.NOBODY and held.get(rec.get("g")) != value:
            rows.append(rec)
        held[rec.get("g")] = value
    return rows


def show_covers(trace: Trace) -> None:
    if not live(trace):
        return
    casts = [(rec["t"], rec.get("s")) for rec in trace.of("cast") if rec.get("sp") in LUSTS]
    print("heroism: " + (", ".join(f"{clock(when)} by {trace.name(guid)}" for when, guid in casts) or "never cast"))
    for rec in assignments(trace, LUST_KEY):
        side = SIDES.get(str(rec.get("txt")), rec.get("txt"))
        print(f"  {clock(rec['t'])}  {trace.name(rec.get('g'))} told to cast it in the {side} realm")
    cast = [(rec["t"], rec.get("s"), trace.spell(rec.get("sp"))) for rec in trace.of("cast")]
    dealt = assignments(trace, COVER_KEY)
    print(f"raid covers: {len(dealt)}")
    for rec in dealt:
        name = COVERS.get(str(rec.get("txt")), rec.get("txt"))
        went = next((when for when, guid, spell in cast
                     if guid == rec.get("g") and when >= rec["t"] and spell.startswith(str(name))), None)
        landed = f"cast {(went - rec['t']) / 1000:.1f} s later" if went is not None else "never cast"
        print(f"  {clock(rec['t'])}  {name} for {trace.name(rec.get('g'))}, {landed}")
    for key, label in ((EXTERNAL_KEY, "externals on tanks"), (FREEDOM_KEY, "Hand of Freedom")):
        rows = assignments(trace, key)
        given = collections.Counter(trace.name(int(rec["txt"])) if str(rec.get("txt", "")).isdigit() else rec.get("txt")
                                    for rec in rows)
        print(f"{label}: {len(rows)}" + (", " + ", ".join(f"{name} x{count}" for name, count in given.most_common())
                                         if rows else ""))
    idle = [row for row in external_rows(trace) if not row["cast"]]
    if idle:
        print(f"  told and not cast within {EXTERNAL_CAST_MS // 1000} s: "
              + ", ".join(f"{clock(row['t'])} {rs.who(trace, row['by'])}" for row in idle))
    holders = {trace.name(guid) for guid in rs.values_by_bot(trace, AURA_KEY)}
    print("resistance auras: " + (", ".join(sorted(holders)) or "nobody"))


def show_bursts(trace: Trace) -> None:
    for row in burst_rows(trace):
        parts = []
        for why, label in (("before", "before it"), ("crossing", "on the way over")):
            spans = sorted(row[why].values())
            if spans:
                parts.append(f"{len(spans)} held {statistics.median(spans) / 1000:.1f} s {label} "
                             f"(longest {spans[-1] / 1000:.1f} s)")
        print(f"cooldowns at {CHANGES[row['phase']]}: " + (", ".join(parts) or "nobody held any"))
        if row["asked"]:
            print("  waited: " + ", ".join(f"{name} x{count}" for name, count in row["asked"].most_common()))
        for rec in row["let"]:
            print(f"  {clock(rec['t'])}  {rs.who(trace, rec.get('g'))} was let go with {rec.get('txt')}, "
                  "waiting would have cost a use")


def show_holds(trace: Trace) -> None:
    if not live(trace):
        return
    burn = next((start for value, start, _ in rs.steps(trace, BURN_KEY) if value == "1"), None)
    print("everything on the dragon from " + clock(burn) if burn is not None else "everything on the dragon: never")
    for key, label, quiet in ((HOLD_KEY, "held back", "none"), (WALK_KEY, "on the move", "none")):
        share = state_share(trace, key)
        if not share:
            print(f"{label}: no {key} note")
            continue
        for phase, spans in sorted(share.items()):
            whole = sum(spans.values())
            busy = [(value, ms) for value, ms in spans.most_common() if value != quiet and ms]
            text = ", ".join(f"{value} {100 * ms / whole:.1f}%" for value, ms in busy) or "never"
            print(f"{label} in {PHASES.get(phase, phase)}: {text}")
    show_bursts(trace)


def death_groups(rows: list[dict]) -> list[list[dict]]:
    groups: list[list[dict]] = []
    for row in rows:
        last = groups[-1][-1] if groups else None
        same = last and (last["blow"], last["phase"]) == (row["blow"], row["phase"])
        if same and row["t"] - last["t"] <= DEATHS_TOGETHER_MS:
            groups[-1].append(row)
        else:
            groups.append([row])
    return groups


def show_deaths(trace: Trace) -> None:
    if not live(trace):
        return
    rows = rs.death_rows(trace, PHASE_KEY, PHASES)
    if not rows:
        print("deaths: none")
        return
    print(f"deaths: {len(rows)}, by blow: " + ", ".join(
        f"{blow} x{count}" for blow, count in collections.Counter(row["blow"] for row in rows).most_common()))
    for group in death_groups(rows):
        first = group[0]
        print(f"  {clock(first['t'])}  {first['phase']}, {first['blow']}: "
              + people(trace, [row["guid"] for row in group]))
    realms = Realms(trace)
    last = collections.Counter(realms.at(death.get("g"), death["t"]) for death in combat_deaths(trace))
    if last:
        print("  last realm noted: " + ", ".join(f"{realm} {count}" for realm, count in last.most_common()))


def standing_until(trace: Trace) -> int:
    """When half the raid lay dead: past that a check would only grade the wipe."""
    deaths = sorted(death["t"] for death in combat_deaths(trace))
    half = max(len(roster_guids(trace)) // 2, 1)
    return deaths[half - 1] if len(deaths) >= half else rs.pull_end(trace)


def guide_home(realm: str):
    def measure(trace: Trace):
        until = standing_until(trace)
        rows = [(when, math.dist(row[1:3], HOME)) for when, row in dragon_tracks(trace)[realm]
                if PULL_SETTLES_MS <= when <= until]
        if len(rows) < 2:
            return None, "no such phase"
        share = sum(off <= STRAYED for _, off in rows) / len(rows)
        return share >= HOME_SHARE, f"{share:.0%} within {STRAYED:.0f} yd, farthest {max(off for _, off in rows):.0f}"
    return measure


def guide_cones(trace: Trace):
    until = standing_until(trace)
    rows = [row for row in cone_rows(trace) if row["t"] <= until and trace.role(row["on"]) == "tank"]
    return not rows, f"{len(rows)} hit others, {sum(row['died'] for row in rows)} deaths"


def guide_loose(trace: Trace):
    until = standing_until(trace)
    loose = [(min(stop, until) - start, start) for key in (PHYSICAL_HOLDER_KEY, TWILIGHT_HOLDER_KEY)
             for value, start, stop in rs.steps(trace, key)
             if value != rs.NOBODY and is_player(int(value)) and trace.role(int(value)) != "tank" and start < until]
    if not loose:
        return True, "never"
    longest, start = max(loose)
    return longest <= LOOSE_MS, f"{sum(ms for ms, _ in loose) / 1000:.1f} s, longest {longest / 1000:.1f} at {clock(start)}"


def guide_beams(trace: Trace):
    rows = [row for row in cutter_rows(trace) if row["start"] <= standing_until(trace)]
    if not rows:
        return None, "no volley"
    hit = {guid for row in rows for guid in row["hit"]}
    return not hit, f"{len(rows)} volleys, hit {people(trace, sorted(hit))}"


def guide_meteors(trace: Trace):
    rows = [row for row in meteor_rows(trace) if row["t"] <= standing_until(trace)]
    if not rows:
        return None, "no meteor"
    return not any(row["hit"] for row in rows), f"{len(rows)} meteors, {sum(len(row['hit']) for row in rows)} hit"


def guide_carriers(trace: Trace):
    rows = [row for row in carrier_rows(trace) if row["t"] <= standing_until(trace)]
    if not rows:
        return None, "no carrier"
    late = sum(row["held"] > CARRY_MS for row in rows)
    caught = sum(len(row["caught"]) for row in rows)
    return not late and not caught, f"{len(rows)} carriers, {late} late, blasts caught {caught}"


def guide_entry(trace: Trace):
    entries = [(when, guid) for when, guid, realm in crossings(trace) if realm == TWILIGHT]
    if not entries:
        return None, "nobody went in"
    when, tank = entries[0]
    covered = any(rec.get("sp") in EXTERNALS and rec.get("tgt") == tank and abs(rec["t"] - when) <= ENTRY_COVER_MS
                  and rec["t"] <= when + STEP_LAG_MS for rec in trace.of("cast"))
    return covered, f"{rs.who(trace, tank)} at {clock(when)}, {'with' if covered else 'without'} an external"


def guide_heroism(trace: Trace):
    casts = [rec["t"] for rec in trace.of("cast") if rec.get("sp") in LUSTS]
    if casts:
        return min(casts) <= LUST_LATEST_MS, f"cast at {clock(min(casts))}"
    if rs.pull_end(trace) < LUST_LATEST_MS or not any(trace.classes.get(guid) == SHAMAN for guid in roster_guids(trace)):
        return None, "no shaman, or too short a pull"
    return False, "never cast"


def guide_adds(trace: Trace):
    marks = [row for row in meteor_rows(trace) if row["t"] <= standing_until(trace)]
    if not add_lives(trace) or not marks:
        return None, "no adds"
    left = rs.steps(trace, LEFT_KEY)

    def count(value: str) -> int:
        return int(value) if value.isdigit() else 0

    late = sum(count(row["infernos"]) > 0 or count(row["embers"]) > count(rs.value_at(left, row["t"])) for row in marks)
    return not late, f"{late} of {len(marks)} meteors came on a living wave"


def guide_opening(trace: Trace):
    row = opening_row(trace)
    worst = max(row["loose"].values(), default=0)
    others = len(row["hit"])
    return worst <= OPENING_LOOSE_MS and not others, f"{worst / 1000:.1f} s on one who is no tank, cones hit {others} others"


def guide_shouts(trace: Trace):
    turned = [row for row in shout_rows(trace) if row["turned"]]
    return not turned, f"{len(turned)} turned Halion"


def guide_followers(trace: Trace):
    row = entry_row(trace)
    if not row or row["t"] > standing_until(trace):
        return None, "nobody went in"
    first = min(row["healers"], default=None)
    return first is not None and first <= HEALERS_WITHIN_MS, \
        "no healer followed" if first is None else f"first healer {first / 1000:.1f} s after the tank"


GUIDE = (
    ("opening", f"tanks only until {clock(OPENING_MS)}", guide_opening),
    ("area taunts", "none that turns Halion", guide_shouts),
    ("home outside", f"{HOME_SHARE:.0%} of the time from 0:15", guide_home(PHYSICAL)),
    ("home inside", f"{HOME_SHARE:.0%} of the time", guide_home(TWILIGHT)),
    ("cones", "tanks only while a tank holds him", guide_cones),
    ("loose dragon", f"nobody but a tank over {LOOSE_MS / 1000:.0f} s", guide_loose),
    ("beams", "nobody hit", guide_beams),
    ("meteors", "nobody under one", guide_meteors),
    ("carriers", f"clean within {CARRY_MS / 1000:.1f} s, nobody caught", guide_carriers),
    ("entry", "an external on the twilight tank as he goes in", guide_entry),
    ("followers", f"a healer inside {HEALERS_WITHIN_MS / 1000:.1f} s after the tank", guide_followers),
    ("heroism", "at the pull", guide_heroism),
    ("adds", "a wave dead before the next meteor, but for Embers left to their tank", guide_adds),
)


def show_guide(trace: Trace) -> None:
    if not live(trace):
        return
    print(f"guide, until {clock(standing_until(trace))}: tactic, verdict, what was measured, the threshold")
    for name, threshold, measure in GUIDE:
        passed, value = measure(trace)
        verdict = "n/a" if passed is None else "pass" if passed else "FAIL"
        print(f"  {name:<13} {verdict:<4}  {value}  [{threshold}]")


def show_cheats(trace: Trace) -> None:
    if live(trace):
        rs.show_cheats(trace, ENCOUNTER)


def phase_spans(trace: Trace) -> dict[str, tuple[int, int]]:
    spans: dict[str, tuple[int, int]] = {}
    for value, start, stop in rs.steps(trace, PHASE_KEY):
        spans[value] = (spans.get(value, (start, stop))[0], stop)
    return spans


def first_tank_death(trace: Trace) -> int:
    return min((death["t"] for death in combat_deaths(trace) if trace.role(death.get("g")) == "tank"),
               default=rs.pull_end(trace))


def killing_blow(death: dict) -> list | None:
    return next((hit for hit in reversed(death.get("rewind") or []) if hit[1] == death.get("killer")), None)


def by_the_mouth(trace: Trace, death: dict) -> bool:
    """Whether a dragon's swing, Cleave or breath was the killing blow."""
    blow = killing_blow(death)
    return blow is not None and trace.entries.get(blow[1]) in DRAGONS and (not blow[2] or blow[2] in CONES)


def weakened_spans(trace: Trace, realms: Realms) -> dict[str, list[tuple[int, int]]]:
    """When something cut each dragon's attack power, off the casts: no trace holds an aura on a creature."""
    spans: dict[str, list[tuple[str, int, int]]] = {PHYSICAL: [], TWILIGHT: []}
    for rec in trace.of("cast"):
        lasts = WEAKENS.get(trace.spells.get(rec.get("sp")))
        if not lasts or not is_player(rec.get("s")):
            continue
        realm = DRAGONS.get(trace.entries.get(rec.get("tgt"))) or realms.at(rec["s"], rec["t"])
        if realm in spans:
            spans[realm].append((trace.spells.get(rec["sp"]), rec["t"], rec["t"] + lasts))
    ends = {realm: [start for name, start, _ in found if name == VINDICATION] for realm, found in spans.items()}
    return {realm: [(start, min([when for when in ends[realm] if when > start] + [stop]) if name == CURSE else stop)
                    for name, start, stop in found] for realm, found in spans.items()}


def carried(trace: Trace, name: str) -> dict[int, list[tuple[int, int]]]:
    out: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for spell in {rec.get("sp") for rec in trace.of("aura")}:
        if trace.spells.get(spell) == name:
            for guid, spans in rs.aura_spans(trace, spell).items():
                out[guid] += spans
    return out


def within(spans, when: int) -> bool:
    return any(start <= when < stop for start, stop in spans)


def holding(trace: Trace, until: int) -> dict:
    """Off each snapshot row of a dragon on a tank, until the first tank's death: whether he was weakened, by the tank's
    class, and whether the inside tank carried a Beacon of Light and an Earth Shield."""
    weak = weakened_spans(trace, Realms(trace))
    beacon, shield = carried(trace, "Beacon of Light"), carried(trace, "Earth Shield")
    phases = rs.steps(trace, PHASE_KEY)
    out = {"weak": collections.Counter(), "weakof": collections.Counter(), "beacon": [0, 0], "shield": [0, 0]}
    for realm, track in dragon_tracks(trace).items():
        for when, row in track:
            tank = row[rs.SNAP_TARGET]
            if when >= until or trace.role(tank) != "tank":
                continue
            phase = rs.value_at(phases, when)
            key = (phase, realm, TANK_CLASSES.get(trace.classes.get(tank), "other"))
            out["weakof"][key] += 1
            out["weak"][key] += within(weak[realm], when)
            if realm != TWILIGHT:
                continue
            out["shield"][0] += within(shield.get(tank, ()), when)
            out["shield"][1] += 1
            if phase == "2":
                out["beacon"][0] += within(beacon.get(tank, ()), when)
                out["beacon"][1] += 1
    return out


def front_half(trace: Trace, until: int) -> dict[str, list[int]]:
    """Per phase, melee damage dealers in reach of the inside dragon: samples in his front half, and all of them."""
    spans = phase_spans(trace)
    out = {phase: [0, 0] for phase in DRAGON_PHASES[TWILIGHT]}
    for snap in trace.of("snap"):
        rows = {row[0]: row for row in snap.get("u", [])}
        dragon = next((row for guid, row in rows.items() if trace.entries.get(guid) == TWILIGHT_HALION), None)
        phase = next((phase for phase in out if phase in spans
                      and spans[phase][0] + CROWD_FORMS_MS <= snap["t"] < min(spans[phase][1], until)), None)
        if dragon is None or phase is None:
            continue
        for guid, row in rows.items():
            if trace.role(guid) != "melee" or row[rs.SNAP_HEALTH] <= 0 or row[rs.SNAP_TARGET] != dragon[0] \
                    or math.dist(row[1:3], dragon[1:3]) > MELEE_REACH:
                continue
            bearing = math.degrees(math.atan2(row[2] - dragon[2], row[1] - dragon[1]) - dragon[4])
            out[phase][0] += abs((bearing + 180) % 360 - 180) < 90
            out[phase][1] += 1
    return out


def figure_row(trace: Trace, _row: dict | None = None) -> dict:
    """The figures heroic rounds are judged by, one pull's counts."""
    spans, until, fell = phase_spans(trace), standing_until(trace), first_tank_death(trace)
    second, third = spans.get("2"), spans.get("3")
    low = {phase: [0, 0] for phase in DRAGON_PHASES[TWILIGHT]}
    for rec in trace.of("dmg"):
        if trace.entries.get(rec.get("s")) != TWILIGHT_HALION or trace.role(rec.get("d")) != "tank" \
                or rec["t"] > fell or rec.get("a", 0) + (rec.get("ab") or 0) < BIG_HIT or rec.get("hp") is None:
            continue
        phase = next((phase for phase in low if phase in spans and spans[phase][0] <= rec["t"] < spans[phase][1]), None)
        if phase:
            low[phase][0] += rec["hp"] < FULL_ENOUGH
            low[phase][1] += 1
    entry = entry_row(trace)
    casts = [0, 0]
    if second:
        stop = min(second[1], until)
        for guid in roster_guids(trace):
            if trace.classes.get(guid) == PALADIN and trace.role(guid) == "heal":
                gone = min([death["t"] for death in combat_deaths(trace) if death.get("g") == guid] + [stop])
                casts[0] += sum(rec.get("s") == guid and not rec.get("tr") and second[0] <= rec["t"] < gone
                                for rec in trace.of("cast"))
                casts[1] += max(gone - second[0], 0)
    outside = {int(value) for value, start, _ in rs.steps(trace, PHYSICAL_HOLDER_KEY)
               if value.isdigit() and third and third[0] <= start <= third[0] + HANDOVER_MS}
    inside_ms = sum(max(min(stop, until) - start, 0) for start, stop in (spans[phase] for phase in low if phase in spans))
    return {
        **raid_row(trace),
        "entered": entry is not None, "third": third is not None, "low": low,
        "early": entry is not None and entry["fell"] is not None and
                 (third is None or entry["t"] + entry["fell"] < third[0]),
        "curses": sum(trace.spells.get(rec.get("sp")) == CURSE and is_player(rec.get("s")) for rec in trace.of("cast")),
        "casts": casts, **holding(trace, fell), "front": front_half(trace, until),
        "handover": third is not None and any(
            death.get("g") in outside and trace.role(death.get("g")) == "tank"
            and third[0] <= death["t"] <= third[0] + HANDOVER_MS for death in combat_deaths(trace)),
        "beams": sum(len(row["hit"]) for row in cutter_rows(trace) if row["start"] <= until),
        "tails": sum(rec.get("sp") == TAIL_LASH and trace.entries.get(rec.get("s")) == TWILIGHT_HALION and rec["t"] <= until
                     for rec in trace.of("dmg")),
        "inside_ms": inside_ms,
        "others": sum(trace.role(death.get("g")) != "tank" and death["t"] <= until and not by_the_mouth(trace, death)
                      for death in combat_deaths(trace)),
    }


def raid_frames(trace: Trace) -> list[tuple[int, dict[int, list], int]]:
    """Every snapshot: when, the rows by unit, how many of the raid stand."""
    roster = roster_guids(trace)
    frames = []
    for snap in trace.of("snap"):
        rows = {row[0]: row for row in snap.get("u", []) if len(row) > rs.SNAP_TARGET}
        frames.append((snap["t"], rows, sum(rows[guid][rs.SNAP_HEALTH] > 0 for guid in roster if guid in rows)))
    return frames


def frame_at(frames: list, when: int) -> tuple[int, dict[int, list], int] | None:
    index = bisect.bisect_right([start for start, _, _ in frames], when) - 1
    return frames[index] if index >= 0 else None


def inferno_holds(trace: Trace, frames: list) -> dict[str, list[int]]:
    """Per phase, the Infernos that came with the raid up: those on Halion's tank four fifths of the time, and all."""
    phases = rs.steps(trace, PHASE_KEY)
    halion = next((guid for guid, entry in trace.entries.items() if entry == HALION), None)
    first: dict[int, tuple[int, int]] = {}
    for when, rows, up in frames:
        for guid in rows:
            if trace.entries.get(guid) == LIVING_INFERNO:
                first.setdefault(guid, (when, up))
    out = {"1": [0, 0], "3": [0, 0]}
    for guid, (came, up) in first.items():
        phase = rs.value_at(phases, came)
        rows = frame_at(frames, came + INFERNO_RUNS_MS)[1]
        tank = rows[halion][rs.SNAP_TARGET] if halion in rows else 0
        on = [rows[guid][rs.SNAP_TARGET] == tank for when, rows, _ in frames
              if came + INFERNO_RUNS_MS <= when <= came + INFERNO_JUDGED_MS and guid in rows]
        if phase in out and up >= WAVE_UP and came <= LAST_WAVE_MS and on and trace.role(tank) == "tank":
            out[phase][0] += sum(on) >= HELD_SHARE * len(on)
            out[phase][1] += 1
    return out


def on_no_tank(trace: Trace, frames: list, start: int, stop: int) -> int:
    """How long Halion was on a player who is no tank, 20 or more of the raid up."""
    return sum(min(after[0] - when, rs.SNAP_GAP_MS) for (when, rows, up), after in zip(frames, frames[1:])
               if start <= when < stop and up >= RAID_UP
               and any(trace.entries.get(guid) == HALION and is_player(row[rs.SNAP_TARGET])
                       and trace.role(row[rs.SNAP_TARGET]) != "tank" for guid, row in rows.items()))


def up_ms(frames: list, start: int, stop: int) -> int:
    """How long 20 or more of the raid stood in a span."""
    return sum(min(after[0] - when, rs.SNAP_GAP_MS) for (when, _, up), after in zip(frames, frames[1:])
               if start <= when < stop and up >= RAID_UP)


def circling(trace: Trace, frames: list) -> tuple[int, int]:
    """With an Inferno on his tank too, the raid up: how often Halion set off from rest while that tank stood, in how many ms."""
    phases, sets_off, lasted, rest = rs.steps(trace, PHASE_KEY), 0, 0, None
    for (when, rows, up), after in zip(frames, frames[1:]):
        dragon = next((row for guid, row in rows.items() if trace.entries.get(guid) == HALION), None)
        tank = dragon[rs.SNAP_TARGET] if dragon else 0
        shared = tank in rows and trace.role(tank) == "tank" and any(
            trace.entries.get(guid) == LIVING_INFERNO and row[rs.SNAP_TARGET] == tank for guid, row in rows.items())
        if not shared or up < RAID_UP or rs.value_at(phases, when) not in DRAGON_PHASES[PHYSICAL]:
            rest = None
            continue
        lasted += min(after[0] - when, rs.SNAP_GAP_MS)
        spot, stand = dragon[1:3], rows[tank][1:3]
        moved = rest is not None and math.dist(rest[1], spot) > SET_OFF_YD
        stood = rest is not None and rest[2] == tank and math.dist(rest[3], stand) < TANK_STOOD_YD
        sets_off += moved and stood and when - rest[0] >= RESTED_MS
        if moved or not stood:
            rest = (when, spot, tank, stand)
    return sets_off, lasted


def burn_row(trace: Trace, frames: list) -> dict | None:
    """The burn before the Berserk: who stood as it began and 30 s later, his health lost a second before and in it."""
    began = next((start for value, start, _ in rs.steps(trace, BURN_KEY) if value == "1"), None)
    spots = [frame_at(frames, began + shift) for shift in (-BURN_JUDGED_MS, 0, BURN_JUDGED_MS)] if began is not None else [None]
    if None in spots or spots[1][2] < BURN_UP:
        return None
    health = [min((row[rs.SNAP_HEALTH] for guid, row in rows.items() if trace.entries.get(guid) in DRAGONS
                   and row[rs.SNAP_HEALTH] > 0), default=0.0) for _, rows, _ in spots]
    paces = [(before - after) * 1000 / BURN_JUDGED_MS for before, after in zip(health, health[1:])]
    return {"up": spots[1][2], "left": spots[2][2], "before": paces[0], "burn": paces[1]}


def strong_deaths(trace: Trace, frames: list) -> list[dict]:
    """The deaths that found 20 or more of the raid up, before the Berserk."""
    found = []
    for death in combat_deaths(trace):
        seen = frame_at(frames, death["t"] - 1)
        if seen and seen[2] >= RAID_UP and death["t"] < BERSERK_MS:
            found.append(death)
    return found


def group_heals(trace: Trace, realms: Realms, third: tuple[int, int]) -> dict[str, tuple[int, int]]:
    """Per group heal, how often the healers inside cast it in phase three and in how many ms of theirs: from 25 s
    after 50% until somebody but a tank dies in there."""
    start = third[0] + SPLIT_SETTLES_MS
    stop = min([rs.pull_end(trace), BERSERK_MS] + [death["t"] for death in combat_deaths(trace) if death["t"] >= start
               and trace.role(death.get("g")) != "tank" and realms.at(death.get("g"), death["t"] - 1000) == TWILIGHT])
    if stop - start < BACK_TO_TANK_MS:
        return {}
    healers = [guid for guid in roster_guids(trace)
               if trace.role(guid) == "heal" and realms.at(guid, (start + stop) // 2) == TWILIGHT]
    out = {}
    for name, kind in GROUP_HEALS.items():
        casters = [guid for guid in healers if trace.classes.get(guid) == kind]
        if casters:
            out[name] = (sum(rec.get("s") in casters and not rec.get("tr") and start <= rec["t"] < stop
                             and trace.spells.get(rec.get("sp")) == name for rec in trace.of("cast")),
                         (stop - start) * len(casters))
    return out


def loose_waves(trace: Trace, realms: Realms, frames: list, third: tuple[int, int]) -> list[tuple[bool, int | None, int, bool]]:
    """The Infernos of phase three that found 20 up: whether one stayed on Halion's tank four fifths of the time, how
    long it lived (None when it outlived the raid), how many died outside in its first 40 s and before the Berserk,
    whether another tank had it for 2 s of its first 14."""
    halion = next((guid for guid, entry in trace.entries.items() if entry == HALION), None)
    seen: dict[int, list] = {}
    for when, rows, up in frames:
        for guid in rows:
            if trace.entries.get(guid) == LIVING_INFERNO and rows[guid][rs.SNAP_HEALTH] > 0:
                held = seen.setdefault(guid, [when, when, up, [], 0])
                step, held[1] = min(when - held[1], rs.SNAP_GAP_MS), when
                owner = rows[halion][rs.SNAP_TARGET] if halion in rows else 0
                if when <= held[0] + WAVE_TAKEN_MS and trace.role(owner) == "tank" \
                        and trace.role(rows[guid][rs.SNAP_TARGET]) == "tank" and rows[guid][rs.SNAP_TARGET] != owner:
                    held[4] += step
                if held[0] + WAVE_WAKES_MS <= when <= held[0] + WAVE_COSTS_MS:
                    tank = rows[halion][rs.SNAP_TARGET] if halion in rows else 0
                    held[3].append(trace.role(tank) == "tank" and rows[guid][rs.SNAP_TARGET] == tank)
    died = [death["t"] for death in combat_deaths(trace)
            if death["t"] < BERSERK_MS and realms.at(death.get("g"), death["t"] - 1000) != TWILIGHT]
    end = rs.pull_end(trace)
    return [(sum(on) >= HELD_SHARE * len(on), last - came if last < end - OUTLIVED_MS else None,
             sum(came <= when <= came + WAVE_COSTS_MS for when in died), taken >= TAKEN_FOR_MS)
            for came, last, up, on, taken in seen.values() if came >= third[0] - 3000 and up >= RAID_UP
            and came <= LAST_WAVE_MS and on]


def last_phase_row(trace: Trace, frames: list) -> dict:
    """What wears the raid down with 20 or more up, one pull's counts: deaths by phase, the group heals inside, loose
    Infernos, the mana of the shaman and the druid in there."""
    spans, realms, deaths = phase_spans(trace), Realms(trace), strong_deaths(trace, frames)
    phases = rs.steps(trace, PHASE_KEY)
    third = spans.get("3")
    out = {"died": collections.Counter(rs.value_at(phases, death["t"]) for death in deaths),
           "upms": {phase: up_ms(frames, start, min(stop, BERSERK_MS)) for phase, (start, stop) in spans.items()},
           "shroud": sum((killing_blow(death) or (0, 0, 0))[2] in DUSK_SHROUD for death in deaths),
           "embers": sum(trace.entries.get(death.get("killer")) == LIVING_EMBER and trace.role(death.get("g")) == "heal"
                         for death in deaths),
           "at75": spans["2"][0] if "2" in spans else None,
           "groups": {}, "waves": [], "mana": None, "dry": False, "firsttank": None}
    if not third:
        return out
    out["groups"], out["waves"] = group_heals(trace, realms, third), loose_waves(trace, realms, frames, third)
    healers = [guid for guid in roster_guids(trace) if trace.role(guid) == "heal"
               and realms.at(guid, third[0] + BURN_JUDGED_MS) == TWILIGHT]
    judged = frame_at(frames, third[0] + MANA_AFTER_MS)
    if judged and judged[0] >= third[0] + MANA_AFTER_MS - 2000:
        left = [judged[1][guid][SNAP_MANA] for guid in healers if trace.classes.get(guid) == SHAMAN and guid in judged[1]
                and judged[1][guid][rs.SNAP_HEALTH] > 0]
        out["mana"] = statistics.mean(left) if left else None
    out["dry"] = any(rows[guid][SNAP_MANA] < DRY for when, rows, up in frames if when >= third[0] and up >= RAID_UP
                     for guid in healers if trace.classes.get(guid) == DRUID and guid in rows
                     and rows[guid][rs.SNAP_HEALTH] > 0)
    first = next((death for death in combat_deaths(trace)
                  if death["t"] >= third[0] and realms.at(death.get("g"), death["t"] - 1000) == TWILIGHT), None)
    if first:
        out["firsttank"] = trace.role(first.get("g")) == "tank"
    return out


def last_phase_lines(rows: list[dict]) -> list[str]:
    """`last_phase_row` over pulls, each figure with its aim and what it was in round 6."""
    died, upms = collections.Counter(), collections.Counter()
    casts, healing = collections.Counter(), collections.Counter()
    for row in rows:
        died.update(row["died"])
        upms.update(row["upms"])
        for name, (count, lasted) in row["groups"].items():
            casts[name] += count
            healing[name] += lasted
    waves = [wave for row in rows for wave in row["waves"]]
    loose = [wave for wave in waves if not wave[0]]
    killed = [lived / 1000 for _, lived, *_ in loose if lived is not None]
    at75 = [row["at75"] for row in rows if row["at75"] is not None]
    mana = [row["mana"] for row in rows if row["mana"] is not None]
    judged = [row["firsttank"] for row in rows if row["firsttank"] is not None]
    lines = ["raid deaths a minute with 20 or more up: " + f"{sum(died.values()) * 60_000 / max(sum(upms.values()), 1):.2f}"
             + "".join(f", phase {phase} {died[phase] * 60_000 / max(upms[phase], 1):.2f}" for phase in sorted(upms))
             + f"; {sum(row['shroud'] for row in rows)} by Dusk Shroud, {sum(row['embers'] for row in rows)} healers by "
             "Embers" + LAST_PHASE_WAS["deaths"]]
    if healing:
        lines.append("group heals inside in phase three, a minute: " + ", ".join(
            f"{name} {casts[name] * 60_000 / healing[name]:.1f}" for name in GROUP_HEALS if healing[name])
            + LAST_PHASE_WAS["groups"])
    if waves:
        lines.append(f"Infernos of phase three with 20 or more up: {len(waves)}, {sum(cost >= WAVE_COSTLY for _, _, cost, _ in waves)} "
                     f"killed three or more; {len(loose)} got loose and lived "
                     + (f"{statistics.median(killed):.0f} s" if killed else "-")
                     + f", {len(loose) - len(killed)} outlived the raid; another tank took {sum(wave[3] for wave in waves)}"
                     + LAST_PHASE_WAS["waves"])
    if at75:
        lines.append(f"75% at a median {clock(int(statistics.median(at75)))}" + LAST_PHASE_WAS["at75"])
    if mana:
        lines.append(f"the shaman inside 2 min after 50%: {statistics.mean(mana):.0f}% mana (n {len(mana)}); the druid under "
                     f"{DRY}% with 20 up in {sum(row['dry'] for row in rows)} pulls" + LAST_PHASE_WAS["mana"])
    if judged:
        lines.append(f"first to die inside after 50% is the tank: {sum(judged)} of {len(judged)} pulls"
                     + LAST_PHASE_WAS["tank"])
    return lines


def entry_figures(trace: Trace, frames: list) -> dict | None:
    """The way in at 75%: whether a meteor was still falling then, when half the damage dealers were inside, how long the
    first healer took after the tank, how many adds lived at 50%."""
    spans, entry = phase_spans(trace), entry_row(trace)
    if "2" not in spans or entry is None:
        return None
    start = spans["2"][0]
    left = frame_at(frames, spans["3"][0]) if "3" in spans else None
    return {"falling": any(marked <= start < marked + METEOR_FALLS_MS for _, marked, _ in meteor_marks(trace)),
            "raid": entry["after"] + statistics.median(entry["damage"]) if entry["damage"] else None,
            "healer": min(entry["healers"], default=None),
            "at50": spans["3"][0] if "3" in spans else None,
            "left": sum(trace.entries.get(guid) in ADDS and row[rs.SNAP_HEALTH] > 0 for guid, row in left[1].items())
            if left else 0}


def entry_lines(rows: list[dict | None]) -> list[str]:
    """`entry_figures` over pulls, each figure with its aim and what it was in round 7."""
    found = [row for row in rows if row]
    if not found:
        return []

    def middle(values: list) -> str:
        known = [value for value in values if value is not None]
        return f"{statistics.median(known) / 1000:.1f} s" if known else "-"

    falling, clear = ([row for row in found if row["falling"] is fell] for fell in (True, False))
    return [f"a meteor still falling at 75%: {len(falling)} of {len(found)} pulls; half the damage dealers inside "
            f"{middle([row['raid'] for row in falling])} after 75% there, {middle([row['raid'] for row in clear])} else, the "
            f"slowest {max((row['raid'] or 0 for row in clear), default=0) / 1000:.1f} s; first healer "
            f"{middle([row['healer'] for row in found])} after the tank" + RAID_WAS["entry"],
            f"an add alive at 50%: {sum(row['left'] > 0 for row in found)} of {sum(row['at50'] is not None for row in found)} "
            f"pulls; 50% at a median {middle([row['at50'] for row in found])}" + RAID_WAS["left"]]


def raid_row(trace: Trace) -> dict:
    """What keeps the raid alive on 25H, one pull's counts: Infernos, the way in at 75%, carriers inside, the burn."""
    frames, inside, spans = raid_frames(trace), rs.aura_spans(trace, REALM_AURA), phase_spans(trace)
    deaths, second, third = combat_deaths(trace), spans.get("2"), spans.get("3")
    end = rs.pull_end(trace)
    entries = {guid: held[0][0] for guid, held in inside.items() if trace.role(guid) != "tank"
               and second and second[0] <= held[0][0] <= second[0] + ENTRY_MS}
    entry = entry_row(trace)
    marks = [start for value, start, _ in rs.steps(trace, METEOR_KEY) if value in MARKS]
    carriers = [0, 0, 0]
    for guid, held in rs.aura_spans(trace, CONSUMPTION).items():
        for start, stop in held:
            seen = frame_at(frames, stop - 1)
            if seen and seen[2] >= RAID_UP:
                carriers[0] += any(death.get("g") == guid and stop - 150 <= death["t"] <= stop + STRUCK_MS for death in deaths)
                carriers[1] += stop - start > CARRIER_LATE_MS
                carriers[2] += 1
    return {
        "infernos": inferno_holds(trace, frames),
        "struck": sum(when <= death["t"] <= when + STRUCK_MS and by_the_mouth(trace, death)
                      for guid, when in entries.items() for death in deaths if death.get("g") == guid),
        "late": entry is not None and entry["after"] > ENTRY_LATE_MS,
        "alone": bool(second) and any(
            second[0] <= death["t"] < second[1] and trace.role(death.get("g")) in ("tank", "heal")
            and all(start > death["t"] for start, _ in inside.get(death.get("g"), ())) for death in deaths),
        "carriers": carriers,
        "loose": (on_no_tank(trace, frames, *OPENING_THREAT),
                  *((on_no_tank(trace, frames, third[0], end), up_ms(frames, third[0], end),
                     on_no_tank(trace, frames, third[0], third[0] + BACK_TO_TANK_MS)) if third else (0, 0, 0))),
        "circling": circling(trace, frames),
        "early75": bool(second) and (len(marks) < 3 or second[0] < marks[2]),
        "burned": burn_row(trace, frames),
        "entry": entry_figures(trace, frames),
        "last": last_phase_row(trace, frames),
        "race": race_row(trace),
        "guard": guard_row(trace, frames),
        "balance": balance_row(trace, frames),
        "stay": stay_row(trace, frames),
        "taken": taken_row(trace, frames),
        "left": left_row(trace, frames),
        "cross": cross_row(trace, frames),
    }


def raid_lines(rows: list[dict]) -> list[str]:
    """`raid_row` over pulls, each figure with its aim and what it was before round 5."""
    pulls = max(len(rows), 1)
    held = {phase: [sum(row["infernos"][phase][index] for row in rows) for index in (0, 1)] for phase in ("1", "3")}
    dead, late, carried_all = (sum(row["carriers"][index] for row in rows) for index in range(3))
    burned = [row["burned"] for row in rows if row["burned"]]
    lines = [
        "Infernos on Halion's tank four fifths of their time, 22 or more up: "
        + ", ".join(f"phase {phase} {share(*held[phase])}" for phase in held) + RAID_WAS["infernos"],
        f"Halion on one who is no tank, 20 or more up: {sum(row['loose'][0] for row in rows) / pulls / 1000:.1f} s a pull in "
        f"the first minute, {sum(row['loose'][1] for row in rows) / pulls / 1000:.1f} s after 50%, "
        f"{sum(row['loose'][1] for row in rows) * 60 / max(sum(row['loose'][2] for row in rows), 1):.2f} s a minute there, "
        f"{sum(row['loose'][3] for row in rows) / 1000:.1f} s of it all in the first {BACK_TO_TANK_MS // 1000} s"
        + RAID_WAS["loose"],
        f"Halion set off while his tank stood, an Inferno on that tank too: "
        f"{sum(row['circling'][0] for row in rows) * 60_000 / max(sum(row['circling'][1] for row in rows), 1):.1f} times a "
        f"minute (n {sum(row['circling'][0] for row in rows)})" + RAID_WAS["circling"],
        f"dead by a dragon's mouth within 4 s of going in: {total_of(rows, 'struck') / pulls:.1f} a pull" + RAID_WAS["struck"],
        f"tank inside later than 20 s after 75%: {total_of(rows, 'late')} of {len(rows)} pulls" + RAID_WAS["late"],
        f"an outside tank or healer dead in phase two: {total_of(rows, 'alone')} of {len(rows)} pulls" + RAID_WAS["alone"],
        f"Consumption carriers, 20 or more up: dead within 4 s of its end {share(dead, carried_all)}, held over 8 s "
        f"{share(late, carried_all)}" + RAID_WAS["carriers"],
        f"75% before the third meteor: {total_of(rows, 'early75')} of {len(rows)} pulls" + RAID_WAS["early75"],
    ]
    if burned:
        lines.append(f"burn with {BURN_UP} or more up: {len(burned)} pulls, alive as it began and 30 s later "
                     + ", ".join(f"{row['up']} to {row['left']}" for row in burned)
                     + f"; health lost a second {statistics.median(row['before'] for row in burned):.3f}% before, "
                     f"{statistics.median(row['burn'] for row in burned):.3f}% in it" + RAID_WAS["burned"])
    return (lines + entry_lines([row["entry"] for row in rows]) + last_phase_lines([row["last"] for row in rows])
            + race_lines([row["race"] for row in rows]) + guard_lines([row["guard"] for row in rows])
            + balance_lines([row["balance"] for row in rows])
            + stay_lines([row["stay"] for row in rows]) + taken_lines([row["taken"] for row in rows])
            + left_lines([row["left"] for row in rows]) + cross_lines([row["cross"] for row in rows]))


def share(count: int, total: int) -> str:
    return f"{count / total:.0%} (n {total})" if total else "-"


def figure_lines(rows: list[dict]) -> list[str]:
    """`figure_row` over pulls, each figure with its aim and what it was before heals were cast ahead."""
    def total(key: str, index: int, phase: str | None = None) -> int:
        return sum((row[key][phase] if phase else row[key])[index] for row in rows)

    entered, thirds = sum(row["entered"] for row in rows), sum(row["third"] for row in rows)
    minutes = max(sum(row["inside_ms"] for row in rows) / 60000, 1 / 60)
    weak, weak_of = collections.Counter(), collections.Counter()
    for row in rows:
        weak.update(row["weak"])
        weak_of.update(row["weakof"])
    lines = [
        "his next big hit finds the inside tank under 80%: " + ", ".join(
            f"phase {phase} {share(total('low', 0, phase), total('low', 1, phase))}" for phase in ("2", "3"))
        + "; aim 10%, was 25% and 20%",
        f"first tank inside dead before 50%: {sum(row['early'] for row in rows)} of {entered} pulls; aim 1 in 10, was 12 of 30",
        f"holy paladin casts in phase two: {total('casts', 0) / max(total('casts', 1) / 60000, 1 / 60):.0f} a minute; "
        "aim 25, was 7",
        f"Beacon of Light on the inside tank in phase two: {share(total('beacon', 0), total('beacon', 1))}; aim 90%, was 27%",
        f"Earth Shield on the inside tank, phases two and three: {share(total('shield', 0), total('shield', 1))}; "
        "aim 80%, was 0%",
        f"outside tank dead within {HANDOVER_MS // 1000} s after 50%: {sum(row['handover'] for row in rows)} of {thirds} "
        "pulls; back out over 1 in 10, was 3 of 23",
        "melee time in the inside dragon's front half: " + ", ".join(
            f"phase {phase} {share(total('front', 0, phase), total('front', 1, phase))}" for phase in ("2", "3"))
        + "; his flank is planned 97 deg off, about 30% is that place, was 31% and 29%",
        f"beams hit {total_of(rows, 'beams') / minutes:.2f} players and Tail Lash {total_of(rows, 'tails') / minutes:.2f} "
        "a minute with a dragon inside; back out above 0.07 and 0.16",
        f"raid deaths by anything but a dragon's mouth: {total_of(rows, 'others') / max(len(rows), 1):.1f} a pull; "
        "was 4.9, before that 6.1",
    ]
    for phase, realm in (("1", PHYSICAL), ("2", TWILIGHT), ("3", PHYSICAL), ("3", TWILIGHT)):
        kinds = sorted(kind for step, side, kind in weak_of if (step, side) == (phase, realm))
        if kinds:
            lines.append(f"{realm} dragon weakened in phase {phase}, by his tank: " + ", ".join(
                f"{kind} {share(weak[phase, realm, kind], weak_of[phase, realm, kind])}" for kind in kinds)
                + WEAK_WAS.get((phase, realm), ""))
    lines.append(f"{CURSE}: {total_of(rows, 'curses') / max(len(rows), 1):.1f} casts a pull; was none")
    return lines + raid_lines(rows)


def held_ms(trace: Trace, why: str, span: tuple[int, int]) -> int:
    """How long the damage dealers stood stopped for one reason in a span, all of them added up."""
    return sum(rs.overlap((start, stop), span) for spans in rs.values_by_bot(trace, HOLD_KEY).values()
               for value, start, stop in spans if value == why)


def redirects(trace: Trace, realms: Realms, start: int, stop: int) -> list[int]:
    """Tricks of the Trade and Misdirection cast inside: those on a tank, and all."""
    counts, last = [0, 0], {}
    for rec in trace.of("cast"):
        by, when = rec.get("s"), rec["t"]
        if rec.get("sp") not in (TRICKS, MISDIRECTION) or not start <= when < stop or realms.at(by, when) != TWILIGHT:
            continue
        if when - last.get(by, -CAST_AGAIN_MS) >= CAST_AGAIN_MS:
            counts[0] += trace.role(rec.get("tgt")) == "tank"
            counts[1] += 1
        last[by] = when
    return counts


def armor_ms(trace: Trace, start: int, stop: int) -> list[int]:
    """How long the inside dragon wore a 20% armor debuff, off the casts, and how long he was judged."""
    worn, reached = 0, start
    for rec in trace.of("cast"):
        lasts = ARMOR_DEBUFFS.get(trace.spells.get(rec.get("sp")))
        if lasts and trace.entries.get(rec.get("tgt")) == TWILIGHT_HALION and rec["t"] < stop:
            begin, end = max(rec["t"], reached), min(rec["t"] + lasts, stop)
            worn += max(end - begin, 0)
            reached = max(reached, end)
    return [worn, max(stop - start, 0)]


def ember_health(trace: Trace, until: int) -> dict[str, list[float]]:
    """Per phase, what each Ember killed took, as a share of the health it came with."""
    phases = rs.steps(trace, PHASE_KEY)
    taken: collections.Counter = collections.Counter()
    out: dict[str, list[float]] = {"1": [], "3": []}
    for rec in trace.of("dmg"):
        ember = rec.get("d")
        if trace.entries.get(ember) != LIVING_EMBER or rec["t"] >= until:
            continue
        taken[ember] += rec.get("a", 0) - (rec.get("ok") or 0)
        phase = rs.value_at(phases, rec["t"])
        if rec.get("ok") and phase in out and trace.maxhp.get(ember):
            out[phase].append(taken[ember] / trace.maxhp[ember])
    return out


def race_row(trace: Trace) -> dict:
    """Damage lost on the way to the Berserk, one pull's counts."""
    spans, realms, until = phase_spans(trace), Realms(trace), standing_until(trace)
    second, third = (spans.get(phase) for phase in ("2", "3"))
    out = {"threat": None, "redirects": [0, 0], "armor": {}, "embers": ember_health(trace, until),
           "left": None}
    for phase, span, late in (("2", second, ARMOR_FROM_MS), ("3", third, 0)):
        if span and min(span[1], until) > span[0] + late:
            stop = min(span[1], until)
            out["armor"][phase] = armor_ms(trace, span[0] + late, stop)
            out["redirects"] = [a + b for a, b in zip(out["redirects"], redirects(trace, realms, span[0], stop))]
    if second and third:
        out["threat"] = held_ms(trace, "threat", second)
    end = frame_at(raid_frames(trace), BERSERK_MS)
    if end and end[0] >= BERSERK_MS - 2000 and end[2] >= WAVE_UP:
        out["left"] = min((row[rs.SNAP_HEALTH] for guid, row in end[1].items() if trace.entries.get(guid) in DRAGONS
                           and row[rs.SNAP_HEALTH] > 0), default=0.0)
    return out


def race_lines(rows: list[dict]) -> list[str]:
    """`race_row` over pulls, each figure with its aim and what it was before round 9."""
    threat = [row["threat"] for row in rows if row["threat"] is not None]
    onto, cast = (sum(row["redirects"][index] for row in rows) for index in (0, 1))
    armor = {phase: [sum(row["armor"][phase][index] for row in rows if phase in row["armor"]) for index in (0, 1)]
             for phase in ("2", "3")}
    embers = {phase: [need for row in rows for need in row["embers"][phase]] for phase in ("1", "3")}
    left = sorted(row["left"] for row in rows if row["left"] is not None)
    return ["damage dealers stopped for threat in phase two (median): "
            + (f"{statistics.median(threat) / 1000:.0f} s" if threat else "-") + RACE_WAS["held"],
            f"Tricks and Misdirection cast inside: {share(onto, cast)} on a tank, {cast / max(len(rows), 1):.1f} a pull"
            + RACE_WAS["redirects"],
            "the inside dragon wore an armor debuff: "
            + ", ".join(f"phase {phase} {armor[phase][0] / max(armor[phase][1], 1):.0%}" for phase in armor)
            + RACE_WAS["armor"],
            "health an Ember took, times its own: " + ", ".join(
                f"phase {phase} {statistics.mean(needs):.2f} (n {len(needs)})" for phase, needs in embers.items() if needs)
            + RACE_WAS["embers"],
            f"left on him at 8:00 with {WAVE_UP} or more up: " + (", ".join(f"{health:.1f}%" for health in left) or "-")
            + RACE_WAS["left"]]


def total_of(rows: list[dict], key: str) -> int:
    return sum(row[key] for row in rows)


def grown_ms(trace: Trace, frames: list, start: int) -> list[int]:
    """With 21 or more up before the Berserk: how long a dragon stood at step 8 or higher in phase three, and all of it."""
    grown = [(begin, stop) for key in (PHYSICAL_STEP_KEY, TWILIGHT_STEP_KEY) for value, begin, stop in rs.steps(trace, key)
             if int(value) >= GROWN_STEP]
    out = [0, 0]
    for (when, _, up), after in zip(frames, frames[1:]):
        if not start <= when < BERSERK_MS or up < GROWN_UP:
            continue
        lasts = min(after[0] - when, rs.SNAP_GAP_MS)
        out[0] += lasts * any(begin <= when < stop for begin, stop in grown)
        out[1] += lasts
    return out


def early_externals(trace: Trace, frames: list, start: int) -> list[int]:
    """Externals cast on a tank from phase two to the Berserk: those that found him at 80% or more, and all."""
    out = [0, 0]
    for rec in trace.of("cast"):
        if rec.get("sp") not in EXTERNALS or trace.role(rec.get("tgt")) != "tank" or not start <= rec["t"] < BERSERK_MS:
            continue
        seen = frame_at(frames, rec["t"])
        if seen and rec["tgt"] in seen[1]:
            out[0] += seen[1][rec["tgt"]][rs.SNAP_HEALTH] >= FULL_ENOUGH
            out[1] += 1
    return out


def guard_row(trace: Trace, frames: list) -> dict:
    """What a tank, his externals and the clump's place cost before the Berserk, one pull's counts."""
    spans, deaths = phase_spans(trace), combat_deaths(trace)
    second, third = (spans[phase][0] if phase in spans else BERSERK_MS for phase in ("2", "3"))
    healers = {guid for guid in roster_guids(trace) if trace.role(guid) == "heal"}
    given = [(rec["s"], rec["t"]) for rec in trace.of("cast")
             if rec.get("sp") == SACRIFICE and rec.get("s") in healers and rec["t"] < BERSERK_MS]
    return {
        "bursts": [death["t"] < BERSERK_MS for death in burst_deaths(trace) if death["t"] >= second
                   and not any(before.get("g") == death["tank"] and 0 < death["t"] - before["t"] < RAISED_AGAIN_MS
                               for before in deaths)],
        "cleaved": sum(row["died"] for row in cone_rows(trace) if row["name"] == CONES[CLEAVE] and row["t"] < BERSERK_MS
                       and trace.role(row["on"]) == "tank"),
        "tanks": sum(trace.role(death.get("g")) == "tank" and third <= death["t"] < BERSERK_MS for death in deaths),
        "grown": grown_ms(trace, frames, third),
        "externals": early_externals(trace, frames, second),
        "sacrificed": sum(any(death.get("g") == guid and when <= death["t"] <= when + SACRIFICE_MS for death in deaths)
                          for guid, when in given),
        "given": len(given),
    }


def guard_lines(rows: list[dict]) -> list[str]:
    """`guard_row` over pulls, each figure with its aim and what it was before round 10."""
    def both(key: str) -> tuple[int, int]:
        return sum(row[key][0] for row in rows), sum(row[key][1] for row in rows)

    bursts = [before for row in rows for before in row["bursts"]]
    grown, judged = both("grown")
    return [f"of those tanks dead from 60% or more: {sum(bursts)} before 8:00, in {sum(any(row['bursts']) for row in rows)} "
            f"pulls, {len(bursts) - sum(bursts)} at the Berserk; tank deaths in phase three before 8:00 "
            f"{total_of(rows, 'tanks')}, in {sum(row['tanks'] > 0 for row in rows)} pulls" + GUARD_WAS["bursts"],
            f"killed by a Cleave while a tank held that dragon, before 8:00, no tanks: {total_of(rows, 'cleaved')}"
            + GUARD_WAS["cleaved"],
            f"a dragon at step {GROWN_STEP} or higher with {GROWN_UP} or more up: {grown / max(judged, 1):.1%} of phase three"
            + GUARD_WAS["grown"],
            f"externals that found the tank at {FULL_ENOUGH}% or more, from 75% on: {share(*both('externals'))}"
            + GUARD_WAS["externals"],
            f"healing paladins dead within {SACRIFICE_MS // 1000} s of giving Hand of Sacrifice: "
            f"{total_of(rows, 'sacrificed')} of {total_of(rows, 'given')}" + GUARD_WAS["sacrificed"]]


def far_ms(trace: Trace, frames: list, third: int) -> list[int]:
    """With 20 or more up in phase three: how long a dragon stood at step 7 or higher, and all of it."""
    far = [(begin, stop) for key in (PHYSICAL_STEP_KEY, TWILIGHT_STEP_KEY) for value, begin, stop in rs.steps(trace, key)
           if int(value) >= FAR_STEP]
    out = [0, 0]
    for (when, _, up), after in zip(frames, frames[1:]):
        if third <= when < BERSERK_MS and up >= RAID_UP:
            lasts = min(after[0] - when, rs.SNAP_GAP_MS)
            out[0] += lasts * within(far, when)
            out[1] += lasts
    return out


def wave_starts(trace: Trace, frames: list, third: int) -> list[tuple[int, int | None, int]]:
    """The Infernos of phase three that found 20 up: when each landed, how long until it was first seen on Halion's tank
    after 3 s, how many died who had taken a hit of it in their last 6 s."""
    halion = next((guid for guid, entry in trace.entries.items() if entry == HALION), None)
    hits: dict[int, dict[int, list[int]]] = collections.defaultdict(lambda: collections.defaultdict(list))
    for rec in trace.of("dmg"):
        if trace.entries.get(rec.get("s")) == LIVING_INFERNO:
            hits[rec["s"]][rec.get("d")].append(rec["t"])
    seen: dict[int, list] = {}
    for when, rows, up in frames:
        owner = rows[halion][rs.SNAP_TARGET] if halion in rows else 0
        for guid, row in rows.items():
            if trace.entries.get(guid) != LIVING_INFERNO or row[rs.SNAP_HEALTH] <= 0:
                continue
            wave = seen.setdefault(guid, [when, when, up, None])
            wave[1] = when
            if wave[3] is None and when - wave[0] > WAVE_LOOKED_MS and row[rs.SNAP_TARGET] == owner \
                    and trace.role(owner) == "tank":
                wave[3] = when - wave[0]
    deaths = combat_deaths(trace)
    return [(came, taken, len({death["g"] for death in deaths if came <= death["t"] <= last + LOOSE_MS
                               and any(death["t"] - WAVE_HIT_MS <= when <= death["t"] + 50
                                       for when in hits[guid].get(death.get("g"), ()))}))
            for guid, (came, last, up, taken) in seen.items()
            if third - WAVE_LANDS_MS <= came < LAST_WAVE_MS and up >= RAID_UP]


def shot_rows(trace: Trace, waves: list[tuple[int, int | None, int]]) -> list[tuple[int, bool]]:
    """For each of `wave_starts`: how many hunters put 10k or more on the Inferno while their Misdirection ran, and
    whether a tank pulled it from afar in its first 3 s."""
    landed = {life["first"]: guid for guid, life in add_lives(trace).items() if life["entry"] == LIVING_INFERNO}
    casts = [(rec["t"], rec.get("s"), rec.get("sp"), rec.get("tgt")) for rec in trace.of("cast")
             if rec.get("sp") in (MISDIRECTION, *TANK_PULLS)]
    runs, out = rs.aura_spans(trace, MISDIRECTION_RUNS), []
    for came, _, _ in waves:
        inferno, good = landed.get(came), 0
        for hunter in {guid for _, guid, spell, _ in casts if spell == MISDIRECTION}:
            told = next((when for when, guid, spell, _ in casts if spell == MISDIRECTION and guid == hunter
                         and came - MISDIRECTED_FROM_MS <= when <= came + MISDIRECTED_TO_MS), None)
            stop = next((end for start, end in runs.get(hunter, ()) if told is not None and start >= told - 50), None)
            good += stop is not None and sum(rec.get("a", 0) for rec in trace.of("dmg") if rec.get("s") == hunter
                                             and rec.get("d") == inferno and told <= rec["t"] <= stop) >= MISDIRECTED_ENOUGH
        out.append((good, any(spell in TANK_PULLS and target == inferno and trace.role(guid) == "tank"
                              and came <= when <= came + TANK_PULLS_MS for when, guid, spell, target in casts)))
    return out


def relief_rows(trace: Trace, frames: list, realms: Realms, third: int) -> list[tuple[int, bool]]:
    """Each tank dead inside in phase three with 20 or more up: how long until another tank came in, and whether that one
    died within 5 s of it."""
    deaths = [death for death in combat_deaths(trace) if trace.role(death.get("g")) == "tank"]
    inside = rs.aura_spans(trace, REALM_AURA)
    out = []
    for death in deaths:
        seen = frame_at(frames, death["t"] - 1)
        if not third <= death["t"] < BERSERK_MS or not seen or seen[2] < RAID_UP \
                or realms.at(death["g"], death["t"] - 1000) != TWILIGHT:
            continue
        came = min(((start, guid) for guid, spans in inside.items() if trace.role(guid) == "tank" and guid != death["g"]
                    for start, _ in spans if death["t"] < start <= death["t"] + ARRIVES_WITHIN_MS), default=None)
        if came:
            out.append((came[0] - death["t"], any(other["g"] == came[1] and came[0] <= other["t"] <= came[0] + ARRIVES_TO_DIE_MS
                                                  for other in deaths)))
    return out


def balance_row(trace: Trace, frames: list) -> dict:
    """What round 11 changed in phase three before the Berserk, one pull's counts."""
    third = phase_spans(trace).get("3")
    out = {"far": [0, 0], "firsttank": None, "waves": [], "shots": [], "relief": [], "carriers": [0, 0, 0],
           "eased": {PHYSICAL: 0, TWILIGHT: 0}, "third": bool(third)}
    if not third:
        return out
    realms, deaths = Realms(trace), combat_deaths(trace)
    out["far"], out["waves"] = far_ms(trace, frames, third[0]), wave_starts(trace, frames, third[0])
    out["shots"] = shot_rows(trace, out["waves"])
    out["relief"] = relief_rows(trace, frames, realms, third[0])
    first = next((death for death in deaths if third[0] <= death["t"] < BERSERK_MS and trace.role(death.get("g")) == "tank"), None)
    seen = frame_at(frames, first["t"] - 1) if first else None
    if seen and seen[2] >= RAID_UP:
        key = TWILIGHT_STEP_KEY if realms.at(first["g"], first["t"] - 1000) == TWILIGHT else PHYSICAL_STEP_KEY
        step = rs.value_at(rs.steps(trace, key), first["t"] - 1)
        out["firsttank"] = step.isdigit() and int(step) >= FAR_STEP
    for guid, held in rs.aura_spans(trace, CONSUMPTION).items():
        for start, stop in held if trace.role(guid) == "heal" else ():
            seen = frame_at(frames, stop - 1)
            if third[0] <= stop < BERSERK_MS and seen and seen[2] >= RAID_UP:
                out["carriers"][0] += any(death.get("g") == guid and stop - 150 <= death["t"] <= stop + STRUCK_MS
                                          for death in deaths)
                out["carriers"][1] += stop - start > CARRIER_LATE_MS
                out["carriers"][2] += 1
    eased = {guid: [(start, stop) for value, start, stop in spans if value == "balance"]
             for guid, spans in rs.values_by_bot(trace, HOLD_KEY).items()}
    for (when, seen, up), after in zip(frames, frames[1:]):
        for guid, spans in eased.items() if third[0] <= when < BERSERK_MS and up >= RAID_UP else ():
            if guid in seen and seen[guid][rs.SNAP_HEALTH] > 0 and within(spans, when) and realms.at(guid, when) in out["eased"]:
                out["eased"][realms.at(guid, when)] += min(after[0] - when, rs.SNAP_GAP_MS)
    return out


def balance_lines(rows: list[dict]) -> list[str]:
    """`balance_row` over pulls, each figure with its aim and what it was before round 11."""
    waves = [wave for row in rows for wave in row["waves"]]
    late = [wave for wave in waves if wave[1] is None or wave[1] > WAVE_PROMPT_MS]
    shots = [shot for row in rows for shot in row["shots"]]
    firsts = [row["firsttank"] for row in rows if row["firsttank"] is not None]
    relief = [found for row in rows for found in row["relief"]]
    dead, long, carried_all = (sum(row["carriers"][index] for row in rows) for index in range(3))
    thirds = max(sum(row["third"] for row in rows), 1)
    far, judged = (sum(row["far"][index] for row in rows) for index in (0, 1))
    return [f"a dragon at step {FAR_STEP} or higher with {RAID_UP} or more up: {far / max(judged, 1):.1%} of phase three; the "
            f"first tank of it to die, by a dragon at such a step: {sum(firsts)} of {len(firsts)}" + BALANCE_WAS["far"],
            f"living dealers stopped for corporeality with {RAID_UP} or more up, all of them added up: outside "
            f"{sum(row['eased'][PHYSICAL] for row in rows) / thirds / 1000:.0f} s a pull, inside "
            f"{sum(row['eased'][TWILIGHT] for row in rows) / thirds / 1000:.0f} s" + BALANCE_WAS["eased"],
            f"Infernos on Halion's tank later than {WAVE_PROMPT_MS / 1000} s: {share(len(late), len(waves))}, with "
            f"{sum(wave[2] for wave in late)} of the {sum(wave[2] for wave in waves)} they killed; "
            f"{sum(wave[2] >= WAVE_COSTLY for wave in waves)} killed three or more" + BALANCE_WAS["waves"],
            f"two hunters put 10k or more on a new Inferno under Misdirection: "
            f"{share(sum(good >= 2 for good, _ in shots), len(shots))}, none did {share(sum(not good for good, _ in shots), len(shots))}"
            f"; a tank pulled it from afar within 3 s: {share(sum(pulled for _, pulled in shots), len(shots))}"
            + BALANCE_WAS["shots"],
            "the next tank inside after one died there: "
            + (f"{statistics.median(gap for gap, _ in relief) / 1000:.1f} s" if relief else "-")
            + f" (median, n {len(relief)}), {sum(died for _, died in relief)} dead within {ARRIVES_TO_DIE_MS // 1000} s of it"
            + BALANCE_WAS["relief"],
            f"healers with Consumption in phase three: dead within 4 s of its end {share(dead, carried_all)}, held over 8 s "
            f"{share(long, carried_all)}" + BALANCE_WAS["carriers"]]


def ember_waves(trace: Trace) -> list[dict]:
    """Every wave of Embers: when it came, when its last one was seen alive, how long each lived."""
    waves: list[dict] = []
    for life in sorted((life for life in add_lives(trace).values() if life["entry"] == LIVING_EMBER),
                       key=lambda life: life["first"]):
        if not waves or life["first"] - waves[-1]["came"] > WAVE_TOGETHER_MS:
            waves.append({"came": life["first"], "last": life["last"], "lives": []})
        waves[-1]["last"] = max(waves[-1]["last"], life["last"])
        waves[-1]["lives"].append(life["last"] - life["first"])
    return waves


def melee_aim(trace: Trace, frames: list, waves: list[dict]) -> list[int]:
    """While waves live, 6 s after they came: how long the living melee had Halion as target, and Halion or an add."""
    spans = [(wave["came"] + WAVE_SETTLES_MS, wave["last"]) for wave in waves]
    melee = [guid for guid in roster_guids(trace) if trace.role(guid) == "melee"]
    out = [0, 0]
    for (when, rows, _), after in zip(frames, frames[1:]):
        if not within(spans, when):
            continue
        lasts = min(after[0] - when, rs.SNAP_GAP_MS)
        for guid in melee:
            aim = trace.entries.get(rows[guid][rs.SNAP_TARGET]) if guid in rows and rows[guid][rs.SNAP_HEALTH] > 0 else None
            if aim == HALION or aim in ADDS:
                out[0] += lasts * (aim == HALION)
                out[1] += lasts
    return out


def splashed(trace: Trace, frames: list, until: int) -> int:
    """Damage to Embers by those who had another target, pets under their owner."""
    starts, total = [when for when, _, _ in frames], 0
    for rec in trace.of("dmg"):
        ember, by = rec.get("d"), trace.owners.get(rec.get("s"), rec.get("s"))
        if trace.entries.get(ember) != LIVING_EMBER or rec["t"] >= until or not is_player(by):
            continue
        index = bisect.bisect_right(starts, rec["t"]) - 1
        rows = frames[index][1] if index >= 0 else {}
        if by in rows and rows[by][rs.SNAP_TARGET] != ember:
            total += rec.get("a", 0) - (rec.get("ok") or 0)
    return total


def pile_clear(trace: Trace, frames: list, waves: list[dict]) -> list[int]:
    """While waves live, 6 s after they came: how often an Ember stood over 15 yd from every Inferno, and all looks."""
    spans = [(wave["came"] + WAVE_SETTLES_MS, wave["last"]) for wave in waves]
    out = [0, 0]
    for when, rows, _ in frames:
        if not within(spans, when):
            continue
        adds = {entry: [guid for guid, row in rows.items() if trace.entries.get(guid) == entry and row[rs.SNAP_HEALTH] > 0]
                for entry in ADDS}
        for ember in adds[LIVING_EMBER] if adds[LIVING_INFERNO] else ():
            out[0] += min(rs.gap(rows, ember, guid) for guid in adds[LIVING_INFERNO]) > PILE_CLEAR_YD
            out[1] += 1
    return out


def dragon_health(trace: Trace, frames: list, when: int) -> float | None:
    seen = frame_at(frames, when)
    return min((row[rs.SNAP_HEALTH] for guid, row in seen[1].items() if trace.entries.get(guid) in DRAGONS
                and row[rs.SNAP_HEALTH] > 0), default=None) if seen else None


def late_pace(trace: Trace, frames: list, span: tuple[int, int]) -> tuple[float, float] | None:
    """With 20 or more up at its end: his health lost in a span, and the seconds the living damage dealers had for it. A
    kill within the span ends it a second early, and 15 s are the least."""
    stop = min(span[1], rs.pull_end(trace) - 1000)
    if stop - span[0] < PACE_LEAST_MS:
        return None
    health, ended = [dragon_health(trace, frames, when) for when in (span[0], stop)], frame_at(frames, stop)
    if None in health or ended[2] < RAID_UP:
        return None
    dealers = [guid for guid in roster_guids(trace) if trace.role(guid) in ("melee", "ranged")]
    seconds = sum(min(after[0] - when, rs.SNAP_GAP_MS) / 1000 * sum(
        guid in rows and rows[guid][rs.SNAP_HEALTH] > 0 for guid in dealers)
        for (when, rows, _), after in zip(frames, frames[1:]) if span[0] <= when < stop)
    return health[0] - health[1], seconds


def judged_ms(trace: Trace, start: int, stop: int) -> list[int]:
    """How long the inside dragon wore Judgement of Light, off the casts, and how long he was looked at."""
    worn, reached = 0, start
    for rec in trace.of("cast"):
        if rec.get("sp") != JUDGED_LIGHT or trace.entries.get(rec.get("tgt")) != TWILIGHT_HALION or rec["t"] >= stop:
            continue
        begin, end = max(rec["t"], reached), min(rec["t"] + JUDGED_MS, stop)
        worn += max(end - begin, 0)
        reached = max(reached, end)
    return [worn, max(stop - start, 0)]


def stay_row(trace: Trace, frames: list) -> dict:
    """What round 12 changed: melee who stay on Halion, his health early on, the last waves, Light inside."""
    spans, until = phase_spans(trace), standing_until(trace)
    second, third = spans.get("2"), spans.get("3")
    ends = second[0] if second else rs.pull_end(trace)
    waves = [wave for wave in ember_waves(trace) if wave["came"] < ends]
    duties = rs.values_by_bot(trace, DUTY_KEY)
    clipped = [{**wave, "last": min(wave["last"], ends)} for wave in waves]
    seen = frame_at(frames, ends) if second else None
    tanks = [death["t"] for death in combat_deaths(trace)
             if LEFT_ALONE_MS <= death["t"] < BERSERK_MS
             and trace.role(death.get("g")) == "tank"
             and rs.value_at(duties.get(death.get("g"), []), death["t"] - 1) == EMBER_TANK]
    fell = frame_at(frames, tanks[0] - 1) if tanks else None
    return {
        "aim": melee_aim(trace, frames, clipped),
        "clear": pile_clear(trace, frames, clipped),
        "splash": splashed(trace, frames, ends) / max(len(waves), 1) if waves else None,
        "lives": [life for wave in waves for life in wave["lives"]],
        "old": any(wave["last"] - wave["came"] > EMBER_OLD_MS for wave in clipped),
        "at75": sum(trace.entries.get(guid) == LIVING_EMBER and row[rs.SNAP_HEALTH] > 0 for guid, row in seen[1].items())
        if seen else None,
        "second": second[0] if second else None,
        "health": {when: dragon_health(trace, frames, when) for when in HEALTH_AT if rs.pull_end(trace) >= when},
        "turned": on_no_tank(trace, frames, 0, FIRST_HOLD_MS),
        "paces": [late_pace(trace, frames, span) for span in LATE_PACES] if third else [None, None],
        "embertank": fell is not None and fell[2] >= RAID_UP,
        "reached": rs.pull_end(trace) >= LEFT_FROM_MS,
        "left": max((int(value) for value, _, _ in rs.steps(trace, LEFT_KEY) if value.isdigit()), default=0),
        "light": judged_ms(trace, third[0], min(third[1], until)) if third and until > third[0] else [0, 0],
    }


def stay_lines(rows: list[dict]) -> list[str]:
    """`stay_row` over pulls, each figure with its aim and what it was before round 12."""
    def middle(values: list, shape: str) -> str:
        known = [value for value in values if value is not None]
        return shape.format(statistics.median(known)) if known else "-"

    aim, of = (sum(row["aim"][index] for row in rows) for index in (0, 1))
    clear, looks = (sum(row["clear"][index] for row in rows) for index in (0, 1))
    lives = [life for row in rows for life in row["lives"]]
    second = [row["second"] for row in rows if row["second"] is not None]
    both = [row["paces"] for row in rows if None not in row["paces"]]
    paces = [sum(pull[index][0] for pull in both) * 1000 / max(sum(pull[index][1] for pull in both), 1) for index in (0, 1)]
    worn, watched = (sum(row["light"][index] for row in rows) for index in (0, 1))
    turned = [row["turned"] for row in rows if row["turned"]]
    reached = total_of(rows, "reached")

    def minute(when: float) -> str:
        return f"{int(when) // 60_000}:{int(when) // 1000 % 60:02}"

    return [f"melee with Halion as target while Embers of phase one live: {aim / max(of, 1):.0%}; damage on Embers by those "
            "with another target " + middle([None if row["splash"] is None else row["splash"] / 1000 for row in rows], "{:.0f}k")
            + " a wave" + STAY_WAS["aim"],
            "an Ember of phase one lived " + middle([life / 1000 for life in lives], "{:.1f} s")
            + f" (median, n {len(lives)}), one over {EMBER_OLD_MS // 1000} s before 75% in {total_of(rows, 'old')} of "
            f"{len(rows)} pulls; alive at 75% " + middle([row["at75"] for row in rows], "{:.0f}")
            + f" (median), over 8 in {sum((row['at75'] or 0) > 8 for row in rows)}; over {PILE_CLEAR_YD:.0f} yd from an "
            f"Inferno {clear / max(looks, 1):.0%} of their time"
            + STAY_WAS["lives"],
            "75% at " + (minute(statistics.median(second)) if second else "-") + "; his health at "
            + ", ".join(f"{minute(when)} " + middle([row["health"].get(when) for row in rows], "{:.1f}%") for when in HEALTH_AT)
            + STAY_WAS["health"],
            f"Halion on a healer or dealer in the first {FIRST_HOLD_MS // 1000} s: {sum(turned) / max(len(rows), 1) / 1000:.1f} s a "
            f"pull, over 2 s in {sum(span > 2000 for span in turned)} of {len(rows)}" + STAY_WAS["turned"],
            f"his health lost by 1000 s of a living dealer, {RAID_UP} or more up: {paces[0]:.1f}% from 6:00 to "
            f"6:40, {paces[1]:.1f}% from 7:20 on (n {len(both)}); "
            f"Embers left alone in {sum(row['left'] > 0 for row in rows)} of {reached} pulls that got there"
            + STAY_WAS["paces"],
            f"the Ember tank dead from 6:35 on, {RAID_UP} or more up: {total_of(rows, 'embertank')} of "
            f"{reached} pulls" + STAY_WAS["embertank"],
            f"the inside dragon judged with Light in phase three: {worn / max(watched, 1):.0%}" + STAY_WAS["light"]]


def takers(trace: Trace, frames: list, duties: dict, start: int) -> set[str]:
    """Who had Halion in the first 20 s after `start` though his tank had held him: "spare" for another tank, or the role."""
    out, held = set(), False
    for when, rows, up in frames:
        halion = next((row for guid, row in rows.items() if trace.entries.get(guid) == HALION), None)
        if not start <= when <= start + TURNS_MS or up < RAID_UP or halion is None or not is_player(halion[rs.SNAP_TARGET]):
            continue
        guid = halion[rs.SNAP_TARGET]
        if rs.value_at(duties.get(guid, []), when) == PHYSICAL_TANK:
            held = True
        elif trace.role(guid) != "tank":
            out.add("heal" if trace.role(guid) == "heal" else "dealer")
        elif held:
            out.add("spare")
    return out


def patch_stays(trace: Trace, frames: list) -> list[int]:
    """Stays of a carrier in the patch he left inside, while beams fire or 5 s before: those of 4 ticks or more, those
    he died in, and all."""
    volleys = [(start, stop) for value, start, stop in rs.steps(trace, CUTTER_KEY) if value == "1"]
    ended = {guid: [stop for _, stop in held] for guid, held in rs.aura_spans(trace, CONSUMPTION).items()}
    ticks: dict[int, list[list[int]]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("sp") in SNARES and rec.get("d") in ended:
            runs = ticks[rec["d"]]
            if runs and rec["t"] - runs[-1][-1] < PATCH_GAP_MS:
                runs[-1].append(rec["t"])
            else:
                runs.append([rec["t"]])
    out = [0, 0, 0]
    for guid, runs in ticks.items():
        for run in runs:
            seen = frame_at(frames, run[0])
            if (not seen or seen[2] < RAID_UP or not any(abs(run[0] - stop) < PATCH_OWN_MS for stop in ended[guid])
                    or not any(start - PATCH_SOON_MS < run[0] < stop for start, stop in volleys)):
                continue
            out[0] += len(run) >= PATCH_LONG
            out[1] += any(death.get("g") == guid and run[0] <= death["t"] <= run[-1] + RESTED_MS
                          for death in combat_deaths(trace))
            out[2] += 1
    return out


def taken_row(trace: Trace, frames: list) -> dict:
    """What round 14 changed: who takes Halion off his tank, patches under beams, walks past a mouth, dealers inside."""
    third, deaths = phase_spans(trace).get("3"), combat_deaths(trace)
    duties, walks = rs.values_by_bot(trace, DUTY_KEY), rs.values_by_bot(trace, WALK_KEY)
    woke = third[0] if third else None
    tracks = dragon_tracks(trace)

    def on_a_tank(death: dict) -> bool:
        track = tracks.get(DRAGONS.get(trace.entries.get(death.get("killer"))), [])
        index = bisect.bisect_left([when for when, _ in track], death["t"]) - 1
        return index >= 0 and trace.role(track[index][1][rs.SNAP_TARGET]) == "tank"

    cleaved = [death for death in deaths if (killing_blow(death) or [0, 0, 0])[2] == CLEAVE and death["t"] < BERSERK_MS
               and trace.role(death.get("g")) != "tank" and on_a_tank(death)]
    seen = frame_at(frames, woke + INSIDE_AT_MS) if third else None
    return {
        "opened": takers(trace, frames, duties, 0),
        "woke": takers(trace, frames, duties, woke) if third else None,
        "slain": sum(woke <= death["t"] <= woke + TURNS_MS and trace.role(death.get("g")) != "tank"
                     and trace.entries.get(death.get("killer")) == HALION and (killing_blow(death) or [0, 0, 1])[2] == 0
                     for death in deaths) if third else 0,
        "stays": patch_stays(trace, frames),
        "walked": sum(rs.value_at(walks.get(death["g"], []), death["t"] - 1) in WALKED for death in cleaved),
        "inside": sum(rs.value_at(spans, seen[0]) == INSIDE_DAMAGE for spans in duties.values())
        if seen and seen[2] >= RAID_UP else None,
    }


def left_row(trace: Trace, frames: list) -> dict:
    """What round 15 changed after 50%: when the dealers left the inside dragon, what still landed after them, whom a
    paladin tank saved, and how long tanks of each class held each dragon."""
    third = phase_spans(trace).get("3")
    out = {"third": bool(third), "soon": False, "left": [], "jumps": 0,
           "saved": sum(rec.get("sp") == RIGHTEOUS_DEFENSE for rec in trace.of("cast")), "held": {}}
    if not third:
        return out
    gone = {guid: when for when, guid, value in crossings(trace) if value == PHYSICAL and trace.role(guid) in ("melee", "ranged")
            and third[0] <= when <= third[0] + TURNS_MS}
    out["left"] = [when - third[0] for when in gone.values()]
    falls = collections.defaultdict(list)
    for death in combat_deaths(trace):
        falls[death.get("g")].append(death["t"])
    dealt: dict[int, int] = {}
    for (when, seen, up), after in zip(frames, frames[1:]):
        if not third[0] <= when < BERSERK_MS or up < RAID_UP:
            continue
        for guid, row in seen.items():
            if guid in gone and len(row) > SNAP_DEALT:
                out["jumps"] += (gone[guid] <= when <= gone[guid] + LEFT_TICKS_MS
                                 and row[SNAP_DEALT] - dealt.get(guid, row[SNAP_DEALT]) >= LEFT_JUMP)
                dealt[guid] = row[SNAP_DEALT]
            held, realm = row[rs.SNAP_TARGET], DRAGONS.get(trace.entries.get(guid))
            if not realm or trace.role(held) == "heal":
                continue
            if trace.role(held) != "tank":
                out["soon"] = out["soon"] or (realm == PHYSICAL and is_player(held) and when <= third[0] + LEFT_SOON_MS)
                continue
            count = out["held"].setdefault((realm, trace.classes.get(held)), [0, 0])
            count[0] += any(when < fell <= after[0] for fell in falls[held])
            count[1] += min(after[0] - when, rs.SNAP_GAP_MS)
    return out


def cross_row(trace: Trace, frames: list) -> dict:
    """What round 17 changed: how long both outside healers crossed at once under a meteor in phase three, the tanks of
    Halion who died in that state and in all, and whom meteors and their flames killed with the raid up."""
    burnt = [death for death in strong_deaths(trace, frames)
             if (killing_blow(death) or [0, 0, 0])[2] in (*METEOR_HITS, *FLAME_HITS)]
    out = {"crossing": 0, "held": 0, "fell": 0, "falls": 0, "burnt": len(burnt),
           "healers": sum(trace.role(death.get("g")) == "heal" for death in burnt)}
    third = phase_spans(trace).get("3")
    if not third:
        return out
    realms, walks = Realms(trace), rs.values_by_bot(trace, WALK_KEY)
    healers = [guid for guid in roster_guids(trace) if trace.role(guid) == "heal"]
    seen_as: list[tuple[int, int, bool]] = []
    for (when, seen, up), after in zip(frames, frames[1:]):
        if not third[0] <= when < BERSERK_MS or up < RAID_UP:
            continue
        holder = next((row[rs.SNAP_TARGET] for guid, row in seen.items() if trace.entries.get(guid) == HALION), 0)
        if trace.role(holder) != "tank":
            continue
        outside = [guid for guid in healers if guid in seen and seen[guid][rs.SNAP_HEALTH] > 0
                   and realms.at(guid, when) == PHYSICAL]
        both = len(outside) > 1 and all(rs.value_at(walks.get(guid, []), when) == "cross" and seen[guid][SNAP_MOVING]
                                        for guid in outside)
        span = min(after[0] - when, rs.SNAP_GAP_MS)
        out["held"] += span
        out["crossing"] += both * span
        seen_as.append((when, holder, both))
    for death in strong_deaths(trace, frames):
        last = [both for when, holder, both in seen_as if holder == death.get("g")
                and death["t"] - CROSS_LOOK_MS <= when < death["t"]]
        out["falls"] += bool(last)
        out["fell"] += bool(last) and 2 * sum(last) >= len(last)
    return out


def cross_lines(rows: list[dict]) -> list[str]:
    """`cross_row` over pulls, each figure with its aim and what it was before round 17."""
    return [f"both outside healers crossing at once after 50%, {RAID_UP} or more up: "
            f"{total_of(rows, 'crossing') / max(total_of(rows, 'held'), 1):.1%} of the time a tank held Halion; "
            f"{total_of(rows, 'fell')} of his {total_of(rows, 'falls')} dead tanks fell then" + CROSS_WAS["crossing"],
            f"killed by a meteor or its flames, {RAID_UP} or more up: {total_of(rows, 'burnt')}, "
            f"{total_of(rows, 'healers')} of them healers" + CROSS_WAS["burnt"]]


def left_lines(rows: list[dict]) -> list[str]:
    """`left_row` over pulls, each figure with its aim and what it was before round 15."""
    left = [when for row in rows for when in row["left"]]
    held, either = (collections.defaultdict(lambda: [0, 0]) for _ in range(2))
    for row in rows:
        for key, (fell, span) in row["held"].items():
            for count in (held[key], either[key[0]]):
                count[0] += fell
                count[1] += span
    thirds = max(total_of(rows, "third"), 1)
    return [f"after 50%: a dealer had Halion in the first {LEFT_SOON_MS // 1000} s in {total_of(rows, 'soon')} of {thirds} pulls; "
            "the dealers who left did so at " + (f"{statistics.median(left) / 1000:.1f} s" if left else "-")
            + f" (median, n {len(left)}), and {total_of(rows, 'jumps')} dealt {LEFT_JUMP // 1000}k or more in one tick within "
            f"{LEFT_TICKS_MS // 1000} s of it" + LEFT_WAS["left"],
            f"Righteous Defense: {total_of(rows, 'saved')} casts" + LEFT_WAS["saved"],
            f"tanks lost a minute of holding a dragon after 50%, {RAID_UP} or more up: "
            + ", ".join(f"{realm} {TANK_CLASSES.get(kind, "other")} {fell * 60_000 / max(span, 1):.2f} (n {fell})"
                        for (realm, kind), (fell, span) in sorted(held.items(), key=str)) + LEFT_WAS["held"],
            "the same over all tanks: "
            + ", ".join(f"{realm} {fell * 60_000 / max(span, 1):.2f} (n {fell})"
                        for realm, (fell, span) in sorted(either.items())) + LEFT_WAS["either"]]


def taken_lines(rows: list[dict]) -> list[str]:
    """`taken_row` over pulls, each figure with its aim and what it was before round 14."""
    woke = [row["woke"] for row in rows if row["woke"] is not None]
    long, died, stays = (sum(row["stays"][index] for row in rows) for index in range(3))
    inside = [row["inside"] for row in rows if row["inside"] is not None]
    return [f"another tank took Halion off his tank in the first {TURNS_MS // 1000} s: "
            f"{sum('spare' in row['opened'] for row in rows)} of {len(rows)} pulls, after 50% "
            f"{sum('spare' in took for took in woke)} of {len(woke)}; a healer had him there in "
            f"{sum('heal' in took for took in woke)}, a dealer in {sum('dealer' in took for took in woke)}, "
            f"{total_of(rows, 'slain')} killed by his swings" + TAKEN_WAS["took"],
            f"carriers in their own patch under beams or {PATCH_SOON_MS // 1000} s before: {long} of {stays} stays of "
            f"{PATCH_LONG} ticks or more, {died} dead" + TAKEN_WAS["stays"],
            f"killed by a Cleave with a tank holding him, on a walk to a place: {total_of(rows, 'walked')}"
            + TAKEN_WAS["walked"],
            "damage dealers planned inside after 50%: " + (f"{statistics.median(inside):.0f}" if inside else "-")
            + " (median)" + TAKEN_WAS["inside"]]


def ahead_span(trace: Trace) -> tuple[int, int] | None:
    """From the first way in at 75% on, on heroic: before it and on normal no heal is cast ahead."""
    second = phase_spans(trace).get("2")
    return (second[0], rs.pull_end(trace)) if second and live(trace) else None


def ahead_blow(trace: Trace, rec: dict) -> bool:
    return trace.entries.get(rec.get("s")) in DRAGONS or trace.entries.get(rec.get("s")) == LIVING_INFERNO


RAID_WAS = {"infernos": "; aim 90% in phase 3, was 81% and 89%, 88% and 85%, before that 85% and 95%; back out under 85%",
            "loose": "; aim 0.1 a minute, was 0.1, 0.5, 0.18 and 2.0, before that 0.2, 0.6, 0.34 and 7.8",
            "circling": "; aim 0.5, was 0.0",
            "struck": "; aim 0.1, was 0.0, before that 0.5",
            "late": "; aim only under a falling meteor, was 0 of 30, before that 10 of 30",
            "alone": "; aim none, back out over 2 of 30, was 0 of 30, before that 6 of 30",
            "carriers": "; aim 5% dead, was 5% and 6%, before that 7%; held 7% and 11%, back out over 12%",
            "early75": "; aim 8 in 10, back out under 6 in 10, was 17 of 60",
            "burned": "; aim 18 alive 30 s into it, was 0.177%, 0.175%",
            "entry": "; was 0 of 30, 14.2 s and 32.1 s, 3.4 s; aim 32 s, 15 s and 17 s, back out over 6 s for the healer",
            "left": "; aim none, was 2 of 30; aim 3:50, back out over 3:57, was 3:52, before that 4:08"}
LAST_PHASE_WAS = {"deaths": "; aim 1.7 in phase 3, back out over 2.8, was 2.44 and 2.77, before that 1.91; 12 and 8, 0",
                  "groups": "; aim 5 for Circle of Healing, was 7.4, 6.1, 7.3, 7.6",
                  "waves": "; aim 5 of them, was 10 of 109 and 17 of 101; 26 s, 7 and 9, 4 and 2",
                  "at75": "; aim 1:55, was 1:58.4, before that 1:54.9",
                  "mana": "; aim 30%, was 30% and 3 pulls",
                  "tank": "; back out over 9 of 30, was 8 of 25 and 8 of 30, before that 3 of 27"}
RACE_WAS = {"held": "; was 0 s and 0 s, before that 109 s",
            "redirects": "; aim 90%, was 100% and 13.9",
            "armor": "; aim 85%, was 81% and 73%, 80% and 72%, before that 79% and 69%",
            "embers": "; aim 1.45 in phase 3, back out over 1.50, was 1.54 and 1.39, 1.46 and 1.43",
            "left": "; aim all dead, was 0.2%, 0.6%, 0.9%, 1.0%, 2.7%, 4.7%"}
GUARD_WAS = {"bursts": "; aim a tank lost in 40 of 60 pulls, back out over 48, was 38, 164 and 47",
             "cleaved": "; aim 38 in 60 pulls, was 49, before that 36",
             "grown": "; aim 0.5%, was 1.8% and 1.9%",
             "externals": "; aim 25%, was 31% and 27%, before that 50%",
             "sacrificed": "; aim none, was 3 of 67 and 3 of 70"}
BALANCE_WAS = {"far": "; aim 6%, back out at 12% or more, was 12.8% and 10 of 44, before that 19.9% and 10 of 41",
               "eased": "; aim 9 s and 150 s, back out over 73 s or over 280 s inside, was 9 s and 3 s",
               "waves": "; aim 6% and 5 in 30 pulls, back out over 20%, was 20% (n 221), 215 of 285, 23 in 60 pulls",
               "shots": "; aim 75%, back out at 48% or less, was 48% and 17%; aim 80% for the pull, back out under 50%",
               "relief": "; aim 5.5 s, back out over 10 dead in 60 pulls, was 8.1 s (n 27) and 8",
               "carriers": "; aim 7%, back out over 15%, was 15% (n 146) and 16%"}
STAY_WAS = {"aim": "; aim 80%, was 8%; back out under 1100k, was 1425k, before that 1119k to 1247k",
            "lives": "; back out over 6 in 60 pulls or over 8 alive, was 18.0 s, 6 of 60, 1, before that 16 s, 3 of 90, 6",
            "health": "; aim 1:39, 94%, 84%, 73.5%, 47%, back out over 86%, 76% or 48.5% at the last three, was 1:49, 94.8%, "
                      "85.4%, 74.9%, 47.6%",
            "turned": "; back out over 0.4 s, was 0.1 s",
            "paces": "; aim a tenth more from 7:20 on, was 10.4% and 11.3%, before that 10.9% and 11.3%",
            "embertank": "; stand-ins not counted; back out over 1 in 10, was 1 of 59",
            "light": "; aim 90%, was 7%"}
TAKEN_WAS = {"took": "; aim 0, 0, 2, 18 and 6 in 60 pulls, back out at 8, 22, 10, 30 and 11, was 0, 0, 5, 30 and 16, before that 8, 22, "
                     "10, 18 and 11",
             "stays": "; aim 4 and 5 in 60 pulls, back out at 29 and 17, was 4 of 296 and 5, before that 29 of 304 and 17",
             "walked": "; aim 5 in 60 pulls, back out at 20, was 7, before that 24",
             "inside": "; aim 7, was 7, before that 6"}
WEAK_WAS = {("1", PHYSICAL): "; no aim, was 82% on a paladin and 94% on a warrior",
            ("2", TWILIGHT): "; aim 80% on a death knight, back out under 50%, was 0%",
            ("3", PHYSICAL): "; aim 85% on a paladin and 79% on a warrior, back out under 70% or 72%, was 61% and 79%",
            ("3", TWILIGHT): "; no aim, was 0% on a death knight, 61% on a paladin and 97% on a warrior"}
LEFT_WAS = {"left": "; aim 8 in 60 pulls, 5 s and 4, back out at 20 pulls or over 7 s, was 20, 3.6 s and 20, before that 13, 3.3 s "
                    "and 8",
            "saved": "; aim 10 in 60 pulls, was none",
            "either": "; aim 0.17 outside, back out over 0.22, was 0.20 and 0.05, before that 0.28 and 0.08",
            "held": "; no aim, was 0.23 for a paladin and 0.36 for a warrior outside, 0.00 and 0.12 inside"}
CROSS_WAS = {"crossing": "; aim under 2% and 5 in 60 pulls, back out at 5% or 10, was 6.3% and 13 of 40",
             "burnt": "; aim 25 and 3 in 60 pulls, back out over 45 or at 7, was 36 and 3"}
AHEAD_WAS = {"bursts": "was 11 of 30 pulls, 16 deaths, 8 with one under way",
             "kills": "aim 24 of 30, was 8 of 30, before that 0 of 30",
             "under": "was 64%",
             "mana": "was 71% and 64%, no aim",
             "lost": "was 5.00 and 1.09"}
AHEAD = Judge(slug="hal", title="HEALS AHEAD", pulls=r"724_\d+_halion_\d+\.ndjson",
              blows="the dragons' and Infernos' hits of 8k or more on a tank", span=ahead_span, blow=ahead_blow,
              marks=(60, 120), was=AHEAD_WAS, own=figure_row, lines=figure_lines)


def ahead_row(trace: Trace) -> dict | None:
    return judged_row(trace, AHEAD)


def show_ahead(trace: Trace) -> None:
    if live(trace):
        show_judged(trace, AHEAD)


SECTIONS = (
    ("clock", "damage per phase and realm, adds' share, time lost at the two changes", show_clock),
    ("phases", "physical realm, twilight realm, both at once", show_phases),
    ("tanks", "who held each dragon, swing sizes, lowest health, cooldowns", show_tanks),
    ("cones", "Cleaves and breaths on others: who held him; how far each dragon left home", show_cones),
    ("opening", "whom Halion was on in the first seconds, each area taunt, who followed the tank in", show_opening),
    ("falls", "each tank who fell with a dragon on him: last hits, cooldowns left, whom it took next", show_falls),
    ("meteors", "each marker: on whom, whom it hit, whom the flames burned", show_meteors),
    ("adds", "adds left at each meteor, how long each wave lived, Ember health, Death Grips", show_adds),
    ("carriers", "each Combustion and Consumption: slot, stacks, dispel, who was near, who was slowed", show_carriers),
    ("realms", "who crossed and when, and who never stood in the realm it was given", show_realms),
    ("cutter", "each Twilight Cutter: whom it hit, what they did, turns for nothing", show_cutter),
    ("covers", "Heroism, raid covers, externals, auras, Hand of Freedom", show_covers),
    ("holds", "damage and cooldowns held back, and how the living bots spent their steps", show_holds),
    ("corporeality", "the step in both realms: time at each, every change", show_corporeality),
    ("deaths", "what killed the raid and when, by phase and realm", show_deaths),
    ("ahead", "heals ahead, spikes and the figures heroic rounds are judged by", show_ahead),
    ("guide", "the settled tactics, each pass or FAIL, until half the raid is dead", show_guide),
    ("cheats", "the cheat keys that fired, none is expected", show_cheats),
)

SUMMARY = ("clock", "cones", "falls", "adds", "deaths")


def main() -> int:
    if "--window" in sys.argv:
        return judged_window(AHEAD, ahead_row, sys.argv[1:])
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
