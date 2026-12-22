#!/usr/bin/env python3
"""Score a Twin Val'kyr pull from a RaidObs trace: deaths, specials, stack, essences, Touch, Pact, orbs, cover, tanks,
reach, targets.

    val_kyr_twins.py <file>             every section
    val_kyr_twins.py <file> --summary   the banner, --deaths and --specials
    val_kyr_twins.py <file> --deaths    every death with the bot's job and where it stood, then counts by
                                        mechanic and job
    val_kyr_twins.py <file> --specials  every Vortex and Pact: the raid's colour and camp before and after, who
                                        swapped, the soakers' walk out and back, the camp move
    val_kyr_twins.py <file> --stack     how tight the stack held, each bot's time on its stand, the soak jobs, the
                                        wall slot's apart
    val_kyr_twins.py <file> --essence   time without an essence, swaps by reason, each essence click's reach, who
                                        ate each Vortex, how fast the raid swapped back and got to its stand
    val_kyr_twins.py <file> --touch     every Touch: how long it stayed up, what it cost the raid, the touched
                                        bot's clicks
    val_kyr_twins.py <file> --pact      every Twin's Pact: shield, break, kicks, outcome, the raid's answer, duty, lust
    val_kyr_twins.py <file> --orbs      Unleashed hits taken or absorbed, each blast by job, soak-colour orbs on the
                                        stack against those soaked, by the side they came from, raid-colour orbs the
                                        stack caught, Powering Up and Empowered
    val_kyr_twins.py <file> --cover     each window the soakers left the stack uncovered (`tv.cover`), the Aura
                                        Mastery and Divine Sacrifice casts in it, the harmful blasts on the stack
    val_kyr_twins.py <file> --tanks     who each twin hit, taunts, where the twins stood, who she took first, when
                                        each warrior or druid tank took its stance or bear form
    val_kyr_twins.py <file> --reach     how much of the held time each twin and either twin is in the stack melee's
                                        reach, how far each hovers off the stack, the tanks' steps that bring one
                                        back (`tv.step`) and how long each took
    val_kyr_twins.py <file> --targets   how long each DPS bot hit the twin its rule sends it to
    val_kyr_twins.py --window <report>...  --reach over every pull a window report lists, by composition, with
                                        the kill times from the engage

Ids are listed for 10N, 25N, 10H and 25H: the Spell constructor remaps every cast to the map's
difficulty, so rows carry that difficulty's id. Interrupts, taunts and lust are matched by the spell
record's name instead, which covers every rank, the felhunter's Spell Lock and both factions' lust.

What the generic views miss here, and what this reads instead:

- **An essence taken before the trace opened has no apply row.** Aura rows start with the session
  and the raid picks its colours before the pull. A bot's first essence removal names the colour it
  held until then. A bot with no essence row at all is placed by the Surges, which skip a holder of
  their own colour's essence (`ExcludeTargetAuraSpell`), so a bot hit by one Surge only holds the
  other colour.
- **Creature auras and heals are never recorded**, so the Pact shields exist only as `tv.shield`,
  and a Pact that went through shows as a jump in the twins' shared health.
- **Touch rows carry the full amount.** The script deals the damage from before absorbs, so `ab` on a
  Touch row is shield spent, not damage prevented.
- **`tv.interrupt` is a per-bot change-only latch.** Every living bot restates it in each Pact's
  unshielded window, `none` without a ready kick, but a dead bot never does, so a bot's duty is cut
  at its death. Duty is only read inside a Pact's unshielded window.
- **A lone tank sends every DPS bot to Fjola** outside a Pact. The reader takes a `tv.tank` of `both`
  for that, so a lone human tank goes unnoticed.
- **A bot's job and spot ride on `tv.stand`** as `role:x,y`: the deal runs over the group in guid
  order, which the trace can't replay. A human has none.
- **An orb's blast is its `dmg` rows**: the orb casts Unleashed on itself, so every row of one blast
  names the orb as its source. A blast that reached nobody leaves no row.
- **Vortexes and Pacts come from cast rows**, so a twin RaidObs never watched drops out of both. The
  banner names such a twin.
"""
from __future__ import annotations

import argparse
import bisect
import collections
import math
import pathlib
import re
import statistics
import sys
from concurrent.futures import ProcessPoolExecutor

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from raidobs.cli import run_sections  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.geometry import anchor, dist2, frames, guids_of_entry, radius  # noqa: E402
from raidobs.paths import LOG_ROOT  # noqa: E402
from raidobs.probes import emitted_keys, holder_spans, latch_spans, silent_keys  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, notes, own_blow, roster_guids  # noqa: E402
from raidobs.validity import DIFFICULTY  # noqa: E402

ENCOUNTER = "val-kyr-twins"

NPC_FJOLA = 34497
NPC_EYDIS = 34496
NPC_CONCENTRATED_LIGHT = 34630
NPC_CONCENTRATED_DARK = 34628

LIGHT = "light"
DARK = "dark"
NONE = "none"
UNKNOWN = "?"

# 10N, 25N, 10H, 25H
LIGHT_ESSENCE = (65686, 67222, 67223, 67224)
DARK_ESSENCE = (65684, 67176, 67177, 67178)
LIGHT_SURGE = (65767, 67274, 67275, 67276)
DARK_SURGE = (65769, 67265, 67266, 67267)
LIGHT_VORTEX = (66046, 67206, 67207, 67208)
DARK_VORTEX = (66058, 67182, 67183, 67184)
LIGHT_VORTEX_DAMAGE = (66048, 67203, 67204, 67205)
DARK_VORTEX_DAMAGE = (66059, 67155, 67156, 67157)
LIGHT_TOUCH = (65950, 67296, 67297, 67298)
DARK_TOUCH = (66001, 67281, 67282, 67283)
LIGHT_PACT = (65876, 67306, 67307, 67308)
DARK_PACT = (65875, 67303, 67304, 67305)
UNLEASHED_LIGHT = (65795, 67238, 67239, 67240)
UNLEASHED_DARK = (65808, 67172, 67173, 67174)
POWERING_UP = (67590, 67602, 67603, 67604)
EMPOWERED_LIGHT = (65748, 67216, 67217, 67218)
EMPOWERED_DARK = (65724, 67213, 67214, 67215)
AURA_MASTERY = 31821
DIVINE_SACRIFICE = 64205
DIVINE_GUARDIAN = 70940
TANK_FORMS = {71: "Defensive Stance", 5487: "Bear Form", 9634: "Dire Bear Form"}


def by_colour(light, dark) -> dict[int, str]:
    return {**{spell: LIGHT for spell in light}, **{spell: DARK for spell in dark}}


ESSENCE = by_colour(LIGHT_ESSENCE, DARK_ESSENCE)
SURGE = by_colour(LIGHT_SURGE, DARK_SURGE)
VORTEX = by_colour(LIGHT_VORTEX, DARK_VORTEX)
VORTEX_DAMAGE = by_colour(LIGHT_VORTEX_DAMAGE, DARK_VORTEX_DAMAGE)
TOUCH = by_colour(LIGHT_TOUCH, DARK_TOUCH)
PACT = by_colour(LIGHT_PACT, DARK_PACT)
UNLEASHED = by_colour(UNLEASHED_LIGHT, UNLEASHED_DARK)
EMPOWERED = by_colour(EMPOWERED_LIGHT, EMPOWERED_DARK)
ORB_COLOUR = {NPC_CONCENTRATED_LIGHT: LIGHT, NPC_CONCENTRATED_DARK: DARK}

# tv.shield and tv.raid are a TwinColour, tv.camp a TwinCamp, each written as its raw number
COLOUR_CODE = {"1": LIGHT, "2": DARK}
SHIELD_CODE = {LIGHT: "1", DARK: "2"}
CAMP_CODE = {"0": "staging", "1": LIGHT, "2": DARK}

INTERRUPT_NAMES = {"kick", "pummel", "shield bash", "counterspell", "wind shear", "mind freeze",
                   "spell lock"}
TAUNT_NAMES = {"taunt", "growl", "hand of reckoning", "dark command"}
LUST_NAMES = {"bloodlust", "heroism"}

ORB_DODGE = "twin valkyr dodge orb"

ARENA_CENTER = anchor("ARENA_CENTER")
PORTALS = {
    LIGHT: ((541.021118, 117.262932, 395.314819), (586.200562, 162.145523, 394.626129)),
    DARK: ((586.060242, 117.514809, 394.314026), (541.602112, 161.879837, 394.587952)),
}
ORB_TRIGGER_YD = radius("TWIN_ORB_TRIGGER_RADIUS")
ORB_BLAST_YD = radius("TWIN_ORB_BLAST_RADIUS")
SOAK_THREAT_YD = radius("TWIN_SOAK_THREAT")
WALL_ENTRY_YD = radius("TWIN_SOAK_WALL_FIRST")
TANK_LINE_YD = radius("TWIN_STACK_IN") + radius("TWIN_TANK_OUT")
# TWIN_STAND_UNPARK: a bot this close to its stand doesn't walk back
STAND_YD = radius("TWIN_STAND_UNPARK")
TIGHT_YD = radius("TWIN_STAND_PARK")
# a melee bot picks no twin farther than this off its stand
STACK_REACH_YD = radius("TWIN_STACK_MELEE_REACH")
# Unit::GetMeleeRange, in 3D: the twins' combat reach 9, a player's 1.5 and 4/3
MELEE_REACH_YD = 9 + 1.5 + 4 / 3
# the baseline before the tanks stepped was read with this ground distance
FLAT_REACH_YD = 12.0

# heroic casts in 6 s; the cast row's own ct wins when it has one
VORTEX_CAST_MS = 8000
VORTEX_CHANNEL_MS = 5000
VORTEX_SLACK_MS = 1000
PACT_CAST_MS = 15000
# a Pact gone from the casting column a second short of its cast time was cut, not finished
PACT_EARLY_MS = 1000
# the shield and the Pact go out in one call, but tv.shield is read on a bot's tick
SHIELD_LEAD_MS = 1000
# Pact heals 20% (normal) or 50% (heroic); raid damage never lifts shared health this far in 2 s
HEAL_JUMP_PCT = 5.0
HEAL_LOOK_MS = 2000
# the strip is written at once and the essence replacing it on the next update, a tick apart
SWAP_TICK_MS = 250
# an essence taken this close to a Touch dropping is the swap that ended it
SWAP_MATCH_MS = 500
TOUCH_DURATION_MS = 20000
EMPOWERED_MS = 20000
AURA_MASTERY_MS = 6000
DIVINE_GUARDIAN_MS = 6000
COVER_SCHOOL = {LIGHT: "fire", DARK: "shadow"}
# one application can reach the aura hook twice in a tick
DUPLICATE_AURA_MS = 100
# one snapshot gap longer than this is a hole in the trace, not time spent anywhere
MAX_STEP_MS = 2000
START = -(1 << 62)
MOVE_GRACE_MS = 10000
LATCH_MS = 1500
AFTER_SPECIAL_MS = 15000
SOAK_LATE_MS = 1500
DEATHS_LISTED = 12

