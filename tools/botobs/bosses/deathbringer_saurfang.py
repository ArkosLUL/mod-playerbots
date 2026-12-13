#!/usr/bin/env python3
"""Read a Deathbringer Saurfang pull from a RaidObs trace: stands, picks, swaps, novas, beasts and marks.

    deathbringer_saurfang.py <file>             every section
    deathbringer_saurfang.py <file> --phases    dbs.phase: 1, then 2 once he is in Frenzy
    deathbringer_saurfang.py <file> --slots     each bot's stand: a slot, the stack or a tank spot
    deathbringer_saurfang.py <file> --targets   what the resolver had the bots on, by rule
    deathbringer_saurfang.py <file> --swaps     each Rune of Blood, the swap taunt after it and the rune tank's yield
    deathbringer_saurfang.py <file> --novas     each Blood Nova and how many players it hit
    deathbringer_saurfang.py <file> --kills     each Blood Beast and the ranged on its kill duty
    deathbringer_saurfang.py <file> --control   each control duty on a beast
    deathbringer_saurfang.py <file> --marks     each Mark of the Fallen Champion, its healer and fate
    deathbringer_saurfang.py <file> --defensives  tank buttons, calls to a human tank, the marked bots' own buttons
    deathbringer_saurfang.py <file> --protect   each Hand of Protection duty and whether the hand went out
    deathbringer_saurfang.py <file> --opening   stands parked at the pull, Army leads, Demonic Circles, his first swing
    deathbringer_saurfang.py <file> --kites     each kite of a chasing beast, its hits, the tools spent and its start
    deathbringer_saurfang.py <file> --sight     per spread slot, casts its holders aimed at others and heals they took
    deathbringer_saurfang.py <file> --beasthits beast hits on non-tanks by where the victim stood and when, the
                                                spawn hits against the Shadowfury and by spawn point
    deathbringer_saurfang.py <file> --taunts    tank taunts at beasts, and beasts loose in a Scent of Blood window
    deathbringer_saurfang.py <file> --cheats    this encounter's cheat uses
    deathbringer_saurfang.py <file> --guide     one line per video guide tactic: pass or FAIL against its rule

What the generic views miss here:

- **`dbs.slot` counts from 1.** 1-10 are the spread slots (9 and under west of him, 10 on the east
  causeway; older builds also wrote 11, behind his door), 12 the stack behind him, 13-15
  the tank spots; `0` is a release, never a slot. A melee bot on a slot is a fill: too few ranged and
  healers were out to give Blood Nova victims.
- **`dbs.defensive` is the tank ladder's pick**, a cast name, `covered` once one runs, `none` with
  nothing ready, `idle` outside a window. A window is the holder or a Mark carrier from Blood Power 70
  (40 with a Mark) once per cycle, the same all through Frenzy, or any tank under 40%. Frenzy is
  `dbs.phase` 2, a cycle ends at each Mark.
- **`icc.personal` is shared with the other raids.** Here it is a marked bot's pick at Blood Power 70
  or in Frenzy.
- **A swap is the elected tank's taunt.** `dbs.swap` goes `1` for the bot the rule elects once the rune
  sits on the tank holding him; the taunt is its `icc dbs rune swap` act row. `dbs.yield` then goes `1`
  on the rune tank while it stays off him.
- **One Blood Nova is one stamp of damage rows.** Its victims all take 72380-72440 in the same update, so
  a nova that hit two players is two rows within a few ms.
- **`dbs.markheal` is keyed on the marked player**, its value the healer, so one healer can carry two.
- **Beasts and his Blood Power come from snapshots.** A wave is the beasts first seen within 5 s of each
  other, a beast's death its last snapshot alive, his Blood Power his snapshot power column.
- **`dbs.meleebeast` is keyed on the beast**, `1` while it is the melee's back beast, and so is `dbs.held`,
  `1` from the first time it is stunned or on a tank, when melee may hit it; `dbs.shadowfury`
  holds the warlock's stun center (him or a beast), `dbs.cover` the raid cooldown a holder is due, as
  RaidCover's number (1 Aura Mastery, 2 Divine Sacrifice, 4 Divine Hymn). `dbs.rf` is `1` while a healer
  paladin has Righteous Fury up.
- **The opening is written once, at the pull**, since notes before it never reach a trace:
  `dbs.opening` is each stand holder's `parked`, `walking` or `none`, `dbs.army` a bot death knight's
  Army of the Dead lead in seconds or `none`, `dbs.circle` a bot warlock's `1` with a Demonic Circle
  down.
- **`dbs.kite` holds the slot a kiter runs to**, a new one at each repick, `0` at the release; a kite is
  one run up to its release; `--kites` reads its start off the kiter's first snapshot inside it: its
  stand, a beast on it, the spell it was casting (an Auto Shot or wand shot is no cast, since it never
  holds the kiter still) and when it first moved. `dbs.trap` is a hunter's Frost Trap side (1 north,
  2 south), `dbs.typhoon` a druid's beast to knock back, `dbs.stun` the rogue's Kidney Shot beast,
  `dbs.tricks` the stun rogue's Tricks of the Trade tank at a wave. Nitro Boosts reads as its 54861 aura.
- **`dbs.target` `front`** is a melee bot on the held beast in front of him once the wave's melee beast died.
- **A Blood Nova lands one cast time after his 72378 / 73058 cast row.** One that hit nobody writes no damage
  row, so the Frost Trap line reads the casts.
- **`--guide` checks the video guide's tactics**, each against the rule in its brackets. A control duty
  passes on one of the duty's spells its holder aims at the beast, or a Typhoon, whose cast row carries no
  target; one released inside 0.5 s with no cast is left out, since the tick drops a duty only once its
  beast is held, on a tank or off every player, and casts land within 0.45 s. A rune is swapped at once
  when the elected tank taunts within 2 s or his snapshot target is already another tank by then. The
  circle line judges warlocks on a slot at the pull: the stack never kites. The bait reads Righteous Fury
  at each wave's first snapshot while the paladin lives, a bot paladin's only; a beast still up at the end
  counts once it has been up 10 s; a cover keeps the raid covered for its own run (6 s, Divine Hymn 8 s)
  from its cast. The Shadowfury, melee beast and rogue stun lines leave out a wave that came under 5 s
  before the end, since its beasts die with him. The Mark plan leaves out a Mark marks 1 and 3 give the
  top healer when it is that healer's own or lies out of its reach at the Mark (40 yd, 60 for a paladin
  carrying no earlier Mark), since the bots pass it on; with none left the top healer owes no beacon.
  Hand of Protection reads his highest Blood Power within 1 s of the duty, since a Mark resets it to 0
  right after a peak. The cover lines leave out the last 3 s, where a dealt cover has no time to go out,
  and want one in Frenzy only where Blood Power went over 50 there. The first swing is his first `dmg`
  row with spell 0 from the pull on: a miss, dodge or parry writes none. The melee hold line counts melee
  bots' own casts at a beast before its `dbs.held`, procs and stun or control duty casts left out: `dmg`
  rows log only damage players take, never a hit on a beast. A Frost Trap counts for a wave when it was
  laid within its 30 s life before the wave and 16 s after a Nova landed, so its walk shared none. A
  Tricks of the Trade counts when a `dbs.stun` holder cast it at a tank other than his snapshot target.
- **`--beasthits` splits the spawn hits** (under 2.5 s into the wave) by the wave's first Shadowfury cast within
  5 s of it, and by spawn point: a beast's first snapshot against his position and facing then, behind him past
  112.5°, in front under 45°, beside between (the five sit at 0°, ±90° and ±135°).
- **`--taunts` reads Scent of Blood off the wave clock**: 10-20 s after each wave, on heroic, a beast
  whose snapshot target is a non-tank player is loose, and taken once a later snapshot there shows a
  tank. Righteous Defense counts as cast at the beast's victim.
- **`--summary` is the Marks**: a marked death heals him 5% (20% heroic), what wipes a heroic pull at
  berserk.
"""
from __future__ import annotations

import bisect
import collections
import math
import pathlib
import sys

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from raidobs.cli import run_sections  # noqa: E402
from raidobs.encounter import encounter_of, prefix_matches_boss  # noqa: E402
from raidobs.geometry import at, dist2, guids_of_entry, track  # noqa: E402
from raidobs.probes import holder_spans, latch_spans  # noqa: E402
from raidobs.trace import Trace, cheat_uses, clock, combat_deaths, first_deaths, notes, roster_guids  # noqa: E402

