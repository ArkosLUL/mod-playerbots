#!/usr/bin/env python3
"""Read an Assembly of Iron pull from a RaidObs trace: kill order and hard mode, healer mana per phase,
Steelbreaker's empowered phase, deaths by mechanic, each tactic taken from the recordings against its aim.

    iron_assembly.py <file>            every section
    iron_assembly.py <file> --phases   each member's death, with every healer's mana at that moment
    iron_assembly.py <file> --punches  every Fusion Punch, every phase, with the verdict and the button
    iron_assembly.py <file> --ahead    the heals before a lethal Fusion Punch, the tanks one killed
    iron_assembly.py <file> --revived  every tank that rose mid pull, its walk to a healer, the raid buffs put back
    iron_assembly.py <file> --defensives  every tank defensive, who was on the tank and which node cast it
    iron_assembly.py <file> --floor    every member that sank under the hall floor, and where it was walking
    iron_assembly.py <file> --runes    each Rune of Power after Brundir's death: who stood in it, why it was refused
    iron_assembly.py <file> --guide    the tanks' pick-up, ranged walks, stray dots, Molgeim's last rune, the burst
    iron_assembly.py --ahead --window <report or trace>...  the same over a set of pulls, against the old ones
    iron_assembly.py --window <report>...  the guide figures over every pull a window report lists, per composition

What the generic views miss here:

- **Hard mode is the kill order, not the toggle.** `hdr.cfg.hardmode` only says the server would allow
  it; the hard mode loot needs Steelbreaker to die last. The `ironassembly.alive` mask (bit 0
  Steelbreaker, 1 Molgeim, 2 Brundir) stops at the last member standing, so a last value of 1 on a kill
  is a hard mode kill.
- **Each phase-3 death feeds Steelbreaker.** Electrical Charge is +25% damage and a heal of ~9.7% of
  his bar per player death, a Meltdown included, so the count of charges is the clock the raid races.
- **High Voltage kills, but rarely starts it.** It hits every member every 3 s and scales with the
  charges, so the cascade's cause is whatever raised the count first, or the healers running dry.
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
from raidobs.corpus import low_priority, readers  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.geometry import at, dist2, frames  # noqa: E402
from raidobs.healing import Judge, judged_row, judged_window, show_judged  # noqa: E402
from raidobs.paths import LOG_ROOT  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, notes, own_blow_spell  # noqa: E402

ENCOUNTER = "iron-assembly"

NPC_STEELBREAKER = 32867
NPC_MOLGEIM = 32927
NPC_BRUNDIR = 32857
MEMBERS = {NPC_STEELBREAKER: "Steelbreaker", NPC_MOLGEIM: "Molgeim", NPC_BRUNDIR: "Brundir"}
MASK_BITS = ((1, "Steelbreaker"), (2, "Molgeim"), (4, "Brundir"))

SPELL_FUSION_PUNCH = (61903, 63493)
SPELL_OVERWHELMING_POWER = (61888, 64637)
SPELL_ELECTRICAL_CHARGE = 61902
SPELL_REBIRTH = (48477, 26994, 20748, 20747, 20742, 20739, 20484)
# Each death is stamped on its own bot's tick, so a blast's victims land up to ~0.3 s either side of the
# carrier's aura ending.
BLAST_WINDOW_MS = 500

# Fusion Punch's 3 s cast plus a tick's slack: a verdict or a button noted this close before the hit was for it.
PUNCH_CAST_WINDOW_MS = 3500

# Anchor + 30 yd at 315 degrees, ULDUAR_IRON_ASSEMBLY_MELTDOWN_POINT in the strategy.
MELTDOWN_POINT = (1608.39, 99.81)
# A healer this dry casts nothing that matters to the next High Voltage tick.
DRY_MANA_PCT = 10.0
# Hymn of Hope's cast, not the 64904 buff it pulses. Innervate is read on its target.
SPELL_INNERVATE = 29166
MANA_RETURNS = {34433: "Shadowfiend", 64901: "Hymn of Hope", 16190: "Mana Tide Totem", SPELL_INNERVATE: "Innervate",
                54428: "Divine Plea"}

# ULDUAR_IRON_ASSEMBLY_REBUFF_WINDOW_MS: how long after a tank rises the strategy puts its raid buffs back.
REBUFF_WINDOW_MS = 30000
# A single-target heal's range, and the per-snapshot drift that still reads as standing.
HEAL_REACH = 40.0
STILL_YD = 0.3
# A group buff and its single counterpart are one buff to the tank. Blessings fold Greater into the single.
RAID_BUFFS = {"Mark of the Wild": "Mark of the Wild", "Gift of the Wild": "Mark of the Wild",
              "Power Word: Fortitude": "Fortitude", "Prayer of Fortitude": "Fortitude",
              "Arcane Intellect": "Arcane Intellect", "Arcane Brilliance": "Arcane Intellect"}
HELD_AT_DEATH_MS = 250
CLASS_PALADIN = 2

# The buttons the punch node and the tanks' class nodes share, plus the two whose Forbearance locks out
# Divine Protection. Lay on Hands counts only on the caster itself, the one cast that puts it up.
TANK_DEFENSIVES = {12975: "Last Stand", 871: "Shield Wall", 498: "Divine Protection", 22812: "Barkskin",
                   22842: "Frenzied Regeneration", 61336: "Survival Instincts", 48707: "Anti-Magic Shell",
                   55233: "Vampiric Blood", 48792: "Icebound Fortitude", 642: "Divine Shield"}
SPELL_LAY_ON_HANDS = (48788, 27154, 10310, 2800, 633)
# Snapshots come every ~250 ms and a dead member drops out of them, so an older row says nothing about now.
SNAPSHOT_FRESH_MS = 1000

# hall floor, same Z as ULDUAR_IRON_ASSEMBLY_ANCHOR. a member this far under it is walking down a hole in the floor
FLOOR_Z = 427.27
SUNK_YD = 3.0

SPELL_RUNE_OF_POWER = 63513
SPELL_RUNE_OF_DEATH = (62269, 63490)
RUNE_LIFETIME_MS = 37000
RUNE_YD = 5.0
RUNE_BESIDE_YD = 8.5
RUNE_OF_DEATH_YD = 15.4
RUNE_OF_DEATH_ROUTE_YD = 18.5
OPENING_STACK = (1577.18, 121.02)
VERDICT_MATCH_YD = 2.0

CLASS_HUNTER = 3
CLASS_NAMES = {1: "warrior", CLASS_PALADIN: "paladin", 6: "death knight", 11: "druid"}
TANK_WALK = "iron assembly tank assignment action"
RAID_WALK = "iron assembly raid position action"
REACH_WALKS = {"ranged": "reach spell", "heal": "reach party member to heal"}
PICKUP_WINDOW_MS = 40000
PICKUP_AIM_MS = 4000
PICKUP_LATE_MS = 9000
PULLED_BACK_MS = 3000
SLICE_MS = 5000
SLICE_ORDERS = 5
BURST_MS = 10000
BURST_PASS = 0.85
AT_RUNE_YD = 14.0
HUNTER_SHOT_YD = 14.0
AT_RUNE_PASS = 0.5
BACK_PASS = 0.8
LAST_RUNE_SHORT_MS = 15000
PUNCH_DOT_MS = 4600
PUNCH_KILL_MS = 200
AHEAD_ALONE_MS = 60000


def mine(trace: Trace) -> bool:
    return encounter_of(trace) == ENCOUNTER


def alive_rows(trace: Trace) -> list[tuple[int, int]]:
    """(t, mask) per `ironassembly.alive` row that parses."""
    out = []
    for rec in notes(trace, "ironassembly.alive"):
        text = str(rec.get("txt", "")).strip()
        if text.isdigit():
            out.append((rec["t"], int(text)))
    return out


def transitions(trace: Trace) -> list[tuple[int, int, int]]:
    """(t, before, after) for each change of the mask, repeated rows of one value folded."""
    out = []
    last = None
    for t, mask in alive_rows(trace):
        if last is not None and mask != last:
            out.append((t, last, mask))
        last = mask
    return out


def names_of(mask: int) -> list[str]:
    return [name for bit, name in MASK_BITS if mask & bit]


def last_standing(trace: Trace) -> str | None:
    rows = alive_rows(trace)
    if not rows:
        return None
    left = names_of(rows[-1][1])
    return left[0] if len(left) == 1 else None


def outcome(trace: Trace) -> str:
    ends = trace.of("end")
    return ends[-1].get("out", "?") if ends else "?"


def empowered_at(trace: Trace) -> int | None:
    """When Steelbreaker became the last one up, which is his empowered phase."""
    for t, _, after in transitions(trace):
        if after == 1:
            return t
    return None


def mask_at(trace: Trace, t: int) -> int:
    mask = 7
    for row_t, row_mask in alive_rows(trace):
        if row_t > t:
            break
        mask = row_mask
    return mask


def phase_label(mask: int) -> str:
    left = names_of(mask)
    if len(left) == 3:
        return "all three"
    return " + ".join(left) if left else "none"


def charges_before(trace: Trace, t: int) -> int:
    return sum(1 for rec in trace.of("cast")
               if rec.get("sp") == SPELL_ELECTRICAL_CHARGE and rec["t"] < t)


class Samples:
    """Snapshot hp, mana and position per roster guid, read back at any time."""

    def __init__(self, trace: Trace):
        roster = {member["g"] for member in trace.header.get("roster", [])}
        self.rows = collections.defaultdict(list)
        self.boss = {}
        for snap in frames(trace):
            for row in snap.get("u", []):
                if row[0] in roster:
                    self.rows[row[0]].append((snap["t"], row))
                elif trace.entries.get(row[0]) in MEMBERS:
                    self.boss.setdefault(trace.entries[row[0]], []).append((snap["t"], row))
        self.times = {guid: [t for t, _ in rows] for guid, rows in self.rows.items()}

    def sample(self, guid: int, t: int):
        """(t, row) of the last sample at or before `t`, or None."""
        times = self.times.get(guid)
        if not times:
            return None
        index = bisect.bisect_right(times, t) - 1
        return self.rows[guid][index] if index >= 0 else None

    def at(self, guid: int, t: int):
        found = self.sample(guid, t)
        return found[1] if found else None

    def boss_hp(self, entry: int, t: int) -> float | None:
        rows = [row for row_t, row in self.boss.get(entry, []) if row_t <= t]
        return rows[-1][5] if rows else None


def healers(trace: Trace) -> list[int]:
    return [member["g"] for member in trace.header.get("roster", []) if member.get("r") == "heal"]


def mana_line(trace: Trace, samples: Samples, t: int) -> str:
    parts = []
    for guid in healers(trace):
        row = samples.at(guid, t)
        if row is None:
            continue
        parts.append(f"{trace.name(guid)} {row[6]:.0f}%" if row[5] > 0 else f"{trace.name(guid)} dead")
    return ", ".join(parts)


def dry_at(trace: Trace, samples: Samples) -> dict[int, int]:
    """Per healer, the first sample it was alive under DRY_MANA_PCT mana."""
    out = {}
    for guid in healers(trace):
        for t, row in samples.rows.get(guid, []):
            if t >= 0 and row[5] > 0 and len(row) > 6 and row[6] < DRY_MANA_PCT:
                out[guid] = t
                break
    return out


def show_banner(trace: Trace) -> None:
    print(f"ASSEMBLY OF IRON  {trace.path.name}")
    if not mine(trace):
        print("  not an Assembly of Iron pull, every section below reads empty")
        return
    out = outcome(trace)
    last = last_standing(trace)
    toggle = (trace.header.get("cfg", {}).get("hardmode", {}) or {}).get(ENCOUNTER)
    if not alive_rows(trace):
        verdict = "no ironassembly.alive rows, kill order unknown"
    elif last == "Steelbreaker":
        verdict = ("hard mode triggered: Steelbreaker died last" if out == "kill"
                   else "hard mode order: Steelbreaker was the last one up")
    else:
        verdict = f"normal mode order: {last or 'more than one'} was the last one up"
    print(f"  outcome {out}, {verdict} (toggle {'on' if toggle else 'off'})")


def show_phases(trace: Trace) -> None:
    print("PHASES")
    if not mine(trace):
        return
    samples = Samples(trace)
    print(f"  0:00.000  all three up, healer mana {mana_line(trace, samples, 0)}")
    for t, before, after in transitions(trace):
        gone = [name for name in names_of(before) if name not in names_of(after)]
        print(f"  {clock(t)}  {', '.join(gone) or '?'} died, {phase_label(after)} left, "
              f"healer mana {mana_line(trace, samples, t)}")
    empowered = empowered_at(trace)
    ends = trace.of("end")
    if empowered is not None and ends:
        hp = samples.boss_hp(NPC_STEELBREAKER, ends[-1]["t"])
        low = min((row[5] for row_t, row in samples.boss.get(NPC_STEELBREAKER, []) if row_t >= empowered),
                  default=None)
        line = f"  Steelbreaker alone for {(ends[-1]['t'] - empowered) / 1000:.0f}s"
        if low is not None:
            line += f", lowest {low:.1f}%"
        if hp is not None and outcome(trace) != "kill":
            line += f", {hp:.1f}% at the end"
        print(line)
    dry = dry_at(trace, samples)
    if dry:
        shown = ", ".join(f"{trace.name(guid)} {clock(t)}" for guid, t in sorted(dry.items(), key=lambda kv: kv[1]))
        print(f"  healers under {DRY_MANA_PCT:.0f}% mana from: {shown}")
    team = set(healers(trace))
    for rec in trace.of("cast"):
        name = MANA_RETURNS.get(rec.get("sp"))
        target = rec.get("tgt") if rec.get("sp") == SPELL_INNERVATE else rec.get("s")
        if not name or target not in team:
            continue
        row = samples.at(target, rec["t"] - 1)
        mana = f" at {row[6]:.0f}% mana" if row is not None else ""
        on = f" on {trace.name(target)}" if target != rec.get("s") else ""
        print(f"  {clock(rec['t'])}  {name} from {trace.name(rec.get('s'))}{on}{mana}")


def punch_lines(trace: Trace, start: int, deaths: dict, phase: bool = False) -> list[tuple[int, str]]:
    """(t, line) per Fusion Punch from `start`: the strategy's verdict on it (`ironassembly.punch`, what it
    expected to land and whether that left the tank under the floor) and the button it spent."""
    verdict = collections.defaultdict(list)
    for rec in notes(trace, "ironassembly.punch"):
        verdict[rec["g"]].append(rec)
    defensive = collections.defaultdict(list)
    for rec in notes(trace, "ironassembly.punchdef"):
        defensive[rec["g"]].append(rec)
    lines = []
    for rec in trace.of("dmg"):
        if rec.get("sp") not in SPELL_FUSION_PUNCH or rec["t"] < start:
            continue
        target = rec["d"]
        seen = [note for note in verdict[target]
                if 0 <= rec["t"] - note["t"] <= PUNCH_CAST_WINDOW_MS and note.get("txt") != "idle"]
        pick = [note for note in defensive[target] if 0 <= rec["t"] - note["t"] <= PUNCH_CAST_WINDOW_MS]
        killed = any(0 <= d["t"] - rec["t"] <= 200 for d in deaths.get(target, []))
        where = f"{phase_label(mask_at(trace, rec['t']))}: " if phase else ""
        line = (f"  {clock(rec['t'])}  {where}Fusion Punch {trace.name(target)} {rec.get('a', 0) / 1000:.1f}k"
                f" at {rec.get('hp', 0):.0f}%, {charges_before(trace, rec['t'])} charge(s)")
        if rec.get("rs"):
            line += f", {rec['rs'] / 1000:.1f}k resisted"
        if rec.get("ab"):
            line += f", {rec['ab'] / 1000:.1f}k absorbed"
        if seen:
            call, _, expected = str(seen[-1].get("txt", "")).partition(" ")
            line += f", expected {expected} ({'under the floor' if call == 'under' else call})"
        line += f", defensive {pick[-1].get('txt')}" if pick else ", no defensive"
        if killed:
            line += "  KILLED"
        lines.append((rec["t"], line))
    return lines


def show_punches(trace: Trace) -> None:
    """Every Fusion Punch, every phase: before Steelbreaker is alone one can still kill a tank that is low."""
    print("FUSION PUNCHES")
    if not mine(trace):
        return
    deaths = {}
    for death in combat_deaths(trace):
        deaths.setdefault(death["g"], []).append(death)
    lines = punch_lines(trace, 0, deaths, phase=True)
    if not lines:
        print("  none")
    for _, line in sorted(lines, key=lambda item: item[0]):
        print(line)


def show_empowered(trace: Trace) -> None:
    """Overwhelming Power carriers with whoever their blast killed, every Fusion Punch and every Rebirth once
    Steelbreaker is alone."""
    print("STEELBREAKER ALONE")
    if not mine(trace):
        return
    start = empowered_at(trace)
    if start is None:
        print("  never reached")
        return
    deaths = {}
    for death in combat_deaths(trace):
        deaths.setdefault(death["g"], []).append(death)
    lines = []
    for rec in trace.of("aura"):
        if rec.get("sp") not in SPELL_OVERWHELMING_POWER or rec.get("r"):
            continue
        carrier = rec.get("d")
        ended = next((other["t"] for other in trace.of("aura")
                      if other.get("sp") == rec["sp"] and other.get("d") == carrier and other.get("r")
                      and other["t"] > rec["t"]), None)
        fate = "still up at the end"
        if ended is not None:
            died = next((d for d in deaths.get(carrier, []) if abs(d["t"] - ended) <= BLAST_WINDOW_MS), None)
            if died is None:
                fate = f"off at {clock(ended)}, carrier alive"
            elif mechanic(trace, died) == "Meltdown":
                spot = dist2((died.get("x", 0), died.get("y", 0)), MELTDOWN_POINT)
                fate = f"Meltdown at {clock(ended)}, {spot:.0f} yd from the Meltdown point"
                caught = sum(1 for guid, rows in deaths.items() if guid != carrier for d in rows
                             if abs(d["t"] - ended) <= BLAST_WINDOW_MS and mechanic(trace, d) == "Meltdown")
                if caught:
                    fate += f", {caught} more killed"
            else:
                fate = (f"carrier died at {clock(ended)} to {mechanic(trace, died)}, "
                        f"{(ended - rec['t']) / 1000:.0f}s in")
        lines.append((rec["t"], f"  {clock(rec['t'])}  Overwhelming Power on {trace.name(carrier)}: {fate}"))
    lines.extend(punch_lines(trace, start, deaths))
    for rec in trace.of("cast"):
        if rec.get("sp") in SPELL_REBIRTH and rec["t"] >= start:
            target = rec.get("tgt")
            lines.append((rec["t"], f"  {clock(rec['t'])}  Rebirth from {trace.name(rec.get('s'))} on "
                                    f"{trace.name(target)} ({trace.role(target)})"))
    for _, line in sorted(lines, key=lambda item: item[0]):
        print(line)


def raid_buff(name: str | None) -> str | None:
    """The buff a tank loses on dying and the strategy puts back, or None for anything else."""
    if not name:
        return None
    if name.startswith("Greater Blessing of "):
        return name[len("Greater "):]
    return name if name.startswith("Blessing of ") else RAID_BUFFS.get(name)


def held_raid_buffs(trace: Trace, death: dict) -> set[str]:
    """Dying strips every buff, so one held to the end reads removed at the death or a tick before it."""
    return {buff for row in death.get("auras") or []
            if len(row) > 5 and (row[5] == -1 or row[5] >= death["t"] - HELD_AT_DEATH_MS)
            for buff in [raid_buff(trace.spells.get(row[0]))] if buff}


def raid_buffs_since(trace: Trace, guid: int, start: int, until: int) -> set[str]:
    """The raid buffs on `guid` at `until`, from its aura rows since `start` (a rise, so it held none then)."""
    held = set()
    for rec in trace.of("aura"):
        buff = raid_buff(trace.spells.get(rec.get("sp")))
        if rec.get("d") != guid or not buff or not start <= rec["t"] <= until:
            continue
        if rec.get("r"):
            held.discard(buff)
        else:
            held.add(buff)
    return held


def walk_back(trace: Trace, samples: Samples, guid: int, up: int, until: int) -> str:
    """How long a risen tank took to get a living healer within HEAL_REACH, and its longest stand on the way:
    a Soulstone raises it at the Meltdown point, out of every healer's reach."""
    healer_ids = [h for h in healers(trace) if h != guid]
    stood = longest = 0
    last = None
    for t, row in samples.rows.get(guid, []):
        if t < up or t > until or row[5] <= 0:
            continue
        reachable = (samples.at(h, t) for h in healer_ids)
        if any(other is not None and other[5] > 0 and dist2(row[1:3], other[1:3]) <= HEAL_REACH
               for other in reachable):
            reached = "at once" if t == up else f"after {(t - up) / 1000:.1f}s"
            return f"a healer in {HEAL_REACH:.0f} yd {reached}, stood {longest / 1000:.1f}s on the way"
        if last is not None:
            stood = stood + (t - last[0]) if dist2(row[1:3], last[1][1:3]) < STILL_YD else 0
            longest = max(longest, stood)
        last = (t, row)
    return f"no healer in {HEAL_REACH:.0f} yd before {clock(until)}, stood {longest / 1000:.1f}s"


