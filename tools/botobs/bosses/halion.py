#!/usr/bin/env python3
"""Read a Halion pull from a RaidObs trace: where the eight minutes went, and what killed the raid.

    halion.py <file>                 every section
    halion.py <file> --clock         damage per phase and realm, adds' share, time lost at 75% and 50%
    halion.py <file> --phases        physical realm, twilight realm, both at once
    halion.py <file> --tanks         who held each dragon, swing sizes, lowest health, cooldowns
    halion.py <file> --meteors       each marker: on whom, whom it hit, whom the flames burned
    halion.py <file> --adds          adds left at each meteor, how long each wave lived, Ember health, Death Grips
    halion.py <file> --carriers      each Combustion and Consumption: slot, stacks, dispel, who was near, who was slowed
    halion.py <file> --realms        who crossed and when, and who never stood in the realm it was given
    halion.py <file> --cutter        each Twilight Cutter: whom it hit and what they were doing
    halion.py <file> --covers        Heroism, raid covers, externals, auras, Hand of Freedom
    halion.py <file> --holds         damage and cooldowns held back, and how the living bots spent their steps
    halion.py <file> --corporeality  the step in both realms: time at each, every change
    halion.py <file> --deaths        what killed the raid and when, by phase and realm
    halion.py <file> --cheats        the cheat keys that fired, none is expected
    halion.py <file> --summary       the banner, clock, phases, adds and deaths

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
from raidobs.cli import run_sections  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, is_player, notes  # noqa: E402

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
BURN_KEY = "hal.burn"
HOLD_KEY = "hal.hold"
BURST_KEY = "hal.burst"
BURST_LET_KEY = "hal.burstlet"
BURST_HOLD = "rs halion burst"
WALK_KEY = "hal.walk"
PROBE_KEYS = (PHASE_KEY, REALM_KEY, PHYSICAL_HOLDER_KEY, CUTTER_KEY, DUTY_KEY, WALK_KEY, HOLD_KEY)

PHYSICAL = "physical"
TWILIGHT = "twilight"
PHASES = {"1": "phase 1", "2": "phase 2 (twilight)", "3": "phase 3 (both realms)"}
SIDES = {"1": PHYSICAL, "2": TWILIGHT}
EMBER_TANK = "2"
CHANGES = {"2": "75%", "3": "50%"}
MARKS = {"1": "the ball", "2": "the tank", "3": "elsewhere"}
COVERS = {"1": "Aura Mastery", "2": "Divine Sacrifice", "4": "Divine Hymn", "5": "Tranquility"}

HALION = 39863
TWILIGHT_HALION = 40142
LIVING_INFERNO = 40681
LIVING_EMBER = 40683
ADDS = (LIVING_INFERNO, LIVING_EMBER)

REALM_AURA = 74807
LUSTS = (2825, 32182)
DEATH_GRIP = 49576
SNARES = (75875, 75876)
DRUID = 11
CUTTER_HITS = (74769, 77844, 77845, 77846)
METEOR_HITS = (74648, 75877, 75878, 75879)
FLAME_HITS = (74712, 75947, 75948, 75949, 74717, 75950, 75951, 75952)
BREATHS = (74525, 74526, 74527, 74528, 74806, 75954, 75955, 75956)
DEBUFFS = {
    74562: {"name": "Combustion", "mark": 74567, "blast": 74607, "patch": (74630, 75882, 75883, 75884)},
    74792: {"name": "Consumption", "mark": 74795, "blast": 74799, "patch": (74802, 75874, 75875, 75876)},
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
    rows = []
    for guid, spans in rs.values_by_bot(trace, SIDE_KEY).items():
        value, given, _ = spans[-1]
        wanted = SIDES.get(value)
        if wanted and not any(realm == wanted and stop > given for realm, _, stop in realms.get(guid, [])):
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
        caught = [rec for rec in hits if start - STEP_LAG_MS <= rec["t"] <= stop]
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


def assignments(trace: Trace, key: str) -> list[dict]:
    """The jobs handed out under a key, without the `0` rows that end them."""
    return [rec for rec in notes(trace, key) if str(rec.get("txt")) != rs.NOBODY]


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


def show_deaths(trace: Trace) -> None:
    if not live(trace):
        return
    rs.show_deaths(trace, PHASE_KEY, PHASES)
    realms = Realms(trace)
    last = collections.Counter(realms.at(death.get("g"), death["t"]) for death in combat_deaths(trace))
    if last:
        print("  last realm noted: " + ", ".join(f"{realm} {count}" for realm, count in last.most_common()))


def show_cheats(trace: Trace) -> None:
    if live(trace):
        rs.show_cheats(trace, ENCOUNTER)


SECTIONS = (
    ("clock", "damage per phase and realm, adds' share, time lost at the two changes", show_clock),
    ("phases", "physical realm, twilight realm, both at once", show_phases),
    ("tanks", "who held each dragon, swing sizes, lowest health, cooldowns", show_tanks),
    ("meteors", "each marker: on whom, whom it hit, whom the flames burned", show_meteors),
    ("adds", "adds left at each meteor, how long each wave lived, Ember health, Death Grips", show_adds),
    ("carriers", "each Combustion and Consumption: slot, stacks, dispel, who was near, who was slowed", show_carriers),
    ("realms", "who crossed and when, and who never stood in the realm it was given", show_realms),
    ("cutter", "each Twilight Cutter: whom it hit and what they were doing", show_cutter),
    ("covers", "Heroism, raid covers, externals, auras, Hand of Freedom", show_covers),
    ("holds", "damage and cooldowns held back, and how the living bots spent their steps", show_holds),
    ("corporeality", "the step in both realms: time at each, every change", show_corporeality),
    ("deaths", "what killed the raid and when, by phase and realm", show_deaths),
    ("cheats", "the cheat keys that fired, none is expected", show_cheats),
)

SUMMARY = ("clock", "phases", "adds", "deaths")


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
