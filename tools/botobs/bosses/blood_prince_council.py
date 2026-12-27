#!/usr/bin/env python3
"""Read a Blood Prince Council pull from a RaidObs trace: the empowered prince and every bot duty.

    blood_prince_council.py <file>             every section
    blood_prince_council.py <file> --phases    bpc.phase, the prince Invocation of Blood is on
    blood_prince_council.py <file> --targets   per bot: the resolver branches it was handed
    blood_prince_council.py <file> --tanks     per tank: the princes it owned; each prince's time on its owner
    blood_prince_council.py <file> --swings    Valanar's and Taldaram's melee landing together, against the pool
    blood_prince_council.py <file> --spread    per bot: walks to a new own place by reason, vortex dodges, detours
    blood_prince_council.py <file> --scatter   per Empowered Shock Vortex: bots spreading, own and shared hits by role
    blood_prince_council.py <file> --vhits     per Shock Vortex hit on a member: by role, how it got in
    blood_prince_council.py <file> --bombs     per duty bot: the Kinetic Bombs it juggled, its shots
    blood_prince_council.py <file> --balls     per bot: ball victim steps and Inferno Flame soaks
    blood_prince_council.py <file> --infernos  per Inferno ball: its first victim's approach, soak, stacks left
    blood_prince_council.py <file> --nucleus   per owner: Keleseth's tank or stand-in collecting Dark Nuclei
    blood_prince_council.py <file> --lances    per Keleseth phase: empowered lances on his owner, its stacks
    blood_prince_council.py <file> --beams     per Keleseth phase: beams his owners lost; nuclei spawned, taken
    blood_prince_council.py <file> --thefts    per thief: Dark Nuclei taken off Keleseth's owner; nucleus lives
    blood_prince_council.py <file> --climb     Kinetic Bomb peaks, casts above the shot window, units off the floor
    blood_prince_council.py <file> --landings  per Kinetic Bomb that went off: its duty bot's reach, tanks thrown
    blood_prince_council.py <file> --hymns     per landing hitting 3+: the priest dealt Divine Hymn, its checks, the hymn
    blood_prince_council.py <file> --refused   ball and soak walks refused while another walk ran, by turn
    blood_prince_council.py <file> --offspot   Valanar's tank off his spot: the nearest healer, time out of reach
    blood_prince_council.py <file> --flicks    Keleseth's victim leaving his living owner; the owner's melee share
    blood_prince_council.py <file> --opening   the first 15 s: each prince's victim, owners' taunts and walk holds, deaths
    blood_prince_council.py <file> --standins  per non-tank holding Keleseth: class, hold, lances and stacks, death
    blood_prince_council.py <file> --prison    per member on heroic: Shadow Prison damage by what moved it, rest
    blood_prince_council.py <file> --summary   the banner, --swings, --lances, --climb and --landings
    blood_prince_council.py <file> --brake     per bot: threat brake holds on the empowered prince
    blood_prince_council.py <file> --dispels   per dispeller: Glittering Sparks carriers dealt, Mass Dispels
    blood_prince_council.py <file> --idle      casts on a prince without the Invocation by non-owners, by spell
    blood_prince_council.py <file> --defensives  tank buttons and calls to a human tank
    blood_prince_council.py <file> --cheats    this encounter's cheat uses
    blood_prince_council.py <file> --guide     one line per guide tactic: pass or FAIL against its threshold
    blood_prince_council.py <file> --changes   one line per change under test: its value, was, aim, back-out
    blood_prince_council.py --window <report>...  --changes and the --guide fails over a window report's pulls

What the generic views miss here:

- **`bpc.phase` is the empowered prince**: `valanar` from the pull, then `keleseth` or `taldaram` at
  random, then the other, then Valanar again, moving at 45 s and every 46 s after; `none` while the
  Invocation flies to the next one. Per bot, so a step starts at the first bot to note it.
- **`bpc.target` is the resolver branch**: `nucleus` (Keleseth's stand-in hitting one), `owned` (an
  owner on its own prince), `recover` (its prince is on somebody else), `lead` (an owner of two on the
  idle one whose threat lead over anyone else fell under 1.5, kept until 2), `bomb`, `skull`, `brake`
  (the threat brake holds it off the empowered prince), `misdirect` (the opener's Misdirection runs, so
  its hunter shoots Keleseth), `empowered`, `none`.
- **`bpc.misdirect` is the hunter dealt the opener's Misdirection** when a damage dealer holds
  Keleseth, its value that holder, `0` once it is spent, uncast at 0:08, or taken off unspent at 0:15 (a
  live one would pass the first ball on). `bpc.presence` is a death knight's: `frost` while it holds him
  in Frost Presence, `due` while it holds him without, `none` otherwise.
- **`bpc.tank` is a bit mask per owner**: 1 Valanar, 2 Keleseth, 4 Taldaram; `0` when it lost them.
  Two tanks split 2 (the blood DK where there is one) and 5, at 25H 1 and 4 with a DPS bot holding 2 as
  Keleseth's stand-in; three hold 1, 2 and 4. With one living tank it holds 5 and a DPS bot holds 2. `--tanks`
  also weighs each snapshot until the next: the prince's victim is one of its owners then, else that
  victim's role, `none` while nobody owns the prince.
- **`bpc.lead` is an owner's spot walk**: `wait` while it holds every prince it owns but leads one of
  them under 1.5 (1.1 on the empowered one), so it fights where it stands, until it first parks on its
  spot with that mask or 6 s pass; `go` otherwise, and always on the heroic stand-in, whose walk is
  back into healer reach. `--opening` lists a `go` only where it ends a `wait`.
- **`--swings` is the heroic tank killer**: a Valanar and a Taldaram melee hit landing within 0.3 s
  on one member, against its health pool (`mhp`) and its health before the first; `killed` when it
  died within 0.2 s of the second.
- **`bpc.place` is what a healer or ranged bot does about its own place**: `stay` (it keeps the spot it
  stands on), or the walk to a new one: `vortex` (a Shock Vortex within 12.75 yd, to the nearest spot 13.5
  yd clear), `bomb` (its duty bomb out of shot reach), `reach` (1 s out of reach: a caster over 33 yd and
  a hunter over 38 or under 7 off the empowered prince, a healer without half the raid within 38 yd or
  leaving a prince's holder short of healers), `scatter` (dealt a spot for Empowered Shock Vortex, melee
  too); `stuck` in a vortex with no clear spot, `duty` while a ball, a soak or a shot out of reach moves
  it, `none` for everyone else. `bpc.hits` is the vortex hits a bot takes on its dealt spot, its own
  included, `none` outside the cast. `bpc.slot` is a lattice node, 1-49, before the pull only: healers and ranged
  whose node clears every prince's aggro range walk there, and the pull ends it (`0`).
  `bpc.dodge` is a bot without an own place stepping off a Shock Vortex: `melee` (to a spot in melee
  range of its target), `clear`, `blocked` (no clear spot within 20 yd), or `rejoin`, a melee bot out of
  range of a prince within 12.5 yd plus melee range of a vortex, or past one, walking to a clear spot
  in range.
  `bpc.detour` is a stand or nucleus walk whose straight line cuts deeper into a Shock Vortex's 14.25 yd
  than either end: `around` (via a point 15.75 or 19.25 yd off that vortex), `hop` (no such point clears
  both legs, so to the one opening the line to the stand most, past every other vortex), `wait` (no
  point clear, on the floor and in sight, and the bot clear of every vortex outside a scatter, so it
  holds where it stands), `blocked` (no point, so it walks straight), `none`. `--spread` counts both
  per bot. `--scatter` reads each Empowered Shock Vortex landing: the bots on a `scatter` walk 0.3 s
  before it, the hits members took of their own and those a neighbour passed on, by role.
  `--vhits` names how each Shock Vortex hit got its member within 12 yd: a knock (vortex, Empowered
  Shock Vortex, bomb) landing from 0.5 s before its last snapshot outside, else the walk it was on
  then, by its `by`, a stand walk with its `bpc.detour` as issued.
- **`bpc.rest` is `rest` while a heroic bot holds still for Shadow Prison**: 6 stacks or more and no
  duty walk due (Empowered Shock Vortex, ball, soak, bomb, a vortex over it); a prince's owner only
  outside Keleseth's phase, with all its princes on it and a healer within 38 yd, its nucleus walks held too.
  `--prison` splits each member's Prison damage by what moved it: `knockback` within 2.5 s of a vortex
  or bomb hit, else the last walk's `by` within 4 s, else `no move`.
- **`bpc.bomb` is the bomb a duty bot juggles**, `0` once it is gone; `bpc.juggle` `shoot` while the
  bomb lands within 7 s (5 s from out of reach), rising or not, peaks under 18 yd and no shot of its own
  flies at it, `walk` while its place is out of reach of the bomb as that window opens and it walks to a
  spot in reach; `wait` otherwise. `bpc.petbomb` is the
  bomb the bot's pet stays under.
- **`bpc.ball` is a ball's victim**: `plain` or `inferno`, `minion` when the ball is on its totem or
  minion, then `clear` (nobody in reach of the explosion), `away` (an Inferno victim walking straight
  away from its ball), `step` (walking clear), `fewest` (walking to the least crowded node) or `none`.
  `bpc.soak` is `1` on a soaker of the live Ball of Inferno Flame; `bpc.flame` is the Inferno victim's
  button or `healthstone`, `safe` when the explosion leaves it above a quarter, `none` with neither,
  `idle` otherwise. `bpc.ball` is `none` alone while no ball chases it. `bpc.wait` is `stop <ball>` when
  a bot 16.5 yd or more off a Ball of Inferno Flame that is not chasing yet was stopped walking to
  within 16.5 yd of it; `<ball>` is the ball's guid counter.
- **`--infernos` is what put an Inferno ball's Flames in the raid**: the core marks its victim at
  birth among players more than 10 yd from Taldaram and chases 3 s later. `redirect` is a first
  victim that a live Misdirection or Tricks of the Trade passed the ball's threat to (the core
  honours a redirect on it), `walked in` one 16.5 yd or more off the ball at birth and under it as
  the chase starts. Each Empowered Flare hit on a member takes a stack off the ball, so `soak` is the
  soakers dealt to it (`bpc.soak` `1` from its birth to its Flames) that took one, `flares` the hits
  before it went off, and `left` its stacks as it went off, read off its largest raw Flames hit
  against the plain base.
- **`bpc.nucleus` is Keleseth's owner**: `cast N` (a damaging spell on one) or `hit N` (a stand-in
  attacking one) with N Shadow Resonance stacks, `walk` toward one out of reach, `cooldown` (no hit
  ready in reach), `full` at six, `none` with no loose nucleus. `--nucleus` counts the owner's `cast`
  spans by the action's verdict standing then: `FAILED` is a cast the core refused (on `42a171ef9`
  mostly Death Coil on a nucleus behind the caster). A verdict is written only when it changes, so a
  pass the action lost reads the last one, and `no verdict` before the action's first.
- **`--lances` is what kills in his phase**: a nucleus beams Shadow Resonance (-35% shadow taken each)
  on whoever last hit it directly, so the owner's stacks as each Empowered Shadow Lance lands say whether
  it held them. A taunt holds one for 3 s only.
- **`--beams` is why those stacks fell**: each Shadow Resonance beam leaving a member that holds Keleseth,
  by cause: `gone` (the nucleus left the snapshots within 1.5 s; untouched it lives 75 s, so a median
  age near 75 is old age), `taken` (its victim is someone else 0.3 s later), `out of 15 yd` (14 yd or
  more off the holder as the beam left; the core beams within 15), `died` (it left from 0.1 s before
  the holder's death to 2 s after, so a nucleus aging out just before the killing lance reads `gone`),
  `other` (mostly a beam the nucleus re-casts). Per Keleseth phase also the
  nuclei first seen in it and how many a holder of his bit took before it ended: they spawn 35-60 yd
  from him, so a holder that never walks in his phase takes few.
- **`--thefts` reads the snapshots' victim column**: a nucleus whose victim moves off Keleseth's owner to
  anyone else was taken by that unit's direct hit, and its casts at a nucleus in the 1.5 s before name
  the hit. Untouched, a nucleus lives 75 s; the owner's own area damage shortens it. A nucleus still
  in the last snapshot is left out of the lives. `bpc.petsplash` is `held` while a bot's pet has its
  splash autocasts (Cleave, Swipe) switched off within 12 yd of a nucleus, `free` once they are back,
  `none` with nothing to hold.
- **`--climb` is each Kinetic Bomb's height over the council floor**: every damaging hit lifts it, so a
  cast landing above the shot window (7 s of fall, at most 18 yd: 14 yd normal, 18 heroic) climbs it. A member
  or pet more than 20 yd up (a bomb's spawn height; an Ebon Gargoyle hovers at 15) has left the floor:
  the gallery is 23 yd up, the Blood-Queen's floor 40. One more than 5 yd down fell through it: the
  stage's floor is 3 yd up, and a walk aimed under it drops the walker 70 yd and more. Light's Hammer
  Teleport is her moving a raid that reached her.
- **`--landings` is each Kinetic Bomb that went off**: its hits, split where a second passes without
  one, matched to the lowest bomb under 6 yd whose snapshots end from 1.6 s before to 6.5 s after (a
  spent bomb stays about 6 s, some leave 1.6 s early; `bomb not sampled` when none does). The duty bot's
  distance is read as its last `shoot` window opened, against 30 yd (hunters 35); a tank it hit that
  is more than 20 yd from its spot within 2.5 s was thrown, which no walk covers in that time. `dais`
  is east of x 4662, 3 yd above the floor.
- **`bpc.hymn` is `1` on the priest dealt Divine Hymn for a landing**: dealt for 4 s from the bomb going
  unselectable about 1 s after it went off, or from it dying or leaving the scan while under 6 yd over
  its target (shots kill a bomb once its blast strips the absorb) short of the 60 s an unexploded bomb
  lives (one juggled that long despawns low without a blast), so `--hymns` takes the first deal
  within 6 s of the blast. `bpc.hymncast` is each priest's last raid cover check: `due`, or what held the dealt one
  (`channel` another's Hymn, `knocked`, `cast` its cast check), `none` when not dealt. `--refused` reads the movement gate's refusals (`ok` 0, `r` `wait`) of ball and soak
  walks against the bot's last walk the gate let through: `turned` is a walk aimed more than 45
  degrees off that one, which the walk in flight then carried the other way.
- **`--offspot` is Valanar's owner thrown or dragged off his spot**: each run of snapshots with him more than
  20 yd off it, counted only once he has stood within 20 yd, so the walk in at the pull is left out. The
  nearest living healer's distance against 38 yd says whether anyone could heal him; a healer walks to him
  once none is in reach.
- **`--nucleus` also reads the owner's feet**: nucleus and stand walks issued while it held Keleseth, `flips`
  between the two (a walk loop), its time moving and its highest Shadow Prison tick, which on heroic grows
  with every second it moves.
- **`--standins` is Keleseth's stand-ins**: every member outside the tank role that held his bit, in the
  order they took him, with the roster's class; a death counts until 1 s past its last hold, since the
  hold ends at the next duty deal after it. Hand of Protection, Divine Shield or Ice Block landing on it
  while it held him is named with its time: Keleseth and the nuclei skip an immune victim. `bpc.walkin`
  is the heroic melee stand-in's walk into his melee reach, once each time he turns on it in his phase:
  `walk`, `wait` (that spot under a Shock Vortex), `in` once it stood in reach this hold, `none` outside
  such a hold; `walked in N of M` counts the walks it reached of those it started. `bpc.regain` is the
  heroic stand-in's walk back once Keleseth has been off it 5 s, toward a point 25 yd from him: `off`
  (under 5 s, or the walk already done), `walk`, `wait` (that point under a Shock Vortex), `in` once in
  taunt reach, `none` while he is on it; `back in taunt reach N of M` counts them the same way.
- **`--flicks` weighs the owner's melee share**: each snapshot with Keleseth on a living owner until the
  next, within 5 yd of him, over the whole pull and over his phases alone.
- **`pull_progress` (the runner's boss health) is the empowered prince's**: the council's health moves
  with the Invocation and the other two sit at 1 hp, so each snapshot with all three reads the highest.
- **`bpc.brake` is `1` while the brake holds**: 90% of the empowered prince's owner's threat (his
  victim's with no owner on him), freed at 80%; 110% and 100% outside Keleseth's melee range.
- **`bpc.dispel` is a Glittering Sparks carrier**, its value the bot dealt to dispel it. `bpc.massdispel`
  is the one priest dealt Mass Dispel, its value the carrier it centres on, while 3 or more carriers stand
  within 15 yd of one it reaches; those carriers get no single dispel then.
- **`--idle` is damage the council turns into threat**: an idle prince sits at 1 hp and takes none, so
  each cast on one by a member that does not own him, or by any pet, only adds threat on him. A cast
  within 1.5 s of a `bpc.phase` step is left out, and so are a Searing Totem's, counted apart: it takes
  the nearest enemy itself, and hands off leaves totems out. It sees casts alone: DoTs already on him and a cast
  under way as the Invocation leaves him still land, and at 25H 13% of the raid's damage went there in a
  pull that reads 0 casts, so take the damage itself from a combat log.
- **`bpc.kheal` is a healer's pick in Keleseth's phase**: `focus` while it heals his holder (under 3
  Shadow Resonance stacks and under the almost-full mark), `other` while somebody in reach is lower and
  under the medium mark, `none` otherwise.
- **`bpc.nitro` is a Nitro Boosts use**, one row per use: `thrown` (a prince's owner more than 20 yd
  off its spot, once it had stood there, within 5 s of a bomb landing) or `bomb` (a bomb duty bot more than 10 yd
  beyond its shot reach within 7 s of the bomb's landing).
- **`bpc.defensive` is the tank ladder's pick**, a cast name, `idle` outside a window: Keleseth's tank
  through his empowered Shadow Lance, any tank under 40%. `bpc.humancall` is a call to a human tank.
  `bpc.prison` is a heroic bot's personal button for moving under Shadow Prison: a cast or item name,
  `covered` or `channel` when held back, `none` with nothing to press.
- **`--guide` checks the guide's tactics**: one line each, `pass`, `FAIL` or `n/a` (nothing to judge),
  the value, the threshold in brackets. It reads damage, auras, casts and snapshots, so it measures a
  build that predates a tactic too. Neighbour knockbacks are the Empowered Shock Vortex hits a player
  passes on; Divine Guardian and Aura Mastery count when up on anyone as the vortex lands or the
  Inferno ball goes off, a ball in the phase it appeared in, not the one it lands in, and Aura Mastery
  only for a ball that went off with stacks (its largest raw Flames hit over the plain base plus half a
  stack; a soaked one hits for the base); `inferno away` reads the victim's step from the ball's first
  sample to the one where it chases somebody else, else its last, against the line from the ball; `inferno soak` compares its Flames per member with a plain
  ball's, which a fully soaked ball matches. `tank jobs` reads each prince's victim per snapshot, on a
  tank, Keleseth also on his stand-in (the guide's warlock, a 25H job); `stair-top tanks` Valanar and Taldaram from 0:15 while on an owner, against the spot that
  owner holds (Valanar's when it holds both); `in reach` the time ranged stood out of reach of the empowered prince and his owner short
  of two healers within 38 yd, per phase, where the guide stacks instead; `vortex spread` also names the
  first cast of the second Valanar phase, which the average hides;
  `opening` the first snapshot, healers and ranged more than 6 yd off the raid's median spot, and the
  deaths before 0:15; `keleseth heals` the holder's last snapshot health before each Empowered Shadow
  Lance under 3 stacks; `hymn on landing` Divine Hymn casts within 5 s after a Kinetic Bomb landing that
  hit 3 or more; `nitro boosts` each 54861 applied to a member against its `bpc.nitro` row; `idle
  princes` the `--idle` casts.
- **`--changes` is each tactic change still under test**, one line of its own: this pull's value, then in
  brackets the value before it over 30 valid 25H pulls (`9aed8c1b4`, 28 kills, for `nucleus floor` and
  `holder buffs`; `aeb1f818d`, 30 kills, for the others), its aim and the value it is backed out at.
  `--window` prints the same line over every pull a window report lists, all and per composition, so read
  the verdict there: the numbers in brackets are 25H and over 30 pulls.
  `holder buffs` weighs Beacon of Light and Sacred Shield on whoever owns Keleseth over the time he is
  empowered, and counts the pulls whose first owner died in his phase apart from the other tanks' deaths in it.
  `keleseth threat` counts the kills where he turned on a member that did not hold him in his phase
  (`--flicks`), and the living dealers braked from 0:40 into it. `bomb shots` is the Kinetic Bombs that went
  off, the members' own cast time at bombs (a cast under the 1.5 s global counts as one, Auto Shot as
  none), and how high the bombs got over the council floor. `own places` is the yards healers and
  ranged that own no prince walked themselves, the ranged out of reach and the empowered prince's owner
  short of two healers in each phase, the Empowered Shock Vortex hits a neighbour passed on to healers and ranged per cast
  and to everybody at the first cast of the second Valanar phase, Flames hits, Inferno balls that went
  off with stacks.
"""
from __future__ import annotations