def show_revived(trace: Trace) -> None:
    """Every tank that stood up again mid pull, the raid buffs that went back on it inside the rebuff window,
    the `ironassembly.rebuff` verdicts that left one off, and which of the buffs it died with the first time
    it lacked at its next death or the pull's end."""
    print("REVIVED TANKS")
    if not mine(trace):
        return
    samples = Samples(trace)
    deaths = collections.defaultdict(list)
    for death in combat_deaths(trace):
        if trace.role(death["g"]) == "tank":
            deaths[death["g"]].append(death)
    ends = trace.of("end")
    classes = {member["g"]: member.get("c") for member in trace.header.get("roster", [])}
    lines = []
    for guid, rows in deaths.items():
        before = held_raid_buffs(trace, rows[0])
        if classes.get(guid) != CLASS_PALADIN:
            # the strategy only puts it back on a paladin tank
            before.discard("Arcane Intellect")
        for index, death in enumerate(rows):
            later = rows[index + 1] if index + 1 < len(rows) else None
            rose = next(((t, row) for t, row in samples.rows.get(guid, [])
                         if t > death["t"] and row[5] > 0 and (later is None or t < later["t"])), None)
            if rose is None:
                continue
            up, row = rose
            end = up + REBUFF_WINDOW_MS
            # The first live sample can trail the rise by a snapshot. Nothing lands on a corpse, so count
            # from the death.
            since = death["t"] + 1
            lines.append((up, f"  {clock(up)}  {trace.name(guid)} up at {row[5]:.0f}%, dead since {clock(death['t'])}"))
            walk_until = later["t"] if later is not None else (ends[-1]["t"] if ends else up + REBUFF_WINDOW_MS)
            lines.append((up, f"  {clock(up)}    walk: {walk_back(trace, samples, guid, up, walk_until)}"))
            for rec in trace.of("aura"):
                if rec.get("d") == guid and not rec.get("r") and since <= rec["t"] <= end \
                        and raid_buff(trace.spells.get(rec.get("sp"))):
                    lines.append((rec["t"], f"  {clock(rec['t'])}    {trace.spells[rec['sp']]} from "
                                            f"{trace.name(rec.get('s'))}"))
            for rec in notes(trace, "ironassembly.rebuff"):
                how, _, about = str(rec.get("txt", "")).partition(" ")
                if since <= rec["t"] <= end and about == str(guid) and how in ("none:nobody", "hold:cast"):
                    lines.append((rec["t"], f"  {clock(rec['t'])}    {trace.name(rec.get('g'))}: {how}"))
            if later is not None:
                t, label, held = later["t"], "died again", held_raid_buffs(trace, later)
            elif ends:
                t, label = ends[-1]["t"], "at the end"
                held = raid_buffs_since(trace, guid, since, t)
            else:
                continue
            lost = sorted(before - held)
            lines.append((t, f"  {clock(t)}  {trace.name(guid)} {label}, "
                             f"{'without ' + ', '.join(lost) if lost else 'every raid buff back'}"))
    if not lines:
        print("  none")
    for _, line in sorted(lines, key=lambda item: item[0]):
        print(line)