SLUG = "deathbringer-saurfang"
NAME = "Deathbringer Saurfang"
PHASE = "dbs.phase"
SLOT = "dbs.slot"
TARGET = "dbs.target"
SWAP = "dbs.swap"
YIELD = "dbs.yield"
KILL = "dbs.kill"
CONTROL = "dbs.cc"
MARKHEAL = "dbs.markheal"
DEFENSIVE = "dbs.defensive"
HUMAN_CALL = "dbs.humancall"
PROTECT = "dbs.protect"
MELEE_BEAST = "dbs.meleebeast"
SHADOWFURY = "dbs.shadowfury"
COVER = "dbs.cover"
RIGHTEOUS_FURY = "dbs.rf"
OPENING = "dbs.opening"
ARMY = "dbs.army"
CIRCLE = "dbs.circle"
TRAP = "dbs.trap"
KITE = "dbs.kite"
TYPHOON = "dbs.typhoon"
STUN = "dbs.stun"
HELD = "dbs.held"
PERSONAL = "icc.personal"
SWAP_ACTION = "icc dbs rune swap"
SPELL_RUNE_OF_BLOOD = 72410
SPELL_MARK_OF_THE_FALLEN_CHAMPION = 72293
BLOOD_NOVA = {72380, 72438, 72439, 72440}
RUNE_MS = 20000
NOVA_WINDOW_MS = 200
STACK = 12
FIRST_TANK_SPOT = 13
# a button counts for a window from this long before it opens until this long after it closes
WINDOW_LEAD_MS = 1500
WINDOW_TAIL_MS = 1500
# a Hand of Protection cast counts for a duty from this long before it opens until this long after it ends
PROTECT_LEAD_MS = 500
PROTECT_TAIL_MS = 2500
# cast names, any rank
TANK_BUTTONS = frozenset({"Last Stand", "Shield Wall", "Divine Protection", "Barkskin", "Frenzied Regeneration",
                          "Survival Instincts", "Anti-Magic Shell", "Vampiric Blood", "Icebound Fortitude"})
HAND_OF_PROTECTION = frozenset({"Hand of Protection"})
# icc.personal values that are not a pick
NO_PICK = frozenset({"none", "covered", "channel"})
DIFFICULTIES = {0: "10N", 1: "25N", 2: "10H", 3: "25H"}
NPC_SAURFANG = 37813
NPC_BLOOD_BEAST = 38508
SPELL_BEACON_OF_LIGHT = 53563
CLASS_PALADIN = 2
CLASS_PRIEST, CLASS_MAGE, CLASS_WARLOCK = 5, 8, 9
CLOTH = frozenset({CLASS_PRIEST, CLASS_MAGE, CLASS_WARLOCK})
BAIT_SLOTS = frozenset({6, 7})
SHADOWFURY_NAME = frozenset({"Shadowfury"})
CONTROL_SPELLS = frozenset({"Hammer of Justice", "Kidney Shot", "Concussion Blow", "Bash", "Chains of Ice", "Typhoon",
                            "Slow", "Concussive Shot", "Frost Shock", "Curse of Exhaustion", "Hamstring", "Wing Clip"})
UNTARGETED_CONTROL = frozenset({"Typhoon"})
LUST = frozenset({"Heroism", "Bloodlust"})
# keyed by RaidCover's numbers in RaidDefensive.h, keep in step with that enum
COVER_NAMES = {"1": "Aura Mastery", "2": "Divine Sacrifice", "4": "Divine Hymn"}
COVER_RUN_MS = {"Aura Mastery": 6000, "Divine Sacrifice": 6000, "Divine Hymn": 8000}
COVER_PASS_MS = 3000
MARK_PLAN = (0, 1, 0)
HEAL_REACH = 40.0
BEACON_REACH = 60.0
PEAK_POWER = 70
FRENZY_COVER_POWER = 50
WAVE_SPLIT_MS = 5000
SNAP_SLACK_MS = 1000
SHADOWFURY_MS = 5000
SWAP_MS = 2000
BEAST_LIFE_MS = 10000
NOVA_SHARED_PASS = 0.10
SWAP_PASS = 0.90
BEAST_DEATH_PASS = 0.90
DUTY_CAST_PASS = 0.75
CONTROL_JUDGED_MS = 500
SPAWN_HIT_MS = 2500
SPAWN_BEHIND_DEG = 112.5
SPAWN_FRONT_DEG = 45.0
SIGHT_HELD_MS = 20000
SIGHT_CASTS_A_MINUTE = 5
COVER_UPTIME_PASS = 0.50
CLASS_HUNTER = 3
ARMY_LEAD_S = (8.0, 12.0)
BLOOD_NOVA_CASTS = frozenset({72378, 73058})
TRAP_LIFE_MS = 30000
TRAP_AFTER_NOVA_MS = 16000
TRICKS_CASTS = frozenset({57934})
TRICKS_MS = 5000
KITE_HIT_PASS = 0.25
SPELL_NITRO_BOOSTS = 54861
FROST_TRAP = frozenset({"Frost Trap"})
TYPHOON_NAME = frozenset({"Typhoon"})
KIDNEY_SHOT = frozenset({"Kidney Shot"})
KITE_CASTS = {"Blink": "Blink", "Demonic Circle: Teleport": "Circle"}
KITE_TOOLS = ("Blink", "Circle", "Nitro")
AUTO_SHOTS = frozenset({"Auto Shot", "Shoot", "Throw"})
LATE_WAVE_MS = 5000
HEROIC = frozenset({2, 3})
SCENT_FROM_MS = 10000
SCENT_MS = 10000
TANK_TAUNTS = frozenset({"Hand of Reckoning", "Dark Command", "Growl", "Taunt", "Righteous Defense", "Death Grip",
                         "Mocking Blow"})
ALLY_TAUNT = "Righteous Defense"


def pull_end(trace: Trace) -> int:
    ends = trace.of("end")
    if ends:
        return ends[-1]["t"]
    return trace.records[-1].get("t", 0) if trace.records else 0


def mine(trace: Trace) -> bool:
    return encounter_of(trace) == SLUG


def stand_name(stand: int) -> str:
    if stand >= FIRST_TANK_SPOT:
        return f"tank {stand - FIRST_TANK_SPOT + 1}"
    return "stack" if stand == STACK else f"slot {stand}"


def stands(trace: Trace) -> dict[int, list[int]]:
    """Per bot, every stand it held in order, releases left out."""
    out: dict[int, list[int]] = {}
    for guid, spans in holder_spans(trace, SLOT, pull_end(trace)).items():
        held = [int(value) for value, _, _ in spans if value.isdigit() and value != "0"]
        if held:
            out[guid] = held
    return out


def target_time(trace: Trace) -> dict[str, tuple[int, int]]:
    """Per rule: `(bots, ms held summed over bots)`."""
    bots: dict[str, set[int]] = collections.defaultdict(set)
    held: dict[str, int] = collections.defaultdict(int)
    for guid, spans in holder_spans(trace, TARGET, pull_end(trace)).items():
        for value, start, stop in spans:
            bots[value].add(guid)
            held[value] += stop - start
    return {value: (len(bots[value]), held[value]) for value in held}


def applications(trace: Trace, spell: int) -> list[tuple[int, int]]:
    return sorted((rec["t"], rec["d"]) for rec in trace.of("aura") if rec.get("sp") == spell and not rec.get("r"))


def swaps(trace: Trace) -> list[tuple[int, int, int | None, int | None, int | None]]:
    """`(t, rune tank, elected tank, its swap taunt's t, the rune tank's yield t)` per Rune of Blood."""
    last = pull_end(trace)
    elected = holder_spans(trace, SWAP, last)
    yields = holder_spans(trace, YIELD, last)
    taunts = sorted((rec["t"], rec["g"]) for rec in trace.of("act")
                    if rec.get("a") == SWAP_ACTION and rec.get("vd") == "OK")
    out = []
    for when, tank in applications(trace, SPELL_RUNE_OF_BLOOD):
        stop = when + RUNE_MS
        picks = sorted((start, guid) for guid, spans in elected.items() if guid != tank
                       for value, start, end in spans if value == "1" and start < stop and end > when)
        picked = picks[0][1] if picks else None
        taunt = next((at for at, guid in taunts if guid == picked and when <= at < stop), None)
        yielded = next((start for value, start, _ in yields.get(tank, []) if value == "1" and when <= start < stop),
                       None)
        out.append((when, tank, picked, taunt, yielded))
    return out


def novas(trace: Trace) -> list[tuple[int, list[int]]]:
    """`(t, players hit)` per Blood Nova, its rows grouped by stamp."""
    out: list[tuple[int, list[int]]] = []
    for rec in sorted((rec for rec in trace.of("dmg") if rec.get("sp") in BLOOD_NOVA), key=lambda rec: rec["t"]):
        if out and rec["t"] - out[-1][0] <= NOVA_WINDOW_MS:
            out[-1][1].append(rec["d"])
        else:
            out.append((rec["t"], [rec["d"]]))
    return out


def duty_by_target(trace: Trace, key: str) -> dict[int, tuple[int, set[int]]]:
    """Per duty target: `(t of its first duty, holders)`."""
    out: dict[int, tuple[int, set[int]]] = {}
    for guid, spans in holder_spans(trace, key, pull_end(trace)).items():
        for value, start, _ in spans:
            if not value.isdigit() or value == "0":
                continue
            target = int(value)
            first, holders = out.get(target, (start, set()))
            out[target] = (min(first, start), holders | {guid})
    return out


def marks(trace: Trace) -> list[tuple[int, int, list[int], int | None]]:
    """`(t, marked player, healers on its duty, its death's t or None)` per Mark."""
    duties = holder_spans(trace, MARKHEAL, pull_end(trace))
    dead_at = first_deaths(trace)
    out = []
    for when, victim in applications(trace, SPELL_MARK_OF_THE_FALLEN_CHAMPION):
        healers = sorted({int(value) for value, _, _ in duties.get(victim, []) if value.isdigit() and value != "0"})
        died = dead_at.get(victim)
        out.append((when, victim, healers, died if died is not None and died >= when else None))
    return out


