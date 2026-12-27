#!/usr/bin/env python3
"""Read a Sindragosa pull from a RaidObs trace: her phases, every bot duty, and the drakes before her.

    sindragosa.py <file>              every section
    sindragosa.py <file> --phases     sg.phase: ground, air, last
    sindragosa.py <file> --tanks      tank roles, the breath count, swaps, externals, the brake, tank buttons
    sindragosa.py <file> --stands     per bot: the ground stands it held
    sindragosa.py <file> --cold       each Blistering Cold: who ran where, whom it hit
    sindragosa.py <file> --unchained  each Unchained Magic carrier: its rules, peak Instability, splash sources
    sindragosa.py <file> --chilled    per player: Chilled to the Bone stops and peak stacks
    sindragosa.py <file> --hits       each Tail Smash, Cleave and Frost Breath hit on a non-tank bot: where it stood
    sindragosa.py <file> --tail       each Tail Smash: her turn into it, her holder's range, its hits on bots
    sindragosa.py <file> --air        each air phase: beacons, bombs, hides per bomb, tomb hold, prisoners, bomb deaths,
                                      walks, tomb pair changes and tomb wear up to the 4th blast
    sindragosa.py <file> --model      each held air tomb: the tomb model's projection for the 4th blast, what landed
    sindragosa.py <file> --last       the last phase: beacons, tombs, holds, swaps, free tank hides, Buffet peaks
    sindragosa.py <file> --collapse   the last phase's fall: first tank and sixth death, her pace, own Backlash deaths
    sindragosa.py <file> --lastheal   the last phase's healing: able healers, carriers' healing, externals, their deaths
    sindragosa.py <file> --aims       the last phase to the 6th death against its aims: Buffet casts hidden from,
                                      stacks, dodges, walks, time on her and healing by what a bot does, Backlash
    sindragosa.py <file> --ahead      the heals timed before her hits, how her breath's read size fits, burst deaths
    sindragosa.py <file> --cleave     the last phase to the 6th death: damage dealers' time on her, on a tomb and on
                                      neither, their damage on each, each tomb's life, players frozen without a beacon
    sindragosa.py <file> --light      the holy paladin's Beacon of Light: time on her tank by phase and what kept it
                                      off, the wait after a swap, its casts, where his heals' copies land, his mana
    sindragosa.py --window <report>...  --aims, --cleave, --light, --ahead, threat in the opening and as she lands, tank and healer
                                      deaths in the last phase, the air phases' walks and the --guide fails over
                                      every pull a window report lists, by composition (--traces <dir> for another log dir,
                                      --jobs <n> to read that many traces at once)
    sindragosa.py <file> --targets    per bot: the resolver rules it was handed
    sindragosa.py <file> --drakes     Rimefang and Spinestalker: tanks, flights, brake, dodges, buttons
    sindragosa.py <file> --cheats     this encounter's cheat uses
    sindragosa.py <file> --guide      one line per video guide tactic: what the pull measured, PASS or FAIL

What the generic views miss here:

- **A `sindragosa` trace is a drakes pull or a boss pull.** Rimefang and Spinestalker have no boss
  state, so their pull is marked under her slug and carries `sg.drake.*`; hers carries `sg.phase`.
  The banner names the silent keys of the kind the trace is, never `sg.gauntlet.*` (her gauntlet's)
  nor `sg.group`, `sg.tomb`, `sg.freedfallback` and `sg.flaredblue`, which no code writes.
- **`sg.phase` is her script's own state**, per bot: `air` from takeoff to touchdown, `last` at 35%
  or under on the ground, `ground` otherwise.
- **`sg.tank` is a role per tank**: `1` the holder at her tank stand, `2` free, at her flank and off her
  on the ground and between last-phase swaps, `0` off. The roles flip at each last-phase
  swap, and `sg.swap` is the free tank's steps through it, `missed` when she stayed on the holder a
  second past its taunt, `hurt` while the swap waits for a hurt free tank. `sg.breath` counts her breaths, the swap's clock. `sg.cover` is the external a
  healer owes a holder no swap relieves before a last-phase breath, at 5 Mystic Buffet stacks or more
  (3 for a warrior or druid with no button of its own ready), the one it owes a last-phase holder under 35%
  health, a carrier too, a retribution paladin's Hand of Sacrifice once no healer can press one, and the one it owes
  from 1.5 s before a ground Blistering Cold lands to 4 s after, on one after her first landing only while the holder
  is under 50% (builds up to 69106b947: at any health), and for 8 s from her first landing.
- **`sg.brake` is `1` while braked**, past 90% of the holder's threat until under 80%;
  `sg.drake.brake` the same against the drake's holder, for a tank holding no drake all fight and for
  anyone else while Rimefang is up (`sg.drake.air` `1`). `sg.drake.tank` is the drake a tank holds:
  `1` Rimefang, `2` Spinestalker.
- **`sg.beacon` is a beaconed bot's spot**: `1`-`6` the air phase's three pairs north of her landing
  spot (`1`-`2` nearest her, 10-man that pair only), `7` the last phase's one spot (builds up to
  533cbd94e: `7` and `8`, two spots in turn), `0` once it ends.
- **She is held on her landing spot, side to the balcony**: the holder east of her, the raid north of
  her on the balcony; once the air phase's tombs are let go the holder takes T and the free tank F, north
  of her near her head, round her landing spot. `sg.circle` is a warlock bot's Demonic Circle, `1` while
  one lies within 3 yd of the ranged stand, S or the last phase's S2, `0` otherwise.
  `sg.target` `flying` is her in the air within a ranged bot's 30 yd, `flank` the free tank kept off her
  on the ground and between last-phase swaps, `opener` a DPS bot kept off her while the ICC opener holds
  it, `tomb <tomb>` a ranged DPS bot on the open air tomb in its sight with the most spare per
  attacker, kept while it holds 75% of the best, `hide <tomb>` a bot on the open one it hides behind,
  `near <tomb>` a melee or tank bot on an open air tomb in its melee reach while its own is shut,
  `lead <tomb>` a ranged DPS bot on a closed air tomb once the 4th marker is
  up, casting only what lands 0.4 s after the 4th blast, `release <tomb>` an air tomb after that blast,
  spread by health per attacker, `melee <tomb>` a melee DPS bot on an air tomb 40 deg or more off her line to her tank and
  over 10 yd from it after she lands, `wear <tomb>` a last-phase melee DPS bot on the newest tomb while
  chilled or hiding behind it. `sg.aoe` is the spell id of a ground area spell a bot cast at a point
  among the air tombs. `sg.leap` is the spell id of a gripped hunter bot's Disengage or mage bot's
  Blink toward its Blistering Cold spot.
- **`sg.ahead` is a last-phase heal timed to land just after her next hit**: `cast <tank> by <her> size N left P`
  as it starts, then `through`, `broken` or `let go`. `sg.spike` is any healer's answer to a hit that would kill a
  tank within 2.5 s, `<tank> with <spell> in <ms> short <health>`. `sg.breathhit` is the most her Frost Breath can take
  off a tank in its cone, from its cast's start to its end, `none` otherwise.
- **`sg.boost` is the walk a bot may boost**, `cold`, `beacon` or `bomb` while it would arrive late,
  `none` otherwise. `sg.healer` is a healer's duty, `1` the tanks, `2` the raid. `sg.spare` counts the
  last phase's spare Aura Mastery deals, one at most. `sg.bombs` counts an air phase's Frost Bomb
  markers and `sg.tombhold` is `1` while its tombs are held, every one until the 4th bomb blasts.
  `sg.tombmodel` is the tomb model's ledger per held air tomb (the note's `g`), every 0.5 s and on
  each change: `open`, `closed`, `cut` or `danger`, then `hp`, `due` (landing before the horizon,
  0.4 s after the 4th blast), `book` (a duty bot's cancellable cast), `drain` per s and `spare` in
  permille of its max health, and `left` ms to the horizon; spare is hp less due, book, drain over
  left, the floor (10% on 25-man, 15% on 10-man) and a margin. Every roster and pet hit on an Ice
  Tomb is a `dmg` row from the air phase on. `sg.hide` is `bomb <tomb>` behind a tomb from a
  marker, ` wait` while a ranged bot casts where it stands until its walk there must start,
  `sg.pair` the tomb pair it was dealt, ` away` while it hides at another,
  `buffet <tomb>` from Mystic Buffet, `wait` the last-phase free tank just outside a beacon's
  splash, to step behind its tomb as it lands. `sg.tick` counts the last phase's Mystic Buffet
  casts, the clock those hides follow, read off her own aura's timer: behind the tomb 0.5 s before the next
  one it covers and out after it (builds up to 9cf70b507: at 3 stacks, until they ran out). `sg.tombcover` (builds up to
  1d5de4ee3) is `1` while a last-phase tomb is held 10 points over its floor for a bot or player hiding
  behind it from Mystic Buffet, 8 s per hide at most. `sg.tombbreak` is `1` on the newest last-phase
  tomb once it is let go for the next landing, `0` once it is gone. `sg.tombhands` is `1` on a ranged DPS bot
  asked to help the raid's cleave with that tomb, as many as its pace to 4 s before the next landing needs; the
  other ranged stay on her unless they hide, are chilled or can't see her.
  `sg.gripstop` is `1` on the ground from 6.5 s before her earliest Icy Grip until the Cold ends, when
  heroic carriers hold.
- **The other per-bot keys note `none` when their duty ends**: `sg.stand` (`T`, `M`, `F` the free
  tank's wait north of her near her head, `S` ranged DPS, `H` healers, `HT` the holder's healers in the
  last phase, `S2` there ranged DPS and the raid's healers beside the tomb and `M2` melee nearer it, `MT` melee in
  reach of her and of the newest tomb until 3 s before the next lands,
  `stage`; `wait` while its walk would cut through a beacon's splash or,
  heroic, a stage or HT walk through the Backlash of a bot holding Instability, or while it waits out its
  own Instability, `hold` while the holder stands still for her to chase it, `heal` while a healer
  stops its walk for a tank under 50% in its 38 yd, `tail` while its walk would cross her next Tail
  Smash, `dodge` while it steps out of that Tail Smash's reach, overriding a Blistering Cold walk once
  out of the Cold's), `sg.cold` (`tout` the
  holder's step out, `free out` the free tank's step out toward her head from over 4.5 yd off her, where
  Icy Grip left it, `circle` a gripped warlock bot's own Demonic Circle, teleported to,
  `step` a melee bot's run along its own line from her to 27 yd, `own` a ranged DPS bot's run to its stand,
  `heal` a healer's to its own, `holder side` a last-phase holder healer's to HT, `tomb` a last-phase run to
  28 yd in the newest tomb's shadow, `escape N` a tank's run to one of the three far escapes,
  `unchained N` a carrier's own place, `beacon` a last-phase beaconed bot's own spot), `sg.unchained`
  (`spot N`, N a heroic carrier's slot on the balcony, healers 1-3, DPS 4-6, slots 1 and 3 one place, in the last
  phase 1 a healer's place in reach of the holder, `far` the tomb's far shadow, 3 a third one in her sight,
  2 there instead of both while no floor lies in the far shadow, or
  `spot park` while it lets Instability run out where it stood, its fewest-hit choice,
  ` wait` while it holds Instability clear of everyone and its walk would pass near them, `stay N` once
  its Unchained Magic ran out, until the next cast), `sg.chilled`, `sg.splash`
  (a beacon dodge, `blocked` when no spot was clear), and the drakes' `sg.drake.stand` (` alt` on a
  ranged stand moved off a puddle) and `sg.drake.dodge`. A value leads with its rule, and this
  reader counts rules.
  `sg.target` and `sg.drake.target` lead with the resolver's rule, `none` counted as a rule; a tomb
  pick carries the tomb's guid counter, a drake pick the drake's name.
- **`sg.defensive` is the tank ladder's pick**, a cast name, `covered` while a running one covers the
  hit, `none` with none ready, `idle` outside a window: a last-phase
  breath, the tank low, or the holder from 1.5 s before a ground Blistering Cold lands to 4 s after
  (`sg.drake.defensive` on the drakes). `sg.humancall` and `sg.drake.humancall` are calls to a human
  tank.
- **Blistering Cold has no hazard circle**: her cast row times it and its `dmg` rows say whom it hit.
  Peak stacks come from `aura` rows: Instability 69766, Chilled to the Bone 70106, Mystic Buffet.
"""
from __future__ import annotations

import argparse
import bisect
import collections
import functools
import math
import pathlib
import re
import statistics
import sys
from concurrent.futures import ProcessPoolExecutor
from typing import NamedTuple

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import icecrown_citadel as icc  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.corpus import low_priority, readers  # noqa: E402
from raidobs.damage import RATE_MIN_MS, steps_of  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.geometry import frames  # noqa: E402
from raidobs.healing import (  # noqa: E402
    BEACON_OF_LIGHT, UnderWay, ahead_line, beacons, burst_deaths, prediction_row, quality_lines, quality_row,
    spike_line)
from raidobs.paths import LOG_ROOT, SRC_ROOT  # noqa: E402
from raidobs.probes import emitted_keys, holder_spans, latch_spans, resolve_guids, silent_keys  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, death_records, notes, roster_guids  # noqa: E402

ENCOUNTER = "sindragosa"
TITLE = "Sindragosa"
PHASE = "sg.phase"
DRAKE_PREFIX = "sg.drake."
GAUNTLET_PREFIX = "sg.gauntlet."
# IccInstanceState members that no code writes
UNUSED_KEYS = frozenset({"sg.group", "sg.tomb", "sg.freedfallback", "sg.flaredblue"})
BOSS = "boss"
DRAKES = "drakes"
OFF = ("none", "0")
EVER = (-(1 << 62), 1 << 62)

FROST_BREATH = (69649, 71056, 71057, 71058, 73061, 73062, 73063, 73064)
BLISTERING_COLD = (70123, 71047, 71048, 71049)
ICY_GRIP = 70117
ICY_GRIP_JUMP = 70122
UNCHAINED_MAGIC = 69762
INSTABILITY = 69766
BACKLASH = (69770, 71044, 71045, 71046)
CHILLED_TO_THE_BONE = 70106
MYSTIC_BUFFET = (70127, 72528, 72529, 72530)
ICY_BLAST = (71377, 71378)
ICY_BLAST_PUDDLE = (71380, 71381)
COLD_CAST_MS = 5000
COLD_LAND_SLACK_MS = 1000
# Instability runs 5 s past a carrier's last cast, and Backlash fires when it drops
INSTABILITY_MS = 5000
DROP_SLACK_MS = 50
REPICK_MS = 6000
SOURCE_NAMES = {"stage walk": "in the air, on a bot walking to the stage", "air": "in the air",
                "re-picked": "walking to a re-picked place", "node": "at its place",
                "park": "where Instability found it",
                "no node": "without a place", "unknown": "unmatched"}
IN_FLIGHT_MS = 500
MERGE_GAP_MS = 500
LIST_LIMIT = 8
TANK_ROLES = {"1": "holder", "2": "free", "0": "off"}
DRAKE_NAMES = {"1": "Rimefang", "2": "Spinestalker", "0": "off"}
LAST_SPOT = "7"
SPLASH_DODGE = "dodge"
DEFENSIVE_OFF = "idle"
DEFENSIVE_NONE = "none"
DEFENSIVE_COVERED = "covered"
# a button counts for a window from this long before it opens until this long after it closes
WINDOW_LEAD_MS = 1500
WINDOW_TAIL_MS = 1500
# cast names, any rank
TANK_BUTTONS = frozenset({"Last Stand", "Shield Wall", "Divine Protection", "Barkskin", "Frenzied Regeneration",
                          "Survival Instincts", "Anti-Magic Shell", "Vampiric Blood", "Icebound Fortitude"})

PASS = "PASS"
FAIL = "FAIL"
NONE = "n/a"
SINDRAGOSA_ENTRY = 36853
ICE_TOMB_ENTRY = 36980
ICE_TOMB = 70157
ICE_GUARD = 69700
GUARD_SLACK_MS = 500
FROST_BEACON = 70126
ASPHYXIATION = 71665
AURA_MASTERY = 31821
DIVINE_SACRIFICE = 64205
DIVINE_HYMN = 64843
COVER_NAMES = {AURA_MASTERY: "AM", DIVINE_SACRIFICE: "DS", DIVINE_HYMN: "Hymn"}
COVER_COOLDOWN_MS = {AURA_MASTERY: 120000, DIVINE_SACRIFICE: 120000, DIVINE_HYMN: 480000}
CLASS_PALADIN = 2
CLASS_PRIEST = 5
COVER_CLASS = {AURA_MASTERY: CLASS_PALADIN, DIVINE_SACRIFICE: CLASS_PALADIN, DIVINE_HYMN: CLASS_PRIEST}
COVER_ROLES = {AURA_MASTERY: ("heal",), DIVINE_SACRIFICE: ("heal", "tank"), DIVINE_HYMN: ("heal",)}
PALADIN_COVERS = (AURA_MASTERY, DIVINE_SACRIFICE)
HYMN_COVERS = (DIVINE_HYMN,)
RAID_COVERS = {"1": AURA_MASTERY, "2": DIVINE_SACRIFICE, "4": DIVINE_HYMN}
COVER_LEAD_MS = 3000
COVER_LATE_MS = 500
LUSTS = (2825, 32182)
LUST_WITHIN_MS = 15000
PAIN_SUPPRESSION = 33206
GUARDIAN_SPIRIT = 47788
HAND_OF_SACRIFICE = 6940
EXTERNALS = (PAIN_SUPPRESSION, GUARDIAN_SPIRIT, HAND_OF_SACRIFICE)
EXTERNAL_CLASS = {CLASS_PRIEST: (PAIN_SUPPRESSION, GUARDIAN_SPIRIT), CLASS_PALADIN: (HAND_OF_SACRIFICE,)}
EXTERNAL_COOLDOWN_MS = {PAIN_SUPPRESSION: 180000, GUARDIAN_SPIRIT: 180000, HAND_OF_SACRIFICE: 120000}
EXTERNAL_SPEC = {PAIN_SUPPRESSION: 0, GUARDIAN_SPIRIT: 1}
EXTERNAL_NAMES = {PAIN_SUPPRESSION: "Pain Suppression", GUARDIAN_SPIRIT: "Guardian Spirit",
                  HAND_OF_SACRIFICE: "Hand of Sacrifice"}
HOLDER_REACH = 41.5
HOLDER_FIRST_PCT = 60.0
ABLE_BEFORE_MS = 4000
CHARGED_STACKS = 4
HEAL_PLACES = (["spot", "1"], ["spot", "2"], ["spot", "3"], ["spot", "far"])
BACKLASH_YD = 20.0
START_BURST_MS = 5500
COVER_LOW_PCT = 35.0
COVER_REARM_PCT = 15.0
LOW_COVER_MS = 2000
LOW_HEALED_MS = 750
SPEC_RETRIBUTION = 2
SACRIFICE_REACH = 31.5
SACRIFICE_MIN_PCT = 50.0
SACRIFICE_CARRIER_MIN_PCT = 80.0
LANDING_SWING_MS = (-1500, 6000)
HIDE_UNDONE_YD = 1.2
HIDE_STALE_YD = 0.5
STALE_HIDES = 0.01
BURST_SOURCE = SRC_ROOT / "Ai" / "Base" / "Strategy" / "BurstWindowStrategy.cpp"
NOT_BURSTS = frozenset({"bloodlust", "heroism", "shadowfiend"})
RAID_25 = (1, 3)
HEROIC = (2, 3)
OPENING_TANK_MS = 3000
FLY_IN_SPELLS = frozenset({"Renew", "Rejuvenation", "Riptide", "Lifebloom", "Power Word: Shield", "Sacred Shield"})
FLY_IN_TICK_MS = 3500
COLD_LEAD_MS = 1500
COLD_AFTER_MS = 4000
FIRST_LANDING_MS = 8000
LATER_COLD_PCT = 50.0
LATER_COLD_AFTER_MS = 3000
OPENING_MS = 60000
TRICKS_BRAKE_MS = 9000
HOLDER_FALL_MS = 3000
TRICKS_THREAT = 57934
FROST_RESISTANCE_AURA = "Frost Resistance Aura"
BOMB_MARKERS = 4
SNAP_SLACK_MS = 500
MELEE_NEAR = 25.0
FRONT_SHARE = 0.10
FLANK_SETTLE_MS = 10000
FLANK_GRIP_MS = 16000
COLD_REACH = 25.0
COLD_STEP_MAX = 30.0
COLD_DRIFT = 8.0
COLD_SETTLE_MS = 3000
ASPHYXIATION_TICKS = 3
CHILLED_GROUND_PEAK = 8
CHILLED_RESET_PEAK = 2
CHILLED_LAST_PEAK = 5
TOMB_SAME_MS = 1000
TOMB_GONE_MS = 1500
TOMB_FLOOR_PCT = 40
OLD_TOMB_LEAD_MS = 3000
PACE_TICK_PCT = (8.0, 5.0)
CAUSE_MS = 1500
CAUSE_AFTER_MS = 50
SIXTH = 6
# the tank healers' last-phase carrier place: its sg.unchained note, and how far off her a carrier standing on it is
TANK_PLACE = "spot 1"
TANK_PLACE_OFF = 36.0
PLACE_LEAD_MS = 1500
PLACE_AFTER_MS = 8000
PLACE_HURT_PCT = 70.0
DIVINE_FAVOR = "Divine Favor"
MANA_TIDE = "Mana Tide Totem"
HAND_AFTER_MS = 1500
HAND_LASTS_MS = 12000
HAND_FALL_MS = 13000
DROP_AFTER_MS = 5000
JUDGEMENT_OF_LIGHT = 20271
LIGHT_LASTS_MS = 20000
STRIDE_GAP_MS = 800
SPIRIT_SAVE_PCT = 45.0
HIDE_SAMPLE_MS = 500
HIDE_CAST_MS = 1000
HIDE_BUSY_SHARE = 0.85
TANK_CLASS_NAMES = {1: "warrior", 2: "paladin", 6: "death knight", 11: "druid"}
AIR_FLOOR_PCT = {True: 10, False: 15}
PRISONER_MATCH = 3.0
TOMB_SLACK_PCT = 10
FREE_ROLE_GRACE_MS = 1000
STAND_STEP_MS = 500
PRISONER_REACH = 2.0
PRISONER_NEAR_MS = 1000
TICK_MS = 1000
BUFFET_HIT_MS = 400
TICK_HIDDEN = {"ranged": 0.70, "heal": 0.60, "tank": 0.70}
BUFFET_PEAK = 4
SWAP_STACKS = 5
BUTTON_STACKS = 3
EXTERNAL_STACKS = 5
SOFT_TANKS = (1, 11)
BREATH_HIT_MS = 1000
BUTTON_LEAD_MS = 8000
BEACON_NOTE_MS = 1500
LAND = (4419.19, 2484.57)
GROUNDS = {"ranged": (LAND[0] + 30.0, LAND[1]), "heal": (LAND[0] + 29.0, LAND[1] - 6.0)}
GROUND_BAND = (28.0, 36.0)
GROUND_NEAR = 3.0
GROUND_AFTER_MS = 9000
GROUND_WALK_YD = 3.0
HOLDER_COLD_MS = 6000
LEAP_WRONG_DEG = 60.0
LEAP_FLIES_MS = 1300
LEAP_MIN_YD = 4.0
COLD_WALK = "icc sindragosa blistering cold"
NEXT_CARRY_MS = 6000
CARRY_WALK_YD = 5.0
SHADOW_HALF = 2.5
SIGHT_HALF = 2.0
HIDE_WALK_MAX = 15.0
MOVING_SHARE = 0.30
MOVING_YD = 0.5
SIGHT_SHARE = 0.10
FROZEN_MS = 1000
HOLD_SLACK = 3.0
HOLD_PULL_SLACK = 10.0
HOLD_FACING_DEG = 270.0
HOLDER_BEARING_DEG = 270.0
HOLD_FACING_SLACK_DEG = 45.0
HOLD_FROM_MS = 5000
HOLD_UNTIL_MS = 15000
PAIR_NEAR = 5.0
PAIRS_APART = 10.0
CLASS_WARLOCK = 9
CIRCLE_TELEPORT = 48020
GRIP_LEAD_MS = 3000
UNCHAINED_HOLD_STACKS = 3
HEAL_DUTIES = {"1": "tanks", "2": "raid"}
NITRO_BOOSTS = 54861
NITRO_LATE_MS = 500
SPARE_CAST_MS = 3000
MELEE_SETTLE_MS = 2000
MELEE_TAKE_MS = 5000
MELEE_TOMB_OFF_DEG = 40.0
MELEE_TOMB_TANK_KEEP = 10.0
BREAK_WITHIN_MS = 4000
CARRIER_HEALER_SLOTS = frozenset({"1", "2", "3", "far"})
CARRIER_DPS_SLOTS = frozenset({"4", "5", "6"})
DISENGAGE = 781
BLINK = 1953
LEAP_COOLDOWN_MS = {DISENGAGE: 25000, BLINK: 15000}
TOMB_AOE_NAMES = frozenset({"Blizzard", "Rain of Fire", "Hurricane", "Volley", "Flamestrike", "Death and Decay"})
SWAP_AFTER_BREATH_MS = 10000
SWAP_TURN_MS = 1000
SWAP_TURN_READ_MS = 600
SWAP_TURN_DEG = 4.0
BREATH_CAST_MS = 1500
SWAP_HURT_PCT = 75.0
SWAP_LOST_MS = 15000
SWAP_STEPS = ("walk", "taunt", "missed")
FREE_CONE_DEG = 30.0
TANK_HEAL_PCT = 50.0
TANK_HEAL_REACH = 38.0
TANK_HEAL_STOP_MS = 1000
WALK_LOOKBACK_MS = 500
WALK_MIN_YD = 1.0
STAND_WALKS = frozenset({"S", "H", "HT", "M", "S2", "M2", "MT", "stage"})
WALK_PREFIX = "icc sindragosa "
GATE_LONG_MS = 1000
CLASS_ROGUE = 4
CLASS_MAGE = 8
TAIL_SMASH = 71077
CLEAVE = 19983
TAIL_BEHIND = 20.0
HIT_KINDS = {TAIL_SMASH: "tail", CLEAVE: "cleave", **{spell: "breath" for spell in FROST_BREATH}}
HIT_LOOKBACK_MS = 300
HIT_BEFORE_MS = 3000
HIT_NOTES = ("sg.stand", "sg.cold", "sg.unchained", "sg.hide")
TAIL_CAST_MS = 1000
TAIL_TURN_MS = 2000
TAIL_HIT_MS = 2000
TAIL_CHANGE_MS = 4000
HOLDER_NEAR = 5.0
FLOOR_Z = 150.0
FROST_BOMB = (69845, 71053, 71054, 71055)
BOMB_LANDS_MS = 5500
TOMB_WORN_PCT = 2.5
HIDE_END_MS = 100
AIR_PAIR_YD = 6.0
AIR_SLOW_PCT = 20.0
AIR_STEP_YD_S = 1.0
AIR_STEP_MS = 1500
BACK_OFF = frozenset({"flee", "disengage", "blink back"})
BACK_OFF_LEAD_MS = 200
TOMB_MODEL = "sg.tombmodel"
NOTE_EVERY_MS = 500
MODEL_LOOKS_MS = (10000, 5000, 2000)
MODEL_ERROR_MS = 2000
MODEL_NOTE_AGE_MS = 1000
MODEL_SHUT = ("closed", "cut", "danger")
MODEL_TOP = 3
BOMB_DEATH_MS = 200
MARKER_LEAD_MS = 500
TOMB_BLAST_MS = 50
DIVINE_SHIELD = 642
ICE_BLOCK = 45438
CLOAK_OF_SHADOWS = 31224
FREE_CAST_PCT = 5.0
UNCHAINED_LAST_STACKS = 2
UNCHAINED_HEALER_STACKS = 4
PURGE_WITHIN_MS = 8000
PURGE_COOLDOWN_MS = 300000
FREE_CAST_MIN_MS = 3000
LAST_GRIP_FROM_MS = 36000
LAST_GRIP_AGAIN_MS = 60000
LAST_GRIP_LEAD_MS = 5500
LAST_GRIP_SPREAD_MS = 19000
GRIP_BEFORE_COLD_MS = 1000
LAST_TOMB_DEG = 338.0
LAST_TOMB_OFF = 19.0
LAST_TOMB_NEAR = 3.0
CHILLED_GROUND_STOP = 6
CHILLED_RESET_STOP = 1
CHILLED_LAST_STOP = 4
CHILLED_RESET_HP = 38.0
CLOAK_WITHIN_MS = 2000
CLOAK_COOLDOWN_MS = 90000
FREE_WAIT = "wait"
SWAP_GAP_MS = 1000
SWAP_HOLD_MS = 31000
SWAP_IN_STACKS = 2
ARRIVE_NEAR = 5.0
PRISONER_LANDED_MS = 3000
CLASS_HUNTER = 3
CLASS_DEATH_KNIGHT = 6
CLASS_DRUID = 11
TOMB_AOE_CLASSES = {"ranged": (CLASS_MAGE, CLASS_WARLOCK, CLASS_HUNTER, CLASS_DRUID), "melee": (CLASS_DEATH_KNIGHT,)}
PLAY_STEP_MS = 250
PLAY_MOVED_YD = 0.6
PLAY_KEYS = ("beacon", "cold", "splash", "hide", "unchained", "chilled", "target", "stand")
TOMB_TARGETS = frozenset({"break", "tomb", "wear", "melee", "release"})
DEEP_STACKS = 3
SPLASH_YD = 10.5
STAND_WALK = WALK_PREFIX + "stand"
LONG_WALK_YD = 10.0
FROST_FALLS = frozenset({"Frost Aura", "Chilled to the Bone"})
AHEAD = "sg.ahead"
SPIKE = "sg.spike"
BREATH_READ = "sg.breathhit"
BREATH_READ_MS = 2500
BREATH_OVER = 1.02
AHEAD_MARKS = {
    "25H": {"bursts": "was 12 of 30 pulls, 16 deaths; aim 5, back out over 8", "last": "was 30%, 23%; aim 60% of both",
            "ground": "was 37%, 29%", "mana": "was 78% and 53%, then 62% and 23%; back out under 50% and 10% at the end",
            "lost": "was 1.63; back out over 2.2"},
    "25N": {"bursts": "was 0 of 30 pulls", "last": "was 34%, 35%; aim 60% of both", "ground": "was 39%, 35%",
            "mana": "was 85% and 71%, then 61% and 44%; back out under 45% and 20% at the end",
            "lost": "was 0.33; back out over 0.6"},
}
CLEAVE_HER_YD = 21.6
CLEAVE_TOMB_YD = 8.8
CLEAVE_SLACK_YD = 0.5
CLEAVE_MARKS = {
    "25H": {"melee": "was 55%, 7%, 9%, 35%; aim 28% or less on neither; back out over 35%, or under 50% on her",
            "ranged": "was 33%, 14%, 25%; aim 39% on her; back out under 33%",
            "dealt": "was 78.2k, 11.8k, 66.7k, 15.8k; aim 155k on her together; back out under 145k",
            "tombs": "was 16.2 s, 6.5 s, 3.9 s, 28 of 130; back out over a third under 3 s",
            "frozen": "was 7 in 3 of 30; aim 5 or fewer; back out over 7"},
    "25N": {"melee": "was 56%, 7%, 12%, 33%; aim 26% or less on neither; back out over 33%, or under 50% on her",
            "ranged": "was 41%, 17%, 23%; aim 47% on her; back out under 41%",
            "dealt": "was 55.6k, 10.3k, 53.5k, 17.5k; aim 116k on her together; back out under 109k",
            "tombs": "was 16.2 s, 7.1 s, 4.1 s, 14 of 164; back out over a fifth under 3 s",
            "frozen": "was 0 in 30; back out over 3"},
}
BEACON_HEALS = frozenset({"Holy Light", "Flash of Light", "Holy Shock"})
BEACON_COPIES = frozenset({53652, 53653, 53654})
INFUSION_HOT = 66922
COPY_MS = 60
LIGHT_YD = 60.0
LIGHT_EARLY_MS = 50000
LIGHT_MARKS = {
    "25H": {"ground": "was 65%; aim 90%; back out under 70%", "last": "was 48%; aim 75%; back out under 55%",
            "waits": "was 21 of 46, 2.2 s; aim 3 s or less",
            "casts": "was 7.0 and 0; back out over 10, or over 1 a pull",
            "heals": "was 77%; aim 88%; back out under 75%", "mana": "was 72%, 39%; back out under 55% or 20%"},
    "25N": {"ground": "was 58%; aim 95%; back out under 75%", "last": "was 56%; aim 88%; back out under 65%",
            "waits": "was 35 of 58, 5.5 s; aim 3 s or less",
            "casts": "was 9.1 and 0; back out over 14, or over 1 a pull",
            "heals": "was 72%; aim 88%; back out under 70%", "mana": "was 76%, 47%; back out under 60% or 30%"},
}
REPORT_PULL = re.compile(r"\((\w)\) \|.*?(631_\d+_sindragosa_\d+\.ndjson)")


def mine(trace: Trace) -> bool:
    return encounter_of(trace) == ENCOUNTER


def refuse(trace: Trace, title: str) -> bool:
    print(title)
    if mine(trace):
        return False
    print(f"  not a {TITLE} pull")
    return True


def pull_kinds(trace: Trace) -> set[str]:
    """`boss` when the trace carries sg.phase, `drakes` when it carries any sg.drake.* key."""
    emitted = emitted_keys(trace)
    kinds = set()
    if PHASE in emitted:
        kinds.add(BOSS)
    if any(key.startswith(DRAKE_PREFIX) for key in emitted):
        kinds.add(DRAKES)
    return kinds


def key_kinds(key: str) -> frozenset[str]:
    """The pulls a declared key belongs to: a raid-wide key to both, the gauntlet's and the unused ones
    to neither."""
    if not key.startswith("sg."):
        return frozenset({BOSS, DRAKES})
    if key.startswith(GAUNTLET_PREFIX) or key in UNUSED_KEYS:
        return frozenset()
    return frozenset({DRAKES if key.startswith(DRAKE_PREFIX) else BOSS})


def missing_probes(trace: Trace) -> list[str]:
    kinds = pull_kinds(trace)
    return [key for key, _, _ in silent_keys(emitted_keys(trace), ENCOUNTER) if key_kinds(key) & kinds]


def show_banner(trace: Trace) -> None:
    icc.show_banner(trace)
    if not icc.is_icc(trace):
        return
    if not mine(trace):
        print(f"  not a {TITLE} pull, every section below reads empty")
        return
    kinds = pull_kinds(trace)
    if not kinds:
        print(f"neither {PHASE} nor any {DRAKE_PREFIX}* key written, so no probe is called absent")
        return
    gone = missing_probes(trace)
    found = f"probes absent from this trace: {', '.join(gone)}" if gone else "all its sg.* probes present"
    print(f"{' and '.join(sorted(kinds))} pull, {found}")


def off(value: str) -> bool:
    return value in OFF


def spans_of(trace: Trace, key: str) -> dict[int, list[tuple[str, int, int]]]:
    return holder_spans(trace, key, icc.pull_end(trace))


def rule_counts(trace: Trace, key: str, skip=OFF) -> dict[int, collections.Counter]:
    """Per guid: how many spans each rule of `key`, a value's first word, started."""
    return {guid: collections.Counter(value.split(" ", 1)[0] for value, _, _ in spans if value not in skip)
            for guid, spans in spans_of(trace, key).items()}


def counted(counts: collections.Counter) -> str:
    return ", ".join(f"{key} {counts[key]}" for key in sorted(counts)) or "-"


def joined(values: list[str], sep: str) -> str:
    """`values` joined, cut after LIST_LIMIT with a count of the rest."""
    rest = len(values) - LIST_LIMIT
    return (sep.join(values[:LIST_LIMIT]) or "-") + (f" ... {rest} more" if rest > 0 else "")


def held_values(spans: list[tuple[str, int, int]]) -> tuple[list[str], int]:
    """The distinct values held in order, `none` and `0` left out, and how often one went straight to
    another."""
    held: list[str] = []
    moves = 0
    last = None
    for value, _, _ in spans:
        if off(value):
            last = None
            continue
        if value not in held:
            held.append(value)
        moves += last is not None and last != value
        last = value
    return held, moves


def braked(spans: list[tuple[str, int, int]]) -> tuple[int, int]:
    """How often a bot was braked, and for how long in all."""
    runs = [stop - start for value, start, stop in spans if value == "1"]
    return len(runs), sum(runs)


def notes_inside(trace: Trace, key: str, start: int, stop: int) -> dict[int, list[str]]:
    """Per guid: the values it noted under `key` inside the window, repeats folded, `none` and `0`
    left out."""
    out: dict[int, list[str]] = {}
    for rec in notes(trace, key):
        value = str(rec.get("txt", ""))
        if not start <= rec["t"] <= stop or off(value):
            continue
        held = out.setdefault(rec["g"], [])
        if not held or held[-1] != value:
            held.append(value)
    return out


def aura_windows(trace: Trace, spells) -> list[tuple[int, int, int]]:
    """`(player, start, stop)` per stretch the player held any of `spells`, stretches less than half a
    second apart merged, the last one running to the pull's end; a removal with no row opening it was
    held from before the session opened, so its stretch runs from the trace's first row."""
    end = icc.pull_end(trace)
    session = next((rec["t"] for rec in trace.records if "t" in rec), 0)
    held: dict[int, list[list[int]]] = {}
    open_at: dict[tuple[int, int], int] = {}
    seen: set[tuple[int, int]] = set()
    for rec in trace.of("aura"):
        if rec.get("sp") not in spells:
            continue
        key = (rec["d"], rec["sp"])
        first = key not in seen
        seen.add(key)
        if not rec.get("r"):
            open_at.setdefault(key, rec["t"])
        elif key in open_at:
            held.setdefault(rec["d"], []).append([open_at.pop(key), rec["t"]])
        elif first:
            held.setdefault(rec["d"], []).append([session, rec["t"]])
    for (player, _), start in open_at.items():
        held.setdefault(player, []).append([start, end])

    windows = []
    for player, spans in held.items():
        merged: list[list[int]] = []
        for start, stop in sorted(spans):
            if merged and start - merged[-1][1] <= MERGE_GAP_MS:
                merged[-1][1] = max(merged[-1][1], stop)
            else:
                merged.append([start, stop])
        windows += [(player, start, stop) for start, stop in merged]
    return sorted(windows, key=lambda window: (window[1], window[0]))