def hitting(trace: Trace, samples: Samples, guid: int, t: int) -> list[str]:
    """The council members whose snapshot target at `t` was `guid`."""
    out = []
    for entry, name in MEMBERS.items():
        rows = samples.boss.get(entry, [])
        index = bisect.bisect_right([row_t for row_t, _ in rows], t) - 1
        if index < 0 or t - rows[index][0] > SNAPSHOT_FRESH_MS:
            continue
        row = rows[index][1]
        if row[5] > 0 and row[7] == guid:
            out.append(name)
    return out


def punch_windows(trace: Trace) -> dict[int, list[tuple[int, int]]]:
    """Per tank, (verdict, landing) for every punch read `under`: what the punch node casts in between is its."""
    landings = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("sp") in SPELL_FUSION_PUNCH:
            landings[rec["d"]].append(rec["t"])
    out = collections.defaultdict(list)
    for rec in notes(trace, "ironassembly.punch"):
        if str(rec.get("txt", "")).startswith("under"):
            hit = next((t for t in landings[rec["g"]] if 0 <= t - rec["t"] <= PUNCH_CAST_WINDOW_MS),
                       rec["t"] + PUNCH_CAST_WINDOW_MS)
            out[rec["g"]].append((rec["t"], hit))
    return out


def show_defensives(trace: Trace) -> None:
    """Every tank defensive and the bubble or self Lay on Hands that locks Divine Protection: the tank's
    health, which council member was on it, and whether the punch node or a class node cast it. A class
    cast with nothing on the tank is one the hold should have kept."""
    print("TANK DEFENSIVES")
    if not mine(trace):
        return
    samples = Samples(trace)
    windows = punch_windows(trace)
    loose = 0
    shown = 0
    for rec in trace.of("cast"):
        caster, spell, t = rec.get("s"), rec.get("sp"), rec["t"]
        if trace.role(caster) != "tank":
            continue
        if spell in SPELL_LAY_ON_HANDS and rec.get("tgt") in (0, caster):
            name = "Lay on Hands"
        else:
            name = TANK_DEFENSIVES.get(spell)
        if not name:
            continue
        found = samples.sample(caster, t - 1)
        health = f" at {found[1][5]:.0f}%" if found else ""
        # A council hit between that sample and the cast is what the class node saw.
        hit = found and next((d for d in reversed(trace.of("dmg")) if d.get("d") == caster
                              and found[0] < d["t"] <= t and trace.entries.get(d.get("s")) in MEMBERS), None)
        if hit:
            health += f" before a {hit.get('a', 0) / 1000:.1f}k {trace.spells.get(hit.get('sp')) or 'melee'}"
        on = hitting(trace, samples, caster, t)
        node = "punch node" if any(start <= t <= end for start, end in windows[caster]) else "class node"
        if node == "class node" and not on:
            loose += 1
        print(f"  {clock(t)}  {trace.name(caster)} {name}{health}, "
              f"{' and '.join(on) + ' on it' if on else 'nothing on it'} ({node})")
        shown += 1
    if not shown:
        print("  none")
    else:
        print(f"  class casts with nothing on the tank: {loose}")