def casts_named(trace: Trace, names: frozenset) -> list[tuple[int, int, str]]:
    """`(t, guid, spell name)` for every roster cast of one of `names`, once per ms."""
    roster = roster_guids(trace)
    named = ((rec["t"], rec.get("s"), trace.spells.get(rec.get("sp"), "")) for rec in trace.of("cast")
             if rec.get("s") in roster)
    return sorted({cast for cast in named if cast[2] in names})


def frenzy_start(trace: Trace) -> int | None:
    """When `dbs.phase` first reads 2, or None."""
    return next((start for value, start, _ in latch_spans(trace, PHASE, pull_end(trace)) if value == "2"), None)


def tank_windows(trace: Trace) -> list[tuple[int, int, int, list[str]]]:
    """`(start, stop, tank, values)` per run of non-idle `dbs.defensive` values of one tank."""
    out = []
    for guid, spans in holder_spans(trace, DEFENSIVE, pull_end(trace)).items():
        run: list[tuple[str, int, int]] = []
        for span in spans + [("idle", pull_end(trace), pull_end(trace))]:
            if span[0] != "idle":
                run.append(span)
            elif run:
                out.append((run[0][1], run[-1][2], guid, [value for value, _, _ in run]))
                run = []
    return sorted(out)


def protect_duties(trace: Trace) -> list[tuple[int, int, int, int, int | None]]:
    """`(start, stop, paladin, target, t of its Hand of Protection cast or None)` per duty."""
    casts = casts_named(trace, HAND_OF_PROTECTION)
    out = []
    for paladin, spans in holder_spans(trace, PROTECT, pull_end(trace)).items():
        for value, start, stop in spans:
            if not value.isdigit() or value == "0":
                continue
            cast = next((when for when, guid, _ in casts
                         if guid == paladin and start - PROTECT_LEAD_MS <= when <= stop + PROTECT_TAIL_MS), None)
            out.append((start, stop, paladin, int(value), cast))
    return sorted(out)


def own_cheats(trace: Trace) -> list[tuple[str, dict]]:
    rows = [(key, entry) for key, entry in cheat_uses(trace).items()
            if prefix_matches_boss(key.partition(".")[0], SLUG)]
    return sorted(rows, key=lambda row: (row[1]["first"], row[0]))


def names(trace: Trace, guids) -> str:
    return ", ".join(sorted(trace.name(guid) for guid in guids)) or "nobody"


def show_banner(trace: Trace) -> None:
    end = pull_end(trace)
    outcome = trace.of("end")[-1].get("out", "?") if trace.of("end") else "no end record"
    diff = DIFFICULTIES.get(trace.header.get("diff"), "?")
    print(f"{encounter_of(trace)} {diff}  {outcome} at {clock(end)}  {len(combat_deaths(trace))} death(s)")
    if not mine(trace):
        print(f"  not a {NAME} pull, every section below reads empty")


def show_phases(trace: Trace) -> None:
    print("PHASES")
    if not mine(trace):
        return
    steps = latch_spans(trace, PHASE, pull_end(trace))
    if not steps:
        print(f"  {PHASE} never written")
        return
    for value, start, stop in steps:
        print(f"    {clock(start):>9}  {clock(stop - start):>9}  {value}")


def show_slots(trace: Trace) -> None:
    print("STANDS")
    if not mine(trace):
        return
    held = stands(trace)
    if not held:
        print(f"  {SLOT} never written")
        return
    for guid, steps in sorted(held.items(), key=lambda item: (item[1][0], trace.name(item[0]))):
        moved = f"  then {', '.join(stand_name(step) for step in steps[1:])}" if len(steps) > 1 else ""
        print(f"  {stand_name(steps[0]):<8} {trace.name(guid)}{moved}")


def show_targets(trace: Trace) -> None:
    print("TARGETS")
    if not mine(trace):
        return
    rows = target_time(trace)
    if not rows:
        print(f"  {TARGET} never written")
        return
    for value, (bots, held) in sorted(rows.items(), key=lambda row: -row[1][1]):
        print(f"  {value:<8} {bots:>3} bot(s)  {clock(held):>9} held in all")


def show_swaps(trace: Trace) -> None:
    print("RUNE OF BLOOD")
    if not mine(trace):
        return
    rows = swaps(trace)
    if not rows:
        print("  no Rune of Blood landed")
        return
    for when, tank, picked, taunt, yielded in rows:
        if picked is None:
            swap = "nobody elected"
        elif taunt is None:
            swap = f"{trace.name(picked)} elected, no taunt"
        else:
            swap = f"{trace.name(picked)} taunted {(taunt - when) / 1000:.1f} s after"
        stood_off = "never yielded" if yielded is None else f"yielded {(yielded - when) / 1000:.1f} s after"
        print(f"  {clock(when)}  {trace.name(tank)}  {swap}, {stood_off}")


def show_novas(trace: Trace) -> None:
    print("BLOOD NOVA")
    if not mine(trace):
        return
    rows = novas(trace)
    if not rows:
        print("  no Blood Nova hit anyone")
        return
    shared = [row for row in rows if len(row[1]) > 1]
    print(f"  {len(rows)} nova(s), {len(shared)} hit more than one player")
    for when, hit in shared:
        print(f"  {clock(when)}  {names(trace, hit)}")


def show_kills(trace: Trace) -> None:
    print("BLOOD BEASTS")
    if not mine(trace):
        return
    rows = duty_by_target(trace, KILL)
    if not rows:
        print(f"  {KILL} never written")
        return
    for beast, (first, holders) in sorted(rows.items(), key=lambda row: row[1][0]):
        print(f"  {clock(first)}  {trace.name(beast)}  {len(holders)} on it: {names(trace, holders)}")


def show_control(trace: Trace) -> None:
    print("CONTROL")
    if not mine(trace):
        return
    spans = holder_spans(trace, CONTROL, pull_end(trace))
    rows = sorted((start, caster, int(value), stop - start) for caster, held in spans.items()
                  for value, start, stop in held if value.isdigit() and value != "0")
    if not rows:
        print(f"  {CONTROL} never written")
        return
    for start, caster, beast, held in rows:
        print(f"  {clock(start)}  {trace.name(caster)} on {trace.name(beast)}  held {clock(held)}")


def show_marks(trace: Trace) -> None:
    print("MARK OF THE FALLEN CHAMPION")
    if not mine(trace):
        return
    rows = marks(trace)
    if not rows:
        print("  no Mark landed")
        return
    for when, victim, healers, died in rows:
        healer = names(trace, healers) if healers else "no healer"
        fate = f"died {clock(died)}" if died is not None else "alive"
        print(f"  {clock(when)}  {trace.name(victim)}  {healer}  {fate}")


def show_defensives(trace: Trace) -> None:
    print("TANK DEFENSIVES")
    if not mine(trace):
        return
    windows = tank_windows(trace)
    if not windows:
        print(f"  {DEFENSIVE} never offered a button")
    casts = casts_named(trace, TANK_BUTTONS)
    frenzy = frenzy_start(trace)
    for start, stop, tank, values in windows:
        low, high = start - WINDOW_LEAD_MS, stop + WINDOW_TAIL_MS
        spent = [cast for cast in casts if cast[1] == tank and low <= cast[0] <= high]
        kind = "frenzy" if frenzy is not None and start >= frenzy else "peak or low"
        offered = ", ".join(dict.fromkeys(values))
        cast = ", ".join(f"{name} {(when - start) / 1000:+.1f}s" for when, _, name in spent) or "none"
        print(f"  {clock(start)}  {trace.name(tank):<10} {clock(stop - start):>9}  {kind:<11} "
              f"offered {offered}; cast {cast}")
    calls = notes(trace, HUMAN_CALL)
    if calls:
        print("  calls to a human tank  " + ", ".join(f"{rec['txt']} {clock(rec['t'])}" for rec in calls))
    picks = sorted((rec["t"], rec.get("g"), rec["txt"]) for rec in notes(trace, PERSONAL)
                   if str(rec.get("txt", "")).lower() not in NO_PICK)
    if picks:
        print("  marked bots' own buttons  " + ", ".join(f"{name} {trace.name(guid)} {clock(when)}"
                                                         for when, guid, name in picks))


def show_protect(trace: Trace) -> None:
    print("HAND OF PROTECTION")
    if not mine(trace):
        return
    duties = protect_duties(trace)
    if not duties:
        print(f"  {PROTECT} never written")
        return
    for start, stop, paladin, target, cast in duties:
        landed = f"cast {(cast - start) / 1000:+.1f}s" if cast is not None else "never cast"
        print(f"  {clock(start)}  {trace.name(paladin)} on {trace.name(target)}  held {clock(stop - start)}  {landed}")


def last_notes(trace: Trace, key: str) -> dict[int, str]:
    """Per bot, the last value its `key` carried."""
    return {rec.get("g", 0): str(rec.get("txt", "")) for rec in sorted(notes(trace, key), key=lambda rec: rec["t"])}