import argparse
import bisect
import collections
import math
import pathlib
import re
import sys
from collections.abc import Callable
from concurrent.futures import ProcessPoolExecutor
from typing import Any, NamedTuple

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import icecrown_citadel as icc  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.geometry import anchor, at, first_seen, frames, guids_of_entry, radius, track  # noqa: E402
from raidobs.paths import LOG_ROOT  # noqa: E402
from raidobs.probes import emitted_keys, holder_spans, silent_keys  # noqa: E402
from raidobs.space import role_held  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, notes, roster_guids  # noqa: E402

ENCOUNTER = "blood-prince-council"
TITLE = "Blood Prince Council"
PRINCES = ((1, "valanar"), (2, "keleseth"), (4, "taldaram"))
PRINCE_ENTRIES = ((1, 37970), (2, 37972), (4, 37973))
VALANAR, TALDARAM = 37970, 37973
DOUBLE_SWING_MS = 300
SWING_KILL_MS = 200
SWING_SHOWN_SHARE = 0.8
SWING_LINES = 6
TARGET_BRANCHES = ("nucleus", "owned", "recover", "lead", "bomb", "misdirect", "skull", "brake", "empowered", "none")
DEFENSIVE = "bpc.defensive"
HUMAN_CALL = "bpc.humancall"
# a button counts for a window from this long before it opens until this long after it closes
WINDOW_LEAD_MS = 1500
WINDOW_TAIL_MS = 1500
# cast names, any rank
TANK_BUTTONS = frozenset({"Last Stand", "Shield Wall", "Divine Protection", "Barkskin", "Frenzied Regeneration",
                          "Survival Instincts", "Anti-Magic Shell", "Vampiric Blood", "Icebound Fortitude"})
VALANAR_BIT = 1
KELESETH_BIT = 2
TALDARAM_BIT = 4
SHADOW_RESONANCE = 71822
EMPOWERED_LANCES = frozenset({71815, 72809, 72810, 72811})
DARK_NUCLEUS = 38369
KINETIC_BOMB = 38454
LIGHTS_HAMMER_TELEPORT = 70781
THEFT_LOOKBACK_MS = 1500
BEAM_CAUSES = ("gone", "taken", "out of 15 yd", "died", "other")
BEAM_GONE_MS = 1500
BEAM_TAKEN_AFTER_MS = 300
BEAM_REACH_YD = 14.0
BEAM_DIED_LEAD_MS = 100
BEAM_DIED_TAIL_MS = 2000
FLOOR_Z = anchor("ICC_BPC_ROOM_CENTER")[2]
SHOT_LEAD_S = radius("BOMB_SHOT_LEAD_S")
SHOT_PEAK_YD = radius("BOMB_PEAK_MAX")
BOMB_HIGH_YD = 25.0
GLOBAL_COOLDOWN_MS = 1500
AUTO_SHOT = 75
BOMB_FALL_SPEED = {False: 2.0, True: 3.0}
HEROIC_DIFFICULTIES = (2, 3)
OFF_FLOOR_YD = 20.0
UNDER_FLOOR_YD = 5.0
BOMB_EXPLOSIONS = frozenset({72052, 72800, 72801, 72802})
EXPLOSION_GAP_MS = 1000
LANDING_BEFORE_MS = 1600
LANDING_AFTER_MS = 6500
LANDING_LOOKAHEAD_MS = 300
LANDING_HEIGHT_YD = 6.0
DAIS_X = 4662.0
SHOT_REACH = {False: radius("NODE_SHOT_REACH"), True: radius("HUNTER_SHOT_REACH")}
CLASS_HUNTER = 3
CLASS_NAMES = {1: "warrior", 2: "paladin", 3: "hunter", 4: "rogue", 5: "priest", 6: "death knight", 7: "shaman",
               8: "mage", 9: "warlock", 11: "druid"}
THROWN_YD = 20.0
THROWN_MS = 2500
VALANAR_SPOT = anchor("ICC_BPC_VALANAR_SPOT")
OFF_SPOT_YD = 20.0
HEAL_REACH_YD = 38.0
OFF_SPOT_DEATH_MS = 2000
SHADOW_PRISON = 72999
NUCLEUS_WALK, STAND_WALK = "icc bpc nucleus", "icc bpc stand"
KELESETH = 37972
OWNER_MELEE_YD = 5.0
FLICK_LANCE_TAIL_MS = 1000
FLICK_LINES = 8
STANDIN_STACKS_LISTED = 4
RIGHTEOUS_DEFENSE = 31789
OPENING_TAUNTS = frozenset({355, 62124, 56222, 6795, RIGHTEOUS_DEFENSE})
OPENING_LINES = 30
IMMUNITIES = frozenset({"Hand of Protection", "Divine Shield", "Ice Block"})
EMPOWERED_VORTEX = frozenset({72039, 73037, 73038, 73039})
VORTEX_KNOCKS = frozenset({72038, 72815, 72816, 72817})
SCATTER_PROBE_MS = 300
SHOCK_VORTEX = 72037
SHOCK_VORTEX_HITS = frozenset({71944, 72812, 72813, 72814})
VORTEX_REACH = radius("VORTEX_RADIUS")
VHIT_TAIL_MS = 2000
VHIT_KNOCK_LEAD_MS = 500
VHIT_CAUSES_SHOWN = 5
VHIT_BOTS_SHOWN = 5
FLAMES = frozenset({71393, 72789, 72790, 72791})
EMPOWERED_FLARES = frozenset({71708, 72785, 72786, 72787})
FLAMES_BASE = {0: 7500, 1: 10000, 2: 10000, 3: 12000}
INFERNO_STACK = {0: 3520, 1: 3200, 2: 5280, 3: 4800}
SPARKS = frozenset({71807, 72796, 72797, 72798})
EXTERNAL_AURAS = frozenset({33206, 47788, 6940})
LUSTS = frozenset({32182, 2825})
LUST_PHASES = ("valanar", "taldaram")
BEACON, SACRED_SHIELD = 53563, 53601
AURA_MASTERY = 31821
DIVINE_GUARDIAN = 70940
INFERNO_BALL, PLAIN_BALL = 38451, 38332
REDIRECT_AURAS = frozenset({35079, 59628})
REDIRECT_CASTS = frozenset({34477, 57934})
MISDIRECT = "bpc.misdirect"
PRESENCE = "bpc.presence"
OPENER_REDIRECT_MS = 15000
BRAKE_LATE_MS = 40000
BALL_CLEAR_YD = 16.5
WAIT = "bpc.wait"
PRISON = "bpc.prison"
PRISON_REASONS = frozenset({"none", "channel", "covered"})
REST = "bpc.rest"
LEAD = "bpc.lead"
WALK_IN = "bpc.walkin"
PRISON_KNOCKS = SHOCK_VORTEX_HITS | VORTEX_KNOCKS | BOMB_EXPLOSIONS
PRISON_KNOCK_MS = 2500
KNOCK_KINDS = {SHOCK_VORTEX_HITS: "a vortex", VORTEX_KNOCKS: "an empowered vortex", BOMB_EXPLOSIONS: "a bomb"}
PRISON_MOVE_MS = 4000
PRISON_LINES = 12
PRISON_CAUSES_SHOWN = 3
GUIDE_KNOCKS_PER_CAST = 2.0
GUIDE_HITS_PER_VORTEX = 1.0
GUIDE_COVER_SHARE = 0.5
GUIDE_HOLD_SHARE = 0.8
GUIDE_OWNER_STACKS = 4
GUIDE_LOW_STACKS = 3
GUIDE_SPARKS_S = 2.0
GUIDE_MOVED_YD = 3.0
GUIDE_AWAY_COS = 0.7
GUIDE_AWAY_SHARE = 0.75
GUIDE_SOAK_RATIO = 2.0
TALDARAM_SPOT = anchor("ICC_BPC_TALDARAM_SPOT")
PLACE = "bpc.place"
PLACE_RESTS = frozenset({"none", "stay", "duty"})
PLACE_REACH = {False: radius("PLACE_CASTER_REACH"), True: radius("PLACE_HUNTER_REACH")}
PLACE_NEAR_YD = radius("PLACE_HUNTER_NEAR")
PLACE_STEP_YD = 0.25
PLACE_JUMP_YD = 70.0
PLACE_GAP_MS = 1500
GUIDE_SPOT_YD = 8.0
GUIDE_SPOT_SETTLE_MS = 15000
GUIDE_OUT_PCT = 12
SHOCK_VORTEX_NPC = 38422
GUIDE_OPENING_MS = 15000
GUIDE_OPENING_OFF_YD = 6.0
GUIDE_KHEAL_PCT = 90.0
DIVINE_HYMN = 64843
GUIDE_HYMN_MS = 5000
GUIDE_HYMN_HIT = 3
NITRO = "bpc.nitro"
NITRO_SPEED = 54861
NITRO_NOTE_MS = 1000
HYMN = "bpc.hymn"
HYMN_CAST = "bpc.hymncast"
HYMN_DEAL_MS = 6000
HYMN_WINDOW_MS = 4000
REFUSED_WALKS = ("icc bpc ball", "icc bpc soak")
REFUSED_TURN_DEG = 45
REGAIN = "bpc.regain"
MASS_DISPEL = "bpc.massdispel"
MASS_DISPEL_SPELL = 32375
IDLE_SWAP_GRACE_MS = 1500
SEARING_TOTEMS = frozenset({2523, 3902, 3903, 3904, 7400, 7402, 15480, 31162, 31164, 31165})
IDLE_SPELLS_LISTED = 8
GUIDE_IDLE_CASTS = 10
REPORT_PULL = re.compile(r"\((\w)\) \|.*?(631_\d+_blood-prince-council_\d+\.ndjson)")
WINDOW_JOBS = 2


def mine(trace: Trace) -> bool:
    return encounter_of(trace) == ENCOUNTER


def refuse(trace: Trace, title: str) -> bool:
    print(title)
    if mine(trace):
        return False
    print(f"  not a {TITLE} pull")
    return True


def pull_progress(trace: Trace) -> tuple[float, str] | None:
    princes = {guid for _, entry in PRINCE_ENTRIES for guid in guids_of_entry(trace, entry)}
    low = None
    for rec in trace.of("snap"):
        if rec["t"] < 0:
            continue
        pool = [row[5] for row in rec.get("u", []) if row[0] in princes and len(row) > 5]
        if len(pool) == len(PRINCE_ENTRIES):
            low = max(pool) if low is None else min(low, max(pool))
    return None if low is None else (float(low), f"{low:.0f}%")


def show_banner(trace: Trace) -> None:
    icc.show_banner(trace)
    if not icc.is_icc(trace):
        return
    if not mine(trace):
        print(f"  not a {TITLE} pull, every section below reads empty")
        return
    gone = [key for key, _, _ in silent_keys(emitted_keys(trace), ENCOUNTER)]
    print(f"probes absent from this trace: {', '.join(gone)}" if gone else "all bpc.* probes present")


def show_phases(trace: Trace) -> None:
    if refuse(trace, "PHASES"):
        return
    steps = icc.phase_steps(trace)
    if not steps:
        print("  bpc.phase never written")
        return
    print("  bpc.phase, each step from the first bot to note it\n")
    print(f"    {'from':>9}  {'held':>9}  empowered")
    for value, start, stop in steps:
        print(f"    {clock(start):>9}  {clock(stop - start):>9}  {value}")


def value_counts(trace: Trace, key: str, word_only: bool = False) -> dict[int, collections.Counter]:
    """Per guid: how many spans each value of `key` started, by its first word when `word_only`."""
    rows: dict[int, collections.Counter] = {}
    for guid, spans in holder_spans(trace, key, icc.pull_end(trace)).items():
        counts: collections.Counter = collections.Counter()
        for value, _, _ in spans:
            counts[value.split(" ")[0] if word_only else value] += 1
        rows[guid] = counts
    return rows


def by_name(trace: Trace, rows: dict) -> list:
    return sorted(rows.items(), key=lambda item: trace.name(item[0]))


def counted(counts: collections.Counter, order: tuple[str, ...] = ()) -> str:
    keys = [key for key in order if counts[key]] + sorted(key for key in counts if key not in order)
    return ", ".join(f"{key} {counts[key]}" for key in keys) or "-"


def show_targets(trace: Trace) -> None:
    if refuse(trace, "TARGETS"):
        return
    rows = value_counts(trace, "bpc.target")
    if not rows:
        print("  bpc.target never written")
        return
    print("  per bot: spans of each resolver branch\n")
    for guid, counts in by_name(trace, rows):
        print(f"    {trace.name(guid)}  {counted(counts, TARGET_BRANCHES)}")


def prince_names(mask: str) -> str:
    bits = int(mask) if mask.isdigit() else 0
    return "+".join(name for bit, name in PRINCES if bits & bit) or "none"


def tank_rows(trace: Trace) -> list[dict]:
    """Per tank that noted bpc.tank: every mask it held in order, as prince names, with its start."""
    rows = []
    for guid, spans in holder_spans(trace, "bpc.tank", icc.pull_end(trace)).items():
        rows.append({"guid": guid, "held": [(prince_names(value), start) for value, start, _ in spans]})
    return sorted(rows, key=lambda row: trace.name(row["guid"]))


def hold_shares(trace: Trace) -> dict[int, collections.Counter]:
    """Per prince bit: milliseconds its victim was one of its owners at that snapshot (`owner`), else
    the victim's role, `none` while nobody owned it."""
    end = icc.pull_end(trace)
    spans = holder_spans(trace, "bpc.tank", end)
    princes = {guid: bit for bit, entry in PRINCE_ENTRIES for guid in guids_of_entry(trace, entry)}
    shots = frames(trace)
    shares: dict[int, collections.Counter] = collections.defaultdict(collections.Counter)
    for index, shot in enumerate(shots):
        if shot["t"] >= end:
            break
        if shot["t"] < 0:
            continue
        step = min(shots[index + 1]["t"] if index + 1 < len(shots) else end, end) - shot["t"]
        for row in shot.get("u", []):
            bit = princes.get(row[0])
            if not bit or len(row) < 8 or not row[7]:
                continue
            owners = {guid for guid, held in spans.items() for value, start, stop in held
                      if start <= shot["t"] < stop and value.isdigit() and int(value) & bit}
            victim = row[7]
            shares[bit]["owner" if victim in owners else role_held(trace, victim) if owners else "none"] += step
    return shares


def show_tanks(trace: Trace) -> None:
    if refuse(trace, "TANKS"):
        return
    rows = tank_rows(trace)
    if not rows:
        print("  bpc.tank never written")
        return
    print("  per tank: the princes it owned, from when\n")
    for row in rows:
        held = ", ".join(f"{names} {clock(start)}" for names, start in row["held"])
        print(f"    {trace.name(row['guid'])}  {held}")
    shares = hold_shares(trace)
    if not shares:
        return
    print("\n  each prince's time on its owner, else on whom by role\n")
    for bit, name in PRINCES:
        counts = shares.get(bit)
        if not counts:
            continue
        total = sum(counts.values()) or 1
        split = ", ".join(f"{who} {span * 100 / total:.0f}%" for who, span in counts.most_common())
        print(f"    {name:<9} {split}")


def swing_rows(trace: Trace) -> list[dict]:
    """Valanar's and Taldaram's melee landing within DOUBLE_SWING_MS of each other on one member: both
    amounts, the member's pool then and its health before the first, and whether it died right after."""
    roster = roster_guids(trace)
    sources = guids_of_entry(trace, VALANAR) | guids_of_entry(trace, TALDARAM)
    deaths = collections.defaultdict(list)
    for death in combat_deaths(trace):
        deaths[death["g"]].append(death["t"])
    rows: list[dict] = []
    last: dict[int, dict] = {}
    for rec in trace.of("dmg"):
        victim = rec.get("d")
        if rec.get("sp") or rec.get("s") not in sources or victim not in roster:
            continue
        prev = last.pop(victim, None)
        if not prev or prev["s"] == rec["s"] or rec["t"] - prev["t"] > DOUBLE_SWING_MS:
            last[victim] = rec
            continue
        pool = trace.maxhp_at(victim, prev["t"])
        rows.append({"t": prev["t"], "victim": victim, "first": prev.get("a", 0), "second": rec.get("a", 0),
                     "pool": pool, "before": prev.get("hp", 100.0) * pool / 100 if pool else None,
                     "killed": any(rec["t"] <= when <= rec["t"] + SWING_KILL_MS for when in deaths[victim])})
    return rows


def kilo(amount: float) -> str:
    return f"{amount / 1000:.1f}k"