def show_floor(trace: Trace) -> None:
    """Members that sank under the hall floor, and where they were walking when it started."""
    print("BELOW THE FLOOR")
    if not mine(trace):
        return
    samples = Samples(trace)
    moves = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok"):
            moves[rec["g"]].append(rec)
    spots = collections.defaultdict(list)
    for rec in notes(trace, "ironassembly.spot"):
        spots[rec["g"]].append(rec)
    deaths = {}
    for death in combat_deaths(trace):
        deaths.setdefault(death["g"], []).append(death["t"])
    lines = []
    for guid, rows in samples.rows.items():
        sunk = next(((t, row) for t, row in rows if t >= 0 and row[5] > 0 and row[3] < FLOOR_Z - SUNK_YD), None)
        if sunk is None:
            continue
        t, row = sunk
        move = next((rec for rec in reversed(moves[guid]) if rec["t"] <= t), None)
        spot = next((rec["txt"] for rec in reversed(spots[guid]) if rec["t"] <= t), None)
        lowest = min(r[3] for row_t, r in rows if row_t >= t)
        line = f"  {clock(t)}  {trace.name(guid)} ({trace.role(guid)}) sank at ({row[1]:.1f}, {row[2]:.1f})"
        if move:
            line += f", walking to ({move['x']:.1f}, {move['y']:.1f}) by {move.get('by') or '?'}"
        if spot:
            line += f", spot {spot}"
        line += f", down to Z {lowest:.0f}"
        died = next((d for d in deaths.get(guid, []) if d >= t), None)
        if died is not None:
            line += f", died at {clock(died)}"
        lines.append((t, line))
    for _, line in sorted(lines):
        print(line)
    if not lines:
        print("  none")


def mechanic(trace: Trace, death: dict) -> str:
    killer = death.get("killer")
    rewind = death.get("rewind") or []
    spell_id = rewind[-1][2] if rewind else 0
    if killer == death["g"]:
        held = {row[0] for row in death.get("auras") or []}
        if held & set(SPELL_OVERWHELMING_POWER):
            return "Meltdown"
        own = own_blow_spell(death)
        return (trace.spells.get(own) or f"spell {own}") if own else "own blow"
    if spell_id:
        return trace.spells.get(spell_id) or f"spell {spell_id}"
    who = MEMBERS.get(trace.entries.get(killer), trace.name(killer))
    return f"{who} melee on a {'tank' if trace.role(death['g']) == 'tank' else 'non-tank'}"


def brundirs_aftermath(trace: Trace) -> tuple[int, int] | None:
    """(start, end) of the phase from Brundir's death to Molgeim's, or to the pull's end if he outlived it."""
    start = next((t for t, before, after in transitions(trace) if before & 4 and not after & 4 and after & 2), None)
    if start is None:
        return None
    ends = trace.of("end")
    last = ends[-1]["t"] if ends else start
    return start, next((t for t, before, after in transitions(trace) if t > start and before & 2 and not after & 2),
                       last)


def power_runes(trace: Trace) -> list[tuple[int, tuple, str]]:
    """(laid, spot, whose feet) per Rune of Power. The rune is no snapshot unit: it lies where its caster stood."""
    out = []
    for rec in trace.of("cast"):
        spot = at(trace, rec.get("s"), rec["t"]) if rec.get("sp") == SPELL_RUNE_OF_POWER else None
        if spot is not None:
            out.append((rec["t"], spot, MEMBERS.get(trace.entries.get(rec["s"]), "?")))
    return out


def rune_verdicts(trace: Trace, start: int, end: int) -> list[tuple[int, int, int, str, tuple | None]]:
    """(caster, from, until, verdict, rune spot) per `ironassembly.rune` row inside the phase. A row holds until
    the caster's next one or its death."""
    rows = collections.defaultdict(list)
    for rec in notes(trace, "ironassembly.rune"):
        rows[rec["g"]].append(rec)
    deaths = collections.defaultdict(list)
    for death in combat_deaths(trace):
        deaths[death["g"]].append(death["t"])
    out = []
    for guid, mine_rows in rows.items():
        for index, rec in enumerate(mine_rows):
            until = mine_rows[index + 1]["t"] if index + 1 < len(mine_rows) else end
            until = min([until, end] + [t for t in deaths[guid] if t >= rec["t"]])
            since = max(rec["t"], start)
            if until <= since:
                continue
            word, _, where = str(rec.get("txt", "")).partition(" ")
            spot = tuple(float(part) for part in where.split(",")[:2]) if where else None
            out.append((guid, since, until, word, spot))
    return out