def bot_guids(trace: Trace) -> set[int]:
    return {member["g"] for member in trace.header.get("roster", []) if not member.get("h")}


def kites(trace: Trace) -> list[tuple[int, int, int]]:
    """`(start, stop, kiter)` per kite: a bot's run of `dbs.kite` slots up to its release, repicks merged."""
    out = []
    for guid, spans in holder_spans(trace, KITE, pull_end(trace)).items():
        run: tuple[int, int] | None = None
        for value, start, stop in spans:
            if value.isdigit() and value != "0":
                run = (run[0] if run else start, stop)
            elif run:
                out.append((run[0], run[1], guid))
                run = None
        if run:
            out.append((run[0], run[1], guid))
    return sorted(out)


def kite_rows(trace: Trace) -> list[tuple[int, int, int, int, list[str]]]:
    """`(start, stop, kiter, beast hits on it, tools spent)` per kite."""
    beasts = set(guids_of_entry(trace, NPC_BLOOD_BEAST))
    hits = [(rec["t"], rec.get("d")) for rec in trace.of("dmg") if rec.get("s") in beasts]
    tools = [(when, guid, KITE_CASTS[name]) for when, guid, name in casts_named(trace, frozenset(KITE_CASTS))]
    tools += [(when, guid, "Nitro") for when, guid in applications(trace, SPELL_NITRO_BOOSTS)]
    rows = []
    for start, stop, kiter in kites(trace):
        hit = sum(1 for when, victim in hits if victim == kiter and start <= when <= stop)
        used = [name for when, guid, name in sorted(tools) if guid == kiter and start <= when <= stop]
        rows.append((start, stop, kiter, hit, used))
    return rows


def kite_starts(trace: Trace) -> list[tuple[str | None, float | None, int, int | None, bool]]:
    """Per kite, in `kite_rows` order: `(the kiter's stand at the start, yd to a beast on it there, the spell it
    was casting there or 0, ms until it first moved or None, whether a snapshot showed the kiter)`."""
    runs = kites(trace)
    beasts = guids_of_entry(trace, NPC_BLOOD_BEAST)
    cols = ("t", "x", "y", "target", "moving", "casting")
    samples = track(trace, {kiter for _, _, kiter in runs} | beasts, cols)
    on_at: dict[int, list[tuple]] = collections.defaultdict(list)
    for guid in beasts:
        for row in samples.get(guid, []):
            on_at[row[0]].append(row)
    slots = holder_spans(trace, SLOT, pull_end(trace))
    out = []
    for start, stop, kiter in runs:
        mine_rows = [row for row in samples.get(kiter, []) if start <= row[0] <= stop]
        first = mine_rows[0] if mine_rows else None
        chaser = next((row for row in on_at.get(first[0], []) if row[3] == kiter), None) if first else None
        gap = dist2(first[1:3], chaser[1:3]) if chaser else None
        moved = next((row[0] - start for row in mine_rows if row[4]), None)
        cast = first[5] if first and trace.spells.get(first[5]) not in AUTO_SHOTS else 0
        out.append((held_at(slots, kiter, start), gap, cast, moved, first is not None))
    return out


def kite_start_text(trace: Trace, stand: str | None, gap: float | None, cast: int, moved: int | None,
                    seen: bool) -> str:
    parts = [stand_name(int(stand)) if stand and stand.isdigit() and stand != "0" else "no stand"]
    if gap is not None:
        parts.append(f"beast {gap:.1f} yd")
    if cast:
        parts.append(f"casting {trace.spells.get(cast, f'spell {cast}')}")
    if seen:
        parts.append("never moved" if moved is None else f"moved {moved / 1000:.1f} s")
    return ", ".join(parts)


def duty_casts(trace: Trace, key: str, spells: frozenset) -> list[tuple[int, int, int, int, int | None]]:
    """`(start, stop, holder, target, t of its cast or None)` per duty, a cast of `spells` on any target."""
    casts = casts_named(trace, spells)
    out = []
    for holder, spans in holder_spans(trace, key, pull_end(trace)).items():
        for value, start, stop in spans:
            if not value.isdigit() or value == "0":
                continue
            cast = next((when for when, guid, _ in casts
                         if guid == holder and start - PROTECT_LEAD_MS <= when <= stop + PROTECT_TAIL_MS), None)
            out.append((start, stop, holder, int(value), cast))
    return sorted(out)


def held_at(spans: dict[int, list[tuple[str, int, int]]], guid: int, when: int) -> str | None:
    return next((value for value, start, stop in spans.get(guid, []) if start <= when < stop), None)


def times_by(records, key: str) -> dict[int, list[int]]:
    out: dict[int, list[int]] = collections.defaultdict(list)
    for rec in records:
        out[rec.get(key)].append(rec["t"])
    for times in out.values():
        times.sort()
    return out


def slot_sight(trace: Trace) -> list[tuple[int, int, int, int, list[int]]]:
    """`(slot, casts its holders aimed at others, heals they took from others, ms held, holders)` per spread
    slot, triggered casts left out."""
    aimed = times_by((rec for rec in trace.of("cast")
                      if rec.get("tgt") and rec.get("tgt") != rec.get("s") and not rec.get("tr")), "s")
    healed = times_by((rec for rec in trace.of("heal") if rec.get("s") != rec.get("d")), "d")
    rows: dict[int, list] = {}
    for guid, spans in holder_spans(trace, SLOT, pull_end(trace)).items():
        for value, start, stop in spans:
            if not value.isdigit() or not 0 < int(value) < STACK:
                continue
            row = rows.setdefault(int(value), [0, 0, 0, []])
            for index, times in ((0, aimed.get(guid, [])), (1, healed.get(guid, []))):
                row[index] += bisect.bisect_left(times, stop) - bisect.bisect_left(times, start)
            row[2] += stop - start
            if guid not in row[3]:
                row[3].append(guid)
    return [(slot, *row) for slot, row in sorted(rows.items())]


def stand_kind(stand: str | None) -> str:
    if stand is None or not stand.isdigit() or stand == "0":
        return "no stand"
    if int(stand) == STACK:
        return "stack"
    return "tank spot" if int(stand) > STACK else "slot"


def non_tank_hits(trace: Trace) -> list[tuple[int, int, int, int]]:
    """`(t, beast, victim, its wave's start)` per beast hit on a non-tank player."""
    start_of = {guid: start for start, beasts in waves(trace) for guid in beasts}
    roster = roster_guids(trace)
    return [(rec["t"], rec["s"], rec["d"], start_of[rec["s"]]) for rec in trace.of("dmg")
            if rec.get("s") in start_of and rec.get("d") in roster and trace.roles.get(rec.get("d")) != "tank"]


def beast_hits(trace: Trace) -> dict[tuple[str, str], list[int]]:
    """Per (where a non-tank victim stood, its `dbs.target` rule): `[hits at the spawn, later]`."""
    end = pull_end(trace)
    slots, rules = holder_spans(trace, SLOT, end), holder_spans(trace, TARGET, end)
    out: dict[tuple[str, str], list[int]] = collections.defaultdict(lambda: [0, 0])
    for when, _, victim, start in non_tank_hits(trace):
        key = (stand_kind(held_at(slots, victim, when)), held_at(rules, victim, when) or "-")
        out[key][0 if when - start < SPAWN_HIT_MS else 1] += 1
    return dict(out)


def spawn_points(trace: Trace) -> dict[int, str]:
    """Per beast, where it spawned around him: `behind`, `beside` or `front`, from its first snapshot against his
    position and facing then."""
    boss = guids_of_entry(trace, NPC_SAURFANG)
    beasts = guids_of_entry(trace, NPC_BLOOD_BEAST)
    rows = track(trace, boss | beasts, ("t", "x", "y", "o"))
    his = sorted(row for guid in boss for row in rows.get(guid, []))
    stamps = [row[0] for row in his]
    out = {}
    for beast in beasts:
        if not rows.get(beast):
            continue
        when, x, y, _ = min(rows[beast])
        index = bisect.bisect_right(stamps, when) - 1
        if index < 0:
            continue
        _, his_x, his_y, facing = his[index]
        angle = abs((math.degrees(math.atan2(y - his_y, x - his_x) - facing) + 180.0) % 360.0 - 180.0)
        out[beast] = "behind" if angle > SPAWN_BEHIND_DEG else "front" if angle < SPAWN_FRONT_DEG else "beside"
    return out


def wave_shadowfury(trace: Trace) -> dict[int, int | None]:
    """Per wave start, the first Shadowfury cast within 5 s of it, or None."""
    casts = [when for when, _, _ in casts_named(trace, SHADOWFURY_NAME)]
    return {start: next((when for when in casts if start - SNAP_SLACK_MS <= when <= start + SHADOWFURY_MS), None)
            for start, _ in waves(trace)}


def show_sight(trace: Trace) -> None:
    print("SLOT SIGHT")
    if not mine(trace):
        return
    rows = slot_sight(trace)
    if not rows:
        print(f"  {SLOT} never wrote a slot")
        return
    print("  a minute held: casts the holders aimed at others, heals they took from others; a blind slot casts 0")
    for slot, aimed, healed, held, holders in rows:
        rate = 60000 / held if held else 0.0
        print(f"  slot {slot:<2}  {aimed * rate:5.1f} cast  {healed * rate:5.1f} healed  {names(trace, holders)}")