SILENT_WHY = {
    "tv.shield": "no twin helper ran with a bot on this map (the value restates on every trace open)",
    "tv.interrupt": "written by every living bot while a twin casts an unshielded Pact, so no shield broke",
    "tv.orb": "written only when a bot looks for a dodge spot",
    "tv.tank": "no bot held a tank role",
    "tv.nitro": "written only when a bot spends Nitro Boosts on a Vortex walk",
    "tv.wait": "written only by a bot walking to a portal or back to its stand",
    "tv.soak": "written only when a soaker takes an orb heading at the stack",
    "tv.step": "written by a bot tank on its walk, so no bot tanked or the build predates the step",
}


def pull_end(trace: Trace) -> int:
    ends = trace.of("end")
    if ends:
        return ends[-1]["t"]
    return trace.records[-1].get("t", 0) if trace.records else 0


def engage_at(trace: Trace) -> int:
    """When the twins engaged. A trace the summon opened carries a later `pull` row renamed to them;
    any other starts at the engage."""
    return next((rec["t"] for rec in trace.of("pull") if rec.get("src") == "rename"), 0)


def named(trace: Trace, spell, names: set[str]) -> bool:
    return trace.spells.get(spell, "").lower() in names


def share(part: float, whole: float) -> str:
    return f"{part * 100.0 / whole:.1f}%" if whole else "-"


def median_s(values) -> str:
    values = list(values)
    return f"{statistics.median(values) / 1000:.1f}s" if values else "-"


class Samples:
    """Every snapshot row by guid, so a view can ask for a row at a time without rescanning."""

    def __init__(self, trace: Trace):
        self.stamps: list[int] = []
        self.rows: dict[int, tuple[list[int], list[list]]] = {}
        for snap in frames(trace):
            when = snap["t"]
            self.stamps.append(when)
            for row in snap.get("u", []):
                stamps, rows = self.rows.setdefault(row[0], ([], []))
                stamps.append(when)
                rows.append(row)

    def row(self, guid: int, when: int):
        """The guid's last row at or before `when`, or None."""
        found = self.rows.get(guid)
        if not found:
            return None
        index = bisect.bisect_right(found[0], when)
        return found[1][index - 1] if index else None

    def exact(self, guid: int, when: int):
        """The guid's row in the snapshot taken at `when`, None when that one missed it. A despawned
        twin's last row would otherwise stand in for every sample after it."""
        found = self.rows.get(guid)
        if not found:
            return None
        index = bisect.bisect_right(found[0], when)
        return found[1][index - 1] if index and found[0][index - 1] == when else None

    def track(self, guid: int, low: int, high: int) -> list[tuple[int, list]]:
        """`(t, row)` for each of the guid's rows with `low <= t <= high`."""
        found = self.rows.get(guid)
        if not found:
            return []
        start = bisect.bisect_left(found[0], low)
        stop = bisect.bisect_right(found[0], high)
        return list(zip(found[0][start:stop], found[1][start:stop]))

    def steps(self, low: int, high: int):
        """`(t, weight)` per snapshot in `[low, high)`, weighted by the gap to the next one."""
        for index, when in enumerate(self.stamps):
            if when < low or when >= high:
                continue
            nxt = self.stamps[index + 1] if index + 1 < len(self.stamps) else when
            yield when, min(nxt - when, MAX_STEP_MS)


def twin_guids(trace: Trace, samples: Samples) -> dict[str, int | None]:
    """Fjola and Eydis, each the guid of her entry sampled most. Every attempt summons a fresh pair,
    so an earlier one can sit in the pre-roll."""
    out: dict[str, int | None] = {}
    for name, entry in (("fjola", NPC_FJOLA), ("eydis", NPC_EYDIS)):
        seen = [(len(samples.rows.get(guid, ((), ()))[0]), -guid, guid)
                for guid in guids_of_entry(trace, entry)]
        out[name] = max(seen)[2] if seen else None
    return out


def note_track(trace: Trace, key: str) -> dict[int, tuple[list[int], list[str]]]:
    """Per bot, `(times, values)` of a per-bot key in record order."""
    out: dict[int, tuple[list[int], list[str]]] = {}
    for rec in notes(trace, key):
        times, values = out.setdefault(rec.get("g", 0), ([], []))
        times.append(rec["t"])
        values.append(str(rec.get("txt", "")))
    return out


def death_times(trace: Trace) -> dict[int, list[int]]:
    out: dict[int, list[int]] = collections.defaultdict(list)
    for rec in combat_deaths(trace):
        out[rec.get("g")].append(rec["t"])
    return out


def cut_at_death(spans: list[tuple[str, int, int]], deaths: list[int]) -> list[tuple[str, int, int]]:
    """Each span ended at the bot's first death after it opened. A dead bot never ticks, so its last
    note would otherwise run on through later windows."""
    out = []
    for value, low, high in spans:
        died = min((when for when in deaths if when >= low), default=None)
        out.append((value, low, high if died is None else min(high, died)))
    return out


def value_at(track, when: int):
    if not track:
        return None
    index = bisect.bisect_right(track[0], when)
    return track[1][index - 1] if index else None


def span_value(spans: list[tuple[str, int, int]], when: int, default=None):
    return next((value for value, low, high in spans if low <= when < high), default)


def essence_timelines(trace: Trace) -> dict[int, tuple[list[int], list[str]]]:
    """Per roster bot, `(times, colours)` at each change of the essence it held, from START.

    The colour held before the first row is the first row's own when that row is a removal, and none
    when it is an apply (a holder's strip would come first). A bot with no row never swapped, so the
    Surges place it for the whole pull, and nothing places a bot neither Surge touched: `?`.
    """
    events: dict[int, list[tuple[int, int, str]]] = collections.defaultdict(list)
    for rec in trace.of("aura"):
        colour = ESSENCE.get(rec.get("sp"))
        if colour:
            events[rec.get("d")].append((rec["t"], 0 if rec.get("r") else 1, colour))

    surged: dict[int, set[str]] = collections.defaultdict(set)
    for rec in trace.of("dmg"):
        colour = SURGE.get(rec.get("sp"))
        if colour and rec["t"] >= 0:
            surged[rec.get("d")].add(colour)

    out = {}
    for guid in roster_guids(trace):
        mine = sorted(events.get(guid, []))
        hit = surged.get(guid, set())
        if mine:
            initial = mine[0][2] if mine[0][1] == 0 else NONE
        elif len(hit) == 2:
            initial = NONE
        elif LIGHT in hit:
            initial = DARK
        elif DARK in hit:
            initial = LIGHT
        else:
            initial = UNKNOWN

        times, colours = [START], [initial]
        for when, applied, colour in mine:
            if applied:
                now = colour
            elif colour == colours[-1]:
                now = NONE
            else:
                continue
            if now == colours[-1]:
                continue
            if colours[-1] == NONE and len(times) > 1 and when - times[-1] <= SWAP_TICK_MS:
                times.pop()
                colours.pop()
                if now == colours[-1]:
                    continue
            times.append(when)
            colours.append(now)
        out[guid] = (times, colours)
    return out


def colour_at(timeline, when: int) -> str:
    times, colours = timeline
    return colours[bisect.bisect_right(times, when) - 1]


def position_at(samples: Samples, guid: int, when: int):
    near = samples.track(guid, when - MAX_STEP_MS, when + MAX_STEP_MS)
    before = [(stamp, row) for stamp, row in near if stamp <= when]
    after = [(stamp, row) for stamp, row in near if stamp >= when]
    if not before or not after:
        return None
    (low, first), (high, second) = before[-1], after[0]
    part = 0.0 if high == low else (when - low) / (high - low)
    return tuple(first[axis] + (second[axis] - first[axis]) * part for axis in (1, 2, 3))


def essence_clicks(trace: Trace, samples: Samples | None = None) -> list[dict]:
    roster = roster_guids(trace)
    timelines = essence_timelines(trace)
    out = []
    for rec in trace.of("cast"):
        colour = ESSENCE.get(rec.get("sp"))
        guid = rec.get("s")
        if not colour or rec.get("tr") or guid not in roster:
            continue
        when = rec["t"]
        spot = position_at(samples, guid, when) if samples is not None else None
        out.append({
            "t": when,
            "guid": guid,
            "colour": colour,
            "reach": None if spot is None else min(math.dist(spot, portal) for portal in PORTALS[colour]),
            "held": colour_at(timelines[guid], when - 1) == colour,
            "landed": colour_at(timelines[guid], when + SWAP_MATCH_MS) == colour,
        })
    return out


def parse_stand(value: str) -> tuple[str, tuple[float, float] | None]:
    """`stack:583.4,159.3` as its role and spot; `none`, or anything unparsed, has no spot."""
    role, _, spot = value.partition(":")
    try:
        x, y = (float(part) for part in spot.split(","))
    except ValueError:
        return role, None
    return role, (x, y)


class Jobs:

    def __init__(self, trace: Trace):
        end = pull_end(trace)
        self.stands = {guid: [(parse_stand(value), low, high) for value, low, high in spans]
                       for guid, spans in holder_spans(trace, "tv.stand", end).items()}
        self.raid = [(COLOUR_CODE.get(value, UNKNOWN), low, high) for value, low, high in
                     latch_spans(trace, "tv.raid", end)]
        self.camp = [(CAMP_CODE.get(value, UNKNOWN), low, high) for value, low, high in
                     latch_spans(trace, "tv.camp", end)]

    def stand(self, guid: int, when: int) -> tuple[str, tuple[float, float] | None]:
        return span_value(self.stands.get(guid, []), when, ("?", None))

    def job(self, guid: int, when: int) -> str:
        return self.stand(guid, when)[0]

    def raid_at(self, when: int) -> str:
        return span_value(self.raid, when, UNKNOWN)

    def camp_at(self, when: int) -> str:
        return span_value(self.camp, when, UNKNOWN)

    def camp_changes(self) -> list[tuple[int, str]]:
        return [(low, value) for value, low, _ in self.camp[1:]]

    def stack_spot(self, when: int) -> tuple[float, float] | None:
        for spans in self.stands.values():
            (role, spot) = span_value(spans, when, ("?", None))
            if role == "stack" and spot is not None:
                return spot
        return None


def soak_colour(camp: str) -> str | None:
    return camp if camp in (LIGHT, DARK) else None


def mechanic_of(trace: Trace, death: dict) -> str:
    if death.get("cause") == "self" or own_blow(death):
        return "its own blow or a script kill"
    rewind = sorted(death.get("rewind") or [], key=lambda row: row[0])
    if rewind:
        _, source, spell = rewind[-1][:3]
        name = trace.spell(spell)
        return f"melee from {trace.name(source)}" if name == "melee" else name
    return f"killed by {trace.name(death.get('killer'))}"