def rune_use(trace: Trace) -> dict | None:
    """What `show_runes` prints, in ms: `runes` in the order laid, `inside` per damage dealer, `boss` and
    `death` as time per band, `verdicts` summed over the `casters` that wrote any."""
    phase = brundirs_aftermath(trace)
    if phase is None:
        return None
    start, end = phase
    dealers = [m["g"] for m in trace.header.get("roster", []) if m.get("r") in ("ranged", "melee")]
    molgeim = {guid for guid, entry in trace.entries.items() if entry == NPC_MOLGEIM}
    runes = [{"laid": laid, "spot": spot, "who": who, "from": max(laid, start),
              "until": min(laid + RUNE_LIFETIME_MS, end), "ranged": 0, "melee": 0, "death": None,
              "verdicts": collections.Counter()}
             for laid, spot, who in power_runes(trace) if laid < end and laid + RUNE_LIFETIME_MS > start]
    use = {"start": start, "end": end, "runes": runes, "inside": collections.Counter({guid: 0 for guid in dealers}),
           "boss": collections.Counter(), "death": collections.Counter(), "verdicts": collections.Counter()}

    rows = rune_verdicts(trace, start, end)
    use["casters"] = len({row[0] for row in rows})
    for _, since, until, word, spot in rows:
        use["verdicts"][word] += until - since
        about = [rune for rune in runes if spot and rune["from"] <= since < rune["until"]
                 and dist2(spot, rune["spot"]) <= VERDICT_MATCH_YD]
        if about:
            about[-1]["verdicts"][word] += until - since

    shots = [snap for snap in frames(trace) if start <= snap["t"] < end]
    for snap, after in zip(shots, shots[1:] + [{"t": end}]):
        ms = after["t"] - snap["t"]
        deadly = [row[1:3] for row in snap.get("hz", []) if row[0] in SPELL_RUNE_OF_DEATH]
        live = [rune for rune in runes if rune["from"] <= snap["t"] < rune["until"]]
        units = {row[0]: row[1:3] for row in snap.get("u", []) if row[5] > 0}
        for rune in live:
            gaps = [dist2(rune["spot"], spot) for spot in deadly]
            if gaps:
                rune["death"] = min(gaps + ([] if rune["death"] is None else [rune["death"]]))
        for guid in dealers:
            here = [rune for rune in live if guid in units and dist2(units[guid], rune["spot"]) <= RUNE_YD]
            if not here:
                continue
            here[-1][trace.role(guid)] += ms
            use["inside"][guid] += ms
            gap = min((dist2(units[guid], spot) for spot in deadly), default=None)
            if gap is not None:
                use["death"]["in" if gap < RUNE_OF_DEATH_YD else "edge" if gap < RUNE_OF_DEATH_ROUTE_YD
                             else "clear"] += ms
        for guid in molgeim & units.keys():
            if live:
                gap = min(dist2(units[guid], rune["spot"]) for rune in live)
                use["boss"]["in" if gap <= RUNE_YD else "beside" if gap <= RUNE_BESIDE_YD else "off"] += ms
    return use


def verdict_line(verdicts, casters: int) -> str:
    return ", ".join(f"{word} {ms / 1000 / casters:.0f}s" for word, ms in verdicts.most_common())


def show_runes(trace: Trace) -> None:
    """Molgeim's phase after Brundir's death: each Rune of Power with the damage dealers in it, the strategy's
    verdict on it (`ironassembly.rune`) and the nearest Rune of Death, then each dealer's and Molgeim's time at one."""
    print("RUNES AFTER BRUNDIR")
    if not mine(trace):
        return
    use = rune_use(trace)
    if use is None:
        print("  Brundir did not die before Molgeim")
        return
    print(f"  Molgeim's phase {clock(use['start'])} to {clock(use['end'])}, {(use['end'] - use['start']) / 1000:.1f}s")
    for rune in use["runes"]:
        ms = max(rune["until"] - rune["from"], 1)
        line = (f"  {clock(rune['laid'])}  on {rune['who']}, {dist2(rune['spot'], OPENING_STACK):.0f} yd from the "
                f"stack, {ms / 1000:.0f}s of the phase, {rune['ranged'] / ms:.1f} ranged and {rune['melee'] / ms:.1f} "
                f"melee in it, ")
        line += "no Rune of Death" if rune["death"] is None else f"Rune of Death {rune['death']:.1f} yd off"
        if rune["verdicts"]:
            line += f"; casters read {verdict_line(rune['verdicts'], use['casters'])}"
        print(line)
    if not use["runes"]:
        print("  no Rune of Power")
    print("  verdict per caster: "
          + (verdict_line(use["verdicts"], use["casters"]) if use["casters"] else "no ironassembly.rune rows"))
    for role in ("ranged", "melee"):
        shown = sorted(((ms, trace.name(guid)) for guid, ms in use["inside"].items() if trace.role(guid) == role),
                       reverse=True)
        if shown:
            print(f"  {role} in a rune, mean {sum(ms for ms, _ in shown) / 1000 / len(shown):.1f}s: "
                  + ", ".join(f"{name} {ms / 1000:.0f}s" for ms, name in shown))
    boss, death = use["boss"], use["death"]
    print(f"  Molgeim: {boss['in'] / 1000:.1f}s in a rune, {boss['beside'] / 1000:.1f}s within {RUNE_BESIDE_YD} yd "
          f"of one, {boss['off'] / 1000:.1f}s further off")
    print(f"  dealer-seconds in a rune with a Rune of Death up: {death['in'] / 1000:.1f}s inside its "
          f"{RUNE_OF_DEATH_YD} yd, {death['edge'] / 1000:.1f}s under {RUNE_OF_DEATH_ROUTE_YD}, "
          f"{death['clear'] / 1000:.1f}s beyond")
    killed = [rec for rec in combat_deaths(trace) if mechanic(trace, rec) == "Rune of Death"]
    print(f"  deaths to a Rune of Death: {len(killed)}"
          + "".join(f", {trace.name(rec['g'])} ({trace.role(rec['g'])}) {clock(rec['t'])}" for rec in killed))


def show_deaths(trace: Trace) -> None:
    print("DEATHS BY MECHANIC")
    if not mine(trace):
        return
    per_phase = collections.defaultdict(collections.Counter)
    order = []
    for death in combat_deaths(trace):
        label = phase_label(mask_at(trace, death["t"]))
        if label not in order:
            order.append(label)
        per_phase[label][mechanic(trace, death)] += 1
    if not order:
        print("  none")
    for label in order:
        counts = per_phase[label]
        print(f"  {label} up: {sum(counts.values())}")
        for name, n in counts.most_common():
            print(f"    {n:3d}  {name}")
    first = next((d for d in combat_deaths(trace) if mask_at(trace, d["t"]) == 1
                  and mechanic(trace, d) != "Meltdown"), None)
    if first:
        print(f"  first death alone with Steelbreaker that was not a Meltdown: {trace.name(first['g'])} "
              f"({trace.role(first['g'])}) at {clock(first['t'])}, {mechanic(trace, first)}")


def hold_at_pull(trace: Trace, samples: Samples) -> dict[str, tuple[str, int | None]]:
    """Per member, its tank's class at the pull and since when that tank held it for good, None when it still
    lost it after PICKUP_WINDOW_MS."""
    classes = {member["g"]: member.get("c") for member in trace.header.get("roster", [])}
    out = {}
    for rec in notes(trace, "ironassembly.tank"):
        guid, _, name = str(rec.get("txt", "")).partition(" ")
        entry = trace.entries.get(int(guid)) if guid.isdigit() else None
        if rec["t"] > BURST_MS or entry not in MEMBERS or MEMBERS[entry] in out or name != MEMBERS[entry].lower():
            continue
        since = None
        for t, row in samples.boss.get(entry, []):
            if t > PICKUP_WINDOW_MS:
                break
            since = None if row[7] != rec["g"] else t if since is None else since
        out[MEMBERS[entry]] = (CLASS_NAMES.get(classes.get(rec["g"]), "?"), since)
    return out