def show_beast_hits(trace: Trace) -> None:
    print("BEAST HITS ON NON-TANKS")
    if not mine(trace):
        return
    rows = beast_hits(trace)
    if not rows:
        print("  none")
        return
    spawn, later = sum(row[0] for row in rows.values()), sum(row[1] for row in rows.values())
    print(f"  {spawn + later} in {len(waves(trace))} wave(s): {spawn} under {SPAWN_HIT_MS / 1000:.1f} s into "
          f"the wave, still at the spawn, {later} later")
    early = [(when, beast, start) for when, beast, _, start in non_tank_hits(trace) if when - start < SPAWN_HIT_MS]
    furies = wave_shadowfury(trace)
    before = sum(1 for when, _, start in early if furies.get(start) is None or when < furies[start])
    lags = sorted(fury - start for start, fury in furies.items() if fury is not None)
    lag = f"{lags[len(lags) // 2] / 1000:.1f} s into the wave (median)" if lags else "never cast"
    print(f"  at the spawn: {before} before the wave's Shadowfury or with none, {len(early) - before} after; "
          f"Shadowfury {lag}")
    points = collections.Counter(spawn_points(trace).get(beast, "unseen") for _, beast, _ in early)
    print("  at the spawn by spawn point: " + ", ".join(f"{name} {points[name]}" for name in ("behind", "beside",
                                                                                              "front")))
    print(f"  {'stood':<10} {'rule':<11} {'spawn':>5} {'later':>5}")
    for (where, rule), (early, late) in sorted(rows.items(), key=lambda row: (-sum(row[1]), row[0])):
        print(f"  {where:<10} {rule:<11} {early:>5} {late:>5}")


def beast_taunt_casts(trace: Trace) -> list[tuple[int, int, str]]:
    """`(t, tank, spell)` per taunt a tank cast at a beast, Righteous Defense at a player."""
    beasts = guids_of_entry(trace, NPC_BLOOD_BEAST)
    roster = roster_guids(trace)
    out = []
    for rec in trace.of("cast"):
        name = trace.spells.get(rec.get("sp"), "")
        if name not in TANK_TAUNTS or rec.get("tr") or trace.roles.get(rec.get("s")) != "tank":
            continue
        target = rec.get("tgt")
        if target in beasts or (name == ALLY_TAUNT and target in roster):
            out.append((rec["t"], rec["s"], name))
    return sorted(out)


def scent_beasts(trace: Trace) -> list[tuple[int, int, int | None]]:
    """`(window start, beast, t a tank took it or None)` per beast loose on a non-tank player inside a Scent of
    Blood window, heroic only."""
    if trace.header.get("diff") not in HEROIC:
        return []
    roster = roster_guids(trace)
    targets = track(trace, guids_of_entry(trace, NPC_BLOOD_BEAST), ("t", "target"))
    out = []
    for start, _ in waves(trace):
        low, high = start + SCENT_FROM_MS, start + SCENT_FROM_MS + SCENT_MS
        for beast, samples in sorted(targets.items()):
            inside = sorted((when, target) for when, target in samples if low <= when <= high)
            loose = next((index for index, (_, target) in enumerate(inside)
                          if target in roster and trace.roles.get(target) != "tank"), None)
            if loose is None:
                continue
            taken = next((when for when, target in inside[loose:] if trace.roles.get(target) == "tank"), None)
            out.append((low, beast, taken))
    return out


def show_taunts(trace: Trace) -> None:
    print("BEAST TAUNTS")
    if not mine(trace):
        return
    casts = collections.Counter((guid, name) for _, guid, name in beast_taunt_casts(trace))
    tanks = sorted({guid for guid, _ in casts}, key=trace.name)
    by_tank = "; ".join(f"{trace.name(guid)} " + ", ".join(f"{name} {count}" for (who, name), count in
                                                          sorted(casts.items()) if who == guid) for guid in tanks)
    print(f"  tank taunts at beasts: {by_tank or 'none'}")
    if trace.header.get("diff") not in HEROIC:
        print("  Scent of Blood: heroic only")
        return
    rows = scent_beasts(trace)
    taken = sum(1 for row in rows if row[2] is not None)
    print(f"  Scent of Blood: {len(rows)} beast(s) loose on a player, {taken} taken by a tank, "
          f"{len(rows) - taken} never")
    for start, beast, when in rows:
        fate = f"taken {clock(when)}" if when is not None else "never taken"
        print(f"    {clock(start)}  {trace.name(beast)}  {fate}")


def show_opening(trace: Trace) -> None:
    print("OPENING")
    if not mine(trace):
        return
    held, leads, circles = last_notes(trace, OPENING), last_notes(trace, ARMY), last_notes(trace, CIRCLE)
    swing = first_swing(trace)
    if not (held or leads or circles or swing):
        print(f"  {OPENING} never written")
        return
    for value in ("parked", "walking", "none"):
        bots = [guid for guid, stand in held.items() if stand == value]
        if bots:
            print(f"  {value:<8} {len(bots):>2}  {names(trace, bots)}")
    for guid, lead in sorted(leads.items(), key=lambda item: trace.name(item[0])):
        print(f"  Army of the Dead  {trace.name(guid)}  "
              f"{'not cast' if lead == 'none' else lead + ' s before the pull'}")
    for guid, down in sorted(circles.items(), key=lambda item: trace.name(item[0])):
        print(f"  Demonic Circle    {trace.name(guid)}  {'down' if down == '1' else 'missing'}")
    if swing:
        print(f"  his first swing   {swing_victim(trace, swing[1])}  {clock(swing[0])}")


def swing_victim(trace: Trace, victim: int) -> str:
    return f"{trace.name(victim)} ({trace.roles.get(victim) or 'no player'})"


def show_kites(trace: Trace) -> None:
    print("KITES")
    if not mine(trace):
        return
    rows = kite_rows(trace)
    if not rows:
        print(f"  {KITE} never written")
        return
    for (start, stop, kiter, hit, used), begun in zip(rows, kite_starts(trace)):
        print(f"  {clock(start)}  {trace.name(kiter):<10} {clock(stop - start):>9}  {hit} hit(s)  "
              f"{', '.join(used) or 'no tool'}  from {kite_start_text(trace, *begun)}")


def show_cheats(trace: Trace) -> None:
    print("CHEATS")
    if not mine(trace):
        return
    rows = own_cheats(trace)
    if not rows:
        print("  no dbs.* or icc.* cheat fired")
        return
    for key, entry in rows:
        print(f"  {key}  {entry['n']} use(s) from {clock(entry['first'])}  by {names(trace, entry['bots'])}")


def beast_life(trace: Trace) -> dict[int, tuple[int, int]]:
    rows = track(trace, guids_of_entry(trace, NPC_BLOOD_BEAST), ("t", "hp"))
    alive = {guid: [when for when, hp in samples if hp > 0] for guid, samples in rows.items()}
    return {guid: (seen[0], seen[-1]) for guid, seen in alive.items() if seen}


def waves(trace: Trace) -> list[tuple[int, list[int]]]:
    out: list[tuple[int, list[int]]] = []
    for guid, (first, _) in sorted(beast_life(trace).items(), key=lambda item: (item[1][0], item[0])):
        if out and first - out[-1][0] <= WAVE_SPLIT_MS:
            out[-1][1].append(guid)
        else:
            out.append((first, [guid]))
    return out


def judged_waves(trace: Trace) -> list[tuple[int, list[int]]]:
    """Waves that came at least 5 s before the end: a younger one's beasts die with him."""
    end = pull_end(trace)
    return [row for row in waves(trace) if end - row[0] >= LATE_WAVE_MS]


def blood_power(trace: Trace) -> list[tuple[int, int]]:
    rows = track(trace, guids_of_entry(trace, NPC_SAURFANG), ("t", "power"))
    return sorted(sample for samples in rows.values() for sample in samples)


def power_at(samples: list[tuple[int, int]], when: int) -> int | None:
    index = bisect.bisect_right(samples, (when + SNAP_SLACK_MS, 1 << 30))
    return samples[index - 1][1] if index else None


def peak_power_near(samples: list[tuple[int, int]], when: int) -> int | None:
    near = [power for stamp, power in samples if abs(stamp - when) <= SNAP_SLACK_MS]
    return max(near) if near else power_at(samples, when)


def first_swing(trace: Trace) -> tuple[int, int] | None:
    boss = guids_of_entry(trace, NPC_SAURFANG)
    return min(((rec["t"], rec.get("d")) for rec in trace.of("dmg")
                if rec.get("s") in boss and rec.get("sp") == 0 and rec["t"] >= 0), default=None)


def first_holders(trace: Trace, key: str) -> dict[int, int]:
    out: dict[int, int] = {}
    for guid, spans in holder_spans(trace, key, pull_end(trace)).items():
        held = next((int(value) for value, _, _ in spans if value.isdigit() and value != "0"), None)
        if held is not None:
            out[guid] = held
    return out


def roster_class(trace: Trace) -> dict[int, int]:
    return {member["g"]: member.get("c") for member in trace.header.get("roster", [])}