def peak_stacks(trace: Trace, spells, start: int, stop: int) -> dict[int, int]:
    """Per player: the most stacks of `spells` an `aura` row gave it inside the window."""
    peaks: dict[int, int] = {}
    for rec in trace.of("aura"):
        if rec.get("sp") in spells and not rec.get("r") and start <= rec["t"] <= stop:
            peaks[rec["d"]] = max(peaks.get(rec["d"], 0), rec.get("st") or 1)
    return peaks


def hits(trace: Trace, spells, start: int = EVER[0], stop: int = EVER[1]) -> collections.Counter:
    """Per roster player: the `dmg` rows of `spells` it took inside the window."""
    roster = roster_guids(trace)
    return collections.Counter(rec["d"] for rec in trace.of("dmg")
                               if rec.get("sp") in spells and rec.get("d") in roster and start <= rec["t"] <= stop)


def casts_of(trace: Trace, spells) -> list[dict]:
    return [rec for rec in trace.of("cast") if rec.get("sp") in spells]


def casts_named(trace: Trace, names: frozenset) -> list[tuple[int, int, str]]:
    """`(t, guid, spell name)` for every roster cast of one of `names`, once per ms."""
    roster = roster_guids(trace)
    named = ((rec["t"], rec.get("s"), trace.spells.get(rec.get("sp"), "")) for rec in trace.of("cast")
             if rec.get("s") in roster)
    return sorted({cast for cast in named if cast[2] in names})


def tank_windows(trace: Trace, key: str) -> list[tuple[int, int, int, list[str]]]:
    """`(start, stop, tank, values)` per run of non-idle `key` values of one tank."""
    end = icc.pull_end(trace)
    out = []
    for guid, spans in holder_spans(trace, key, end).items():
        run: list[tuple[str, int, int]] = []
        for span in spans + [(DEFENSIVE_OFF, end, end)]:
            if span[0] != DEFENSIVE_OFF:
                run.append(span)
            elif run:
                out.append((run[0][1], run[-1][2], guid, [value for value, _, _ in run]))
                run = []
    return sorted(out)


def show_buttons(trace: Trace, key: str, call_key: str) -> None:
    windows = tank_windows(trace, key)
    if windows:
        print(f"  {key}, each window: the tank, how long, what it offered and cast")
    else:
        print(f"  {key} never offered a button")
    casts = casts_named(trace, TANK_BUTTONS)
    for start, stop, tank, values in windows:
        low, high = start - WINDOW_LEAD_MS, stop + WINDOW_TAIL_MS
        spent = [cast for cast in casts if cast[1] == tank and low <= cast[0] <= high]
        offered = ", ".join(dict.fromkeys(values))
        cast = ", ".join(f"{name} {(when - start) / 1000:+.1f}s" for when, _, name in spent) or "none"
        print(f"    {clock(start)}  {trace.name(tank):<10} {clock(stop - start):>9}  offered {offered}; cast {cast}")
    calls = notes(trace, call_key)
    if calls:
        print("  calls to a human tank  " + ", ".join(f"{resolve_guids(trace, str(rec['txt']))} {clock(rec['t'])}"
                                                    for rec in calls))


def show_brakes(trace: Trace, key: str) -> None:
    rows = spans_of(trace, key)
    if not rows:
        print(f"  {key} never written")
        return
    print(f"  {key} per bot: times braked, time held")
    for guid in sorted(rows, key=trace.name):
        times, held = braked(rows[guid])
        print(f"    {trace.name(guid)}  {times}, {clock(held)}")


def stand_lines(trace: Trace, key: str) -> list[str]:
    rows = spans_of(trace, key)
    lines = []
    for guid in sorted(rows, key=trace.name):
        stands, moves = held_values(rows[guid])
        lines.append(f"    {trace.name(guid)}  {joined(stands, '/')} (moved {moves})")
    return lines


def rule_lines(trace: Trace, key: str, skip=OFF) -> list[str]:
    rows = rule_counts(trace, key, skip)
    return [f"    {trace.name(guid)}  {counted(rows[guid])}" for guid in sorted(rows, key=trace.name)]


def show_phases(trace: Trace) -> None:
    if refuse(trace, "PHASES"):
        return
    steps = icc.phase_steps(trace)
    if not steps:
        print(f"  {PHASE} never written")
        return
    print(f"  {PHASE}, each step from the first bot to note it\n")
    print(f"    {'from':>9}  {'held':>9}  phase")
    for value, start, stop in steps:
        print(f"    {clock(start):>9}  {clock(stop - start):>9}  {value}")


def breaths(trace: Trace) -> int:
    """How often sg.breath went up: once per breath her script cast."""
    count = 0
    last = 0
    for value, _, _ in latch_spans(trace, "sg.breath"):
        now = int(value) if value.isdigit() else 0
        count += now > last
        last = now
    return count


class TurnedBreath(NamedTuple):
    at: int
    off: float
    taker: int
    hit: int
    died: int


def turned_breaths(trace: Trace) -> list[TurnedBreath]:
    """The last-phase breaths cast within SWAP_TURN_MS of a swap with her facing SWAP_TURN_DEG or more off the
    holder's place: how far `off`, who took her, and the players but the tanks it `hit` and who `died` of it."""
    start, boss = last_start(trace), boss_guid(trace)
    if start is None or boss is None:
        return []
    taunts = [(swap.at, swap.into) for swap in last_swaps(trace)]
    pos = Positions(trace, {boss})
    struck = [(rec["t"], rec["d"]) for rec in trace.of("dmg")
              if rec.get("sp") in FROST_BREATH and trace.roles.get(rec.get("d")) not in (None, "tank")]
    fell = [(rec["t"], rec["g"]) for rec in trace.of("death")]
    out = []
    for rec in casts_of(trace, FROST_BREATH):
        at = rec["t"]
        taker = next((guid for when, guid in taunts if at - SWAP_TURN_MS <= when <= at + SNAP_SLACK_MS), None)
        cell = pos.at(boss, at + SWAP_TURN_READ_MS)
        if at < start or taker is None or cell is None:
            continue
        off = bearing_off(math.degrees(cell[3]), HOLDER_BEARING_DEG)
        if off < SWAP_TURN_DEG:
            continue
        hits_on = [(when, guid) for when, guid in struck if at <= when <= at + BREATH_CAST_MS + BREATH_HIT_MS]
        died = {guid for when, guid in hits_on for low, dead in fell if dead == guid and 0 <= low - when <= SNAP_SLACK_MS}
        out.append(TurnedBreath(at, off, taker, len({guid for _, guid in hits_on}), len(died)))
    return out


def show_tanks(trace: Trace) -> None:
    if refuse(trace, "TANKS"):
        return
    roles = spans_of(trace, "sg.tank")
    if roles:
        print("  sg.tank per tank: its role, from when")
        for guid in sorted(roles, key=trace.name):
            held = ", ".join(f"{TANK_ROLES.get(value, value)} {clock(start)}" for value, start, _ in roles[guid])
            print(f"    {trace.name(guid)}  {held}")
    else:
        print("  sg.tank never written")
    cast = len(casts_of(trace, FROST_BREATH))
    print(f"  sg.breath counted {breaths(trace)} breath(s), her Frost Breath casts {cast}")
    swaps = spans_of(trace, "sg.swap")
    if swaps:
        print("  sg.swap per bot: each step, from when")
        for guid in sorted(swaps, key=trace.name):
            steps = [f"{resolve_guids(trace, value)} {clock(start)}"
                     for value, start, _ in swaps[guid] if not off(value)]
            print(f"    {trace.name(guid)}  {joined(steps, ' -> ')}")
    else:
        print("  sg.swap never written")
    covers = {guid: [f"{value} {clock(start)}" for value, start, _ in spans if not off(value)]
              for guid, spans in spans_of(trace, "sg.cover").items()}
    covers = {guid: steps for guid, steps in covers.items() if steps}
    if covers:
        print("  sg.cover per healer: each external it owed the holder, from when")
        for guid in sorted(covers, key=trace.name):
            print(f"    {trace.name(guid)}  {joined(covers[guid], ', ')}")
    else:
        print("  sg.cover never owed an external")
    for turned in turned_breaths(trace):
        print(f"  breath {clock(turned.at)} turned {turned.off:.0f} deg by {trace.name(turned.taker)}'s swap taunt: "
              f"{turned.hit} player(s) hit, {turned.died} died")
    show_brakes(trace, "sg.brake")
    show_buttons(trace, "sg.defensive", "sg.humancall")
    kind = classes(trace)
    hard = hard_breaths(trace)
    if hard:
        print(f"  last-phase breaths on a tank at {BUTTON_STACKS}+ Buffet stacks: what it had")
    for row in hard:
        had = [name for name, on in (("own button", row.own), ("external", row.external)) if on]
        why = " (no button ready)" if row.bare else ""
        print(f"    {clock(row.at)}  {icc.who(trace, row.tank)} ({TANK_CLASS_NAMES.get(kind.get(row.tank), '?')}), "
              f"{row.stacks} stacks: {joined(had, ' and ') if had else 'nothing' + why}{', died' if row.died else ''}")


def gated_walks(trace: Trace) -> dict[tuple[str, str], list[int]]:
    out: dict[tuple[str, str], list[int]] = {}
    last: dict[int, str] = {}
    first: dict[int, dict[str, tuple[int, str]]] = {}
    for rec in sorted(trace.of("move"), key=lambda rec: rec["t"]):
        guid, by = rec.get("g"), rec.get("by", "")
        prior = last.get(guid, "")
        if not rec.get("ok"):
            if (rec.get("r") == "wait" and by.startswith(WALK_PREFIX) and prior.startswith(WALK_PREFIX)
                    and prior != by):
                out.setdefault((by, prior), [0, 0, 0])[0] += 1
                first.setdefault(guid, {}).setdefault(by, (rec["t"], prior))
            continue
        for held, (start, held_by) in first.pop(guid, {}).items():
            row = out[(held, held_by)]
            row[1] += rec["t"] - start
            row[2] += rec["t"] - start >= GATE_LONG_MS
        last[guid] = by
    return out


def show_stands(trace: Trace) -> None:
    if refuse(trace, "STANDS"):
        return
    lines = stand_lines(trace, "sg.stand")
    if not lines:
        print("  sg.stand never written")
        return
    print("  per bot: the stands sg.stand held in order (moves between two)\n")
    print("\n".join(lines))
    gated = gated_walks(trace)
    if gated:
        print("\n  walks the move gate held behind another of her walks' move: refusals, held, held 1 s or more")
        for (by, prior), (count, held, long) in sorted(gated.items(), key=lambda item: -item[1][1]):
            print(f"    {by[len(WALK_PREFIX):]} after {prior[len(WALK_PREFIX):]}  {count}, {clock(held)}, {long}")


def cold_rows(trace: Trace) -> list[dict]:
    """Per Blistering Cold cast: `start`, `land`, the `runs` sg.cold noted until it lands, and `hit`, the
    roster players its `dmg` rows name."""
    rows = []
    for rec in casts_of(trace, BLISTERING_COLD):
        start = rec["t"]
        land = start + (rec.get("ct") or COLD_CAST_MS)
        rows.append({"start": start, "land": land, "runs": notes_inside(trace, "sg.cold", start, land),
                     "hit": hits(trace, BLISTERING_COLD, start, land + COLD_LAND_SLACK_MS)})
    return rows


def show_cold(trace: Trace) -> None:
    if refuse(trace, "COLD"):
        return
    rows = cold_rows(trace)
    if not rows:
        print("  no Blistering Cold cast")
        return
    print(f"  {len(rows)} Blistering Cold cast(s): the runs sg.cold noted, the players it hit\n")
    for row in rows:
        runs = ", ".join(f"{trace.name(guid)} {' -> '.join(values)}"
                         for guid, values in sorted(row["runs"].items(), key=lambda item: trace.name(item[0])))
        print(f"    {clock(row['start']):>9}  {runs or 'nobody ran'}  hit {icc.ranked(trace, row['hit']) or 'nobody'}")


def unchained_rows(trace: Trace) -> list[dict]:
    """Per Unchained Magic window: `carrier`, `start`, `stop`, the `rules` sg.unchained noted until its
    Instability ran out, and the `peak` Instability stacks."""
    rows = []
    for carrier, start, stop in aura_windows(trace, (UNCHAINED_MAGIC,)):
        tail = stop + INSTABILITY_MS
        rows.append({"carrier": carrier, "start": start, "stop": stop,
                     "rules": notes_inside(trace, "sg.unchained", start, tail).get(carrier, []),
                     "peak": peak_stacks(trace, (INSTABILITY,), start, tail).get(carrier, 0)})
    return rows


def splash_hits(trace: Trace, rows: list[dict]) -> list[dict]:
    """Backlash hits on players outside every window of their own, so another carrier's splash."""
    carrying: dict[int, list[tuple[int, int]]] = {}
    for row in rows:
        carrying.setdefault(row["carrier"], []).append((row["start"], row["stop"] + INSTABILITY_MS))
    roster = roster_guids(trace)
    return [rec for rec in trace.of("dmg")
            if rec.get("sp") in BACKLASH and rec.get("d") in roster
            and not any(low <= rec["t"] <= high for low, high in carrying.get(rec["d"], []))]


def backlash_splash(trace: Trace, rows: list[dict]) -> collections.Counter:
    return collections.Counter(rec["d"] for rec in splash_hits(trace, rows))


def backlash_sources(trace: Trace, rows: list[dict]) -> collections.Counter:
    air = phase_windows(trace, "air")
    drops = sorted((rec["t"], rec["d"]) for rec in trace.of("aura") if rec.get("sp") == INSTABILITY and rec.get("r"))
    rules = spans_of(trace, "sg.unchained")
    stands = spans_of(trace, "sg.stand")
    out: collections.Counter = collections.Counter()
    for rec in splash_hits(trace, rows):
        when = rec["t"]
        if inside(air, when):
            walking = any(value == "stage" and start <= when < stop for value, start, stop in stands.get(rec["d"], []))
            out["stage walk" if walking else "air"] += 1
            continue
        near = [(abs(at - when), guid) for at, guid in drops if abs(at - when) <= DROP_SLACK_MS]
        if not near:
            out["unknown"] += 1
            continue
        prior = [(value, start) for value, start, _ in rules.get(min(near)[1], []) if start <= when]
        if not prior or not prior[-1][0].startswith("spot "):
            out["no node"] += 1
            continue
        since = [value for value, start in prior if start > when - REPICK_MS]
        before = [value for value, start in prior if start <= when - REPICK_MS][-1:]
        nodes = {value.split()[1] for value in before + since if value.startswith("spot ")}
        out["re-picked" if len(nodes) > 1 else "park" if nodes == {"park"} else "node"] += 1
    return out


class Splash(NamedTuple):
    phase: str
    place: str
    carrier: str
    victim: str
    stand: str
    yards: float


def splash_rows(trace: Trace) -> list[Splash]:
    """Each Backlash hit on a non-carrier: the phase, the sg.unchained place and role of the carrier whose Instability
    dropped then, the victim's role and stand, and the yards between the two."""
    start = last_start(trace) or EVER[1]
    air = phase_windows(trace, "air")
    pos = Positions(trace, roster_guids(trace))
    rules, stands = spans_of(trace, "sg.unchained"), spans_of(trace, "sg.stand")
    drops = sorted((rec["t"], rec["d"]) for rec in trace.of("aura") if rec.get("sp") == INSTABILITY and rec.get("r"))
    out = []
    for rec in splash_hits(trace, unchained_rows(trace)):
        when, victim = rec["t"], rec["d"]
        phase = "last" if when >= start else "air" if inside(air, when) else "ground"
        stand = span_value(stands, victim, when).split()[0]
        near = [(abs(at - when), guid) for at, guid in drops if abs(at - when) <= DROP_SLACK_MS]
        if not near:
            out.append(Splash(phase, "?", "?", str(trace.roles.get(victim)), stand, 0.0))
            continue
        carrier = min(near)[1]
        value = span_value(rules, carrier, when - IN_FLIGHT_MS).split()
        me, him = pos.at(victim, when), pos.at(carrier, when)
        out.append(Splash(phase, " ".join(word for word in value[:2] if word not in ("spot", "hold", "wait")),
                          str(trace.roles.get(carrier)), str(trace.roles.get(victim)), stand,
                          apart(me, him) if me and him else 0.0))
    return out


def show_unchained(trace: Trace) -> None:
    if refuse(trace, "UNCHAINED"):
        return
    rows = unchained_rows(trace)
    if not rows:
        print("  no Unchained Magic landed")
        return
    print(f"  {len(rows)} Unchained Magic window(s): the carrier, the rules sg.unchained noted, peak Instability\n")
    for row in rows:
        print(f"    {clock(row['start']):>9}  {clock(row['stop'] - row['start']):>9}  "
              f"{icc.who(trace, row['carrier'])}  {' -> '.join(row['rules']) or '-'}  peak {row['peak']}")
    print(f"  Backlash hits on non-carriers: {icc.ranked(trace, backlash_splash(trace, rows)) or 'none'}")
    sources = backlash_sources(trace, rows)
    if sources:
        print("  by where the carrier stood: " + ", ".join(f"{SOURCE_NAMES[key]} {sources[key]}"
                                                         for key in SOURCE_NAMES if sources[key]))
    places: dict[tuple[str, str, str], list[Splash]] = collections.defaultdict(list)
    for hit in splash_rows(trace):
        places[(hit.phase, hit.place, hit.carrier)].append(hit)
    for (phase, place, carrier), rows in sorted(places.items(), key=lambda item: (-len(item[1]), item[0])):
        yards = [hit.yards for hit in rows]
        print(f"    {phase}, {carrier} at {place}: {len(rows)} over {min(yards):.0f}-{max(yards):.0f} yd, "
              + counted(collections.Counter(f"{hit.victim} on {hit.stand}" for hit in rows)))


def show_chilled(trace: Trace) -> None:
    if refuse(trace, "CHILLED"):
        return
    stops = rule_counts(trace, "sg.chilled")
    peaks = peak_stacks(trace, (CHILLED_TO_THE_BONE,), *EVER)
    players = set(stops) | set(peaks)
    if not players:
        print("  no Chilled to the Bone and no sg.chilled note")
        return
    print("  per player: sg.chilled stops, peak Chilled to the Bone stacks\n")
    for guid in sorted(players, key=trace.name):
        print(f"    {icc.who(trace, guid)}  stops {sum(stops.get(guid, {}).values())}  peak {peaks.get(guid, 0)}")


def hit_notes(spans: dict[str, dict[int, list[tuple[str, int, int]]]], guid: int, when: int) -> str:
    held = []
    for key, keyed in spans.items():
        value = span_value(keyed, guid, when)
        if not off(value):
            held.append(f"{key.removeprefix('sg.')} {value}")
    return ", ".join(held) or "-"


def show_hits(trace: Trace) -> None:
    if refuse(trace, "HITS"):
        return
    boss = boss_guid(trace)
    rows = body_hits(trace)
    if boss is None or not rows:
        print("  no Tail Smash, Cleave or Frost Breath hit on a non-tank bot")
        return
    pos = Positions(trace, {guid for _, _, guid in rows} | {boss})
    spans = {key: spans_of(trace, key) for key in HIT_NOTES}
    steps = icc.phase_steps(trace)
    print(f"  per hit on a non-tank bot: phase, its bearing off her facing and range, its range to the Tail Smash "
          f"point {TAIL_BEHIND:g} yd behind her, then its {', '.join(HIT_NOTES)} notes and those "
          f"{HIT_BEFORE_MS // 1000} s before\n")
    kinds: collections.Counter = collections.Counter()
    for when, kind, guid in rows:
        her, me = pos.at(boss, when - HIT_LOOKBACK_MS), pos.at(guid, when - HIT_LOOKBACK_MS)
        phase = next((value for value, start, stop in steps if start <= when < stop), "?")
        where = "no position"
        if her and me:
            bearing = (math.degrees(math.atan2(me[2] - her[2], me[1] - her[1]) - her[3]) + 180.0) % 360.0 - 180.0
            tail = math.hypot(me[1] - her[1] + TAIL_BEHIND * math.cos(her[3]),
                              me[2] - her[2] + TAIL_BEHIND * math.sin(her[3]))
            where = f"{bearing:+4.0f} deg {apart(her, me):4.1f} yd  tail {tail:4.1f} yd"
        stand = span_value(spans["sg.stand"], guid, when - HIT_LOOKBACK_MS)
        kinds[f"{kind} at {stand}"] += 1
        print(f"    {clock(when)}  {kind:<6} {phase:<6} {icc.who(trace, guid)}  {where}  "
              f"{hit_notes(spans, guid, when - HIT_LOOKBACK_MS)} | {hit_notes(spans, guid, when - HIT_BEFORE_MS)}")
    print(f"\n  by spell and sg.stand: {counted(kinds)}")


class TailCast(NamedTuple):
    when: int
    phase: str
    her: tuple | None
    turn: float | None
    holder: int | None
    near: float | None
    changed: bool
    victims: list[int]


def tail_casts(trace: Trace) -> list[TailCast]:
    """Her Tail Smash casts: her turn from 2 s before to the hit, her holder's nearest range over it, hits on bots."""
    boss = boss_guid(trace)
    if boss is None:
        return []
    tanks = holder_spans(trace, "sg.tank", icc.pull_end(trace))
    steps = icc.phase_steps(trace)
    roster = roster_guids(trace) - trace.humans
    pos = Positions(trace, {boss} | set(tanks))
    landed = [(rec["t"], rec["d"]) for rec in trace.of("dmg")
              if rec.get("sp") == TAIL_SMASH and rec.get("s") == boss and rec.get("d") in roster]
    out = []
    for rec in casts_of(trace, (TAIL_SMASH,)):
        if rec.get("s") != boss:
            continue
        when = rec["t"]
        hit = when + TAIL_CAST_MS
        before, her = pos.at(boss, when - TAIL_TURN_MS), pos.at(boss, hit)
        turn = (abs(math.degrees((her[3] - before[3] + math.pi) % (2 * math.pi) - math.pi))
                if before and her else None)
        holder = holder_at(tanks, when)
        ranges = [apart(row, pos.at(boss, row[0])) for row in pos.rows.get(holder, [])
                  if when - TAIL_TURN_MS <= row[0] <= hit and pos.at(boss, row[0])]
        phase = next((value for value, start, stop in steps if start <= when < stop), "?")
        out.append(TailCast(when, phase, her, turn, holder, min(ranges) if ranges else None,
                            holder_at(tanks, when - TAIL_CHANGE_MS) != holder,
                            [guid for at, guid in landed if when <= at <= when + TAIL_HIT_MS]))
    return out


def show_tail(trace: Trace) -> None:
    if refuse(trace, "TAIL"):
        return
    casts = tail_casts(trace)
    if not casts:
        print("  no Tail Smash")
        return
    print(f"  per Tail Smash: phase, her spot at the hit, her turn from {TAIL_TURN_MS // 1000} s before the cast "
          f"to the hit, her holder's nearest range over that span (new: a holder change within "
          f"{TAIL_CHANGE_MS // 1000} s), its hits on bots\n")
    split: dict[bool, list[int]] = {True: [0, 0], False: [0, 0]}
    for cast in casts:
        her = f"({cast.her[1]:.1f}, {cast.her[2]:.1f})" if cast.her else "no position"
        turn = f"turn {cast.turn:3.0f} deg" if cast.turn is not None else "turn ?"
        holder = "no holder"
        if cast.holder:
            holder = icc.who(trace, cast.holder) + (f" {cast.near:4.1f} yd" if cast.near is not None else " ?")
        names = joined([icc.who(trace, guid) for guid in cast.victims], ", ")
        print(f"    {clock(cast.when)}  {cast.phase:<6} {her}  {turn}  {holder}{' new' if cast.changed else ''}  "
              f"hits {len(cast.victims)}: {names}")
        near = cast.near is not None and cast.near < HOLDER_NEAR
        split[near][0] += 1
        split[near][1] += len(cast.victims)
    print(f"\n  holder within {HOLDER_NEAR:g} yd: {split[True][0]} cast(s), {split[True][1]} hit(s); "
          f"farther or none: {split[False][0]} cast(s), {split[False][1]} hit(s)")


def tomb_stays(trace: Trace) -> list[tuple[int, int, int, int]]:
    """`(prisoner, tombed, freed, ticks)` per Ice Tomb on a player, `ticks` its Asphyxiation hits."""
    roster = roster_guids(trace)
    ticks = [(rec["d"], rec["t"]) for rec in trace.of("dmg") if rec.get("sp") == ASPHYXIATION]
    return [(guid, start, stop, sum(1 for who, when in ticks if who == guid and start <= when <= stop + MERGE_GAP_MS))
            for guid, start, stop in aura_windows(trace, (ICE_TOMB,)) if guid in roster]


def tomb_health(trace: Trace, start: int, stop: int) -> list[tuple[int, float]]:
    """Per Ice Tomb sampled inside the window: its last snapshot health there, in the order first sampled."""
    tombs = {guid for guid, entry in trace.entries.items() if entry == ICE_TOMB_ENTRY}
    last: dict[int, float] = {}
    for rec in trace.of("snap"):
        if start <= rec["t"] <= stop:
            for row in rec.get("u", []):
                if row[0] in tombs and len(row) > 5:
                    last[row[0]] = row[5]
    return list(last.items())


def air_rows(trace: Trace) -> list[dict]:
    """Per air phase: `start`, `stop`, `beacons` as (bot, spot), `dodges` per bot, `bombs` as (count,
    from, hides, tombs), hides counted until the next bomb, `held`, the sg.tombhold spans over it,
    `prisoners` as tomb_stays rows tombed in it, and `tombs` as (tomb, health) where the hold ended."""
    end = icc.pull_end(trace)
    stays = tomb_stays(trace)
    beacons = spans_of(trace, "sg.beacon")
    splashes = spans_of(trace, "sg.splash")
    hides = [(start, value.partition(" ")[2]) for spans in spans_of(trace, "sg.hide").values()
             for value, start, _ in spans if value.startswith("bomb ")]
    marks = [(int(value), start) for value, start, _ in latch_spans(trace, "sg.bombs", end)
             if value.isdigit() and value != "0"]
    holds = [(start, stop) for value, start, stop in latch_spans(trace, "sg.tombhold", end) if value == "1"]
    rows = []
    for phase, start, stop in icc.phase_steps(trace):
        if phase != "air":
            continue
        spots = sorted(((guid, spot) for guid, spans in beacons.items() for spot, at, _ in spans
                        if start <= at < stop and not off(spot)),
                       key=lambda pair: (int(pair[1]) if pair[1].isdigit() else 255, trace.name(pair[0])))
        dodges = collections.Counter(guid for guid, spans in splashes.items() for value, at, _ in spans
                                     if start <= at < stop and value == SPLASH_DODGE)
        inside = [(count, at) for count, at in marks if start <= at < stop]
        bombs = []
        for index, (count, at) in enumerate(inside):
            until = inside[index + 1][1] if index + 1 < len(inside) else stop
            tombs = [tomb for when, tomb in hides if at <= when < until]
            bombs.append((count, at, len(tombs), len(set(tombs))))
        held = [(low, high) for low, high in holds if low < stop and high > start]
        prisoners = [stay for stay in stays if start <= stay[1] < stop]
        tombs = tomb_health(trace, start, max((high for _, high in held), default=stop))
        rows.append({"start": start, "stop": stop, "beacons": spots, "dodges": dodges, "bombs": bombs, "held": held,
                     "prisoners": prisoners, "tombs": tombs})
    return rows


def bomb_deaths(trace: Trace) -> list[tuple[int, int, str, int | None]]:
    """`(t, bot, stand, freed)` per bot death to a Frost Bomb: its sg.stand just before the bomb's marker dropped,
    or `in tomb` for a prisoner the blast caught in its Ice Tomb, and how long before the blast the tomb let it
    out, when that came after the marker."""
    roster = roster_guids(trace) - trace.humans
    hits = [(rec["d"], rec["t"]) for rec in trace.of("dmg") if rec.get("sp") in FROST_BOMB]
    stands = spans_of(trace, "sg.stand")
    stays = tomb_stays(trace)
    out = []
    for rec in death_records(trace):
        guid, when = rec.get("g"), rec["t"]
        blast = next((at for who, at in hits if who == guid and abs(at - when) <= BOMB_DEATH_MS), None)
        if guid not in roster or blast is None:
            continue
        marked = blast - BOMB_LANDS_MS
        stand = next((value for value, low, high in stands.get(guid, []) if low <= marked - MARKER_LEAD_MS < high), "-")
        if any(who == guid and start <= blast and stop >= blast - TOMB_BLAST_MS for who, start, stop, _ in stays):
            out.append((when, guid, "in tomb", None))
            continue
        freed = min((blast - stop for who, _, stop, _ in stays if who == guid and marked <= stop < blast), default=None)
        out.append((when, guid, stand, freed))
    return out


def fourth_marker(row: dict) -> int | None:
    return next((at for count, at, *_ in row["bombs"] if count >= BOMB_MARKERS), None)


def tomb_gone(rows: list[tuple], stays, inmates: Positions) -> int:
    near = [(apart(cell, rows[0]), stop) for who, start, stop, _ in stays if start <= rows[0][0] <= stop
            and (cell := inmates.at(who, rows[0][0])) and apart(cell, rows[0]) <= PRISONER_MATCH]
    return min(near)[1] if near else rows[-1][0] + SNAP_SLACK_MS


def release_breaks(trace: Trace) -> list[tuple[int, list[tuple[str, int | None]]]]:
    end = icc.pull_end(trace)
    holds = [(low, high) for value, low, high in latch_spans(trace, "sg.tombhold", end) if value == "1"]
    pos = Positions(trace, {guid for guid, entry in trace.entries.items() if entry == ICE_TOMB_ENTRY})
    stays = tomb_stays(trace)
    inmates = Positions(trace, {guid for guid, *_ in stays})
    out = []
    for start, stop in phase_windows(trace, "air"):
        release = max((high for low, high in holds if low < stop and high > start), default=None)
        if release is None or release >= end:
            continue
        tombs = []
        for guid, rows in pos.rows.items():
            if not rows or not start <= rows[0][0] < release:
                continue
            gone = tomb_gone(rows, stays, inmates)
            if gone < release - SNAP_SLACK_MS:
                continue
            tombs.append((str(guid & 0xFFFFFFFF), max(gone - release, 0) if gone < end - SNAP_SLACK_MS else None))
        out.append((release, sorted(tombs)))
    return out


def prisoner_tombs(trace: Trace, row: dict) -> dict[int, tuple[str, float | None]]:
    """Per prisoner of the air phase: its tomb's guid counter matched by spot as it was tombed, and its
    health at the 4th marker."""
    tombs = {guid for guid, entry in trace.entries.items() if entry == ICE_TOMB_ENTRY}
    pos = Positions(trace, tombs | {guid for guid, *_ in row["prisoners"]})
    fourth = fourth_marker(row)
    out = {}
    for guid, tombed, freed, _ in row["prisoners"]:
        cell = pos.at(guid, tombed)
        tomb = next((tomb for tomb in tombs if pos.rows[tomb] and tombed - SNAP_SLACK_MS <= pos.rows[tomb][0][0] <= freed
                     and cell is not None and apart(cell, pos.rows[tomb][0]) <= PRISONER_MATCH), None)
        if tomb is None:
            continue
        at = pos.at(tomb, fourth) if fourth is not None else None
        out[guid] = (str(tomb & 0xFFFFFFFF), at[4] if at is not None and at[0] >= tombed else None)
    return out


def tombed_deaths(trace: Trace, stays) -> set[tuple[int, int]]:
    """`(prisoner, tombed)` per tomb stay its prisoner died in."""
    dead = [(rec.get("g"), rec["t"]) for rec in death_records(trace)]
    return {(guid, tombed) for guid, tombed, freed, _ in stays
            if any(who == guid and tombed <= when <= freed + MERGE_GAP_MS for who, when in dead)}


def show_air(trace: Trace) -> None:
    if refuse(trace, "AIR"):
        return
    rows = air_rows(trace)
    if not rows:
        print(f"  no air phase in {PHASE}")
        return
    print(f"  {len(rows)} air phase(s): beacon spots, beacon dodges, bombs and the hides behind tombs, tomb hold, "
          f"tomb health when the hold ends, how long after the release each tomb went, prisoners with their tomb "
          f"and its health at the 4th marker, bomb deaths, walks and tomb wear up to the 4th blast")
    landings = {land: rest for land, *rest in melee_landings(trace)}
    releases = release_breaks(trace)
    bombed = bomb_deaths(trace)
    died = tombed_deaths(trace, tomb_stays(trace))
    walks = {walk.start: walk for walk in air_walks(trace)}
    for row in rows:
        print(f"\n  {clock(row['start'])}  held {clock(row['stop'] - row['start'])}")
        print("    beacons  " + (", ".join(f"{trace.name(guid)} {spot}" for guid, spot in row["beacons"]) or "none"))
        print(f"    beacon dodges  {icc.ranked(trace, row['dodges']) or 'none'}")
        if not row["bombs"]:
            print("    bombs  none counted")
        for count, at, picks, tombs in row["bombs"]:
            print(f"    bomb {count}  {clock(at)}  hides {picks}, tombs {tombs}")
        held = ", ".join(f"{clock(low)} for {clock(high - low)}" for low, high in row["held"])
        print(f"    tombs held  {held or 'never'}")
        health = ", ".join(f"{guid & 0xFFFFFFFF} {value:.0f}%" for guid, value in row["tombs"])
        print(f"    tomb health  {health or 'no tomb sampled'}")
        for release, broken in releases:
            if row["start"] <= release <= row["stop"]:
                gaps = ", ".join(f"{tomb} {'+' + format(gap / 1000, '.1f') + 's' if gap is not None else 'standing'}"
                                 for tomb, gap in broken)
                print(f"    released {clock(release)}  {gaps or 'no tomb standing'}")
        cells = prisoner_tombs(trace, row)
        for guid, tombed, freed, ticks in row["prisoners"]:
            tomb = ""
            if guid in cells:
                counter, health = cells[guid]
                tomb = f"  tomb {counter}" + (f" {health:.0f}%" if health is not None else "")
            print(f"    prisoner {icc.who(trace, guid)}  {clock(tombed)} to {clock(freed)}  Asphyxiation {ticks}"
                  f"{tomb}{'  died' if (guid, tombed) in died else ''}")
        deaths = [f"{trace.name(guid)} {clock(when)} {stand}"
                  + (f", freed {freed / 1000:.1f}s before" if freed is not None else "")
                  for when, guid, stand, freed in bombed if row["start"] <= when < row["stop"]]
        if deaths:
            print("    bomb deaths  " + "; ".join(deaths))
        if row["start"] in walks:
            print(f"    walks  {air_walks_text([walks[row['start']]])}")
        if row["stop"] in landings:
            melee, alive, took = landings[row["stop"]]
            left = sorted(freed - row["stop"] for _, _, freed, _ in row["prisoners"] if freed > row["stop"])
            out = ", ".join(f"+{gap / 1000:.1f}s" for gap in left) or "none"
            print(f"    landing  {len(left)} prisoner(s) still tombed, out {out}; melee tombs {melee}, "
                  f"melee DPS on them {took} of {alive}")


class AirWalk(NamedTuple):
    start: int
    dealers: int
    walked: int
    changes: int
    tombs: int
    worn: int
    broken: int
    last: int
    most: float
    away: int
    casters: int
    backed: int
    bombed: int


def tomb_pairs(cells: dict[int, tuple]) -> dict[int, int]:
    """Each tomb's pair: the tombs within AIR_PAIR_YD of one another share one."""
    pairs: dict[int, int] = {}
    for guid, cell in sorted(cells.items()):
        near = next((pairs[other] for other in pairs if apart(cells[other], cell) <= AIR_PAIR_YD), None)
        pairs[guid] = len(set(pairs.values())) if near is None else near
    return pairs


def air_walks(trace: Trace) -> list[AirWalk]:
    """Per air phase with a 4th blast, from the tombs' landing: the `walked` ms of its `dealers`, damage dealers alive
    and out of the ice, and how often one hid at another tomb pair than for the bomb before; its `tombs`, those `worn` to
    their floor and those `broken` before that blast, the ms from it to the `last` tomb's last snapshot, the `most` health
    in percent a tomb had at it and the dealers hiding `away` from the pair sg.pair dealt them at one; the ranged and
    healers of its `casters` a class rule `backed` off a tomb in between; deaths to Frost Bomb."""
    end = icc.pull_end(trace)
    marks = [(int(value), at) for value, at, _ in latch_spans(trace, "sg.bombs", end) if value.isdigit()]
    hides, dealt = spans_of(trace, "sg.hide"), spans_of(trace, "sg.pair")
    crowd = bots(trace, ("melee", "ranged", "heal"))
    ice = {guid for guid, entry in trace.entries.items() if entry == ICE_TOMB_ENTRY}
    pos = Positions(trace, crowd | ice)
    stays = tomb_stays(trace)
    backs = [(rec["t"], rec["g"]) for rec in trace.of("act") if rec.get("vd") == "OK" and rec.get("a") in BACK_OFF]
    deaths = bomb_deaths(trace)
    limit = AIR_FLOOR_PCT[trace.header.get("diff") in RAID_25] + TOMB_WORN_PCT
    out = []
    for start, stop, blast in air_blasts(trace):
        tombs = {guid: pos.rows[guid] for guid in ice if pos.rows[guid] and start <= pos.rows[guid][0][0] < blast}
        if not tombs:
            continue
        landed = min(rows[0][0] for rows in tombs.values())
        pairs = tomb_pairs({guid: rows[0] for guid, rows in tombs.items()})
        counters = {guid & 0xFFFFFFFF: pair for guid, pair in pairs.items()}
        bombs = [at for count, at in marks if count and start <= at < stop]
        gone = max(rows[-1][0] for rows in tombs.values())
        jailed = {guid for guid, low, high, _ in stays if low <= landed + SNAP_SLACK_MS < high}
        free = {guid for guid in crowd - jailed if (cell := pos.at(guid, landed)) and cell[4] > 0}
        dealers = [guid for guid in free if trace.roles[guid] != "heal"]
        casters = {guid for guid in free if trace.roles[guid] != "melee"}
        walked = changes = 0
        for guid in dealers:
            rows = [row for row in pos.rows[guid] if landed <= row[0] <= blast]
            walked += sum(two[0] - one[0] for one, two in zip(rows, rows[1:])
                          if 0 < two[0] - one[0] <= AIR_STEP_MS
                          and apart(one, two) > AIR_STEP_YD_S * (two[0] - one[0]) / 1000)
            held = []
            for at in bombs:
                picks = [value.split()[1] for value, low, high in hides.get(guid, [])
                         if value.startswith("bomb ") and low < at + BOMB_LANDS_MS - HIDE_END_MS and high > at]
                if picks and picks[-1].isdigit() and int(picks[-1]) in counters:
                    held.append(counters[int(picks[-1])])
            changes += sum(one != two for one, two in zip(held, held[1:]))
        worn = sum(any(row[0] < blast and row[4] <= limit for row in rows) for rows in tombs.values())
        broken = sum(rows[-1][0] < blast - 2 * SNAP_SLACK_MS for rows in tombs.values())
        most = max((rows[bisect.bisect_right([row[0] for row in rows], blast) - 1][4] for rows in tombs.values()
                    if rows[-1][0] >= blast - SNAP_SLACK_MS), default=0.0)
        away = sum(any(value.endswith(" away") and low < blast and high > landed for value, low, high in dealt.get(guid, []))
                   for guid in dealers)
        backed = {guid for at, guid in backs if blast - BACK_OFF_LEAD_MS <= at <= gone + SNAP_SLACK_MS} & casters
        out.append(AirWalk(start, len(dealers), walked, changes, len(tombs), worn, broken, max(gone - blast, 0),
                           most, away, len(casters), len(backed), sum(start <= at < stop for at, *_ in deaths)))
    return out