def show_swings(trace: Trace) -> None:
    if refuse(trace, "SWINGS"):
        return
    rows = swing_rows(trace)
    if not rows:
        print("  Valanar's and Taldaram's melee never landed together on one member")
        return
    print(f"  Valanar's and Taldaram's melee within {DOUBLE_SWING_MS / 1000:.1f} s on one member, against its"
          f" health pool;\n  shown at {SWING_SHOWN_SHARE:.0%} of the pool or killing\n")
    big = [row for row in rows if row["killed"] or
           (row["pool"] and row["first"] + row["second"] >= SWING_SHOWN_SHARE * row["pool"])]
    for row in big[:SWING_LINES]:
        pool = f"pool {kilo(row['pool'])}" if row["pool"] else "pool unknown"
        before = f", {kilo(row['before'])} before" if row["before"] is not None else ""
        print(f"    {clock(row['t'])}  {trace.name(row['victim'])}  {kilo(row['first'])} + {kilo(row['second'])}"
              f" = {kilo(row['first'] + row['second'])}  {pool}{before}{'  killed' if row['killed'] else ''}")
    if len(big) > SWING_LINES:
        print(f"    and {len(big) - SWING_LINES} more")
    print(f"  {len(rows)} double swings, {len(big)} shown, {sum(row['killed'] for row in rows)} killed")


def spread_rows(trace: Trace) -> list[dict]:
    """Per bot: `walks` (bpc.place spans that walk, by reason), `dodges` (bpc.dodge spans other than none, by
    value), `detours` (bpc.detour, the same) and `hits` (bpc.hits, the same)."""
    counts = {name: value_counts(trace, key) for name, key in
              (("walks", PLACE), ("dodges", "bpc.dodge"), ("detours", "bpc.detour"), ("hits", "bpc.hits"))}
    rows = [{"guid": guid, **{name: collections.Counter({value: n for value, n in counts[name].get(guid, {}).items()
                                                        if value not in PLACE_RESTS}) for name in counts}}
            for guid in set().union(*counts.values())]
    return sorted(rows, key=lambda row: trace.name(row["guid"]))


def show_spread(trace: Trace) -> None:
    if refuse(trace, "SPREAD"):
        return
    rows = spread_rows(trace)
    if not rows:
        print("  bpc.place and bpc.dodge never written")
        return
    print("  per bot: walks to a new place by reason, vortex dodges, walks around a vortex, scatter windows as"
          " hits:count\n")
    for row in rows:
        hits = ", ".join(f"{key}:{row['hits'][key]}" for key in sorted(row["hits"])) or "-"
        print(f"    {trace.name(row['guid'])}  walks {counted(row['walks'])}  dodges {counted(row['dodges'])}"
              f"  detours {counted(row['detours'])}  hits {hits}")


def span_value(spans: dict, guid: int, when: int) -> str | None:
    return next((value for value, start, stop in spans.get(guid, []) if start <= when < stop), None)


def scatter_rows(trace: Trace) -> list[dict]:
    roster = roster_guids(trace)
    hits = [(rec["t"], rec["d"], rec["sp"]) for rec in trace.of("dmg") if rec.get("d") in roster
            and rec.get("sp") in EMPOWERED_VORTEX | VORTEX_KNOCKS]
    places = holder_spans(trace, PLACE, icc.pull_end(trace))
    second = [start for value, start, _ in icc.phase_steps(trace) if value == "valanar"][1:2]
    rows = []
    for land in clusters([when for when, _, spell in hits if spell in EMPOWERED_VORTEX]):
        runners = collections.Counter(trace.role(guid) for guid in roster
                                      if span_value(places, guid, land - SCATTER_PROBE_MS) == "scatter")
        near = [(guid, spell) for when, guid, spell in hits if abs(when - land) <= EXPLOSION_GAP_MS]
        rows.append({"t": land, "runners": runners,
                     "own": collections.Counter(trace.role(guid) for guid, spell in near if spell in EMPOWERED_VORTEX),
                     "shared": collections.Counter(trace.role(guid) for guid, spell in near if spell in VORTEX_KNOCKS),
                     "second": bool(second) and land >= second[0] and not any(row["t"] >= second[0] for row in rows)})
    return rows


def show_scatter(trace: Trace) -> None:
    if refuse(trace, "SCATTER"):
        return
    rows = scatter_rows(trace)
    if not rows:
        print("  no Empowered Shock Vortex landed")
        return
    print("  per Empowered Shock Vortex landing: bots walking to a dealt spot, the hits members took of their own and"
          "\n  those a neighbour passed on, by role\n")
    for row in rows:
        print(f"    {clock(row['t'])}  walking {counted(row['runners'])}  own {counted(row['own'])}"
              f"  shared {counted(row['shared'])}" + ("  first of the second Valanar phase" if row["second"] else ""))
    shared = sum((row["shared"] for row in rows), collections.Counter())
    print(f"  {len(rows)} landings: shared hits {sum(shared.values()) / len(rows):.1f} a cast ({counted(shared)})")


def vortex_hit_rows(trace: Trace) -> list[dict]:
    """Per Shock Vortex hit on a member: `guid`, `how` it got within the vortex's reach and, for a stand
    walk that carried it in, `detour` (its `bpc.detour` as that walk was issued)."""
    roster = roster_guids(trace)
    vortices = live_vortices(trace)
    moves: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("g") in roster and rec.get("ok", 1):
            moves[rec["g"]].append((rec["t"], rec.get("by") or rec.get("k") or "?"))
    detours = holder_spans(trace, "bpc.detour", icc.pull_end(trace))
    tracks = track(trace, roster, ("t", "x", "y"))
    knocks: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("d") in roster and rec.get("sp") in PRISON_KNOCKS:
            kind = next(name for spells, name in KNOCK_KINDS.items() if rec["sp"] in spells)
            knocks[rec["d"]].append((rec["t"], kind))
    rows = []
    for rec in trace.of("dmg"):
        guid = rec.get("d")
        if rec.get("sp") not in SHOCK_VORTEX_HITS or guid not in roster:
            continue
        spot = at(trace, guid, rec["t"])
        live = [vortex for vortex in vortices if vortex[0] <= rec["t"] <= vortex[1] + VHIT_TAIL_MS]
        if not spot or not live:
            rows.append({"guid": guid, "how": "vortex not sampled", "detour": None})
            continue
        first, _, x, y = min(live, key=lambda vortex: math.dist(spot[:2], vortex[2:]))
        outside = [when for when, sx, sy in tracks.get(guid, [])
                   if when < rec["t"] and math.dist((sx, sy), (x, y)) >= VORTEX_REACH]
        crossed = outside[-1] if outside and outside[-1] >= first else None
        if crossed is None:
            walked = [by for when, by in moves[guid] if first <= when < rec["t"]]
            rows.append({"guid": guid, "how": f"{walked[-1]} from inside" if walked else "landed on", "detour": None})
            continue
        knocked = [kind for when, kind in knocks[guid] if crossed - VHIT_KNOCK_LEAD_MS <= when < rec["t"]]
        if knocked:
            rows.append({"guid": guid, "how": f"knocked in by {knocked[-1]}", "detour": None})
            continue
        walks = [(when, by) for when, by in moves[guid] if when <= crossed]
        if not walks:
            rows.append({"guid": guid, "how": "no walk", "detour": None})
            continue
        when, by = walks[-1]
        rows.append({"guid": guid, "how": f"{by} walked in",
                     "detour": span_value(detours, guid, when) if by == STAND_WALK else None})
    return rows


def show_vortex_hits(trace: Trace) -> None:
    if refuse(trace, "VORTEX HITS"):
        return
    rows = vortex_hit_rows(trace)
    if not rows:
        print("  no Shock Vortex hit a member")
        return
    print(f"  per Shock Vortex hit on a member: how it last got within {VORTEX_REACH:.0f} yd of the vortex, by"
          " role: a knock landing\n  as it crossed, else the walk it was on; `from inside` and `landed on` were"
          " inside since the vortex\n  appeared, with and without a walk since\n")
    roles: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
    for row in rows:
        roles[trace.role(row["guid"])][row["how"]] += 1
    for role, counts in sorted(roles.items()):
        print(f"    {role:<6} {sum(counts.values()):>3}  " + ", ".join(
            f"{how} {n}" for how, n in counts.most_common(VHIT_CAUSES_SHOWN)))
    stand = collections.Counter(row["detour"] or "no note" for row in rows if row["how"] == f"{STAND_WALK} walked in")
    if stand:
        print(f"  stand walks in, by bpc.detour as issued: {counted(stand)}")
    most = collections.Counter(row["guid"] for row in rows).most_common(VHIT_BOTS_SHOWN)
    print(f"  {len(rows)} hits; most: " + ", ".join(f"{trace.name(guid)} ({trace.role(guid)}) {n}" for guid, n in most))


def distinct_held(trace: Trace, key: str) -> dict[int, tuple[int, int]]:
    """Per guid: `(distinct units held, straight switches from one to another)` for a unit-valued key."""
    out = {}
    for guid, spans in holder_spans(trace, key, icc.pull_end(trace)).items():
        held = {value for value, _, _ in spans if value != "0"}
        switches = 0
        last = None
        for value, _, _ in spans:
            if value == "0":
                last = None
                continue
            switches += last is not None and last != value
            last = value
        out[guid] = (len(held), switches)
    return out


def bomb_rows(trace: Trace) -> list[dict]:
    """Per duty bot or pet owner: `bombs` (distinct bombs held), `switches` (one bomb straight to
    another), `shots` (bpc.juggle `shoot` spans) and `pet` (distinct bombs its pet stayed under)."""
    shots = value_counts(trace, "bpc.juggle")
    duty = distinct_held(trace, "bpc.bomb")
    pets = distinct_held(trace, "bpc.petbomb")
    rows = []
    for guid in set(duty) | set(pets):
        bombs, switches = duty.get(guid, (0, 0))
        rows.append({"guid": guid, "bombs": bombs, "switches": switches,
                     "shots": shots.get(guid, collections.Counter())["shoot"], "pet": pets.get(guid, (0, 0))[0]})
    return sorted(rows, key=lambda row: (-row["bombs"], -row["pet"], trace.name(row["guid"])))


def show_bombs(trace: Trace) -> None:
    if refuse(trace, "BOMBS"):
        return
    rows = bomb_rows(trace)
    if not rows:
        print("  bpc.bomb and bpc.petbomb never written")
        return
    print("  per duty bot: bombs juggled, bomb-to-bomb switches, shot windows, bombs its pet stayed under\n")
    for row in rows:
        print(f"    {trace.name(row['guid'])}  bombs {row['bombs']}  switches {row['switches']}  shots {row['shots']}"
              f"  pet {row['pet']}")


def show_balls(trace: Trace) -> None:
    if refuse(trace, "BALLS"):
        return
    victims = {guid: chased for guid, counts in value_counts(trace, "bpc.ball").items()
               if (chased := collections.Counter({key: n for key, n in counts.items() if key != "none"}))}
    soaks = value_counts(trace, "bpc.soak")
    flames = {guid: collections.Counter({key: n for key, n in counts.items() if key != "idle"})
              for guid, counts in value_counts(trace, "bpc.flame").items()}
    flames = {guid: counts for guid, counts in flames.items() if counts}
    if not victims and not soaks:
        print("  bpc.ball and bpc.soak never written")
        return
    print("  per bot: ball victim spans by kind and answer, Inferno Flame soaks, Inferno catch buttons\n")
    for guid in sorted(set(victims) | set(soaks) | set(flames), key=trace.name):
        soaked = soaks.get(guid, collections.Counter())["1"]
        print(f"    {trace.name(guid)}  {counted(victims.get(guid, collections.Counter()))}  soaks {soaked}"
              f"  flame {counted(flames.get(guid, collections.Counter()))}")


def redirect_spans(trace: Trace) -> list[tuple[int, int, int]]:
    targets: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("sp") in REDIRECT_CASTS and rec.get("tgt"):
            targets[rec["s"]].append((rec["t"], rec["tgt"]))
    out = []
    for caster, spans in aura_spans(trace, REDIRECT_AURAS).items():
        for start, stop in spans:
            target = next((tgt for when, tgt in reversed(targets.get(caster, [])) if when <= start), None)
            if target:
                out.append((start, stop, target))
    return out


def yards(value: float | None) -> str:
    return "    -" if value is None else f"{value:5.1f}"


def ball_gap(trace: Trace, victim: int, sample: tuple) -> float | None:
    spot = at(trace, victim, sample[0])
    return math.hypot(spot[0] - sample[1], spot[1] - sample[2]) if spot else None


def inferno_rows(trace: Trace) -> list[dict]:
    redirects = redirect_spans(trace)
    deaths = collections.Counter(death.get("killer") for death in combat_deaths(trace))
    stopped: collections.Counter = collections.Counter()
    for rec in notes(trace, WAIT):
        word, _, counter = rec.get("txt", "").partition(" ")
        if word == "stop" and counter.isdigit():
            stopped[int(counter)] += 1
    explosions = inferno_explosions(trace)
    flared: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    largest: collections.Counter = collections.Counter()
    roster = roster_guids(trace)
    for rec in trace.of("dmg"):
        if rec.get("d") not in roster:
            continue
        if rec.get("sp") in EMPOWERED_FLARES:
            flared[rec.get("s")].append((rec["t"], rec["d"]))
        elif rec.get("sp") in FLAMES and rec.get("s") in explosions:
            largest[rec["s"]] = max(largest[rec["s"]], rec.get("a", 0) + rec.get("ab", 0) + rec.get("rs", 0))
    soaks = holder_spans(trace, "bpc.soak", icc.pull_end(trace))
    diff = trace.header.get("diff")
    rows = []
    tracks = track(trace, guids_of_entry(trace, INFERNO_BALL), ("t", "x", "y", "target"))
    for ball, samples in sorted(tracks.items(), key=lambda item: item[1][0][0]):
        chase = next((sample for sample in samples if sample[3]), None)
        end = explosions.get(ball, samples[-1][0])
        hits = [(when, guid) for when, guid in flared.get(ball, []) if when <= end]
        soakers = {guid for guid, spans in soaks.items()
                   if any(value == "1" and samples[0][0] <= start <= end for value, start, _ in spans)}
        left = None
        if ball in explosions and INFERNO_STACK.get(diff):
            left = max(0, round((largest[ball] - FLAMES_BASE.get(diff, 0)) / INFERNO_STACK[diff]))
        row = {"born": samples[0][0], "chase": None, "victim": None, "birth": None, "gap": None, "how": "-",
               "victims": len({sample[3] for sample in samples if sample[3]}),
               "stopped": stopped[ball & 0xFFFFFFFF], "deaths": deaths[ball], "soakers": len(soakers),
               "soaked": len(soakers & {guid for _, guid in hits}), "flares": len(hits), "left": left}
        if chase:
            row.update(chase=chase[0], victim=chase[3], birth=ball_gap(trace, chase[3], samples[0]),
                       gap=ball_gap(trace, chase[3], chase))
            if any(start <= chase[0] <= stop and target == chase[3] for start, stop, target in redirects):
                row["how"] = "redirect"
            elif row["birth"] is not None and row["gap"] is not None and row["birth"] >= BALL_CLEAR_YD > row["gap"]:
                row["how"] = "walked in"
        rows.append(row)
    return rows


def show_infernos(trace: Trace) -> None:
    if refuse(trace, "INFERNOS"):
        return
    rows = inferno_rows(trace)
    if not rows:
        print("  no Ball of Inferno Flame sampled")
        return
    print("  per Ball of Inferno Flame: its first victim's yards to it at birth and at the chase, how it got"
          f" within {BALL_CLEAR_YD} yd, victims, bots {WAIT} stopped,\n  soakers with an Empowered Flare hit of"
          " those dealt, Flare hits before it went off, stacks left as it went off, deaths\n")
    print(f"    {'born':>9}  {'chase':>9}  {'victim':<22}  birth  chase  {'how':<9}  victims  stopped"
          "  soak  flares  left  deaths")
    for row in rows:
        victim = f"{trace.name(row['victim'])} ({trace.role(row['victim'])})" if row["victim"] else "never chased"
        chase = clock(row["chase"]) if row["chase"] is not None else "-"
        soak = f"{row['soaked']}/{row['soakers']}"
        left = "-" if row["left"] is None else str(row["left"])
        print(f"    {clock(row['born']):>9}  {chase:>9}  {victim:<22}  {yards(row['birth'])}  {yards(row['gap'])}"
              f"  {row['how']:<9}  {row['victims']:>7}  {row['stopped']:>7}  {soak:>4}  {row['flares']:>6}"
              f"  {left:>4}  {row['deaths']:>6}")
    how = collections.Counter(row["how"] for row in rows)
    print(f"\n    {len(rows)} balls: {how['redirect']} on a redirect, {how['walked in']} walked in,"
          f" {sum(row['victims'] > 1 for row in rows)} switched victims,"
          f" {sum(row['soaked'] for row in rows)} of {sum(row['soakers'] for row in rows)} soakers hit,"
          f" {sum(row['deaths'] for row in rows)} deaths")


def show_nucleus(trace: Trace) -> None:
    if refuse(trace, "NUCLEUS"):
        return
    rows = value_counts(trace, "bpc.nucleus", word_only=True)
    if not rows:
        print("  bpc.nucleus never written")
        return
    print("  per owner: spans of each nucleus answer\n")
    for guid, counts in by_name(trace, rows):
        print(f"    {trace.name(guid)}  {counted(counts, ('cast', 'hit', 'walk', 'cooldown', 'full', 'none'))}")
    grabs = grab_casts(trace)
    if grabs:
        print("\n  per owner: nucleus grab cast spans by the action's verdict\n")
        for guid, counts in by_name(trace, grabs):
            print(f"    {trace.name(guid)}  {counted(counts, ('OK', 'FAILED'))}")
    walks = owner_walk_rows(trace)
    if not walks:
        return
    print("\n  per Keleseth owner while it held him: nucleus and stand walks issued, switches between the two,"
          "\n  time moving, the highest Shadow Prison tick on it\n")
    for row in walks:
        peak = kilo(row["prison"]) if row["prison"] else "-"
        print(f"    {trace.name(row['guid'])}  nucleus {row['nucleus']}  stand {row['stand']}  flips {row['flips']}"
              f"  moving {row['moving'] / 1000:.1f} s of {row['held'] / 1000:.1f} s  prison peak {peak}")


def grab_casts(trace: Trace) -> dict[int, collections.Counter]:
    """Per bot: its `bpc.nucleus` `cast N` spans, by the nucleus action's verdict standing at that ms. An
    `act` record is written only when the verdict changes, so the last one at or before the span is the
    verdict the cast got, unless the action lost that pass."""
    verdicts: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in trace.of("act"):
        if rec.get("a") == NUCLEUS_WALK:
            verdicts[rec.get("g")].append((rec["t"], rec.get("vd") or "?"))
    rows: dict[int, collections.Counter] = collections.defaultdict(collections.Counter)
    for rec in notes(trace, "bpc.nucleus"):
        if not str(rec.get("txt", "")).startswith("cast"):
            continue
        seen = verdicts.get(rec["g"], [])
        index = bisect.bisect_right([when for when, _ in seen], rec["t"]) - 1
        rows[rec["g"]][seen[index][1] if index >= 0 else "no verdict"] += 1
    return dict(rows)