def control_duties(trace: Trace) -> list[tuple[int, int, int, int, int | None]]:
    casts = [(rec["t"], rec.get("s"), rec.get("tgt"), trace.spells.get(rec.get("sp"), ""))
             for rec in trace.of("cast")]
    out = []
    for caster, spans in holder_spans(trace, CONTROL, pull_end(trace)).items():
        for value, start, stop in spans:
            if not value.isdigit() or value == "0":
                continue
            beast = int(value)
            cast = next((when for when, source, target, name in casts
                         if source == caster and name in CONTROL_SPELLS
                         and (target == beast or (not target and name in UNTARGETED_CONTROL))
                         and start - PROTECT_LEAD_MS <= when <= stop + PROTECT_TAIL_MS), None)
            out.append((start, stop, caster, beast, cast))
    return sorted(out)


def cover_duties(trace: Trace) -> list[tuple[int, int, int, str, int | None]]:
    casts = casts_named(trace, frozenset(COVER_RUN_MS))
    out = []
    for holder, spans in holder_spans(trace, COVER, pull_end(trace)).items():
        for value, start, stop in spans:
            name = COVER_NAMES.get(value)
            if name is None:
                continue
            cast = next((when for when, guid, spell in casts if guid == holder and spell == name
                         and start - PROTECT_LEAD_MS <= when <= stop + PROTECT_TAIL_MS), None)
            out.append((start, stop, holder, name, cast))
    return sorted(out)


def share(part: int, whole: int) -> float:
    return part / whole if whole else 0.0


def guide_spread(trace: Trace) -> tuple[str, str]:
    rows = novas(trace)
    if not rows:
        return "n/a", "no Blood Nova hit anyone"
    shared = sum(1 for _, hit in rows if len(hit) > 1)
    return ("pass" if share(shared, len(rows)) < NOVA_SHARED_PASS else "FAIL"), f"{shared}/{len(rows)} shared"


def boss_targets(trace: Trace) -> list[tuple[int, int]]:
    """`(t, his target)` per snapshot of him, in time order."""
    rows = track(trace, guids_of_entry(trace, NPC_SAURFANG), ("t", "target"))
    return sorted(sample for samples in rows.values() for sample in samples)


def guide_sight(trace: Trace) -> tuple[str, str]:
    rows = [row for row in slot_sight(trace) if row[3] >= SIGHT_HELD_MS]
    if not rows:
        return "n/a", f"no slot held {SIGHT_HELD_MS // 1000} s"
    blind = [f"slot {slot}" for slot, aimed, _, held, _ in rows if aimed * 60000 / held < SIGHT_CASTS_A_MINUTE]
    measured = f"{len(rows) - len(blind)}/{len(rows)} slots" + (f", blind: {', '.join(blind)}" if blind else "")
    return ("pass" if not blind else "FAIL"), measured


def guide_rune_swap(trace: Trace) -> tuple[str, str]:
    rows = swaps(trace)
    if not rows:
        return "n/a", "no Rune of Blood landed"
    targets = boss_targets(trace)

    def taken(when: int, tank: int) -> bool:
        return any(when <= at <= when + SWAP_MS and target != tank and trace.roles.get(target) == "tank"
                   for at, target in targets)

    fast = sum(1 for when, tank, _, taunt, _ in rows
               if (taunt is not None and taunt - when <= SWAP_MS) or taken(when, tank))
    return ("pass" if share(fast, len(rows)) >= SWAP_PASS else "FAIL"), f"{fast}/{len(rows)} runes"


def guide_bait(trace: Trace) -> tuple[str, str]:
    bots = {member["g"] for member in trace.header.get("roster", []) if not member.get("h")}
    paladins = sorted(guid for guid, cls in roster_class(trace).items()
                      if cls == CLASS_PALADIN and trace.roles.get(guid) == "heal" and guid in bots)
    if not paladins:
        return "n/a", "no bot healer paladin"
    held = stands(trace)
    fury = holder_spans(trace, RIGHTEOUS_FURY, pull_end(trace))
    dead_at = first_deaths(trace)
    parts = []
    good = True
    for guid in paladins:
        stand = held.get(guid, [0])[0]
        reads = fury.get(guid, [])
        starts = [start for start, _ in waves(trace) if dead_at.get(guid) is None or start < dead_at[guid]]
        if not reads:
            on, state = False, "fury unread"
        elif starts:
            hits = sum(1 for when in starts
                       if any(value == "1" and start <= when < stop for value, start, stop in reads))
            on, state = hits == len(starts), f"fury on at {hits}/{len(starts)} waves"
        else:
            on = any(value == "1" for value, _, _ in reads)
            state = "fury on, no wave" if on else "fury off, no wave"
        good = good and stand in BAIT_SLOTS and on
        parts.append(f"{trace.name(guid)} {stand_name(stand) if stand else 'no stand'} {state}")
    return ("pass" if good else "FAIL"), ", ".join(parts)


def guide_shadowfury(trace: Trace) -> tuple[str, str]:
    casts = [when for when, _, _ in casts_named(trace, SHADOWFURY_NAME)]
    if not casts and not notes(trace, SHADOWFURY):
        return "n/a", "no Shadowfury duty or cast"
    rows = judged_waves(trace)
    if not rows:
        return "n/a", "no beast wave"
    caught = sum(1 for start, _ in rows if any(start - SNAP_SLACK_MS <= when <= start + SHADOWFURY_MS
                                               for when in casts))
    return ("pass" if caught == len(rows) else "FAIL"), f"{caught}/{len(rows)} waves"


def guide_melee_beast(trace: Trace) -> tuple[str, str]:
    split = [beasts for _, beasts in judged_waves(trace) if len(beasts) > 1]
    if not split:
        return "n/a", "no wave of two or more beasts"
    picked = {guid for guid, spans in holder_spans(trace, MELEE_BEAST, pull_end(trace)).items()
              if any(value == "1" for value, _, _ in spans)}
    taken = sum(1 for beasts in split if picked & set(beasts))
    bots, held = target_time(trace).get("meleebeast", (0, 0))
    verdict = "pass" if taken == len(split) and bots else "FAIL"
    return verdict, f"{taken}/{len(split)} waves, {bots} melee bot(s) on it for {clock(held)} in all"


def guide_melee_hold(trace: Trace) -> tuple[str, str]:
    if not notes(trace, HELD):
        return "n/a", f"{HELD} never written"
    end = pull_end(trace)
    held = {}
    for beast, spans in holder_spans(trace, HELD, end).items():
        first = next((start for value, start, _ in spans if value == "1"), None)
        if first is not None:
            held[beast] = first
    rows = waves(trace)
    melee = {guid for guid in bot_guids(trace) if trace.roles.get(guid) == "melee"}
    beasts = set(beast_life(trace))
    duties = (holder_spans(trace, STUN, end), holder_spans(trace, CONTROL, end))
    early = sum(1 for rec in trace.of("cast")
                if not rec.get("tr") and rec.get("s") in melee and rec.get("tgt") in beasts
                and rec["t"] < held.get(rec["tgt"], end + 1)
                and all(held_at(spans, rec["s"], rec["t"]) != str(rec["tgt"]) for spans in duties))
    verdict = "pass" if early < max(len(rows), 1) else "FAIL"
    return verdict, f"{early} melee cast(s) at a beast before it was held, {len(rows)} wave(s)"


def guide_beast_hits(trace: Trace) -> tuple[str, str]:
    rows = waves(trace)
    if not rows:
        return "n/a", "no beast wave"
    beasts = set(beast_life(trace))
    roster = roster_guids(trace)
    hits = [rec["d"] for rec in trace.of("dmg") if rec.get("s") in beasts and rec.get("d") in roster]
    loose = sum(1 for victim in hits if trace.roles.get(victim) != "tank")
    verdict = "pass" if loose < len(rows) else "FAIL"
    return verdict, f"{loose} on non-tanks, {len(hits) - loose} on tanks, {len(rows)} wave(s)"


def guide_beast_deaths(trace: Trace) -> tuple[str, str]:
    lives = beast_life(trace)
    if not lives:
        return "n/a", "no beast seen"
    end = pull_end(trace)
    spans = [last - first for first, last in lives.values() if end - last > SNAP_SLACK_MS]
    judged = len(spans) + sum(1 for first, last in lives.values()
                              if end - last <= SNAP_SLACK_MS and end - first > BEAST_LIFE_MS)
    if not judged:
        return "n/a", f"{len(lives)} beast(s) up under {BEAST_LIFE_MS // 1000} s at the end"
    quick = sum(1 for span in spans if span <= BEAST_LIFE_MS)
    slowest = f", slowest {clock(max(spans))[:-4]}" if spans else ""
    verdict = "pass" if share(quick, judged) >= BEAST_DEATH_PASS else "FAIL"
    return verdict, f"{quick}/{judged} dead in time{slowest}"