def air_walks_text(rows: list[AirWalk]) -> str:
    dealers = sum(row.dealers for row in rows) or 1
    return (f"walking {sum(row.walked for row in rows) / dealers / 1000:.1f} s and "
            f"{sum(row.changes for row in rows) / dealers:.2f} pair change(s) a damage dealer to the 4th blast; "
            f"{sum(row.worn for row in rows)} of {sum(row.tombs for row in rows)} tomb(s) at their floor before it, "
            f"{sum(row.broken for row in rows)} broken; the last one gone "
            f"{statistics.median(row.last for row in rows) / 1000:.1f} s after it, "
            f"{sum(row.most > AIR_SLOW_PCT for row in rows)} of {len(rows)} phase(s) with a tomb over {AIR_SLOW_PCT:g}% at "
            f"it, {sum(row.away for row in rows)} of {dealers} dealers once away from their pair, "
            f"{sum(row.backed for row in rows)} of {sum(row.casters for row in rows)} ranged and healers backing off; "
            f"{sum(row.bombed for row in rows)} bomb death(s)")


def model_notes(trace: Trace) -> dict[int, list[tuple[int, str, dict[str, int]]]]:
    """`(t, state, fields)` per sg.tombmodel note, by tomb guid: `left` in ms, the rest in permille of its max
    health."""
    out: dict[int, list[tuple[int, str, dict[str, int]]]] = collections.defaultdict(list)
    for rec in notes(trace, TOMB_MODEL):
        words = rec.get("txt", "").split()
        if not words:
            continue
        fields = {}
        for word in words[1:]:
            key, _, value = word.partition("=")
            if value.lstrip("-").isdigit():
                fields[key] = int(value)
        out[rec.get("g")].append((rec["t"], words[0], fields))
    return out


def projected(fields: dict[str, int]) -> float:
    """The health in permille a note expects its tomb to stand at as the horizon comes, if nothing more is added."""
    return (fields.get("hp", 0) - fields.get("due", 0) - fields.get("book", 0)
            - fields.get("drain", 0) * max(fields.get("left", 0), 0) / 1000)


def note_at(rows: list[tuple[int, str, dict[str, int]]], when: int) -> tuple[int, str, dict[str, int]] | None:
    """The latest note at or before `when`, unless older than MODEL_NOTE_AGE_MS: the model had stopped."""
    index = bisect.bisect_right([at for at, *_ in rows], when) - 1
    return rows[index] if index >= 0 and when - rows[index][0] <= MODEL_NOTE_AGE_MS else None


def state_times(rows: list[tuple[int, str, dict[str, int]]], until: int) -> collections.Counter:
    spans: collections.Counter = collections.Counter()
    for (at, state, _), after in zip(rows, [row[0] for row in rows[1:]] + [until]):
        if at < until:
            spans[state] += min(after, until) - at
    return spans


def model_line(trace: Trace, guid: int, gone: int, health: float | None, blast: int, rows, hits) -> list[str]:
    if health is None:
        last = note_at(rows, gone)
        state = f", last {last[1]} spare {last[2].get('spare', 0) / 10:.1f}%" if last else ""
        head = f"broke {(blast - gone) / 1000:.1f}s before the blast{state}"
    else:
        head = f"at the blast {health:.1f}%"
    looks = []
    for back in MODEL_LOOKS_MS:
        note = note_at(rows, blast - back)
        looks.append(f"-{back // 1000}s " + (f"{projected(note[2]) / 10:.1f}%" if note else "-"))
    until = min(gone, blast)
    times = ", ".join(f"{state} {span / 1000:.1f}s" for state, span in sorted(state_times(rows, until).items()))
    spells: collections.Counter = collections.Counter()
    shut = 0.0
    for when, spell, pct in hits:
        if blast - MODEL_LOOKS_MS[0] <= when < until:
            spells[trace.spell(spell)] += pct
            note = note_at(rows, when)
            shut += pct if note and note[1] in MODEL_SHUT else 0.0
    top = ", ".join(f"{name} {pct:.1f}%" for name, pct in spells.most_common(MODEL_TOP))
    landed = (f"{sum(spells.values()):.1f}%: {top}; {shut:.1f}% while shut" if spells else "none logged")
    return [f"    {guid & 0xFFFFFFFF}  {head}; projected {', '.join(looks)}; {times or 'no note'}",
            f"      landed from -{MODEL_LOOKS_MS[0] // 1000}s {landed}"]