def special_windows(trace: Trace) -> list[tuple[int, int, str]]:
    out = []
    for rec in trace.of("cast"):
        if rec.get("tr"):
            continue
        spell = rec.get("sp")
        if spell in VORTEX:
            out.append((rec["t"], rec["t"] + (rec.get("ct") or VORTEX_CAST_MS) + VORTEX_CHANNEL_MS,
                        f"{VORTEX[spell]} vortex"))
        elif spell in PACT:
            out.append((rec["t"], rec["t"] + (rec.get("ct") or PACT_CAST_MS),
                        f"{'fjola' if PACT[spell] == LIGHT else 'eydis'} pact"))
    return sorted(out)


def death_rows(trace: Trace, samples: Samples | None = None, jobs: Jobs | None = None) -> list[dict]:
    samples = samples or Samples(trace)
    jobs = jobs or Jobs(trace)
    windows = special_windows(trace)
    moves = jobs.camp_changes()
    engage = engage_at(trace)
    out = []
    for death in combat_deaths(trace):
        when, guid = death["t"], death.get("g")
        if when < engage:
            continue
        role, spot = jobs.stand(guid, when)
        where = (death.get("x"), death.get("y"))
        off = dist2(where, spot) if spot is not None and None not in where else None
        during = next((kind for low, high, kind in windows if low <= when <= high + VORTEX_SLACK_MS), None)
        if during is None and any(0 <= when - low <= MOVE_GRACE_MS for low, _ in moves):
            during = "camp move"
        out.append({"t": when, "guid": guid, "mechanic": mechanic_of(trace, death), "job": role,
                    "off": off, "during": during or "-"})
    return out


def show_deaths(trace: Trace) -> None:
    print("DEATHS")
    rows = death_rows(trace)
    if not rows:
        print("  nobody died")
        return

    print(f"  {'at':>9} {'bot':14} {'job':6} {'off stand':>9} {'during':13} mechanic")
    for row in rows[:DEATHS_LISTED]:
        off = "-" if row["off"] is None else f"{row['off']:.1f} yd"
        print(f"  {clock(row['t']):>9} {trace.name(row['guid'])[:14]:14} {row['job']:6} {off:>9}"
              f" {row['during'][:13]:13} {row['mechanic']}")
    if len(rows) > DEATHS_LISTED:
        print(f"  then {len(rows) - DEATHS_LISTED} more from {clock(rows[DEATHS_LISTED]['t'])}"
              f" to {clock(rows[-1]['t'])}")

    tally: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
    for row in rows:
        tally[row["mechanic"]][row["job"]] += 1
    print("\n  by mechanic: " + "; ".join(
        f"{mechanic} {sum(jobs.values())} ({', '.join(f'{job} {count}' for job, count in jobs.most_common())})"
        for mechanic, jobs in sorted(tally.items(), key=lambda item: -sum(item[1].values()))))
    print("  off stand is the death's distance from the bot's tv.stand spot; during names the special or"
          f" a camp move under {MOVE_GRACE_MS // 1000} s old")


def specials(trace: Trace, samples: Samples | None = None, jobs: Jobs | None = None) -> list[dict]:
    samples = samples or Samples(trace)
    jobs = jobs or Jobs(trace)
    timelines = essence_timelines(trace)
    pact_rows = {row["t"]: row for row in pacts(trace, samples, jobs)}
    end = pull_end(trace)
    out = []
    for low, high, kind in special_windows(trace):
        after = min(high + AFTER_SPECIAL_MS, end)
        vortex = kind.removesuffix(" vortex") if kind.endswith(" vortex") else None
        swaps: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
        outs, backs = [], []
        for guid, (times, colours) in timelines.items():
            changes = [(when, colour) for when, colour in zip(times, colours) if low <= when <= after]
            if not changes:
                continue
            job = jobs.job(guid, low)
            for _, colour in changes:
                swaps[job][colour] += 1
            if job == "soak" and changes[0][1] == vortex and changes[0][0] <= high:
                outs.append(changes[0][0] - low)
                if len(changes) > 1:
                    backs.append(changes[1][0] - high)

        move = next(((when, camp) for when, camp in jobs.camp_changes() if low <= when <= after), None)
        settled = []
        if move is not None:
            for guid, spans in jobs.stands.items():
                role, spot = span_value(spans, move[0] + LATCH_MS, ("?", None))
                if role != "stack" or spot is None:
                    continue
                home = next((when for when, row in samples.track(guid, move[0], end)
                             if row[5] > 0 and dist2(row[1:3], spot) <= STAND_YD), None)
                if home is not None:
                    settled.append(home - move[0])

        raid_before = jobs.raid_at(low - 1)
        raid_during = jobs.raid_at(low + LATCH_MS)
        answer = "-"
        pact = pact_rows.get(low)
        if pact is not None and raid_before == UNKNOWN:
            answer = UNKNOWN
        elif pact is not None:
            shielded = pact["colour"]
            answer = "easy" if shielded != raid_before else "swap" if raid_during != raid_before else "brute"
        out.append({"t": low, "end": high, "kind": kind, "raid": (raid_before, raid_during),
                    "camp": (jobs.camp_at(low - 1), jobs.camp_at(after)), "answer": answer,
                    "swaps": swaps, "outs": outs, "backs": backs, "move": move, "settled": settled})
    return out


def show_specials(trace: Trace) -> None:
    print("SPECIALS")
    rows = specials(trace)
    if not rows:
        print("  no Vortex or Pact cast")
        return

    for row in rows:
        swaps = "; ".join(f"{job} {', '.join(f'{count} to {colour}' for colour, count in sorted(tally.items()))}"
                          for job, tally in sorted(row["swaps"].items())) or "nobody"
        print(f"  {clock(row['t']):>9} {row['kind']:12} raid {row['raid'][0]}->{row['raid'][1]}"
              f" camp {row['camp'][0]}->{row['camp'][1]} answer {row['answer']}")
        print(f"            swapped: {swaps}")
        if row["outs"]:
            print(f"            soakers: off {len(row['outs'])}, a median {median_s(row['outs'])} after the cast,"
                  f" back {len(row['backs'])}, a median {median_s(row['backs'])} from its end")
        if row["move"]:
            print(f"            camp move to {row['move'][1]} at {clock(row['move'][0])}: {len(row['settled'])}"
                  f" stack bot(s) on the new stand a median {median_s(row['settled'])} later")
    print("  answer, for a Pact: easy (the raid already on her at +50%), swap (the raid took the other colour)"
          " or brute (it broke her shield at -50%)")


def stand_rows(trace: Trace, samples: Samples | None = None, jobs: Jobs | None = None) -> list[dict]:
    samples = samples or Samples(trace)
    jobs = jobs or Jobs(trace)
    end = pull_end(trace)
    moves = [when for when, _ in jobs.camp_changes()]
    soaking = holder_spans(trace, "tv.soak", end)
    out = []
    for guid in sorted(roster_guids(trace), key=trace.name):
        if guid not in jobs.stands:
            continue
        alive = settled = near = tight = 0
        gaps = []
        role = None
        for when, weight in samples.steps(engage_at(trace), end):
            row = samples.exact(guid, when)
            job, spot = jobs.stand(guid, when)
            if not row or row[5] <= 0 or spot is None:
                continue
            role = job
            alive += weight
            if any(0 <= when - low < MOVE_GRACE_MS for low in moves):
                continue
            if job == "soak" and span_value(soaking.get(guid, []), when, "0") != "0":
                continue
            settled += weight
            gap = dist2(row[1:3], spot)
            gaps.append(gap)
            near += weight if gap <= STAND_YD else 0
            tight += weight if gap <= TIGHT_YD else 0
        if alive:
            out.append({"guid": guid, "role": role, "alive": alive, "settled": settled, "near": near,
                        "tight": tight, "median": statistics.median(gaps) if gaps else None})
    return out


def soak_jobs(trace: Trace, jobs: Jobs | None = None) -> list[dict]:
    jobs = jobs or Jobs(trace)
    end = pull_end(trace)
    blasts = {blast["orb"]: blast for blast in blast_rows(trace, jobs)}
    out = []
    for soaker, spans in holder_spans(trace, "tv.soak", end).items():
        for value, low, high in spans:
            if value in ("0", ""):
                continue
            orb = int(value)
            blast = blasts.get(orb)
            if blast and low <= blast["t"] <= high + SOAK_LATE_MS:
                outcome = "caught" if soaker in blast["absorbed"] and not blast["hit"] else "missed"
            else:
                outcome = "away"
            _, slot = jobs.stand(soaker, low)
            stack = jobs.stack_spot(low)
            wall = slot is not None and stack is not None and wall_side(slot, stack, TANK_LINE_YD)
            out.append({"soaker": soaker, "orb": orb, "t": low, "end": high, "outcome": outcome, "wall": wall})
    return sorted(out, key=lambda job: job["t"])


def show_stack(trace: Trace) -> None:
    print("STACK")
    samples = Samples(trace)
    jobs = Jobs(trace)
    rows = stand_rows(trace, samples, jobs)
    if not rows:
        print("  no tv.stand")
        return

    print(f"  {'bot':14} {'job':6} {'settled':>8} {'<=2.5yd':>8} {'<=1yd':>7} {'median':>7}")
    for row in rows:
        median = "-" if row["median"] is None else f"{row['median']:.1f}"
        print(f"  {trace.name(row['guid'])[:14]:14} {row['role'] or '-':6} {row['settled'] / 1000:7.1f}s"
              f" {share(row['near'], row['settled']):>8} {share(row['tight'], row['settled']):>7} {median:>7}")
    for role in ("stack", "soak", "tank"):
        mine = [row for row in rows if row["role"] == role]
        if not mine:
            continue
        settled = sum(row["settled"] for row in mine)
        near = share(sum(row["near"] for row in mine), settled)
        tight = share(sum(row["tight"] for row in mine), settled)
        gaps = [row["median"] for row in mine if row["median"] is not None]
        print(f"\n  {role}: {len(mine)} bot(s), within {STAND_YD:g} yd {near} and {TIGHT_YD:g} yd {tight} of settled"
              " living time" + (f", median gap {statistics.median(gaps):.1f} yd" if gaps else ""))

    soaks = soak_jobs(trace, jobs)
    outcomes = collections.Counter(job["outcome"] for job in soaks)
    print(f"\n  soak jobs: {len(soaks)}" + (" (" + ", ".join(f"{outcome} {count}" for outcome, count
                                                         in outcomes.most_common()) + ")" if soaks else ""))
    walls = collections.Counter(job["outcome"] for job in soaks if job["wall"])
    if walls:
        print(f"    by the wall slot's soaker {sum(walls.values())}: "
              + ", ".join(f"{outcome} {count}" for outcome, count in walls.most_common()))
    print(f"  Nitro Boosts on Vortex walks: {len(notes(trace, 'tv.nitro'))}")
    print(f"  settled leaves out {MOVE_GRACE_MS // 1000} s after each camp change and a soaker's time on a job")


# ------------------------------------------------------------------------------------------ essence