def guide_control(trace: Trace) -> tuple[str, str]:
    duties = control_duties(trace)
    if not duties:
        return "n/a", f"{CONTROL} never written"
    judged = [row for row in duties if row[4] is not None or row[1] - row[0] >= CONTROL_JUDGED_MS]
    dropped = f", {len(duties) - len(judged)} released sooner" if len(judged) < len(duties) else ""
    if not judged:
        return "n/a", f"0 held {CONTROL_JUDGED_MS / 1000:.1f} s{dropped}"
    cast = sum(1 for row in judged if row[4] is not None)
    verdict = "pass" if share(cast, len(judged)) >= DUTY_CAST_PASS else "FAIL"
    return verdict, f"{cast}/{len(judged)} cast{dropped}"


def guide_protect(trace: Trace) -> tuple[str, str]:
    duties = protect_duties(trace)
    if not duties:
        return "n/a", f"{PROTECT} never written"
    power = blood_power(trace)
    frenzy = frenzy_start(trace)
    classes = roster_class(trace)
    cast = sum(1 for row in duties if row[4] is not None)
    timed = sum(1 for start, *_ in duties
                if (frenzy is not None and start >= frenzy) or (peak_power_near(power, start) or 0) >= PEAK_POWER)
    cloth = sum(1 for row in duties if classes.get(row[3]) in CLOTH)
    good = share(cast, len(duties)) >= DUTY_CAST_PASS and timed == cloth == len(duties)
    return ("pass" if good else "FAIL"), f"{cast}/{len(duties)} cast, {timed} timed, {cloth} on cloth"


def guide_mark_plan(trace: Trace) -> tuple[str, str]:
    rows = marks(trace)
    if not rows:
        return "n/a", "no Mark landed"
    healers = first_holders(trace, MARKHEAL)
    victims = [victim for _, victim, _, _ in rows[:len(MARK_PLAN)]]
    plan = [healers.get(victim) for victim in victims]
    bots = bot_guids(trace)
    paladins = sorted(guid for guid, cls in roster_class(trace).items()
                      if cls == CLASS_PALADIN and trace.roles.get(guid) == "heal" and guid in bots)
    top = paladins[0] if paladins else plan[0]
    paladin = roster_class(trace).get(top) == CLASS_PALADIN
    exempt: list[str] = []
    for index, (when, victim, _, _) in enumerate(rows[:len(MARK_PLAN)]):
        reach = BEACON_REACH if paladin and top not in plan[:index] else HEAL_REACH
        spots = at(trace, top, when), at(trace, victim, when)
        far = top is not None and None not in spots and dist2(*spots) > reach
        exempt.append("" if MARK_PLAN[index] != MARK_PLAN[0] else
                      " (own)" if victim == top else " (out of reach)" if far else "")
    good = all(healer is not None and healer != victim for healer, victim in zip(plan, victims))
    for index, healer in enumerate(plan):
        if not exempt[index]:
            same = healer == top
            good = good and (same if MARK_PLAN[index] == MARK_PLAN[0] else not same)
    first = next((index for index, healer in enumerate(plan) if healer == top and not exempt[index]), None)
    beaconed = first is not None and any(
        rec.get("d") == victims[first] and rec.get("s") == top
        for rec in trace.of("aura") if rec.get("sp") == SPELL_BEACON_OF_LIGHT and not rec.get("r"))
    good = good and (beaconed or not paladin or first is None)
    if first is None:
        beacon = f"{trace.name(top) if top else 'nobody'} carries none"
    else:
        beacon = (f"beacon on {first + 1}" if beaconed
                  else f"no beacon on {first + 1}" if paladin else f"no paladin on {first + 1}")
    carried = ", ".join(f"{index + 1} {trace.name(guid) if guid else 'nobody'}{exempt[index]}"
                        for index, guid in enumerate(plan))
    return ("pass" if good else "FAIL"), f"{carried}; {beacon}"


def guide_lust(trace: Trace) -> tuple[str, str]:
    frenzy = frenzy_start(trace)
    casts = casts_named(trace, LUST)
    if not casts:
        return ("n/a" if frenzy is None else "FAIL"), "none cast"
    when, _, name = casts[0]
    up = sum(1 for first, last in beast_life(trace).values() if first <= when <= last)
    good = frenzy is not None and when >= frenzy and up == 0
    entered = clock(frenzy) if frenzy is not None else "never"
    return ("pass" if good else "FAIL"), f"{name} {clock(when)}, Frenzy {entered}, {up} beast(s) up"


def frenzy_cover_samples(trace: Trace) -> list[int]:
    frenzy, end = frenzy_start(trace), pull_end(trace)
    if frenzy is None:
        return []
    return [when for when, power in blood_power(trace)
            if frenzy <= when <= end - COVER_PASS_MS and power > FRENZY_COVER_POWER]


def guide_covers(trace: Trace) -> tuple[str, str]:
    end = pull_end(trace)
    duties = [row for row in cover_duties(trace) if end - row[0] >= COVER_PASS_MS]
    frenzy = frenzy_start(trace)
    due = bool(frenzy_cover_samples(trace))
    if not duties:
        return ("FAIL" if due else "n/a"), f"{COVER} never written"
    cast = [row for row in duties if row[4] is not None]
    late = sum(1 for row in cast if frenzy is not None and row[4] >= frenzy)
    kinds = ", ".join(f"{name} {count}" for name, count in collections.Counter(row[3] for row in cast).items())
    good = share(len(cast), len(duties)) >= DUTY_CAST_PASS and (late or not due)
    return ("pass" if good else "FAIL"), f"{len(cast)}/{len(duties)} cast ({kinds or 'none'}), {late} in Frenzy"


def guide_cover_uptime(trace: Trace) -> tuple[str, str]:
    if frenzy_start(trace) is None:
        return "n/a", "never in Frenzy"
    samples = frenzy_cover_samples(trace)
    if not samples:
        return "n/a", (f"Blood Power never over {FRENZY_COVER_POWER} in Frenzy before the last "
                       f"{COVER_PASS_MS // 1000} s")
    runs = [(when, when + COVER_RUN_MS[name]) for when, _, name in casts_named(trace, frozenset(COVER_RUN_MS))]
    covered = sum(1 for when in samples if any(start <= when < stop for start, stop in runs))
    part = share(covered, len(samples))
    return ("pass" if part >= COVER_UPTIME_PASS else "FAIL"), f"{100 * part:.0f}% of {len(samples)} snapshot(s)"


def guide_opening(trace: Trace) -> tuple[str, str]:
    held = {guid: stand for guid, stand in last_notes(trace, OPENING).items() if stand != "none"}
    if not held:
        return "n/a", f"{OPENING} never written"
    walking = [guid for guid, stand in held.items() if stand != "parked"]
    measured = f"{len(held) - len(walking)}/{len(held)} parked"
    return ("pass" if not walking else "FAIL"), measured + (f", walking: {names(trace, walking)}" if walking else "")


def guide_first_swing(trace: Trace) -> tuple[str, str]:
    swing = first_swing(trace)
    if swing is None:
        return "n/a", "no swing of his logged"
    when, victim = swing
    return ("pass" if trace.roles.get(victim) == "tank" else "FAIL"), f"{swing_victim(trace, victim)} {clock(when)}"


def army_lead_ok(lead: str) -> bool:
    try:
        return ARMY_LEAD_S[0] <= float(lead) <= ARMY_LEAD_S[1]
    except ValueError:
        return False


def guide_army(trace: Trace) -> tuple[str, str]:
    leads = last_notes(trace, ARMY)
    if not leads:
        return "n/a", f"{ARMY} never written"
    rows = sorted(leads.items(), key=lambda item: trace.name(item[0]))
    measured = ", ".join(f"{trace.name(guid)} {lead}{'' if lead == 'none' else ' s'}" for guid, lead in rows)
    return ("pass" if all(army_lead_ok(lead) for lead in leads.values()) else "FAIL"), measured


def guide_circle(trace: Trace) -> tuple[str, str]:
    circles = last_notes(trace, CIRCLE)
    if not circles:
        return "n/a", f"{CIRCLE} never written"
    held = stands(trace)
    slotted = {guid: value for guid, value in circles.items() if 0 < held.get(guid, [0])[0] < STACK}
    if not slotted:
        return "n/a", f"no bot warlock on a slot, {len(circles)} elsewhere"
    down = sum(1 for value in slotted.values() if value == "1")
    elsewhere = f", {len(circles) - len(slotted)} off a slot" if len(slotted) < len(circles) else ""
    return ("pass" if down == len(slotted) else "FAIL"), f"{down}/{len(slotted)} down{elsewhere}"


def nova_landings(trace: Trace) -> list[int]:
    """When each Blood Nova of his landed: his cast's start plus its cast time. A Nova that hit nobody writes no
    damage row, so `novas` misses it."""
    boss = guids_of_entry(trace, NPC_SAURFANG)
    return sorted(rec["t"] + rec.get("ct", 0) for rec in trace.of("cast")
                  if rec.get("sp") in BLOOD_NOVA_CASTS and rec.get("s") in boss)