def show_model(trace: Trace) -> None:
    if refuse(trace, "MODEL"):
        return
    ledgers = model_notes(trace)
    if not ledgers:
        print(f"  no {TOMB_MODEL} note: no held air tomb, or a build before the tomb model")
        return
    looks = ", ".join(str(back // 1000) for back in MODEL_LOOKS_MS)
    print(f"  {TOMB_MODEL} per held air tomb, on a state change and every {NOTE_EVERY_MS / 1000:g} s: open (bots may "
          f"add damage), closed (only what lands after the 4th blast), cut (a cast on it interrupted), danger (under "
          f"its floor and margin); the health it projects for the 4th blast {looks} s before it, the snapshot health "
          f"there and the error on tombs shut {MODEL_ERROR_MS / 1000:g} s before; the logged hits on it from "
          f"{MODEL_LOOKS_MS[0] // 1000} s before, by spell")
    tomb_guids = {guid for guid, entry in trace.entries.items() if entry == ICE_TOMB_ENTRY}
    hits: dict[int, list[tuple[int, int, float]]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        guid = rec.get("d")
        pool = trace.maxhp_at(guid, rec["t"]) if guid in tomb_guids else None
        if pool:
            hits[guid].append((rec["t"], rec.get("sp", 0), rec.get("a", 0) * 100 / pool))
    for start, _, blast, tombs in blast_tombs(trace):
        standing = sorted(health for _, _, health in tombs if health is not None)
        errors = []
        for guid, _, health in tombs:
            note = note_at(ledgers.get(guid, []), blast - MODEL_ERROR_MS)
            if health is not None and note and note[1] in MODEL_SHUT:
                errors.append(health - projected(note[2]) / 10)
        line = (f"\n  {clock(start)}  4th blast {clock(blast)}  {len(tombs)} tomb(s), "
                f"{len(tombs) - len(standing)} broken early")
        if standing:
            line += (f", at the blast median {statistics.median(standing):.1f}% "
                     f"({standing[0]:.1f}-{standing[-1]:.1f}%)")
        if errors:
            line += (f", error {statistics.median(errors):+.1f} pts median, {min(errors):+.1f} worst over "
                     f"{len(errors)} shut tomb(s)")
        print(line)
        for guid, gone, health in tombs:
            for text in model_line(trace, guid, gone, health, blast, ledgers.get(guid, []), hits.get(guid, [])):
                print(text)


def last_start(trace: Trace) -> int | None:
    return next((at for phase, at, _ in icc.phase_steps(trace) if phase == "last"), None)


def show_last(trace: Trace) -> None:
    if refuse(trace, "LAST"):
        return
    start = last_start(trace)
    if start is None:
        print(f"  no last phase in {PHASE}")
        return
    beacons = sorted((at, guid, spot) for guid, spans in spans_of(trace, "sg.beacon").items()
                     for spot, at, _ in spans if at >= start and not off(spot))
    hides = {guid: [(at, until) for value, at, until in spans if at >= start and value.startswith("buffet ")]
             for guid, spans in spans_of(trace, "sg.hide").items()}
    peaks = peak_stacks(trace, MYSTIC_BUFFET, start, icc.pull_end(trace))
    print(f"  last phase from {clock(start)}: beacons, tombs by bearing and yards from her with how long each stood "
          f"and stood over {TOMB_FLOOR_PCT}%, how long before the next landing it broke (- after it) and the hiders it "
          f"left with Buffet, holds with the holder's peak Buffet stacks, swaps with both tanks' "
          f"stacks and the outgoing one's Buffet reset after it, free tank hides from each tomb's landing, Mystic "
          f"Buffet hides, peak Buffet stacks\n")
    print("    beacons  " + (", ".join(f"{trace.name(guid)} {clock(at)}" for at, guid, _ in beacons) or "none"))
    tombs = last_tombs(trace)
    lives = {life.tomb: life for life in last_lives(trace)}
    print("    tombs  " + (", ".join(
        f"{bearing(her, tomb):.0f}/{apart(tomb, her):.0f} {life_text(lives[guid])}"
        for _, guid, tomb, her in tombs) or "none"))
    levels = stack_levels(trace, MYSTIC_BUFFET)
    holds = last_holds(trace)
    print("    holds  " + (", ".join(
        f"{trace.name(guid)} {clock(at)} {(min(until, icc.pull_end(trace)) - at) / 1000:.0f}s peak "
        f"{max([level_at(levels, guid, at)] + [level for when, level in levels.get(guid, []) if at < when < until])}"
        for at, guid, until in holds) or "none"))
    print("    swaps  " + (", ".join(
        f"{clock(swap.at)} {trace.name(swap.out)} {swap.out_stacks} > {trace.name(swap.into)} {swap.in_stacks}, "
        + (f"reset {swap.reset / 1000:.0f}s" if swap.reset is not None else "no reset")
        for swap in last_swaps(trace)) or "none"))
    print(f"    swap health  {swap_health_text([swap_health(trace)])}")
    print("    free hides  " + (", ".join(
        f"{trace.name(hide.bot)} {clock(hide.landed)} hid {(hide.start - hide.landed) / 1000:+.0f}s "
        + (f"there {(hide.arrived - hide.landed) / 1000:+.0f}s" if hide.arrived is not None else "never there")
        + (f" reset {(hide.reset - hide.landed) / 1000:+.0f}s" if hide.reset is not None else "")
        for hide in free_hides(trace)) or "none"))
    for guid in sorted({guid for guid, rows in hides.items() if rows} | set(peaks), key=trace.name):
        rows = hides.get(guid, [])
        hidden = sum(until - at for at, until in rows)
        print(f"    {icc.who(trace, guid)}  hides {len(rows)}, {clock(hidden)} hidden  peak {peaks.get(guid, 0)}")


class Fall(NamedTuple):
    at: int
    guid: int
    stacks: int
    cause: int | None


def last_falls(trace: Trace) -> list[Fall]:
    """Each roster death of the last phase: its Mystic Buffet stacks and the spell of the biggest hit just before it."""
    start = last_start(trace)
    if start is None:
        return []
    roster = roster_guids(trace)
    levels = stack_levels(trace, MYSTIC_BUFFET)
    taken: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("d") in roster and rec["t"] >= start - CAUSE_MS:
            taken[rec["d"]].append(rec)
    out = []
    for rec in death_records(trace):
        guid, when = rec.get("g"), rec["t"]
        if guid not in roster or when < start:
            continue
        blows = [hit for hit in taken[guid] if when - CAUSE_MS <= hit["t"] <= when + CAUSE_AFTER_MS]
        cause = max(blows, key=lambda hit: hit.get("a", 0) or 0).get("sp") or 0 if blows else None
        out.append(Fall(when, guid, level_at(levels, guid, when - 1), cause))
    return out


def pace(rows: list[tuple], low: int, high: int) -> float | None:
    """Her health lost a second between two times, by snapshot."""
    held = [row for row in rows if low <= row[0] <= high]
    if len(held) < 2 or held[-1][0] - held[0][0] < TICK_MS:
        return None
    return (held[0][4] - held[-1][4]) * 1000 / (held[-1][0] - held[0][0])


def show_collapse(trace: Trace) -> None:
    if refuse(trace, "COLLAPSE"):
        return
    start = last_start(trace)
    boss = boss_guid(trace)
    if start is None or boss is None:
        print(f"  no last phase in {PHASE}")
        return
    falls = last_falls(trace)
    her = Positions(trace, {boss})
    rows = [row for row in her.rows[boss] if row[0] >= start]
    end = icc.pull_end(trace)
    kind = classes(trace)
    health = lambda when: (her.at(boss, when) or (0,) * 5)[4]
    print(f"  last phase from {clock(start)}: the first tank death, the {SIXTH}th death, her health lost a second "
          f"until it and under {' and '.join(f'{pct:g}%' for pct in PACE_TICK_PCT)}, carriers dead to their own "
          f"Backlash with her health and their Instability then\n")
    tank = next((fall for fall in falls if trace.roles.get(fall.guid) == "tank"), None)
    if tank:
        role = span_value(spans_of(trace, "sg.tank"), tank.guid, tank.at - TICK_MS)
        cause = trace.spell(tank.cause) if tank.cause is not None else "no hit"
        print(f"    first tank  {(tank.at - start) / 1000:.0f} s in: {icc.who(trace, tank.guid)} "
              f"({TANK_CLASS_NAMES.get(kind.get(tank.guid), '?')}, {TANK_ROLES.get(role, 'no role')}), "
              f"{tank.stacks} Buffet, {cause}")
    else:
        print("    first tank  none died")
    sixth = falls[SIXTH - 1] if len(falls) >= SIXTH else None
    print(f"    {SIXTH}th death  " + (f"{(sixth.at - start) / 1000:.0f} s in, her at {health(sixth.at):.1f}%" if sixth
                                      else f"never, {len(falls)} died"))
    paces = [("to it", pace(rows, start, sixth.at if sixth else end))]
    for pct in PACE_TICK_PCT:
        under = next((row[0] for row in rows if 0 < row[4] < pct), None)
        paces.append((f"under {pct:g}%", pace(rows, under, end) if under is not None else None))
    print("    her pace  " + ", ".join(f"{name} {rate:.3f}%/s" if rate is not None else f"{name} -"
                                       for name, rate in paces))
    levels = stack_levels(trace, (INSTABILITY,))
    own = []
    for fall in falls:
        if fall.cause in BACKLASH:
            stacks = [count for at, count in levels.get(fall.guid, []) if fall.at - 2 * INSTABILITY_MS <= at <= fall.at]
            own.append(f"{icc.who(trace, fall.guid)} {health(fall.at):.1f}% x{max(stacks, default=0)}")
    print("    own Backlash  " + (", ".join(own) or "none"))


def show_targets(trace: Trace) -> None:
    if refuse(trace, "TARGETS"):
        return
    lines = rule_lines(trace, "sg.target", skip=())
    if not lines:
        print("  sg.target never written")
        return
    print("  per bot: spans of each resolver rule\n")
    print("\n".join(lines))


def show_drakes(trace: Trace) -> None:
    if refuse(trace, "DRAKES"):
        return
    if DRAKES not in pull_kinds(trace):
        print(f"  no {DRAKE_PREFIX}* key written: not a drakes pull")
        return
    tanks = spans_of(trace, "sg.drake.tank")
    if tanks:
        print("  sg.drake.tank per tank: the drake it holds, from when")
        for guid in sorted(tanks, key=trace.name):
            held = ", ".join(f"{DRAKE_NAMES.get(value, value)} {clock(start)}" for value, start, _ in tanks[guid])
            print(f"    {trace.name(guid)}  {held}")
    else:
        print("  sg.drake.tank never written")

    flights = [(start, stop) for value, start, stop in latch_spans(trace, "sg.drake.air", icc.pull_end(trace))
               if value == "1"]
    if flights:
        print(f"  Rimefang up {len(flights)} time(s): "
              + ", ".join(f"{clock(start)} for {clock(stop - start)}" for start, stop in flights))
    else:
        print("  sg.drake.air never noted Rimefang up")
    show_brakes(trace, "sg.drake.brake")

    dodges = rule_counts(trace, "sg.drake.dodge")
    taken = {"blast": hits(trace, ICY_BLAST), "puddle": hits(trace, ICY_BLAST_PUDDLE)}
    players = set(dodges) | {guid for counter in taken.values() for guid in counter}
    if players:
        print("  per player: sg.drake.dodge rules, then Icy Blast and puddle hits")
        for guid in sorted(players, key=trace.name):
            hit = ", ".join(f"{label} {counter[guid]}" for label, counter in taken.items() if counter[guid]) or "-"
            print(f"    {icc.who(trace, guid)}  dodges {counted(dodges.get(guid, collections.Counter()))}  hit {hit}")
    else:
        print("  no sg.drake.dodge note and no Icy Blast hit")

    for key, title, lines in (
            ("sg.drake.stand", "the stands held in order (moves between two)", stand_lines(trace, "sg.drake.stand")),
            ("sg.drake.target", "spans of each resolver rule", rule_lines(trace, "sg.drake.target", skip=()))):
        if not lines:
            print(f"  {key} never written")
            continue
        print(f"  {key} per bot: {title}")
        print("\n".join(lines))
    show_buttons(trace, "sg.drake.defensive", "sg.drake.humancall")


def show_cheats(trace: Trace) -> None:
    if refuse(trace, "CHEATS"):
        return
    if (trace.header.get("v") or 0) < icc.CHEAT_SCHEMA:
        print(f"  schema v{trace.header.get('v') or 0} predates the cheat record (v{icc.CHEAT_SCHEMA})")
        return
    rows = icc.cheat_rows(trace)
    own = [row for row in rows if row["own"]]
    if not own:
        print("  no cheat of this encounter fired")
    for row in own:
        print(f"  {row['key']}  {row['n']} use(s) from {clock(row['first'])}")
        print(f"    by  {icc.ranked(trace, row['bots'])}")
        print(f"    on  {icc.named(trace, row['targets'])}")
    others = sum(row["n"] for row in rows if not row["own"])
    if others:
        print(f"  {others} use(s) under other encounters' keys: icecrown_citadel.py --cheats")


class GuideLine(NamedTuple):
    tactic: str
    value: str
    verdict: str
    rule: str


class Positions:
    def __init__(self, trace: Trace, guids: set[int]):
        self.rows: dict[int, list[tuple]] = {guid: [] for guid in guids}
        for rec in trace.of("snap"):
            for row in rec.get("u", []):
                if len(row) > 5 and row[0] in self.rows:
                    self.rows[row[0]].append((rec["t"], row[1], row[2], row[4], row[5]))
        self.times = {guid: [row[0] for row in rows] for guid, rows in self.rows.items()}

    def at(self, guid, when: int) -> tuple | None:
        rows = self.rows.get(guid)
        if not rows:
            return None
        return rows[max(bisect.bisect_right(self.times[guid], when) - 1, 0)]


def verdict(ok: bool) -> str:
    return PASS if ok else FAIL


def apart(one: tuple, other: tuple) -> float:
    return math.hypot(one[1] - other[1], one[2] - other[2])


def in_front(her: tuple, row: tuple) -> bool:
    bearing = math.atan2(row[2] - her[2], row[1] - her[1])
    return abs((bearing - her[3] + math.pi) % (2 * math.pi) - math.pi) < math.pi / 2


def boss_guid(trace: Trace) -> int | None:
    return next((guid for guid, entry in trace.entries.items() if entry == SINDRAGOSA_ENTRY), None)


def bots(trace: Trace, roles: tuple[str, ...]) -> set[int]:
    return {guid for guid in roster_guids(trace) if trace.roles.get(guid) in roles and guid not in trace.humans}


def phase_windows(trace: Trace, *phases: str) -> list[tuple[int, int]]:
    return [(start, stop) for value, start, stop in icc.phase_steps(trace) if value in phases]


def inside(windows: list[tuple[int, int]], when: int) -> bool:
    return any(start <= when < stop for start, stop in windows)


def stack_levels(trace: Trace, spells) -> dict[int, list[tuple[int, int]]]:
    levels: dict[int, list[tuple[int, int]]] = {}
    for rec in trace.of("aura"):
        if rec.get("sp") in spells:
            levels.setdefault(rec["d"], []).append((rec["t"], 0 if rec.get("r") else rec.get("st") or 1))
    return levels


def level_at(levels: dict[int, list[tuple[int, int]]], guid, when: int) -> int:
    rows = levels.get(guid, [])
    index = bisect.bisect_right(rows, (when, 1 << 30))
    return rows[index - 1][1] if index else 0


def tomb_landings(trace: Trace) -> list[int]:
    out: list[int] = []
    for when in sorted(rec["t"] for rec in trace.of("aura") if rec.get("sp") == ICE_TOMB and not rec.get("r")):
        if not out or when - out[-1] > TOMB_SAME_MS:
            out.append(when)
    return out


def cover_casts(trace: Trace) -> list[tuple[int, int, int]]:
    roster = roster_guids(trace)
    return sorted((rec["t"], rec["s"], rec["sp"]) for rec in trace.of("cast")
                  if rec.get("sp") in COVER_NAMES and rec.get("s") in roster and not rec.get("tr"))


def covers_near(casts: list[tuple[int, int, int]], land: int) -> list[int]:
    return list(dict.fromkeys(spell for when, _, spell in casts
                              if land - COVER_LEAD_MS <= when <= land + COVER_LATE_MS))


def dead_at(trace: Trace, guid: int, when: int) -> bool:
    """Whether the player's last death before `when` has no living snapshot of it after."""
    died = max((rec["t"] for rec in death_records(trace) if rec.get("g") == guid and rec["t"] <= when), default=None)
    if died is None:
        return False
    return not any(row[0] == guid and len(row) > 5 and row[5] > 0 for rec in trace.of("snap")
                   if died < rec["t"] <= when for row in rec.get("u", []))


def dead_windows(trace: Trace, guids: set[int]) -> dict[int, list[tuple[int, int]]]:
    lives: dict[int, list[int]] = {guid: [] for guid in guids}
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if row[0] in lives and len(row) > 5 and row[5] > 0:
                lives[row[0]].append(rec["t"])
    windows: dict[int, list[tuple[int, int]]] = {guid: [] for guid in guids}
    for rec in death_records(trace):
        guid = rec.get("g")
        if guid in lives:
            back = lives[guid][bisect.bisect_right(lives[guid], rec["t"]):]
            windows[guid].append((rec["t"], back[0] if back else EVER[1]))
    return windows


def none_ready(trace: Trace, casts: list[tuple[int, int, int]], group: tuple[int, ...], land: int) -> bool:
    opens = land - COVER_LEAD_MS
    busy = {player for player, start, stop in aura_windows(trace, (UNCHAINED_MAGIC, ICE_TOMB)) if start <= opens < stop}
    for member in trace.header.get("roster", []):
        if member.get("h") or member.get("g") in busy or dead_at(trace, member.get("g"), opens):
            continue
        for spell in group:
            if member.get("c") != COVER_CLASS[spell] or member.get("r") not in COVER_ROLES[spell]:
                continue
            last = max((when for when, who, used in casts if who == member.get("g") and used == spell and when < opens),
                       default=None)
            if last is None or opens - last >= COVER_COOLDOWN_MS[spell]:
                return False
    return True


@functools.lru_cache(maxsize=1)
def burst_names() -> frozenset[str]:
    try:
        text = BURST_SOURCE.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return frozenset()
    body = re.search(r"burstCooldownNames\s*=\s*\{(.*?)\};", text, re.S)
    return frozenset(re.findall(r'"([^"]+)"', body.group(1))) - NOT_BURSTS if body else frozenset()


def guide_flank(trace: Trace) -> GuideLine:
    rule = (f"at most {FRONT_SHARE:.0%} of melee bot samples within {MELEE_NEAR:g} yd of her on the ground in her "
            f"front half")
    boss = boss_guid(trace)
    melee = bots(trace, ("melee",))
    if boss is None or not melee:
        return GuideLine("melee flank", "no melee bot or no boss", NONE, rule)
    windows = phase_windows(trace, "ground", "last")
    pos = Positions(trace, melee | {boss})
    front = total = 0
    for guid in melee:
        for row in pos.rows[guid]:
            her = pos.at(boss, row[0]) if inside(windows, row[0]) and row[4] > 0 else None
            if her is None or apart(her, row) > MELEE_NEAR:
                continue
            total += 1
            front += in_front(her, row)
    if not total:
        return GuideLine("melee flank", "no melee sample near her", NONE, rule)
    return GuideLine("melee flank", f"{front / total:.0%} of {total} in front", verdict(front <= FRONT_SHARE * total),
                     rule)


def check_costs(trace: Trace) -> dict[str, float]:
    """Guide check -> damage lost to it. `melee flank`: what each melee bot standing on her in her front half would
    have dealt more at its own rate behind her."""
    boss = boss_guid(trace)
    melee = bots(trace, ("melee",))
    ends = trace.of("end")
    if boss is None or not melee or not ends:
        return {}
    windows = phase_windows(trace, "ground", "last")
    pos = Positions(trace, melee | {boss})
    steps, _ = steps_of(trace, ends[-1]["t"])
    lost = 0.0
    for guid in melee:
        sides = {True: [0, 0], False: [0, 0]}
        for start, ms, dealt, target, moving, _ in steps.get(guid, []):
            if target != boss or moving or not inside(windows, start):
                continue
            her, here = pos.at(boss, start), pos.at(guid, start)
            if her and here and apart(her, here) <= MELEE_NEAR:
                side = sides[in_front(her, here)]
                side[0] += dealt
                side[1] += ms
        (front, front_ms), (behind, behind_ms) = sides[True], sides[False]
        if behind_ms >= RATE_MIN_MS:
            lost += max(0.0, front_ms * behind / behind_ms - front)
    return {"melee flank": lost}


def guide_free_flank(trace: Trace) -> GuideLine:
    tactic = "293 free flank"
    rule = (f"a free tank bot (sg.tank 2) on the ground casts nothing on her but Icy Grip's forced jump, and at most "
            f"{FRONT_SHARE:.0%} of its samples within {MELEE_NEAR:g} yd of her lie within {FREE_CONE_DEG:g} deg of her "
            f"facing, in her breath; not graded in the first {FLANK_SETTLE_MS // 1000} s of each ground phase nor for "
            f"{FLANK_GRIP_MS // 1000} s from each Icy Grip")
    boss = boss_guid(trace)
    tanks = {guid: spans for guid, spans in spans_of(trace, "sg.tank").items() if guid not in trace.humans}
    if boss is None or not any(value == "2" for spans in tanks.values() for value, _, _ in spans):
        return GuideLine(tactic, "no free tank bot", NONE, rule)
    ground = phase_windows(trace, "ground")
    skip = [(start, start + FLANK_SETTLE_MS) for start, _ in ground]
    skip += [(rec["t"], rec["t"] + FLANK_GRIP_MS) for rec in casts_of(trace, (ICY_GRIP,)) if rec.get("s") == boss]

    def graded(guid, when: int) -> bool:
        return inside(ground, when) and not inside(skip, when) and span_value(tanks, guid, when) == "2"

    pos = Positions(trace, set(tanks) | {boss})
    breathed = total = 0
    for guid in tanks:
        for row in pos.rows[guid]:
            her = pos.at(boss, row[0]) if row[4] > 0 and graded(guid, row[0]) else None
            if her is None or apart(her, row) > MELEE_NEAR:
                continue
            total += 1
            bearing = math.degrees(math.atan2(row[2] - her[2], row[1] - her[1]))
            breathed += bearing_off(bearing, math.degrees(her[3])) <= FREE_CONE_DEG
    cast = sum(1 for rec in trace.of("cast")
               if rec.get("tgt") == boss and rec.get("sp") != ICY_GRIP_JUMP and graded(rec.get("s"), rec["t"]))
    if not total and not cast:
        return GuideLine(tactic, "no free tank sample near her", NONE, rule)
    share = breathed / total if total else 0.0
    return GuideLine(tactic, f"{share:.0%} of {total} in her breath, {cast} cast(s) on her",
                     verdict(breathed <= FRONT_SHARE * total and not cast), rule)


def guide_last_flank(trace: Trace) -> GuideLine:
    tactic = "298 last flank"
    rule = (f"in the last phase a free tank bot (sg.tank 2) neither on its swap (sg.swap walk or taunt) nor hiding "
            f"from Mystic Buffet or waiting off a beacon for its tomb holds no T or M stand (sg.stand) and casts "
            f"nothing on her but Icy Grip's forced jump; its first {FREE_ROLE_GRACE_MS / 1000:g} s as the free tank "
            f"not graded")
    boss = boss_guid(trace)
    start = last_start(trace)
    if boss is None or start is None:
        return GuideLine(tactic, "no last phase", NONE, rule)
    free = [(guid, max(low, start), high) for guid, spans in spans_of(trace, "sg.tank").items()
            if guid not in trace.humans for value, low, high in spans if value == "2" and high > start]
    if not free:
        return GuideLine(tactic, "no last-phase free tank bot", NONE, rule)
    swaps = spans_of(trace, "sg.swap")
    hides = spans_of(trace, "sg.hide")
    stands = spans_of(trace, "sg.stand")

    def graded(guid, when: int) -> bool:
        hide = span_value(hides, guid, when)
        return (any(who == guid and low + FREE_ROLE_GRACE_MS <= when < high for who, low, high in free)
                and span_value(swaps, guid, when) not in ("walk", "taunt")
                and not hide.startswith("buffet ") and hide != FREE_WAIT)

    at_flank = wrong = 0
    for guid, low, high in free:
        for when in range(low, high, STAND_STEP_MS):
            if not graded(guid, when):
                continue
            value = span_value(stands, guid, when)
            at_flank += value == "F"
            wrong += value in ("T", "M", "M2")
    cast = sum(1 for rec in trace.of("cast")
               if rec.get("tgt") == boss and rec.get("sp") != ICY_GRIP_JUMP and graded(rec.get("s"), rec["t"]))
    if not at_flank and not wrong and not cast:
        return GuideLine(tactic, "no graded free tank stand", NONE, rule)
    step = STAND_STEP_MS / 1000
    return GuideLine(tactic, f"{at_flank * step:g} s at F, {wrong * step:g} s at T or M, {cast} cast(s) on her",
                     verdict(not wrong and not cast), rule)


def guide_tail_smash(trace: Trace) -> GuideLine:
    tactic = "131 tail smash"
    rule = "no Tail Smash hit on a bot"
    casts = casts_of(trace, (TAIL_SMASH,))
    if not casts:
        return GuideLine(tactic, "no Tail Smash", NONE, rule)
    roster = roster_guids(trace) - trace.humans
    hit = sum(1 for rec in trace.of("dmg") if rec.get("sp") == TAIL_SMASH and rec.get("d") in roster)
    return GuideLine(tactic, f"{hit} hit(s) over {len(casts)} cast(s)", verdict(not hit), rule)


def body_hits(trace: Trace) -> list[tuple[int, str, int]]:
    """`(t, kind, bot)` per Tail Smash, Cleave or Frost Breath of hers hitting a non-tank bot."""
    boss = boss_guid(trace)
    roster = roster_guids(trace) - trace.humans
    return [(rec["t"], HIT_KINDS[rec["sp"]], rec["d"]) for rec in trace.of("dmg")
            if rec.get("sp") in HIT_KINDS and rec.get("s") == boss and rec.get("d") in roster
            and trace.roles.get(rec["d"]) != "tank"]


def guide_front_hits(trace: Trace) -> GuideLine:
    rule = ("no Cleave or Frost Breath of hers hits a non-tank bot while an untombed tank, bot or player, lives; "
            "hits with none left are counted apart")
    boss = boss_guid(trace)
    if boss is None or not any(rec.get("s") == boss for rec in casts_of(trace, (CLEAVE, *FROST_BREATH))):
        return GuideLine("front hits", "no Cleave or Frost Breath", NONE, rule)
    tanks = {guid for guid in roster_guids(trace) if trace.roles.get(guid) == "tank"}
    tombs = aura_windows(trace, (ICE_TOMB,))
    dead = dead_windows(trace, tanks)

    def tank_up(when: int) -> bool:
        return any(not held_at(tombs, guid, when) and not any(start <= when < back for start, back in dead[guid])
                   for guid in tanks)

    kinds: collections.Counter = collections.Counter()
    loose = 0
    for when, kind, _ in body_hits(trace):
        if kind == "tail":
            continue
        if tank_up(when):
            kinds[kind] += 1
        else:
            loose += 1
    value = f"{kinds['cleave']} Cleave, {kinds['breath']} Frost Breath"
    if loose:
        value += f"; {loose} with no tank up"
    return GuideLine("front hits", value, verdict(not kinds["cleave"] and not kinds["breath"]), rule)


def guide_cold_step(trace: Trace) -> GuideLine:
    rule = f"the holder stands {COLD_REACH:g}-{COLD_STEP_MAX:g} yd from her as each Blistering Cold lands"
    boss = boss_guid(trace)
    rows = cold_rows(trace)
    if boss is None or not rows:
        return GuideLine("cold step", "no Blistering Cold", NONE, rule)
    tanks = spans_of(trace, "sg.tank")
    pos = Positions(trace, set(tanks) | {boss})
    gaps = []
    for row in rows:
        holder = holder_at(tanks, row["land"])
        me = pos.at(holder, row["land"]) if holder is not None else None
        her = pos.at(boss, row["land"])
        if me and her:
            gaps.append(apart(me, her))
    if not gaps:
        return GuideLine("cold step", "no holder sample at a landing", NONE, rule)
    return GuideLine("cold step", ", ".join(f"{gap:.1f}" for gap in gaps) + " yd",
                     verdict(all(COLD_REACH <= gap <= COLD_STEP_MAX for gap in gaps)), rule)


def guide_cold_drift(trace: Trace) -> GuideLine:
    rule = (f"she moves at most {COLD_DRIFT:g} yd from a Blistering Cold's cast to {COLD_SETTLE_MS // 1000} s after "
            f"it lands, her chase to the holder's 27 yd step out")
    boss = boss_guid(trace)
    rows = cold_rows(trace)
    if boss is None or not rows:
        return GuideLine("cold drift", "no Blistering Cold", NONE, rule)
    pos = Positions(trace, {boss})
    drifts = []
    for row in rows:
        origin = pos.at(boss, row["start"])
        if origin is None:
            continue
        later = [her for her in pos.rows[boss] if row["start"] <= her[0] <= row["land"] + COLD_SETTLE_MS]
        drifts.append(max((apart(her, origin) for her in later), default=0.0))
    if not drifts:
        return GuideLine("cold drift", "no boss sample", NONE, rule)
    return GuideLine("cold drift", f"worst {max(drifts):.1f} yd over {len(drifts)}", verdict(max(drifts) <= COLD_DRIFT),
                     rule)


def guide_cold_hits(trace: Trace) -> GuideLine:
    rule = "no Blistering Cold hit on a bot"
    rows = cold_rows(trace)
    if not rows:
        return GuideLine("cold hits", "no Blistering Cold", NONE, rule)
    hit = sum(count for row in rows for guid, count in row["hit"].items() if guid not in trace.humans)
    return GuideLine("cold hits", f"{hit} over {len(rows)} cast(s)", verdict(not hit), rule)


def chilled_line(tactic: str, peaks: dict[int, int], limit: int, rule: str, trace: Trace) -> GuideLine:
    if not peaks:
        return GuideLine(tactic, "no stack on a bot", NONE, rule)
    worst = max(peaks, key=lambda guid: (peaks[guid], trace.name(guid)))
    return GuideLine(tactic, f"worst {peaks[worst]} ({trace.name(worst)})", verdict(peaks[worst] <= limit), rule)


def chilled_bots(trace: Trace) -> set[int]:
    return bots(trace, ("melee", "ranged", "heal"))


def guide_chilled_ground(trace: Trace) -> GuideLine:
    start = last_start(trace)
    stop = start if start is not None else icc.pull_end(trace)
    others = chilled_bots(trace)
    peaks = {guid: count for guid, count in peak_stacks(trace, (CHILLED_TO_THE_BONE,), 0, stop).items()
             if guid in others}
    return chilled_line("chilled ground", peaks, CHILLED_GROUND_PEAK,
                        f"no non-tank bot past {CHILLED_GROUND_PEAK} Chilled to the Bone before the last phase", trace)


def guide_chilled_reset(trace: Trace) -> GuideLine:
    rule = f"no non-tank bot carries more than {CHILLED_RESET_PEAK} Chilled to the Bone into the last phase"
    start = last_start(trace)
    if start is None:
        return GuideLine("chilled reset", "no last phase", NONE, rule)
    levels = stack_levels(trace, (CHILLED_TO_THE_BONE,))
    held = {guid: level_at(levels, guid, start) for guid in chilled_bots(trace)}
    return chilled_line("chilled reset", held, CHILLED_RESET_PEAK, rule, trace)


def guide_chilled_last(trace: Trace) -> GuideLine:
    rule = f"no non-tank bot past {CHILLED_LAST_PEAK} Chilled to the Bone in the last phase"
    start = last_start(trace)
    if start is None:
        return GuideLine("chilled last", "no last phase", NONE, rule)
    others = chilled_bots(trace)
    peaks = {guid: count for guid, count in
             peak_stacks(trace, (CHILLED_TO_THE_BONE,), start, icc.pull_end(trace)).items() if guid in others}
    return chilled_line("chilled last", peaks, CHILLED_LAST_PEAK, rule, trace)


def guide_cloak(trace: Trace) -> GuideLine:
    tactic = "249 cloak"
    rule = (f"a rogue bot reaching its Chilled to the Bone stop ({CHILLED_GROUND_STOP} on the ground, "
            f"{CHILLED_RESET_STOP} from her {CHILLED_RESET_HP:g}%, {CHILLED_LAST_STOP} in the last phase) casts Cloak "
            f"of Shadows within {CLOAK_WITHIN_MS // 1000} s, graded where it cast none in the "
            f"{CLOAK_COOLDOWN_MS // 1000} s before")
    kind = classes(trace)
    rogues = {guid for guid in bots(trace, ("melee",)) if kind.get(guid) == CLASS_ROGUE}
    if not rogues:
        return GuideLine(tactic, "no rogue bot", NONE, rule)
    boss = boss_guid(trace)
    health = Positions(trace, {boss}) if boss is not None else None
    last = phase_windows(trace, "last")

    def stop_at(when: int) -> int:
        if inside(last, when):
            return CHILLED_LAST_STOP
        her = health.at(boss, when) if health else None
        return CHILLED_RESET_STOP if her and 0 < her[4] <= CHILLED_RESET_HP else CHILLED_GROUND_STOP

    cloaks = [(rec["t"], rec.get("s")) for rec in casts_of(trace, (CLOAK_OF_SHADOWS,))]
    levels = stack_levels(trace, (CHILLED_TO_THE_BONE,))
    graded = met = 0
    for guid in rogues:
        below = True
        for when, level in levels.get(guid, []):
            reached = level >= stop_at(when)
            if reached and below and not any(
                    who == guid and when - CLOAK_COOLDOWN_MS < at < when for at, who in cloaks):
                graded += 1
                met += any(who == guid and when <= at <= when + CLOAK_WITHIN_MS for at, who in cloaks)
            below = not reached
    if not graded:
        return GuideLine(tactic, f"no rogue bot reached its stop with Cloak ready, {len(cloaks)} cast(s)", NONE, rule)
    return GuideLine(tactic, f"{met} of {graded} stop(s)", verdict(met == graded), rule)


def guide_unchained_ground(trace: Trace) -> GuideLine:
    rule = f"no bot carrier past {UNCHAINED_HOLD_STACKS} Instability before the last phase"
    start = last_start(trace)
    stop = start if start is not None else icc.pull_end(trace)
    roster = bots(trace, ("tank", "heal", "melee", "ranged"))
    carriers = {row["carrier"] for row in unchained_rows(trace) if row["start"] < stop and row["carrier"] in roster}
    if not carriers:
        return GuideLine("unchained hold", "no bot carried it before the last phase", NONE, rule)
    peaks = {guid: count for guid, count in peak_stacks(trace, (INSTABILITY,), 0, stop).items() if guid in carriers}
    if not peaks:
        return GuideLine("unchained hold", f"no Instability over {len(carriers)} carrier(s)", PASS, rule)
    worst = max(peaks, key=lambda guid: (peaks[guid], trace.name(guid)))
    return GuideLine("unchained hold", f"worst {peaks[worst]} ({trace.name(worst)}) over {len(carriers)} carrier(s)",
                     verdict(peaks[worst] <= UNCHAINED_HOLD_STACKS), rule)


def free_start(trace: Trace) -> int | None:
    start = last_start(trace)
    boss = boss_guid(trace)
    if start is None or boss is None:
        return None
    pos = Positions(trace, {boss})
    return next((her[0] for her in pos.rows[boss] if her[0] >= start and 0 < her[4] < FREE_CAST_PCT), None)


def classes(trace: Trace) -> dict[int, int]:
    return {member.get("g"): member.get("c") for member in trace.header.get("roster", [])}


def guide_unchained_last(trace: Trace) -> GuideLine:
    tactic = "244 unchained last"
    rule = (f"in the last phase above {FREE_CAST_PCT:g}% of her health a healer bot carrier holds at most "
            f"{UNCHAINED_HEALER_STACKS} Instability, another bot {UNCHAINED_LAST_STACKS}, on heroic none, from "
            f"{IN_FLIGHT_MS / 1000:g} s after the phase or its Unchained Magic began; on normal some carrier stacks "
            f"once one held it {FREE_CAST_MIN_MS // 1000} s or more there without its own Divine Shield or Ice Block")
    start = last_start(trace)
    if start is None:
        return GuideLine(tactic, "no last phase", NONE, rule)
    stop = free_start(trace) or icc.pull_end(trace)
    roster = bots(trace, ("tank", "heal", "melee", "ranged"))
    rows = [row for row in unchained_rows(trace)
            if row["stop"] >= start and row["start"] < stop and row["carrier"] in roster]
    carriers = {row["carrier"] for row in rows}
    if not carriers:
        return GuideLine(tactic, "no bot carried it", NONE, rule)
    held = [(row["carrier"], max(start, row["start"]) + IN_FLIGHT_MS, min(row["stop"] + MERGE_GAP_MS, stop))
            for row in rows]
    peaks: dict[int, int] = {}
    for rec in trace.of("aura"):
        if rec.get("sp") == INSTABILITY and not rec.get("r") and any(
                guid == rec.get("d") and low < rec["t"] <= high for guid, low, high in held):
            peaks[rec["d"]] = max(peaks.get(rec["d"], 0), rec.get("st") or 1)
    if trace.header.get("diff") in HEROIC:
        healing = {guid: count for guid, count in peaks.items() if trace.roles.get(guid) == "heal"}
        value = f"{len(peaks)} of {len(carriers)} carrier(s) stacked"
        if healing:
            value += f", {len(healing)} healer(s) to {max(healing.values())}"
        return GuideLine(tactic, value, verdict(len(healing) == len(peaks)
                                                and max(healing.values(), default=0) <= UNCHAINED_HEALER_STACKS), rule)
    if not peaks:
        purges = [(rec["t"], rec.get("s")) for rec in casts_of(trace, (DIVINE_SHIELD, ICE_BLOCK))]
        silent = any(high - low >= FREE_CAST_MIN_MS
                     and not any(who == guid and low - IN_FLIGHT_MS <= at <= high for at, who in purges)
                     for guid, low, high in held)
        return GuideLine(tactic, f"no Instability over {len(carriers)} carrier(s)", verdict(not silent), rule)
    worst = max(peaks, key=lambda guid: (peaks[guid], trace.name(guid)))
    held_to = {guid: UNCHAINED_HEALER_STACKS if trace.roles.get(guid) == "heal" else UNCHAINED_LAST_STACKS
               for guid in peaks}
    return GuideLine(tactic, f"worst {peaks[worst]} ({trace.name(worst)}) over {len(carriers)} carrier(s)",
                     verdict(all(count <= held_to[guid] for guid, count in peaks.items())), rule)


def guide_purge(trace: Trace) -> GuideLine:
    tactic = "244 purge"
    rule = (f"a holy paladin or mage bot's first last-phase Unchained Magic above {FREE_CAST_PCT:g}% of her health "
            f"meets its own Divine Shield or Ice Block within {PURGE_WITHIN_MS // 1000} s; not graded where it cast "
            f"either in the {PURGE_COOLDOWN_MS // 60000} min before, or was beaconed or tombed as it began")
    start = last_start(trace)
    if start is None:
        return GuideLine(tactic, "no last phase", NONE, rule)
    stop = free_start(trace) or icc.pull_end(trace)
    kind = classes(trace)
    eligible = {guid for guid in bots(trace, ("heal", "ranged"))
                if kind.get(guid) == CLASS_MAGE or (kind.get(guid) == CLASS_PALADIN and trace.roles.get(guid) == "heal")}
    firsts: dict[int, int] = {}
    for row in sorted(unchained_rows(trace), key=lambda row: row["start"]):
        begin = max(start, row["start"])
        if row["carrier"] in eligible and row["stop"] > start and begin < stop:
            firsts.setdefault(row["carrier"], begin)
    if not firsts:
        return GuideLine(tactic, "no holy paladin or mage bot carried it", NONE, rule)
    casts = [(rec["t"], rec.get("s")) for rec in casts_of(trace, (DIVINE_SHIELD, ICE_BLOCK))]
    marked = aura_windows(trace, (FROST_BEACON, ICE_TOMB))
    graded = met = 0
    for guid, begin in firsts.items():
        if held_at(marked, guid, begin) or any(
                who == guid and begin - PURGE_COOLDOWN_MS < when < begin for when, who in casts):
            continue
        graded += 1
        met += any(who == guid and begin <= when <= begin + PURGE_WITHIN_MS for when, who in casts)
    if not graded:
        return GuideLine(tactic, f"none of {len(firsts)} carrier(s) graded", NONE, rule)
    return GuideLine(tactic, f"{met} of {graded}", verdict(met == graded), rule)


def grip_stops(trace: Trace) -> list[tuple[int, int]]:
    """Heroic: when the last phase's carriers stop casting for an Icy Grip, from before its earliest time to its
    Blistering Cold's landing."""
    start = last_start(trace)
    if start is None or trace.header.get("diff") not in HEROIC:
        return []
    out = []
    due = start + LAST_GRIP_FROM_MS
    for cold in cold_rows(trace):
        if cold["start"] >= start:
            out.append((due - LAST_GRIP_LEAD_MS, cold["land"]))
            due = cold["land"] + LAST_GRIP_AGAIN_MS
    return out + [(due - LAST_GRIP_LEAD_MS, due + LAST_GRIP_SPREAD_MS)]


def guide_grip_stop(trace: Trace) -> GuideLine:
    tactic = "432 grip stop"
    rule = (f"on heroic no bot gains Instability from {(LAST_GRIP_LEAD_MS - IN_FLIGHT_MS) / 1000:g} s before a "
            f"last-phase Icy Grip under {FREE_CAST_PCT:g}% of her health until its Blistering Cold lands, a save on "
            f"the holder aside")
    start = last_start(trace)
    boss = boss_guid(trace)
    if start is None or boss is None or trace.header.get("diff") not in HEROIC:
        return GuideLine(tactic, "no heroic last phase", NONE, rule)
    pos = Positions(trace, {boss})
    grips = [(cold["start"] - GRIP_BEFORE_COLD_MS, cold["land"]) for cold in cold_rows(trace)
             if cold["start"] >= start and 0 < pos.at(boss, cold["start"])[4] < FREE_CAST_PCT]
    if not grips:
        return GuideLine(tactic, f"no Icy Grip under {FREE_CAST_PCT:g}%", NONE, rule)
    roster = bots(trace, ("tank", "heal", "melee", "ranged"))
    tanks = spans_of(trace, "sg.tank")
    saves = [(at, who) for at, who, _, target in external_casts(trace) if target == holder_at(tanks, at)]
    casts = sum(1 for rec in trace.of("aura")
                if rec.get("sp") == INSTABILITY and not rec.get("r") and rec.get("d") in roster
                and any(grip - LAST_GRIP_LEAD_MS + IN_FLIGHT_MS <= rec["t"] <= land for grip, land in grips)
                and not any(who == rec["d"] and abs(rec["t"] - at) <= IN_FLIGHT_MS for at, who in saves))
    return GuideLine(tactic, f"{casts} cast(s) over {len(grips)} grip(s)", verdict(not casts), rule)


def guide_free_cast(trace: Trace) -> GuideLine:
    tactic = "244 free cast"
    rule = (f"under {FREE_CAST_PCT:g}% of her health in the last phase, each bot carrying Unchained Magic for "
            f"{FREE_CAST_MIN_MS // 1000} s or more gains Instability there: it casts freely, on heroic outside the "
            f"stop for an Icy Grip")
    free = free_start(trace)
    if free is None:
        return GuideLine(tactic, f"she never read under {FREE_CAST_PCT:g}% in the last phase", NONE, rule)
    roster = bots(trace, ("tank", "heal", "melee", "ranged"))
    stops = grip_stops(trace)
    rows = []
    for row in unchained_rows(trace):
        low, high = max(free, row["start"]), row["stop"]
        stopped = sum(max(min(high, until) - max(low, at), 0) for at, until in stops)
        if row["carrier"] in roster and high - low - stopped >= FREE_CAST_MIN_MS:
            rows.append((row["carrier"], low, high))
    if not rows:
        return GuideLine(tactic, "no bot carried it there", NONE, rule)
    stacks = [(rec["d"], rec["t"]) for rec in trace.of("aura") if rec.get("sp") == INSTABILITY and not rec.get("r")]
    cast = sum(1 for guid, low, high in rows if any(who == guid and low <= when <= high for who, when in stacks))
    return GuideLine(tactic, f"{cast} of {len(rows)} carrier(s) cast", verdict(cast == len(rows)), rule)


def guide_backlash(trace: Trace) -> GuideLine:
    rule = "no Backlash on a player carrying nothing"
    rows = unchained_rows(trace)
    if not rows:
        return GuideLine("backlash", "no Unchained Magic", NONE, rule)
    phases = collections.Counter(hit.phase for hit in splash_rows(trace))
    total = sum(phases.values())
    return GuideLine("backlash", f"{total} hit(s)" + (f": {counted(phases)}" if total else ""), verdict(not total),
                     rule)


def guide_opening(trace: Trace) -> GuideLine:
    rule = f"a tank is her victim within {OPENING_TANK_MS // 1000} s of the pull"
    boss = boss_guid(trace)
    tanks = {guid for guid in roster_guids(trace) if trace.roles.get(guid) == "tank"}
    for rec in trace.of("snap"):
        if rec["t"] < 0:
            continue
        row = next((row for row in rec.get("u", []) if row[0] == boss and len(row) > 7), None)
        if row and row[7] in tanks:
            return GuideLine("opening", f"{trace.name(row[7])} at {clock(rec['t'])}",
                             verdict(rec["t"] <= OPENING_TANK_MS), rule)
    return GuideLine("opening", "no tank ever held her", FAIL if boss else NONE, rule)


def guide_first_swing(trace: Trace) -> GuideLine:
    rule = "her first melee swing on a player after the pull lands on a tank"
    boss = boss_guid(trace)
    roster = roster_guids(trace)
    first = min((rec for rec in trace.of("dmg")
                 if boss and rec.get("s") == boss and not rec.get("sp") and rec.get("d") in roster and rec["t"] >= 0),
                key=lambda rec: rec["t"], default=None)
    if first is None:
        return GuideLine("first swing", "no swing", NONE, rule)
    return GuideLine("first swing", f"{trace.name(first['d'])} at {clock(first['t'])}",
                     verdict(trace.roles.get(first["d"]) == "tank"), rule)


def guide_fly_in(trace: Trace) -> GuideLine:
    rule = (f"each tank carries a HoT or shield from her fly-in into the pull: a tick or absorb of "
            f"{', '.join(sorted(FLY_IN_SPELLS))} in its first {FLY_IN_TICK_MS / 1000:g} s, none cast on it since")
    tanks = {guid for guid in roster_guids(trace) if trace.roles.get(guid) == "tank"}
    if not tanks:
        return GuideLine("fly-in hots", "no tank", NONE, rule)
    casts = [(rec["t"], rec.get("tgt"), trace.spells.get(rec.get("sp"), "")) for rec in trace.of("cast")
             if 0 <= rec["t"] <= FLY_IN_TICK_MS]
    carried = set()
    for rec in trace.of("heal", "abs"):
        name = trace.spells.get(rec.get("sp"), "")
        if (rec.get("d") in tanks and 0 <= rec["t"] <= FLY_IN_TICK_MS and name in FLY_IN_SPELLS
                and not any(target == rec["d"] and spell == name and when <= rec["t"] for when, target, spell in casts)):
            carried.add(rec["d"])
    return GuideLine("fly-in hots", f"{len(carried)} of {len(tanks)} tank(s)", verdict(len(carried) == len(tanks)),
                     rule)


def holder_at(tanks: dict[int, list[tuple[str, int, int]]], when: int) -> int | None:
    return next((guid for guid, spans in tanks.items()
                 if any(value == "1" and start <= when < stop for value, start, stop in spans)), None)


def held_at(windows: list[tuple[int, int, int]], guid, when: int) -> bool:
    return any(who == guid and start <= when < stop for who, start, stop in windows)


def spell_ids(trace: Trace, names) -> set[int]:
    return {spell for spell, name in trace.spells.items() if name in names}


def ground_colds(trace: Trace) -> list[int]:
    ground = phase_windows(trace, "ground")
    return [row["land"] for row in cold_rows(trace) if inside(ground, row["land"])]


def first_landing(trace: Trace) -> int | None:
    steps = icc.phase_steps(trace)
    return next((start for (before, _, _), (phase, start, _) in zip(steps, steps[1:])
                 if before == "air" and phase == "ground"), None)


def covered_colds(trace: Trace) -> list[tuple[int, int]]:
    """`(land, holder)` per ground Blistering Cold whose holder is owed cover: each before her first landing, a later
    one only where he drops under LATER_COLD_PCT round it."""
    tanks = spans_of(trace, "sg.tank")
    landing = first_landing(trace)
    pos = Positions(trace, set(tanks))
    out = []
    for land in ground_colds(trace):
        holder = holder_at(tanks, land)
        if holder is None:
            continue
        samples = [pos.at(holder, when)
                   for when in range(land - COLD_LEAD_MS, land + LATER_COLD_AFTER_MS + 1, STAND_STEP_MS)]
        if landing is None or land < landing or any(row and 0 < row[4] < LATER_COLD_PCT for row in samples):
            out.append((land, holder))
    return out


def guide_cold_button(trace: Trace) -> GuideLine:
    rule = (f"the bot holder casts a tank button from {COLD_LEAD_MS / 1000:g} s before each ground Blistering Cold "
            f"before her first landing lands to {COLD_AFTER_MS / 1000:g} s after, or sg.defensive notes one still "
            f"running there (covered), and at a later one that finds him under {LATER_COLD_PCT:g}%; not graded where "
            f"his ladder noted none ready and offered no button")
    lands = [(land, holder) for land, holder in covered_colds(trace) if holder not in trace.humans]
    if not lands:
        return GuideLine("cold button", "no such Cold on a bot holder", NONE, rule)
    casts = casts_named(trace, TANK_BUTTONS)
    ladder = spans_of(trace, "sg.defensive")
    graded = met = 0
    for land, holder in lands:
        low, high = land - COLD_LEAD_MS - SNAP_SLACK_MS, land + COLD_AFTER_MS
        noted = {value for value, start, stop in ladder.get(holder, []) if start <= high and stop >= low}
        cast = any(who == holder and low <= when <= high for when, who, _ in casts)
        if not cast and DEFENSIVE_NONE in noted and not noted - {DEFENSIVE_NONE, DEFENSIVE_OFF}:
            continue
        graded += 1
        met += cast or DEFENSIVE_COVERED in noted
    excused = len(lands) - graded
    if not graded:
        return GuideLine("cold button", f"no button ready at {excused} landing(s)", NONE, rule)
    value = f"{met} of {graded}" + (f", {excused} with no button ready" if excused else "")
    return GuideLine("cold button", value, verdict(met == graded), rule)


def guide_cold_healers(trace: Trace) -> GuideLine:
    rule = (f"every living healer bot carrying no Unchained Magic stands within {HOLDER_REACH:g} yd of the holder "
            f"as each Blistering Cold lands")
    tanks = spans_of(trace, "sg.tank")
    healers = bots(trace, ("heal",))
    rows = cold_rows(trace)
    if not rows or not healers:
        return GuideLine("cold healers", "no Blistering Cold or no healer bot", NONE, rule)
    pos = Positions(trace, healers | set(tanks))
    busy = aura_windows(trace, (UNCHAINED_MAGIC, ICE_TOMB))
    near = graded = 0
    for row in rows:
        holder = holder_at(tanks, row["land"])
        me = pos.at(holder, row["land"]) if holder is not None else None
        if not me:
            continue
        for guid in healers:
            spot = pos.at(guid, row["land"])
            if not spot or spot[4] <= 0 or held_at(busy, guid, row["land"]):
                continue
            graded += 1
            near += apart(spot, me) <= HOLDER_REACH
    if not graded:
        return GuideLine("cold healers", "no healer sample at a landing", NONE, rule)
    return GuideLine("cold healers", f"{near} of {graded} over {len(rows)} cast(s)", verdict(near == graded), rule)


def guide_cold_aura(trace: Trace) -> GuideLine:
    rule = "the holder carries a Frost Resistance Aura as each Blistering Cold lands, once a bot raised one"
    windows = aura_windows(trace, spell_ids(trace, (FROST_RESISTANCE_AURA,)))
    if not windows:
        return GuideLine("cold aura", "no Frost Resistance Aura", NONE, rule)
    tanks = spans_of(trace, "sg.tank")
    lands = [(row["land"], holder_at(tanks, row["land"])) for row in cold_rows(trace)]
    lands = [(land, holder) for land, holder in lands if holder is not None]
    if not lands:
        return GuideLine("cold aura", "no Blistering Cold on a holder", NONE, rule)
    held = sum(1 for land, holder in lands if held_at(windows, holder, land))
    return GuideLine("cold aura", f"{held} of {len(lands)}", verdict(held == len(lands)), rule)


def no_external_ready(trace: Trace, casts: list[tuple[int, int, int, int]], opens: int) -> bool:
    """Whether every living healer bot free of Unchained Magic and tombs as `opens` had its external
    on cooldown, a priest's being whichever of its two it cast."""
    busy = {player for player, start, stop in aura_windows(trace, (UNCHAINED_MAGIC, ICE_TOMB)) if start <= opens < stop}
    for member in trace.header.get("roster", []):
        guid = member.get("g")
        spells = EXTERNAL_CLASS.get(member.get("c"), ())
        if member.get("h") or member.get("r") != "heal" or not spells or guid in busy or dead_at(trace, guid, opens):
            continue
        used = max(((when, spell) for when, who, spell, _ in casts if who == guid and spell in spells and when < opens),
                   default=None)
        if used is None or opens - used[0] >= EXTERNAL_COOLDOWN_MS[used[1]]:
            return False
    return True


def guide_cold_cover(trace: Trace) -> GuideLine:
    rule = (f"Pain Suppression, Guardian Spirit or Hand of Sacrifice goes on or holds on the holder from "
            f"{COLD_LEAD_MS / 1000:g} s before each ground Blistering Cold before her first landing lands to "
            f"{COLD_AFTER_MS / 1000:g} s after, at a later one that finds him under {LATER_COLD_PCT:g}%, and within "
            f"{FIRST_LANDING_MS // 1000} s of her first landing; not graded where every living healer bot free of "
            f"Unchained Magic and tombs had its own on cooldown")
    windows = [(land - COLD_LEAD_MS - SNAP_SLACK_MS, land + COLD_AFTER_MS) for land, _ in covered_colds(trace)]
    landing = first_landing(trace)
    if landing is not None:
        windows.append((landing, landing + FIRST_LANDING_MS))
    tanks = spans_of(trace, "sg.tank")
    windows = [(low, high, {guid for guid, spans in tanks.items()
                            for value, start, stop in spans if value == "1" and start <= high and stop >= low})
               for low, high in sorted(windows)]
    windows = [window for window in windows if window[2]]
    if not windows:
        return GuideLine("cold cover", "no such Cold and no landing", NONE, rule)
    roster = roster_guids(trace)
    casts = sorted((rec["t"], rec["s"], rec["sp"], rec.get("tgt")) for rec in trace.of("cast")
                   if rec.get("sp") in EXTERNALS and rec.get("s") in roster)
    held = aura_windows(trace, EXTERNALS)
    graded = met = 0
    for low, high, holders in windows:
        covered = (any(target in holders and low <= when <= high for when, _, _, target in casts)
                   or any(who in holders and start <= high and stop >= low for who, start, stop in held))
        if not covered and no_external_ready(trace, casts, low):
            continue
        graded += 1
        met += covered
    excused = len(windows) - graded
    if not graded:
        return GuideLine("cold cover", f"no external ready at {excused} window(s)", NONE, rule)
    value = f"{met} of {graded} window(s)" + (f", {excused} with no external ready" if excused else "")
    return GuideLine("cold cover", value, verdict(met == graded), rule)


def guide_grip_hots(trace: Trace) -> GuideLine:
    rule = (f"the holder carries a HoT or shield ({', '.join(sorted(FLY_IN_SPELLS))}) as each Icy Grip before the last "
            f"phase lands")
    boss = boss_guid(trace)
    start = last_start(trace)
    stop = start if start is not None else EVER[1]
    tanks = spans_of(trace, "sg.tank")
    grips = [(rec["t"], holder_at(tanks, rec["t"])) for rec in casts_of(trace, (ICY_GRIP,))
             if rec.get("s") == boss and rec["t"] < stop]
    grips = [(grip, holder) for grip, holder in grips if holder is not None]
    if not grips:
        return GuideLine("grip hots", "no Icy Grip on a holder", NONE, rule)
    windows = aura_windows(trace, spell_ids(trace, FLY_IN_SPELLS))
    loaded = sum(1 for grip, holder in grips if held_at(windows, holder, grip))
    return GuideLine("grip hots", f"{loaded} of {len(grips)} grip(s)", verdict(loaded == len(grips)), rule)


def guide_tomb_victim(trace: Trace) -> GuideLine:
    rule = "her melee lands on no tombed player while an untombed tank bot lives"
    boss = boss_guid(trace)
    tombs = aura_windows(trace, (ICE_TOMB,))
    if boss is None or not tombs:
        return GuideLine("tomb victim", "no tomb", NONE, rule)
    tanks = bots(trace, ("tank",))
    swings = [rec["t"] for rec in trace.of("dmg")
              if rec.get("s") == boss and not rec.get("sp") and held_at(tombs, rec.get("d"), rec["t"])]
    wrong = sum(1 for when in swings
                if any(not held_at(tombs, guid, when) and not dead_at(trace, guid, when) for guid in tanks))
    return GuideLine("tomb victim", f"{wrong} swing(s)", verdict(not wrong), rule)


def guide_unchained_grip(trace: Trace) -> GuideLine:
    rule = "heroic: no bot holds Instability as an Icy Grip lands before the last phase"
    if trace.header.get("diff") not in HEROIC:
        return GuideLine("unchained grip", "not heroic", NONE, rule)
    start = last_start(trace)
    stop = start if start is not None else EVER[1]
    boss = boss_guid(trace)
    grips = [rec["t"] for rec in casts_of(trace, (ICY_GRIP,)) if rec.get("s") == boss and rec["t"] < stop]
    if not grips:
        return GuideLine("unchained grip", "no Icy Grip", NONE, rule)
    roster = bots(trace, ("tank", "heal", "melee", "ranged"))
    unstable = [window for window in aura_windows(trace, (INSTABILITY,)) if window[0] in roster]
    caught = [sum(1 for _, low, high in unstable if low <= grip <= high) for grip in grips]
    return GuideLine("unchained grip", f"{joined([str(count) for count in caught], ', ')} unstable over "
                     f"{len(grips)} grip(s)", verdict(not any(caught)), rule)


def guide_air_covers(trace: Trace) -> GuideLine:
    rule = (f"each air phase's tombs land under Aura Mastery or Divine Sacrifice, cast up to "
            f"{COVER_LEAD_MS // 1000} s before; a set no living bot had either ready for is not graded")
    lands = tomb_landings(trace)
    sets = [land for land in (next((land for land in lands if start <= land < stop), None)
                              for start, stop in phase_windows(trace, "air")) if land is not None]
    if not sets:
        return GuideLine("air covers", "no air tomb", NONE, rule)
    casts = cover_casts(trace)
    covered = excused = 0
    for land in sets:
        if set(covers_near(casts, land)) & set(PALADIN_COVERS):
            covered += 1
        elif none_ready(trace, casts, PALADIN_COVERS, land):
            excused += 1
    graded = len(sets) - excused
    value = f"{covered} of {graded} tomb set(s)" + (f", {excused} with none ready" if excused else "")
    return GuideLine("air covers", value, verdict(covered == graded) if graded else NONE, rule)


def guide_last_covers(trace: Trace) -> GuideLine:
    rule = ("last phase: tomb 1 under AM or DS and Hymn, tomb 2 under Hymn, Blistering Colds 1 and 2 under AM or DS; "
            "a cover no bot had ready is not graded")
    start = last_start(trace)
    if start is None:
        return GuideLine("last covers", "no last phase", NONE, rule)
    needs = []
    for index, land in enumerate([land for land in tomb_landings(trace) if land >= start][:2], 1):
        needs.append((land, f"tomb {index}", ([PALADIN_COVERS] if index == 1 else []) + [HYMN_COVERS]))
    for index, land in enumerate([row["land"] for row in cold_rows(trace) if row["land"] >= start][:2], 1):
        needs.append((land, f"cold {index}", [PALADIN_COVERS]))
    if not needs:
        return GuideLine("last covers", "no tomb and no Blistering Cold", NONE, rule)
    casts = cover_casts(trace)
    parts = []
    ok = True
    graded = False
    for land, label, groups in sorted(needs):
        found = covers_near(casts, land)
        missed = [group for group in groups if not any(spell in found for spell in group)]
        excused = [group for group in missed if none_ready(trace, casts, group, land)]
        ok = ok and len(missed) == len(excused)
        graded = graded or len(excused) < len(groups)
        text = f"{label} " + ("+".join(COVER_NAMES[spell] for spell in found) or "-")
        if excused:
            names = ", ".join("/".join(COVER_NAMES[spell] for spell in group) for group in excused)
            text += f" (no {names} ready)"
        parts.append(text)
    return GuideLine("last covers", ", ".join(parts), verdict(ok) if graded else NONE, rule)


def guide_cover_deals(trace: Trace) -> GuideLine:
    rule = "each sg.raidcover deal is cast by its bot before the deal closes"
    deals = [(guid, RAID_COVERS[value], start, stop) for guid, spans in spans_of(trace, "sg.raidcover").items()
             for value, start, stop in spans if value in RAID_COVERS]
    if not deals:
        return GuideLine("cover deals", "nothing dealt", NONE, rule)
    casts = cover_casts(trace)
    cast = sum(1 for guid, spell, start, stop in deals
               if any(who == guid and used == spell and start <= when <= stop + COVER_LATE_MS
                      for when, who, used in casts))
    return GuideLine("cover deals", f"{cast} of {len(deals)} cast", verdict(cast == len(deals)), rule)


def guide_heroism(trace: Trace) -> GuideLine:
    rule = f"the first Bloodlust or Heroism goes out within {LUST_WITHIN_MS // 1000} s of the last phase"
    start = last_start(trace)
    roster = roster_guids(trace)
    lusts = sorted(rec["t"] for rec in trace.of("cast") if rec.get("sp") in LUSTS and rec.get("s") in roster)
    if not lusts:
        return GuideLine("heroism", "none cast", NONE if start is None else FAIL, rule)
    first = lusts[0]
    late = "" if start is None else f" ({(first - start) / 1000:+.1f}s from it)"
    ok = start is not None and start <= first <= start + LUST_WITHIN_MS
    return GuideLine("heroism", f"{clock(first)}{late}", verdict(ok), rule)


def air_tomb_counters(trace: Trace) -> set[str]:
    windows = phase_windows(trace, "air")
    pos = Positions(trace, {guid for guid, entry in trace.entries.items() if entry == ICE_TOMB_ENTRY})
    return {str(guid & 0xFFFFFFFF) for guid, rows in pos.rows.items() if rows and inside(windows, rows[0][0])}


def guide_cooldowns(trace: Trace) -> GuideLine:
    tactic = "299 cooldowns"
    rule = ("before the last phase a DPS bot casts a burst cooldown only while its sg.target names an air tomb, and "
            "some do once an air phase came")
    start = last_start(trace)
    stop = start if start is not None else icc.pull_end(trace)
    dps = bots(trace, ("melee", "ranged"))
    names = burst_names()
    tombs = air_tomb_counters(trace)
    targets = spans_of(trace, "sg.target")
    on_tomb = 0
    elsewhere = collections.Counter()
    for rec in trace.of("cast"):
        name = trace.spells.get(rec.get("sp"), "")
        if rec.get("s") not in dps or not 0 <= rec["t"] < stop or rec.get("tr") or name.lower() not in names:
            continue
        words = span_value(targets, rec["s"], rec["t"]).split()
        if len(words) > 1 and words[1] in tombs:
            on_tomb += 1
        else:
            elsewhere[name] += 1
    air = any(low < stop for low, _ in phase_windows(trace, "air"))
    if not on_tomb and not elsewhere and not air:
        return GuideLine(tactic, "no air phase and no burst cast", NONE, rule)
    value = f"{on_tomb} on air tombs, {sum(elsewhere.values())} elsewhere"
    return GuideLine(tactic, value + (f": {counted(elsewhere)}" if elsewhere else ""),
                     verdict(not elsewhere and (on_tomb or not air)), rule)


def air_blasts(trace: Trace) -> list[tuple[int, int, int]]:
    """`(start, stop, blast)` per air phase whose 4th Frost Bomb marker sg.bombs counted, `blast` that bomb's
    landing."""
    end = icc.pull_end(trace)
    marks = [(int(value), at) for value, at, _ in latch_spans(trace, "sg.bombs", end) if value.isdigit()]
    out = []
    for start, stop in phase_windows(trace, "air"):
        fourth = next((at for count, at in marks if count >= BOMB_MARKERS and start <= at < stop), None)
        if fourth is not None:
            out.append((start, stop, fourth + BOMB_LANDS_MS))
    return out


def blast_tombs(trace: Trace) -> list[tuple[int, int, int, list[tuple[int, int, float | None]]]]:
    """Per air phase with a 4th blast: `(start, stop, blast, tombs)`, `tombs` as `(guid, gone, health)` per air tomb
    first sampled before the blast, `health` its snapshot health at the blast, None for one gone before it."""
    pos = Positions(trace, {guid for guid, entry in trace.entries.items() if entry == ICE_TOMB_ENTRY})
    stays = tomb_stays(trace)
    inmates = Positions(trace, {guid for guid, *_ in stays})
    out = []
    for start, stop, blast in air_blasts(trace):
        tombs = []
        for guid, rows in sorted(pos.rows.items()):
            if not rows or not start <= rows[0][0] < blast:
                continue
            gone = tomb_gone(rows, stays, inmates)
            tombs.append((guid, gone, pos.at(guid, blast)[4] if gone >= blast - SNAP_SLACK_MS else None))
        out.append((start, stop, blast, tombs))
    return out


def guide_tomb_hold(trace: Trace) -> GuideLine:
    tactic = "359 hold"
    limit = AIR_FLOOR_PCT[trace.header.get("diff") in RAID_25] + TOMB_SLACK_PCT
    rule = (f"no air tomb breaks before its phase's 4th Frost Bomb lands, and each stands at {limit}% or less as it "
            f"lands")
    healths = []
    high = early = 0
    for *_, tombs in blast_tombs(trace):
        for _, _, health in tombs:
            if health is None:
                early += 1
            else:
                healths.append(health)
                high += health > limit
    if not healths and not early:
        return GuideLine(tactic, "no air tomb before a 4th blast", NONE, rule)
    value = f"{len(healths) - high} worn, {high} high, {early} broken before the 4th blast"
    if healths:
        value += f", median {statistics.median(healths):.0f}% at it"
    return GuideLine(tactic, value, verdict(not high and not early), rule)


class TombLife(NamedTuple):
    tomb: int
    landed: int
    gone: int
    over: int
    lead: int | None
    early: bool
    cut: bool
    stuck: int


def last_lives(trace: Trace) -> list[TombLife]:
    """Each last-phase tomb, landed and gone by its prisoner's Ice Tomb, else by its snapshots: how long it stood over
    its floor, how long before the next landing it broke, whether its prisoner asphyxiated or died first (`early`),
    whether the pull ended on it (`cut`), and the bots hiding behind it with Mystic Buffet as it went."""
    tombs = last_tombs(trace)
    end = icc.pull_end(trace)
    pos = Positions(trace, {guid for _, guid, _, _ in tombs})
    prisoners = last_prisoners(trace, tombs)
    stays = aura_windows(trace, (ICE_TOMB,))
    choked = {(player, start) for player, start, _ in aura_windows(trace, (ASPHYXIATION,))}
    deaths = death_records(trace)
    hides = spans_of(trace, "sg.hide")
    levels = stack_levels(trace, MYSTIC_BUFFET)
    lives = []
    for seen, guid, _, _ in tombs:
        landed, gone = seen, pos.rows[guid][-1][0]
        prisoner = prisoners.get(guid)
        stay = next(((start, stop) for who, start, stop in stays
                     if who == prisoner and abs(start - seen) <= PRISONER_LANDED_MS), None)
        if stay:
            landed = stay[0]
            gone = stay[1] if abs(stay[1] - gone) <= TOMB_GONE_MS else gone
        early = (any(player == prisoner and landed <= start <= gone for player, start in choked)
                 or any(rec.get("g") == prisoner and landed <= rec["t"] <= gone + TOMB_GONE_MS for rec in deaths))
        wanted = f"buffet {guid & 0xFFFFFFFF}"
        stuck = sum(1 for bot, spans in hides.items()
                    if bot not in trace.humans and level_at(levels, bot, gone) > 0
                    and any(value == wanted and at <= gone <= until for value, at, until in spans))
        floored = next((row[0] for row in pos.rows[guid] if row[4] <= TOMB_FLOOR_PCT), gone)
        lives.append(TombLife(guid, landed, gone, max(min(floored, gone) - landed, 0), None, early,
                              gone >= end - TOMB_GONE_MS, stuck))
    return [life._replace(lead=after.landed - life.gone) for life, after in zip(lives, lives[1:])] + lives[-1:]


def life_text(life: TombLife) -> str:
    text = f"{clock(life.landed)} {(life.gone - life.landed) / 1000:.1f}s, {life.over / 1000:.1f}s over"
    if life.lead is not None:
        text += f", {life.lead / 1000:+.1f}s to the next"
    return text + (f", {life.stuck} stuck" if life.stuck else "") + (", prisoner dying" if life.early else "")


def guide_old_tomb(trace: Trace) -> GuideLine:
    tactic = "388 old tomb"
    rule = (f"each last-phase tomb with another landing after it breaks {OLD_TOMB_LEAD_MS / 1000:g} s or more before "
            f"that landing, so its prisoner is off the spot; one whose prisoner asphyxiated or died first is not graded")
    lives = [life for life in last_lives(trace) if life.lead is not None and not life.early]
    if not lives:
        return GuideLine(tactic, "no last-phase tomb followed by another", NONE, rule)
    ready = sum(1 for life in lives if life.lead >= OLD_TOMB_LEAD_MS)
    middle = lambda values: statistics.median(values) / 1000
    return GuideLine(tactic, f"{ready} of {len(lives)} in time, {middle([life.lead for life in lives]):.1f} s "
                             f"before the next (worst {min(life.lead for life in lives) / 1000:.1f}), stood "
                             f"{middle([life.gone - life.landed for life in lives]):.1f} s, "
                             f"{middle([life.over for life in lives]):.1f} s over {TOMB_FLOOR_PCT}%",
                     verdict(ready == len(lives)), rule)


def hide_heals(trace: Trace) -> tuple[int, int, int, int]:
    """`(busy hiding, hiding, busy outside, outside)`: half seconds of a living healer bot standing still in the last
    phase, untombed and no Unchained Magic hold on it, in a Mystic Buffet hide or in none, and those of them with a cast
    or its first second running."""
    start = last_start(trace)
    healers = bots(trace, ("heal",))
    if start is None or not healers:
        return 0, 0, 0, 0
    pos = Positions(trace, healers)
    hides, unchained = spans_of(trace, "sg.hide"), spans_of(trace, "sg.unchained")
    tombed = aura_windows(trace, (ICE_TOMB,))
    casting: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("s") in healers and not rec.get("tr"):
            casting[rec["s"]].append((rec["t"], rec["t"] + max(rec.get("ct") or 0, HIDE_CAST_MS)))
    counts = [0, 0, 0, 0]
    for guid in healers:
        for when in range(start, icc.pull_end(trace), HIDE_SAMPLE_MS):
            me, before = pos.at(guid, when), pos.at(guid, when - HIDE_SAMPLE_MS)
            if (not me or me[4] <= 0 or me[0] > when or when - me[0] > TICK_MS or apart(me, before) > MOVING_YD
                    or held_at(tombed, guid, when) or "hold" in span_value(unchained, guid, when).split()):
                continue
            side = 0 if span_value(hides, guid, when).startswith("buffet ") else 2
            counts[side + 1] += 1
            counts[side] += any(begin <= when < until for begin, until in casting[guid])
    return counts[0], counts[1], counts[2], counts[3]


def guide_hide_heals(trace: Trace) -> GuideLine:
    tactic = "388 hide heals"
    rule = (f"standing in a last-phase Mystic Buffet hide the healer bots cast at least {HIDE_BUSY_SHARE:.0%} of what "
            f"they cast standing outside one, by the share of half seconds with a cast running")
    busy, hiding, free, outside = hide_heals(trace)
    if not hiding or not free:
        return GuideLine(tactic, "no healer bot sampled standing both in a hide and outside", NONE, rule)
    return GuideLine(tactic, f"casting {busy / hiding:.0%} of a hide, {free / outside:.0%} outside",
                     verdict(busy / hiding >= HIDE_BUSY_SHARE * free / outside), rule)


def guide_melee_wear(trace: Trace) -> GuideLine:
    tactic = "248 melee wear"
    floor = TOMB_FLOOR_PCT + TOMB_SLACK_PCT
    rule = (f"in the last phase a melee DPS bot waiting out Chilled to the Bone takes the newest tomb (sg.target wear) "
            f"while it stands over {floor}%: no chilled wait of {GATE_LONG_MS / 1000:g} s or more starts beside one")
    start = last_start(trace)
    if start is None:
        return GuideLine(tactic, "no last phase", NONE, rule)
    tombs = last_tombs(trace)
    pos = Positions(trace, {guid for _, guid, _, _ in tombs})
    melee = bots(trace, ("melee",))
    wears = waits = 0
    for guid, spans in spans_of(trace, "sg.target").items():
        if guid not in melee:
            continue
        for value, begin, until in spans:
            if begin < start:
                continue
            if value.startswith("wear "):
                wears += 1
                continue
            newest = next((tomb for landed, tomb, _, _ in reversed(tombs) if landed <= begin), None)
            row = pos.at(newest, begin) if newest is not None else None
            waits += (value == "chilled" and until - begin >= GATE_LONG_MS and row is not None
                      and begin - row[0] <= TOMB_GONE_MS and row[4] > floor)
    if not wears and not waits:
        return GuideLine(tactic, "no last-phase wear or chilled wait beside a tomb", NONE, rule)
    return GuideLine(tactic, f"{wears} wear pick(s), {waits} chilled wait(s) beside a tomb over its floor",
                     verdict(not waits), rule)


def guide_asphyxiation(trace: Trace) -> GuideLine:
    rule = (f"no player takes more than {ASPHYXIATION_TICKS} Asphyxiation ticks in one tomb, the first coming about as "
            f"the air phase's last bomb lands")
    stays = tomb_stays(trace)
    if not stays:
        return GuideLine("asphyxiation", "no tomb", NONE, rule)
    windows = phase_windows(trace, "air")
    air = sum(ticks for _, tombed, _, ticks in stays if inside(windows, tombed))
    total = sum(ticks for *_, ticks in stays)
    worst = max(ticks for *_, ticks in stays)
    return GuideLine("asphyxiation", f"worst {worst} over {len(stays)} tomb(s), air {air}, ground {total - air}",
                     verdict(worst <= ASPHYXIATION_TICKS), rule)


def lost_guards(trace: Trace) -> tuple[list[tuple[int, int, int]], int]:
    """`(prisoner, t, s it still had)` per bot in an Ice Tomb whose shield against Frost (69700) went before the tomb
    broke or its Asphyxiation began, and how many bot prisoners had the shield."""
    guards = aura_windows(trace, (ICE_GUARD,))
    choked = [(rec.get("s"), rec["t"]) for rec in casts_of(trace, (ASPHYXIATION,))]
    choked += [(who, start) for who, start, _ in aura_windows(trace, (ASPHYXIATION,))]
    lost, shielded = [], 0
    for guid, tombed, freed, _ in tomb_stays(trace):
        gone = next((stop for who, start, stop in guards if who == guid and tombed <= start < freed), None)
        if gone is None or guid in trace.humans:
            continue
        shielded += 1
        ends = min([start for who, start in choked if who == guid and tombed <= start <= freed] + [freed])
        if gone < ends - GUARD_SLACK_MS:
            lost.append((guid, gone, ends - gone))
    return lost, shielded


def guide_ice_guard(trace: Trace) -> GuideLine:
    tactic = "ice guard"
    rule = ("every bot in an Ice Tomb keeps the tomb's shield against Frost damage (69700) until the tomb breaks or "
            "Asphyxiation begins: an attack order from inside strips it")
    lost, shielded = lost_guards(trace)
    if not shielded:
        return GuideLine(tactic, "no shielded prisoner", NONE, rule)
    roles = collections.Counter(trace.roles.get(guid) for guid, _, _ in lost)
    return GuideLine(tactic, f"{len(lost)} of {shielded} lost it early" + (f": {counted(roles)}" if lost else ""),
                     verdict(not lost), rule)


def asphyxiations(trace: Trace) -> list[tuple[int, int, int]]:
    roster = roster_guids(trace)
    ticks = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("sp") == ASPHYXIATION and rec.get("d") in roster:
            ticks[rec["d"]].append(rec["t"])
    out = []
    for guid, start, stop in aura_windows(trace, (ICE_TOMB,)):
        times = [when for when in ticks.get(guid, []) if start <= when <= stop + MERGE_GAP_MS]
        if times:
            out.append((guid, times[0], times[-1]))
    return out


def guide_prisoner_heals(trace: Trace) -> GuideLine:
    tactic = "300 prisoner heals"
    rule = (f"an asphyxiating prisoner a healer bot stood within {PRISONER_REACH:g} yd of, at least "
            f"{PRISONER_NEAR_MS / 1000:g} s before its last tick, gets a cast (not a proc) from a healer bot from a "
            f"tick before its first: a heal sees its prisoner only from inside the ice block")
    stays = asphyxiations(trace)
    if not stays:
        return GuideLine(tactic, "no Asphyxiation tick", NONE, rule)
    healers = bots(trace, ("heal",))
    pos = Positions(trace, healers | {guid for guid, _, _ in stays})
    tombed = aura_windows(trace, (ICE_TOMB,))
    casts = [(rec["t"], rec.get("tgt")) for rec in trace.of("cast") if rec.get("s") in healers and not rec.get("tr")]
    reached = healed = reached_healed = 0
    for guid, first, last in stays:
        prisoner = pos.at(guid, first)
        samples = [sample for healer in healers - {guid} for sample in pos.rows[healer]
                   if first <= sample[0] <= last - PRISONER_NEAR_MS and sample[4] > 0
                   and not any(who == healer and low <= sample[0] <= high for who, low, high in tombed)]
        near = prisoner is not None and any(apart(prisoner, sample) <= PRISONER_REACH for sample in samples)
        cast = any(target == guid and first - TICK_MS <= when <= last for when, target in casts)
        reached += near
        healed += cast
        reached_healed += near and cast
    value = f"{reached_healed} of {reached} in reach healed, {healed} of {len(stays)} healed"
    if not reached:
        return GuideLine(tactic, value, NONE, rule)
    return GuideLine(tactic, value, verdict(reached_healed == reached), rule)


def guide_break(trace: Trace) -> GuideLine:
    tactic = "356 break"
    rule = (f"every air tomb standing as its phase's hold (sg.tombhold) ends breaks within "
            f"{BREAK_WITHIN_MS / 1000:g} s of it")
    gaps = [gap for _, tombs in release_breaks(trace) for _, gap in tombs]
    if not gaps:
        return GuideLine(tactic, "no air tomb standing at a release", NONE, rule)
    timed = sorted(gap for gap in gaps if gap is not None)
    late = sum(1 for gap in gaps if gap is None or gap > BREAK_WITHIN_MS)
    value = f"{len(gaps) - late} of {len(gaps)} in time"
    if timed:
        value += f", median {statistics.median(timed) / 1000:.1f} s, worst {timed[-1] / 1000:.1f} s"
    return GuideLine(tactic, value, verdict(not late), rule)


def guide_tomb_aoe(trace: Trace) -> GuideLine:
    tactic = "356 aoe"
    rule = (f"in each air phase with two tombs or more, a bot of a class with a ground area spell casts one "
            f"({', '.join(sorted(TOMB_AOE_NAMES))}) before {BREAK_WITHIN_MS / 1000:g} s after the phase ends")
    kinds = classes(trace)
    casters = {guid for role, wanted in TOMB_AOE_CLASSES.items() for guid in bots(trace, (role,))
               if kinds.get(guid) in wanted}
    if not casters:
        return GuideLine(tactic, "no bot of a class with a ground area spell", NONE, rule)
    tombs = Positions(trace, {guid for guid, entry in trace.entries.items() if entry == ICE_TOMB_ENTRY}).rows
    windows = [(start, stop + BREAK_WITHIN_MS) for start, stop in phase_windows(trace, "air")
               if sum(1 for rows in tombs.values() if rows and start <= rows[0][0] < stop) >= 2]
    if not windows:
        return GuideLine(tactic, "no air phase with two tombs", NONE, rule)
    aoe = spell_ids(trace, TOMB_AOE_NAMES)
    casts = [rec["t"] for rec in trace.of("cast")
             if not rec.get("tr") and rec.get("sp") in aoe and rec.get("s") in casters]
    counts = [sum(1 for when in casts if start <= when < stop) for start, stop in windows]
    met = sum(1 for count in counts if count)
    return GuideLine(tactic, f"{sum(counts)} cast(s), {met} of {len(windows)} air phase(s) with one",
                     verdict(met == len(windows)), rule)


def melee_tomb(her: tuple, tank: tuple | None, row: tuple) -> bool:
    line = math.degrees(math.atan2(tank[2] - her[2], tank[1] - her[1])) if tank else math.degrees(her[3])
    bearing = math.degrees(math.atan2(row[2] - her[2], row[1] - her[1]))
    return (bearing_off(bearing, line) >= MELEE_TOMB_OFF_DEG
            and (tank is None or apart(tank, row) > MELEE_TOMB_TANK_KEEP))


def melee_landings(trace: Trace) -> list[tuple[int, int, int, int]]:
    """`(land, tombs, alive, took)` per landing: the air tombs standing as melee tombs, the melee DPS bots alive and
    how many of them took one (sg.target melee)."""
    boss = boss_guid(trace)
    if boss is None:
        return []
    end = icc.pull_end(trace)
    tombs = {guid for guid, entry in trace.entries.items() if entry == ICE_TOMB_ENTRY}
    melee = bots(trace, ("melee",))
    tanks = spans_of(trace, "sg.tank")
    pos = Positions(trace, tombs | melee | set(tanks) | {boss})
    picks = spans_of(trace, "sg.target")
    out = []
    for phase, _, land in icc.phase_steps(trace):
        if phase != "air" or land >= end:
            continue
        when = land + MELEE_SETTLE_MS
        her = pos.at(boss, when)
        holder = holder_at(tanks, when)
        tank = pos.at(holder, when) if holder is not None else None
        count = 0
        for guid in tombs:
            row = pos.at(guid, when)
            if (her and row and row[4] > 0 and when - row[0] <= SNAP_SLACK_MS and pos.rows[guid][0][0] < land
                    and melee_tomb(her, tank, row)):
                count += 1
        alive = [guid for guid in melee if (pos.at(guid, land) or (0, 0, 0, 0, 0))[4] > 0]
        took = sum(1 for guid in alive if any(value.startswith("melee ") and land <= at <= land + MELEE_TAKE_MS
                                              for value, at, _ in picks.get(guid, [])))
        out.append((land, count, len(alive), took))
    return out


def guide_melee_tombs(trace: Trace) -> GuideLine:
    tactic = "356 melee tombs"
    rule = (f"once she lands, a melee DPS bot takes an air tomb {MELEE_TOMB_OFF_DEG:g} deg or more off her line to "
            f"her tank and over {MELEE_TOMB_TANK_KEEP:g} yd from it within {MELEE_TAKE_MS // 1000} s, graded where "
            f"one stands there {MELEE_SETTLE_MS // 1000} s after touchdown")
    rows = [row for row in melee_landings(trace) if row[1] and row[2]]
    if not rows:
        return GuideLine(tactic, "no air tomb off her line with melee alive", NONE, rule)
    met = sum(1 for *_, took in rows if took)
    most = max(took for *_, took in rows)
    return GuideLine(tactic, f"{met} of {len(rows)} landing(s), at most {most} bot(s)", verdict(met == len(rows)),
                     rule)


class Ticks(NamedTuple):
    cast: int
    covered: int
    hidden: collections.Counter
    hit: collections.Counter


def last_stop(trace: Trace, falls: list[Fall]) -> int:
    """The SIXTHth of the last phase's deaths, else the pull's end."""
    return falls[SIXTH - 1].at if len(falls) >= SIXTH else icc.pull_end(trace)


def tick_times(trace: Trace, stop: int) -> tuple[list[int], list[int]]:
    """The last phase's Mystic Buffet casts before `stop`, and those a tomb covers, standing TICK_MS or more."""
    start = last_start(trace)
    ticks = [rec["t"] for rec in casts_of(trace, MYSTIC_BUFFET) if start is not None and start <= rec["t"] < stop]
    lives = last_lives(trace) if ticks else []
    return ticks, [at for at in ticks if any(life.landed + TICK_MS <= at <= life.gone for life in lives)]


def buffet_marks(trace: Trace) -> dict[int, list[int]]:
    marks = collections.defaultdict(list)
    for rec in trace.of("aura"):
        if rec.get("sp") in MYSTIC_BUFFET and not rec.get("r"):
            marks[rec["d"]].append(rec["t"])
    return marks


class HideHits(NamedTuple):
    hiding: int
    walking: int
    stale: int
    other: int


def hide_hits(trace: Trace, stop: int) -> HideHits:
    """The living, untombed bots hiding at each covered Mystic Buffet cast before `stop`, and those it hit: still over
    HIDE_UNDONE_YD from where their walk ends, parked where they went before she moved over HIDE_STALE_YD, or neither."""
    covered = tick_times(trace, stop)[1]
    boss = boss_guid(trace)
    members = bots(trace, ("melee", "ranged", "heal", "tank"))
    if not covered or boss is None:
        return HideHits(0, 0, 0, 0)
    pos = Positions(trace, members | {boss})
    hides, tombed, marks = spans_of(trace, "sg.hide"), aura_windows(trace, (ICE_TOMB,)), buffet_marks(trace)
    walks = collections.defaultdict(list)
    for rec in sorted(trace.of("move"), key=lambda rec: rec["t"]):
        if rec.get("g") in members and "x" in rec and rec.get("ok"):
            walks[rec["g"]].append((rec["t"], rec["x"], rec["y"]))
    counts: collections.Counter = collections.Counter()
    for at in covered:
        for guid in members:
            me = pos.at(guid, at)
            if (not me or me[4] <= 0 or held_at(tombed, guid, at)
                    or not span_value(hides, guid, at).startswith("buffet ")):
                continue
            counts["hiding"] += 1
            if not any(0 <= when - at <= BUFFET_HIT_MS for when in marks[guid]):
                continue
            walk = next((row for row in reversed(walks[guid]) if row[0] <= at), None)
            if walk and apart(me, walk) > HIDE_UNDONE_YD:
                counts["walking"] += 1
            elif walk and apart(pos.at(boss, walk[0]), pos.at(boss, at)) > HIDE_STALE_YD:
                counts["stale"] += 1
            else:
                counts["other"] += 1
    return HideHits(counts["hiding"], counts["walking"], counts["stale"], counts["other"])


def hide_hits_text(hits: HideHits) -> str:
    return (f"{hits.walking + hits.stale + hits.other} of {hits.hiding} hiding at a covered cast hit: "
            f"{hits.walking} still walking, {hits.stale} parked before she moved, {hits.other} else")


def guide_hide_hits(trace: Trace) -> GuideLine:
    tactic = "407 stale hides"
    rule = (f"until the last phase's {SIXTH}th death at most {STALE_HIDES:.0%} of the bots hiding at a Mystic Buffet "
            f"cast a tomb covers are hit parked where they went before she moved over {HIDE_STALE_YD:g} yd")
    hits = hide_hits(trace, last_stop(trace, last_falls(trace)))
    if not hits.hiding:
        return GuideLine(tactic, "nobody hid at a covered cast", NONE, rule)
    return GuideLine(tactic, hide_hits_text(hits), verdict(hits.stale <= STALE_HIDES * hits.hiding), rule)


def buffet_ticks(trace: Trace, stop: int) -> Ticks:
    """The last phase's Mystic Buffet casts before `stop`, those a tomb covers, and at these the living, untombed bots
    they missed and hit by role, of the tanks the free one alone."""
    ticks, covered = tick_times(trace, stop)
    hidden, hit = collections.Counter(), collections.Counter()
    if not covered:
        return Ticks(len(ticks), 0, hidden, hit)
    members = bots(trace, ("melee", "ranged", "heal", "tank"))
    pos = Positions(trace, members)
    tombed = aura_windows(trace, (ICE_TOMB,))
    tanks = spans_of(trace, "sg.tank")
    marks = buffet_marks(trace)
    for at in covered:
        for guid in members:
            role, me = trace.roles[guid], pos.at(guid, at)
            if (not me or me[4] <= 0 or held_at(tombed, guid, at)
                    or (role == "tank" and TANK_ROLES.get(span_value(tanks, guid, at)) != "free")):
                continue
            (hit if any(0 <= when - at <= BUFFET_HIT_MS for when in marks[guid]) else hidden)[role] += 1
    return Ticks(len(ticks), len(covered), hidden, hit)


def guide_ticks(trace: Trace) -> GuideLine:
    tactic = "407 ticks"
    rule = (f"until the last phase's {SIXTH}th death {TICK_HIDDEN['ranged']:.0%} of the ranged bots, "
            f"{TICK_HIDDEN['heal']:.0%} of the healers and {TICK_HIDDEN['tank']:.0%} of the free tanks stand out of "
            f"her sight at each Mystic Buffet cast a tomb covers, one up {TICK_MS // 1000} s or more; melee skip some "
            f"and are named")
    ticks = buffet_ticks(trace, last_stop(trace, last_falls(trace)))
    shares = {role: ticks.hidden[role] / (ticks.hidden[role] + ticks.hit[role])
              for role in ("melee", *TICK_HIDDEN) if ticks.hidden[role] + ticks.hit[role]}
    if not any(role in TICK_HIDDEN for role in shares):
        return GuideLine(tactic, "no tick a tomb covered", NONE, rule)
    named = ", ".join(f"{'free tank' if role == 'tank' else role} {share:.0%}" for role, share in shares.items())
    return GuideLine(tactic, f"{named} over {ticks.covered} of {ticks.cast} tick(s)",
                     verdict(all(shares.get(role, 1.0) >= least for role, least in TICK_HIDDEN.items())), rule)


def last_tombs(trace: Trace) -> list[tuple[int, int, tuple, tuple]]:
    start = last_start(trace)
    boss = boss_guid(trace)
    if start is None or boss is None:
        return []
    tombs = {guid for guid, entry in trace.entries.items() if entry == ICE_TOMB_ENTRY}
    pos = Positions(trace, tombs | {boss})
    out = []
    for guid in tombs:
        rows = pos.rows[guid]
        her = pos.at(boss, rows[0][0]) if rows and rows[0][0] >= start else None
        if her:
            out.append((rows[0][0], guid, rows[0], her))
    return sorted(out)


def bearing_off(deg: float, wanted: float) -> float:
    return abs((deg - wanted + 180.0) % 360.0 - 180.0)


def bearing(one: tuple, other: tuple) -> float:
    return math.degrees(math.atan2(other[2] - one[2], other[1] - one[1])) % 360.0


def guide_tomb_spot(trace: Trace) -> GuideLine:
    tactic = "384 tomb spot"
    rule = (f"each last-phase tomb lands within {LAST_TOMB_NEAR:g} yd of the one spot, {LAST_TOMB_OFF:g} yd from her "
            f"at {LAST_TOMB_DEG:g} deg")
    tombs = last_tombs(trace)
    if not tombs:
        return GuideLine(tactic, "no last-phase tomb sampled", NONE, rule)
    deg = math.radians(LAST_TOMB_DEG)
    out, side = LAST_TOMB_OFF * math.cos(deg), LAST_TOMB_OFF * math.sin(deg)
    held = sum(1 for _, _, tomb, her in tombs
               if math.hypot(tomb[1] - her[1] - out, tomb[2] - her[2] - side) <= LAST_TOMB_NEAR)
    gaps = [apart(tomb, her) for _, _, tomb, her in tombs]
    return GuideLine(tactic, f"{held} of {len(tombs)}, {min(gaps):.1f}-{max(gaps):.1f} yd from her",
                     verdict(held == len(tombs)), rule)


def behind_tomb(her: tuple, tomb: tuple, me: tuple) -> bool:
    """In the tomb's shadow from her: past it, within SHADOW_HALF yd of her line through it, widening with range."""
    off = apart(tomb, her)
    if off <= 0:
        return False
    x, y = (tomb[1] - her[1]) / off, (tomb[2] - her[2]) / off
    along = (me[1] - her[1]) * x + (me[2] - her[2]) * y
    side = abs((me[1] - her[1]) * y - (me[2] - her[2]) * x)
    return along > off and side <= SHADOW_HALF * along / off


class HideWalk(NamedTuple):
    role: str
    yards: float
    took: int | None


def hide_walks(trace: Trace) -> list[HideWalk]:
    """Per last-phase Mystic Buffet hide of a non-tank bot: the yards it walked and the ms it took to its tomb's
    shadow, `took` None where it never got there."""
    start = last_start(trace)
    tombs = {str(guid & 0xFFFFFFFF): guid for _, guid, _, _ in last_tombs(trace)}
    boss = boss_guid(trace)
    if start is None or not tombs:
        return []
    others = bots(trace, ("melee", "ranged", "heal"))
    pos = Positions(trace, others | set(tombs.values()) | {boss})
    out = []
    for guid, spans in spans_of(trace, "sg.hide").items():
        for value, at, until in spans:
            tomb = tombs.get(value.split()[1]) if at >= start and value.startswith("buffet ") else None
            before = pos.at(guid, at) if guid in others else None
            if tomb is None or not before:
                continue
            yards, prior, took = 0.0, before, None
            for sample in [before] + [row for row in pos.rows[guid] if at < row[0] <= until]:
                yards += apart(prior, sample)
                prior = sample
                her = pos.at(boss, sample[0])
                if her and behind_tomb(her, pos.rows[tomb][0], sample):
                    took = max(sample[0] - at, 0)
                    break
            out.append(HideWalk(trace.roles.get(guid), yards, took))
    return out


def by_role(rows: list[tuple[str, float]]) -> dict[str, float]:
    return {role: statistics.median(values) for role in ("melee", "ranged", "heal")
            if (values := [value for who, value in rows if who == role])}


def guide_hide_walk(trace: Trace) -> GuideLine:
    tactic = "384 hide walk"
    rule = (f"the median walk into the newest tomb's shadow of each role's last-phase Mystic Buffet hides is "
            f"{HIDE_WALK_MAX:g} yd or less")
    walks = [walk for walk in hide_walks(trace) if walk.took is not None]
    if not walks:
        return GuideLine(tactic, "no bot reached a tomb's shadow", NONE, rule)
    yards = by_role([(walk.role, walk.yards) for walk in walks])
    value = ", ".join(f"{role} {far:.0f} yd" for role, far in yards.items())
    return GuideLine(tactic, f"{value} over {len(walks)} hide(s)", verdict(max(yards.values()) <= HIDE_WALK_MAX), rule)


def moving_ms(trace: Trace) -> dict[str, tuple[int, int]]:
    """Per role: `(ms moving, ms alive)` of its bots through the last phase, by snapshot."""
    start = last_start(trace)
    if start is None:
        return {}
    end = icc.pull_end(trace)
    others = bots(trace, ("melee", "ranged", "heal"))
    pos = Positions(trace, others)
    out: dict[str, tuple[int, int]] = {}
    for guid in others:
        rows = [row for row in pos.rows[guid] if start <= row[0] <= end and row[4] > 0]
        moved = sum(two[0] - one[0] for one, two in zip(rows, rows[1:]) if apart(one, two) > MOVING_YD)
        alive = sum(two[0] - one[0] for one, two in zip(rows, rows[1:]))
        before = out.get(trace.roles[guid], (0, 0))
        out[trace.roles[guid]] = (before[0] + moved, before[1] + alive)
    return out


def guide_moving(trace: Trace) -> GuideLine:
    tactic = "384 moving"
    rule = f"each role's bots move {MOVING_SHARE:.0%} of the last phase or less"
    shares = {role: moved / alive for role, (moved, alive) in sorted(moving_ms(trace).items()) if alive}
    if not shares:
        return GuideLine(tactic, "no bot sampled in a last phase", NONE, rule)
    return GuideLine(tactic, ", ".join(f"{role} {share:.0%}" for role, share in shares.items()),
                     verdict(max(shares.values()) <= MOVING_SHARE), rule)


def last_frozen(trace: Trace) -> list[tuple[int, int]]:
    """`(t, player)` per last-phase Ice Tomb on a player that carried no Frost Beacon: another's caught it."""
    start = last_start(trace)
    if start is None:
        return []
    beacons = aura_windows(trace, (FROST_BEACON,))
    return [(rec["t"], rec["d"]) for rec in trace.of("aura")
            if rec.get("sp") == ICE_TOMB and not rec.get("r") and rec["t"] >= start
            and not any(who == rec["d"] and begin <= rec["t"] <= stop + FROZEN_MS for who, begin, stop in beacons)]


def guide_frozen(trace: Trace) -> GuideLine:
    tactic = "384 frozen"
    rule = "no last-phase Frost Beacon freezes anyone but its own player"
    if last_start(trace) is None:
        return GuideLine(tactic, "no last phase", NONE, rule)
    caught = last_frozen(trace)
    names = ", ".join(f"{trace.name(guid)} ({trace.roles.get(guid)})" for _, guid in caught[:LIST_LIMIT])
    return GuideLine(tactic, f"{len(caught)} caught" + (f": {names}" if names else ""), verdict(not caught), rule)


def blocks(one: tuple, other: tuple, tomb: tuple) -> bool:
    """A tomb within SIGHT_HALF yd of the straight line between two units, not beside either end."""
    length = apart(one, other)
    if length <= 0:
        return False
    x, y = (other[1] - one[1]) / length, (other[2] - one[2]) / length
    along = (tomb[1] - one[1]) * x + (tomb[2] - one[2]) * y
    return 0 < along < length and abs((tomb[1] - one[1]) * y - (tomb[2] - one[2]) * x) <= SIGHT_HALF


def holder_sight(trace: Trace) -> tuple[int, int, int]:
    """`(out of reach, behind a tomb, samples)`: holder healers' (sg.healer 1) last-phase seconds against her living
    holder, by geometry."""
    start = last_start(trace)
    healers = bots(trace, ("heal",))
    duties = spans_of(trace, "sg.healer")
    tanks = spans_of(trace, "sg.tank")
    if start is None or not healers:
        return 0, 0, 0
    tombs = [guid for _, guid, _, _ in last_tombs(trace)]
    pos = Positions(trace, healers | set(tanks) | set(tombs))
    far = hidden = samples = 0
    for when in range(start, icc.pull_end(trace), TICK_MS):
        holder = holder_at(tanks, when)
        him = pos.at(holder, when) if holder is not None else None
        if not him or him[4] <= 0:
            continue
        up = [pos.rows[guid][0] for guid in tombs if pos.rows[guid][0][0] <= when <= pos.rows[guid][-1][0]]
        for guid in healers:
            me = pos.at(guid, when)
            if span_value(duties, guid, when) != "1" or not me or me[4] <= 0:
                continue
            samples += 1
            if apart(me, him) > TANK_HEAL_REACH:
                far += 1
            elif any(blocks(me, him, tomb) for tomb in up):
                hidden += 1
    return far, hidden, samples


def guide_holder_sight(trace: Trace) -> GuideLine:
    tactic = "384 holder sight"
    rule = (f"the holder's healer bots (sg.healer 1) spend {SIGHT_SHARE:.0%} of the last phase or less over "
            f"{TANK_HEAL_REACH:g} yd from him or with a tomb on the line between them")
    far, hidden, samples = holder_sight(trace)
    if not samples:
        return GuideLine(tactic, "no holder healer bot sampled", NONE, rule)
    return GuideLine(tactic, f"{(far + hidden) / samples:.0%}: {far / samples:.0%} out of reach, "
                             f"{hidden / samples:.0%} behind a tomb",
                     verdict((far + hidden) / samples <= SIGHT_SHARE), rule)


class LastCold(NamedTuple):
    hit: collections.Counter
    frozen: int
    tomb: bool
    behind: int
    alive: int


def last_colds(trace: Trace) -> list[LastCold]:
    """Per last-phase Blistering Cold: its hits on bots by role, those on bots in an Ice Tomb apart, whether a tomb
    stood as it landed, and how many of the living non-tank bots were in that tomb's shadow."""
    start = last_start(trace)
    boss = boss_guid(trace)
    if start is None or boss is None:
        return []
    others = bots(trace, ("melee", "ranged", "heal"))
    tombs = [guid for _, guid, _, _ in last_tombs(trace)]
    pos = Positions(trace, others | set(tombs) | {boss})
    tombed = aura_windows(trace, (ICE_TOMB,))
    out = []
    for row in cold_rows(trace):
        if row["start"] < start:
            continue
        her = pos.at(boss, row["land"])
        up = [pos.rows[guid][0] for guid in tombs if pos.rows[guid][0][0] <= row["land"] <= pos.rows[guid][-1][0]]
        places = [me for guid in others if (me := pos.at(guid, row["land"])) and me[4] > 0]
        behind = sum(1 for me in places if her and any(behind_tomb(her, tomb, me) for tomb in up))
        hit: collections.Counter = collections.Counter()
        frozen = 0
        for guid, count in row["hit"].items():
            if guid in trace.humans:
                continue
            if held_at(tombed, guid, row["land"]):
                frozen += count
            else:
                hit[trace.roles.get(guid)] += count
        out.append(LastCold(hit, frozen, bool(up), behind, len(places)))
    return out


def guide_last_cold(trace: Trace) -> GuideLine:
    tactic = "385 last cold"
    rule = ("no last-phase Blistering Cold hits a bot free to move, one in an Ice Tomb counted apart; with a tomb up "
            "the count in its shadow as the Cold lands is named")
    colds = last_colds(trace)
    if not colds:
        return GuideLine(tactic, "no last-phase Blistering Cold", NONE, rule)
    hit = sum((cold.hit for cold in colds), collections.Counter())
    named = ", ".join(f"{role} {count}" for role, count in sorted(hit.items())) or "nobody"
    shaded = [cold for cold in colds if cold.tomb]
    value = (f"hit {named} over {len(colds)} cast(s), {sum(cold.frozen for cold in colds)} frozen, "
             f"{sum(cold.behind for cold in shaded)} of {sum(cold.alive for cold in shaded)} behind a tomb")
    return GuideLine(tactic, value, verdict(not hit), rule)


class Swap(NamedTuple):
    at: int
    out: int
    into: int
    out_stacks: int
    in_stacks: int
    reset: int | None


class FreeHide(NamedTuple):
    bot: int
    tomb: int
    landed: int
    start: int
    arrived: int | None
    reset: int | None


def last_holds(trace: Trace) -> list[tuple[int, int, int]]:
    """`(start, holder, stop)` per last-phase hold (sg.tank 1), a hold begun before the phase from its start."""
    start = last_start(trace)
    if start is None:
        return []
    return sorted((max(at, start), guid, until) for guid, rows in spans_of(trace, "sg.tank").items()
                  for value, at, until in rows if value == "1" and until > start)


def last_swaps(trace: Trace) -> list[Swap]:
    """Each last-phase hand-over between two living tanks: both tanks' Mystic Buffet stacks as the roles flip,
    and how long the outgoing tank took to read no stack, before it held her again."""
    holds = last_holds(trace)
    deaths = dead_windows(trace, {guid for _, guid, _ in holds})
    levels = stack_levels(trace, MYSTIC_BUFFET)
    out = []
    for (_, before, until), (at, after, _) in zip(holds, holds[1:]):
        if before == after or abs(at - until) > SWAP_GAP_MS or inside(deaths[before], at) or inside(deaths[after], at):
            continue
        again = min((begin for begin, guid, _ in holds if guid == before and begin > at), default=EVER[1])
        reset = next((when - at for when, level in levels.get(before, []) if at < when < again and level == 0), None)
        out.append(Swap(at, before, after, level_at(levels, before, at), level_at(levels, after, at), reset))
    return out


def free_hides(trace: Trace) -> list[FreeHide]:
    """Each last-phase Mystic Buffet hide of a free tank bot: its tomb's landing, the hide's start, the first
    snapshot within ARRIVE_NEAR yd of the tomb, and when its Buffet read no stack."""
    start = last_start(trace)
    tombs = {str(guid & 0xFFFFFFFF): (at, guid) for at, guid, _, _ in last_tombs(trace)}
    if start is None or not tombs:
        return []
    roles = spans_of(trace, "sg.tank")
    rows = [(guid, value.split()[1], at, until) for guid, spans in spans_of(trace, "sg.hide").items()
            if guid not in trace.humans for value, at, until in spans
            if at >= start and value.startswith("buffet ") and span_value(roles, guid, at) == "2"]
    pos = Positions(trace, {guid for guid, *_ in rows} | {guid for _, guid in tombs.values()})
    levels = stack_levels(trace, MYSTIC_BUFFET)
    out = []
    for bot, counter, at, until in sorted(rows, key=lambda row: row[2]):
        if counter not in tombs:
            continue
        landed, tomb = tombs[counter]
        place = pos.rows[tomb][0]
        arrived = next((row[0] for row in pos.rows.get(bot, [])
                        if at <= row[0] <= until and apart(row, place) <= ARRIVE_NEAR), None)
        reset = next((when for when, level in levels.get(bot, [])
                      if at <= when <= until + SNAP_SLACK_MS and level == 0), None)
        out.append(FreeHide(bot, tomb, landed, at, arrived, reset))
    return out


def last_prisoners(trace: Trace, tombs: list[tuple[int, int, tuple, tuple]]) -> dict[int, int]:
    """Per last-phase tomb: the player whose Ice Tomb aura began nearest its first snapshot."""
    starts = [(rec["t"], rec["d"]) for rec in trace.of("aura") if rec.get("sp") == ICE_TOMB and not rec.get("r")]
    out = {}
    for landed, guid, _, _ in tombs:
        near = min(((abs(when - landed), who) for when, who in starts if abs(when - landed) <= PRISONER_LANDED_MS),
                   default=None)
        if near:
            out[guid] = near[1]
    return out


def guide_swap_rhythm(trace: Trace) -> GuideLine:
    tactic = "swap rhythm"
    rule = (f"as in the video's kill: after the last phase's first swap each hold lasts {SWAP_HOLD_MS // 1000} s or "
            f"less while the other tank lives, the outgoing tank hands her over at {SWAP_STACKS} Mystic Buffet "
            f"stacks or fewer and the incoming one takes her at {SWAP_IN_STACKS} or fewer")
    swaps = last_swaps(trace)
    if not swaps:
        return GuideLine(tactic, "no last-phase swap", NONE, rule)
    holds = last_holds(trace)
    deaths = dead_windows(trace, {guid for _, guid, _ in holds})
    end = icc.pull_end(trace)
    longest = 0
    for swap in swaps:
        stop = next((until for at, guid, until in holds if guid == swap.into and at == swap.at), swap.at)
        gone = next((died for died, _ in deaths.get(swap.out, []) if died > swap.at), EVER[1])
        longest = max(longest, min(stop, end, gone) - swap.at)
    out = max(swap.out_stacks for swap in swaps)
    into = max(swap.in_stacks for swap in swaps)
    value = f"{len(swaps)} swap(s): longest hold {longest / 1000:.0f} s, outgoing worst {out}, incoming worst {into}"
    return GuideLine(tactic, value, verdict(longest <= SWAP_HOLD_MS and out <= SWAP_STACKS and into <= SWAP_IN_STACKS),
                     rule)


def guide_buffet_cover(trace: Trace) -> GuideLine:
    tactic = "buffet cover"
    rule = ("no last-phase tomb dies while a bot hiding behind it from Mystic Buffet (sg.hide buffet) still carries "
            "stacks; a tomb whose prisoner asphyxiated or died first is not graded")
    lives = last_lives(trace)
    if not lives:
        return GuideLine(tactic, "no last-phase tomb", NONE, rule)
    graded = [life for life in lives if not life.early and not life.cut]
    if not graded:
        return GuideLine(tactic, "no graded tomb died", NONE, rule)
    stranded = sum(life.stuck for life in graded)
    return GuideLine(tactic, f"{stranded} stranded hider(s) over {len(graded)} tomb(s)", verdict(not stranded), rule)


def guide_buffet_peak(trace: Trace) -> GuideLine:
    rule = f"no non-tank bot past {BUFFET_PEAK} Mystic Buffet stacks"
    start = last_start(trace)
    if start is None:
        return GuideLine("buffet peak", "no last phase", NONE, rule)
    others = bots(trace, ("melee", "ranged", "heal"))
    peaks = {guid: count for guid, count in peak_stacks(trace, MYSTIC_BUFFET, start, icc.pull_end(trace)).items()
             if guid in others}
    line = chilled_line("buffet peak", peaks, BUFFET_PEAK, rule, trace)
    roles = collections.defaultdict(int)
    for guid, count in peaks.items():
        roles[trace.roles[guid]] = max(roles[trace.roles[guid]], count)
    named = ", ".join(f"{role} {count}" for role, count in sorted(roles.items()))
    return line._replace(value=line.value + (f"; {named}" if named else ""))


def guide_swap_stacks(trace: Trace) -> GuideLine:
    rule = (f"the holder hands her over at {SWAP_STACKS} Mystic Buffet stacks or fewer: no last-phase holder carries "
            f"more while another tank lives")
    start = last_start(trace)
    if start is None:
        return GuideLine("swap stacks", "no last phase", NONE, rule)
    spans = spans_of(trace, "sg.tank")
    holds = [(guid, max(at, start), until) for guid, rows in spans.items()
             for value, at, until in rows if value == "1" and until > start]
    if not holds:
        return GuideLine("swap stacks", "no last-phase holder", NONE, rule)
    handovers = sum(1 for rows in spans.values() for (before, _, _), (after, at, _) in zip(rows, rows[1:])
                    if before == "1" and after != "1" and at >= start)
    deaths = dead_windows(trace, set(spans))
    levels = stack_levels(trace, MYSTIC_BUFFET)
    worst = 0
    for guid, at, until in holds:
        others = [other for other in spans if other != guid]
        for when, level in [(at, level_at(levels, guid, at))] + [row for row in levels.get(guid, [])
                                                                   if at < row[0] < until]:
            if any(not inside(deaths[other], when) for other in others):
                worst = max(worst, level)
    return GuideLine("swap stacks", f"worst {worst} over {len(holds)} hold(s), {handovers} swap(s)",
                     verdict(worst <= SWAP_STACKS), rule)


def breath_victims(trace: Trace, start: int) -> list[tuple[int, int, int]]:
    tanks = {guid for guid in roster_guids(trace) if trace.roles.get(guid) == "tank"}
    hits_on = [(rec["t"], rec["d"]) for rec in trace.of("dmg") if rec.get("sp") in FROST_BREATH and rec.get("d") in tanks]
    out = []
    for rec in casts_of(trace, FROST_BREATH):
        if rec["t"] < start:
            continue
        lands = rec["t"] + (rec.get("ct") or 0)
        out += [(rec["t"], rec.get("ct") or 0, tank)
                for tank in sorted({who for when, who in hits_on if rec["t"] <= when <= lands + BREATH_HIT_MS})]
    return out


class HardBreath(NamedTuple):
    at: int
    tank: int
    stacks: int
    own: bool
    external: bool
    bare: bool
    spare: bool
    died: bool


def hard_breaths(trace: Trace) -> list[HardBreath]:
    """Each last-phase breath on a tank at BUTTON_STACKS or more: its own button (or one running), an external, its
    ladder noting none ready, a healer bot with an external ready, and its death within BREATH_HIT_MS."""
    start = last_start(trace)
    if start is None:
        return []
    levels = stack_levels(trace, MYSTIC_BUFFET)
    own = [(when, guid) for when, guid, _ in casts_named(trace, TANK_BUTTONS)]
    roster = roster_guids(trace)
    casts = sorted((rec["t"], rec["s"], rec["sp"], rec.get("tgt")) for rec in trace.of("cast")
                   if rec.get("sp") in EXTERNALS and rec.get("s") in roster)
    ladder = spans_of(trace, "sg.defensive")
    falls = [(rec["t"], rec.get("g")) for rec in death_records(trace)]
    out = []
    for when, cast_ms, tank in breath_victims(trace, start):
        stacks = level_at(levels, tank, when)
        if stacks < BUTTON_STACKS:
            continue
        low, high = when - BUTTON_LEAD_MS, when + cast_ms + WINDOW_TAIL_MS
        spent = any(guid == tank and low <= at <= high for at, guid in own)
        noted = {value for value, begin, end in ladder.get(tank, []) if begin <= high and end >= low}
        out.append(HardBreath(
            when, tank, stacks, spent or DEFENSIVE_COVERED in noted,
            any(target == tank and low <= at <= high for at, _, _, target in casts),
            not spent and DEFENSIVE_NONE in noted and not noted - {DEFENSIVE_NONE, DEFENSIVE_OFF},
            not no_external_ready(trace, casts, low),
            any(guid == tank and when <= at <= when + cast_ms + BREATH_HIT_MS for at, guid in falls)))
    return out


def guide_breath_buttons(trace: Trace) -> GuideLine:
    tactic = "246 breath buttons"
    rule = (f"each last-phase Frost Breath hitting a tank at {BUTTON_STACKS}+ Mystic Buffet stacks, by its damage rows, "
            f"meets that tank's own button from {BUTTON_LEAD_MS // 1000} s before, one still running there "
            f"(sg.defensive covered), or an external, due from {EXTERNAL_STACKS} stacks or on a warrior or druid "
            f"with no button ready; not graded where its ladder noted none ready and no external was due and ready")
    if last_start(trace) is None:
        return GuideLine(tactic, "no last phase", NONE, rule)
    hard = hard_breaths(trace)
    if not hard:
        return GuideLine(tactic, f"no breath on a tank at {BUTTON_STACKS}+ stacks", NONE, rule)
    kind = classes(trace)
    graded = met = 0
    for row in hard:
        due = row.stacks >= EXTERNAL_STACKS or (row.bare and kind.get(row.tank) in SOFT_TANKS)
        held = row.own or (due and row.external)
        if not held and row.bare and not (due and row.spare):
            continue
        graded += 1
        met += held
    excused = len(hard) - graded
    if not graded:
        return GuideLine(tactic, f"no button ready at {excused} breath(s)", NONE, rule)
    value = f"{met} of {graded}" + (f", {excused} with no button ready" if excused else "")
    return GuideLine(tactic, value, verdict(met == graded), rule)


class HealSight:
    """Who can heal the last phase's holder at a moment, by her tanks' roles, tombs, Unchained Magic holds and reach."""

    def __init__(self, trace: Trace):
        self.healers = {guid for guid in roster_guids(trace) if trace.roles.get(guid) == "heal"}
        self.tanks = spans_of(trace, "sg.tank")
        self.rules = spans_of(trace, "sg.unchained")
        self.carried = aura_windows(trace, (UNCHAINED_MAGIC,))
        self.charged = aura_windows(trace, (UNCHAINED_MAGIC, INSTABILITY))
        self.tombed = aura_windows(trace, (ICE_TOMB,))
        self.pos = Positions(trace, self.healers | set(self.tanks) | bots(trace, ("melee",)))

    def holder(self, when: int) -> tuple[int, float] | None:
        guid = holder_at(self.tanks, when)
        row = self.pos.at(guid, when) if guid is not None else None
        return (guid, row[4]) if row else None

    def state(self, guid: int, when: int, holder: int) -> str:
        me = self.pos.at(guid, when)
        if not me or me[4] <= 0:
            return "dead"
        if held_at(self.tombed, guid, when):
            return "tombed"
        if held_at(self.carried, guid, when) and "hold" in span_value(self.rules, guid, when).split():
            return "silent"
        return "able" if apart(me, self.pos.at(holder, when)) <= HOLDER_REACH else "far"

    def able(self, when: int, holder: int) -> int:
        return sum(1 for guid in self.healers if self.state(guid, when, holder) == "able")


def external_casts(trace: Trace) -> list[tuple[int, int, int, int]]:
    roster = roster_guids(trace)
    return sorted((rec["t"], rec["s"], rec["sp"], rec.get("tgt") or 0) for rec in trace.of("cast")
                  if rec.get("sp") in EXTERNALS and rec.get("s") in roster and not rec.get("tr"))


def sacrifice_floor(sight: HealSight, guid: int, when: int) -> float:
    """The health a paladin needs for its Hand of Sacrifice."""
    return SACRIFICE_CARRIER_MIN_PCT if held_at(sight.charged, guid, when) else SACRIFICE_MIN_PCT


def ready_externals(trace: Trace, sight: HealSight, casts, when: int, holder: int) -> list[tuple[int, int, str]]:
    """`(healer, spell, state)` per external off cooldown on a living healer in reach of the holder and no tomb, Hand of
    Sacrifice with the reach and health it needs."""
    out = []
    for member in trace.header.get("roster", []):
        guid, spec = member.get("g"), member.get("s")
        if guid not in sight.healers:
            continue
        state = sight.state(guid, when, holder)
        if state not in ("able", "silent"):
            continue
        me = sight.pos.at(guid, when)
        off = apart(me, sight.pos.at(holder, when))
        if off > HOLDER_REACH:
            continue
        out += [(guid, spell, state) for spell in EXTERNAL_CLASS.get(member.get("c"), ())
                if EXTERNAL_SPEC.get(spell, spec) == spec
                and (spell != HAND_OF_SACRIFICE
                     or (off <= SACRIFICE_REACH and me[4] >= sacrifice_floor(sight, guid, when)))
                and not any(who == guid and used == spell and at <= when < at + EXTERNAL_COOLDOWN_MS[spell]
                            for at, who, used, _ in casts)]
    return out


def ready_sacrifice(trace: Trace, sight: HealSight, casts, when: int, holder: int) -> bool:
    """Hand of Sacrifice off cooldown on a living retribution paladin bot in reach of the holder, in no tomb and with
    the health it needs."""
    for member in trace.header.get("roster", []):
        guid = member.get("g")
        if (guid in trace.humans or member.get("c") != CLASS_PALADIN or member.get("s") != SPEC_RETRIBUTION
                or trace.roles.get(guid) != "melee"):
            continue
        me = sight.pos.at(guid, when)
        if (me and me[4] >= sacrifice_floor(sight, guid, when) and not held_at(sight.tombed, guid, when)
                and apart(me, sight.pos.at(holder, when)) <= SACRIFICE_REACH
                and not any(who == guid and used == HAND_OF_SACRIFICE
                            and at <= when < at + EXTERNAL_COOLDOWN_MS[HAND_OF_SACRIFICE]
                            for at, who, used, _ in casts)):
            return True
    return False


def healer_backlash(trace: Trace, start: int, stop: int) -> list[tuple[int, int, int]]:
    """`(when, dropper, hit)` per Backlash hit on the roster whose Instability ran out on a healer."""
    roster = roster_guids(trace)
    drops = [(rec["t"], rec["d"]) for rec in trace.of("aura") if rec.get("sp") == INSTABILITY and rec.get("r")]
    out = []
    for rec in trace.of("dmg"):
        if rec.get("sp") not in BACKLASH or rec.get("d") not in roster or not start <= rec["t"] <= stop:
            continue
        near = [(guid != rec["d"], abs(at - rec["t"]), guid) for at, guid in drops
                if abs(at - rec["t"]) <= DROP_SLACK_MS]
        if near and trace.roles.get(min(near)[2]) == "heal":
            out.append((rec["t"], min(near)[2], rec["d"]))
    return out


class HolderFall(NamedTuple):
    fall: Fall
    able: int
    ready: list[tuple[int, int, str]]


class LastHealing(NamedTuple):
    start: int
    stop: int
    able: collections.Counter
    spent: collections.Counter
    casts: collections.Counter
    healed: collections.Counter
    duty: tuple[int, int]
    externals: list[tuple[int, int, int, float]]
    backlash: collections.Counter
    charged: list[Fall]
    fall: HolderFall | None


def last_healing(trace: Trace) -> LastHealing | None:
    """The last phase's healing until it falls, at the first tank death, the SIXTHth death or the pull's end: ms by how
    many healers could heal the holder, healers' ms, casts and effective healing free and carrying Unchained Magic
    (`place` on a heal place, `deep` at CHARGED_STACKS Mystic Buffet or more), casts on the holder and on anyone else of
    its healers with it under HOLDER_FIRST_PCT, externals on it with its health, healers' Backlash hits on themselves
    and others, and the holder's death. `charged` runs to the SIXTHth death: healers dead to Backlash or at
    CHARGED_STACKS or more with Unchained Magic or Instability on them, others dead to a healer's Backlash."""
    start = last_start(trace)
    if start is None:
        return None
    sight = HealSight(trace)
    falls = last_falls(trace)
    end = falls[SIXTH - 1].at if len(falls) >= SIXTH else icc.pull_end(trace)
    tank = next((fall for fall in falls if trace.roles.get(fall.guid) == "tank"), None)
    stop = min(tank.at, end) if tank else end
    levels = stack_levels(trace, MYSTIC_BUFFET)
    duties = spans_of(trace, "sg.healer")
    unstable = aura_windows(trace, (INSTABILITY,))
    able, spent, casts, healed, duty = (collections.Counter() for _ in range(5))
    for when in range(start, stop, STAND_STEP_MS):
        held = sight.holder(when)
        if held:
            able[sight.able(when, held[0])] += STAND_STEP_MS
        for guid in sight.healers:
            me = sight.pos.at(guid, when)
            if not me or me[4] <= 0 or held_at(sight.tombed, guid, when):
                continue
            carries = held_at(sight.carried, guid, when)
            spent["carry" if carries else "free"] += STAND_STEP_MS
            if carries:
                spent["place"] += STAND_STEP_MS * (span_value(sight.rules, guid, when).split()[:2] in HEAL_PLACES)
                spent["deep"] += STAND_STEP_MS * (level_at(levels, guid, when) >= CHARGED_STACKS)
    roster = roster_guids(trace)
    for kind, counts in (("cast", casts), ("heal", healed)):
        for rec in trace.of(kind):
            guid, when = rec.get("s"), rec["t"]
            if guid not in sight.healers or not start <= when <= stop or held_at(sight.tombed, guid, when):
                continue
            side = "carry" if held_at(sight.carried, guid, when) else "free"
            if kind == "heal":
                if rec.get("d") in roster:
                    counts[side] += (rec.get("a") or 0) - (rec.get("oh") or 0)
                continue
            if rec.get("tr"):
                continue
            counts[side] += 1
            held = sight.holder(when)
            if (held and held[1] < HOLDER_FIRST_PCT and rec.get("tgt") in roster - {guid}
                    and span_value(duties, guid, when) == "1"):
                duty["holder" if rec["tgt"] == held[0] else "others"] += 1
    pressed = external_casts(trace)
    externals = [(at, who, spell, held[1]) for at, who, spell, target in pressed if start <= at <= stop
                 for held in (sight.holder(at),) if held and held[0] == target]
    stung = healer_backlash(trace, start, end)
    backlash = collections.Counter("own" if dropper == hit else "others" for at, dropper, hit in stung if at <= stop)
    charged = []
    for fall in falls:
        if fall.at > end:
            continue
        mine = fall.guid in sight.healers and (held_at(sight.carried, fall.guid, fall.at - 1) or any(
            guid == fall.guid and begin < fall.at <= until + TICK_MS for guid, begin, until in unstable))
        by_healer = any(hit == fall.guid and dropper != hit and fall.at - CAUSE_MS <= at <= fall.at + CAUSE_AFTER_MS
                        for at, dropper, hit in stung)
        if (mine and (fall.cause in BACKLASH or fall.stacks >= CHARGED_STACKS)) or (
                fall.cause in BACKLASH and by_healer):
            charged.append(fall)
    fell = None
    if tank and tank.at == stop and span_value(sight.tanks, tank.guid, tank.at - SNAP_SLACK_MS) == "1":
        before = tank.at - ABLE_BEFORE_MS
        fell = HolderFall(tank, sight.able(before, tank.guid),
                          ready_externals(trace, sight, pressed, before, tank.guid))
    return LastHealing(start, stop, able, spent, casts, healed, (duty["holder"], duty["others"]), externals, backlash,
                       charged, fell)


def show_last_healing(trace: Trace) -> None:
    if refuse(trace, "LASTHEAL"):
        return
    row = last_healing(trace)
    if row is None:
        print(f"  no last phase in {PHASE}")
        return
    seconds = (row.stop - row.start) / 1000
    print(f"  last phase from {clock(row.start)}, {seconds:.0f} s to the first tank death, the {SIXTH}th death or the "
          f"pull's end: time by healers able to heal the holder, its death with those able and the externals ready "
          f"{ABLE_BEFORE_MS // 1000} s before, healers free and carrying Unchained Magic, its healers' casts with it "
          f"under {HOLDER_FIRST_PCT:g}%, externals on it, healers' Backlash hits, and deaths charged to carriers "
          f"until the {SIXTH}th\n")
    print("    able  " + (", ".join(f"{count}: {ms / 1000:.0f} s" for count, ms in sorted(row.able.items())) or "-"))
    if row.fall:
        ready = ", ".join(f"{trace.name(guid)} {EXTERNAL_NAMES[spell]} ({state})"
                          for guid, spell, state in row.fall.ready)
        print(f"    holder death  {icc.who(trace, row.fall.fall.guid)} at {row.fall.fall.stacks} Buffet, "
              f"{row.fall.able} able, ready: {ready or 'none'}")
    else:
        print("    holder death  none first")
    for side in ("free", "carry"):
        spent = row.spent[side] / 1000
        more = (f", {row.spent['place'] / 1000:.0f} s at a heal place, {row.spent['deep'] / 1000:.0f} s at "
                f"{CHARGED_STACKS}+ Buffet" if side == "carry" else "")
        print(f"    {side:<6}{spent:.0f} s, " + (f"{row.casts[side] / spent:.2f} casts and "
              f"{row.healed[side] / spent / 1000:.2f}k effective a second each" if spent else "nothing cast") + more)
    print(f"    on the low holder  {row.duty[0]} of {sum(row.duty)} casts")
    print("    externals  " + (", ".join(
        f"{trace.name(who)} {EXTERNAL_NAMES[spell]} {clock(at)} at {health:.0f}%"
        for at, who, spell, health in row.externals) or "none"))
    print(f"    Backlash  {row.backlash['own']} own, {row.backlash['others']} on others")
    print("    charged  " + (", ".join(
        f"{icc.who(trace, fall.guid)} {clock(fall.at)} at {fall.stacks} Buffet" for fall in row.charged) or "none"))


class Play:
    """What each bot is doing at a moment of the last phase, by its notes, its auras and its snapshots."""

    def __init__(self, trace: Trace, members: set[int]):
        self.pos = Positions(trace, members)
        self.spans = {key: spans_of(trace, f"sg.{key}") for key in PLAY_KEYS}
        self.tombed = aura_windows(trace, (ICE_TOMB,))
        self.carried = aura_windows(trace, (UNCHAINED_MAGIC,))

    def note(self, key: str, guid: int, when: int) -> str:
        return span_value(self.spans[key], guid, when)

    def up(self, guid: int, when: int) -> bool:
        me = self.pos.at(guid, when)
        return bool(me) and me[4] > 0 and not held_at(self.tombed, guid, when)

    def escape(self, guid: int, when: int) -> str | None:
        if not off(self.note("beacon", guid, when)):
            return "beaconed"
        if not off(self.note("cold", guid, when)):
            return "in the Cold's run"
        return "dodging a splash" if self.note("splash", guid, when) == SPLASH_DODGE else None

    def hides(self, guid: int, when: int) -> bool:
        return self.note("hide", guid, when).startswith(("buffet ", FREE_WAIT))

    def silent(self, guid: int, when: int) -> bool:
        return "hold" in self.note("unchained", guid, when).split()

    def fighting(self, guid: int, when: int) -> str:
        escape = self.escape(guid, when)
        if escape:
            return escape
        if self.hides(guid, when):
            return "hidden"
        if self.silent(guid, when):
            return "silent"
        if not off(self.note("chilled", guid, when)):
            return "chilled"
        if self.note("target", guid, when).split()[0] in TOMB_TARGETS:
            return "on a tomb"
        if self.note("stand", guid, when) in ("wait", "tail", "heal"):
            return "waiting"
        moved = apart(self.pos.at(guid, when), self.pos.at(guid, when - PLAY_STEP_MS))
        return "walking" if moved > PLAY_MOVED_YD else "on her"

    def healing(self, guid: int, when: int) -> str:
        hides = self.hides(guid, when)
        if self.silent(guid, when):
            return "silent carrier, hidden" if hides else "silent carrier"
        if hides:
            return "hidden"
        if self.escape(guid, when):
            return "walking out"
        return "carrier" if held_at(self.carried, guid, when) else "free"


def splash_dodges(trace: Trace, stop: int) -> collections.Counter:
    """The last phase's splash dodges of bots begun before `stop` while a beacon ran: `near` where a beaconed player
    froze within SPLASH_YD of where the dodge began, `needless` where none did, and the ms of those."""
    start = last_start(trace)
    members = bots(trace, ("melee", "ranged", "heal", "tank"))
    beacons = [(who, low, high) for who, low, high in aura_windows(trace, (FROST_BEACON,)) if start <= low < stop]
    pos = Positions(trace, roster_guids(trace))
    out: collections.Counter = collections.Counter()
    for guid, spans in spans_of(trace, "sg.splash").items():
        for value, at, until in spans:
            here = pos.at(guid, at)
            running = [pos.at(who, high - DROP_SLACK_MS) for who, low, high in beacons if low <= at <= high]
            if guid not in members or value != SPLASH_DODGE or not start <= at < stop or not here or not running:
                continue
            if any(there and apart(here, there) < SPLASH_YD for there in running):
                out["near"] += 1
            else:
                out["needless"] += 1
                out["needless ms"] += until - at
    return out


def backlash_spread(trace: Trace, stop: int) -> collections.Counter:
    """The last phase's Backlash hits before `stop`: on the bot whose Instability ran out (`own`), on another carrier
    of Unchained Magic (`carrier`), on anyone else (`others`), those also by what the burst's carrier did
    (`from ...`)."""
    start = last_start(trace)
    notes = {key: spans_of(trace, f"sg.{key}") for key in ("beacon", "cold", "unchained")}

    def doing(guid: int, when: int) -> str:
        if when - start < START_BURST_MS:
            return "the phase's start"
        if not off(span_value(notes["beacon"], guid, when)):
            return "a beaconed one"
        if not off(span_value(notes["cold"], guid, when)):
            return "a Cold run"
        words = span_value(notes["unchained"], guid, when).split()
        return " ".join(words[:2]) if words[:1] == ["spot"] else "no place"

    roster = roster_guids(trace)
    carried = aura_windows(trace, (UNCHAINED_MAGIC,))
    drops = collections.defaultdict(list)
    for rec in trace.of("aura"):
        if rec.get("sp") == INSTABILITY and rec.get("r"):
            drops[rec["d"]].append(rec["t"])
    out: collections.Counter = collections.Counter()
    for rec in trace.of("dmg"):
        guid, when = rec.get("d"), rec["t"]
        if rec.get("sp") in BACKLASH and guid in roster and start <= when < stop:
            own = any(abs(at - when) <= DROP_SLACK_MS for at in drops[guid])
            side = "own" if own else "carrier" if held_at(carried, guid, when) else "others"
            out[side] += 1
            if side == "others":
                near = min(((abs(at - when), who) for who, times in drops.items() for at in times), default=(0, None))
                known = near[1] is not None and near[0] <= DROP_SLACK_MS
                out["from " + (doing(near[1], when - IN_FLIGHT_MS) if known else "nobody seen")] += 1
    return out


class Aims(NamedTuple):
    seconds: float
    lost: float
    tank: float | None
    sixth: float | None
    counts: collections.Counter
    hides: list[tuple[str, float]]


def aims_of(trace: Trace) -> Aims | None:
    """What --aims pools over pulls: the last phase to its SIXTHth death, its length and her health lost in it, the
    first tank and the SIXTHth death, counts by `(measure, ...)`, and the seconds of each Mystic Buffet hide."""
    start, boss = last_start(trace), boss_guid(trace)
    if start is None or boss is None:
        return None
    falls = last_falls(trace)
    stop = last_stop(trace, falls)
    others = bots(trace, ("melee", "ranged", "heal"))
    play = Play(trace, others | {boss})
    levels = stack_levels(trace, MYSTIC_BUFFET)
    counts: collections.Counter = collections.Counter()

    def doing(guid: int, when: int) -> str:
        return (play.healing if trace.roles[guid] == "heal" else play.fighting)(guid, when)

    for guid in others:
        role = trace.roles[guid]
        for when in range(start, stop, PLAY_STEP_MS):
            if play.up(guid, when):
                level = level_at(levels, guid, when)
                counts["time", role, doing(guid, when)] += PLAY_STEP_MS
                counts["up", role] += PLAY_STEP_MS
                counts["stacks", role] += PLAY_STEP_MS * level
                counts["deep", role] += PLAY_STEP_MS * (level >= DEEP_STACKS)
                if (role == "heal" and held_at(play.carried, guid, when)
                        and play.note("unchained", guid, when).split()[:2] in HEAL_PLACES):
                    counts["place", "all"] += PLAY_STEP_MS
                    counts["place", "shared"] += PLAY_STEP_MS * any(
                        who != guid and held_at(play.carried, who, when) and play.up(who, when)
                        and apart(play.pos.at(guid, when), play.pos.at(who, when)) <= BACKLASH_YD for who in others)
    for rec in trace.of("cast"):
        guid, when = rec.get("s"), rec["t"]
        if (guid in others and start <= when < stop and not rec.get("tr") and play.up(guid, when)
                and (trace.roles[guid] == "heal" or rec.get("tgt") == boss)):
            counts["casts", trace.roles[guid], doing(guid, when)] += 1
    roster = roster_guids(trace)
    for rec in trace.of("heal"):
        guid, when = rec.get("s"), rec["t"]
        if (guid in others and trace.roles[guid] == "heal" and start <= when < stop and rec.get("d") in roster
                and play.up(guid, when)):
            counts["healed", doing(guid, when)] += max((rec.get("a") or 0) - (rec.get("oh") or 0), 0)
    ticks = buffet_ticks(trace, stop)
    counts["ticks"], counts["covered"] = ticks.cast, ticks.covered
    for name, rows in (("missed", ticks.hidden), ("hit", ticks.hit), ("dodge", splash_dodges(trace, stop)),
                       ("Backlash", backlash_spread(trace, stop))):
        for key, count in rows.items():
            counts[name, key] += count
    walkers = Positions(trace, bots(trace, ("ranged",)))
    for rec in trace.of("move"):
        here = walkers.at(rec.get("g"), rec["t"]) if start <= rec["t"] < stop else None
        if here and rec.get("by", "").startswith(STAND_WALK) and "x" in rec:
            counts["walk", apart(here, (0, rec["x"], rec["y"])) > LONG_WALK_YD] += 1
    for swap in last_swaps(trace):
        if swap.at < stop:
            counts["swaps"] += 1
            counts["clean swaps"] += swap.in_stacks == 0
    tanks = spans_of(trace, "sg.tank")
    for at, _, spell, target in external_casts(trace):
        if spell == GUARDIAN_SPIRIT and start <= at < stop:
            counts["spirits"] += 1
            counts["stray spirits"] += target != holder_at(tanks, at)
    unstable = aura_windows(trace, (INSTABILITY,))
    for index, fall in enumerate(falls):
        for part in ("deaths",) + (("first deaths",) if index < SIXTH else ()):
            counts[part, "all"] += 1
            counts[part, "frost"] += trace.spells.get(fall.cause) in FROST_FALLS
            counts[part, "Backlash"] += fall.cause in BACKLASH
            counts[part, "carriers"] += (held_at(play.carried, fall.guid, fall.at - 1)
                                         or held_at(unstable, fall.guid, fall.at - 1))
    hides = [(trace.roles[guid], (min(until, stop) - at) / 1000) for guid, spans in play.spans["hide"].items()
             if guid in others for value, at, until in spans if value.startswith("buffet ") and start <= at < stop]
    before, after = play.pos.at(boss, start), play.pos.at(boss, stop)
    tank = next((fall for fall in falls if trace.roles.get(fall.guid) == "tank"), None)
    return Aims((stop - start) / 1000, before[4] - after[4] if before and after else 0.0,
                (tank.at - start) / 1000 if tank else None,
                (stop - start) / 1000 if len(falls) >= SIXTH else None, counts, hides)


def aims_text(rows: list[Aims]) -> list[str]:
    """One line per measure over these last phases, its aim in brackets."""
    counts = sum((row.counts for row in rows), collections.Counter())
    pulls = len(rows)
    share = lambda part, whole: f"{part / whole:.0%}" if whole else "-"
    middle = lambda values: f"{statistics.median(values):.1f}" if values else "-"
    of = lambda key: share(counts["missed", key], counts["missed", key] + counts["hit", key])
    tanks = [row.tank for row in rows if row.tank is not None]
    sixths = [row.sixth for row in rows if row.sixth is not None]
    others = ("ranged", "melee", "heal")
    whole = sum(counts["up", role] for role in others)
    hides = by_role([hide for row in rows for hide in row.hides])
    deaths = lambda part: (f"Frost Aura or Chilled {counts[part, 'frost']}, Backlash {counts[part, 'Backlash']}, "
                           f"carriers {counts[part, 'carriers']} of {counts[part, 'all']}")
    lines = [
        f"to the {SIXTH}th death  median {middle(sixths)} s in {len(sixths)} of {pulls}, "
        f"{middle([row.lost for row in rows])}% of her health lost by then [110 s, 27%]",
        f"first tank death  median {middle(tanks)} s in {len(tanks)} of {pulls} [75 s or later]",
        f"Mystic Buffet casts  {counts['ticks']}, a tomb covered {counts['covered']}; out of her sight there ranged "
        f"{of('ranged')}, healers {of('heal')}, melee {of('melee')}, the free tank {of('tank')} [75%, 70%, 40%, 75%]",
        f"stacks  {sum(counts['stacks', role] for role in others) / whole if whole else 0:.2f} on average off the "
        f"tanks, melee at {DEEP_STACKS} or more {share(counts['deep', 'melee'], counts['up', 'melee'])} of the time "
        f"[0.8, 10%]",
        "hides  median " + (", ".join(f"{role} {seconds:.1f} s" for role, seconds in hides.items()) or "-")
        + " [ranged 3.5 s, melee 5 s]",
        f"splash dodges  {counts['dodge', 'needless'] / pulls:.1f} a pull with nobody frozen within {SPLASH_YD:g} yd, "
        f"{counts['dodge', 'needless ms'] / 1000 / pulls:.1f} s; {counts['dodge', 'near'] / pulls:.1f} with somebody "
        f"[5]",
        f"ranged walks to the stand  {counts['walk', True] / pulls:.1f} a pull over {LONG_WALK_YD:g} yd, "
        f"{counts['walk', False] / pulls:.1f} shorter [8]",
    ]
    for role in ("ranged", "melee"):
        up = counts["up", role]
        jobs = collections.Counter({key[2]: ms for key, ms in counts.items() if key[:2] == ("time", role)})
        casts = sum(count for key, count in counts.items() if key[:2] == ("casts", role))
        lines.append(f"{role} time  " + (", ".join(f"{job} {share(ms, up)}" for job, ms in jobs.most_common()) or "-")
                     + (f"; {casts * 1000 / up:.2f} casts on her a second" if up else "")
                     + (" [on her 40%]" if role == "ranged" else ""))
    up = counts["up", "heal"]
    jobs = collections.Counter({key[2]: ms for key, ms in counts.items() if key[:2] == ("time", "heal")})
    lines.append("healer time  " + ("; ".join(
        f"{job} {share(ms, up)}, {counts['casts', 'heal', job] * 1000 / ms:.2f} casts and "
        f"{counts['healed', job] / ms:.1f}k a second" for job, ms in jobs.most_common()) or "-")
        + " [carrier 20%, silent carriers 25% in all]")
    sources = sorted(((count, key[1][5:]) for key, count in counts.items()
                      if key[0] == "Backlash" and key[1].startswith("from ")), key=lambda row: (-row[0], row[1]))
    bursts = "".join(f"{', ' if index else ': from '}{source} {count / pulls:.1f}"
                     for index, (count, source) in enumerate(sources))
    lines += [
        f"Backlash hits  {counts['Backlash', 'own'] / pulls:.1f} a pull on the bot itself, "
        f"{counts['Backlash', 'carrier'] / pulls:.1f} on another carrier, "
        f"{counts['Backlash', 'others'] / pulls:.1f} on anyone else [6 on anyone else]" + bursts,
        f"heal places  {counts['place', 'all'] / 1000 / pulls:.0f} s a pull held by carriers, another carrier within "
        f"{BACKLASH_YD:g} yd {share(counts['place', 'shared'], counts['place', 'all'])} of it [25%]",
        f"deaths  {deaths('deaths')}; of the first {SIXTH} {deaths('first deaths')}",
        f"swaps  {counts['clean swaps']} of {counts['swaps']} to a tank without a stack [75%]",
        f"Guardian Spirits  {counts['stray spirits']} of {counts['spirits']} off the holder [0]",
    ]
    return lines


def show_aims(trace: Trace) -> None:
    if refuse(trace, "AIMS"):
        return
    row = aims_of(trace)
    if row is None:
        print(f"  no last phase in {PHASE}")
        return
    print(f"  the last phase to its {SIXTH}th death or the pull's end, each measure's aim over a window in brackets\n")
    for line in aims_text([row]):
        print(f"    {line}")


def healer_mana(trace: Trace, when: int) -> tuple[float, float] | None:
    """The living healers' mean mana and the lowest one's, percent, at the last snapshot by `when`."""
    healers = {guid for guid in roster_guids(trace) if trace.roles.get(guid) == "heal"}
    snaps = [snap for snap in frames(trace) if snap["t"] <= when]
    power = [row[6] for row in snaps[-1].get("u", [])
             if row[0] in healers and len(row) > 6 and row[5] > 0] if snaps else []
    return (statistics.mean(power), min(power)) if power else None


def ahead_row(trace: Trace) -> dict:
    """What the heals timed before her hits are judged by, one pull to the last phase's SIXTHth death: her swings and
    breaths on a tank with a cast heal under way by phase, tanks dead from health, each breath against its read size,
    healer mana as the last phase starts and stops, and its deaths before the first tank's."""
    start, boss = last_start(trace), boss_guid(trace)
    stop = last_stop(trace, last_falls(trace)) if start is not None else icc.pull_end(trace)
    tanks = {guid for guid in roster_guids(trace) if trace.roles.get(guid) == "tank"}
    healed = UnderWay(trace, AHEAD, icc.pull_end(trace))
    phase = lambda when: "last" if start is not None and when >= start else "ground"
    read = spans_of(trace, BREATH_READ)
    under: collections.Counter = collections.Counter()
    fits = []
    for rec in trace.of("dmg"):
        guid, when, spell = rec.get("d"), rec["t"], rec.get("sp", 0)
        if boss is None or rec.get("s") != boss or guid not in tanks or not 0 <= when < stop:
            continue
        what = "breaths" if spell in FROST_BREATH else "swings" if spell in (0, CLEAVE) else None
        if what is None:
            continue
        under[phase(when), what] += 1
        under[phase(when), what, "healed"] += healed(guid, when - 1)
        said = [int(value) for value, at, until in read.get(guid, [])
                if value.isdigit() and at <= when <= until + BREATH_READ_MS]
        if what == "breaths" and said:
            fits.append((rec.get("a", 0) + rec.get("ab", 0)) / said[-1])
    fell = [death["t"] for death in combat_deaths(trace) if start is not None and start <= death["t"] < stop]
    tank = min((death["t"] for death in combat_deaths(trace) if death["g"] in tanks and death["t"] in fell),
               default=stop)
    return {**prediction_row(trace, AHEAD, SPIKE), "size": icc.difficulty(trace), "under": under, "fits": fits,
            "bursts": [{**death, "phase": phase(death["t"]), "under": healed(death["tank"], death["first"] - 1),
                        "breath": any(rec.get("sp") in FROST_BREATH for rec in death["hits"])}
                       for death in burst_deaths(trace)],
            "mana": tuple(healer_mana(trace, when) for when in (start, stop)) if start is not None else (None, None),
            "last ms": stop - start if start is not None else 0,
            "held ms": tank - start if start is not None else 0, "lost": sum(when < tank for when in fell),
            "quality": quality_row(trace, AHEAD, SPIKE, [(0, stop)])}


def ahead_text(rows: list[dict]) -> list[str]:
    """`ahead_row` over pulls of one difficulty, each figure beside its value before those heals, its aim and its
    back-out."""
    marks = AHEAD_MARKS.get(rows[0]["size"], {})
    mark = lambda key: f" [{marks[key]}]" if key in marks else ""
    bursts = [death for row in rows for death in row["bursts"]]
    under = sum((row["under"] for row in rows), collections.Counter())
    part = lambda phase, what: (f"{under[phase, what, 'healed'] / under[phase, what]:.0%} of {under[phase, what]} {what}"
                                if under[phase, what] else f"- of 0 {what}")
    fits = sorted(fit for row in rows for fit in row["fits"])
    mana = []
    for index in (0, 1):
        seen = [row["mana"][index] for row in rows if row["mana"][index] is not None]
        mana.append(f"{statistics.mean(mean for mean, _ in seen):.0f}% and the lowest healer's median "
                    f"{statistics.median(low for _, low in seen):.0f}%" if seen else "-")
    held = max(sum(row["held ms"] for row in rows) / 60000, 1 / 60)
    return [
        f"a tank dead within 4 s from 60% or more, the raid up  {sum(bool(row['bursts']) for row in rows)} of "
        f"{len(rows)} pulls, {len(bursts)} deaths, {sum(death['phase'] == 'last' for death in bursts)} in the last "
        f"phase, a breath in {sum(death['breath'] for death in bursts)}, a cast heal under way at the first hit in "
        f"{sum(death['under'] for death in bursts)}" + mark("bursts"),
        f"a cast heal under way, last phase  {part('last', 'swings')}, {part('last', 'breaths')}"
        + mark("last"),
        f"the same on the ground, spikes alone  {part('ground', 'swings')}, {part('ground', 'breaths')}" + mark("ground"),
        "her breath against the size read as it began  " + (
            f"{len(fits)} landed at a median {statistics.median(fits):.0%} of it, "
            f"{sum(fit > BREATH_OVER for fit in fits)} over it" if fits else "none read") + " [none over]",
        f"healer mana  {mana[0]} as the last phase starts, {mana[1]} at its {SIXTH}th death or the end" + mark("mana"),
        f"deaths before the first tank's in the last phase  {sum(row['lost'] for row in rows) / held:.2f} a minute"
        + mark("lost"),
        ahead_line(rows, max(sum(row["last ms"] for row in rows) / 60000, 1 / 60)),
        spike_line(rows),
        *quality_lines([row["quality"] for row in rows], marks),
    ]


def show_ahead(trace: Trace) -> None:
    if refuse(trace, "HEALS AHEAD"):
        return
    row = ahead_row(trace)
    for line in ahead_text([row]):
        print(f"    {line}")
    if row["healers"]:
        print("    cast ahead by  " + ", ".join(f"{trace.name(guid)} {count}"
                                                for guid, count in row["healers"].most_common()))
    for death in row["bursts"]:
        print(f"    {clock(death['t'])} {trace.name(death['tank'])}: {len(death['hits'])} hits in "
              f"{(death['t'] - death['first']) / 1000:.1f} s for {death['damage'] // 1000}k"
              f"{', a breath in them' if death['breath'] else ''}; {'a' if death['under'] else 'no'} cast heal under way "
              f"at the first")


def dealt_split(trace: Trace, dealers: dict[str, set[int]], tombs: set[int], start: int, stop: int) -> collections.Counter:
    """Damage dealt between two moments by `(role, "tomb")` and `(role, "her")`, pets with their owners: the hits on
    those tombs, and what else each bot's snapshot total grew by."""
    out: collections.Counter = collections.Counter()
    roles = {guid: role for role, guids in dealers.items() for guid in guids}
    before, after = {}, {}
    for snap in frames(trace):
        if snap["t"] > stop:
            break
        for row in snap.get("u", []):
            if row[0] in roles and len(row) > 11:
                after[row[0]] = row[11]
                if snap["t"] <= start:
                    before[row[0]] = row[11]
    for guid, total in after.items():
        out[roles[guid], "her"] += total - before.get(guid, 0)
    for rec in trace.of("dmg"):
        source = rec.get("s")
        role = roles.get(trace.owners.get(source, source))
        if role and rec.get("d") in tombs and start < rec["t"] <= stop:
            out[role, "tomb"] += rec.get("a", 0) or 0
            out[role, "her"] -= rec.get("a", 0) or 0
    return out


def cleave_row(trace: Trace) -> dict | None:
    """What the melee's place beside the tomb is judged by, one pull's last phase to its SIXTHth death: each damage
    dealer's time by what it can hit, the damage on her and on tombs, the tombs' lives, the ranged asked to help with
    one and the players frozen without a beacon of their own."""
    start, boss = last_start(trace), boss_guid(trace)
    if start is None or boss is None:
        return None
    stop = last_stop(trace, last_falls(trace))
    dealers = {role: bots(trace, (role,)) for role in ("melee", "ranged")}
    lives = [life for life in last_lives(trace) if life.landed < stop]
    tombs = {str(life.tomb & 0xFFFFFFFF): life.tomb for life in lives}
    play = Play(trace, dealers["melee"] | dealers["ranged"] | set(tombs.values()) | {boss})
    stands = lambda when: any(life.landed <= when < life.gone for life in lives)

    def melee_job(guid: int, when: int) -> str:
        me, her = play.pos.at(guid, when), play.pos.at(boss, when)
        rule, *named = play.note("target", guid, when).split()
        tomb = tombs.get(named[0]) if named and rule in TOMB_TARGETS else None
        if tomb and apart(me, play.pos.at(tomb, when)) <= CLEAVE_TOMB_YD + CLEAVE_SLACK_YD:
            return "on a tomb"
        if rule == "boss" and apart(me, her) <= CLEAVE_HER_YD + CLEAVE_SLACK_YD:
            return "in front of her" if in_front(her, me) else "on her"
        job = play.fighting(guid, when)
        if job != "chilled":
            return job if job in ("hidden", "beaconed", "in the Cold's run") else "walking"
        return ("chilled beside a tomb" if stands(when)
                else "chilled between tombs" if lives and when >= lives[0].landed else "chilled before the first tomb")

    time: collections.Counter = collections.Counter()
    for role, guids in dealers.items():
        for guid in guids:
            for when in range(start, stop, PLAY_STEP_MS):
                if play.up(guid, when):
                    time[role, "up"] += PLAY_STEP_MS
                    time[role, melee_job(guid, when) if role == "melee" else play.fighting(guid, when)] += PLAY_STEP_MS
    helped = sum(min(until, stop) - max(at, start) for spans in spans_of(trace, "sg.tombhands").values()
                 for value, at, until in spans if value == "1" and max(at, start) < min(until, stop))
    return {"size": icc.difficulty(trace), "ms": stop - start, "time": time, "lives": lives, "helped": helped,
            "stood": sum(min(life.gone, stop) - life.landed for life in lives),
            "dealt": dealt_split(trace, dealers, set(tombs.values()), start, stop),
            "frozen": sum(when < stop for when, _ in last_frozen(trace))}


def cleave_text(rows: list[dict]) -> list[str]:
    """`cleave_row` over pulls of one difficulty, each figure beside its value before that place, its aim and its
    back-out."""
    marks = CLEAVE_MARKS.get(rows[0]["size"], {})
    mark = lambda key: f" [{marks[key]}]" if key in marks else ""
    time, dealt = (sum((row[key] for row in rows), collections.Counter()) for key in ("time", "dealt"))
    share = lambda role, *jobs: (sum(time[role, job] for job in jobs) / time[role, "up"] if time[role, "up"] else 0.0)
    waits = {job: share("melee", job) for (role, job) in time
             if role == "melee" and job not in ("up", "on her", "in front of her", "on a tomb")}
    worst = ", ".join(f"{job} {part:.0%}" for job, part in sorted(waits.items(), key=lambda row: -row[1]))
    seconds = max(sum(row["ms"] for row in rows) / 1000, 1.0)
    rate = lambda role: (f"{role} {dealt[role, 'her'] / seconds / 1000:.1f}k on her, "
                         f"{dealt[role, 'tomb'] / seconds / 1000:.1f}k on tombs")
    lives = [life for row in rows for life in row["lives"] if life.lead is not None and not life.early]
    middle = lambda values: f"{statistics.median(values) / 1000:.1f}" if lives else "-"
    frozen = [row["frozen"] for row in rows]
    lines = [
        f"melee time  on her {share('melee', 'on her', 'in front of her'):.0%}, in her front half "
        f"{share('melee', 'in front of her'):.0%}, on a tomb {share('melee', 'on a tomb'):.0%}, on neither "
        f"{sum(waits.values()):.0%}" + (f": {worst}" if worst else "") + mark("melee"),
        f"ranged time  on her {share('ranged', 'on her'):.0%}, on a tomb {share('ranged', 'on a tomb'):.0%}, hidden "
        f"{share('ranged', 'hidden'):.0%}" + mark("ranged"),
        f"damage a second, pets with their owners  {rate('melee')}; {rate('ranged')}" + mark("dealt"),
        f"tombs  {len(lives)} with another after them stood {middle([life.gone - life.landed for life in lives])} s, "
        f"{middle([life.over for life in lives])} s over {TOMB_FLOOR_PCT}%, gone "
        f"{middle([life.lead for life in lives])} s before the next, "
        f"{sum(life.lead < OLD_TOMB_LEAD_MS for life in lives)} under {OLD_TOMB_LEAD_MS / 1000:g} s" + mark("tombs"),
        f"ranged asked to help with a tomb  "
        f"{sum(row['helped'] for row in rows) / max(sum(row['stood'] for row in rows), 1):.1f} on average while one "
        f"stands" + mark("hands"),
        f"frozen without a beacon  {sum(frozen)} in {sum(count > 0 for count in frozen)} of {len(rows)} pulls"
        + mark("frozen"),
    ]
    return lines


def show_cleave(trace: Trace) -> None:
    if refuse(trace, "CLEAVE"):
        return
    row = cleave_row(trace)
    if row is None:
        print(f"  no last phase in {PHASE}")
        return
    for line in cleave_text([row]):
        print(f"    {line}")
    for life in row["lives"]:
        print(f"    tomb {life_text(life)}")


def light_row(trace: Trace) -> dict | None:
    """Where the holy paladins' Beacon of Light sits, one pull to the last phase's SIXTHth death: each living paladin's
    time by phase with it on her tank and, without, by what kept it off; the wait from each new holder to its beacon,
    the beacon casts, whom his direct heals reach and his mana as the last phase starts and stops."""
    paladins = {guid for guid in bots(trace, ("heal",)) if classes(trace).get(guid) == CLASS_PALADIN}
    if not paladins:
        return None
    start = last_start(trace)
    stop = last_stop(trace, last_falls(trace)) if start is not None else icc.pull_end(trace)
    tanks = {guid for guid in roster_guids(trace) if trace.roles.get(guid) == "tank"}
    held = beacons(trace, stop)
    lit = lambda paladin, tank, when: any(at <= when < until for at, until in held.get((paladin, tank), []))
    roles = spans_of(trace, "sg.tank")
    play = Play(trace, paladins | tanks)

    def kept_off(paladin: int, tank: int, when: int) -> str:
        me, her_tank = play.pos.at(paladin, when), play.pos.at(tank, when)
        if held_at(play.tombed, paladin, when):
            return "in an ice block"
        if play.silent(paladin, when):
            return "silent"
        if held_at(play.tombed, tank, when) or apart(me, her_tank) > LIGHT_YD:
            return "her tank out of reach"
        return "her tank low" if her_tank[4] < HOLDER_FIRST_PCT else "able"

    time: collections.Counter = collections.Counter()
    for phase, at, until in icc.phase_steps(trace):
        for when in range(at, min(until, stop), PLAY_STEP_MS):
            tank = holder_at(roles, when)
            row = play.pos.at(tank, when)
            if not row or row[4] <= 0:
                continue
            for paladin in paladins:
                if play.pos.at(paladin, when)[4] > 0:
                    time[phase, "up"] += PLAY_STEP_MS
                    time[phase, "her tank" if lit(paladin, tank, when) else kept_off(paladin, tank, when)] += PLAY_STEP_MS

    holds = sorted((at, tank) for tank, spans in roles.items() for value, at, _ in spans if value == "1" and at < stop)
    waits = []
    for (at, tank), (until, _) in zip(holds, [*holds[1:], (stop, None)]):
        for paladin in paladins:
            if at > 0 and not lit(paladin, tank, at):
                waits.append(next((max(began, at) - at for began, _ in held.get((paladin, tank), [])
                                   if at <= began < until), None))

    casts: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("sp") == BEACON_OF_LIGHT and rec.get("s") in paladins and 0 <= rec["t"] < stop:
            casts[rec["s"]].append(rec)
    again = sum(later["t"] - early["t"] < LIGHT_EARLY_MS and later.get("tgt") == early.get("tgt")
                and lit(paladin, early.get("tgt"), later["t"] - 1)
                for paladin, rows in casts.items() for early, later in zip(rows, rows[1:]))

    copies: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("heal"):
        if rec.get("sp") in BEACON_COPIES and rec.get("s") in paladins:
            copies[rec["s"]].append(rec)
    heals: collections.Counter = collections.Counter()
    for rec in trace.of("heal"):
        paladin, when = rec.get("s"), rec["t"]
        if paladin not in paladins or not 0 <= when < stop or rec.get("sp") == INFUSION_HOT:
            continue
        if rec.get("sp") in BEACON_COPIES or trace.spells.get(rec.get("sp")) not in BEACON_HEALS:
            continue
        tank = holder_at(roles, when)
        copied = next((copy.get("d") for copy in copies[paladin] if abs(copy["t"] - when) <= COPY_MS), None)
        heals["all"] += 1
        heals["directly" if rec.get("d") == tank else "copied" if copied == tank else "other copy" if copied
              else "no copy"] += 1

    mana = []
    for when in (start, stop) if start is not None else ():
        snap = next((snap for snap in reversed(list(frames(trace))) if snap["t"] <= when), {})
        mana.append([row[6] for row in snap.get("u", []) if row[0] in paladins and len(row) > 6 and row[5] > 0])
    return {"size": icc.difficulty(trace), "ms": stop, "paladins": len(paladins), "time": time, "waits": waits,
            "casts": sum(map(len, casts.values())), "again": again, "heals": heals, "mana": mana or [[], []]}


def light_text(rows: list[dict]) -> list[str]:
    """`light_row` over pulls of one difficulty, each figure beside its value before the beacon followed her tank, its
    aim and its back-out."""
    marks = LIGHT_MARKS.get(rows[0]["size"], {})
    mark = lambda key: f" [{marks[key]}]" if key in marks else ""
    time, heals = (sum((row[key] for row in rows), collections.Counter()) for key in ("time", "heals"))
    share = lambda phase, what: time[phase, what] / time[phase, "up"]
    lines = []
    for phase in ("ground", "last", "air"):
        if time[phase, "up"]:
            off_her = sorted(((share(phase, why), why) for part, why in time
                              if part == phase and why not in ("up", "her tank")), reverse=True)
            lines.append(f"{phase}  on her tank {share(phase, 'her tank'):.0%} of the paladin's time alive"
                         + (", off it " + ", ".join(f"{why} {part:.0%}" for part, why in off_her) if off_her else "")
                         + mark(phase))
    waits = [wait for row in rows for wait in row["waits"]]
    came = [wait for wait in waits if wait is not None]
    per = max(sum(row["paladins"] for row in rows), 1)
    part = lambda *what: f"{sum(heals[kind] for kind in what) / heals['all']:.0%}" if heals["all"] else "-"
    mana = ["{:.0f}%".format(statistics.median(seen)) if seen else "-"
            for seen in ([power for row in rows for power in row["mana"][index]] for index in (0, 1))]
    return [
        *lines,
        f"new holders without it  {len(waits)}, it came to {len(came)}"
        + (f" after a median {statistics.median(came) / 1000:.1f} s" if came else "") + mark("waits"),
        f"beacon casts  {sum(row['casts'] for row in rows) / per:.1f} a paladin, "
        f"{sum(row['again'] for row in rows)} on the tank that had it for under {LIGHT_EARLY_MS // 1000} s"
        + mark("casts"),
        f"his {heals['all']} direct heals  {part('directly', 'copied')} reach her tank, {part('copied')} as a copy; "
        f"{part('other copy')} copied to the other, {part('no copy')} without a copy" + mark("heals"),
        f"his mana  {mana[0]} as the last phase starts, {mana[1]} at its {SIXTH}th death or the end" + mark("mana"),
    ]


def show_light(trace: Trace) -> None:
    if refuse(trace, "LIGHT"):
        return
    row = light_row(trace)
    if row is None:
        print("  no holy paladin bot")
        return
    for line in light_text([row]):
        print(f"    {line}")


class SwapHealth(NamedTuple):
    swaps: int
    hurt: int
    lost: int
    waits: list[int]
    wait_deaths: int


def swap_picked(steps: dict[int, list[tuple[str, int, int]]], swap: Swap) -> int:
    """When the bots picked the incoming tank, its sg.swap steps' start, or the hand-over where it took none."""
    picked = None
    for value, start, _ in steps.get(swap.into, []):
        if start > swap.at:
            break
        if value not in SWAP_STEPS:
            picked = None
        elif picked is None:
            picked = start
    return swap.at if picked is None else picked


def swap_health(trace: Trace) -> SwapHealth | None:
    """The last phase's swaps, those onto a tank picked under SWAP_HURT_PCT with the outgoing one healthier, the tanks
    of those dead within SWAP_LOST_MS of the hand-over, how long each swap waited for a hurt tank (sg.swap hurt, to that
    tank's own death at most), and the holders that died in a wait."""
    start = last_start(trace)
    if start is None:
        return None
    tanks = spans_of(trace, "sg.tank")
    steps = spans_of(trace, "sg.swap")
    pos = Positions(trace, set(tanks))
    died = [(rec.get("g"), rec["t"]) for rec in death_records(trace)]
    swaps = last_swaps(trace)
    hurt = [swap for swap in swaps for picked in [swap_picked(steps, swap)]
            if (into := pos.at(swap.into, picked)) and (out := pos.at(swap.out, picked))
            and into[4] < min(SWAP_HURT_PCT, out[4])]
    lost = sum(any(who == swap.into and swap.at <= when <= swap.at + SWAP_LOST_MS for who, when in died)
               for swap in hurt)
    waits = [(at, min([until] + [when for who, when in died if who == guid and at <= when <= until]))
             for guid, spans in steps.items() for value, at, until in spans if value == "hurt" and at >= start]
    dead = sum(any(who == holder_at(tanks, at) and at <= when <= until + TICK_MS for who, when in died)
               for at, until in waits)
    return SwapHealth(len(swaps), len(hurt), lost, [until - at for at, until in waits], dead)


def swap_health_text(rows: list[SwapHealth]) -> str:
    waits = [wait / 1000 for row in rows for wait in row.waits]
    return (f"{sum(row.swaps for row in rows)} swap(s), {sum(row.hurt for row in rows)} onto a tank picked "
            f"under {SWAP_HURT_PCT:g}% with the outgoing one healthier, {sum(row.lost for row in rows)} of those dead "
            f"within {SWAP_LOST_MS // 1000} s; {len(waits)} wait(s) for a hurt tank"
            + (f", median {statistics.median(waits):.1f} s, {sum(row.wait_deaths for row in rows)} with the holder "
               f"dead in it" if waits else ""))


class OpeningThreat(NamedTuple):
    tricks: int
    braked: int
    turned: int


def opening_threat(trace: Trace) -> OpeningThreat:
    """Tricks of the Trade on a non-tank in the first OPENING_MS, those whose target braked within TRICKS_BRAKE_MS, and
    whether she turned to a non-tank between OPENING_TANK_MS and OPENING_MS with every tank up."""
    boss = boss_guid(trace)
    members = bots(trace, ("melee", "ranged", "heal"))
    brakes = spans_of(trace, "sg.brake")
    tricks = [(rec["t"], rec["tgt"]) for rec in trace.of("cast")
              if rec.get("sp") == TRICKS_THREAT and rec["t"] < OPENING_MS and rec.get("tgt") in members]
    braked = sum(any(value == "1" and at < start <= at + TRICKS_BRAKE_MS for value, start, _ in brakes.get(guid, []))
                 for at, guid in tricks)
    lost = min((rec["t"] for rec in death_records(trace) if trace.roles.get(rec.get("g")) == "tank"), default=EVER[1])
    turned = any(row[0] == boss and len(row) > 7 and row[7] in members for rec in trace.of("snap")
                 if OPENING_TANK_MS <= rec["t"] < min(OPENING_MS, lost) for row in rec.get("u", []))
    return OpeningThreat(len(tricks), braked, int(turned))


def landing_swings(trace: Trace) -> tuple[int, int]:
    """Her landings after an air phase with a swing at a player in LANDING_SWING_MS, and those whose first hit a
    non-tank."""
    boss, roster = boss_guid(trace), roster_guids(trace)
    steps = icc.phase_steps(trace)
    lands = [start for (value, start, _), before in zip(steps[1:], steps) if before[0] == "air" != value]
    swings = sorted((rec["t"], rec["d"]) for rec in trace.of("dmg")
                    if boss and rec.get("s") == boss and not rec.get("sp") and rec.get("d") in roster)
    firsts = [next((guid for at, guid in swings if LANDING_SWING_MS[0] <= at - land <= LANDING_SWING_MS[1]), None)
              for land in lands]
    struck = [guid for guid in firsts if guid is not None]
    return len(struck), sum(trace.roles.get(guid) != "tank" for guid in struck)


class TankLoss(NamedTuple):
    ready: dict[int, bool]
    fell: bool
    covered: bool
    moved: list[float]


def tank_loss(trace: Trace) -> TankLoss | None:
    """Each healer's external and whether it is off cooldown as the last phase starts; whether a tank falls in it before
    the sixth death, and whether one was ready for the first to; how far she moves in the HOLDER_FALL_MS after each."""
    start = last_start(trace)
    if start is None:
        return None
    sight = HealSight(trace)
    pressed = external_casts(trace)
    kits = [(member["g"], spell) for member in trace.header.get("roster", []) if member.get("g") in sight.healers
            for spell in EXTERNAL_CLASS.get(member.get("c"), ())
            if EXTERNAL_SPEC.get(spell, member.get("s")) == member.get("s")]
    ready = {spell: not any(who == guid and used == spell and at < start < at + EXTERNAL_COOLDOWN_MS[spell]
                            for at, who, used, _ in pressed) for guid, spell in kits}
    falls = [fall for fall in last_falls(trace)[:SIXTH - 1] if trace.roles.get(fall.guid) == "tank"]
    boss = boss_guid(trace)
    pos = Positions(trace, {boss})
    moved = [apart(before, after) for fall in falls
             if (before := pos.at(boss, fall.at)) and (after := pos.at(boss, fall.at + HOLDER_FALL_MS))]
    covered = bool(falls) and bool(ready_externals(trace, sight, pressed, falls[0].at - TICK_MS, falls[0].guid))
    return TankLoss(ready, bool(falls), covered, moved)


def tank_loss_text(openings: list[OpeningThreat], losses: list[TankLoss]) -> list[str]:
    lines = [f"opening  {sum(row.braked for row in openings)} of {sum(row.tricks for row in openings)} Tricks targets "
             f"braked within {TRICKS_BRAKE_MS // 1000} s, she turned to a non-tank in "
             f"{sum(row.turned for row in openings)} of {len(openings)} pull(s)"]
    if not losses:
        return lines
    ready = ", ".join(f"{EXTERNAL_NAMES[spell]} {sum(row.ready.get(spell, False) for row in losses)} of "
                      f"{sum(spell in row.ready for row in losses)}" for spell in EXTERNALS)
    moved = [yards for row in losses for yards in row.moved]
    lines.append(f"ready as the last phase starts  {ready}")
    lines.append(f"a tank dead before the {SIXTH}th death  {sum(row.fell for row in losses)} of {len(losses)}, "
                 f"{sum(row.covered for row in losses)} with an external ready"
                 + (f"; she then moved {statistics.median(moved):.0f} yd at the median in {HOLDER_FALL_MS // 1000} s, "
                    f"over 12 yd after {sum(yards > 12 for yards in moved)} of {len(moved)}" if moved else ""))
    return lines


class HealerLoss(NamedTuple):
    fell: int
    burst: int
    place_fell: int
    place_ms: int
    self_heals: int
    tank_casts: int
    hands: int
    hand_deaths: int
    holy_hands: int
    holy_falls: int
    hand_falls: int
    drops: int
    drop_deaths: int
    spirits: int
    visits: int
    visit_deaths: int
    hurt_visits: int
    hurt_deaths: int
    idle_ms: int
    wasted: int
    phase_ms: int
    light_ms: int
    stand_ins: int
    stride_ms: int
    stride_casts: int


def place_visits(rules: dict[int, list[tuple[str, int, int]]], guid: int, start: int, stop: int) -> list[list[int]]:
    """`[from, to]` per stay booked on the tank healers' place, whether held or casting."""
    stays: list[list[int]] = []
    for value, on, off in rules.get(guid, []):
        if not value.startswith(TANK_PLACE) or on >= stop or off <= start:
            continue
        if stays and on - stays[-1][1] <= PLACE_LEAD_MS:
            stays[-1][1] = off
        else:
            stays.append([on, off])
    return stays


def heals_nobody(spell: str) -> bool:
    return spell == DIVINE_FAVOR or ("Totem" in spell and spell != MANA_TIDE) or spell == "Call of the Elements"


def light_time(trace: Trace, start: int, stop: int) -> int:
    """How long a Judgement of Light stood on her, by its casts and LIGHT_LASTS_MS."""
    total, until = 0, start
    for when in sorted(rec["t"] for rec in trace.of("cast")
                       if rec.get("sp") == JUDGEMENT_OF_LIGHT and not rec.get("tr")):
        end = min(when + LIGHT_LASTS_MS, stop)
        total += max(end - max(when, until), 0)
        until = max(until, end)
    return total


def healer_strides(trace: Trace, healers: set[int], start: int, stop: int) -> tuple[int, int]:
    """The time healers without Unchained Magic or a tomb walked, and their casts in it."""
    barred = aura_windows(trace, (UNCHAINED_MAGIC, INSTABILITY, ICE_TOMB))
    walked = [(guid, rec["t"]) for rec in trace.of("snap") if start <= rec["t"] < stop for guid, moving in
              ((row[0], len(row) > 8 and row[8] and row[5] > 0) for row in rec.get("u", []))
              if guid in healers and moving and not held_at(barred, guid, rec["t"])]
    after = {}
    for guid in healers:
        times = [rec["t"] for rec in trace.of("snap") if any(row[0] == guid for row in rec.get("u", []))]
        after[guid] = dict(zip(times, times[1:]))
    spans = [(guid, at, after[guid][at]) for guid, at in walked
             if at in after[guid] and after[guid][at] - at <= STRIDE_GAP_MS]
    casts = sum(1 for rec in trace.of("cast") if rec.get("s") in healers and not rec.get("tr")
                and start <= rec["t"] < stop and held_at(spans, rec["s"], rec["t"]))
    return sum(end - at for _, at, end in spans), casts


def healer_loss(trace: Trace) -> HealerLoss | None:
    """Until the SIXTHth death of the last phase: healers lost, to their own Backlash, and on the tank healers' place,
    which no other healer sees; how long carriers stood there and whom they healed; Hands of Sacrifice on a tank and the
    paladins dead under them, those of healers, the paladins dead within HAND_FALL_MS of pressing, the Hands a living
    paladin's tank dropped early and the tanks dead within DROP_AFTER_MS of that; Guardian Spirits off the tanks from her SPIRIT_SAVE_PCT to the phase. Of the stays booked
    on that place, those begun under PLACE_HURT_PCT and those whose healer died in it or PLACE_AFTER_MS after; the time
    held there without Instability; totems and Divine Favor cast under Unchained Magic, each a stack that heals
    nobody; the phase's length, the time Judgement of Light stood on her, those not from a healer, and healers' walks
    with their casts."""
    start = last_start(trace)
    if start is None:
        return None
    falls = last_falls(trace)
    stop = last_stop(trace, falls)
    boss = boss_guid(trace)
    healers = {guid for guid in roster_guids(trace) if trace.roles.get(guid) == "heal"}
    rules = spans_of(trace, "sg.unchained")
    pos = Positions(trace, healers | {boss})

    def placed(guid: int, when: int) -> bool:
        me, her = pos.at(guid, when), pos.at(boss, when)
        return (span_value(rules, guid, when).startswith(TANK_PLACE) and me is not None and her is not None
                and apart(me, her) >= TANK_PLACE_OFF)

    lost = [fall for fall in falls[:SIXTH] if fall.guid in healers]
    dead = {fall.guid: fall.at for fall in reversed(falls)}
    place_ms = sum(TICK_MS for guid in healers
                   for when in range(start, min(stop, dead.get(guid, stop)), TICK_MS) if placed(guid, when))
    aimed = [(rec["s"], rec["tgt"]) for rec in trace.of("cast")
             if rec.get("s") in healers and rec.get("tgt") and not rec.get("tr") and start <= rec["t"] < stop
             and placed(rec["s"], rec["t"])]
    pressed = external_casts(trace)
    running = aura_windows(trace, (HAND_OF_SACRIFICE,))
    hands = hand_deaths = holy_hands = holy_falls = hand_falls = drops = drop_deaths = 0
    for when, paladin, spell, tank in pressed:
        if spell != HAND_OF_SACRIFICE or trace.roles.get(tank) != "tank" or not start <= when < stop:
            continue
        end = next((off for guid, on, off in running if guid == tank and on - TICK_MS <= when < off), when)
        hands += 1
        died = dead.get(paladin, EVER[1])
        hand_deaths += when <= died <= min(end + HAND_AFTER_MS, stop)
        fell = when <= died <= min(when + HAND_FALL_MS, stop)
        holy_hands += paladin in healers
        holy_falls += fell and paladin in healers
        hand_falls += fell
        if when < end < when + HAND_LASTS_MS - TICK_MS and died > end and dead.get(tank, EVER[1]) > end:
            drops += 1
            drop_deaths += dead.get(tank, EVER[1]) <= min(end + DROP_AFTER_MS, stop)
    spirits = 0
    for when, _, spell, target in pressed:
        her = pos.at(boss, when)
        spirits += (spell == GUARDIAN_SPIRIT and when < start and trace.roles.get(target) != "tank"
                    and her is not None and her[4] <= SPIRIT_SAVE_PCT)
    fallen = [(fall.guid, fall.at) for fall in falls]
    stays = [(guid, on, off) for guid in healers for on, off in place_visits(rules, guid, start, stop)]
    ended = [any(who == guid and on <= when <= off + PLACE_AFTER_MS for who, when in fallen) for guid, on, off in stays]
    came = [pos.at(guid, max(on, start)) for guid, on, _ in stays]
    hurt = [bool(at) and at[4] < PLACE_HURT_PCT for at in came]
    unstable = aura_windows(trace, (INSTABILITY,))
    idle_ms = sum(TICK_MS for guid in healers for when in range(start, min(stop, dead.get(guid, stop)), TICK_MS)
                  if placed(guid, when) and span_value(rules, guid, when).endswith("hold")
                  and not held_at(unstable, guid, when))
    carrying = aura_windows(trace, (UNCHAINED_MAGIC,))
    wasted = sum(1 for rec in trace.of("cast") if rec.get("s") in healers and not rec.get("tr")
                 and start <= rec["t"] < stop and held_at(carrying, rec["s"], rec["t"])
                 and heals_nobody(trace.spells.get(rec["sp"], "")))
    return HealerLoss(len(lost), sum(fall.cause in BACKLASH for fall in lost),
                      sum(placed(fall.guid, fall.at - PLACE_LEAD_MS) for fall in lost), place_ms,
                      sum(who == target for who, target in aimed),
                      sum(trace.roles.get(target) == "tank" for _, target in aimed), hands, hand_deaths,
                      holy_hands, holy_falls, hand_falls, drops, drop_deaths, spirits, len(stays), sum(ended), sum(hurt), sum(map(all, zip(hurt, ended))), idle_ms, wasted,
                      stop - start, light_time(trace, start, stop),
                      sum(1 for rec in trace.of("cast") if rec["sp"] == JUDGEMENT_OF_LIGHT and not rec.get("tr")
                          and rec.get("s") not in healers and start <= rec["t"] < stop),
                      *healer_strides(trace, healers, start, stop))


def healer_loss_text(rows: list[HealerLoss]) -> str:
    total = HealerLoss(*map(sum, zip(*rows)))
    rate = 1e6 * total.place_fell / total.place_ms if total.place_ms else 0.0
    return (f"{total.fell} healer(s) among the first {SIXTH} dead of {len(rows)} last phase(s), {total.burst} to their "
            f"own Backlash; {total.place_fell} on {TANK_PLACE}, {rate:.1f} per 1000 s there, whose carriers cast "
            f"{total.self_heals} on themselves and {total.tank_casts} on tanks; {total.hand_deaths} paladin(s) dead "
            f"under {total.hands} Hand(s) of Sacrifice, dead within {HAND_FALL_MS // 1000} s of one: {total.holy_falls} "
            f"of {total.holy_hands} holy, {total.hand_falls - total.holy_falls} of {total.hands - total.holy_hands} "
            f"others, {total.drop_deaths} tank(s) dead within {DROP_AFTER_MS // 1000} s of {total.drops} dropped; "
            f"{total.spirits} Guardian Spirit(s) off the tanks from her "
            f"{SPIRIT_SAVE_PCT:.0f}% to the phase; {total.visits} stay(s) on {TANK_PLACE}, {total.visit_deaths} ending "
            f"in a death, {total.hurt_visits} and {total.hurt_deaths} of them begun under {PLACE_HURT_PCT:.0f}% health, "
            f"{total.idle_ms / 1000:.0f} s held there without Instability; {total.wasted} totem(s) and {DIVINE_FAVOR}s "
            f"cast by carriers; Judgement of Light on her {total.light_ms / max(total.phase_ms, 1):.0%} of the phase, "
            f"{total.stand_ins} judged by no healer; "
            f"free healers walked {total.stride_ms / 1000:.0f} s at "
            f"{1000 * total.stride_casts / max(total.stride_ms, 1):.2f} casts a second")


class WindowRow(NamedTuple):
    guide: list[tuple[str, str]]
    aims: Aims | None
    ahead: dict
    cleave: dict | None
    light: dict | None
    swaps: SwapHealth | None
    hides: HideHits
    opening: OpeningThreat
    landing: tuple[int, int]
    loss: TankLoss | None
    healers: HealerLoss | None
    air: list[AirWalk]
    turned: list[TurnedBreath]


def window_row(path: pathlib.Path) -> WindowRow:
    trace = Trace(path)
    return WindowRow([(line.tactic, line.verdict) for line in guide_lines(trace)], aims_of(trace), ahead_row(trace),
                     cleave_row(trace), light_row(trace), swap_health(trace),
                     hide_hits(trace, last_stop(trace, last_falls(trace))), opening_threat(trace), landing_swings(trace),
                     tank_loss(trace), healer_loss(trace), air_walks(trace), turned_breaths(trace))


def show_window(arguments: list[str]) -> int:
    parser = argparse.ArgumentParser(
        description="--aims, --cleave, --light, --ahead and the --guide fails over a window report's pulls")
    parser.add_argument("--window", action="store_true", required=True)
    parser.add_argument("--traces", type=pathlib.Path, default=LOG_ROOT)
    parser.add_argument("--jobs", type=int, help="traces read at once, 2 by default while raids run, else 8")
    parser.add_argument("reports", type=pathlib.Path, nargs="+")
    args = parser.parse_args(arguments)
    for report in args.reports:
        comps = {found[2]: found[1] for found in REPORT_PULL.finditer(report.read_text(encoding="utf-8"))}
        names = sorted(name for name in comps if (args.traces / name).is_file())
        with ProcessPoolExecutor(args.jobs or readers(), initializer=low_priority) as pool:
            pulls = dict(zip(names, pool.map(window_row, [args.traces / name for name in names])))
        print(f"{report.stem}: {len(pulls)} of {len(comps)} pulls read")
        for comp in ("all", *sorted(set(comps.values()))):
            rows = [pull.aims for name, pull in pulls.items() if pull.aims and comp in ("all", comps[name])]
            if rows:
                print(f"  {comp}: {len(rows)} last phase(s)")
                print("\n".join(f"    {line}" for line in aims_text(rows)))
        cleaves = [pull.cleave for pull in pulls.values() if pull.cleave]
        if cleaves:
            print(f"  cleave: {len(cleaves)} last phase(s)")
            print("\n".join(f"    {line}" for line in cleave_text(cleaves)))
        swaps = [pull.swaps for pull in pulls.values() if pull.swaps]
        if swaps:
            print(f"  swap health  {swap_health_text(swaps)}")
        hides = [pull.hides for pull in pulls.values() if pull.hides.hiding]
        if hides:
            print(f"  hide hits  {hide_hits_text(HideHits(*map(sum, zip(*hides))))}")
        if pulls:
            landed, stray = map(sum, zip(*(pull.landing for pull in pulls.values())))
            print(f"  landings  her first swing on a non-tank after {stray} of {landed}")
        for comp in ("all", *sorted(set(comps.values()))):
            rows = [pull for name, pull in pulls.items() if comp in ("all", comps[name])]
            if rows:
                print(f"  tank loss, {comp}")
                print("\n".join(f"    {line}" for line in tank_loss_text(
                    [pull.opening for pull in rows], [pull.loss for pull in rows if pull.loss])))
        for comp in ("all", *sorted(set(comps.values()))):
            rows = [pull.healers for name, pull in pulls.items() if pull.healers and comp in ("all", comps[name])]
            if rows:
                print(f"  healer loss, {comp}  {healer_loss_text(rows)}")
        air = [walk for pull in pulls.values() for walk in pull.air]
        if air:
            print(f"  air phases: {len(air)}  {air_walks_text(air)}")
        turned = [breath for pull in pulls.values() for breath in pull.turned]
        print(f"  last-phase breaths turned by a swap taunt  {len(turned)}, {sum(row.hit for row in turned)} player(s) hit, "
              f"{sum(row.died for row in turned)} died")
        lights = [pull.light for pull in pulls.values() if pull.light]
        if lights:
            print(f"  the paladin's beacon: {len(lights)} pull(s)")
            print("\n".join(f"    {line}" for line in light_text(lights)))
        if pulls:
            print(f"  heals ahead: {len(pulls)} pull(s)")
            print("\n".join(f"    {line}" for line in ahead_text([pull.ahead for pull in pulls.values()])))
        fails, graded = collections.Counter(), collections.Counter()
        for pull in pulls.values():
            for tactic, outcome in pull.guide:
                fails[tactic] += outcome == FAIL
                graded[tactic] += outcome != NONE
        print("  --guide fails  " + ", ".join(
            f"{tactic} {count}/{graded[tactic]}" for tactic, count in fails.most_common() if count))
    return 0


def low_covers(trace: Trace, retribution: bool = False) -> list[tuple[int, int, int | None]]:
    """`(when, holder, wait)` per last-phase dip of the holder under COVER_LOW_PCT, once until it is COVER_REARM_PCT
    over it, with no external on it and a healer's ready, or none and a retribution paladin's: how long until an
    external landed on it, None if none did. A dip healed back over it within LOW_HEALED_MS with none cast is left
    out."""
    start = last_start(trace)
    if start is None:
        return []
    sight = HealSight(trace)
    pressed = external_casts(trace)
    running = aura_windows(trace, EXTERNALS)
    out = []
    armed, last = True, None
    for when in range(start, icc.pull_end(trace), STAND_STEP_MS):
        held = sight.holder(when)
        if not held:
            continue
        armed = armed or held[0] != last or held[1] > COVER_LOW_PCT + COVER_REARM_PCT
        last = held[0]
        if not armed or not 0 < held[1] < COVER_LOW_PCT:
            continue
        armed = False
        if held_at(running, held[0], when):
            continue
        ready = bool(ready_externals(trace, sight, pressed, when, held[0]))
        if retribution:
            ready = not ready and ready_sacrifice(trace, sight, pressed, when, held[0])
        wait = next((at - when for at, _, _, target in pressed if at >= when - TICK_MS and target == held[0]), None)
        after = sight.pos.at(held[0], when + LOW_HEALED_MS)
        healed = bool(after) and after[4] >= COVER_LOW_PCT and (wait is None or wait > LOW_HEALED_MS)
        if ready and not healed:
            out.append((when, held[0], wait))
    return out


def guide_low_cover(trace: Trace) -> GuideLine:
    tactic = "399 low cover"
    rule = (f"in the last phase Pain Suppression, Guardian Spirit or Hand of Sacrifice lands on the holder within "
            f"{LOW_COVER_MS / 1000:g} s of its health falling under {COVER_LOW_PCT:g}%, from a carrier too; graded "
            f"where heals had not lifted it within {LOW_HEALED_MS / 1000:g} s, with none running on it and one ready "
            f"on a living, untombed healer within {HOLDER_REACH:g} yd, "
            f"Hand of Sacrifice within {SACRIFICE_REACH:g} yd at {SACRIFICE_MIN_PCT:g}% health or more, under "
            f"Unchained Magic {SACRIFICE_CARRIER_MIN_PCT:g}%")
    dips = low_covers(trace)
    if not dips:
        return GuideLine(tactic, "no such dip", NONE, rule)
    met = sum(1 for _, _, wait in dips if wait is not None and wait <= LOW_COVER_MS)
    return GuideLine(tactic, f"{met} of {len(dips)}", verdict(met == len(dips)), rule)


def guide_sacrifice(trace: Trace) -> GuideLine:
    tactic = "432 sacrifice"
    rule = (f"in the last phase Hand of Sacrifice or a healer's own save lands on the holder within "
            f"{LOW_COVER_MS / 1000:g} s of its health falling under {COVER_LOW_PCT:g}% with none running and none ready "
            f"on a healer; graded as 399 low cover, with Hand of Sacrifice ready on a retribution paladin bot within "
            f"{SACRIFICE_REACH:g} yd, at {SACRIFICE_MIN_PCT:g}% health or more, under Unchained Magic "
            f"{SACRIFICE_CARRIER_MIN_PCT:g}%")
    dips = low_covers(trace, retribution=True)
    if not dips:
        return GuideLine(tactic, "no such dip", NONE, rule)
    met = sum(1 for _, _, wait in dips if wait is not None and wait <= LOW_COVER_MS)
    return GuideLine(tactic, f"{met} of {len(dips)}", verdict(met == len(dips)), rule)


def guide_last_beacons(trace: Trace) -> GuideLine:
    rule = "every last-phase Frost Beacon on a bot sends it to the one tomb spot (sg.beacon 7)"
    start = last_start(trace)
    if start is None:
        return GuideLine("last beacons", "no last phase", NONE, rule)
    beacons = spans_of(trace, "sg.beacon")
    roster = roster_guids(trace) - trace.humans
    marks = [(rec["d"], rec["t"]) for rec in trace.of("aura")
             if rec.get("sp") == FROST_BEACON and not rec.get("r") and rec["t"] >= start and rec.get("d") in roster]
    if not marks:
        return GuideLine("last beacons", "no beacon on a bot", NONE, rule)
    sent = sum(1 for guid, at in marks
               if any(value == LAST_SPOT and abs(begin - at) <= BEACON_NOTE_MS
                      for value, begin, _ in beacons.get(guid, [])))
    return GuideLine("last beacons", f"{sent} of {len(marks)}", verdict(sent == len(marks)), rule)


def held_at_land(her: tuple, slack: float = HOLD_SLACK) -> bool:
    return (math.hypot(her[1] - LAND[0], her[2] - LAND[1]) <= slack
            and bearing_off(math.degrees(her[3]), HOLD_FACING_DEG) <= HOLD_FACING_SLACK_DEG)


def guide_hold(trace: Trace) -> GuideLine:
    tactic = "334 hold"
    rule = (f"from {HOLD_FROM_MS // 1000} to {HOLD_UNTIL_MS // 1000} s after the pull and after each landing she "
            f"stands within {HOLD_SLACK:g} yd of her landing spot ({HOLD_PULL_SLACK:g} yd after the pull, where her "
            f"fly-in ends east of it), facing within {HOLD_FACING_SLACK_DEG:g} deg of east: her side to the balcony")
    boss = boss_guid(trace)
    steps = icc.phase_steps(trace)
    starts = [(start, HOLD_PULL_SLACK if index == 0 else HOLD_SLACK) for index, (phase, start, _) in enumerate(steps)
              if phase in ("ground", "last") and (index == 0 or steps[index - 1][0] == "air")]
    if boss is None or not starts:
        return GuideLine(tactic, "no ground phase", NONE, rule)
    pos = Positions(trace, {boss})
    windows = [([her for her in pos.rows[boss] if start + HOLD_FROM_MS <= her[0] <= start + HOLD_UNTIL_MS], slack)
               for start, slack in starts]
    graded = [(rows, slack) for rows, slack in windows if rows]
    if not graded:
        return GuideLine(tactic, "no snapshot of her after a landing", NONE, rule)
    held = sum(1 for rows, slack in graded if all(held_at_land(her, slack) for her in rows))
    return GuideLine(tactic, f"{held} of {len(graded)}", verdict(held == len(graded)), rule)


def guide_places(trace: Trace) -> GuideLine:
    tactic = "368 places"
    rule = (f"on heroic every carrier bot's place (sg.unchained spot N) is one of the balcony's six slots or the "
            f"last-phase tomb's far shadow: healers {', '.join(sorted(CARRIER_HEALER_SLOTS))} (1 and 3 one place "
            f"before the last phase), DPS {', '.join(sorted(CARRIER_DPS_SLOTS))}, each role on its own first, or where "
            f"it stood (spot park) while its Instability runs out")
    if trace.header.get("diff") not in HEROIC:
        return GuideLine(tactic, "not heroic", NONE, rule)
    picks = {(guid, value.split()[1]) for guid, spans in spans_of(trace, "sg.unchained").items()
             if guid not in trace.humans for value, _, _ in spans if value.startswith("spot ")}
    spots = {(guid, slot) for guid, slot in picks if slot != "park"}
    if not spots:
        return GuideLine(tactic, "no carrier place", NONE, rule)
    slots = CARRIER_HEALER_SLOTS | CARRIER_DPS_SLOTS
    off = sum(1 for _, slot in spots if slot not in slots)
    crossed = sum(1 for guid, slot in spots
                  if slot in slots and (trace.roles.get(guid) == "heal") != (slot in CARRIER_HEALER_SLOTS))
    return GuideLine(tactic, f"{len(spots) - off} of {len(spots)} on a place, {crossed} on the other role's, "
                             f"{len(picks) - len(spots)} parked", verdict(not off), rule)


def guide_swap_breath(trace: Trace) -> GuideLine:
    tactic = "357 swap"
    rule = (f"each last-phase swap comes after a Frost Breath's cast ends and within "
            f"{SWAP_AFTER_BREATH_MS // 1000} s of it, or of the phase's start where that breath came before it, and no "
            f"last-phase breath hits both tanks")
    start = last_start(trace)
    if start is None:
        return GuideLine(tactic, "no last phase", NONE, rule)
    breaths = [(rec["t"], rec["t"] + (rec.get("ct") or 0)) for rec in casts_of(trace, FROST_BREATH)]
    swaps = last_swaps(trace)
    if not swaps and not any(begin >= start for begin, _ in breaths):
        return GuideLine(tactic, "no last-phase swap or breath", NONE, rule)
    timely = 0
    for swap in swaps:
        ended = max((end for _, end in breaths if end <= swap.at), default=None)
        timely += (ended is not None and swap.at - max(ended, start) <= SWAP_AFTER_BREATH_MS
                   and not any(begin <= swap.at < end for begin, end in breaths))
    victims = collections.defaultdict(set)
    for when, _, tank in breath_victims(trace, start):
        victims[when].add(tank)
    both = sum(1 for tanks in victims.values() if len(tanks) > 1)
    return GuideLine(tactic, f"{timely} of {len(swaps)} swap(s) right after a breath, {both} breath(s) on both tanks",
                     verdict(timely == len(swaps) and not both), rule)


def air_tomb_sets(trace: Trace) -> list[list[tuple]]:
    windows = phase_windows(trace, "air")
    tombs = {guid for guid, entry in trace.entries.items() if entry == ICE_TOMB_ENTRY}
    pos = Positions(trace, tombs)
    sets: list[list[tuple]] = [[] for _ in windows]
    for guid in tombs:
        rows = pos.rows[guid]
        for index, (start, stop) in enumerate(windows):
            if rows and start <= rows[0][0] < stop:
                sets[index].append(rows[0])
    return [rows for rows in sets if rows]


def tomb_groups(rows: list[tuple]) -> list[list[tuple]]:
    left = sorted(rows)
    groups = []
    while left:
        first = left.pop(0)
        partner = min(left, key=lambda other: apart(first, other), default=None)
        if partner is not None and apart(first, partner) <= PAIR_NEAR:
            left.remove(partner)
            groups.append([first, partner])
        else:
            groups.append([first])
    return groups


def guide_tomb_pairs(trace: Trace) -> GuideLine:
    tactic = "336 tomb pairs"
    rule = (f"each air phase's tombs land in pairs, partners within {PAIR_NEAR:g} yd, at most one alone, and every "
            f"pair at least {PAIRS_APART:g} yd from the others")
    sets = air_tomb_sets(trace)
    if not sets:
        return GuideLine(tactic, "no air tomb sampled", NONE, rule)
    good = pairs = singles = 0
    closest = None
    for rows in sets:
        groups = tomb_groups(rows)
        alone = sum(1 for group in groups if len(group) == 1)
        gaps = [apart(one, other) for index, group in enumerate(groups) for later in groups[index + 1:]
                for one in group for other in later]
        gap = min(gaps, default=None)
        pairs += len(groups) - alone
        singles += alone
        closest = gap if closest is None or (gap is not None and gap < closest) else closest
        good += alone <= 1 and (gap is None or gap >= PAIRS_APART)
    value = f"{good} of {len(sets)} air phase(s): {pairs} pair(s), {singles} alone"
    if closest is not None:
        value += f", groups {closest:.1f} yd apart at least"
    return GuideLine(tactic, value, verdict(good == len(sets)), rule)


def free_grips(trace: Trace, guids: set[int]) -> list[tuple[dict, int, int]]:
    """`(row, bot, t)` per Icy Grip jump of one of `guids` before a Blistering Cold lands (its `cold_rows`
    row), the bot carrying no Unchained Magic, Instability or beacon there."""
    jumps = [(rec["t"], rec.get("s")) for rec in trace.of("cast")
             if rec.get("sp") == ICY_GRIP_JUMP and rec.get("s") in guids]
    carrying: dict[int, list[tuple[int, int]]] = {}
    for guid, start, stop in aura_windows(trace, (UNCHAINED_MAGIC, INSTABILITY)):
        carrying.setdefault(guid, []).append((start, stop))
    grips = []
    for row in cold_rows(trace):
        for when, guid in jumps:
            runs = row["runs"].get(guid, [])
            if not row["start"] - GRIP_LEAD_MS <= when <= row["land"] or any(
                    run.startswith(("unchained", "beacon")) for run in runs) or any(
                    start <= row["land"] and when <= stop for start, stop in carrying.get(guid, [])):
                continue
            grips.append((row, guid, when))
    return grips


def guide_circle(trace: Trace) -> GuideLine:
    tactic = "338 circle"
    rule = ("every warlock bot has a usable Demonic Circle (sg.circle 1) as the pull starts, and each one Icy Grip "
            "pulls in on the ground carrying no Unchained Magic, Instability or beacon and running to no tomb's "
            "shadow casts Demonic Circle: Teleport before that Blistering Cold lands")
    roster = roster_guids(trace) - trace.humans
    warlocks = {guid for guid, cls in classes(trace).items() if cls == CLASS_WARLOCK and guid in roster}
    if not warlocks:
        return GuideLine(tactic, "no warlock bot", NONE, rule)
    circles = spans_of(trace, "sg.circle")
    ready = sum(1 for guid in warlocks if circles.get(guid) and circles[guid][0][0] == "1")
    ports = [(rec["t"], rec.get("s")) for rec in trace.of("cast")
             if rec.get("sp") == CIRCLE_TELEPORT and rec.get("s") in warlocks]
    grips = [grip for grip in free_grips(trace, warlocks) if "tomb" not in grip[0]["runs"].get(grip[1], [])]
    ported = sum(1 for row, guid, when in grips
                 if any(who == guid and when <= at <= row["land"] for at, who in ports))
    value = f"{ready} of {len(warlocks)} ready, {ported} of {len(grips)} grip(s) ported"
    return GuideLine(tactic, value, verdict(ready == len(warlocks) and ported == len(grips)), rule)


def guide_cold_runs(trace: Trace) -> GuideLine:
    tactic = "366 cold runs"
    rule = (f"each melee DPS bot Icy Grip pulls in, carrying no Unchained Magic, Instability or beacon, runs its own "
            f"line out (sg.cold step) or into a last-phase tomb's shadow (tomb) and stands {COLD_REACH:g}-"
            f"{COLD_STEP_MAX:g} yd from her as that Blistering Cold lands; each such ranged DPS bot runs to its ground "
            f"stand (own) or that shadow and stands over {COLD_REACH:g} yd from her; a warlock on its circle not "
            f"graded")
    melee, ranged = bots(trace, ("melee",)), bots(trace, ("ranged",))
    boss = boss_guid(trace)
    grips = free_grips(trace, melee | ranged)
    if boss is None or not grips:
        return GuideLine(tactic, "no gripped melee or ranged DPS bot", NONE, rule)
    pos = Positions(trace, melee | ranged | {boss})
    met = {"melee": 0, "ranged": 0}
    graded = {"melee": 0, "ranged": 0}
    for row, guid, _ in grips:
        runs = row["runs"].get(guid, [])
        me, her = pos.at(guid, row["land"]), pos.at(boss, row["land"])
        if "circle" in runs or not me or not her or me[4] <= 0:
            continue
        gap = apart(me, her)
        kind = "melee" if guid in melee else "ranged"
        graded[kind] += 1
        if kind == "melee":
            met[kind] += ("step" in runs or "tomb" in runs) and COLD_REACH <= gap <= COLD_STEP_MAX
        else:
            met[kind] += ("own" in runs or "tomb" in runs) and gap > COLD_REACH
    if not sum(graded.values()):
        return GuideLine(tactic, "no gripped bot sample at a landing", NONE, rule)
    value = f"melee {met['melee']} of {graded['melee']}, ranged {met['ranged']} of {graded['ranged']}"
    return GuideLine(tactic, value, verdict(met == graded), rule)


def guide_leap(trace: Trace) -> GuideLine:
    tactic = "367 leap"
    rule = (f"each hunter or mage bot Icy Grip pulls in, carrying no Unchained Magic, Instability or beacon, casts "
            f"Disengage (hunter) or Blink (mage) before that Blistering Cold lands; not graded where it cast that "
            f"spell in the {LEAP_COOLDOWN_MS[DISENGAGE] // 1000} s (Disengage) or "
            f"{LEAP_COOLDOWN_MS[BLINK] // 1000} s (Blink) before the grip")
    roster = roster_guids(trace) - trace.humans
    spell_of = {guid: DISENGAGE if cls == CLASS_HUNTER else BLINK for guid, cls in classes(trace).items()
                if cls in (CLASS_HUNTER, CLASS_MAGE) and guid in roster}
    if not spell_of:
        return GuideLine(tactic, "no hunter or mage bot", NONE, rule)
    leaps = [(rec["t"], rec["s"]) for rec in trace.of("cast")
             if rec.get("s") in spell_of and rec.get("sp") == spell_of[rec["s"]]]
    graded = leapt = 0
    for row, guid, when in free_grips(trace, set(spell_of)):
        if any(who == guid and when - LEAP_COOLDOWN_MS[spell_of[guid]] < at < when for at, who in leaps):
            continue
        graded += 1
        leapt += any(who == guid and when <= at <= row["land"] for at, who in leaps)
    if not graded:
        return GuideLine(tactic, "no gripped hunter or mage bot with its leap ready", NONE, rule)
    return GuideLine(tactic, f"{leapt} of {graded} grip(s) leapt", verdict(leapt == graded), rule)


def leap_ways(trace: Trace) -> list[tuple[int, int, float, bool]]:
    """`(t, bot, degrees off, hit)` per Disengage of a hunter bot and Blink of a mage bot on a Blistering Cold run: its
    flight against the straight line to the Cold walk's spot, and whether that Cold hit it."""
    roster = roster_guids(trace) - trace.humans
    spell_of = {guid: DISENGAGE if cls == CLASS_HUNTER else BLINK for guid, cls in classes(trace).items()
                if cls in (CLASS_HUNTER, CLASS_MAGE) and guid in roster}
    walks: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("by") == COLD_WALK and rec.get("g") in spell_of and rec.get("x") is not None:
            walks[rec["g"]].append(rec)
    pos = Positions(trace, set(spell_of))
    out = []
    for cold in cold_rows(trace):
        for rec in trace.of("cast"):
            guid, at = rec.get("s"), rec["t"]
            if (guid not in spell_of or rec.get("sp") != spell_of[guid]
                    or not cold["start"] - GRIP_LEAD_MS <= at <= cold["land"]):
                continue
            here, there = pos.at(guid, at), pos.at(guid, at + LEAP_FLIES_MS)
            walk = min((walk for walk in walks[guid] if cold["start"] - GRIP_LEAD_MS <= walk["t"] <= cold["land"]),
                       key=lambda walk: abs(walk["t"] - at), default=None)
            if not here or not there or walk is None or apart(here, there) < LEAP_MIN_YD:
                continue
            off = bearing_off(bearing(here, there), bearing(here, (0, walk["x"], walk["y"])))
            out.append((at, guid, off, guid in cold["hit"]))
    return out


def guide_leap_way(trace: Trace) -> GuideLine:
    tactic = "382 leap way"
    rule = (f"every Disengage and Blink on a Blistering Cold run flies within {LEAP_WRONG_DEG:g} deg of the way to its "
            f"dodge spot")
    leaps = leap_ways(trace)
    if not leaps:
        return GuideLine(tactic, "no leap sampled", NONE, rule)
    wrong = [leap for leap in leaps if leap[2] > LEAP_WRONG_DEG]
    hit = sum(leap[3] for leap in wrong)
    return GuideLine(tactic, f"{len(wrong)} of {len(leaps)} the wrong way, {hit} of them hit", verdict(not wrong), rule)


class GroundCold(NamedTuple):
    bot: int
    role: str
    off: float
    walked: float


def ground_dodges(trace: Trace) -> list[GroundCold]:
    """Per Blistering Cold before the last phase and living ranged DPS or healer bot, S 28-36 yd off her: its yards off
    S or H before the grip and the yards it walked in the 9 s after. Heroic carriers, who have places, left out."""
    boss = boss_guid(trace)
    who = bots(trace, ("ranged", "heal"))
    if boss is None:
        return []
    last = last_start(trace) or EVER[1]
    airs = [start for start, _ in phase_windows(trace, "air")]
    carried = aura_windows(trace, (UNCHAINED_MAGIC,)) if trace.header.get("diff") in HEROIC else []
    places = spans_of(trace, "sg.unchained")
    pos = Positions(trace, who | {boss})
    out = []
    for cold in cold_rows(trace):
        before = cold["start"] - 1300
        until = min([cold["land"] + GROUND_AFTER_MS] + [start for start in airs if start > cold["land"]])
        her = pos.at(boss, before)
        if cold["start"] >= last or not her or not (
                GROUND_BAND[0] <= math.dist(her[1:3], GROUNDS["ranged"]) <= GROUND_BAND[1]):
            continue
        for guid in who:
            role = trace.roles[guid]
            home = pos.at(guid, before)
            path = [row for row in pos.rows[guid] if cold["land"] <= row[0] <= until]
            if (not home or len(path) < 2 or min(row[4] for row in [home] + path) <= 0
                    or span_value(places, guid, before).startswith(("spot", "stay"))
                    or any(one == guid and start <= until and stop >= before for one, start, stop in carried)):
                continue
            out.append(GroundCold(guid, role, math.dist(home[1:3], GROUNDS[role]),
                                  sum(apart(one, two) for one, two in zip(path, path[1:]))))
    return out


def ground_line(tactic: str, rows: list[GroundCold], place: str, rule: str, more: str = "",
                ok: bool = True) -> GuideLine:
    if not rows:
        return GuideLine(tactic, "no graded bot at a ground Blistering Cold", NONE, rule)
    off = sum(1 for row in rows if row.off > GROUND_NEAR)
    walked = sum(1 for row in rows if row.walked > GROUND_WALK_YD)
    return GuideLine(tactic, f"{off} of {len(rows)} off {place} before the grip, {walked} walked after the Cold{more}",
                     verdict(not off and not walked and ok), rule)


def guide_ranged_ground(trace: Trace) -> GuideLine:
    rule = (f"while S (30 yd north of her landing spot) lies {GROUND_BAND[0]:g}-{GROUND_BAND[1]:g} yd off her, each "
            f"ranged DPS bot but a heroic carrier stands within {GROUND_NEAR:g} yd of it before each ground "
            f"Blistering Cold's grip and walks {GROUND_WALK_YD:g} yd or less in the {GROUND_AFTER_MS // 1000} s after "
            f"it lands")
    return ground_line("383 ranged ground", [row for row in ground_dodges(trace) if row.role == "ranged"], "S", rule)


def holder_from_ground(trace: Trace) -> list[float]:
    """Per ground Blistering Cold: the holder's farthest from H, from the grip to 6 s after it lands."""
    tanks = spans_of(trace, "sg.tank")
    last = last_start(trace) or EVER[1]
    pos = Positions(trace, set(tanks))
    out = []
    for cold in cold_rows(trace):
        guid = holder_at(tanks, cold["start"])
        path = [row for row in pos.rows.get(guid, [])
                if cold["start"] - TICK_MS <= row[0] <= cold["land"] + HOLDER_COLD_MS and row[4] > 0]
        if cold["start"] < last and path:
            out.append(max(math.dist(row[1:3], GROUNDS["heal"]) for row in path))
    return out


def guide_healer_ground(trace: Trace) -> GuideLine:
    rule = (f"as 383 ranged ground for healer bots at H (29 yd north, 6 east of her landing spot), and the holder "
            f"stays within {TANK_HEAL_REACH:g} yd of H from the grip to {HOLDER_COLD_MS // 1000} s after the Cold "
            f"lands")
    reach = holder_from_ground(trace)
    near = sum(1 for far in reach if far <= TANK_HEAL_REACH)
    return ground_line("383 healer ground", [row for row in ground_dodges(trace) if row.role == "heal"], "H", rule,
                       f", holder in reach of H in {near} of {len(reach)}", near == len(reach))


def holder_cold_deaths(trace: Trace) -> tuple[int, int]:
    """`(deaths, Colds)`: holders dying from a Blistering Cold's cast to 6 s after it lands."""
    tanks = spans_of(trace, "sg.tank")
    died = [(rec.get("g"), rec["t"]) for rec in death_records(trace)]
    rows = [(cold, guid) for cold in cold_rows(trace) if (guid := holder_at(tanks, cold["start"])) is not None]
    dead = sum(1 for cold, guid in rows
               if any(who == guid and cold["start"] <= at <= cold["land"] + HOLDER_COLD_MS for who, at in died))
    return dead, len(rows)


def guide_holder_cold(trace: Trace) -> GuideLine:
    rule = f"no holder dies from a Blistering Cold's cast to {HOLDER_COLD_MS // 1000} s after it lands"
    dead, colds = holder_cold_deaths(trace)
    if not colds:
        return GuideLine("383 holder cold", "no Blistering Cold on a holder", NONE, rule)
    return GuideLine("383 holder cold", f"{dead} death(s) over {colds} cast(s)", verdict(not dead), rule)


def carrier_returns(trace: Trace) -> list[float]:
    """Per bot whose Unchained Magic ended on the ground and that carried it again within 6 s, no Blistering Cold
    between: how much farther from its place it went before the second, its place where the first one ended, or where
    it stood before the grip of a Cold landing up to 6 s before that."""
    ground = phase_windows(trace, "ground")
    colds = [(row["start"] - GRIP_LEAD_MS, row["land"]) for row in cold_rows(trace)]
    carried = aura_windows(trace, (UNCHAINED_MAGIC,))
    who = bots(trace, ("melee", "ranged", "heal"))
    pos = Positions(trace, who)
    out = []
    for guid, _, stop in carried:
        again = next((start for one, start, _ in carried if one == guid and 0 < start - stop <= NEXT_CARRY_MS), None)
        if guid not in who or not again or not inside(ground, stop) or not pos.rows[guid] or any(
                grip <= again and stop <= land for grip, land in colds):
            continue
        place = pos.at(guid, next((grip for grip, land in colds if land < stop <= land + HOLDER_COLD_MS), stop))
        left = apart(place, pos.at(guid, stop))
        out.append(max((apart(place, row) - left for row in pos.rows[guid] if stop <= row[0] <= again), default=0.0))
    return out


def guide_carrier_wait(trace: Trace) -> GuideLine:
    tactic = "383 carrier wait"
    rule = (f"on heroic a carrier bot picked again within {NEXT_CARRY_MS // 1000} s of its Unchained Magic running out "
            f"on the ground went {CARRY_WALK_YD:g} yd or less farther from its place in between, its way back to it "
            f"from a Blistering Cold aside; not graded with a Cold in between")
    if trace.header.get("diff") not in HEROIC:
        return GuideLine(tactic, "not heroic", NONE, rule)
    gone = carrier_returns(trace)
    if not gone:
        return GuideLine(tactic, "no carrier picked again", NONE, rule)
    left = sum(1 for yards in gone if yards > CARRY_WALK_YD)
    return GuideLine(tactic, f"{left} of {len(gone)} picked again had walked off", verdict(not left), rule)


def floor_deaths(trace: Trace) -> list[tuple[int, int, str]]:
    """`(t, bot, walk)` per bot death below the balcony floor, `walk` the mover of its last move before it."""
    roster = roster_guids(trace) - trace.humans
    moves: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        moves[rec.get("g")].append((rec["t"], str(rec.get("by", ""))))
    out = []
    for rec in death_records(trace):
        if rec.get("g") not in roster or rec.get("z", FLOOR_Z) >= FLOOR_Z:
            continue
        last = [by for when, by in moves[rec["g"]] if when <= rec["t"]]
        out.append((rec["t"], rec["g"], (last[-1].removeprefix(WALK_PREFIX) if last else "") or "unknown"))
    return out


def guide_floor(trace: Trace) -> GuideLine:
    rule = f"no bot dies below the balcony floor (z under {FLOOR_Z:g}): no walk takes one off its edge"
    walks = collections.Counter(walk for _, _, walk in floor_deaths(trace))
    total = sum(walks.values())
    return GuideLine("balcony floor", f"{total} death(s)" + (f", last walk: {counted(walks)}" if total else ""),
                     verdict(not total), rule)


def guide_air_damage(trace: Trace) -> GuideLine:
    rule = ("her snapshot health drops in each air phase: bots damage her while she rises, beacons or lands in "
            "their reach")
    boss = boss_guid(trace)
    windows = phase_windows(trace, "air")
    if boss is None or not windows:
        return GuideLine("air damage", "no air phase", NONE, rule)
    pos = Positions(trace, {boss})
    drops = []
    for start, stop in windows:
        before = pos.at(boss, start)
        during = [her[4] for her in pos.rows[boss] if start <= her[0] < stop]
        base = before[4] if before and before[0] <= start else during[0] if during else 0
        drops.append(max(0.0, base - min(during, default=base)))
    hit = sum(1 for drop in drops if drop > 0)
    return GuideLine("air damage", f"{hit} of {len(windows)} air phase(s): " + ", ".join(f"{d:.2f}%" for d in drops),
                     verdict(hit == len(windows)), rule)


def guide_air_tombs(trace: Trace) -> GuideLine:
    rule = ("each air phase lands one Ice Tomb per Frost Beacon, none on a player caught in another's blast; a pair "
            "partner takes its partner's hit but no second tomb")
    windows = phase_windows(trace, "air")
    if not windows:
        return GuideLine("air tombs", "no air phase", NONE, rule)
    roster = roster_guids(trace)
    applied = [(rec["t"], rec.get("sp")) for rec in trace.of("aura")
               if rec.get("sp") in (FROST_BEACON, ICE_TOMB) and not rec.get("r") and rec.get("d") in roster]
    beacons = sum(1 for when, spell in applied if spell == FROST_BEACON and inside(windows, when))
    tombs = sum(1 for when, spell in applied if spell == ICE_TOMB and inside(windows, when))
    if not beacons:
        return GuideLine("air tombs", "no beacon", NONE, rule)
    return GuideLine("air tombs", f"{tombs} tomb(s) for {beacons} beacon(s)", verdict(tombs <= beacons), rule)


def heal_splits(trace: Trace) -> list[collections.Counter]:
    spans = spans_of(trace, "sg.healer")
    moments = sorted({start for rows in spans.values() for _, start, _ in rows})
    return [collections.Counter(HEAL_DUTIES[value] for rows in spans.values() for value, start, stop in rows
                                if start <= when < stop and value in HEAL_DUTIES) for when in moments]


def guide_heal_split(trace: Trace) -> GuideLine:
    rule = ("three of five healer bots heal the tanks and two the raid, the same share for fewer, counting the most "
            "healers dealt a duty at once")
    healers = len(bots(trace, ("heal",)))
    if healers < 2:
        return GuideLine("heal split", "fewer than two healer bots", NONE, rule)
    splits = heal_splits(trace)
    if not splits:
        return GuideLine("heal split", "no sg.healer duty", FAIL, rule)
    full = max(splits, key=lambda split: (sum(split.values()), split["tanks"]))
    dealt = sum(full.values())
    raid = (dealt * 2 + 2) // 5
    value = f"{full['tanks']} on tanks, {full['raid']} on the raid of {dealt}"
    if dealt != healers:
        value += f" ({healers} in the roster)"
    return GuideLine("heal split", value, verdict((full["tanks"], full["raid"]) == (dealt - raid, raid)), rule)


def span_value(spans: dict[int, list[tuple[str, int, int]]], guid: int, when: int) -> str:
    return next((value for value, start, stop in spans.get(guid, []) if start <= when < stop), "none")


def tank_drops(pos: Positions, tanks: set[int], windows: list[tuple[int, int]]) -> list[tuple[int, int]]:
    drops = []
    for guid in tanks:
        above = True
        for row in pos.rows[guid]:
            if 0 < row[4] < TANK_HEAL_PCT and above and inside(windows, row[0]):
                drops.append((row[0], guid))
            above = row[4] >= TANK_HEAL_PCT or row[4] <= 0
    return sorted(drops)


def guide_tank_heal(trace: Trace) -> GuideLine:
    rule = (f"a healer bot walking to its stand within {TANK_HEAL_REACH:g} yd of an untombed tank as it drops under "
            f"{TANK_HEAL_PCT:g}% stops to heal it (sg.stand heal, or under {WALK_MIN_YD:g} yd moved) within "
            f"{TANK_HEAL_STOP_MS / 1000:g} s, or the tank is back over {TANK_HEAL_PCT:g}% first; unchained-held and "
            f"beaconed healers not graded")
    tanks = {guid for guid in roster_guids(trace) if trace.roles.get(guid) == "tank"}
    healers = bots(trace, ("heal",))
    if not tanks or not healers:
        return GuideLine("tank heal", "no tank or healer bot", NONE, rule)
    pos = Positions(trace, tanks | healers)
    stands = spans_of(trace, "sg.stand")
    unchained = spans_of(trace, "sg.unchained")
    beacons = spans_of(trace, "sg.beacon")
    tombs = aura_windows(trace, (ICE_TOMB,))
    drops = [(when, tank) for when, tank in tank_drops(pos, tanks, phase_windows(trace, "ground", "air", "last"))
             if not held_at(tombs, tank, when)]
    graded = stopped = 0
    for when, tank in drops:
        me = pos.at(tank, when)
        back = any(when < row[0] <= when + TANK_HEAL_STOP_MS and row[4] >= TANK_HEAL_PCT for row in pos.rows[tank])
        for guid in healers:
            row, before = pos.at(guid, when), pos.at(guid, when - WALK_LOOKBACK_MS)
            if (not row or not before or row[4] <= 0 or apart(row, me) > TANK_HEAL_REACH
                    or apart(row, before) < WALK_MIN_YD or span_value(stands, guid, when) not in STAND_WALKS
                    or "hold" in span_value(unchained, guid, when).split()
                    or not off(span_value(beacons, guid, when))):
                continue
            graded += 1
            after = pos.at(guid, when + TANK_HEAL_STOP_MS)
            still = after[0] > row[0] and apart(after, row) < WALK_MIN_YD
            stopped += back or still or any(value == "heal" and when <= start <= when + TANK_HEAL_STOP_MS
                                            for value, start, _ in stands.get(guid, []))
    if not graded:
        return GuideLine("tank heal", f"no walking healer bot in reach over {len(drops)} drop(s)", NONE, rule)
    return GuideLine("tank heal", f"{stopped} of {graded} walking healer(s) over {len(drops)} drop(s)",
                     verdict(stopped == graded), rule)


def guide_nitro(trace: Trace) -> GuideLine:
    rule = "every Nitro Boosts a bot uses runs a Blistering Cold, beacon or bomb walk that would arrive late"
    roster = roster_guids(trace) - trace.humans
    uses = [(rec["t"], rec["s"]) for rec in trace.of("cast")
            if rec.get("sp") == NITRO_BOOSTS and rec.get("s") in roster and rec["t"] >= 0]
    if not uses:
        return GuideLine("nitro", "none used", NONE, rule)
    due = spans_of(trace, "sg.boost")
    kinds = collections.Counter(
        next((value for value, start, stop in due.get(guid, [])
              if not off(value) and start <= when <= stop + NITRO_LATE_MS), "other") for when, guid in uses)
    return GuideLine("nitro", f"{len(uses)} used: {counted(kinds)}", verdict(not kinds["other"]), rule)


def guide_spare_mastery(trace: Trace) -> GuideLine:
    rule = f"the last phase's spare Aura Mastery goes out within {SPARE_CAST_MS // 1000} s of its deal"
    end = icc.pull_end(trace)
    dealt = [start for value, start, _ in latch_spans(trace, "sg.spare", end) if value.isdigit() and value != "0"]
    if not dealt:
        return GuideLine("spare mastery", "not dealt", NONE, rule)
    casts = [when for when, _, spell in cover_casts(trace) if spell == AURA_MASTERY]
    cast = sum(1 for at in dealt if any(at <= when <= at + SPARE_CAST_MS for when in casts))
    return GuideLine("spare mastery", f"{cast} of {len(dealt)} cast", verdict(cast == len(dealt)), rule)


GUIDE = (guide_opening, guide_first_swing, guide_fly_in, guide_flank, guide_free_flank, guide_last_flank,
         guide_tail_smash,
         guide_front_hits, guide_cold_step, guide_cold_drift, guide_cold_hits, guide_circle, guide_cold_runs,
         guide_leap, guide_leap_way, guide_ranged_ground, guide_healer_ground, guide_holder_cold, guide_cold_button,
         guide_cold_healers,
         guide_cold_aura, guide_cold_cover, guide_grip_hots, guide_chilled_ground, guide_chilled_reset,
         guide_chilled_last, guide_cloak, guide_unchained_ground, guide_unchained_last, guide_purge, guide_free_cast,
         guide_grip_stop,
         guide_backlash, guide_places, guide_carrier_wait, guide_unchained_grip, guide_air_covers, guide_last_covers,
         guide_cover_deals,
         guide_heroism, guide_cooldowns, guide_tomb_hold, guide_break, guide_tomb_aoe, guide_old_tomb,
         guide_melee_wear, guide_asphyxiation, guide_ice_guard, guide_prisoner_heals, guide_tomb_victim,
         guide_melee_tombs, guide_tomb_spot, guide_hide_walk, guide_moving, guide_frozen, guide_holder_sight,
         guide_last_cold, guide_ticks, guide_hide_hits, guide_hide_heals,
         guide_buffet_cover, guide_buffet_peak, guide_swap_stacks, guide_swap_rhythm, guide_swap_breath,
         guide_breath_buttons, guide_low_cover, guide_sacrifice, guide_last_beacons, guide_hold, guide_floor,
         guide_air_damage, guide_air_tombs, guide_tomb_pairs, guide_heal_split, guide_tank_heal, guide_nitro,
         guide_spare_mastery)


def guide_lines(trace: Trace) -> list[GuideLine]:
    return [line(trace) for line in GUIDE]


def show_guide(trace: Trace) -> None:
    if refuse(trace, "GUIDE"):
        return
    if BOSS not in pull_kinds(trace):
        print(f"  no {PHASE} written: not a boss pull")
        return
    for tactic, value, outcome, rule in guide_lines(trace):
        print(f"  {tactic:<18} {outcome:<4}  {value}  [{rule}]")


WALK_JOBS = {"icc sindragosa unchained magic": "keeps its Backlash off the others",
             "icc sindragosa frost beacon": "takes its Ice Tomb to the tomb spot"}

SECTIONS = (
    ("phases", "sg.phase: ground, air, last", show_phases),
    ("tanks", "tank roles, the breath count, swaps, externals, the brake, tank buttons", show_tanks),
    ("stands", "per bot: the ground stands it held", show_stands),
    ("cold", "each Blistering Cold: who ran where, whom it hit", show_cold),
    ("unchained", "each Unchained Magic carrier: its rules, peak Instability, splash sources", show_unchained),
    ("chilled", "per player: Chilled to the Bone stops and peak stacks", show_chilled),
    ("hits", "each Tail Smash, Cleave and Frost Breath hit on a non-tank bot: where it stood, its walk notes",
     show_hits),
    ("tail", "each Tail Smash: her turn into it, her holder's range, its hits on bots", show_tail),
    ("air", "each air phase: beacon spots, bombs, hides per bomb, tomb hold, prisoners, bomb deaths, walks", show_air),
    ("model", "each held air tomb: the tomb model's projection for the 4th blast against what landed", show_model),
    ("last", "the last phase: beacons, tombs, holds, swaps, free tank hides, Buffet peaks", show_last),
    ("collapse", "the last phase's fall: first tank death, sixth death, her pace, own Backlash deaths", show_collapse),
    ("lastheal", "the last phase's healing: able healers, carriers' healing, externals, deaths charged to carriers",
     show_last_healing),
    ("aims", "the last phase to the 6th death against its aims: Buffet ticks hidden from, stacks, dodges, walks, time "
     "on her and healing by what a bot does, Backlash, swaps, deaths", show_aims),
    ("cleave", "the last phase to the 6th death: damage dealers' time on her, on a tomb and on neither, their damage on "
     "each, each tomb's life, players frozen without a beacon", show_cleave),
    ("light", "the holy paladin's Beacon of Light: time on her tank by phase, what kept it off, casts, copies, his "
     "mana", show_light),
    ("ahead", "the heals timed before her hits: heals under way at them, her breath against its read size, tanks dead "
     "from health, mana", show_ahead),
    ("targets", "per bot: the resolver rules it was handed", show_targets),
    ("drakes", "Rimefang and Spinestalker: tanks, flights, brake, dodges, stands, targets, buttons", show_drakes),
    ("cheats", "this encounter's cheat uses", show_cheats),
    ("guide", "one line per video guide tactic: what the pull measured, PASS or FAIL", show_guide),
)


def main() -> int:
    if "--window" in sys.argv:
        return show_window(sys.argv[1:])
    return run_sections(__doc__, SECTIONS, show_banner)


if __name__ == "__main__":
    sys.exit(main())