def essence_rows(trace: Trace, samples: Samples | None = None) -> list[dict]:
    """Per roster bot: its colour at the pull and at the end, living combat time with no essence, and
    each swap counted under the `tv.essence` reason it wanted at the time (`other` when the colour it
    took is not the one it wanted, `-` with no note yet)."""
    samples = samples or Samples(trace)
    end = pull_end(trace)
    timelines = essence_timelines(trace)
    wanted = note_track(trace, "tv.essence")

    out = []
    for guid in sorted(roster_guids(trace), key=trace.name):
        timeline = timelines[guid]
        times, colours = timeline
        swaps: collections.Counter = collections.Counter()
        for when, colour in zip(times[1:], colours[1:]):
            if colour == NONE:
                continue
            want = value_at(wanted.get(guid), when)
            if want is None:
                swaps["-"] += 1
                continue
            reason, _, want_colour = want.partition(":")
            swaps[reason if want_colour == colour else "other"] += 1

        bare = None
        if colours != [UNKNOWN]:
            bare = 0
            for when, weight in samples.steps(engage_at(trace), end):
                row = samples.exact(guid, when)
                if row and row[5] > 0 and colour_at(timeline, when) == NONE:
                    bare += weight
        out.append({
            "guid": guid,
            "start": colour_at(timeline, 0),
            "end": colour_at(timeline, end),
            "bare": bare,
            "swaps": swaps,
        })
    return out


def back_from(samples: Samples, jobs: Jobs, guid: int, timeline, channel: int,
              end: int) -> tuple[int | None, int | None]:
    """A bot's first essence change after the channel opened and its first sample on its stand after
    that, both from the channel's end. A change before the end is negative."""
    times = timeline[0]
    index = bisect.bisect_right(times, channel)
    if index >= len(times):
        return None, None
    off = times[index]
    home = None
    for when, row in samples.track(guid, off, end):
        spot = jobs.stand(guid, when)[1]
        if spot is not None and dist2(row[1:3], spot) <= STAND_YD:
            home = when
            break
    channel_end = channel + VORTEX_CHANNEL_MS
    return off - channel_end, None if home is None else home - channel_end


def vortexes(trace: Trace, samples: Samples | None = None, jobs: Jobs | None = None) -> list[dict]:
    """Every Vortex cast: how many living bots held its colour when the channel opened, of those
    whose colour is known, the bots whose `tv.essence` kept their colour through it on purpose, and
    each bot's unabsorbed hits and damage from it. `back` holds, per bot that swapped onto its colour
    for it, `back_from`'s two delays."""
    samples = samples or Samples(trace)
    jobs = jobs or Jobs(trace)
    roster = roster_guids(trace)
    timelines = essence_timelines(trace)
    wanted = note_track(trace, "tv.essence")
    hits = [rec for rec in trace.of("dmg")
            if rec.get("sp") in VORTEX_DAMAGE and rec.get("a", 0) > 0 and rec.get("d") in roster]
    end = pull_end(trace)

    out = []
    for rec in trace.of("cast"):
        colour = VORTEX.get(rec.get("sp"))
        if not colour or rec.get("tr"):
            continue
        start = rec["t"]
        channel = start + (rec.get("ct") or VORTEX_CAST_MS)
        stop = channel + VORTEX_CHANNEL_MS + VORTEX_SLACK_MS

        matched = known = 0
        back: dict[int, tuple[int, int | None]] = {}
        for guid in roster:
            row = samples.row(guid, channel)
            held = colour_at(timelines[guid], channel)
            if not row or row[5] <= 0 or held == UNKNOWN:
                continue
            known += 1
            matched += held == colour
            if held == colour and colour_at(timelines[guid], start) != colour:
                off, home = back_from(samples, jobs, guid, timelines[guid], channel, end)
                if off is not None:
                    back[guid] = (off, home)

        taken: collections.Counter = collections.Counter()
        damage: collections.Counter = collections.Counter()
        for hit in hits:
            if VORTEX_DAMAGE[hit["sp"]] == colour and start <= hit["t"] <= stop:
                taken[hit["d"]] += 1
                damage[hit["d"]] += hit["a"]
        held = {guid for guid in roster
                if str(value_at(wanted.get(guid), channel) or "").startswith("hold:")}
        out.append({"t": start, "caster": rec.get("s"), "colour": colour, "matched": matched,
                    "known": known, "held": held, "hits": taken, "damage": damage, "back": back})
    return out


def show_clicks(trace: Trace, clicks: list[dict]) -> None:
    print("\n  CLICKS")
    if not clicks:
        print("  no essence click")
        return
    swaps = [click for click in clicks if not click["held"]]
    landed = [click for click in swaps if click["landed"]]
    failed = [click for click in swaps if not click["landed"]]
    print(f"  {len(clicks)} click(s) by {len({click['guid'] for click in clicks})} bot(s): {len(landed)} landed,"
          f" {len(failed)} failed, {len(clicks) - len(swaps)} on a colour already held")
    reach = sorted(click["reach"] for click in landed if click["reach"] is not None)
    if reach:
        print(f"  landed from {reach[0]:.1f} to {reach[-1]:.1f} yd 3D off the portal's centre,"
              f" median {statistics.median(reach):.1f}")
    for click in failed:
        where = "?" if click["reach"] is None else f"{click['reach']:.1f} yd"
        print(f"  failed {clock(click['t']):>9} {trace.name(click['guid'])[:14]:14} {click['colour']:5} at {where}")


def show_essence(trace: Trace) -> None:
    print("ESSENCE")
    samples = Samples(trace)
    every = essence_rows(trace, samples)
    rows = [row for row in every if row["bare"] is not None]
    if not rows:
        print("  no essence or Surge rows")
        return

    reasons = ["vortex", "stack", "soak", "tank", "other", "-"]
    print(f"  {'bot':14} {'role':6} {'at pull':7} {'at end':6} {'no ess':>7}"
          + "".join(f" {reason:>6}" for reason in reasons))
    for row in rows:
        print(f"  {trace.name(row['guid'])[:14]:14} {trace.role(row['guid']):6} {row['start']:7}"
              f" {row['end']:6} {row['bare'] / 1000:6.1f}s"
              + "".join(f" {row['swaps'].get(reason, 0):6}" for reason in reasons))
    unplaced = [row["guid"] for row in every if row["bare"] is None]
    if unplaced:
        print(f"  no essence row and no Surge hit, colour unknown: {', '.join(map(trace.name, unplaced))}")
    print("  no ess is living time from the pull on holding neither essence; swaps sit under the"
          " tv.essence reason held when the essence landed")

    show_clicks(trace, essence_clicks(trace, samples))

    print("\n  VORTEX")
    casts = vortexes(trace, samples)
    if not casts:
        print("  no Vortex cast")
        return
    for cast in casts:
        print(f"  {clock(cast['t']):>9} {cast['colour']:5} {trace.name(cast['caster'])[:16]:16}"
              f" matched {cast['matched']}/{cast['known']}, held {len(cast['held'])}")
        for label, keep in (("held", True), ("missed", False)):
            by_role: dict[str, list[int]] = collections.defaultdict(lambda: [0, 0, 0])
            eaters = sorted((guid for guid in cast["hits"] if (guid in cast["held"]) == keep), key=trace.name)
            for guid in eaters:
                tally = by_role[trace.role(guid)]
                tally[0] += 1
                tally[1] += cast["hits"][guid]
                tally[2] += cast["damage"][guid]
            eaten = "  ".join(f"{role} {bots} bot(s) {count} hit(s) {damage:,}"
                              for role, (bots, count, damage) in sorted(by_role.items())) or "nobody"
            names = ", ".join(map(trace.name, eaters))
            print(f"            unabsorbed, {label}: {eaten}" + (f"  ({names})" if names else ""))
        if cast["back"]:
            offs = [off for off, _ in cast["back"].values()]
            homes = [home for _, home in cast["back"].values() if home is not None]
            early = sum(off < 0 for off in offs)
            print(f"            back: {len(offs)} bot(s) swapped onto it, off it a median"
                  f" {statistics.median(offs) / 1000:.1f}s after the channel ({early} early)"
                  + (f", on its stand {statistics.median(homes) / 1000:.1f}s after" if homes else ""))
    print("  held is a tv.essence of hold at the channel's open, a tank keeping its colour; back counts from"
          " the channel's end")


# -------------------------------------------------------------------------------------------- touch

def touches(trace: Trace) -> list[dict]:
    """Every Touch aura on a player, apply to removal, with what ended it and the raid's Touch damage
    of that colour meanwhile. A Touch already up when the trace opened has no start and is skipped."""
    end = pull_end(trace)
    opened: dict[tuple[int, int], int] = {}
    spans = []
    for rec in trace.of("aura"):
        if rec.get("sp") not in TOUCH:
            continue
        key = (rec.get("d"), rec["sp"])
        if rec.get("r"):
            if key in opened:
                spans.append((key, opened.pop(key), rec["t"]))
        elif key not in opened:
            opened[key] = rec["t"]
    spans += [(key, start, None) for key, start in opened.items()]

    taken = collections.defaultdict(list)
    for rec in trace.of("aura"):
        if rec.get("sp") in ESSENCE and not rec.get("r"):
            taken[(rec.get("d"), ESSENCE[rec["sp"]])].append(rec["t"])
    deaths = death_times(trace)
    ticks = [rec for rec in trace.of("dmg") if rec.get("sp") in TOUCH]
    clicks = collections.defaultdict(list)
    for click in essence_clicks(trace):
        clicks[(click["guid"], click["colour"])].append(click)

    out = []
    for (guid, spell), start, stop in sorted(spans, key=lambda span: span[1]):
        colour = TOUCH[spell]
        close = end if stop is None else stop
        during = [click for click in clicks[(guid, colour)] if start <= click["t"] <= close]
        again = [click["t"] for click in during if click["held"]]
        reclick = None
        if again:
            cleared = stop is not None and any(0 <= stop - when <= SWAP_MATCH_MS for when in again)
            reclick = "cleared" if cleared else "kept"
        if stop is None:
            ended = "pull end"
        elif any(abs(when - stop) <= SWAP_MATCH_MS for when in taken[(guid, colour)]):
            ended = "swap"
        elif any(abs(when - stop) <= SWAP_MATCH_MS for when in deaths[guid]):
            ended = "death"
        else:
            ended = "expired" if stop - start >= TOUCH_DURATION_MS - SWAP_MATCH_MS else "stripped"
        mine = [rec for rec in ticks if TOUCH[rec["sp"]] == colour and start <= rec["t"] <= close]
        out.append({
            "t": start,
            "guid": guid,
            "colour": colour,
            "held": close - start,
            "ended": ended,
            "ticks": len(mine),
            "victims": len({rec.get("d") for rec in mine}),
            "damage": sum(rec.get("a", 0) for rec in mine),
            "spent": sum(rec.get("ab", 0) for rec in mine),
            "clicks": len(during),
            "reclick": reclick,
        })
    return out