def owned_intervals(trace: Trace, bit: int) -> dict[int, list[tuple[int, int]]]:
    out: dict[int, list[tuple[int, int]]] = {}
    for guid, spans in holder_spans(trace, "bpc.tank", icc.pull_end(trace)).items():
        held = [(start, stop) for value, start, stop in spans if value.isdigit() and int(value) & bit]
        if held:
            out[guid] = held
    return out


def within(intervals: list[tuple[int, int]], when: int) -> bool:
    return any(start <= when < stop for start, stop in intervals)


def interval_end(intervals: list[tuple[int, int]], when: int) -> int:
    return next(stop for start, stop in intervals if start <= when < stop)


def owner_walk_rows(trace: Trace) -> list[dict]:
    owners = owned_intervals(trace, KELESETH_BIT)
    rows = {guid: {"guid": guid, "nucleus": 0, "stand": 0, "flips": 0, "moving": 0, "prison": 0, "last": None,
                   "held": sum(stop - start for start, stop in spans)} for guid, spans in owners.items()}
    for rec in trace.records:
        row = rows.get(rec.get("g") if rec.get("e") == "move" else rec.get("d"))
        if row is None or not within(owners[row["guid"]], rec.get("t", 0)):
            continue
        if rec.get("e") == "move" and rec.get("by") in (NUCLEUS_WALK, STAND_WALK):
            walk = "nucleus" if rec["by"] == NUCLEUS_WALK else "stand"
            row[walk] += 1
            row["flips"] += row["last"] is not None and row["last"] != walk
            row["last"] = walk
        elif rec.get("e") == "dmg" and rec.get("sp") == SHADOW_PRISON:
            row["prison"] = max(row["prison"], rec.get("a", 0) + rec.get("ab", 0) + rec.get("rs", 0))
    end = icc.pull_end(trace)
    for guid, samples in track(trace, set(owners), ("t", "moving")).items():
        for index, (when, moving) in enumerate(samples):
            if moving and within(owners[guid], when):
                after = samples[index + 1][0] if index + 1 < len(samples) else end
                rows[guid]["moving"] += min(after, end, interval_end(owners[guid], when)) - when
    for row in rows.values():
        del row["last"]
    return sorted(rows.values(), key=lambda row: trace.name(row["guid"]))


def prison_rows(trace: Trace) -> list[dict]:
    roster = roster_guids(trace)
    moves: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    knocks: dict[int, list[int]] = collections.defaultdict(list)
    hits = []
    rows: dict[int, dict] = {}

    def row_of(guid: int) -> dict:
        return rows.setdefault(guid, {"guid": guid, "damage": 0, "ticks": 0, "peak": 0, "deaths": 0, "rest": 0,
                                      "causes": collections.Counter()})

    for rec in trace.records:
        kind = rec.get("e")
        if kind == "move" and rec.get("g") in roster:
            moves[rec["g"]].append((rec.get("t", 0), rec.get("by") or rec.get("k") or "?"))
        elif kind == "dmg" and rec.get("d") in roster:
            if rec.get("sp") in PRISON_KNOCKS:
                knocks[rec["d"]].append(rec.get("t", 0))
            elif rec.get("sp") == SHADOW_PRISON:
                hits.append(rec)
        elif kind == "aura" and rec.get("sp") == SHADOW_PRISON and rec.get("d") in roster:
            row = row_of(rec["d"])
            row["peak"] = max(row["peak"], rec.get("st", 0))
    for times in (*moves.values(), *knocks.values()):
        times.sort()
    for rec in hits:
        when, guid = rec.get("t", 0), rec["d"]
        amount = rec.get("a", 0) + rec.get("ab", 0) + rec.get("rs", 0)
        knock = bisect.bisect_right(knocks[guid], when) - 1
        walk = bisect.bisect_right(moves[guid], when, key=lambda move: move[0]) - 1
        if knock >= 0 and when - knocks[guid][knock] <= PRISON_KNOCK_MS:
            cause = "knockback"
        elif walk >= 0 and when - moves[guid][walk][0] <= PRISON_MOVE_MS:
            cause = moves[guid][walk][1]
        else:
            cause = "no move"
        row = row_of(guid)
        row["damage"] += amount
        row["ticks"] += 1
        row["causes"][cause] += amount
    died: dict[int, list[int]] = collections.defaultdict(list)
    for death in combat_deaths(trace):
        died[death.get("g")].append(death.get("t", 0))
        if last_spell(death) == SHADOW_PRISON and death.get("g") in roster:
            row_of(death["g"])["deaths"] += 1
    for guid, spans in holder_spans(trace, REST, icc.pull_end(trace)).items():
        if guid in roster:
            deaths = sorted(died[guid])
            rest = 0
            for value, start, stop in spans:
                if value == "rest":
                    after = bisect.bisect_right(deaths, start)
                    rest += (min(stop, deaths[after]) if after < len(deaths) else stop) - start
            if rest:
                row_of(guid)["rest"] = rest
    return sorted(rows.values(), key=lambda row: (-row["damage"], trace.name(row["guid"])))


def percent(part: float, whole: float) -> str:
    return f"{part * 100 / whole:.0f}%" if whole else "-"


def show_prison(trace: Trace) -> None:
    if refuse(trace, "PRISON"):
        return
    if trace.header.get("diff") not in HEROIC_DIFFICULTIES:
        print("  normal, no Shadow Prison")
        return
    rows = prison_rows(trace)
    if not rows:
        print("  no Shadow Prison hit or stack on a member")
        return
    print(f"  per member: Shadow Prison damage and ticks, peak stacks, deaths to it, time in {REST} rest, and"
          f"\n  the damage by what moved it: knockback within {PRISON_KNOCK_MS / 1000:.1f} s of a vortex or bomb"
          f" hit, else the last\n  walk within {PRISON_MOVE_MS / 1000:.0f} s, else no move\n")
    for row in rows[:PRISON_LINES]:
        causes = ", ".join(f"{cause} {percent(amount, row['damage'])}"
                           for cause, amount in row["causes"].most_common(PRISON_CAUSES_SHOWN))
        print(f"    {trace.name(row['guid'])} ({trace.role(row['guid'])})  {kilo(row['damage'])} in {row['ticks']}"
              f"  peak {row['peak']}  deaths {row['deaths']}  rest {row['rest'] / 1000:.1f} s"
              f"{'  ' + causes if causes else ''}")
    if len(rows) > PRISON_LINES:
        print(f"    ... {len(rows) - PRISON_LINES} more")
    roles: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
    for row in rows:
        roles[trace.role(row["guid"])].update(row["causes"])
    print()
    for role, causes in sorted(roles.items()):
        total = sum(causes.values())
        if total:
            print(f"    {role:<6} {kilo(total)}  " + ", ".join(
                f"{cause} {percent(amount, total)}" for cause, amount in causes.most_common(PRISON_CAUSES_SHOWN)))


def lance_rows(trace: Trace) -> list[dict]:
    """Per Keleseth phase (`bpc.phase` keleseth, and every lance until the next one): `start`, `owners`
    (who held his bit when a lance hit them, in order), `on_owner` and `on_others` (Empowered Shadow
    Lance hits), `stacks` (the owner's Shadow Resonance beams as each of its hits landed) and `deaths`
    (deaths to the lance)."""
    starts = [start for value, start, _ in icc.phase_steps(trace) if value == "keleseth"]
    if not starts:
        return []
    rows = [{"start": start, "owners": [], "on_owner": 0, "on_others": 0, "stacks": [], "deaths": 0}
            for start in starts]

    def row_at(when: int) -> dict | None:
        held = [row for row in rows if row["start"] <= when]
        return held[-1] if held else None

    masks: dict[int, int] = {}
    beams: dict[int, set] = collections.defaultdict(set)
    for rec in trace.records:
        event = rec.get("e")
        if event == "note" and rec.get("k") == "bpc.tank":
            masks[rec["g"]] = int(rec["txt"]) if str(rec.get("txt", "")).isdigit() else 0
        elif event == "aura" and rec.get("sp") == SHADOW_RESONANCE:
            if rec.get("r"):
                beams[rec["d"]].discard(rec.get("s"))
            else:
                beams[rec["d"]].add(rec.get("s"))
        elif event == "dmg" and rec.get("sp") in EMPOWERED_LANCES:
            row = row_at(rec["t"])
            if row is None:
                continue
            victim = rec.get("d")
            if masks.get(victim, 0) & KELESETH_BIT:
                row["on_owner"] += 1
                row["stacks"].append(len(beams[victim]))
                if victim not in row["owners"]:
                    row["owners"].append(victim)
            else:
                row["on_others"] += 1
    for death in combat_deaths(trace):
        rewind = death.get("rewind") or []
        row = row_at(death["t"])
        if row is not None and rewind and len(rewind[-1]) >= 3 and rewind[-1][2] in EMPOWERED_LANCES:
            row["deaths"] += 1
    return rows


def show_lances(trace: Trace) -> None:
    if refuse(trace, "LANCES"):
        return
    rows = lance_rows(trace)
    if not rows:
        print("  Keleseth was never empowered")
        return
    print("  per Keleseth phase: his owners, Empowered Shadow Lances on them and on others, the owner's"
          " Shadow Resonance\n  stacks as each landed (min/median/max), lance deaths\n")
    for row in rows:
        stacks = sorted(row["stacks"])
        spread = f"{stacks[0]}/{stacks[len(stacks) // 2]}/{stacks[-1]}" if stacks else "-"
        owners = ", ".join(trace.name(guid) for guid in row["owners"]) or "-"
        print(f"    {clock(row['start'])}  {owners}  on owner {row['on_owner']}  on others {row['on_others']}"
              f"  stacks {spread}  deaths {row['deaths']}")


def beam_cause(trace: Trace, owner: int, nucleus: int, when: int, samples: dict, last_frame: int,
               deaths: dict[int, list[int]]) -> str:
    if any(death - BEAM_DIED_LEAD_MS <= when <= death + BEAM_DIED_TAIL_MS for death in deaths.get(owner, ())):
        return "died"
    rows = samples.get(nucleus)
    if not rows:
        return "other"
    if rows[-1][0] < min(when + BEAM_GONE_MS, last_frame):
        return "gone"
    after = next((row for row in rows if row[0] >= when + BEAM_TAKEN_AFTER_MS), None)
    if after and after[3] and after[3] != owner:
        return "taken"
    before = [row for row in rows if row[0] <= when]
    spot = at(trace, owner, when)
    if before and spot and math.dist(before[-1][1:3], spot[:2]) >= BEAM_REACH_YD:
        return "out of 15 yd"
    return "other"


def beam_rows(trace: Trace) -> tuple[list[dict], dict]:
    """Per Keleseth phase (each `bpc.phase` keleseth step): `start`, `stop`, `owners` (who held his bit in
    it), `lost` (Shadow Resonance beams that left a member holding his bit, by cause), `ages` (each gone
    nucleus's age in ms as its beam left), `spawned` (nuclei first seen in it) and `taken` (those a holder
    of his bit took before it ended); then `lost` and `ages` outside his phases."""
    phases = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value == "keleseth"]
    owners = owned_intervals(trace, KELESETH_BIT)
    samples = track(trace, guids_of_entry(trace, DARK_NUCLEUS), ("t", "x", "y", "target"))
    shots = frames(trace)
    last_frame = shots[-1]["t"] if shots else 0
    deaths: dict[int, list[int]] = collections.defaultdict(list)
    for death in combat_deaths(trace):
        deaths[death["g"]].append(death["t"])
    rows = [{"start": start, "stop": stop, "owners": [], "lost": collections.Counter(), "ages": [], "spawned": 0,
             "taken": 0} for start, stop in phases]
    outside = {"lost": collections.Counter(), "ages": []}

    def bucket(when: int) -> dict:
        return next((row for row in rows if row["start"] <= when < row["stop"]), outside)

    for rec in trace.of("aura"):
        owner = rec.get("d")
        if rec.get("sp") != SHADOW_RESONANCE or not rec.get("r") or not within(owners.get(owner, []), rec["t"]):
            continue
        cause = beam_cause(trace, owner, rec.get("s"), rec["t"], samples, last_frame, deaths)
        into = bucket(rec["t"])
        into["lost"][cause] += 1
        if cause == "gone":
            into["ages"].append(rec["t"] - samples[rec.get("s")][0][0])
    for row in rows:
        row["owners"] = [guid for guid, spans in sorted(owners.items(), key=lambda item: item[1][0][0])
                         if any(start < row["stop"] and stop > row["start"] for start, stop in spans)]
    for nucleus_rows in samples.values():
        row = bucket(nucleus_rows[0][0])
        if row is outside:
            continue
        row["spawned"] += 1
        row["taken"] += any(row["start"] <= when <= row["stop"] and victim and within(owners.get(victim, []), when)
                            for when, _, _, victim in nucleus_rows)
    return rows, outside


def lost_text(lost: collections.Counter, ages: list[int]) -> str:
    parts = []
    for cause in BEAM_CAUSES:
        if lost[cause]:
            age = f" ({sorted(ages)[len(ages) // 2] / 1000:.1f} s)" if cause == "gone" and ages else ""
            parts.append(f"{cause} {lost[cause]}{age}")
    return ", ".join(parts) or "none"


def show_beams(trace: Trace) -> None:
    if refuse(trace, "BEAMS"):
        return
    rows, outside = beam_rows(trace)
    if not rows and not outside["lost"]:
        print("  no Shadow Resonance beam left a holder of Keleseth")
        return
    print("  per Keleseth phase: Shadow Resonance beams his owners lost, by cause (gone: the nucleus despawned,"
          "\n  median age; taken by another unit; out of 15 yd; owner died), nuclei spawned in it, those an owner"
          " took\n")
    for row in rows:
        owners = ", ".join(trace.name(guid) for guid in row["owners"]) or "-"
        print(f"    {clock(row['start'])}  {owners}  lost {lost_text(row['lost'], row['ages'])}"
              f"  spawned {row['spawned']}, taken {row['taken']}")
    print(f"  outside his phases: lost {lost_text(outside['lost'], outside['ages'])}")


def keleseth_owners(trace: Trace) -> set[int]:
    return {rec["g"] for rec in notes(trace, "bpc.tank")
            if str(rec.get("txt", "")).isdigit() and int(rec["txt"]) & KELESETH_BIT}


def theft_rows(trace: Trace) -> tuple[list[dict], collections.Counter]:
    nuclei = guids_of_entry(trace, DARK_NUCLEUS)
    masks: dict[int, int] = {}
    victims: dict[int, int] = {}
    casts: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    thefts: dict[int, dict] = {}
    grabs: collections.Counter = collections.Counter()
    for rec in trace.records:
        event = rec.get("e")
        if event == "note" and rec.get("k") == "bpc.tank":
            masks[rec["g"]] = int(rec["txt"]) if str(rec.get("txt", "")).isdigit() else 0
        elif event == "cast" and rec.get("tgt") in nuclei:
            casts[rec.get("s")].append((rec["t"], rec.get("sp")))
        elif event == "snap":
            for row in rec.get("u", []):
                if row[0] not in nuclei or len(row) <= 7:
                    continue
                new, old = row[7], victims.get(row[0])
                victims[row[0]] = new
                if not new or new == old:
                    continue
                if masks.get(new, 0) & KELESETH_BIT:
                    grabs["owner"] += 1
                elif old and masks.get(old, 0) & KELESETH_BIT:
                    grabs["stolen"] += 1
                    theft = thefts.setdefault(new, {"guid": new, "n": 0, "spells": collections.Counter()})
                    theft["n"] += 1
                    for spell in {sp for when, sp in casts[new] if rec["t"] - THEFT_LOOKBACK_MS <= when <= rec["t"]}:
                        theft["spells"][trace.spells.get(spell, f"spell {spell}")] += 1
                else:
                    grabs["other"] += 1
    return sorted(thefts.values(), key=lambda row: (-row["n"], trace.name(row["guid"]))), grabs


def nucleus_lives(trace: Trace) -> dict[str, list[float]]:
    owners = keleseth_owners(trace)
    shots = frames(trace)
    last_frame = shots[-1]["t"] if shots else 0
    lives: dict[str, list[float]] = {"owner": [], "shared": [], "untouched": []}
    for samples in track(trace, guids_of_entry(trace, DARK_NUCLEUS), ("t", "target")).values():
        if samples[-1][0] >= last_frame:
            continue
        holders = {victim for _, victim in samples if victim}
        kind = "untouched" if not holders else "owner" if holders <= owners else "shared"
        lives[kind].append((samples[-1][0] - samples[0][0]) / 1000)
    return lives


def splash_holds(trace: Trace) -> list[tuple[int, int, int]]:
    """`(guid, holds, held ms)` per pet owner whose splash autocasts `bpc.petsplash` held, by name."""
    rows = []
    for guid, spans in holder_spans(trace, "bpc.petsplash", icc.pull_end(trace)).items():
        held = [(start, stop) for value, start, stop in spans if value == "held"]
        if held:
            rows.append((guid, len(held), sum(stop - start for start, stop in held)))
    return sorted(rows, key=lambda row: trace.name(row[0]))


def median_life(lives: list[float]) -> str:
    return f"{sorted(lives)[len(lives) // 2]:.1f} ({len(lives)})" if lives else "-"


def show_thefts(trace: Trace) -> None:
    if refuse(trace, "THEFTS"):
        return
    if not guids_of_entry(trace, DARK_NUCLEUS):
        print("  no Dark Nucleus in this trace")
        return
    rows, grabs = theft_rows(trace)
    print("  Dark Nuclei taken off Keleseth's owner, per thief, with its casts at a nucleus in the 1.5 s before\n")
    for row in rows:
        print(f"    {trace.name(row['guid'])}  thefts {row['n']}  casts {counted(row['spells'])}")
    print(f"  owner grabs {grabs['owner']}, taken off the owner {grabs['stolen']}, other grabs {grabs['other']}")
    splash = splash_holds(trace)
    if splash:
        print("  pet splash autocasts held near a nucleus: "
              + ", ".join(f"{trace.name(guid)} {holds}x {held / 1000:.1f} s" for guid, holds, held in splash))
    lives = nucleus_lives(trace)
    print(f"  nucleus life in s, median (count) of those that died: owner only {median_life(lives['owner'])},"
          f" shared {median_life(lives['shared'])}, no victim {median_life(lives['untouched'])}")


def shot_window(trace: Trace) -> float:
    return min(BOMB_FALL_SPEED[trace.header.get("diff") in HEROIC_DIFFICULTIES] * SHOT_LEAD_S, SHOT_PEAK_YD)