def guide_frost_trap(trace: Trace) -> tuple[str, str]:
    bots = bot_guids(trace)
    hunters = {guid for guid, cls in roster_class(trace).items() if cls == CLASS_HUNTER and guid in bots}
    if not hunters:
        return "n/a", "no bot hunter"
    rows = waves(trace)
    if not rows:
        return "n/a", "no beast wave"
    casts = [when for when, guid, _ in casts_named(trace, FROST_TRAP) if guid in hunters]
    lands = nova_landings(trace)

    def after_nova(when: int) -> bool:
        return any(0 <= when - land <= TRAP_AFTER_NOVA_MS for land in lands)

    laid = sum(1 for start, _ in rows
               if any(start - TRAP_LIFE_MS < when <= start and after_nova(when) for when in casts))
    return ("pass" if laid == len(rows) else "FAIL"), f"{laid}/{len(rows)} waves"


def guide_tricks(trace: Trace) -> tuple[str, str]:
    duties = holder_spans(trace, STUN, pull_end(trace))
    if not duties:
        return "n/a", f"{STUN} never written"
    rows = judged_waves(trace)
    if not rows:
        return "n/a", "no beast wave"
    targets = boss_targets(trace)

    def holder_at(when: int) -> int | None:
        index = bisect.bisect_right(targets, (when, float("inf"))) - 1
        return targets[index][1] if index >= 0 else None

    casts = [(rec["t"], rec.get("tgt")) for rec in trace.of("cast")
             if rec.get("sp") in TRICKS_CASTS and rec.get("s") in duties and not rec.get("tr")]
    free = [when for when, tank in casts if trace.roles.get(tank) == "tank" and tank != holder_at(when)]
    covered = sum(1 for start, _ in rows if any(start - SNAP_SLACK_MS <= when <= start + TRICKS_MS for when in free))
    return ("pass" if covered == len(rows) else "FAIL"), f"{covered}/{len(rows)} waves"


def guide_kites(trace: Trace) -> tuple[str, str]:
    rows = kite_rows(trace)
    if not rows:
        return "n/a", f"{KITE} never written"
    hit = sum(1 for row in rows if row[3])
    used = collections.Counter(name for row in rows for name in row[4])
    tools = ", ".join(f"{name} {used[name]}" for name in KITE_TOOLS)
    return ("pass" if share(hit, len(rows)) <= KITE_HIT_PASS else "FAIL"), f"{hit}/{len(rows)} hit; {tools}"


def guide_nitro(trace: Trace) -> tuple[str, str]:
    bots = bot_guids(trace)
    uses = [(when, guid) for when, guid in applications(trace, SPELL_NITRO_BOOSTS) if guid in bots]
    if not uses:
        return "n/a", "no Nitro Boosts used"
    runs = kites(trace)
    on = sum(1 for when, guid in uses
             if any(kiter == guid and start <= when <= stop + SNAP_SLACK_MS for start, stop, kiter in runs))
    return ("pass" if on == len(uses) else "FAIL"), f"{on}/{len(uses)} on kites"


def guide_typhoon(trace: Trace) -> tuple[str, str]:
    duties = duty_casts(trace, TYPHOON, TYPHOON_NAME)
    if not duties:
        return "n/a", f"{TYPHOON} never written"
    cast = sum(1 for row in duties if row[4] is not None)
    return ("pass" if share(cast, len(duties)) >= DUTY_CAST_PASS else "FAIL"), f"{cast}/{len(duties)} cast"


def guide_stun(trace: Trace) -> tuple[str, str]:
    duties = holder_spans(trace, STUN, pull_end(trace))
    if not duties:
        return "n/a", f"{STUN} never written"
    rows = judged_waves(trace)
    if not rows:
        return "n/a", "no beast wave"
    stunned = {int(value) for spans in duties.values() for value, _, _ in spans if value.isdigit() and value != "0"}
    covered = sum(1 for _, beasts in rows if stunned & set(beasts))
    kidney = sum(1 for _, guid, _ in casts_named(trace, KIDNEY_SHOT) if guid in duties)
    return ("pass" if covered == len(rows) else "FAIL"), f"{covered}/{len(rows)} waves, {kidney} Kidney Shot(s)"


GUIDE = (
    ("Blood Nova spread", f"under {100 * NOVA_SHARED_PASS:.0f}% of novas shared", guide_spread),
    ("every slot in sight", f"{SIGHT_CASTS_A_MINUTE} casts a minute at others from each slot held "
     f"{SIGHT_HELD_MS // 1000} s", guide_sight),
    ("rune swap at once", f"{100 * SWAP_PASS:.0f}% off the rune tank within {SWAP_MS // 1000} s", guide_rune_swap),
    ("paladin bait at the back", "each bot healer paladin on slot 6 or 7, fury on at every wave", guide_bait),
    ("Shadowfury each wave", f"one within {SHADOWFURY_MS // 1000} s of every wave", guide_shadowfury),
    ("a back beast to the melee", "one picked each wave, melee on it", guide_melee_beast),
    ("melee wait for held beasts", "under one melee cast a wave at a beast not yet stunned or on a tank",
     guide_melee_hold),
    ("nobody hit by a beast", "under one hit on a non-tank a wave", guide_beast_hits),
    ("beasts die at once", f"{100 * BEAST_DEATH_PASS:.0f}% within {BEAST_LIFE_MS // 1000} s", guide_beast_deaths),
    ("stuns and slows on beasts",
     f"{100 * DUTY_CAST_PASS:.0f}% of {CONTROL} duties held {CONTROL_JUDGED_MS / 1000:.1f} s cast", guide_control),
    ("Hand of Protection", f"{100 * DUTY_CAST_PASS:.0f}% cast, all at {PEAK_POWER}+ or Frenzy, on cloth",
     guide_protect),
    ("Mark healing plan", "1 and 3 share a healer, 2 another; beacon on 1", guide_mark_plan),
    ("lust in Frenzy", "after Frenzy with no beast up", guide_lust),
    ("raid covers", f"{100 * DUTY_CAST_PASS:.0f}% of {COVER} duties cast, one in Frenzy", guide_covers),
    ("covers over 50 in Frenzy", f"{100 * COVER_UPTIME_PASS:.0f}% of those snapshots", guide_cover_uptime),
    ("opening spots", "every stand holder parked at the pull", guide_opening),
    ("first swing on a tank", "his first melee swing lands on a tank", guide_first_swing),
    ("Army before the pull", f"every bot death knight {ARMY_LEAD_S[0]:.0f}-{ARMY_LEAD_S[1]:.0f} s before",
     guide_army),
    ("Demonic Circle down", "every bot warlock on a slot has its circle down at the pull", guide_circle),
    ("Frost Trap each wave", f"a bot hunter's standing at every wave, laid within {TRAP_AFTER_NOVA_MS // 1000} s "
     "after a Blood Nova", guide_frost_trap),
    ("kite a chasing beast", f"at most {100 * KITE_HIT_PASS:.0f}% of kites hit", guide_kites),
    ("Nitro only on kites", "every Nitro Boosts inside a kite", guide_nitro),
    ("Typhoon on chasing beasts", f"{100 * DUTY_CAST_PASS:.0f}% of {TYPHOON} duties cast", guide_typhoon),
    ("rogue stun each wave", "a rogue on a beast of every wave", guide_stun),
    ("Tricks each wave", f"the stun rogue's on a tank not holding him within {TRICKS_MS // 1000} s of every wave",
     guide_tricks),
)


def guide_rows(trace: Trace) -> list[tuple[str, str, str, str]]:
    return [(name, rule, *measure(trace)) for name, rule, measure in GUIDE]


def show_guide(trace: Trace) -> None:
    print("GUIDE")
    if not mine(trace):
        return
    print("  each guide tactic: pass or FAIL against its rule [in brackets], then what the pull measured\n")
    for name, rule, verdict, measured in guide_rows(trace):
        print(f"    {name:<26} {verdict:<4}  [{rule}] {measured}")


SECTIONS = (
    ("phases", "dbs.phase: 1, then 2 once he is in Frenzy", show_phases),
    ("slots", "each bot's stand: a slot, the stack or a tank spot", show_slots),
    ("targets", "what the resolver had the bots on, by rule", show_targets),
    ("swaps", "each Rune of Blood, the swap taunt after it and the rune tank's yield", show_swaps),
    ("novas", "each Blood Nova and how many players it hit", show_novas),
    ("kills", "each Blood Beast and the ranged on its kill duty", show_kills),
    ("control", "each control duty on a beast", show_control),
    ("marks", "each Mark of the Fallen Champion, its healer and fate", show_marks),
    ("defensives", "tank buttons, calls to a human tank, the marked bots' own buttons", show_defensives),
    ("protect", "each Hand of Protection duty and whether the hand went out", show_protect),
    ("opening", "stands parked at the pull, Army of the Dead leads, Demonic Circles, his first swing", show_opening),
    ("kites", "each kite of a chasing beast, its hits, the tools spent and its start", show_kites),
    ("sight", "per spread slot, casts its holders aimed at others and heals they took, a minute held", show_sight),
    ("beasthits", "beast hits on non-tanks by where the victim stood, its rule, spawn or later, the spawn hits "
                  "against the Shadowfury and by spawn point", show_beast_hits),
    ("taunts", "tank taunts at beasts, and beasts loose in a Scent of Blood window", show_taunts),
    ("cheats", "this encounter's cheat uses", show_cheats),
    ("guide", "one line per video guide tactic: pass or FAIL against its rule, the value", show_guide),
)

SUMMARY = ("marks",)


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