def show_touch(trace: Trace) -> None:
    print("TOUCH")
    rows = touches(trace)
    if not rows:
        heroic = trace.header.get("diff") in (2, 3)
        print("  nobody was touched" + ("" if heroic else " (heroic only)"))
        return

    print(f"  {'at':>9} {'touched':14} {'role':6} {'colour':6} {'held':>6} {'ended':8} {'ticks':>5}"
          f" {'victims':>7} {'damage':>9} {'ab spent':>9} {'clicks':>6} {'reclick':7}")
    for row in rows:
        print(f"  {clock(row['t']):>9} {trace.name(row['guid'])[:14]:14} {trace.role(row['guid']):6}"
              f" {row['colour']:6} {row['held'] / 1000:5.1f}s {row['ended']:8} {row['ticks']:5}"
              f" {row['victims']:7} {row['damage']:9,} {row['spent']:9,} {row['clicks']:6} {row['reclick'] or '-':7}")
    total = sum(row["damage"] for row in rows)
    print(f"\n  {total:,} raid damage from {len(rows)} Touch(es), median held"
          f" {statistics.median(row['held'] for row in rows) / 1000:.1f} s; the script deals the"
          " amount before absorbs, so ab spent is shield used up, not damage saved")
    again = [row for row in rows if row["reclick"]]
    print(f"  clicks are the touched bot's on the Touch's colour; {len(again)} Touch(es) saw a click on a colour"
          f" already held, {sum(row['reclick'] == 'cleared' for row in again)} ended within"
          f" {SWAP_MATCH_MS / 1000:g} s of it")


# --------------------------------------------------------------------------------------------- pact

def pact_end(samples: Samples, twin: int, start: int, length: int) -> tuple[int | None, bool]:
    """When the twin's casting column let go of the Pact, and whether it ever showed it. None with
    True means it still showed the Pact when her rows ran out."""
    seen = False
    for when, row in samples.track(twin, start + 1, start + length + HEAL_LOOK_MS):
        if (row[10] if len(row) > 10 else 0) in PACT:
            seen = True
        elif seen:
            return when, True
    return None, seen


def health_jump(samples: Samples, twin: int, stop: int) -> float | None:
    before = samples.row(twin, stop - 1)
    after = [row[5] for _, row in samples.track(twin, stop, stop + HEAL_LOOK_MS)]
    if not before or not after:
        return None
    return max(after) - before[5]


def pacts(trace: Trace, samples: Samples | None = None, jobs: Jobs | None = None) -> list[dict]:
    """Every Twin's Pact cast. `down` before `close` is a broken shield, and only then does anything
    count as landing after the break. `raid` is the raid's colour before the cast and once it latched:
    a Pact on the twin of its colour it answers with a swap or breaks at -50%."""
    samples = samples or Samples(trace)
    jobs = jobs or Jobs(trace)
    end = pull_end(trace)
    shields = latch_spans(trace, "tv.shield", end)
    deaths = death_times(trace)
    duty = {guid: cut_at_death(spans, deaths.get(guid, []))
            for guid, spans in holder_spans(trace, "tv.interrupt", end).items()}
    casts = [rec for rec in trace.of("cast") if not rec.get("tr")]

    out = []
    for rec in casts:
        colour = PACT.get(rec.get("sp"))
        if not colour:
            continue
        twin, start = rec.get("s"), rec["t"]
        length = rec.get("ct") or PACT_CAST_MS
        stop, seen = pact_end(samples, twin, start, length)
        close = stop if stop is not None else min(start + length, end)

        up = down = None
        for value, low, high in shields:
            if value == SHIELD_CODE[colour] and start - SHIELD_LEAD_MS <= low <= start + length:
                up, down = low, high
                break
        broke = down is not None and down < close

        jump = health_jump(samples, twin, stop) if stop is not None else None
        last = samples.row(twin, stop) if stop is not None else None
        if not seen:
            outcome = "unsampled"
        elif stop is None:
            outcome = "open"
        elif last and last[5] <= 0:
            outcome = "died"
        elif jump is not None and jump >= HEAL_JUMP_PCT:
            outcome = "healed"
        elif stop - start < length - PACT_EARLY_MS:
            outcome = "kicked"
        else:
            outcome = "full"

        kicks = [cast for cast in casts if cast.get("tgt") == twin and start <= cast["t"] <= close
                 and named(trace, cast.get("sp"), INTERRUPT_NAMES)]
        out.append({
            "t": start,
            "twin": twin,
            "colour": colour,
            "close": close,
            "up": up,
            "down": down,
            "broke": broke,
            "outcome": outcome,
            "jump": jump,
            "raid": (jobs.raid_at(start - 1), jobs.raid_at(start + LATCH_MS)),
            "shielded": [cast for cast in kicks if not broke or cast["t"] < down],
            "after": [cast for cast in kicks if broke and cast["t"] >= down],
            "duty": sorted({guid for guid, spans in duty.items() for value, low, high in spans
                            if broke and value == "duty" and low < close and high > down}),
            "lust": [cast for cast in casts if start <= cast["t"] <= close
                     and named(trace, cast.get("sp"), LUST_NAMES)],
        })
    return out


def show_pact(trace: Trace) -> None:
    print("TWIN'S PACT")
    rows = pacts(trace)
    if not rows:
        print("  no Pact cast")
        return

    def rel(when, start):
        return "-" if when is None else f"{(when - start) / 1000:+.1f}"

    print(f"  {'at':>9} {'twin':16} {'raid':11} {'up':>5} {'down':>6} {'cast':>5} {'outcome':9} {'hp':>6}"
          f" {'kicks on shield':>15} {'after':>5}  duty / lust")
    for row in rows:
        jump = "-" if row["jump"] is None else f"{row['jump']:+.1f}"
        down = rel(row["down"], row["t"]) + ("" if row["broke"] else "*")
        after = ", ".join(trace.name(cast.get("s")) for cast in row["after"])
        lust = ", ".join(f"{trace.name(cast.get('s'))} {rel(cast['t'], row['t'])}" for cast in row["lust"])
        raid = f"{row['raid'][0]}>{row['raid'][1]}"
        print(f"  {clock(row['t']):>9} {trace.name(row['twin'])[:16]:16} {raid:11} {rel(row['up'], row['t']):>5}"
              f" {down:>6} {(row['close'] - row['t']) / 1000:5.1f} {row['outcome']:9} {jump:>6}"
              f" {len(row['shielded']):15} {len(row['after']):5}"
              f"  duty {', '.join(map(trace.name, row['duty'])) or 'nobody'}"
              + (f"; kicked by {after}" if after else "") + (f"; lust {lust}" if lust else ""))

    outcomes = collections.Counter(row["outcome"] for row in rows)
    broken = [row["down"] - row["t"] for row in rows if row["broke"]]
    print("\n  " + ", ".join(f"{count} {outcome}" for outcome, count in outcomes.most_common())
          + f"; {len(broken)} shield(s) broke"
          + (f", median {statistics.median(broken) / 1000:.1f} s into the cast" if broken else ""))
    print(f"  kicks on the shield {sum(len(row['shielded']) for row in rows)} (wasted),"
          f" after the break {sum(len(row['after']) for row in rows)}")
    windows = [(row["t"], row["close"]) for row in rows]
    for cast in trace.of("cast"):
        if not cast.get("tr") and named(trace, cast.get("sp"), LUST_NAMES):
            inside = any(low <= cast["t"] <= high for low, high in windows)
            print(f"  {trace.spell(cast['sp'])} by {trace.name(cast.get('s'))} at {clock(cast['t'])}"
                  f" {'inside a Pact' if inside else 'outside every Pact'}")
    print("  raid is tv.raid before the cast > once it latched; up/down are s from the cast off tv.shield,"
          " * a shield that outlasted the cast; hp is shared health's jump after it")


# --------------------------------------------------------------------------------------------- orbs

def orb_rows(trace: Trace) -> list[dict]:
    """Per bot: Unleashed hits taken (`a` > 0) and absorbed, the damage taken, peak Powering Up
    stacks, Empowered applications, accepted orb dodges."""
    roster = roster_guids(trace)
    rows: dict[int, dict] = collections.defaultdict(lambda: {"taken": 0, "absorbed": 0, "damage": 0,
                                                             "peak": 0, "empowered": 0, "dodges": 0})
    for rec in trace.of("dmg"):
        if rec.get("sp") in UNLEASHED and rec.get("d") in roster:
            row = rows[rec["d"]]
            if rec.get("a", 0) > 0:
                row["taken"] += 1
                row["damage"] += rec["a"]
            else:
                row["absorbed"] += 1

    last: dict[tuple[int, int], int] = {}
    for rec in trace.of("aura"):
        guid = rec.get("d")
        if guid not in roster or rec.get("r"):
            continue
        if rec.get("sp") in POWERING_UP:
            rows[guid]["peak"] = max(rows[guid]["peak"], rec.get("st", 1))
        elif rec.get("sp") in EMPOWERED:
            key = (guid, rec["sp"])
            if key not in last or rec["t"] - last[key] > DUPLICATE_AURA_MS:
                rows[guid]["empowered"] += 1
            last[key] = rec["t"]

    for rec in trace.of("move"):
        if rec.get("by") == ORB_DODGE and rec.get("ok") and rec.get("g") in roster:
            rows[rec["g"]]["dodges"] += 1
    return [{"guid": guid, **row} for guid, row in sorted(rows.items(), key=lambda item: trace.name(item[0]))]