def climb_rows(trace: Trace) -> list[dict]:
    bombs = guids_of_entry(trace, KINETIC_BOMB)
    window = shot_window(trace)
    rows = {guid: {"guid": guid, "first": samples[0][0], "peak": max(z for _, z in samples) - FLOOR_Z,
                   "high": collections.Counter(), "low": 0}
            for guid, samples in track(trace, bombs, ("t", "z")).items()}
    for rec in trace.of("cast"):
        row = rows.get(rec.get("tgt"))
        spot = at(trace, rec.get("tgt"), rec["t"] + (rec.get("ct") or 0)) if row else None
        if spot is None:
            continue
        if spot[2] - FLOOR_Z > window:
            row["high"][trace.name(rec.get("s"))] += 1
        else:
            row["low"] += 1
    return sorted(rows.values(), key=lambda row: row["first"])


def off_floor(trace: Trace, under: bool = False) -> list[tuple[int, float, int]]:
    side, line = (-1, UNDER_FLOOR_YD) if under else (1, OFF_FLOOR_YD)
    roster = roster_guids(trace)
    members = roster | {pet for pet, owner in trace.owners.items() if owner in roster}
    out = []
    for guid, samples in track(trace, members, ("t", "z")).items():
        gone = [(when, side * (z - FLOOR_Z)) for when, z in samples if side * (z - FLOOR_Z) > line]
        if gone:
            out.append((guid, max(far for _, far in gone), gone[0][0]))
    return sorted(out, key=lambda row: row[2])


def show_climb(trace: Trace) -> None:
    if refuse(trace, "CLIMB"):
        return
    rows = climb_rows(trace)
    if rows:
        window = shot_window(trace)
        high = sum(sum(row["high"].values()) for row in rows)
        print(f"  Kinetic Bombs over the floor; casts landing above the {window:.0f} yd shot window\n")
        print(f"  {len(rows)} bombs, highest peak {max(row['peak'] for row in rows):.1f} yd,"
              f" casts above the window {high} of {high + sum(row['low'] for row in rows)}")
        for row in rows:
            if row["high"]:
                print(f"    {clock(row['first'])}  peak {row['peak']:.1f} yd  above {sum(row['high'].values())}:"
                      f" {counted(row['high'])}")
    else:
        print("  no Kinetic Bomb in this trace")

    def gone(under: bool) -> str:
        return ", ".join(f"{trace.name(guid)} {far:.1f} yd from {clock(start)}"
                         for guid, far, start in off_floor(trace, under)) or "none"

    print(f"  off the floor (over {OFF_FLOOR_YD:.0f} yd up): {gone(False)}")
    print(f"  under the floor (over {UNDER_FLOOR_YD:.0f} yd down): {gone(True)}")
    moved = sorted((rec["t"], rec.get("s")) for rec in trace.of("cast") if rec.get("sp") == LIGHTS_HAMMER_TELEPORT)
    teleported = f"{len({guid for _, guid in moved})} units from {clock(moved[0][0])}" if moved else "none"
    print(f"  Light's Hammer Teleport: {teleported}")


def explosion_hits(trace: Trace) -> list[tuple[int, set[int]]]:
    out: list[tuple[int, set[int]]] = []
    last = None
    for rec in trace.of("dmg"):
        if rec.get("sp") not in BOMB_EXPLOSIONS:
            continue
        if last is None or rec["t"] - last > EXPLOSION_GAP_MS:
            out.append((rec["t"], set()))
        out[-1][1].add(rec.get("d"))
        last = rec["t"]
    return out


def landed_bomb(heights: dict[int, list[tuple]], when: int) -> int | None:
    best = None
    for guid, samples in heights.items():
        if not when - LANDING_BEFORE_MS <= samples[-1][0] <= when + LANDING_AFTER_MS:
            continue
        before = [z for t, z in samples if t <= when + LANDING_LOOKAHEAD_MS]
        height = (before[-1] if before else samples[-1][1]) - FLOOR_Z
        if height < LANDING_HEIGHT_YD and (best is None or height < best[1]):
            best = (guid, height)
    return best[0] if best else None


def thrown(trace: Trace, tanks: dict, paths: dict, victims: set[int], when: int) -> list[tuple[int, float]]:
    out = []
    for guid, spans in tanks.items():
        held = any(value not in ("", "0") and start <= when < stop for value, start, stop in spans)
        spot = at(trace, guid, when) if held and guid in victims else None
        if spot is None:
            continue
        far = max((math.dist(spot[:2], (x, y)) for t, x, y in paths.get(guid, []) if when < t <= when + THROWN_MS),
                  default=0.0)
        if far > THROWN_YD:
            out.append((guid, far))
    return out


def landing_rows(trace: Trace) -> list[dict]:
    end = icc.pull_end(trace)
    heights = track(trace, guids_of_entry(trace, KINETIC_BOMB), ("t", "z"))
    duties = holder_spans(trace, "bpc.bomb", end)
    juggles = holder_spans(trace, "bpc.juggle", end)
    tanks = holder_spans(trace, "bpc.tank", end)
    paths = track(trace, set(tanks))
    roster = roster_guids(trace)
    hunters = {member["g"] for member in trace.header.get("roster", []) if member.get("c") == CLASS_HUNTER}
    casts = trace.of("cast")
    rows = []
    for when, victims in explosion_hits(trace):
        bomb = landed_bomb(heights, when)
        spot = at(trace, bomb, when) if bomb else None
        row = {"t": when, "bomb": bomb, "dais": bool(spot) and spot[0] > DAIS_X, "duty": None, "reach": None,
               "far": False, "walked": False, "first": None, "hit": len(victims & roster),
               "thrown": thrown(trace, tanks, paths, victims, when)}
        rows.append(row)
        held = [(start, guid) for guid, spans in duties.items() for value, start, _ in spans
                if bomb and value == str(bomb) and start <= when]
        if not held:
            continue
        since, duty = max(held)
        row["duty"] = duty
        spans = [(value, max(start, since)) for value, start, stop in juggles.get(duty, [])
                 if stop > since and start <= when]
        row["walked"] = any(value == "walk" for value, _ in spans)
        opened = [start for value, start in spans if value == "shoot"]
        if not opened:
            continue
        shooter, target = at(trace, duty, opened[-1]), at(trace, bomb, opened[-1])
        if shooter and target:
            row["reach"] = math.dist(shooter, target)
            row["far"] = row["reach"] > SHOT_REACH[duty in hunters]
        hits = [rec["t"] for rec in casts if rec.get("s") == duty and rec.get("tgt") == bomb
                and opened[-1] <= rec["t"] <= when]
        row["first"] = (hits[0] - opened[-1]) / 1000 if hits else None
    return rows


def landing_line(trace: Trace, row: dict) -> str:
    if row["bomb"] is None:
        duty = "bomb not sampled"
    elif row["duty"] is None:
        duty = "no duty bot"
    elif row["reach"] is None:
        duty = f"{trace.name(row['duty'])}  window never opened" + (", walked" if row["walked"] else "")
    else:
        first = f"first cast +{row['first']:.1f} s" if row["first"] is not None else "no cast"
        duty = (f"{trace.name(row['duty'])}  window at {row['reach']:.0f} yd"
                f"{', walked' if row['walked'] else ''}, {first}")
    line = f"    {clock(row['t'])}  {'dais ' if row['dais'] else 'floor'}  {duty}  hit {row['hit']}"
    thrown_tanks = ", ".join(f"{trace.name(guid)} {yd:.0f} yd" for guid, yd in row["thrown"])
    return line + (f"  thrown {thrown_tanks}" if thrown_tanks else "")


def show_landings(trace: Trace) -> None:
    if refuse(trace, "LANDINGS"):
        return
    rows = landing_rows(trace)
    if not rows:
        print("  no Kinetic Bomb went off")
        return
    print("  Kinetic Bombs that went off: duty bot, its distance as its shot window opened, its first cast"
          " after,\n  members hit, tanks thrown\n")
    for row in rows:
        print(landing_line(trace, row))
    print(f"  {len(rows)} landings: out of reach as the window opened {sum(row['far'] for row in rows)},"
          f" never opened {sum(row['duty'] is not None and row['reach'] is None for row in rows)},"
          f" no duty bot {sum(row['bomb'] is not None and row['duty'] is None for row in rows)},"
          f" bomb not sampled {sum(row['bomb'] is None for row in rows)};"
          f" tanks thrown {sum(len(row['thrown']) for row in rows)}")


def hymn_rows(trace: Trace) -> list[dict]:
    """Per landing hitting GUIDE_HYMN_HIT or more: `when`, `hit`, the priest `dealt` its Divine Hymn
    and `dealt_at`, its `checks` (HYMN_CAST values other than `none` within HYMN_WINDOW_MS of the deal,
    in order), and the first hymn's `caster` and `cast_at` within GUIDE_HYMN_MS."""
    roster = roster_guids(trace)
    end = icc.pull_end(trace)
    deals = sorted((start, guid) for guid, spans in holder_spans(trace, HYMN, end).items()
                   for value, start, _ in spans if value == "1")
    checks = holder_spans(trace, HYMN_CAST, end)
    hymns = sorted((rec["t"], rec["s"]) for rec in trace.of("cast")
                   if rec.get("sp") == DIVINE_HYMN and rec.get("s") in roster)
    rows = []
    for when, victims in explosion_hits(trace):
        if len(victims & roster) < GUIDE_HYMN_HIT:
            continue
        dealt = next(((start, guid) for start, guid in deals if when <= start <= when + HYMN_DEAL_MS), None)
        cast_ = next(((start, guid) for start, guid in hymns if 0 <= start - when <= GUIDE_HYMN_MS), None)
        seen: list[str] = []
        for value, start, stop in checks.get(dealt[1], []) if dealt else []:
            if value != "none" and value not in seen and start <= dealt[0] + HYMN_WINDOW_MS and stop >= dealt[0]:
                seen.append(value)
        rows.append({"when": when, "hit": len(victims & roster),
                     "dealt": dealt[1] if dealt else None, "dealt_at": dealt[0] if dealt else None,
                     "checks": seen,
                     "caster": cast_[1] if cast_ else None, "cast_at": cast_[0] if cast_ else None})
    return rows


def show_hymns(trace: Trace) -> None:
    if refuse(trace, "HYMNS"):
        return
    rows = hymn_rows(trace)
    if not rows:
        print(f"  no Kinetic Bomb landing hit {GUIDE_HYMN_HIT} or more")
        return
    print(f"  per Kinetic Bomb landing hitting {GUIDE_HYMN_HIT} or more: the priest dealt Divine Hymn"
          f" ({HYMN}) and its\n  cover checks ({HYMN_CAST}), the first Divine Hymn within"
          f" {GUIDE_HYMN_MS // 1000} s and its caster, both after the landing\n")

    def after(guid: int | None, stamp: int | None, when: int) -> str:
        return "none" if guid is None else f"{trace.name(guid)} +{(stamp - when) / 1000:.1f} s"

    for row in rows:
        checked = f" ({'/'.join(row['checks'])})" if row["checks"] else ""
        print(f"    {clock(row['when'])}  hit {row['hit']:>2}  dealt {after(row['dealt'], row['dealt_at'], row['when'])}"
              f"{checked}  hymn {after(row['caster'], row['cast_at'], row['when'])}")
    print(f"  {len(rows)} landings: dealt {sum(row['dealt'] is not None for row in rows)},"
          f" a hymn after {sum(row['caster'] is not None for row in rows)}")


def refused_rows(trace: Trace) -> list[dict]:
    """Per ball or soak walk the movement gate refused while an earlier walk still ran: `by`, `turned`
    (over REFUSED_TURN_DEG from that walk, read from the bot's spot) and `under` (that walk's action)."""
    roster = roster_guids(trace)
    last: dict[int, tuple[float, float, str]] = {}
    rows = []
    for rec in trace.of("move"):
        guid = rec.get("g")
        if guid not in roster:
            continue
        if rec.get("ok", 1):
            last[guid] = (rec.get("x", 0.0), rec.get("y", 0.0), rec.get("by") or rec.get("k") or "?")
            continue
        if rec.get("by") not in REFUSED_WALKS or rec.get("r") != "wait" or guid not in last:
            continue
        spot = at(trace, guid, rec["t"])
        if not spot:
            continue
        x, y, under = last[guid]
        was = math.atan2(y - spot[1], x - spot[0])
        now = math.atan2(rec.get("y", 0.0) - spot[1], rec.get("x", 0.0) - spot[0])
        turn = abs((now - was + math.pi) % (2 * math.pi) - math.pi)
        rows.append({"by": rec["by"], "turned": turn > math.radians(REFUSED_TURN_DEG), "under": under})
    return rows


def show_refused(trace: Trace) -> None:
    if refuse(trace, "REFUSED"):
        return
    rows = refused_rows(trace)
    if not rows:
        print("  no ball or soak walk refused while another walk ran")
        return
    print("  ball and soak walks the movement gate refused (`wait`: an earlier walk still ran), the same way"
          f" as\n  that walk or turned over {REFUSED_TURN_DEG} degrees, by the walk it was on\n")
    for by in REFUSED_WALKS:
        mine = [row for row in rows if row["by"] == by]
        if not mine:
            continue
        turned = collections.Counter(row["under"] for row in mine if row["turned"])
        print(f"    {by:<13} same way {sum(not row['turned'] for row in mine)},"
              f" turned {sum(turned.values())}" + (f": {counted(turned)}" if turned else ""))


def offspot_rows(trace: Trace) -> list[dict]:
    owners = owned_intervals(trace, VALANAR_BIT)
    healers = [guid for guid in roster_guids(trace) if trace.role(guid) == "heal"]
    deaths: dict[int, list[int]] = collections.defaultdict(list)
    for death in combat_deaths(trace):
        deaths[death["g"]].append(death["t"])
    end = icc.pull_end(trace)

    def died_after(guid: int, when: int) -> int | None:
        return min((t for t in deaths.get(guid, []) if t >= when), default=None)

    healer_samples = track(trace, set(healers), ("t", "x", "y", "hp"))
    healer_times = {guid: [sample[0] for sample in samples] for guid, samples in healer_samples.items()}

    def living_healer_spots(when: int) -> list[tuple[float, float]]:
        spots = []
        for guid, samples in healer_samples.items():
            index = bisect.bisect_right(healer_times[guid], when) - 1
            if index >= 0 and samples[index][3] > 0:
                spots.append(samples[index][1:3])
        return spots

    rows: list[dict] = []
    for guid, samples in track(trace, set(owners), ("t", "x", "y", "hp")).items():
        settled = False
        row = None
        samples = [sample for sample in samples if within(owners[guid], sample[0]) and sample[0] < end]
        for index, (when, x, y, hp) in enumerate(samples):
            off = math.dist((x, y), VALANAR_SPOT[:2])
            if hp <= 0 or off <= OFF_SPOT_YD:
                settled = settled or hp > 0
                if row:
                    row["stop"], row = when, None
                continue
            if not settled:
                continue
            near = min((math.dist((x, y), spot) for spot in living_healer_spots(when)), default=None)
            if row is None:
                row = {"guid": guid, "start": when, "stop": None, "peak": off, "first": near, "nearest": near,
                       "alone": 0}
                rows.append(row)
            row["peak"] = max(row["peak"], off)
            if near is not None and (row["nearest"] is None or near < row["nearest"]):
                row["nearest"] = near
            if near is None or near > HEAL_REACH_YD:
                after = samples[index + 1][0] if index + 1 < len(samples) else end
                row["alone"] += min(after, interval_end(owners[guid], when)) - when
        if row:
            died = died_after(guid, row["start"])
            row["stop"] = min(died, end) if died is not None else end
    for row in rows:
        died = died_after(row["guid"], row["start"])
        row["died"] = died is not None and died <= row["stop"] + OFF_SPOT_DEATH_MS
    return sorted(rows, key=lambda row: row["start"])


def show_offspot(trace: Trace) -> None:
    if refuse(trace, "OFFSPOT"):
        return
    rows = offspot_rows(trace)
    if not rows:
        print(f"  Valanar's tank never stood more than {OFF_SPOT_YD:.0f} yd off his spot after reaching it")
        return
    print(f"  Valanar's tank more than {OFF_SPOT_YD:.0f} yd off his spot, once he had stood on it: how far, the"
          f" nearest healer\n  at the start and at its closest, time with no healer within {HEAL_REACH_YD:.0f} yd,"
          f" whether he died\n")

    def yards(value: float | None) -> str:
        return f"{value:.0f}" if value is not None else "-"

    for row in rows:
        print(f"    {clock(row['start'])}  {trace.name(row['guid'])}  {(row['stop'] - row['start']) / 1000:.1f} s"
              f"  peak {row['peak']:.0f} yd  healer {yards(row['first'])} -> {yards(row['nearest'])} yd"
              f"  alone {row['alone'] / 1000:.1f} s{'  died' if row['died'] else ''}")
    print(f"  {len(rows)} spans, alone {sum(row['alone'] for row in rows) / 1000:.1f} s,"
          f" died {sum(row['died'] for row in rows)}")


def flick_rows(trace: Trace) -> tuple[list[dict], dict[str, list[int]]]:
    end = icc.pull_end(trace)
    owners = owned_intervals(trace, KELESETH_BIT)
    brakes = {guid: [(start, stop) for value, start, stop in spans if value == "1"]
              for guid, spans in holder_spans(trace, "bpc.brake", end).items()}
    deaths: dict[int, int] = {}
    for death in combat_deaths(trace):
        deaths.setdefault(death["g"], death["t"])
    phases = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value == "keleseth"]
    keleseth = guids_of_entry(trace, KELESETH)
    shots = frames(trace)
    rows: list[dict] = []
    current = None
    reach = {"hold": [0, 0], "phase": [0, 0]}
    for index, shot in enumerate(shots):
        when = shot["t"]
        if when < 0 or when >= end:
            continue
        units = {row[0]: row for row in shot.get("u", [])}
        prince = next((units[guid] for guid in keleseth if guid in units), None)
        if prince is None or len(prince) <= 7:
            continue
        victim = prince[7]
        living = [guid for guid, spans in owners.items() if within(spans, when) and deaths.get(guid, end) > when]
        his_phase = any(a <= when < b for a, b in phases)
        if victim in living and len(units.get(victim, ())) > 2:
            step = min(shots[index + 1]["t"] if index + 1 < len(shots) else end, end) - when
            close = step if math.dist(prince[1:3], units[victim][1:3]) <= OWNER_MELEE_YD else 0
            for scope in ("hold", "phase") if his_phase else ("hold",):
                reach[scope][0] += close
                reach[scope][1] += step
        if current and victim != current["guid"]:
            current["stop"], current = when, None
        if current or not victim or victim in living or not living or not his_phase:
            continue
        owner = units.get(living[0], ())
        current = {"t": when, "stop": end, "guid": victim, "owner": living[0],
                   "yd": math.dist(prince[1:3], owner[1:3]) if len(owner) > 2 else None,
                   "braked": within(brakes.get(victim, []), when)}
        rows.append(current)
    lances = [(rec["t"], rec.get("d"), rec.get("a", 0)) for rec in trace.of("dmg") if rec.get("sp") in EMPOWERED_LANCES]
    for row in rows:
        last = row["stop"] + FLICK_LANCE_TAIL_MS
        row["lanced"] = sum(amount for when, victim, amount in lances if victim == row["guid"] and row["t"] <= when <= last)
        row["killed"] = row["t"] <= deaths.get(row["guid"], -1) <= last
    return rows, reach