def pulled_back_s(trace: Trace, samples: Samples) -> int:
    """Seconds in which a tank that holds its own boss was sent back to it off the walk to its spot."""
    own, walked, seconds = {}, {}, set()
    for rec in trace.of("note", "move"):
        guid = rec.get("g")
        if rec["e"] == "note":
            if rec.get("k") == "ironassembly.tank":
                boss = str(rec.get("txt", "")).split(" ")[0]
                own[guid] = int(boss) if boss.isdigit() else None
            continue
        if not rec.get("ok") or not own.get(guid):
            continue
        rows = samples.boss.get(trace.entries.get(own[guid]), [])
        index = bisect.bisect_right(rows, rec["t"], key=lambda item: item[0]) - 1
        if index < 0 or rows[index][1][7] != guid:
            continue
        if rec.get("by") == TANK_WALK:
            walked[guid] = rec["t"]
        elif rec.get("by") == "reach melee" and rec["t"] - walked.get(guid, -PULLED_BACK_MS) < PULLED_BACK_MS:
            seconds.add((guid, rec["t"] // 1000))
    return len(seconds)


def back_and_forth_s(trace: Trace, start: int, end: int) -> dict[str, int]:
    """Seconds per role, in SLICE_MS slices of the phase, in which the walk to the raid spot and the walk to a
    target both gave SLICE_ORDERS orders."""
    orders = {role: collections.Counter() for role in REACH_WALKS}
    for rec in trace.of("move"):
        role = trace.role(rec.get("g"))
        index = (rec["t"] - start) // SLICE_MS
        if role in orders and rec.get("ok") and rec["t"] >= start and start + (index + 1) * SLICE_MS <= end:
            orders[role][index, rec.get("by")] += 1
    return {role: SLICE_MS // 1000 * sum(1 for index in {index for index, _ in counts}
                                         if counts[index, REACH_WALKS[role]] >= SLICE_ORDERS
                                         and counts[index, RAID_WALK] >= SLICE_ORDERS)
            for role, counts in orders.items()}


def stray_dots(trace: Trace, until: int) -> tuple[int, int]:
    """(dots on a member nobody is killing yet, every action of the ranged) before Steelbreaker is alone."""
    acts = [rec for rec in trace.of("act") if rec.get("vd") == "OK" and rec["t"] < until]
    return (sum(1 for rec in acts if "on attacker" in str(rec.get("a"))
                and trace.role(rec.get("g")) in ("ranged", "melee", "heal")),
            sum(1 for rec in acts if trace.role(rec.get("g")) == "ranged"))


def ranged_casts(trace: Trace, start: int) -> list[int]:
    """The ranged's casts on Steelbreaker in each of the first three BURST_MS from `start`."""
    out = [0, 0, 0]
    for rec in trace.of("cast"):
        index = (rec["t"] - start) // BURST_MS
        if 0 <= index < len(out) and trace.role(rec.get("s")) == "ranged" \
                and trace.entries.get(rec.get("tgt")) == NPC_STEELBREAKER:
            out[index] += 1
    return out


def last_rune(trace: Trace, samples: Samples, alone: int) -> dict | None:
    """The Rune of Power left at Molgeim's death. `why` is the strategy's word on it, `take` or the refusal, and
    None on a build that never wrote one. Times in ms: `left` on the rune, `at` with Steelbreaker beside it, `back`
    of that with his back to it, `picked` on the rune when the strategy took it. `raid` is the damage dealers on it
    on average, `shoot` the share of the hunters' time out of his minimum range."""
    said = [rec for rec in notes(trace, "ironassembly.lastrune") if rec["t"] <= alone]
    why, _, about = str(said[-1].get("txt", "")).partition(" ") if said else ("", "", "")
    live = [(laid, spot) for laid, spot, _ in power_runes(trace) if laid <= alone < laid + RUNE_LIFETIME_MS]
    if about:
        named = tuple(float(part) for part in about.split(" ")[0].split(",")[:2])
        live = [(laid, spot) for laid, spot in live if dist2(spot, named) <= VERDICT_MATCH_YD] or live
    if not live:
        return None
    laid, spot = live[-1]
    end = laid + RUNE_LIFETIME_MS
    steel = samples.boss.get(NPC_STEELBREAKER, [])
    roster = trace.header.get("roster", [])
    dealers = [member["g"] for member in roster if member.get("r") in ("ranged", "melee")]
    hunters = [member["g"] for member in roster if member.get("c") == CLASS_HUNTER]
    taken = None
    for rec in said:
        word, _, rest = str(rec.get("txt", "")).partition(" ")
        if word != "take":
            taken = None
        elif taken is None or taken[1] != rest.split(" ")[0]:
            taken = rec["t"], rest.split(" ")[0]
    out = {"why": why or None, "left": end - alone, "picked": end - taken[0] if taken else None, "at": 0, "back": 0,
           "raid": 0.0}
    inside = shots = hunted = 0
    for (t, row), after in zip(steel, [t for t, _ in steel[1:]] + [end]):
        if t < alone or t >= end:
            continue
        ms = min(after, end) - t
        if dist2(row[1:3], spot) <= AT_RUNE_YD:
            out["at"] += ms
            bearing = math.atan2(spot[1] - row[2], spot[0] - row[1])
            out["back"] += ms if math.cos(bearing - row[4]) < 0 else 0
        for guid in dealers:
            here = samples.at(guid, t)
            if here is None or here[5] <= 0:
                continue
            inside += ms if dist2(here[1:3], spot) <= RUNE_YD else 0
            if guid in hunters:
                hunted += ms
                shots += ms if dist2(here[1:3], row[1:3]) >= HUNTER_SHOT_YD else 0
    out["raid"] = inside / out["left"]
    out["shoot"] = shots / hunted if hunted else None
    return out


def hunter_flee_s(trace: Trace, start: int, end: int) -> int:
    """Hunter-seconds of walking off a target too close to shoot."""
    hunters = {member["g"] for member in trace.header.get("roster", []) if member.get("c") == CLASS_HUNTER}
    return len({(rec["g"], rec["t"] // 1000) for rec in trace.of("move")
                if rec.get("g") in hunters and rec.get("ok") and rec.get("by") == "flee" and start <= rec["t"] < end})


def death_counts(trace: Trace) -> collections.Counter:
    """Deaths to the mechanics the tactics move: a Meltdown is `Meltdown blast` for whoever it caught."""
    out = collections.Counter()
    for death in combat_deaths(trace):
        name = mechanic(trace, death)
        if name in ("Static Disruption", "Fusion Punch") or (name == "Meltdown" and death.get("killer") != death["g"]):
            out["Meltdown blast" if name == "Meltdown" else name] += 1
    return out


def guide_figures(trace: Trace) -> dict:
    """Every figure of the guide section; the keys of a phase the pull never reached are None."""
    samples = Samples(trace)
    alone = empowered_at(trace)
    phase = brundirs_aftermath(trace)
    ends = trace.of("end")
    out = {"kill": outcome(trace) == "kill", "ms": ends[-1]["t"] if ends else 0, "alone": alone,
           "brundir": phase[0] if phase else None,
           "hold": hold_at_pull(trace, samples), "pulled": pulled_back_s(trace, samples),
           "forth": back_and_forth_s(trace, *phase) if phase else None,
           "hunters": None, "dots": stray_dots(trace, alone if alone is not None else ends[-1]["t"] if ends else 0),
           "rune": last_rune(trace, samples, alone) if alone is not None else None,
           "casts": ranged_casts(trace, alone) if alone is not None else None, "deaths": death_counts(trace)}
    if phase:
        inside = rune_use(trace)["inside"]
        hunters = [m["g"] for m in trace.header.get("roster", []) if m.get("c") == CLASS_HUNTER]
        out["hunters"] = (sum(inside[guid] for guid in hunters) // 1000, hunter_flee_s(trace, *phase))
    return out


def seconds(ms: int | None) -> str:
    return "never" if ms is None else f"{ms / 1000:.1f} s"


def guide_pickup(fig: dict) -> tuple[str, str]:
    held = fig["hold"].get("Steelbreaker")
    if held is None:
        return "-", "no tank named for him"
    shown = ", ".join(f"{name} {cls} {seconds(ms)}" for name, (cls, ms) in fig["hold"].items())
    return "pass" if held[1] is not None and held[1] <= PICKUP_AIM_MS else "FAIL", shown


def guide_tank_walk(fig: dict) -> tuple[str, str]:
    return "FAIL" if fig["pulled"] else "pass", f"{fig['pulled']} s"


def guide_ranged(fig: dict) -> tuple[str, str]:
    forth = fig["forth"]
    if forth is None:
        return "-", "Brundir did not die before Molgeim"
    return "FAIL" if any(forth.values()) else "pass", f"ranged {forth['ranged']} s, healers {forth['heal']} s"


def guide_dots(fig: dict) -> tuple[str, str]:
    dots, acts = fig["dots"]
    return "FAIL" if dots else "pass", f"{dots} against {acts} ranged actions"


def guide_last_rune(fig: dict) -> tuple[str, str]:
    rune = fig["rune"]
    if rune is None:
        return "-", "none lay there at Molgeim's death"
    shown = (f"{rune['why'] or 'no ironassembly.lastrune rows'}, {seconds(rune['left'])} left, he stood at it "
             f"{seconds(rune['at'])}, {seconds(rune['back'])} with his back to it, {rune['raid']:.1f} damage dealers "
             "on it")
    if rune["shoot"] is not None:
        shown += f", hunters in range to shoot {100 * rune['shoot']:.0f}%"
    if rune["why"] != "take":
        return "-", shown
    good = rune["at"] >= AT_RUNE_PASS * rune["left"] and rune["back"] >= BACK_PASS * rune["at"]
    return "pass" if good else "FAIL", shown


def guide_burst(fig: dict) -> tuple[str, str]:
    casts = fig["casts"]
    if casts is None:
        return "-", "Steelbreaker was never alone"
    return ("pass" if casts[0] >= BURST_PASS * casts[1] else "FAIL",
            f"{casts[0]} in the first 10 s, {casts[1]} and {casts[2]} in the next two")


def guide_hunters(fig: dict) -> tuple[str, str]:
    if fig["hunters"] is None:
        return "-", "Brundir did not die before Molgeim"
    inside, fled = fig["hunters"]
    return "pass" if inside else "FAIL", f"{inside} s on a rune, {fled} s walking off a target too close"


def guide_deaths(fig: dict) -> tuple[str, str]:
    return ("FAIL" if fig["deaths"] else "pass",
            ", ".join(f"{name} {n}" for name, n in fig["deaths"].most_common()) or "none")


GUIDE = (
    ("Steelbreaker picked up", f"held for good by {PICKUP_AIM_MS // 1000} s", guide_pickup),
    ("tanks not pulled back", "no walk back to a boss they hold", guide_tank_walk),
    ("ranged and healers stand", "no 5 s of Molgeim's phase with both walks", guide_ranged),
    ("hunters on Molgeim's runes", "they stand on one", guide_hunters),
    ("dots on the kill target", "none elsewhere before Steelbreaker is alone", guide_dots),
    ("Molgeim's last rune", f"when taken, Steelbreaker at it {100 * AT_RUNE_PASS:.0f}% of its time, his back to it "
                            f"{100 * BACK_PASS:.0f}% of that", guide_last_rune),
    ("burst after Molgeim", f"first 10 s at {100 * BURST_PASS:.0f}% of the casts of the next", guide_burst),
    ("deaths", "none to Static Disruption, a Meltdown's blast or Fusion Punch", guide_deaths),
)


def show_guide(trace: Trace) -> None:
    """Each tactic taken from the recordings against its aim, then what the pull measured."""
    print("GUIDE")
    if not mine(trace):
        return
    fig = guide_figures(trace)
    for name, rule, measure in GUIDE:
        verdict, measured = measure(fig)
        print(f"  {name:<27} {verdict:<4}  [{rule}] {measured}")


REPORT_PULL = re.compile(r"^\| \d+ \| \S+ \(([A-Z])\).*\| (\S+\.ndjson) \|$", re.MULTILINE)


def window_row(path: pathlib.Path) -> dict:
    return guide_figures(Trace(path))


def middle(values) -> float:
    values = list(values)
    return statistics.median(values) if values else 0.0


def window_text(pulls: list[dict]) -> list[str]:
    lines = []
    whole = [pull for pull in pulls if pull["kill"] and pull["brundir"] and pull["alone"]]
    if whole:
        lines.append(f"Brundir dead at {middle(pull['brundir'] for pull in whole) / 1000:.0f} s, Molgeim's phase "
                     f"{middle(pull['alone'] - pull['brundir'] for pull in whole) / 1000:.0f} s, Steelbreaker alone "
                     f"{middle(pull['ms'] - pull['alone'] for pull in whole) / 1000:.0f} s")
    holds = collections.defaultdict(list)
    for pull in pulls:
        for name, (cls, ms) in pull["hold"].items():
            holds[name, cls].append(PICKUP_WINDOW_MS if ms is None else ms)
    for (name, cls), values in sorted(holds.items()):
        lines.append(f"{name}'s {cls} holds him from {middle(values) / 1000:.1f} s (median of {len(values)}), "
                     f"{sum(ms > PICKUP_AIM_MS for ms in values)} over {PICKUP_AIM_MS // 1000} s, "
                     f"{sum(ms > PICKUP_LATE_MS for ms in values)} over {PICKUP_LATE_MS // 1000} s, worst "
                     f"{max(values) / 1000:.1f} s")
    lines.append(f"tanks pulled back {statistics.mean(pull['pulled'] for pull in pulls):.1f} s a pull")
    reached = [pull for pull in pulls if pull["forth"]]
    for role in REACH_WALKS if reached else ():
        forth = [pull["forth"][role] for pull in reached]
        lines.append(f"{role} back and forth in {sum(ms > 0 for ms in forth)} of {len(forth)} pulls, "
                     f"{statistics.mean(forth):.1f} s a pull, worst {max(forth)}")
    if reached:
        lines.append(f"hunters {statistics.mean(pull['hunters'][0] for pull in reached):.1f} s on Molgeim's runes, "
                     f"{statistics.mean(pull['hunters'][1] for pull in reached):.1f} s walking off a target too close")
    lines.append(f"dots off the kill target {statistics.mean(pull['dots'][0] for pull in pulls):.1f} a pull against "
                 f"{statistics.mean(pull['dots'][1] for pull in pulls):.0f} ranged actions")
    runes = [{**pull["rune"], "alone": pull["ms"] - pull["alone"]} for pull in pulls if pull["rune"]]
    said = collections.Counter(rune["why"] or "no rows" for rune in runes)
    lines.append(f"last rune: {', '.join(f'{why} {n}' for why, n in said.most_common()) or 'none'}")
    for label, some in (("taken", [rune for rune in runes if rune["why"] == "take"]),
                        ("not taken", [rune for rune in runes if rune["why"] != "take"])):
        if some:
            back = sum(rune["back"] for rune in some) / max(1, sum(rune["at"] for rune in some))
            shoot = [rune["shoot"] for rune in some if rune["shoot"] is not None]
            lines.append(f"  {label}: {middle(rune['left'] for rune in some) / 1000:.0f} s left, he stood at it "
                         f"{middle(rune['at'] for rune in some) / 1000:.1f} s, his back to it {100 * back:.0f}%, "
                         f"{middle(rune['raid'] for rune in some):.1f} damage dealers on it, hunters in range to shoot "
                         f"{100 * middle(shoot):.0f}%, he lived {middle(rune['alone'] for rune in some) / 1000:.0f} s "
                         "alone")
    short = [rune for rune in runes if rune["why"] == "take" and rune["picked"] < LAST_RUNE_SHORT_MS]
    if short:
        lines.append(f"  taken with under {LAST_RUNE_SHORT_MS // 1000} s left: {len(short)}, "
                     f"{middle(rune['left'] for rune in short) / 1000:.0f} s of it after Molgeim, he lived "
                     f"{middle(rune['alone'] for rune in short) / 1000:.0f} s alone")
    casts = [pull["casts"] for pull in pulls if pull["casts"]]
    if casts:
        lines.append("ranged casts per 10 s after Molgeim: "
                     + ", ".join(f"{middle(row[index] for row in casts):.0f}" for index in range(3)))
    deaths = sum((pull["deaths"] for pull in pulls), collections.Counter())
    lines.append("deaths: " + (", ".join(f"{name} {n}" for name, n in deaths.most_common()) or "none of the three"))
    return lines


def show_window(arguments: list[str]) -> int:
    """The guide figures and kill times over every pull a window report lists, per composition."""
    parser = argparse.ArgumentParser(description=show_window.__doc__)
    parser.add_argument("--window", action="store_true", required=True)
    parser.add_argument("--traces", type=pathlib.Path, default=LOG_ROOT)
    parser.add_argument("reports", type=pathlib.Path, nargs="+")
    args = parser.parse_args(arguments)
    for report in args.reports:
        comps = {found[2]: found[1] for found in REPORT_PULL.finditer(report.read_text(encoding="utf-8"))}
        names = sorted(name for name in comps if (args.traces / name).is_file())
        with ProcessPoolExecutor(readers(), initializer=low_priority) as pool:
            pulls = dict(zip(names, pool.map(window_row, [args.traces / name for name in names])))
        print(f"{report.stem}: {len(pulls)} of {len(comps)} pulls read")
        for comp in ("all", *sorted(set(comps.values()))):
            some = [pull for name, pull in pulls.items() if comp in ("all", comps[name])]
            if not some:
                continue
            kills = [pull["ms"] for pull in some if pull["kill"]]
            print(f"  {comp}: {len(kills)} kills of {len(some)}"
                  + (f", median {clock(int(middle(kills)))}" if kills else ""))
            for line in window_text(some):
                print(f"    {line}")
    return 0


def fusion_punches(trace: Trace) -> list[dict]:
    """Each Fusion Punch that landed on a tank, the ticks of the one before left out: `t`, `g`, the health it met and
    `left` in percent, whether it `killed` the tank, whether it would have at `full` health too, and `alone`."""
    alone = empowered_at(trace)
    deaths = collections.defaultdict(list)
    for death in combat_deaths(trace):
        deaths[death["g"]].append(death["t"])
    out, last = [], {}
    for rec in trace.of("dmg"):
        tank, when = rec["d"], rec["t"]
        if rec.get("sp") not in SPELL_FUSION_PUNCH or trace.role(tank) != "tank":
            continue
        if when - last.get(tank, -PUNCH_DOT_MS) < PUNCH_DOT_MS:
            continue
        last[tank] = when
        size, pool = rec.get("a", 0), trace.maxhp_at(tank, when) or 0
        out.append({"t": when, "g": tank, "met": rec.get("hp", 0.0),
                    "left": max(0.0, rec.get("hp", 0.0) - 100 * size / pool) if pool else None,
                    "killed": any(0 <= t - when <= PUNCH_KILL_MS for t in deaths[tank]), "full": pool <= size,
                    "alone": alone is not None and when >= alone})
    return out


def ahead_span(trace: Trace) -> tuple[int, int] | None:
    rows, ends = alive_rows(trace), trace.of("end")
    return (rows[0][0], ends[-1]["t"]) if rows and ends else None


def his_punch(trace: Trace, rec: dict) -> bool:
    return rec.get("sp") in SPELL_FUSION_PUNCH


def punch_burst(trace: Trace, death: dict) -> bool:
    return his_punch(trace, death["hits"][-1])


def ahead_own(trace: Trace, row: dict) -> dict:
    alone = empowered_at(trace)
    late, mana = 0, None
    if alone is not None:
        team = set(healers(trace))
        late = sum(death["t"] >= alone and trace.role(death["g"]) != "tank" and mechanic(trace, death) != "Meltdown"
                   for death in combat_deaths(trace))
        snap = next((snap for snap in frames(trace) if snap["t"] >= alone + AHEAD_ALONE_MS), None)
        power = [unit[6] for unit in snap.get("u", []) if unit[0] in team and len(unit) > 6 and unit[5] > 0] if snap else []
        mana = statistics.mean(power) if power else None
    return {"punches": fusion_punches(trace), "late": late, "alone mana": mana}


def ahead_own_lines(rows: list[dict]) -> list[str]:
    punches = [punch for row in rows for punch in row["punches"]]
    killed = [punch for punch in punches if punch["killed"]]
    lines = [f"Fusion Punches on a tank: {len(punches)}, {len(killed)} killed it, {sum(punch['full'] for punch in killed)}"
             f" of those from full health too, {sum(not punch['full'] for punch in killed)} only because it was hurt; "
             f"{AHEAD_WAS['punches']}"]
    left = []
    for name, alone in (("with others up", False), ("Steelbreaker alone", True)):
        some = sorted(punch["left"] for punch in punches if punch["alone"] is alone and punch["left"] is not None)
        if some:
            left.append(f"{name} a median {statistics.median(some):.0f}%, the lowest tenth {some[len(some) // 10]:.0f}%")
    lines.append(f"health left after one: {'; '.join(left) or '-'}; {AHEAD_WAS['left']}")
    mana = [row["alone mana"] for row in rows if row["alone mana"] is not None]
    lines.append(f"Steelbreaker alone: healer mana {AHEAD_ALONE_MS // 1000} s in "
                 + (f"{statistics.mean(mana):.0f}% (n {len(mana)})" if mana else "-")
                 + f", {sum(row['late'] for row in rows) / max(len(rows), 1):.2f} deaths a pull besides tanks and "
                   f"Meltdowns; {AHEAD_WAS['alone']}")
    return lines


AHEAD_WAS = {"bursts": "was 4 of 90 pulls at item level 226, all punched from full health",
             "kills": "was 89 of 90 at 226, back out under 28 of 30 there",
             "under": "was 15%, no aim",
             "mana": "was 66% and 55% at 226, back out under 58% and 47% there",
             "lost": "was 0.04 a pull at 226, back out over 0.2 there",
             "punches": "was 4, 4 and 0 of 1,257 at 226, replayed at 213 37, 31 and 6 without these heals and 31, 31 "
                        "and 0 with them, aim 1 only because it was hurt in 30 pulls",
             "left": "was 54% and 42%, then 40% and 25% at 226, replayed at 213 47% and 34%, then 34% and 4%",
             "alone": "was 41% and 0.30 at 226, back out under 33% or over 0.6 there"}
AHEAD = Judge(slug="ironassembly", title="FUSION PUNCH HEALS", pulls=r"603_\d+_stormcaller-brundir_\d+\.ndjson",
              blows="his Fusion Punches on a tank", span=ahead_span, blow=his_punch, burst=punch_burst, marks=(90, 165),
              was=AHEAD_WAS, own=ahead_own, lines=ahead_own_lines)


def ahead_row(trace: Trace) -> dict | None:
    return judged_row(trace, AHEAD)


def show_ahead(trace: Trace) -> None:
    show_judged(trace, AHEAD)


SECTIONS = (
    ("phases", "each member's death, with every healer's mana at that moment", show_phases),
    ("empowered", "Overwhelming Power carriers, Fusion Punches and Rebirths once Steelbreaker is alone",
     show_empowered),
    ("punches", "every Fusion Punch in every phase, with the strategy's verdict and the button spent", show_punches),
    ("ahead", "the heals that top his tank up before a Fusion Punch that would kill it: who cast what, the tanks a"
              " punch killed and whether full health would have saved them, the health left after one, and to the"
              " first tank death the healers' mana and the raid's deaths; with --window <reports or traces> the same"
              " over a set of pulls", show_ahead),
    ("revived", "every tank that rose mid pull, how long it took to reach a healer and the raid buffs put back on it",
     show_revived),
    ("defensives", "every tank defensive with its health, who was on it and which node cast it", show_defensives),
    ("floor", "every member that sank under the hall floor, and the spot it was walking to", show_floor),
    ("runes", "each Rune of Power after Brundir's death: who stood in it, why it was refused, the nearest Rune of "
     "Death", show_runes),
    ("guide", "each tactic taken from the recordings against its aim, and what the pull measured", show_guide),
    ("deaths", "deaths by mechanic per phase", show_deaths),
)


def main() -> int:
    if "--window" in sys.argv and "--ahead" in sys.argv:
        return judged_window(AHEAD, ahead_row, sys.argv[1:])
    if "--window" in sys.argv:
        return show_window(sys.argv[1:])
    return run_sections(__doc__, SECTIONS, show_banner)


if __name__ == "__main__":
    sys.exit(main())