def blast_rows(trace: Trace, jobs: Jobs | None = None) -> list[dict]:
    """Each orb's blast that reached a roster bot: when, colour, the bots it hit unabsorbed and those
    that absorbed it, by guid and by job, and whether its colour was the raid's or the soakers'. Every
    row of one blast names the orb as its source; an older trace without one groups rows of a spell
    within 50 ms."""
    jobs = jobs or Jobs(trace)
    roster = roster_guids(trace)
    found: dict[tuple, dict] = {}
    hits = sorted((rec for rec in trace.of("dmg") if rec.get("sp") in UNLEASHED and rec.get("d") in roster),
                  key=lambda rec: rec["t"])
    for rec in hits:
        orb = rec.get("s") or 0
        key = (orb,) if orb else (rec["sp"], rec["t"] // 50)
        blast = found.setdefault(key, {"orb": orb, "t": rec["t"], "colour": UNLEASHED[rec["sp"]], "hit": set(),
                                       "absorbed": set()})
        (blast["hit"] if rec.get("a", 0) > 0 else blast["absorbed"]).add(rec["d"])

    out = []
    for blast in sorted(found.values(), key=lambda blast: blast["t"]):
        raid = jobs.raid_at(blast["t"])
        blast["kind"] = "raid" if blast["colour"] == raid else "soak" if raid in (LIGHT, DARK) else "?"
        blast["hit_jobs"] = collections.Counter(jobs.job(guid, blast["t"]) for guid in blast["hit"])
        blast["absorb_jobs"] = collections.Counter(jobs.job(guid, blast["t"]) for guid in blast["absorbed"])
        out.append(blast)
    return out


def blast_outcome(blast: dict) -> str:
    if blast["kind"] == "soak":
        if blast["hit_jobs"].get("stack"):
            return "on stack"
        return "soaked" if blast["absorb_jobs"].get("soak") else "elsewhere"
    if blast["kind"] == "raid":
        return "stack caught" if blast["absorb_jobs"].get("stack") else "elsewhere"
    return "elsewhere"


def wall_side(point, stack, beyond: float = 0.0) -> bool:
    out = (stack[0] - ARENA_CENTER[0], stack[1] - ARENA_CENTER[1])
    span = math.hypot(*out)
    return span > 0 and ((point[0] - stack[0]) * out[0] + (point[1] - stack[1]) * out[1]) / span > beyond


def stack_orbs(trace: Trace, samples: Samples | None = None, jobs: Jobs | None = None) -> list[dict]:
    samples = samples or Samples(trace)
    jobs = jobs or Jobs(trace)
    blasts = {blast["orb"]: blast for blast in blast_rows(trace, jobs) if blast["orb"]}
    engage, end = engage_at(trace), pull_end(trace)
    out = []
    for entry, colour in ORB_COLOUR.items():
        for guid in sorted(guids_of_entry(trace, entry)):
            near = []
            for when, row in samples.track(guid, engage, end):
                if row[5] <= 0 or soak_colour(jobs.camp_at(when)) != colour:
                    continue
                spot = jobs.stack_spot(when)
                if spot is not None:
                    near.append((dist2(row[1:3], spot), tuple(row[1:3]), spot))
            if not near:
                continue
            index = min(range(len(near)), key=lambda at: near[at][0])
            if near[index][0] > SOAK_THREAT_YD:
                continue
            came = next((sample for sample in reversed(near[:index]) if sample[0] >= WALL_ENTRY_YD), near[0])
            blast = blasts.get(guid)
            out.append({"orb": guid, "colour": colour, "closest": near[index][0],
                        "side": "wall" if wall_side(came[1], came[2]) else "inward",
                        "outcome": blast_outcome(blast) if blast else "none"})
    return out


def empowered_uptime(trace: Trace, jobs: Jobs | None = None) -> dict[str, tuple[int, int]]:
    jobs = jobs or Jobs(trace)
    roster = roster_guids(trace)
    engage, end = engage_at(trace), pull_end(trace)
    deaths = death_times(trace)
    spans: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    opened: dict[int, int] = {}
    for rec in sorted((rec for rec in trace.of("aura") if rec.get("sp") in EMPOWERED and rec.get("d") in roster),
                      key=lambda rec: rec["t"]):
        guid = rec["d"]
        if rec.get("r"):
            if guid in opened:
                spans[guid].append((opened.pop(guid), rec["t"]))
        elif guid not in opened:
            opened[guid] = rec["t"]
    for guid, start in opened.items():
        spans[guid].append((start, min(start + EMPOWERED_MS, end)))

    out: dict[str, list[int]] = collections.defaultdict(lambda: [0, 0])
    for guid in roster:
        job = jobs.job(guid, engage + LATCH_MS)
        died = min((when for when in deaths.get(guid, []) if when >= engage), default=end)
        out[job][1] += max(died - engage, 0)
        out[job][0] += sum(max(min(high, died) - max(low, engage), 0) for low, high in spans.get(guid, []))
    return {job: (up, alive) for job, (up, alive) in out.items()}


def show_orbs(trace: Trace) -> None:
    print("ORBS")
    samples = Samples(trace)
    jobs = Jobs(trace)
    rows = orb_rows(trace)
    if rows:
        print(f"  {'bot':14} {'role':6} {'taken':>5} {'absorbed':>8} {'damage':>9} {'peak PU':>7}"
              f" {'empowered':>9} {'dodges':>6}")
        for row in rows:
            print(f"  {trace.name(row['guid'])[:14]:14} {trace.role(row['guid']):6} {row['taken']:5}"
                  f" {row['absorbed']:8} {row['damage']:9,} {row['peak']:7} {row['empowered']:9}"
                  f" {row['dodges']:6}")
    else:
        print("  no Unleashed hit, Powering Up, Empowered or dodge")

    blasts = blast_rows(trace, jobs)
    if blasts:
        print(f"\n  {'at':>9} {'colour':6} {'kind':5} {'outcome':12} hit / absorbed by job")
        for blast in blasts:
            if not blast["hit"]:
                continue
            hit = ", ".join(f"{job} {count}" for job, count in blast["hit_jobs"].most_common())
            absorbed = ", ".join(f"{job} {count}" for job, count in blast["absorb_jobs"].most_common()) or "-"
            print(f"  {clock(blast['t']):>9} {blast['colour']:6} {blast['kind']:5} {blast_outcome(blast):12}"
                  f" {hit} / {absorbed}")
        outcomes = collections.Counter((blast["kind"], blast_outcome(blast)) for blast in blasts)
        print("  blasts: " + ", ".join(f"{kind} {outcome} {count}" for (kind, outcome), count
                                       in sorted(outcomes.items())))
        caught = [blast for blast in blasts if blast_outcome(blast) == "stack caught"]
        if caught:
            print(f"  raid-colour orbs the stack caught: {len(caught)}, a median"
                  f" {statistics.median(blast['absorb_jobs']['stack'] for blast in caught):g} stack bots each")

    near = stack_orbs(trace, samples, jobs)
    tally = collections.Counter(orb["outcome"] for orb in near)
    print(f"\n  soak-colour orbs within {SOAK_THREAT_YD:g} yd of the stack spot: {len(near)}"
          + (" (" + ", ".join(f"{outcome} {count}" for outcome, count in tally.most_common()) + ")" if near else ""))
    for side in ("wall", "inward"):
        mine = collections.Counter(orb["outcome"] for orb in near if orb["side"] == side)
        if mine:
            print(f"    from the {side} side {sum(mine.values())}: "
                  + ", ".join(f"{outcome} {count}" for outcome, count in mine.most_common()))

    uptime = empowered_uptime(trace, jobs)
    if uptime:
        print("  Empowered uptime of living time: " + ", ".join(
            f"{job} {share(up, alive)}" for job, (up, alive) in sorted(uptime.items()) if alive))
    rules = orb_rules(trace)
    print("  bots per tv.orb rule (none: found no spot): "
          + (", ".join(f"{rule} {len(bots)}" for rule, bots in sorted(rules.items())) or "no row"))


def orb_rules(trace: Trace) -> dict[str, set[int]]:
    """Per `tv.orb` rule, the bots that ever held it. The key is change-only, so its rows count rule
    switches, not dodges; the `move` rows count those."""
    out: dict[str, set[int]] = collections.defaultdict(set)
    for rec in notes(trace, "tv.orb"):
        out[str(rec.get("txt", ""))].add(rec.get("g", 0))
    return out


def guardian_spans(trace: Trace) -> dict[int, list[tuple[int, int]]]:
    """Per bot, each Divine Guardian it held; an application without its removal runs its 6 s."""
    roster = roster_guids(trace)
    spans: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    opened: dict[int, int] = {}
    for rec in sorted((rec for rec in trace.of("aura") if rec.get("sp") == DIVINE_GUARDIAN
                       and rec.get("d") in roster), key=lambda rec: rec["t"]):
        guid = rec["d"]
        if rec.get("r"):
            if guid in opened:
                spans[guid].append((opened.pop(guid), rec["t"]))
        elif guid not in opened:
            opened[guid] = rec["t"]
    for guid, start in opened.items():
        spans[guid].append((start, start + DIVINE_GUARDIAN_MS))
    return spans


def cover_windows(trace: Trace, jobs: Jobs | None = None) -> list[dict]:
    """Each `tv.cover` window: the harmful orbs' colour, its span and the special or camp move it opened
    in, the Aura Mastery and Divine Sacrifice casts inside it with the caster's `toc.aura` duty, and each
    harmful blast on the stack inside it: the stack bots it hit, whether an Aura Mastery on the orbs'
    resistance aura was up, and how many of those bots held Divine Guardian."""
    jobs = jobs or Jobs(trace)
    end = pull_end(trace)
    roster = roster_guids(trace)
    duty = holder_spans(trace, "toc.aura", end)
    casts = sorted((rec["t"], rec["sp"], rec.get("s")) for rec in trace.of("cast")
                   if rec.get("sp") in (AURA_MASTERY, DIVINE_SACRIFICE) and not rec.get("tr")
                   and rec.get("s") in roster)
    guardian = guardian_spans(trace)
    blasts = [blast for blast in blast_rows(trace, jobs) if blast["kind"] == "soak" and blast["hit_jobs"].get("stack")]
    specials_at = special_windows(trace)
    moves = jobs.camp_changes()
    out = []
    for value, low, high in latch_spans(trace, "tv.cover", end):
        colour = COLOUR_CODE.get(value)
        if colour is None:
            continue
        during = next((kind for start, stop, kind in specials_at if start <= low <= stop + VORTEX_SLACK_MS), None)
        if during is None and any(0 <= low - when <= MOVE_GRACE_MS for when, _ in moves):
            during = "camp move"
        inside = [{"t": when, "spell": spell, "guid": guid,
                   "school": span_value(duty.get(guid, []), when, NONE)}
                  for when, spell, guid in casts if low <= when <= high]
        mastery = [cast["t"] for cast in inside
                   if cast["spell"] == AURA_MASTERY and cast["school"] == COVER_SCHOOL[colour]]
        hits = []
        for blast in blasts:
            if blast["colour"] != colour or not low <= blast["t"] <= high:
                continue
            stack = {guid for guid in blast["hit"] if jobs.job(guid, blast["t"]) == "stack"}
            hits.append({"t": blast["t"], "hit": len(stack),
                         "mastery": any(when <= blast["t"] <= when + AURA_MASTERY_MS for when in mastery),
                         "guardian": sum(1 for guid in stack if any(start <= blast["t"] <= stop
                                                                    for start, stop in guardian.get(guid, [])))})
        out.append({"t": low, "end": high, "colour": colour, "during": during or "-", "casts": inside,
                    "blasts": hits})
    return out


def show_cover(trace: Trace) -> None:
    print("COVER")
    jobs = Jobs(trace)
    rows = cover_windows(trace, jobs)
    if not rows:
        print("  no tv.cover window")
        return

    names = {AURA_MASTERY: "AM", DIVINE_SACRIFICE: "DS"}
    print(f"  {'window':>9} {'orbs':5} {'length':>6} {'opened in':13} casts / harmful blasts on the stack")
    for row in rows:
        casts = ", ".join(f"{names[cast['spell']]} {trace.name(cast['guid'])[:10]} +{(cast['t'] - row['t']) / 1000:.1f}"
                          f" ({cast['school']})" for cast in row["casts"]) or "no cast"
        blasts = ", ".join(f"+{(blast['t'] - row['t']) / 1000:.1f} on {blast['hit']}"
                           f" ({'AM' if blast['mastery'] else 'no AM'}, DG {blast['guardian']})"
                           for blast in row["blasts"]) or "none"
        print(f"  {clock(row['t']):>9} {row['colour']:5} {(row['end'] - row['t']) / 1000:5.1f}s"
              f" {row['during'][:13]:13} {casts} / {blasts}")

    inside = [blast for row in rows for blast in row["blasts"]]
    outside = [blast for blast in blast_rows(trace, jobs) if blast["kind"] == "soak"
               and blast["hit_jobs"].get("stack")
               and not any(row["t"] <= blast["t"] <= row["end"] for row in rows)]
    print(f"  windows {len(rows)}, {sum(row['end'] - row['t'] for row in rows) / 1000:.1f} s in all; harmful"
          f" blasts on the stack inside {len(inside)} (AM up {sum(blast['mastery'] for blast in inside)},"
          f" DG on a bot {sum(1 for blast in inside if blast['guardian'])}), outside {len(outside)}")
    roster = roster_guids(trace)
    spells = collections.Counter(names[rec["sp"]] for rec in trace.of("cast")
                                 if rec.get("sp") in names and not rec.get("tr") and rec.get("s") in roster)
    within = collections.Counter(names[cast["spell"]] for row in rows for cast in row["casts"])
    print("  casts: " + (", ".join(f"{name} {count} ({within[name]} in a window)"
                                   for name, count in sorted(spells.items())) or "none"))
    print("  a window: no living soaker holds the colour harmful to the stack, or a Vortex runs; AM counts"
          " only on the orbs' resistance aura")


# -------------------------------------------------------------------------------------------- tanks

def assigned(spans: dict[int, list[tuple[str, int, int]]], name: str, when: int) -> set[int]:
    """Tanks whose `tv.tank` put them on this twin at `when`."""
    return {guid for guid, track in spans.items()
            for value, low, high in track if value in (name, "both") and low <= when < high}


def tank_rows(trace: Trace, samples: Samples | None = None) -> tuple[list[dict], list[float]]:
    """Per twin: time her victim was her `tv.tank` tank or any tank, of her living sampled time; her
    taunts by caster; her distance from ARENA_CENTER; her first victim from the engage and when her
    own tank first was. Then the twins' distance apart."""
    samples = samples or Samples(trace)
    end = pull_end(trace)
    engage = engage_at(trace)
    twins = twin_guids(trace, samples)
    spans = holder_spans(trace, "tv.tank", end)
    casts = [rec for rec in trace.of("cast") if not rec.get("tr")]

    out = []
    for name, twin in twins.items():
        if twin is None:
            continue
        alive = mine = tanked = 0
        radii = []
        first = own = None
        for when, weight in samples.steps(engage, end):
            row = samples.exact(twin, when)
            if not row or row[5] <= 0:
                continue
            victim = row[7] if len(row) > 7 else 0
            alive += weight
            is_own = victim in assigned(spans, name, when)
            mine += weight if is_own else 0
            tanked += weight if trace.role(victim) == "tank" else 0
            radii.append(dist2(row[1:3], ARENA_CENTER))
            if first is None and victim:
                first = victim
            if own is None and is_own:
                own = when - engage
        if not alive:
            continue
        taunts = collections.Counter(cast.get("s") for cast in casts if cast.get("tgt") == twin
                                     and named(trace, cast.get("sp"), TAUNT_NAMES))
        out.append({"name": name, "guid": twin, "alive": alive, "mine": mine, "tanked": tanked,
                    "taunts": taunts, "centre": statistics.median(radii), "first": first, "own": own})

    apart = []
    if twins["fjola"] is not None and twins["eydis"] is not None:
        for when, _ in samples.steps(engage_at(trace), end):
            first, second = samples.exact(twins["fjola"], when), samples.exact(twins["eydis"], when)
            if first and second and first[5] > 0 and second[5] > 0:
                apart.append(dist2(first[1:3], second[1:3]))
    return out, apart


def tank_forms(trace: Trace) -> dict[int, tuple[int, int]]:
    """Per tank, the first Defensive Stance or bear form it took and when; one held from before the trace
    began leaves no row, and Taunt or Growl fails until it lands."""
    tanks = {guid for guid in roster_guids(trace) if trace.role(guid) == "tank"}
    out: dict[int, tuple[int, int]] = {}
    for rec in sorted(trace.of("aura"), key=lambda rec: rec["t"]):
        guid = rec.get("d")
        if guid in tanks and guid not in out and rec.get("sp") in TANK_FORMS and not rec.get("r"):
            out[guid] = (rec["sp"], rec["t"])
    return out


def show_tanks(trace: Trace) -> None:
    print("TANKS")
    rows, apart = tank_rows(trace)
    if not rows:
        print("  Fjola and Eydis were never sampled alive")
        return

    for row in rows:
        taunts = ", ".join(f"{trace.name(guid)} {count}" for guid, count in row["taunts"].most_common())
        print(f"  {trace.name(row['guid'])[:16]:16} on her tv.tank {share(row['mine'], row['alive']):>6}"
              f"  on a tank {share(row['tanked'], row['alive']):>6}"
              f"  from ARENA_CENTER median {row['centre']:.1f} yd"
              f"  taunts {sum(row['taunts'].values())}" + (f" ({taunts})" if taunts else ""))
    if apart:
        print(f"  twins apart: median {statistics.median(apart):.1f} yd, max {max(apart):.1f}")
    print("  first victim from the engage: " + "; ".join(
        f"{trace.name(row['guid'])} {trace.name(row['first']) if row['first'] else 'nobody'}, her tank "
        + (f"from {clock(row['own'])}" if row["own"] is not None else "never") for row in rows))
    forms = sorted(tank_forms(trace).items(), key=lambda item: item[1][1])
    if forms:
        engage = engage_at(trace)
        print("  stance or form taken from the engage: " + ", ".join(
            f"{trace.name(guid)} {TANK_FORMS[spell]} {clock(when - engage)}" for guid, (spell, when) in forms))

    held = {guid: values[-1] for guid, (_, values) in note_track(trace, "tv.tank").items()}
    print("  tv.tank at the end: " + (", ".join(f"{trace.name(guid)} {value}" for guid, value
                                               in sorted(held.items(), key=lambda item: trace.name(item[0])))
                                     or "never written"))


# ------------------------------------------------------------------------------------------ reach

def off_front(twin: list, spot) -> float:
    """Degrees between where the twin faces and `spot`: over 90 is behind her."""
    turn = math.atan2(spot[1] - twin[2], spot[0] - twin[1]) - twin[4]
    return abs(math.degrees(math.atan2(math.sin(turn), math.cos(turn))))


def reach_rows(trace: Trace, samples: Samples | None = None, jobs: Jobs | None = None) -> dict:
    """The held time, from the engage on and over MOVE_GRACE_MS after each camp change, as milliseconds
    of the stack's living melee: near Fjola, near Eydis, near either, near either by FLAT_REACH_YD; of
    the time near the twin it hits, the part behind her. Then each twin's distance from the stack and
    the health the pair lost a second with half of the melee near a twin and with fewer."""
    samples = samples or Samples(trace)
    jobs = jobs or Jobs(trace)
    start, end = engage_at(trace), pull_end(trace)
    moves = [when for when, _ in jobs.camp_changes()]
    twins = twin_guids(trace, samples)
    melee = [guid for guid in roster_guids(trace) if trace.role(guid) == "melee"]
    out = {"melee": 0, "fjola": 0, "eydis": 0, "either": 0, "flat": 0, "near": 0, "behind": 0,
           "off": {"fjola": [], "eydis": []}, "loss": {True: [0.0, 0], False: [0.0, 0]}}
    last = None
    for when, weight in samples.steps(start, end):
        stack = jobs.stack_spot(when)
        if stack is None or when - start < MOVE_GRACE_MS or any(0 <= when - low < MOVE_GRACE_MS for low in moves):
            last = None
            continue
        rows = {name: row for name, guid in twins.items()
                if guid is not None and (row := samples.exact(guid, when)) and row[5] > 0}
        for name, row in rows.items():
            out["off"][name].append(dist2(row[1:3], stack))
        living = inside = 0
        for guid in melee:
            row = samples.exact(guid, when)
            if not row or row[5] <= 0 or jobs.job(guid, when) != "stack":
                continue
            near = {name for name, twin in rows.items() if math.dist(row[1:4], twin[1:4]) <= MELEE_REACH_YD}
            living += 1
            inside += bool(near)
            out["melee"] += weight
            for name in near:
                out[name] += weight
            out["either"] += weight if near else 0
            out["flat"] += weight if any(dist2(row[1:3], twin[1:3]) <= FLAT_REACH_YD for twin in rows.values()) else 0
            hit = next((name for name in near if twins[name] == row[7]), None)
            if hit:
                out["near"] += weight
                out["behind"] += weight if off_front(rows[hit], row[1:3]) > 90 else 0
        health = next((row[5] for row in rows.values()), None)
        if health is None or not living:
            last = None
            continue
        if last and when - last[0] <= MAX_STEP_MS and 0 <= last[1] - health < HEAL_JUMP_PCT:
            out["loss"][last[2]][0] += last[1] - health
            out["loss"][last[2]][1] += when - last[0]
        last = (when, health, inside * 2 >= living)
    return out


def tank_steps(trace: Trace, samples: Samples | None = None, jobs: Jobs | None = None) -> list[dict]:
    """Each step a tank took toward the raid to bring its twin back (`tv.step`): until it was back, and
    whether she then hovered inside a melee bot's target range of the stack."""
    samples = samples or Samples(trace)
    jobs = jobs or Jobs(trace)
    end = pull_end(trace)
    twins = twin_guids(trace, samples)
    held = holder_spans(trace, "tv.tank", end)
    out = []
    for tank, spans in holder_spans(trace, "tv.step", end).items():
        for index, (value, low, high) in enumerate(spans):
            if value != "out":
                continue
            after = spans[index + 1] if index + 1 < len(spans) else None
            done = after[2] if after and after[0] == "back" else high
            name = "eydis" if span_value(held.get(tank, []), low) == "eydis" else "fjola"
            twin = samples.row(twins[name], done) if twins[name] is not None else None
            stack = jobs.stack_spot(low)
            out.append({"tank": tank, "twin": name, "t": low, "ms": done - low,
                        "in": bool(twin and stack and dist2(twin[1:3], stack) <= STACK_REACH_YD)})
    return sorted(out, key=lambda step: step["t"])


def reach_text(rows: dict, steps: list[dict]) -> list[str]:
    melee = rows["melee"]
    lines = [f"near Fjola {share(rows['fjola'], melee)}, Eydis {share(rows['eydis'], melee)}, neither"
             f" {share(melee - rows['either'], melee)} (over {FLAT_REACH_YD:g} yd flat from both"
             f" {share(melee - rows['flat'], melee)}), behind the twin they hit {share(rows['behind'], rows['near'])}"]
    for name, gaps in rows["off"].items():
        if gaps:
            cuts = statistics.quantiles(gaps, n=10) if len(gaps) > 1 else gaps * 9
            far = sum(gap > STACK_REACH_YD for gap in gaps)
            mine = [step for step in steps if step["twin"] == name]
            lines.append(f"{name.capitalize()} off the stack: median {cuts[4]:.1f} yd, p10 {cuts[0]:.1f}, p90 {cuts[8]:.1f},"
                         f" over {STACK_REACH_YD:g} yd {share(far, len(gaps))}; steps {len(mine)}, she came in"
                         f" {sum(step['in'] for step in mine)}, median {median_s(step['ms'] for step in mine)}")
    lost = {many: f"{1000 * pct / ms:.2f}% a second" if ms else "-" for many, (pct, ms) in rows["loss"].items()}
    lines.append(f"the pair loses {lost[True]} with half of the melee near a twin, {lost[False]} with fewer")
    return lines


def show_reach(trace: Trace) -> None:
    print("REACH")
    samples, jobs = Samples(trace), Jobs(trace)
    rows = reach_rows(trace, samples, jobs)
    if not rows["melee"]:
        print("  no melee damage dealer on the stack was sampled")
        return
    steps = tank_steps(trace, samples, jobs)
    for line in reach_text(rows, steps):
        print(f"  {line}")
    for step in steps:
        print(f"    {clock(step['t']):>9} {trace.name(step['tank'])[:14]:14} {step['twin']} {step['ms'] / 1000:.1f}s"
              f" {'in' if step['in'] else 'still out'}")
    print(f"  near is {MELEE_REACH_YD:.1f} yd in 3D; time counts from {MOVE_GRACE_MS // 1000} s after the engage and"
          " each camp change")


REPORT_PULL = re.compile(r"^\| \d+ \| \S+ \(([A-Z])\).*\| (\S+\.ndjson) \|$", re.MULTILINE)


def window_row(path: pathlib.Path) -> dict:
    trace = Trace(path)
    samples, jobs = Samples(trace), Jobs(trace)
    ends = trace.of("end")
    return {"reach": reach_rows(trace, samples, jobs), "steps": tank_steps(trace, samples, jobs),
            "kill": bool(ends) and ends[-1].get("out") == "kill", "ms": pull_end(trace) - engage_at(trace)}


def pool_reach(rows: list[dict]) -> dict:
    out = {key: sum(row[key] for row in rows) for key in rows[0] if key not in ("off", "loss")}
    out["off"] = {name: [gap for row in rows for gap in row["off"][name]] for name in rows[0]["off"]}
    out["loss"] = {many: [sum(row["loss"][many][at] for row in rows) for at in (0, 1)] for many in (True, False)}
    return out


def show_window(arguments: list[str]) -> int:
    """The reach section over every pull a window report lists, and the kill times from the engage."""
    parser = argparse.ArgumentParser(description=show_window.__doc__)
    parser.add_argument("--window", action="store_true", required=True)
    parser.add_argument("--traces", type=pathlib.Path, default=LOG_ROOT)
    parser.add_argument("reports", type=pathlib.Path, nargs="+")
    args = parser.parse_args(arguments)
    for report in args.reports:
        comps = {found[2]: found[1] for found in REPORT_PULL.finditer(report.read_text(encoding="utf-8"))}
        names = sorted(name for name in comps if (args.traces / name).is_file())
        with ProcessPoolExecutor() as pool:
            pulls = dict(zip(names, pool.map(window_row, [args.traces / name for name in names])))
        print(f"{report.stem}: {len(pulls)} of {len(comps)} pulls read")
        for comp in ("all", *sorted(set(comps.values()))):
            mine = [pull for name, pull in pulls.items() if comp in ("all", comps[name])]
            if not mine:
                continue
            kills = sorted(pull["ms"] for pull in mine if pull["kill"])
            print(f"  {comp}: {len(kills)} kills of {len(mine)}" + (
                f", engage to kill median {clock(int(statistics.median(kills)))}, {clock(kills[0])} to"
                f" {clock(kills[-1])}" if kills else ""))
            steps = [step for pull in mine for step in pull["steps"]]
            for line in reach_text(pool_reach([pull["reach"] for pull in mine]), steps):
                print(f"    {line}")
    return 0


# ------------------------------------------------------------------------------------------ targets

def lone_tank_windows(trace: Trace, end: int) -> list[tuple[int, int]]:
    """While a living tank's `tv.tank` reads `both`."""
    deaths = death_times(trace)
    return [(low, high) for guid, spans in holder_spans(trace, "tv.tank", end).items()
            for value, low, high in cut_at_death(spans, deaths.get(guid, [])) if value == "both"]


def target_rows(trace: Trace, samples: Samples | None = None) -> list[dict]:
    """Per DPS bot, living sampled time on the twin the rule names (its `tv.target` twin while that
    reads `skull`, or `reach` for a melee bot whose twin is out of reach of its stand, else the Pact
    twin during a Pact, on normal only the one not of the raid's colour, else Fjola under a lone tank,
    else Eydis for a Light bot and Fjola for Dark or none), on the other twin, or on neither, off its
    own `snap.u[7]`. Time with its colour unknown counts nowhere."""
    samples = samples or Samples(trace)
    jobs = Jobs(trace)
    end = pull_end(trace)
    twins = twin_guids(trace, samples)
    fjola, eydis = twins["fjola"], twins["eydis"]
    if fjola is None or eydis is None:
        return []
    heroic = trace.header.get("diff") in (2, 3)
    windows = [(row["t"], row["close"], row["twin"], row["colour"], row["raid"][1])
               for row in pacts(trace, samples, jobs)]
    windows = [(low, high, twin) for low, high, twin, colour, raid in windows if heroic or colour != raid]
    lone = lone_tank_windows(trace, end)
    timelines = essence_timelines(trace)
    picks = note_track(trace, "tv.target")

    out = []
    for guid in sorted(roster_guids(trace), key=trace.name):
        if trace.role(guid) not in ("melee", "ranged"):
            continue
        tally = {"right": 0, "wrong": 0, "neither": 0, "unknown": 0}
        for when, weight in samples.steps(engage_at(trace), end):
            row = samples.exact(guid, when)
            if not row or row[5] <= 0:
                continue
            name, _, rule = str(value_at(picks.get(guid), when) or "").partition(":")
            want = twins.get(name) if rule in ("skull", "reach") else None
            if want is None:
                want = next((twin for low, high, twin in windows if low <= when < high), None)
            if want is None and any(low <= when < high for low, high in lone):
                want = fjola
            if want is None:
                held = colour_at(timelines[guid], when)
                want = None if held == UNKNOWN else eydis if held == LIGHT else fjola
            if want is None:
                tally["unknown"] += weight
                continue
            target = row[7] if len(row) > 7 else 0
            tally["right" if target == want else "wrong" if target in (fjola, eydis) else "neither"] += weight
        out.append({"guid": guid, **tally})
    return out


def show_targets(trace: Trace) -> None:
    print("TARGETS")
    rows = target_rows(trace)
    if not rows:
        print("  no DPS bot, or Fjola and Eydis were never both named")
        return

    print(f"  {'bot':14} {'role':6} {'rule twin':>9} {'other twin':>10} {'neither':>7} {'unknown':>7}")
    for row in rows:
        known = row["right"] + row["wrong"] + row["neither"]
        print(f"  {trace.name(row['guid'])[:14]:14} {trace.role(row['guid']):6}"
              f" {share(row['right'], known):>9} {share(row['wrong'], known):>10}"
              f" {share(row['neither'], known):>7} {row['unknown'] / 1000:6.1f}s")
    right = sum(row["right"] for row in rows)
    known = sum(row["right"] + row["wrong"] + row["neither"] for row in rows)
    print(f"\n  on the rule twin {share(right, known)} of DPS time; without a lone tank the wrong one"
          " halves a bot's damage and the right one adds 50%")


# ------------------------------------------------------------------------------------------- banner

def missing_probes(trace: Trace) -> list[str]:
    return [key for key, _, _ in silent_keys(emitted_keys(trace), encounter_of(trace))]


def uncast_twins(trace: Trace) -> list[str]:
    """Each twin with rows in the trace but not one cast row, so her Vortexes and Pacts are missing
    from every section."""
    casters = {rec.get("s") for rec in trace.of("cast")}
    out = []
    for entry in (NPC_FJOLA, NPC_EYDIS):
        guids = guids_of_entry(trace, entry)
        if guids and not guids & casters:
            out.append(trace.name(min(guids)))
    return out


def show_banner(trace: Trace) -> None:
    end = pull_end(trace)
    outcome = trace.of("end")[-1].get("out", "?") if trace.of("end") else "no end record"
    encounter = encounter_of(trace)
    difficulty = DIFFICULTY.get(trace.header.get("diff"), "difficulty ?")
    print(f"{encounter}  {difficulty}  {outcome} at {clock(end)}  {len(combat_deaths(trace))} death(s)")
    engage = engage_at(trace)
    if engage:
        print(f"  opened at the summon: engaged at {clock(engage)}, fight {clock(end - engage)};"
              " time shares count from the engage")

    # the probe check matches keys to the encounter, so on another boss it would pass on nothing
    if encounter != ENCOUNTER:
        print("  not a Twin Val'kyr pull, every section below reads empty")
        return

    for name in uncast_twins(trace):
        print(f"no cast rows for {name}: her Vortex and Pact are missing below")

    gone = missing_probes(trace)
    if not gone:
        print("all tv.* probes present")
        return
    print(f"probes absent from this trace: {', '.join(gone)}")
    for key in gone:
        if key in SILENT_WHY:
            print(f"  {key}: {SILENT_WHY[key]}")


SECTIONS = (
    ("deaths", "every death with the bot's job and where it stood, then counts by mechanic and job", show_deaths),
    ("specials", "every Vortex and Pact: the raid's colour and camp, who swapped, the soakers' walk, the camp"
     " move", show_specials),
    ("stack", "how tight the stack held, each bot's time on its stand, the soak jobs", show_stack),
    ("essence", "time without an essence, swaps by reason, click reach, Vortex damage by role, the swap back"
     " after it", show_essence),
    ("touch", "every Touch, how long it stayed up, the raid damage meanwhile, the touched bot's clicks",
     show_touch),
    ("pact", "every Pact: shield, break, kicks, outcome, the raid's answer, interrupt duty, lust", show_pact),
    ("orbs", "Unleashed taken or absorbed, each blast by job, soak-colour orbs at the stack by the side they"
     " came from, raid-colour orbs the stack caught, Powering Up, Empowered", show_orbs),
    ("cover", "each window the soakers left the stack uncovered, its Aura Mastery and Divine Sacrifice casts,"
     " the harmful blasts on the stack inside it", show_cover),
    ("tanks", "each twin's victim against her tv.tank, taunts, distances, her first victim, the tanks' stance or"
     " form", show_tanks),
    ("reach", "the stack melee's time near each twin, how far each hovers off the stack, the tanks' steps that"
     " bring one back", show_reach),
    ("targets", "each DPS bot's time on the twin its rule names", show_targets),
)

SUMMARY = ("deaths", "specials")


def main() -> int:
    if "--window" in sys.argv:
        return show_window(sys.argv[1:])
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