def show_flicks(trace: Trace) -> None:
    if refuse(trace, "FLICKS"):
        return
    rows, reach = flick_rows(trace)
    if not reach["hold"][1] and not rows:
        print("  Keleseth never stood on a living owner")
        return
    print("  Keleseth's victim leaving his living owner in his phase: to whom, braked or not, the owner's distance"
          "\n  from him then, Empowered Shadow Lances on that member until he left it\n")
    for row in rows[:FLICK_LINES]:
        yards = f"{row['yd']:.0f} yd" if row["yd"] is not None else "unseen"
        lanced = f"  lanced {kilo(row['lanced'])}" if row["lanced"] else ""
        print(f"    {clock(row['t'])}  {trace.name(row['guid'])} {role_held(trace, row['guid'])}"
              f"  {'braked' if row['braked'] else 'free'}  owner {trace.name(row['owner'])} {yards}{lanced}"
              f"{'  killed' if row['killed'] else ''}")
    if len(rows) > FLICK_LINES:
        print(f"    and {len(rows) - FLICK_LINES} more")
    hold, phase = (f"{close * 100 / held:.0f}%" if held else "-" for close, held in (reach["hold"], reach["phase"]))
    print(f"  {len(rows)} flicks, {sum(row['braked'] for row in rows)} onto braked bots,"
          f" {sum(row['killed'] for row in rows)} killed; owner within {OWNER_MELEE_YD:.0f} yd of him {hold}"
          f" of his hold, {phase} in his phase")


def class_name(value) -> str:
    return CLASS_NAMES.get(value, str(value)) if isinstance(value, int) else str(value or "?")


def death_mechanic(trace: Trace, death: dict) -> str:
    rewind = sorted((row for row in death.get("rewind") or [] if len(row) >= 3), key=lambda row: row[0])
    if not rewind:
        return f"killed by {trace.name(death.get('killer'))}"
    name = trace.spell(rewind[-1][2])
    return f"melee from {trace.name(rewind[-1][1])}" if name == "melee" else name


def standin_rows(trace: Trace) -> list[dict]:
    owners = {guid: spans for guid, spans in owned_intervals(trace, KELESETH_BIT).items()
              if trace.role(guid) != "tank"}
    if not owners:
        return []
    classes = {member["g"]: class_name(member.get("c")) for member in trace.header.get("roster", [])}
    rows = {guid: {"guid": guid, "cls": classes.get(guid, "?"), "start": spans[0][0],
                   "held": sum(stop - start for start, stop in spans), "stacks": [], "immune": [], "died": None,
                   "by": None}
            for guid, spans in owners.items()}
    beams: dict[int, set] = collections.defaultdict(set)
    for rec in trace.records:
        event = rec.get("e")
        if event == "aura" and rec.get("sp") == SHADOW_RESONANCE:
            if rec.get("r"):
                beams[rec["d"]].discard(rec.get("s"))
            else:
                beams[rec["d"]].add(rec.get("s"))
        elif event == "aura" and not rec.get("r") and rec.get("d") in rows and within(owners[rec["d"]], rec["t"]):
            name = trace.spells.get(rec.get("sp"), "")
            if name in IMMUNITIES:
                rows[rec["d"]]["immune"].append((rec["t"], name))
        elif event == "dmg" and rec.get("sp") in EMPOWERED_LANCES and rec.get("d") in rows:
            if within(owners[rec["d"]], rec["t"]):
                rows[rec["d"]]["stacks"].append(len(beams[rec["d"]]))
    for death in combat_deaths(trace):
        row = rows.get(death["g"])
        if row and row["died"] is None and row["start"] <= death["t"] <= owners[death["g"]][-1][1] + FLICK_LANCE_TAIL_MS:
            row["died"], row["by"] = death["t"], death_mechanic(trace, death)
    end = icc.pull_end(trace)
    walks, regains = holder_spans(trace, WALK_IN, end), holder_spans(trace, REGAIN, end)
    for guid, row in rows.items():
        row["walks"], row["reached"] = walk_counts(walks.get(guid, []))
        row["regains"], row["regained"] = walk_counts(regains.get(guid, []))
    return sorted(rows.values(), key=lambda row: (row["start"], trace.name(row["guid"])))


def walk_counts(spans: list[tuple[str, int, int]]) -> tuple[int, int]:
    walks = reached = 0
    walked = False
    for value, _, _ in spans:
        if value == "walk":
            walked = True
        elif value != "wait":
            walks += walked
            reached += walked and value == "in"
            walked = False
    return walks + walked, reached


def opening_rows(trace: Trace) -> tuple[list[tuple[int, str]], dict[str, int], collections.Counter, int]:
    bits = {guid: bit for bit, entry in PRINCE_ENTRIES for guid in guids_of_entry(trace, entry)}
    names = dict(PRINCES)
    rows: list[tuple[int, str]] = []
    off = {name: 0 for _, name in PRINCES}
    last: dict[int, int] = {}
    shots = [shot for shot in frames(trace) if 0 <= shot["t"] <= GUIDE_OPENING_MS]
    for index, shot in enumerate(shots):
        until = shots[index + 1]["t"] if index + 1 < len(shots) else GUIDE_OPENING_MS
        for row in shot.get("u", []):
            bit = bits.get(row[0])
            if bit is None or len(row) <= 7 or not row[7]:
                continue
            victim = row[7]
            if trace.role(victim) != "tank":
                off[names[bit]] += until - shot["t"]
            if last.get(bit) != victim:
                last[bit] = victim
                rows.append((shot["t"], f"{names[bit]} on {trace.name(victim)} ({trace.role(victim)})"))
    taunts = collections.Counter()
    for rec in trace.of("cast"):
        if 0 <= rec["t"] <= GUIDE_OPENING_MS and rec.get("sp") in OPENING_TAUNTS:
            taunts["Righteous Defense" if rec["sp"] == RIGHTEOUS_DEFENSE else "taunts"] += 1
            rows.append((rec["t"], f"{trace.name(rec['s'])} casts {trace.spell(rec['sp'])} on"
                                   f" {trace.name(rec.get('tgt', 0))}"))
    waiting: set[int] = set()
    for rec in sorted(notes(trace, LEAD), key=lambda rec: rec["t"]):
        held = rec.get("txt") == "wait"
        if 0 <= rec["t"] <= GUIDE_OPENING_MS and (held or rec["g"] in waiting):
            rows.append((rec["t"], f"{trace.name(rec['g'])} {'holds its walk for threat' if held else 'walks on'}"))
        if held:
            waiting.add(rec["g"])
        else:
            waiting.discard(rec["g"])
    deaths = [death for death in combat_deaths(trace) if death["t"] <= GUIDE_OPENING_MS]
    for death in deaths:
        rows.append((death["t"], f"{trace.name(death['g'])} ({trace.role(death['g'])}) died"))
    return sorted(rows, key=lambda row: row[0]), off, taunts, len(deaths)


def show_opening(trace: Trace) -> None:
    if refuse(trace, "OPENING"):
        return
    rows, off, taunts, deaths = opening_rows(trace)
    if not rows:
        print(f"  no prince victim, taunt or death in the first {GUIDE_OPENING_MS // 1000} s")
        return
    print(f"  the first {GUIDE_OPENING_MS // 1000} s: each prince's victim as it changes, its owners' taunts"
          f" (Righteous Defense\n  included), their spot walks held for threat (bpc.lead) and deaths\n")
    for when, line in rows[:OPENING_LINES]:
        print(f"    {clock(when)}  {line}")
    if len(rows) > OPENING_LINES:
        print(f"    and {len(rows) - OPENING_LINES} more")
    away = ", ".join(f"{name} {ms / 1000:.1f} s" for name, ms in off.items())
    print(f"  off a tank: {away}; taunts {taunts['taunts']}, Righteous Defense {taunts['Righteous Defense']};"
          f" deaths {deaths}")


def show_standins(trace: Trace) -> None:
    if refuse(trace, "STANDINS"):
        return
    rows = standin_rows(trace)
    if not rows:
        print("  nobody outside the tank role held Keleseth")
        return
    print("  per member outside the tank role that held Keleseth: its class, from when, how long, Empowered Shadow"
          "\n  Lances on it and its Shadow Resonance stacks as each landed, immunities on it and its death while it"
          "\n  held him\n")
    for row in rows:
        stacks = row["stacks"]
        spread = ", ".join(map(str, stacks)) if len(stacks) <= STANDIN_STACKS_LISTED else f"{min(stacks)}-{max(stacks)}"
        lances = f"  lances {len(stacks)} at {spread}" if stacks else "  lances 0"
        died = f"  died {clock(row['died'])} {row['by']}" if row["died"] is not None else ""
        immune = "".join(f"  {name} {clock(when)}" for when, name in row["immune"])
        walks = f"  walked in {row['reached']} of {row['walks']}" if row["walks"] else ""
        regains = f"  back in taunt reach {row['regained']} of {row['regains']}" if row["regains"] else ""
        print(f"    {trace.name(row['guid'])}  {row['cls']}  {clock(row['start'])}  {row['held'] / 1000:.1f} s"
              f"{lances}{walks}{regains}{immune}{died}")
    classes = collections.Counter(row["cls"] for row in rows)
    print(f"  {len(rows)} stand-ins: {counted(classes)}; died holding him {sum(row['died'] is not None for row in rows)}")


def brake_rows(trace: Trace) -> list[tuple[int, int, int]]:
    """`(guid, holds, held ms)` per bot the threat brake held, by name."""
    rows = []
    for guid, spans in holder_spans(trace, "bpc.brake", icc.pull_end(trace)).items():
        held = [(start, stop) for value, start, stop in spans if value == "1"]
        rows.append((guid, len(held), sum(stop - start for start, stop in held)))
    return sorted(rows, key=lambda row: trace.name(row[0]))


def show_brake(trace: Trace) -> None:
    if refuse(trace, "BRAKE"):
        return
    rows = brake_rows(trace)
    if not rows:
        print("  bpc.brake never written")
        return
    print("  per bot: threat brake holds on the empowered prince and their total\n")
    for guid, holds, held in rows:
        print(f"    {trace.name(guid)}  holds {holds}  held {clock(held)}")


def show_dispels(trace: Trace) -> None:
    if refuse(trace, "DISPELS"):
        return
    end = icc.pull_end(trace)
    dealt: collections.Counter = collections.Counter()
    for _, spans in holder_spans(trace, "bpc.dispel", end).items():
        for value, _, _ in spans:
            if value.isdigit() and value != "0":
                dealt[int(value)] += 1
    mass: collections.Counter = collections.Counter()
    for guid, spans in holder_spans(trace, MASS_DISPEL, end).items():
        mass[guid] += sum(value.isdigit() and value != "0" for value, _, _ in spans)
    casts = collections.Counter(rec.get("s") for rec in trace.of("cast") if rec.get("sp") == MASS_DISPEL_SPELL)
    if not dealt and not +mass:
        print("  bpc.dispel never written")
        return
    print("  per dispeller: Glittering Sparks carriers it was dealt; Mass Dispels dealt and cast\n")
    for guid in sorted(set(dealt) | set(+mass), key=trace.name):
        both = f"  mass dispel {mass[guid]} dealt, {casts[guid]} cast" if mass[guid] else ""
        print(f"    {trace.name(guid)}  {dealt[guid]}{both}")


def idle_casts(trace: Trace, totems: bool = False) -> list[tuple[int, int, int]]:
    princes = {guid: bit for bit, entry in PRINCE_ENTRIES for guid in guids_of_entry(trace, entry)}
    names = dict(PRINCES)
    steps = icc.phase_steps(trace)
    owners = {bit: owned_intervals(trace, bit) for bit, _ in PRINCES}
    opener = {guid: [(start, stop) for value, start, stop in spans if value != "0"]
              for guid, spans in holder_spans(trace, MISDIRECT, icc.pull_end(trace)).items()}
    roster = roster_guids(trace)
    out = []
    for rec in trace.of("cast"):
        bit = princes.get(rec.get("tgt"))
        caster = rec.get("s")
        member = caster if caster in roster else trace.owners.get(caster)
        if (bit is None or member not in roster or rec.get("tr") or
                (trace.entries.get(caster) in SEARING_TOTEMS) != totems):
            continue
        step = next(((value, start) for value, start, stop in steps if start <= rec["t"] < stop), None)
        if step is None or step[0] == names[bit] or rec["t"] - step[1] < IDLE_SWAP_GRACE_MS:
            continue
        if caster == member and within(owners[bit].get(member, []), rec["t"]):
            continue
        if caster == member and bit == KELESETH_BIT and within(opener.get(member, []), rec["t"]):
            continue
        out.append((rec["t"], caster, rec.get("sp")))
    return out


def show_idle(trace: Trace) -> None:
    if refuse(trace, "IDLE"):
        return
    casts = idle_casts(trace)
    totem = len(idle_casts(trace, totems=True))
    left_out = f"; Searing Totem attacks left out {totem}" if totem else ""
    if not casts:
        print(f"  no cast on an idle prince by a member that does not own him{left_out}")
        return
    print("  casts on a prince without the Invocation by members that don't own him and pets, from 1.5 s after"
          "\n  each Invocation move, by spell, then by role\n")
    spells = collections.Counter(trace.spell(spell) for _, _, spell in casts)
    for name, n in spells.most_common(IDLE_SPELLS_LISTED):
        print(f"    {name}  {n}")
    if len(spells) > IDLE_SPELLS_LISTED:
        print(f"    and {len(spells) - IDLE_SPELLS_LISTED} more spells")
    roles = collections.Counter(trace.role(caster) if caster in roster_guids(trace) else "pet"
                                for _, caster, _ in casts)
    print(f"  {len(casts)} casts: {counted(roles)}{left_out}")


def casts_named(trace: Trace, names: frozenset) -> list[tuple[int, int, str]]:
    """`(t, guid, spell name)` for every roster cast of one of `names`, once per ms."""
    roster = roster_guids(trace)
    named = ((rec["t"], rec.get("s"), trace.spells.get(rec.get("sp"), "")) for rec in trace.of("cast")
             if rec.get("s") in roster)
    return sorted({cast for cast in named if cast[2] in names})


def tank_windows(trace: Trace) -> list[tuple[int, int, int, list[str]]]:
    """`(start, stop, tank, values)` per run of non-idle `bpc.defensive` values of one tank."""
    end = icc.pull_end(trace)
    out = []
    for guid, spans in holder_spans(trace, DEFENSIVE, end).items():
        run: list[tuple[str, int, int]] = []
        for span in spans + [("idle", end, end)]:
            if span[0] != "idle":
                run.append(span)
            elif run:
                out.append((run[0][1], run[-1][2], guid, [value for value, _, _ in run]))
                run = []
    return sorted(out)


def show_defensives(trace: Trace) -> None:
    if refuse(trace, "DEFENSIVES"):
        return
    windows = tank_windows(trace)
    if not windows:
        print(f"  {DEFENSIVE} never offered a button")
    casts = casts_named(trace, TANK_BUTTONS)
    for start, stop, tank, values in windows:
        low, high = start - WINDOW_LEAD_MS, stop + WINDOW_TAIL_MS
        spent = [cast for cast in casts if cast[1] == tank and low <= cast[0] <= high]
        offered = ", ".join(dict.fromkeys(values))
        cast = ", ".join(f"{name} {(when - start) / 1000:+.1f}s" for when, _, name in spent) or "none"
        print(f"  {clock(start)}  {trace.name(tank):<10} {clock(stop - start):>9}  offered {offered}; cast {cast}")
    calls = notes(trace, HUMAN_CALL)
    if calls:
        print("  calls to a human tank  " + ", ".join(f"{rec['txt']} {clock(rec['t'])}" for rec in calls))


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


def median(values: list) -> float:
    ordered = sorted(values)
    return ordered[len(ordered) // 2]


def share(part: int, whole: int) -> str:
    return f"{part} of {whole} ({part * 100 / whole:.0f}%)" if whole else "0 of 0"


def clusters(times: list[int], gap: int = EXPLOSION_GAP_MS) -> list[int]:
    """The first ms of each run of `times` with no gap over `gap` inside it."""
    out: list[int] = []
    last = None
    for when in sorted(times):
        if last is None or when - last > gap:
            out.append(when)
        last = when
    return out


def aura_spans(trace: Trace, spells: frozenset) -> dict[int, list[tuple[int, int]]]:
    """Per roster member: `(from, to)` while one of `spells` was on it, the last open one running to the end."""
    roster = roster_guids(trace)
    end = icc.pull_end(trace)
    opened: dict[tuple, int] = {}
    spans: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in trace.of("aura"):
        if rec.get("sp") not in spells or rec.get("d") not in roster:
            continue
        key = (rec["d"], rec.get("sp"), rec.get("s"))
        if rec.get("r"):
            if key in opened:
                spans[rec["d"]].append((opened.pop(key), rec["t"]))
        else:
            opened.setdefault(key, rec["t"])
    for (guid, _, _), start in opened.items():
        spans[guid].append((start, end))
    return spans


def anyone_under(spans: dict[int, list[tuple[int, int]]], when: int) -> bool:
    return any(within(held, when) for held in spans.values())


def phase_at(trace: Trace, when: int) -> tuple[str, int]:
    """The empowered prince at `when` and the start of its step."""
    found = ("none", 0)
    for value, start, _ in icc.phase_steps(trace):
        if start > when:
            break
        found = (value, start)
    return found


def guide_vortex_spread(trace: Trace):
    rows = scatter_rows(trace)
    if not rows:
        return None, "no Empowered Shock Vortex landed"
    knocks = sum(sum(row["shared"].values()) for row in rows)
    rate = knocks / len(rows)
    second = "".join(f"; first of the second Valanar phase {sum(row['shared'].values())}" for row in rows if row["second"])
    return (rate <= GUIDE_KNOCKS_PER_CAST,
            f"{rate:.1f} knockbacks off a neighbour per cast ({knocks} / {len(rows)}){second}")


def guide_vortex_dodge(trace: Trace):
    roster = roster_guids(trace)
    vortexes = sum(rec.get("sp") == SHOCK_VORTEX for rec in trace.of("cast"))
    hits = sum(rec.get("sp") in SHOCK_VORTEX_HITS and rec.get("d") in roster for rec in trace.of("dmg"))
    if not vortexes:
        return None, "no Shock Vortex cast"
    rate = hits / vortexes
    return rate <= GUIDE_HITS_PER_VORTEX, f"{rate:.1f} hits per vortex ({hits} / {vortexes})"


def guide_divine_guardian(trace: Trace):
    roster = roster_guids(trace)
    casts = clusters([rec["t"] for rec in trace.of("dmg") if rec.get("sp") in EMPOWERED_VORTEX
                      and rec.get("d") in roster])
    if not casts:
        return None, "no Empowered Shock Vortex landed"
    guarded = aura_spans(trace, frozenset({DIVINE_GUARDIAN}))
    covered = sum(anyone_under(guarded, when) for when in casts)
    return covered >= GUIDE_COVER_SHARE * len(casts), f"{share(covered, len(casts))} landings under Divine Guardian"


def guide_bombs(trace: Trace):
    bombs = guids_of_entry(trace, KINETIC_BOMB)
    if not bombs:
        return None, "no Kinetic Bomb"
    pets = set(trace.owners)
    petted = {row[7] for shot in frames(trace) for row in shot.get("u", [])
              if row[0] in pets and len(row) > 7 and row[7] in bombs}
    landed = len(explosion_hits(trace))
    return landed == 0, f"{landed} of {len(bombs)} went off; a pet on {share(len(petted), len(bombs))}"


def guide_holds(trace: Trace):
    shares = hold_shares(trace)
    owned = {name: shares[bit]["owner"] / sum(shares[bit].values()) for bit, name in PRINCES
             if sum(shares.get(bit, {}).values())}
    if not owned:
        return None, "bpc.tank never written"
    return (min(owned.values()) >= GUIDE_HOLD_SHARE,
            ", ".join(f"{name} {part * 100:.0f}%" for name, part in owned.items()))


def guide_nuclei(trace: Trace):
    stacks = [stack for row in lance_rows(trace) for stack in row["stacks"]]
    if not stacks:
        return None, "no Empowered Shadow Lance on Keleseth's owner"
    middle = median(stacks)
    return middle >= GUIDE_OWNER_STACKS, f"median {middle} stacks at {len(stacks)} lances on the owner"


def guide_thefts(trace: Trace):
    if not guids_of_entry(trace, DARK_NUCLEUS):
        return None, "no Dark Nucleus"
    rows, _ = theft_rows(trace)
    by_tanks = sum(row["n"] for row in rows if trace.role(row["guid"]) == "tank")
    return by_tanks == 0, f"{by_tanks} by tanks, {sum(row['n'] for row in rows)} by anyone"


def last_spell(death: dict) -> int | None:
    rewind = sorted((row for row in death.get("rewind") or [] if len(row) >= 3), key=lambda row: row[0])
    return rewind[-1][2] if rewind else None


def guide_externals(trace: Trace):
    externals = aura_spans(trace, EXTERNAL_AURAS)
    beams: dict[int, set] = collections.defaultdict(set)
    low = covered = 0
    for rec in trace.records:
        if rec.get("e") == "aura" and rec.get("sp") == SHADOW_RESONANCE:
            if rec.get("r"):
                beams[rec["d"]].discard(rec.get("s"))
            else:
                beams[rec["d"]].add(rec.get("s"))
        elif rec.get("e") == "dmg" and rec.get("sp") in EMPOWERED_LANCES and len(beams[rec.get("d")]) < GUIDE_LOW_STACKS:
            low += 1
            covered += within(externals.get(rec.get("d"), []), rec["t"])
    deaths = sum(last_spell(death) in EMPOWERED_LANCES for death in combat_deaths(trace))
    if not low:
        return None, f"no Empowered Shadow Lance under {GUIDE_LOW_STACKS} stacks; lance deaths {deaths}"
    return (covered >= GUIDE_COVER_SHARE * low,
            f"{share(covered, low)} lances under {GUIDE_LOW_STACKS} stacks; lance deaths {deaths}")


def guide_sparks(trace: Trace):
    held = [stop - start for spans in aura_spans(trace, SPARKS).values() for start, stop in spans]
    if not held:
        return None, "no Glittering Sparks on a member"
    middle = median(held) / 1000
    return middle <= GUIDE_SPARKS_S, f"median {middle:.1f} s on a member ({len(held)} carriers)"


def inferno_explosions(trace: Trace) -> dict[int, int]:
    """Per Ball of Inferno Flame that went off: the ms of its Flames."""
    balls = guids_of_entry(trace, INFERNO_BALL)
    out: dict[int, int] = {}
    for rec in trace.of("dmg"):
        if rec.get("sp") in FLAMES and rec.get("s") in balls:
            out.setdefault(rec["s"], rec["t"])
    return out


def guide_inferno_away(trace: Trace):
    away = moved = 0
    for ball, samples in track(trace, guids_of_entry(trace, INFERNO_BALL), ("t", "x", "y", "target")).items():
        start = next((sample for sample in samples if sample[3]), None)
        if start is None:
            continue
        stop = next((sample for sample in samples if sample[3] and sample[3] != start[3]), samples[-1])
        before, after = at(trace, start[3], start[0]), at(trace, start[3], stop[0])
        if not before or not after:
            continue
        step = (after[0] - before[0], after[1] - before[1])
        length = math.hypot(*step)
        if length < GUIDE_MOVED_YD:
            continue
        moved += 1
        outward = (before[0] - start[1], before[1] - start[2])
        reach = math.hypot(*outward) or 1.0
        away += (step[0] * outward[0] + step[1] * outward[1]) / (length * reach) >= GUIDE_AWAY_COS
    if not moved:
        return None, "no Inferno victim moved"
    return away >= GUIDE_AWAY_SHARE * moved, f"{share(away, moved)} victims that moved went away from the ball"


def stacked_explosions(trace: Trace) -> dict[int, int]:
    """Per Ball of Inferno Flame that went off with stacks: the ms of its Flames. A ball soaked down to
    none hits for the plain Flames base, so its largest raw hit stays under base plus half a stack."""
    diff = trace.header.get("diff")
    line = FLAMES_BASE.get(diff, 0) + INFERNO_STACK.get(diff, 0) / 2
    explosions = inferno_explosions(trace)
    roster = roster_guids(trace)
    largest: collections.Counter = collections.Counter()
    for rec in trace.of("dmg"):
        if rec.get("sp") in FLAMES and rec.get("s") in explosions and rec.get("d") in roster:
            largest[rec["s"]] = max(largest[rec["s"]], rec.get("a", 0) + rec.get("ab", 0) + rec.get("rs", 0))
    return {ball: when for ball, when in explosions.items() if largest[ball] > line}


def guide_aura_mastery(trace: Trace):
    explosions = inferno_explosions(trace)
    if not explosions:
        return None, "no Ball of Inferno Flame went off"
    stacked = stacked_explosions(trace)
    if not stacked:
        return None, f"no Inferno ball went off with stacks ({len(explosions)} soaked to none)"
    mastery = aura_spans(trace, frozenset({AURA_MASTERY}))
    phase = {ball: phase_at(trace, first_seen(trace, [ball]) or when)[1] for ball, when in stacked.items()}
    phases = set(phase.values())
    covered = {phase[ball] for ball, when in stacked.items() if anyone_under(mastery, when)}
    hits = sum(anyone_under(mastery, when) for when in stacked.values())
    return (len(covered) == len(phases),
            f"{len(covered)} of {len(phases)} phases with a stacked explosion; {share(hits, len(stacked))} of those")


def guide_inferno_soak(trace: Trace):
    inferno, plain = guids_of_entry(trace, INFERNO_BALL), guids_of_entry(trace, PLAIN_BALL)
    raw = {True: [], False: []}
    for rec in trace.of("dmg"):
        if rec.get("sp") in FLAMES and (rec.get("s") in inferno or rec.get("s") in plain):
            raw[rec.get("s") in inferno].append(rec.get("a", 0) + rec.get("ab", 0) + rec.get("rs", 0))
    if not raw[True] or not raw[False]:
        return None, "no Inferno and plain Flames to compare"
    ratio = median(raw[True]) / (median(raw[False]) or 1)
    return (ratio <= GUIDE_SOAK_RATIO,
            f"{kilo(median(raw[True]))} per member hit against a plain ball's {kilo(median(raw[False]))}"
            f" ({ratio:.1f}x)")


def first_lust(trace: Trace) -> int | None:
    roster = roster_guids(trace)
    return next((rec["t"] for rec in trace.of("cast") if rec.get("sp") in LUSTS and rec.get("s") in roster), None)


def guide_heroism(trace: Trace):
    first = first_lust(trace)
    if first is None:
        shaman = any(class_name(member.get("c")) == "shaman" for member in trace.header.get("roster", []))
        return (False, "never cast") if shaman else (None, "no shaman in the raid")
    phase = phase_at(trace, first)[0]
    return phase in LUST_PHASES, f"first at {clock(first)} with {phase} empowered"


def guide_prison(trace: Trace):
    if trace.header.get("diff") not in HEROIC_DIFFICULTIES:
        return None, "normal, no Shadow Prison"
    roster = roster_guids(trace)
    peak = max((rec.get("st", 0) for rec in trace.of("aura") if rec.get("sp") == SHADOW_PRISON
                and rec.get("d") in roster), default=0)
    deaths = sum(last_spell(death) == SHADOW_PRISON for death in combat_deaths(trace))
    buttons = sum(value not in PRISON_REASONS for spans in holder_spans(trace, PRISON, icc.pull_end(trace)).values()
                  for value, _, _ in spans)
    return deaths == 0, f"deaths {deaths}, peak {peak} stacks, {PRISON} buttons {buttons}"


def guide_idle(trace: Trace):
    if not icc.phase_steps(trace):
        return None, "no bpc.phase written"
    casts = idle_casts(trace)
    return len(casts) <= GUIDE_IDLE_CASTS, f"{len(casts)} casts on an idle prince by non-owners"


def job_holds(trace: Trace) -> dict[int, list[bool]]:
    bits = {guid: bit for bit, entry in PRINCE_ENTRIES for guid in guids_of_entry(trace, entry)}
    standins = owned_intervals(trace, KELESETH_BIT)
    out: dict[int, list[bool]] = collections.defaultdict(list)
    for shot in frames(trace):
        for row in shot.get("u", []):
            if row[0] in bits and len(row) > 7 and row[7]:
                bit, victim = bits[row[0]], row[7]
                out[bit].append(trace.role(victim) == "tank" or
                                (bit == KELESETH_BIT and within(standins.get(victim, []), shot["t"])))
    return out


def guide_tank_jobs(trace: Trace):
    holds = job_holds(trace)
    if not holds:
        return None, "no prince sampled with a victim"

    shares, parts = [], []
    for bit, name in PRINCES:
        seen = holds.get(bit, [])
        if seen:
            shares.append(sum(seen) / len(seen))
            holder = "a tank or his stand-in" if bit == KELESETH_BIT else "a tank"
            parts.append(f"{name} on {holder} {shares[-1] * 100:.0f}%")
    return min(shares) >= GUIDE_HOLD_SHARE, ", ".join(parts)


def owner_mask(spans: dict, guid: int, when: int) -> int:
    return next((int(value) for value, start, stop in spans.get(guid, [])
                 if start <= when < stop and value.isdigit()), 0)


def guide_stair_top(trace: Trace):
    spans = holder_spans(trace, "bpc.tank", icc.pull_end(trace))
    shares, parts = [], []
    for name, bit, entry in (("valanar", VALANAR_BIT, VALANAR), ("taldaram", TALDARAM_BIT, TALDARAM)):
        held = near = 0
        for rows in track(trace, guids_of_entry(trace, entry), ("t", "x", "y", "target")).values():
            for when, x, y, victim in rows:
                mask = owner_mask(spans, victim, when) if when >= GUIDE_SPOT_SETTLE_MS else 0
                if mask & bit:
                    held += 1
                    spot = VALANAR_SPOT if mask & VALANAR_BIT else TALDARAM_SPOT
                    near += math.dist((x, y), spot[:2]) <= GUIDE_SPOT_YD
        if held:
            shares.append(near / held)
            parts.append(f"{name} {near * 100 / held:.0f}%")
    if not shares:
        return None, f"no Valanar or Taldaram on its owner after {clock(GUIDE_SPOT_SETTLE_MS)}"
    return (min(shares) >= GUIDE_HOLD_SHARE,
            ", ".join(parts) + f" of snapshots on their owner within {GUIDE_SPOT_YD:.0f} yd of its spot")


def live_vortices(trace: Trace) -> list[tuple[int, int, float, float]]:
    """`(first, last, x, y)` per Shock Vortex sampled; one stays where it landed until it despawns."""
    rows = track(trace, guids_of_entry(trace, SHOCK_VORTEX_NPC), ("t", "x", "y")).values()
    return [(samples[0][0], samples[-1][0], samples[0][1], samples[0][2]) for samples in rows if samples]


def place_shares(trace: Trace) -> collections.Counter:
    """Over the snapshots: `yards` the healers and ranged that own no prince walked themselves (a throw's 2.5 s
    left out), ms a ranged one was alive (`(phase, "ranged")`) and out of reach (`(phase, "out")`), ms the
    empowered prince's owner was alive (`(phase, "owner")`) and short of two healers (`(phase, "bare")`)."""
    end = icc.pull_end(trace)
    roster = roster_guids(trace)
    hunters = {member["g"] for member in trace.header.get("roster", []) if class_name(member.get("c")) == "hunter"}
    owners = {name: owned_intervals(trace, bit) for bit, name in PRINCES}
    princes = {name: guids_of_entry(trace, entry) for (_, name), (_, entry) in zip(PRINCES, PRINCE_ENTRIES)}
    steps = [(value, start, stop) for value, start, stop in icc.phase_steps(trace) if value in princes]
    throws: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("d") in roster and rec.get("sp") in PRISON_KNOCKS:
            throws[rec["d"]].append(rec["t"])
    out: collections.Counter = collections.Counter()
    before: dict[int, tuple[float, float]] = {}
    shots = [shot for shot in frames(trace) if 0 <= shot["t"] <= end]
    for shot, after in zip(shots, shots[1:]):
        when, step = shot["t"], after["t"] - shot["t"]
        units = {row[0]: row for row in shot.get("u", [])}
        living = {guid: units[guid][1:3] for guid in roster if guid in units and units[guid][5] > 0}
        owning = {guid for spans in owners.values() for guid, held in spans.items() if within(held, when)}
        backs = {guid for guid in living if guid not in owning and trace.role(guid) in ("heal", "ranged")}
        for guid in backs:
            thrown = bisect.bisect_right(throws[guid], when)
            moved = math.dist(living[guid], before[guid]) if guid in before else 0.0
            if PLACE_STEP_YD < moved < PLACE_JUMP_YD and not (thrown and when - throws[guid][thrown - 1] <= PRISON_KNOCK_MS):
                out["yards"] += moved
        before = living
        phase = next((value for value, start, stop in steps if start <= when < stop), None)
        spot = next((units[guid][1:3] for guid in princes.get(phase, ()) if guid in units), None)
        if spot is None or step > PLACE_GAP_MS:
            continue
        for guid in backs:
            if trace.role(guid) == "ranged":
                off = math.dist(living[guid], spot)
                far = off > PLACE_REACH[guid in hunters] or (guid in hunters and off < PLACE_NEAR_YD)
                out[phase, "ranged"] += step
                out[phase, "out"] += step * far
        healers = [living[guid] for guid in backs if trace.role(guid) == "heal"]
        for guid, held in owners[phase].items():
            if guid in living and within(held, when):
                covered = sum(math.dist(living[guid], healer) <= HEAL_REACH_YD for healer in healers)
                out[phase, "owner"] += step
                out[phase, "bare"] += step * (covered < min(2, len(healers)))
    return out


def phase_percents(shares: collections.Counter, part: str, whole: str) -> list[int | None]:
    return [round(100 * shares[name, part] / shares[name, whole]) if shares[name, whole] else None
            for _, name in PRINCES]


def slashed(values: list[int | None]) -> str:
    return "/".join("-" if value is None else str(value) for value in values) + "%"


def guide_reach(trace: Trace):
    shares = place_shares(trace)
    out, bare = phase_percents(shares, "out", "ranged"), phase_percents(shares, "bare", "owner")
    known = [value for value in out if value is not None]
    if not known:
        return None, "no ranged sampled with a prince empowered"
    return (max(known) <= GUIDE_OUT_PCT, f"V/K/T ranged out of reach of the empowered prince {slashed(out)}, his owner"
            f" short of two healers {slashed(bare)}")


def guide_opening(trace: Trace):
    roster = roster_guids(trace)
    deaths = sum(death["t"] <= GUIDE_OPENING_MS for death in combat_deaths(trace))
    first = next((shot for shot in frames(trace) if shot["t"] >= 0), None)
    spots = {row[0]: (row[1], row[2]) for row in (first or {}).get("u", []) if row[0] in roster}
    if not spots:
        return None, f"no snapshot of the raid; deaths in the first {GUIDE_OPENING_MS // 1000} s {deaths}"
    centre = (median([x for x, _ in spots.values()]), median([y for _, y in spots.values()]))
    spread = [guid for guid in spots if trace.role(guid) in ("heal", "ranged")]
    off = sum(math.dist(spots[guid], centre) > GUIDE_OPENING_OFF_YD for guid in spread)
    return deaths == 0, (f"{off} of {len(spread)} healers and ranged off the raid's stack at {clock(first['t'])};"
                         f" deaths in the first {GUIDE_OPENING_MS // 1000} s {deaths}")


def guide_keleseth_heals(trace: Trace):
    owners = owned_intervals(trace, KELESETH_BIT)
    health = track(trace, set(owners), ("t", "hp"))
    beams: dict[int, set] = collections.defaultdict(set)
    before: list[float] = []
    for rec in trace.records:
        if rec.get("e") == "aura" and rec.get("sp") == SHADOW_RESONANCE:
            if rec.get("r"):
                beams[rec["d"]].discard(rec.get("s"))
            else:
                beams[rec["d"]].add(rec.get("s"))
        elif (rec.get("e") == "dmg" and rec.get("sp") in EMPOWERED_LANCES and rec.get("d") in owners
              and within(owners[rec["d"]], rec["t"]) and len(beams[rec["d"]]) < GUIDE_LOW_STACKS):
            sampled = [pct for when, pct in health.get(rec["d"], []) if when <= rec["t"]]
            if sampled:
                before.append(sampled[-1])
    if not before:
        return None, f"no Empowered Shadow Lance on Keleseth's holder under {GUIDE_LOW_STACKS} stacks"
    topped = sum(pct >= GUIDE_KHEAL_PCT for pct in before)
    return (topped >= GUIDE_HOLD_SHARE * len(before),
            f"{share(topped, len(before))} lances under {GUIDE_LOW_STACKS} stacks found his holder at"
            f" {GUIDE_KHEAL_PCT:.0f}%+")


def guide_hymn(trace: Trace):
    roster = roster_guids(trace)
    landings = [when for when, victims in explosion_hits(trace) if len(victims & roster) >= GUIDE_HYMN_HIT]
    hymns = [rec["t"] for rec in trace.of("cast") if rec.get("sp") == DIVINE_HYMN and rec.get("s") in roster]
    if not landings and not hymns:
        return None, f"no landing hit {GUIDE_HYMN_HIT} or more, no Divine Hymn"

    def follows(hymn: int, landing: int) -> bool:
        return 0 <= hymn - landing <= GUIDE_HYMN_MS

    covered = sum(any(follows(hymn, landing) for hymn in hymns) for landing in landings)
    elsewhere = sum(not any(follows(hymn, landing) for landing in landings) for hymn in hymns)
    return ((covered > 0 or not landings) and elsewhere == 0,
            f"{share(covered, len(landings))} landings hitting {GUIDE_HYMN_HIT}+ followed by one within"
            f" {GUIDE_HYMN_MS // 1000} s; {elsewhere} elsewhere")


def guide_nitro(trace: Trace):
    roster = roster_guids(trace)
    uses = [(rec["t"], rec["d"]) for rec in trace.of("aura")
            if rec.get("sp") == NITRO_SPEED and not rec.get("r") and rec.get("d") in roster]
    if not uses:
        return None, "no Nitro Boosts used"
    reasons: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in notes(trace, NITRO):
        reasons[rec.get("g")].append((rec["t"], str(rec.get("txt", ""))))
    counts: collections.Counter = collections.Counter()
    for when, guid in uses:
        counts[next((text for noted, text in reasons[guid] if 0 <= when - noted <= NITRO_NOTE_MS), "other")] += 1
    return counts["other"] == 0, f"{len(uses)} uses: {counted(counts, ('thrown', 'bomb', 'other'))}"


GUIDE = (
    ("tank jobs", f"each >= {GUIDE_HOLD_SHARE:.0%}", guide_tank_jobs),
    ("stair-top tanks", f"each >= {GUIDE_HOLD_SHARE:.0%} from {clock(GUIDE_SPOT_SETTLE_MS)}", guide_stair_top),
    ("in reach", f"ranged each <= {GUIDE_OUT_PCT}%", guide_reach),
    ("opening", f"no death in the first {GUIDE_OPENING_MS // 1000} s", guide_opening),
    ("keleseth heals", f">= {GUIDE_HOLD_SHARE:.0%} of those lances", guide_keleseth_heals),
    ("hymn on landing", "one after a landing, none elsewhere", guide_hymn),
    ("nitro boosts", "every use on a throw or a bomb walk", guide_nitro),
    ("vortex spread", f"<= {GUIDE_KNOCKS_PER_CAST:.0f} per cast", guide_vortex_spread),
    ("vortex dodge", f"<= {GUIDE_HITS_PER_VORTEX:.0f} per vortex", guide_vortex_dodge),
    ("divine guardian", f">= {GUIDE_COVER_SHARE:.0%} of landings", guide_divine_guardian),
    ("kinetic bombs", "none went off", guide_bombs),
    ("prince holds", f"each >= {GUIDE_HOLD_SHARE:.0%} on its owner", guide_holds),
    ("nucleus stacks", f"median >= {GUIDE_OWNER_STACKS}", guide_nuclei),
    ("nucleus thefts", "none by a tank", guide_thefts),
    ("lance externals", f">= {GUIDE_COVER_SHARE:.0%} of those lances", guide_externals),
    ("sparks dispels", f"median <= {GUIDE_SPARKS_S:.0f} s", guide_sparks),
    ("inferno away", f">= {GUIDE_AWAY_SHARE:.0%} of movers", guide_inferno_away),
    ("aura mastery", "every phase with a stacked explosion", guide_aura_mastery),
    ("inferno soak", f"<= {GUIDE_SOAK_RATIO:.0f}x a plain ball", guide_inferno_soak),
    ("heroism", "cast, valanar or taldaram empowered", guide_heroism),
    ("shadow prison", "no death to it", guide_prison),
    ("idle princes", f"<= {GUIDE_IDLE_CASTS} a pull", guide_idle),
)


def show_guide(trace: Trace) -> None:
    if refuse(trace, "GUIDE"):
        return
    print("  per guide tactic: pass, FAIL or n/a, the measured value, the pass threshold\n")
    for name, threshold, measure in GUIDE:
        passed, value = measure(trace)
        verdict = "n/a" if passed is None else "pass" if passed else "FAIL"
        print(f"    {name:<16} {verdict:<4}  {value}  [{threshold}]")


class Change(NamedTuple):
    name: str
    marks: str
    read: Callable[[Trace], Any]
    say: Callable[[list], str]


def say_floor(rows: list) -> str:
    return (f"{share(sum(bool(fell) for fell in rows), len(rows))} pulls with a member or pet under the floor,"
            f" {sum(len(fell) for fell in rows)} fell")


def valanar_melee_kills(trace: Trace) -> int:
    first_phase = next((stop for value, _, stop in icc.phase_steps(trace) if value == "valanar"), 0)
    valanar = guids_of_entry(trace, VALANAR)
    return sum(death_mechanic(trace, death).startswith("melee from ") for death in combat_deaths(trace)
               if death["t"] <= first_phase and death.get("killer") in valanar
               and trace.role(death["g"]) in ("melee", "ranged"))


def read_lust(trace: Trace) -> dict:
    first = first_lust(trace)
    return {"t": first, "phase": phase_at(trace, first)[0] if first is not None else None,
            "killed": valanar_melee_kills(trace)}


def say_lust(rows: list) -> str:
    cast = [row for row in rows if row["t"] is not None]
    when = (f" at a median {clock(median([row['t'] for row in cast]))}"
            f" ({counted(collections.Counter(row['phase'] for row in cast))})") if cast else ""
    return (f"cast in {share(len(cast), len(rows))} pulls{when}; dealers killed by Valanar's melee in his first"
            f" phase {sum(row['killed'] for row in rows)}")


def overlap(spans: list[tuple[int, int]], start: int, stop: int) -> int:
    covered = 0
    for begin, end in sorted(spans):
        begin = max(begin, start)
        if begin < min(end, stop):
            covered += min(end, stop) - begin
            start = min(end, stop)
    return covered


def read_holder_buffs(trace: Trace) -> collections.Counter:
    phases = [(start, stop) for value, start, stop in icc.phase_steps(trace) if value == "keleseth"]
    owners = owned_intervals(trace, KELESETH_BIT)
    row: collections.Counter = collections.Counter(phased=bool(phases))
    for spell in (BEACON, SACRED_SHIELD):
        worn = aura_spans(trace, frozenset({spell}))
        for guid, spans in owners.items():
            for start, stop in phases:
                for begin, end in spans:
                    row[spell] += overlap(worn.get(guid, []), max(start, begin), min(stop, end))
    row["held"] = sum(overlap(spans, start, stop) for spans in owners.values() for start, stop in phases)
    first = min(owners, key=lambda guid: owners[guid][0][0], default=None)
    for death in combat_deaths(trace):
        if not within(phases, death["t"]):
            continue
        if any(start <= death["t"] <= stop + FLICK_LANCE_TAIL_MS for start, stop in owners.get(death["g"], [])):
            row["first"] += death["g"] == first
        else:
            row["tanks"] += trace.role(death["g"]) == "tank"
    return row


def say_holder_buffs(rows: list) -> str:
    total = sum(rows, collections.Counter())
    if not total["held"]:
        return "nobody owned Keleseth while he was empowered"
    return (f"Beacon {percent(total[BEACON], total['held'])}, Sacred Shield {percent(total[SACRED_SHIELD], total['held'])}"
            f" of his phases on his owner; first owner dead in one in {share(total['first'], len(rows))} pulls,"
            f" other tanks {total['tanks']}")


def read_threat(trace: Trace) -> dict:
    end = icc.pull_end(trace)
    owners = owned_intervals(trace, KELESETH_BIT)
    row: dict = {"kill": any(rec.get("out") == "kill" for rec in trace.of("end")), "turned": bool(flick_rows(trace)[0]), "held": 0, "frost": 0,
                 "braked": 0, "dealing": 0}
    for guid, spans in holder_spans(trace, PRESENCE, end).items():
        for value, start, stop in spans:
            row["held"] += stop - start if value in ("frost", "due") else 0
            row["frost"] += stop - start if value == "frost" else 0
    row["misdirected"] = any(
        rec.get("sp") in REDIRECT_CASTS and rec["t"] <= OPENER_REDIRECT_MS and
        trace.role(rec.get("tgt")) != "tank" and within(owners.get(rec.get("tgt"), []), rec["t"])
        for rec in trace.of("cast"))
    died = {death["g"]: death["t"] for death in reversed(combat_deaths(trace))}
    brakes = {guid: [(start, stop) for value, start, stop in spans if value == "1"]
              for guid, spans in holder_spans(trace, "bpc.brake", end).items()}
    late = [(start + BRAKE_LATE_MS, stop) for value, start, stop in icc.phase_steps(trace)
            if value == "keleseth" and stop > start + BRAKE_LATE_MS]
    for guid in roster_guids(trace):
        if trace.role(guid) not in ("melee", "ranged"):
            continue
        for start, stop in late:
            stop = min(stop, died.get(guid, stop))
            if start < stop:
                row["dealing"] += stop - start - overlap(owners.get(guid, []), start, stop)
                row["braked"] += overlap(brakes.get(guid, []), start, stop)
    return row


def say_threat(rows: list) -> str:
    kills = [row for row in rows if row["kill"]]
    total = {key: sum(row[key] for row in rows) for key in ("held", "frost", "braked", "dealing")}
    return (f"he turned off his holder in {share(sum(row['turned'] for row in kills), len(kills))} kills;"
            f" {percent(total['braked'], total['dealing'])} of the dealers braked from 0:40; Frost Presence"
            f" {percent(total['frost'], total['held'])} of a death knight's hold; opener Misdirection on him"
            f" {share(sum(row['misdirected'] for row in rows), len(rows))} pulls")


def read_shots(trace: Trace) -> dict:
    bombs, roster = guids_of_entry(trace, KINETIC_BOMB), roster_guids(trace)
    costs = [max(rec.get("ct") or 0, GLOBAL_COOLDOWN_MS) for rec in trace.of("cast")
             if rec.get("s") in roster and rec.get("tgt") in bombs and not rec.get("tr") and rec.get("sp") != AUTO_SHOT]
    return {"landed": len(explosion_hits(trace)), "shots": len(costs), "cost": sum(costs),
            "peaks": [row["peak"] for row in climb_rows(trace)]}


def say_shots(rows: list) -> str:
    peaks = [peak for row in rows for peak in row["peaks"]]
    return (f"{sum(row['landed'] for row in rows) / len(rows):.1f} bombs landing a pull;"
            f" {sum(row['shots'] for row in rows) / len(rows):.0f} shots cost"
            f" {sum(row['cost'] for row in rows) / len(rows) / 1000:.0f} s of cast time;"
            f" {share(sum(peak > BOMB_HIGH_YD for peak in peaks), len(peaks))} bombs over {BOMB_HIGH_YD:.0f} yd up,"
            f" highest {max(peaks, default=0):.1f}")


def read_places(trace: Trace) -> tuple[collections.Counter, int | None]:
    rows = scatter_rows(trace)
    second = next((sum(row["shared"].values()) for row in rows if row["second"]), None)
    roster = roster_guids(trace)
    counts = place_shares(trace) + collections.Counter({
        "casts": len(rows), "shared": sum(row["shared"]["heal"] + row["shared"]["ranged"] for row in rows),
        "flames": sum(rec.get("sp") in FLAMES and rec.get("d") in roster for rec in trace.of("dmg")),
        "balls": len(inferno_explosions(trace)), "stacked": len(stacked_explosions(trace))})
    return counts, second


def say_places(rows: list) -> str:
    total = sum((counts for counts, _ in rows), collections.Counter())
    seconds = [second for _, second in rows if second is not None]
    return (f"{total['yards'] / len(rows):.0f} own yd a pull; V/K/T ranged out of reach"
            f" {slashed(phase_percents(total, 'out', 'ranged'))}, owner short of two healers"
            f" {slashed(phase_percents(total, 'bare', 'owner'))}; shared vortex hits a cast"
            f" {total['shared'] / max(total['casts'], 1):.1f}, first of the second Valanar phase"
            f" {f'{median(seconds):.0f}' if seconds else '-'}; Flames hits {total['flames'] / len(rows):.0f}; Inferno"
            f" balls with stacks {share(total['stacked'], total['balls'])}")


CHANGES = (
    Change("nucleus floor", "was 6 of 30 pulls, 3 holders dead; aim none; back out at any",
           lambda trace: off_floor(trace, under=True), say_floor),
    Change("bloodlust", "was 30 of 30 pulls, 15 at 25N at 2:30; aim every pull, 5 to 10 s in; back out on one such dealer",
           read_lust, say_lust),
    Change("keleseth threat", "was 4 of 30 kills, 28%, 100%, 27; aim 4 of 30, 15%; back out over 9 of 30 kills",
           read_threat, say_threat),
    Change("bomb shots", "was 2.1, 65, 101 s, 16 of 275, 34.4; aim 1.5, 100 s, 2 of 275, 25; back out over 3.0"
           " landings or 16 of 275 over 25 yd",
           read_shots, say_shots),
    Change("own places", "was 1,446, 11/10/13, 7/6/6, 1.2, 6, 24, 5 of 75; aim 1,500, 10/9/10; back out over 2,500,"
           " 12% in one, 10% in one, 2.5, 12, -, 1 in 10",
           read_places, say_places),
    Change("holder buffs", "was neither, 5 of 30 pulls, 2; aim 90%, 60%, 2 pulls; back out over 5 pulls or over 5 tanks",
           read_holder_buffs, say_holder_buffs),
)


def print_changes(rows: list[list]) -> None:
    for index, change in enumerate(CHANGES):
        print(f"    {change.name:<16} {change.say([row[index] for row in rows])}  [{change.marks}]")


def show_changes(trace: Trace) -> None:
    if refuse(trace, "CHANGES"):
        return
    print("  per change under test: this pull, then what it was over 30 pulls at 25H, its aim, its back-out\n")
    print_changes([[change.read(trace) for change in CHANGES]])


def window_row(path: pathlib.Path) -> tuple[list, list[tuple[str, bool | None]]]:
    trace = Trace(path)
    return [change.read(trace) for change in CHANGES], [(name, measure(trace)[0]) for name, _, measure in GUIDE]


def show_window(arguments: list[str]) -> int:
    parser = argparse.ArgumentParser(description="--changes and the --guide fails over a window report's pulls")
    parser.add_argument("--window", action="store_true", required=True)
    parser.add_argument("--traces", type=pathlib.Path, default=LOG_ROOT)
    parser.add_argument("--jobs", type=int, default=WINDOW_JOBS, help="traces read at once")
    parser.add_argument("reports", type=pathlib.Path, nargs="+")
    args = parser.parse_args(arguments)
    for report in args.reports:
        comps = {found[2]: found[1] for found in REPORT_PULL.finditer(report.read_text(encoding="utf-8"))}
        names = sorted(name for name in comps if (args.traces / name).is_file())
        with ProcessPoolExecutor(args.jobs) as pool:
            pulls = dict(zip(names, pool.map(window_row, [args.traces / name for name in names])))
        print(f"{report.stem}: {len(pulls)} of {len(comps)} pulls read")
        for comp in ("all", *sorted(set(comps.values()))):
            rows = [changes for name, (changes, _) in pulls.items() if comp in ("all", comps[name])]
            if rows:
                print(f"  {comp}: {len(rows)} pull(s)")
                print_changes(rows)
        verdicts = [verdict for _, guide in pulls.values() for verdict in guide]
        fails = collections.Counter(name for name, passed in verdicts if passed is False)
        graded = collections.Counter(name for name, passed in verdicts if passed is not None)
        print("  --guide fails  " + (", ".join(f"{name} {n}/{graded[name]}" for name, n in fails.most_common()) or "none"))
    return 0


SECTIONS = (
    ("phases", "bpc.phase, the empowered prince", show_phases),
    ("targets", "per bot: the resolver branches it was handed", show_targets),
    ("tanks", "per tank: the princes it owned; each prince's time on its owner", show_tanks),
    ("swings", "Valanar's and Taldaram's melee landing together on one member, against its health pool",
     show_swings),
    ("spread", "per bot: walks to a new own place by reason, vortex dodges and detours", show_spread),
    ("scatter", "per Empowered Shock Vortex landing: bots spreading, own and shared hits by role", show_scatter),
    ("vhits", "per Shock Vortex hit on a member: by role, how it got within the vortex's reach", show_vortex_hits),
    ("bombs", "per duty bot: Kinetic Bombs juggled and shots", show_bombs),
    ("balls", "per bot: ball victim steps and Inferno Flame soaks", show_balls),
    ("infernos", "per Ball of Inferno Flame: its first victim's approach, bots stopped, soakers hit, stacks left,"
     " deaths", show_infernos),
    ("nucleus", "per owner: Dark Nucleus collection", show_nucleus),
    ("lances", "per Keleseth phase: empowered lances on his owner, its Shadow Resonance stacks", show_lances),
    ("beams", "per Keleseth phase: beams his owners lost by cause; nuclei spawned in it and taken", show_beams),
    ("thefts", "per thief: Dark Nuclei taken off Keleseth's owner, and nucleus lives", show_thefts),
    ("climb", "Kinetic Bomb peaks, casts above the shot window, units off the floor, teleports", show_climb),
    ("landings", "per Kinetic Bomb that went off: its duty bot's reach, members hit, tanks thrown", show_landings),
    ("hymns", "per Kinetic Bomb landing hitting 3+: the priest dealt Divine Hymn, the hymn after it", show_hymns),
    ("refused", "ball and soak walks the movement gate refused while another walk ran, by turn", show_refused),
    ("offspot", "Valanar's tank off his spot: the nearest healer, time out of every healer's reach", show_offspot),
    ("flicks", "Keleseth's victim leaving his living owner in his phase, and the owner's melee share", show_flicks),
    ("opening", "the first 15 s: each prince's victim, its owners' taunts and walk holds, deaths", show_opening),
    ("standins", "per non-tank holding Keleseth: class, hold, empowered lances and stacks, walk-ins, death",
     show_standins),
    ("prison", "per member on heroic: Shadow Prison damage by what moved it, peak stacks, rest", show_prison),
    ("brake", "per bot: threat brake holds on the empowered prince", show_brake),
    ("dispels", "per dispeller: Glittering Sparks carriers it was dealt; Mass Dispels dealt and cast", show_dispels),
    ("idle", "casts on a prince without the Invocation by members that don't own him, by spell and role",
     show_idle),
    ("defensives", "tank buttons and calls to a human tank", show_defensives),
    ("cheats", "this encounter's cheat uses", show_cheats),
    ("guide", "one line per guide tactic, its measured value against a stated threshold", show_guide),
    ("changes", "one line per change under test: its value, what it was, its aim, its back-out", show_changes),
)
SUMMARY = ("swings", "lances", "climb", "landings")


def main() -> int:
    if "--window" in sys.argv:
        return show_window(sys.argv[1:])
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
