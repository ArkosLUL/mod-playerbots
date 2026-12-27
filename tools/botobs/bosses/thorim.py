#!/usr/bin/env python3
"""Read a Thorim pull from a RaidObs trace: deaths, and the phase 2 measures the tank spots are judged on.

    thorim.py <file>           every section
    thorim.py <file> --deaths  deaths by mechanic, phase 1 and phase 2 apart, phase 2's before the first tank death,
                               and the healers dead before it, phase 1 included
    thorim.py <file> --phase2  Chain Lightning, tank deaths, Unbalancing Strikes on tanks from +85 s (the struck's
                               health at the hit, kills, healer casts aimed at him in the 3 s before), strike swaps
                               and pickups by a taker under 50% and the takers dead within 3 s, swaps held for the
                               taker's health (`thorim.swaphold`), the late holds' totals (`--lateholds`), healer mana and the tanks' intake against healing
                               up to the first tank death, healer casts with the holder under 50% (on him,
                               dispels, wand, on others, on enemies), his cannot-reach flag (how long it named someone
                               he was not on, step moves and those by his victim) and stretches held without
                               losing health, how long he ran loose before a tank first held him, the
                               opening trade and how far it dragged him, Heroism against the gauntlet's ranged
                               damage dealers coming down, Thorim's
                               spot and facing, tank trades, the waiting tank, chain bridges, melee
                               ring and camp spacing, hazards on each tank
    thorim.py <file> --blizzard  each Sif Blizzard against the melee ring: slot points it covered, who
                                 stood in it and how long, ticks taken, step-outs (how many landed on
                                 the bunny's path ahead or under a zone soon after, how many walked
                                 across its path ahead and how far short of the crossing the bunny
                                 was), stepped time in another slot's Chain Lightning jump, and the
                                 walk back
    thorim.py <file> --chains    each Chain Lightning hop by hop: which groups (tank, camp, a ring slot, a
                                 slot stepped out of Blizzard or walking back from it) it crossed between
                                 and how far, who died after which crossing
    thorim.py <file> --shelters  each Lightning Charge against the camp: who walked to its slot's spot or a
                                 cone step, how far, who got there, who the cone hit (walking or not) and
                                 which of Sif's slows were on them, the rows that lay in the live cone, and
                                 the cone exits (a step past the bot's reach, taken when nothing was in it)
    thorim.py <file> --slowdispel each lit orb against the camp: who stood in the cone during the warning under
                                 Sif's Volley or Frostbolt (not rooted), the healer dispels on them
                                 (`thorim.slowdispel`), whether each took the slow off, and who the cone hit and
                                 killed, dispelled or not; then totals, and before the first tank death
    thorim.py <file> --ringcone  each Lightning Charge against the melee ring: who it hit and what they were
                                 doing (unable to move, walking, held out of it, standing, past melee reach),
                                 how many ring walks were held for crossing the lit cone, and the Blizzard
                                 steps ordered across it
    thorim.py <file> --colossus  each Runic Colossus Smash against the gauntlet healers: how far off his facing
                                 and his target each stood, the move that put it there, who it hit or killed
    thorim.py <file> --runicsmash each corridor Runic Smash landing on players: the lane, each player hit, how
                                 long before it their `thorim runic smash action` dodge was first ordered, and what
                                 held them in the lane: no dodge order, a charge or leap after it, a cast pinning
                                 their feet, stunned or rooted (`blocked`), the re-target refused by their own walk
                                 (`wait`), the repeat refused while standing (`dup`), still walking; then totals by
                                 the first hold
    thorim.py <file> --chainwait each orb 0, 1 or 2 against the camp: shelter walks held until Chain Lightning
                                 landed, released by the landing or the cap, the chain's camp hops, what the
                                 chain and the cone did to the waiters, and the waits guarding a cone step's walk
                                 (`thorim.campchainwait`); then totals, and per orb
    thorim.py <file> --ringwait  each lit orb against the melee ring: walks and steps held until Chain Lightning
                                 landed, released by the landing or the cap, how long, and what the chain and the
                                 cone did to the waiters
    thorim.py <file> --chaintiming each lit orb's Chain Lightning: cast start and landing after the lit stamp,
                                 starts by 1 s, by 1.5 s and later, chain deaths before the first tank death and
                                 those in casts started past 1 s, and each cast's overrun of whole 15 s cycles
                                 since the cast before
    thorim.py <file> --reaction  each lit orb against the camp: how long each bot sheltering took from the lit stamp
                                 to its first shelter call (a bot mid-cast calls only when the cast ends), the casts
                                 broken for the orb (`thorim.castbreak`), the walks to a new point its own combat
                                 booking refused, and the cone's hits and deaths on bots past 0.8 s and the rest
    thorim.py <file> --frostnova each Sif landing on the floor: her Frost Nova cast and root after it, the camp
                                 within 16 yd of her at the landing, who stepped (`thorim.novastep`) and of them
                                 who moved under 0.5 yd in the 2.5 s after the step note (or to the root) and who
                                 of those it rooted, who stood
                                 past 15 yd when the root landed, who it rooted (and of them who a Blizzard
                                 step sent inside 16 yd of her before it), casts broken for it
                                 (`thorim.novabreak`), the cone's hits and deaths on rooted camp bots, and the
                                 walks back from a step: held for Chain Lightning (`wait`), and the chain's hits on
                                 those still walking and the deaths from that hop on
    thorim.py <file> --spree     each Killing Spree from a ring bot in phase 2: how long after the lit orb it
                                 started, whether a Chain Lightning hit the rogue while it blinked or walked back,
                                 crossed groups through it and killed past it, and whether the cone hit it
    thorim.py <file> --stalled   each phase 2 walk left standing over 2 yd short of where its mover keeps sending
                                 the bot, the booking refusing the repeat (`dup`) or a repeat that moved nothing,
                                 how long and after what; cone hits and deaths while stalled, chains through a
                                 stalled bot, and charges from a tank while the other tank held him
    thorim.py <file> --drift     from +15 s to the first tank death, ring melee not stepped out of Blizzard: the
                                 share of their time past 20 and 30 deg off their slot's solved bearing (by the
                                 mover that last walked them) and past 9 yd from him; from phase 2's start, reach
                                 melee walks and how many ended past 20 deg off the slot
    thorim.py <file> --swings    from +15 s to the first tank death, Thorim's landed swings on the tanks: rate,
                                 size, Lightning Charge stacks, the gaps on one tank a parry cut under 0.8 of
                                 his 1.5 s swing hasted 15% a stack, the one-swing gaps run at a slowed pace,
                                 those gaps by the melee within 9.6 yd in his front half (0, 1-2, 3+) and
                                 whether the waiting tank stood there; over the pull, the waiting tank's hold
                                 (`thorim.tankhold`): its time, melee starts, swings stopped, taunts, and the
                                 other casts and the procs on him
    thorim.py <file> --strikes   each Unbalancing Strike in phase 2: the struck's health at the hit, the damage and
                                 absorb, whether it killed, the healer casts in the 3 s before and those aimed at
                                 him, the healing landed on him then, and the healers holding him first
                                 (`thorim.strikeheal`); then totals on tanks before and from +85 s
    thorim.py <file> --holderheals from +15 s to the first tank death, each healer cast while Thorim hits a tank,
                                 by that holder's health (under 50%, 50-95%, 95% and up): on him, dispels (Cleanse,
                                 Dispel Magic), wand, on others and their health, on enemies, untargeted, per healer;
                                 then the
                                 `thorim healer dispel hold` veto rows in phase 2
    thorim.py <file> --takes     each bot tank taunt in phase 2 (Righteous Defense included): the strike swap, the
                                 pickup or a class taunt behind it, the taker's health, how long after its own death,
                                 the holder and how long ago his Unbalancing Strike landed, how long the taker lived;
                                 then swaps, pickups and class taunts under 50% and those takers dead within 3 s, the
                                 takes within 10 s of the taker's death, and the swaps held for its health
                                 (`thorim.swaphold`)
    thorim.py <file> --lateholds each tank-to-tank take from 6 Lightning Charge stacks, and each strike a holder then
                                 outlived unstruck (1 s past its due time): the holder's health and the stacks, its
                                 Survival Instincts, Shield Wall, Last Stand, Divine Protection, Icebound Fortitude or
                                 Vampiric Blood in the first 5 s (a paladin keeps its own to 10 stacks), else a bear's
                                 Barkskin and Frenzied Regeneration there, the Pain
                                 Suppression, Guardian Spirit, Hand of Sacrifice or Lay on Hands put on it in that
                                 hold (a Hand from a healer only, the others' are `--hands`) and its health then (else
                                 the healer `thorim.external` elected for it), its
                                 lowest health and whether it died holding; the holders dead in an earlier hold and
                                 what had been spent by then; then the totals, the openings `thorim.holdcd` found
                                 nothing ready for, the holds a missed strike began (`thorim.holdextended`), and those
                                 cooldowns (Frenzied Regeneration and Divine Shield too) and the healers' externals spent
                                 in phase 2 outside the late holds, with two tanks up and with fewer; a paladin due to
                                 open within 30 s of its own Avenging Wrath, which locks Divine Protection, says so
    thorim.py <file> --holds     each tank hold in phase 2 (a strike outlived unstruck starts a new one, as in
                                 `--lateholds`): the stacks, its length, Thorim's landed swings, the holder's intake,
                                 absorbs and healing a second, its lowest health and when it first fell under 40%, its
                                 own cooldown and the external, and whether it died holding
    thorim.py <file> --hands     each late hold of a tank but a paladin with no cooldown of its own in the opening: the
                                 Hand of Sacrifice a paladin that does not heal put on it (its role and health, the
                                 Divine Shield before it) or the paladin `thorim.hand` elected, and whether the holder
                                 died; then, for the holds begun before the first tank death, holders dead with and
                                 without one, how long it took, casters dead within 13 s, Divine Shields by a damage
                                 dealer with no Hand within 6 s, the other Hands of Sacrifice those paladins cast from
                                 the 6th stack, the first paladins kept off Avenging Wrath (`thorim.handreserve`,
                                 `thorim.handreserve2`), the Avenging Wraths damage dealers cast from the 5th stack and
                                 the vetoes holding them; a second Hand in one hold is listed after the first and
                                 counted with the holders that died
    thorim.py <file> --innervates each Innervate in phase 2: the caster, its target, both their mana then, and the
                                 mana the target had 13 s later; then the totals on a healer, by a damage dealer and
                                 on itself, and the self casts `thorim innervate hold` vetoed
    thorim.py <file> --flips     from +15 s to the first tank death, each change of his victim from one tank to the other
                                 with no taunt of the taker from 1.5 s before to 0.3 s after it: whether the one left was
                                 under Divine Shield (642, he leaves an immune victim) or lost him on threat, how long
                                 before the taker had been struck, how long it held him; then the totals and the tanks'
                                 Divine Shields, those cast while holding him
    thorim.py <file> --gauntlet  the lever, the Runic Colossus and Ancient Rune Giant engaged and dead, phase 2, and
                                 Touch of Dominion to phase 2 against its 150 s; the Colossus engaged after the last
                                 corridor pack died, with the bot lead's walks and `thorim runic smash action` dodges
                                 in between; each Opening cast on the lever (who,
                                 how long after the last start-pack mob alive) and the gauntlet damage dealers within
                                 12 yd of the gate when it opened, those arriving later and those never
    thorim.py <file> --corridor  each corridor trash pack (Iron Ring Guards and the Dark Rune Acolyte above and below
                                 y -320): engaged, how long it took, the gauntlet squad's damage a second, its damage
                                 dealers' share of snapshots on the move; then over the pack fights the
                                 `thorim runic smash action` walks by role, crossings against short re-dodges (under
                                 8 yd, a bot stepping back out after its own combat walk took it in) and the move
                                 before each re-dodge, the share of rows in the middle band both smashes reach (both
                                 clearance lines at reach 1.5) of the guards a tank holds and, apart, of the Acolyte,
                                 a caster no tank drags out of it, over its own pack's fight, and the
                                 `thorim runic smash behind hold` and `reach hold` vetoes; each pack's line also
                                 counts the bot-seconds its melee stood still targeting its Acolyte from past 6.5 yd
    thorim.py <file> --pace      the gauntlet's clock between its fights: gate to the first corridor pack, that pack
                                 dead to the second, the second dead to the Runic Colossus, the time two packs were
                                 up at once and the y its tank fought each at; the Rune Giant's death to the first bot
                                 at the balcony trigger and to a gauntlet tank at the jump, how long that first bot
                                 waited, why the wait ended (`thorim.balconyrelease`), phase 2 to the tank in the
                                 arena, Touch of Dominion to phase 2; the boots, Sprints and Dashes on the run, who a
                                 Paralytic Field caught and where, and the deaths before phase 2
    thorim.py <file> --highvictim each phase 2 stretch of 1 s or more Thorim spent on a victim above the floor line
                                 (the balcony): who, how long, how far off the tank spot he went after them, and
                                 when `thorim.openingreleased` let them go
    thorim.py <file> --cc        class crowd control casts (Polymorph, traps, Fear, ...) by phase, caster, spell and
                                 target, and the `thorim phase 2 cc hold` veto rows
    thorim.py <file> --startpack the lever and the last start-pack mob alive; before the lever, each pack mob up on the
                                 arena's rim for 1 s or more (how long, how high, where) and each stretch of 6 s or
                                 more without one losing health, with those alive in it; over the pull, each living
                                 bot up there (and its last accepted move); then the `thorim.packseek` latches, the
                                 `thorim pack seek action` and `thorim rim drop action` moves and the
                                 `thorim rim flee hold` vetoes
    thorim.py <file> --giantsight from the Rune Giant's engage to his death, each gauntlet damage dealer alive without
                                 a target for 3 s or more: how long, how far from him, at what compass bearing and
                                 height off him, after which accepted move; then the bot-seconds by role, the
                                 `thorim giant sight step action` moves and the `thorim giant sight hold` vetoes
    thorim.py <file> --ramp      from the Runic Colossus's death, each Iron Honor Guard and Dark Rune Acolyte below
                                 y -400 (those first seen within 10 yd of the Rune Giant or his spawn marked
                                 summoned): engaged when and on whom, its distance from the Giant and health when he
                                 took a target (within 50 yd his Runic Fortification doubles its health), when it
                                 died; then the Giant engaged, the ramp adds and the Giant dead, the adds fortified and
                                 the health that added, and the guards he summoned; last, the Giant's engage after the
                                 last Iron Honor Guard's, which the core gives 20 s before his next summon
    thorim.py <file> --doors     the Runic Colossus and the Rune Giant against the doors their deaths open: how far
                                 off each died, how long he lived (the Giant from the last ramp add's death too),
                                 how long each damage dealer had no target meanwhile, the share of his tank's steps
                                 taken facing him, the melee's time near the Giant and the ranged's on their feet
                                 with a target, the cooldowns spent on both
                                 (`thorim.burst`), when that tank stood at the Giant's doors, its walk after each,
                                 the corridor Runic Smash, Colossus Smash, his Charge and the Stomp on ranged and
                                 healers, and the squad's deaths before phase 2, each beside its value before the
                                 giants were walked back and its aim; when `thorim.giantclimb` went up
    thorim.py --doors --window <report.md>... the same over every pull the window reports list (their medians), and
                                 the clock by composition
    thorim.py <file> --ahead     phase 2's heals timed before his swings (`thorim.ahead`, `thorim.spike`): how many, how
                                 they ended, who cast them, the instants on a tank his next swing would kill; the share
                                 of his melee and Unbalancing Strikes on a tank that landed with a cast heal for it under
                                 way; each tank who went from 60% or more to dead within 4 s with 70% of the raid up; the
                                 living healers' mana at +120 and +160 s and the raid's deaths, both up to the first tank
                                 death; then how well those heals were spent (`quality_lines`, `raidobs/healing.py`)
    thorim.py --ahead --window <report.md>... the same over every pull the window reports list, each figure beside its
                                 value before those heals and its aim, and the kills by composition; a window that ran
                                 with `Playerbots.RaidPredictiveHealing` on and off gets each half apart
    thorim.py <file> --opening   phase 2's first minute: when Thorim stood within 10 yd of the tank spot for good, his
                                 swings on anybody but a tank, Heroism, Misdirection and Tricks of the Trade by
                                 target, the tanks' `tank face` walks
    thorim.py <file> --camp      the camp after its opening wait, to the kill or the sixth death: the seconds each bot
                                 walked, its deaths to Chain Lightning and Lightning Charge, the share of the time
                                 fewer than two living healers stood within 40 yd of a bot, the hard kills, and how
                                 often a slot's spot moved (`thorim.campspot`)
    thorim.py <file> --campcone  Lightning Charge on the camp after +40 s: hits, deaths, the hits after a class walk or
                                 as a Frost Nova step ended, the camp bots `thorim.conestay` kept in place
    thorim.py <file> --novaroots the camp bots Sif's Frost Nova rooted in phase 2: those who had stood clear of it
                                 after she landed and walked back in before the root, by their last mover, the cone's
                                 hits and deaths on them, and the walks held for it (`thorim.novahold`)
    thorim.py <file> --rebirths  each druid's Rebirth casts from the pull's start, its failed tries and the pulls with
                                 tries and no cast, the casts out of a form (`raid.rebirthform`), and how long
                                 damage dealers lay dead from phase 2 to +180 s or the first tank death
    thorim.py --opening|--camp|--campcone|--novaroots|--rebirths --window <report.md>... the same over every pull the window
                                 reports list
    thorim.py <file> --evade     before phase 2, each mob back at full health on a victim for 2 s or more after
                                 taking damage, its cannot-reach evade: from its last loss to the end, when it was
                                 full, whom it was on (a pet or the role) and how far off, the living bots within
                                 40 yd without a target (p50), the `thorim.petunreach` recalls naming it; then the
                                 totals, those on pets, and every such recall
    thorim.py <file> --pettaunts Spirit Wolf Twin Howl casts before and after phase 2 and the guardian taunt
                                 autocasts the bots turned on or off (`raid.guardiantaunt`); each phase 2 stretch
                                 Thorim's victim was a pet or guardian: how long after its own Twin Howl (its 6 s
                                 taunt), how long until a tank held him again, and the players he hit in between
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

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from raidobs.areas import Area, cone  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.corpus import low_priority, readers  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.geometry import NEAREST, anchor, at, dist2, frames, radius, track  # noqa: E402
from raidobs.healing import (  # noqa: E402
    UnderWay, ahead_line, burst_deaths, by_switch, prediction_row, quality_lines, quality_row, spike_line)
from raidobs.paths import LOG_ROOT  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, is_player, notes  # noqa: E402

ENCOUNTER = "thorim"

NPC_THORIM = 32865
NPC_SIF = 33196
CHAIN_LIGHTNING = (62131, 64390)
LIGHTNING_CHARGE = 62466
UNBALANCING_STRIKE = 62130
BLIZZARD = (62576, 62602)
FROST_NOVA = (62597, 62605)
SPELL_NAMES = {62131: "Chain Lightning", 64390: "Chain Lightning", 62466: "Lightning Charge",
               62130: "Unbalancing Strike", 62576: "Blizzard", 62602: "Blizzard", 62597: "Frost Nova",
               62605: "Frost Nova", 62580: "Frostbolt Volley", 62604: "Frostbolt Volley",
               62583: "Frostbolt", 62601: "Frostbolt"}

FLOOR_Z = 429.6
TANK_SPOT = anchor("ULDUAR_THORIM_PHASE2_TANK_SPOT")
CHAIN_JUMP = 8.0
MELEE_EDGE = 9.0
RING_REACH = 12.0
SETTLED_MS = 15000
UPTIME_END_MS = 100000
CAST_GAP_MS = 400
TRADE_LOOK_MS = 3000
SWAP_WAIT_MS = 15000
OPENING_MS = 30000
DRAG_LOOK_MS = 8000
FACING_OFF_DEG = 20.0
STACKED_YD = 2.0
STALL_MS = 3000
STALL_GAP_MS = 1000
STALL_HP = 0.03
RING_MOVER = "thorim phase 2 positioning action"
UNREACH_MOVER = "thorim unreachable step action"
BLIZZARD_MOVER = "thorim sif blizzard action"
RINGSPOT = re.compile(r"slot (\d+)")
RINGSPOT_SOLVED = re.compile(r"slot (\d+) bearing (-?\d+) solved (-?\d+)")
NPC_SIF_BLIZZARD = 32879
BLIZZARD_REACH = 9.8
BLIZZARD_ZONE_MS = 10000
SIF_BLIZZARD_PATH = ((2108.7, -280.04), (2104.6, -268.5), (2104.3, -256.3), (2109.3, -246.4), (2117.9, -238.6),
                     (2128.8, -232.1), (2151.9, -237.5), (2164.9, -256.3), (2161.5, -280.0))
STEP_OVERRUN_MS = 8000
BUNNY_FRESH_MS = 1000
RING_RADIUS = radius("ULDUAR_THORIM_MELEE_RING_RADIUS")
RING_BLIZZARD_CLEARANCE = radius("ULDUAR_THORIM_RING_BLIZZARD_CLEARANCE")
PLAYER_REACHES = 3.0
RING_CHAIN_CLEARANCE = (radius("ULDUAR_THORIM_CHAIN_LIGHTNING_JUMP") + radius("ULDUAR_THORIM_RING_CHAIN_MARGIN")
                        + PLAYER_REACHES)
LUST = (2825, 32182)
LUST_MS = 40000
CHAIN_DEATH_MS = 1500
CHAIN_POSITION_MS = 1000
CHAIN_STEP_BACK_MS = 3000
SLOWS = {62580: "Volley", 62604: "Volley", 62583: "Frostbolt", 62601: "Frostbolt", 62576: "Blizzard",
         62602: "Blizzard", 62597: "Frost Nova", 62605: "Frost Nova"}
CONE_LEAD_MS = (3000, 7000)
SHELTER_LEAD_MS = 200
SHELTER_ARRIVED = 2.0
SLOW_LOOK_MS = 4000
SIF_SLOWS = {spell: name for spell, name in SLOWS.items() if name in ("Volley", "Frostbolt")}
SLOW_DISPEL = "thorim.slowdispel"
DISPEL_TOOK_MS = 500
RING_CONE_HOLD = "thorim.ringconehold"
RING_HIT_KINDS = ("blocked", "walking", "held", "standing")
START_PACK = (32882, 32883, 32885, 32886, 32907, 32908)
ARENA_CENTRE = anchor("ULDUAR_THORIM_NEAR_ARENA_CENTER")
RIM_RADIUS = radius("ULDUAR_THORIM_ARENA_RIM_MIN_RADIUS")
RIM_BOX = (2085.0, 2185.0, -280.0, -214.0)
RIM_Z = 423.0
RIM_MIN_MS = 1000
PACK_STALL_MS = 6000
PACK_SEEK = "thorim.packseek"
PACK_SEEK_MOVER = "thorim pack seek action"
RIM_DROP_MOVER = "thorim rim drop action"
RIM_FLEE_HOLD = "thorim rim flee hold"
NPC_RUNIC_COLOSSUS = 32872
RUNIC_SMASH = 62465
SMASH_LANES = {"Thorim Golem Left Hand Bunny": "right", "Thorim Golem Right Hand Bunny": "left"}
SMASH_DODGE = "thorim runic smash action"
LEAD_MOVER = "thorim gauntlet lead action"
SMASH_CAST_MS = 5500
SMASH_GROUP_MS = 300
SMASH_DISPLACERS = ("Charge", "Intercept", "Feral Charge - Bear", "Feral Charge - Cat", "Disengage", "Blink",
                    "Shadowstep")
SMASH_SWING_SPELLS = ("Heroic Strike", "Cleave", "Maul", "Raptor Strike", "Rune Strike", "Auto Shot", "Shoot")
SMASH_PIN_KINDS = ("no dodge", "charge or leap", "casting", "stunned or rooted", "re-target refused",
                   "repeat refused", "walking", "standing")
COLOSSUS_SMASH = 62339
SMASH_LAND_MS = 3500
SMASH_LOOK = 20.0
SMASH_ON_TARGET = 6.0
NPC_THUNDER_ORB = 33378
THUNDER_ORB_SPOTS = ((2145.50, -222.62), (2164.20, -233.47), (2164.55, -293.00), (2105.04, -292.56), (2092.95, -263.00),
                     (2104.94, -233.44), (2124.30, -222.60))
ORB_MATCH = 4.0
CHAIN_WAIT_ORBS = (0, 1, 2)
SHELTER_ORB = re.compile(r"slot \d+ orb (\d+)( wait| step| exit)?$")
SHELTER_STEPS = (" step", " exit")
CAMP_SPOT = "thorim.campspot"
CAMP_SPOT_NOTE = re.compile(r"slot (\d+) (-?\d+) (-?\d+)")
CAMP_HEALER_YD = 40.0
CAMP_OPENING_MS = 25000
CAMP_CHAIN_FROM_MS = 13500
CAMP_COLLAPSE_DEATHS = 6
CAMP_DEATH_MS = (-1000, 200)
CAMP_FRAME_MS = 600
CAMP_WALK_YD_S = 1.0
CAMP_LEAP_YD_S = 15.0
CAMP_WAS = {"walk": "was 23.2; aim 16 or less, out at 20 or more",
            "deaths": "was 0.87; aim 0.7 or less, out at 1.1 or more",
            "healers": "was 1%, 13% in the replay", "kills": "was 24 of 30; aim 25 or more, out at 21 or fewer"}
WAIT_LOOK_MS = 4800
CHAIN_LOOK_MS = (-1000, 3000)
CAMP_CHAIN_BRIDGE = 4
RELEASE_SLACK_MS = 500
RING_CHAIN_WAIT = "thorim.ringchainwait"
CAMP_CHAIN_WAIT = "thorim.campchainwait"
CHAIN_WAIT_CAP_MS = 1000
CHAIN_PERIOD_MS = 15000
CHAIN_CAST_LOOK_MS = (-500, 4000)
CHAIN_LAND_LOOK_MS = 5000
CHAIN_KILL_LOOK_MS = 3000
CHAIN_START_BANDS = ((1000, "by 1.0 s"), (1500, "1.0-1.5 s"), (None, "past 1.5 s"))
KILLING_SPREE = 51690
SPREE_LOOK_MS = (-300, 5100)
SPREE_WINDOW_MS = (5500, 9000)
STALL_MOVERS = (RING_MOVER, BLIZZARD_MOVER)
STALL_GAP = 2.0
STALL_GRACE_MS = 500
STALL_JOIN_MS = 1200
STALL_TAIL_MS = 2000
STALL_SHOWN_MS = 1000
STALL_SLACK_MS = 300
TANK_CHARGES = ("feral charge - bear", "intercept", "charge")
CONE_YD = 150.0
CONE_HALF = math.degrees(radius("ULDUAR_THORIM_LIGHTNING_CHARGE_CONE_ANGLE")) / 2.0
RING_CONE_HALF = CONE_HALF + math.degrees(radius("ULDUAR_THORIM_LIGHTNING_CHARGE_MARGIN"))
CONE_STEP_EDGE = CONE_HALF + math.degrees(radius("ULDUAR_THORIM_CONE_STEP_MARGIN"))
CAMP_CONE_HALF = CONE_HALF + math.degrees(radius("ULDUAR_THORIM_LIGHTNING_CHARGE_RANGED_MARGIN"))
CONE_WALK_SAMPLE = radius("ULDUAR_THORIM_RING_CONE_WALK_SAMPLE")
HEALER_MARKS_S = (0, 60, 120, 180)
AHEAD = "thorim.ahead"
SPIKE = "thorim.spike"
AHEAD_MANA_S = (120, 160)
AHEAD_WAS = {"bursts": "33 of 60 pulls, 58 deaths, 13 with one under way", "under": "33%", "kills": "42 of 60",
             "mana": "48% and 36%", "lost": "2.70 and 0.89"}
AHEAD_QUALITY = {"pairs": "was 11.9% and 30%; aim under 4%", "let go": "was 5 of 219",
                 "strays": "was 16 of 1230, 6 let go; aim none", "broken": "was 13 in 30 pulls; aim none under 25%",
                 "big": "was 59%; back out under 54%",
                 "Lightning Charge": "was 22% and 35%; aim half with any cast heal"}
REACH_MOVER = "reach melee"
DRIFT_DEG = (20.0, 30.0)
SWING_MS = 1500
PARRY_CUT = 0.8
ONE_SWING = (0.85, 1.35)
SLOWED_PACE = 1.1
LIGHTNING_CHARGE_BUFF = 62279
CHARGE_HASTE = 0.15
TANK_HOLD = "thorim.tankhold"
STOP_SWING_ACTION = "thorim waiting tank stop swing action"
TAUNT_SPELLS = {355, 694, 6795, 31790, 49576, 56222, 62124}
TAUNT_RIDERS = {67485}
SWING_REACH = 9.6
FRONT_HALF_DEG = 90.0
FRONT_BUCKETS = ((0.5, "0"), (2.5, "1-2"), (None, "3+"))
NPC_RUNE_GIANT = 32873
TOUCH_OF_DOMINION = 62507
DOMINION_MS = 150000
ENGAGED_HP = 99.9
DEAD_HP = 15.0
GAUNTLET_SQUAD = "2"
LEVER_OPENING = 68398
GATE = anchor("ULDUAR_THORIM_NEAR_ENTRANCE_POSITION")
GATE_NEAR = 12.0
CORRIDOR_GUARD = 32874
CORRIDOR_ACOLYTE = 33110
CORRIDOR_TRASH = (CORRIDOR_GUARD, CORRIDOR_ACOLYTE)
PACK_SPLIT_Y = -320.0
RAMP_Y = -400.0
PLAYER_REACH = 1.5
SMASH_CLEARANCE = (radius("ULDUAR_THORIM_RUNIC_SMASH_RADIUS") + PLAYER_REACH
                   + radius("ULDUAR_THORIM_RUNIC_SMASH_MARGIN"))
SMASH_LEFT_HAND_X = radius("ULDUAR_THORIM_RUNIC_SMASH_LEFT_HAND_MAX_X")
SMASH_RIGHT_HAND_X = radius("ULDUAR_THORIM_RUNIC_SMASH_RIGHT_HAND_MIN_X")
SMASH_MIDDLE_X = (SMASH_LEFT_HAND_X + SMASH_RIGHT_HAND_X) / 2.0
SMASH_SHORT = 8.0
SMASH_HOLDS = ("thorim runic smash behind hold", "thorim runic smash reach hold")
BALCONY_RELEASE = "thorim.balconyrelease"
BALCONY_RELEASES = {0: "before the wait ended", 1: "for the tank at the jump", 2: "for Sif about to leave",
                    3: "with no gauntlet tank alive", 4: "with no Touch of Dominion on him"}
BALCONY_TRIGGER = anchor("ULDUAR_THORIM_BALCONY_5")
BALCONY_JUMP = anchor("ULDUAR_THORIM_JUMP_START_POINT")
BALCONY_NEAR = 6.0
RUN_SPEEDS = {54861: "Nitro Boosts", 11305: "Sprint", 33357: "Dash"}
PARALYTIC_FIELD = (62241, 63540)
PACK_SETTLED_MS = 4000
HIGH_VICTIM_MIN_MS = 1000
OPENING_RELEASED = "thorim.openingreleased"
CC_SPELL_NAMES = ("Polymorph", "Freezing Trap", "Freezing Arrow", "Scare Beast", "Cyclone", "Hibernate",
                  "Entangling Roots", "Banish", "Fear", "Shackle Undead", "Turn Evil", "Turn Undead", "Sap")
CC_HOLD = "thorim phase 2 cc hold"
GIANT_IDLE_MS = 3000
GIANT_SIGHT_STEP = "thorim giant sight step action"
GIANT_SIGHT_HOLD = "thorim giant sight hold"
NPC_IRON_HONOR_GUARD = 32875
RAMP_ADDS = (NPC_IRON_HONOR_GUARD, CORRIDOR_ACOLYTE)
RUNE_GIANT_SPAWN = anchor("THORIM_RUNE_GIANT_SPAWN")
GIANT_SUMMON_NEAR = 10.0
FORTIFICATION_RADIUS = 50.0
GIANT_DOORS = {"colossus": (NPC_RUNIC_COLOSSUS, (2227.7, -413.3)), "giant": (NPC_RUNE_GIANT, (2135.08, -417.905))}
GIANT_CLIMB = "thorim.giantclimb"
GIANT_BURST = "thorim.burst"
AT_DOORS = 19.0
GIANT_REACH = 11.0
GIANT_STILL = 0.3
STOMP = (62411, 62413)
CHARGE = (62613, 62614)
DOOR_AIMS = (
    ("colossus door", "yd", "Colossus dead, from his doors", 27.8, "12 at most"),
    ("colossus lived", "s", "Colossus alive", 19.7, "20 at most"),
    ("colossus idle", "s", "without a target in it, each damage dealer", 0.0, "1 at most"),
    ("colossus faced", "%", "of the tank's steps on him facing him", 84.7, "90 at least"),
    ("giant door", "yd", "Rune Giant dead, from his doors", 53.7, "22 at most"),
    ("giant lived", "s", "Rune Giant alive", 24.6, "25 at most"),
    ("giant after adds", "s", "of that after the last ramp add's death", 19.2, "20 at most"),
    ("giant idle", "s", "without a target in it, each damage dealer", 0.6, "2 at most"),
    ("giant faced", "%", "of the tank's steps on him facing him", 86.9, "90 at least"),
    ("giant reached", "%", "of the melee's time in it within 11 yd of him", 84.4, "75 at least"),
    ("giant shot", "%", "of the ranged's time in it standing with a target", 93.6, "85 at least"),
    ("at doors", "s", "last ramp add dead to the tank within 19 yd of the Giant's doors", None, "14 at most"),
    ("walk to giant", "s", "Colossus dead to the Giant on the tank", 16.5, "13.5 at most"),
    ("walk to jump", "s", "Giant dead to the tank at the jump", 27.0, "21.5 at most"),
    ("clock", "s", "Colossus dead to the tank at the jump", 74.2, "66 at most"),
)
DOOR_COUNTS = (
    ("smash hits", "corridor Runic Smash hits", 1.69, "no more"),
    ("cone hits", "Colossus Smash hits", 0.4, "no more"),
    ("charges", "Colossus Charge hits", 0.21, "no more"),
    ("stomps", "Stomp hits on ranged and healers", 3.89, "no more"),
    ("deaths", "squad deaths before phase 2", 0.08, "no more"),
    ("bursts", "cooldowns cast on both giants", 2.8, "3 at least"),
)
WINDOW_PULL = re.compile(r"\((\w)\) \|.*?(603_\d+_thorim_\d+\.ndjson)")
ACOLYTE_STANDOFF = 6.5
STANDOFF_GAP_MS = 1000
EVADE_FULL_HP = 99.95
EVADE_HURT_HP = 99.5
EVADE_MIN_MS = 2000
EVADE_NEAR = 40.0
EVADE_RECALL_SLACK_MS = 1000
PET_UNREACH = "thorim.petunreach"
OPENING_LOOK_MS = 60000
OPENING_LOOSE_MS = 45000
OPENING_LEAD_MS = 5000
OPENING_DUE_S = 10.0
OPENING_LATE_S = 20.0
OPENING_HOME = 10.0
LUSTS = (32182, 2825)
REDIRECTS = (34477, 57934)
PHASE2_ROLE = "thorim.p2role"
LIT_ORB = "thorim.lightningorb"
CONE_STAY = "thorim.conestay"
CAMP_CONE_FROM_MS = 40000
CAMP_CONE_MS = 6000
CAMP_GENERIC_MOVERS = ("avoid aoe", "flee", "reach spell", "reach party member to heal")
CAST_BREAK = "thorim.castbreak"
REACT_LATE_MS = 800
SNAPSHOT_MS = 250
STARVED_GAP_MS = 350
STARVED_SHARE = 0.1
TWIN_HOWL = 58857
TWIN_HOWL_MS = 6000
GUARDIAN_TAUNT = "raid.guardiantaunt"
NOVA_STEP = "thorim.novastep"
NOVA_BREAK = "thorim.novabreak"
NOVA_HOLD = "thorim.novahold"
NOVA_CLEAR = 15.5
REBIRTH_FORM = "raid.rebirthform"
REBIRTH_ACTIONS = ("rebirth", "thorim rebirth form action")
DEAD_LOOK_MS = 180000
NOVA_STEP_REACH = radius("ULDUAR_THORIM_FROST_NOVA_STEP_RADIUS")
NOVA_ROOT_REACH = 15.0
SIF_MOVED = radius("ULDUAR_THORIM_SIF_LANDING_MOVE")
NOVA_CAST_LOOK_MS = 7000
NOVA_ROOT_LOOK_MS = 1500
NOVA_CHAIN_LOOK_MS = 7000
NOVA_WINDOW_MS = 6000
WALK_BACK_LOOK_MS = 12000
WALK_BACK_MAX_MS = 6000
NOVA_STOOD_YD = 0.5
NOVA_STOOD_MS = 2500
SLOT_SEPARATION_DEG = math.degrees(radius("ULDUAR_THORIM_RING_SLOT_SEPARATION"))
ROOT_MS = 6000
CONE_WARNING_MS = 4800
STRIKE_HEAL = "thorim.strikeheal"
STRIKE_LEAD_MS = 3000
STRIKE_HEAL_FROM_MS = 85000
HEALER_DISPELS = (527, 988, 4987)
WAND_SHOOT = 5019
DISPEL_HOLD = "thorim healer dispel hold"
SWAP_ACTION = "thorim unbalancing strike swap action"
PICKUP_ACTION = "thorim tank pickup action"
SWAP_HOLD = "thorim.swaphold"
SWAP_TAKER_MIN = radius("ULDUAR_THORIM_STRIKE_SWAP_TAKER_MIN_PCT")
TAKE_ACT_MS = 1000
TAKE_DIED_MS = 3000
TAKE_AFTER_DEATH_MS = 10000
TAKE_KINDS = {SWAP_ACTION: "swap", PICKUP_ACTION: "pickup"}
TAKE_LABELS = {"swap": "swaps", "pickup": "pickups", "class": "class taunts"}
TAKE_TAUNTS = frozenset({355, 694, 6795, 31789, 31790, 49576, 56222, 62124})
HOLDER_BANDS = ((50.0, "under 50%"), (95.0, "50-95%"), (None, "95% and up"))
CLASS_NAMES = {1: "warrior", 2: "paladin", 3: "hunter", 4: "rogue", 5: "priest", 6: "death knight", 7: "shaman",
               8: "mage", 9: "warlock", 11: "druid"}
LATE_HOLD_STACKS = 6
PALADIN_HOLD_STACKS = 10
CLASS_PALADIN = 2
HOLD_LOW_PCT = 40.0
LATE_HOLD_OPEN_MS = 5000
LATE_HOLD_LEAD_MS = 500
STRIKE_PERIOD_MS = 20000
STRIKE_MISSED_MS = 1000
HOLD_PICK = "thorim.holdcd"
HOLD_EXTERNAL = "thorim.external"
HOLD_EXTENDED = "thorim.holdextended"
HOLD_COOLDOWNS = {61336: "Survival Instincts", 871: "Shield Wall", 12975: "Last Stand", 498: "Divine Protection",
                  48792: "Icebound Fortitude", 55233: "Vampiric Blood"}
HAND_OF_SACRIFICE = 6940
HAND_CASTER = "thorim.hand"
HAND_RESERVES = ("thorim.handreserve", "thorim.handreserve2")
HAND_WRATH_HOLD = "thorim hand wrath hold"
HAND_SHIELD_MS = 6000
HAND_DEAD_MS = 13000
HAND_RESERVE_STACKS = 5
AVENGING_WRATH = 31884
WRATH_MARKER_MS = 30000
LATE_HOLD_TAIL_MS = 12000
INNERVATE = 29166
INNERVATE_HOLD = "thorim innervate hold"
INNERVATE_LOOK_MS = 13000
BARKSKIN = 22812
DIVINE_SHIELD = 642
HOLD_FALLBACKS = {BARKSKIN: "Barkskin", 22842: "Frenzied Regeneration"}
FLIP_TAUNT_MS = (-1500, 300)
HOLD_HELD_BACK = {**HOLD_COOLDOWNS, **{spell: name for spell, name in HOLD_FALLBACKS.items() if spell != BARKSKIN}}
HOLD_EXTERNALS = {33206: "Pain Suppression", 47788: "Guardian Spirit", HAND_OF_SACRIFICE: "Hand of Sacrifice",
                  **{rank: "Lay on Hands" for rank in (633, 2800, 10310, 27154, 48788)}}


def mine(trace: Trace) -> bool:
    return encounter_of(trace) == ENCOUNTER


def thorim_guid(trace: Trace):
    for guid, entry in trace.entries.items():
        if entry == NPC_THORIM:
            return guid
    return next((guid for guid, name in trace.names.items() if name == "Thorim"), None)


def phase2_start(trace: Trace) -> int | None:
    for note in notes(trace, "thorim.p2start"):
        if str(note.get("txt")) not in ("", "0"):
            return note["t"]
    return None


def hard_mode(trace: Trace) -> bool:
    return any(str(note.get("txt")) == "1" for note in notes(trace, "thorim.sifjoined"))


def tanks_of(trace: Trace) -> set:
    return {guid for guid, role in trace.roles.items() if role == "tank"}


def blow_spell(death: dict) -> int | None:
    blow = death.get("blow") or []
    if len(blow) < 2:
        return None
    rows = [row for row in death.get("rewind") or [] if len(row) >= 4 and row[1] == blow[0] and row[3] == blow[1]]
    return rows[-1][2] if rows else None


def mechanic(trace: Trace, death: dict) -> str:
    spell = blow_spell(death)
    killer = (death.get("blow") or [death.get("killer")])[0]
    if spell in SPELL_NAMES:
        return SPELL_NAMES[spell]
    if trace.entries.get(killer) == NPC_THORIM:
        return "Thorim melee on a tank" if trace.role(death["g"]) == "tank" else "Thorim melee on a non-tank"
    name = trace.name(killer)
    if spell:
        return f"{name} {trace.spells.get(spell) or f'spell {spell}'}"
    return f"{name} melee"


def show_banner(trace: Trace) -> None:
    print(f"Thorim  {trace.path.name}")
    if not mine(trace):
        print("  not a Thorim pull, every section below reads empty")
        return
    ends = trace.of("end")
    out = ends[-1].get("out", "?") if ends else "?"
    when = f" at {clock(ends[-1]['t'])}" if ends else ""
    start = phase2_start(trace)
    phase = f"phase 2 at {clock(start)}, {'hard' if hard_mode(trace) else 'normal'} mode" if start is not None \
        else "phase 2 never started"
    print(f"  outcome {out}{when}, {len(combat_deaths(trace))} death(s), {phase}")
    slow = starved_share([snap["t"] for snap in frames(trace) if snap["t"] >= 0])
    if slow > STARVED_SHARE:
        print(f"  server starved: {slow:.0%} of the pull in snapshot gaps over {STARVED_GAP_MS} ms (~{SNAPSHOT_MS} "
              f"when it keeps up)")


def starved_share(stamps: list[int]) -> float:
    span = stamps[-1] - stamps[0] if len(stamps) > 1 else 0
    slow = sum(gap for gap in (b - a for a, b in zip(stamps, stamps[1:])) if gap > STARVED_GAP_MS)
    return slow / span if span else 0.0


def show_deaths(trace: Trace) -> None:
    print("DEATHS BY MECHANIC")
    if not mine(trace):
        return
    start = phase2_start(trace)
    counts = collections.Counter()
    for death in combat_deaths(trace):
        phase = "phase 2" if start is not None and death["t"] >= start else "phase 1"
        counts[(phase, mechanic(trace, death))] += 1
    if not counts:
        print("  none")
    for (phase, name), n in sorted(counts.items(), key=lambda item: (item[0][0], -item[1], item[0][1])):
        print(f"  {phase}  {n:3d}  {name}")
    if start is None:
        return
    first_tank = first_tank_death(trace, start)
    if first_tank is None:
        print("  no tank death in phase 2")
        return
    early = collections.Counter(mechanic(trace, death) for death in combat_deaths(trace)
                                if start <= death["t"] < first_tank)
    named = ", ".join(f"{name} {n}" for name, n in sorted(early.items(), key=lambda item: (-item[1], item[0])))
    print(f"  before the first tank death (+{(first_tank - start) / 1000.0:.1f} s): {named or 'none'}")
    healers = [f"{trace.name(death['g'])} {(death['t'] - start) / 1000.0:+.1f} s {mechanic(trace, death)}"
               for death in combat_deaths(trace)
               if 0 <= death["t"] < first_tank and trace.role(death["g"]) == "heal"]
    print(f"  healers dead before it: {', '.join(healers) or 'none'}")


def angle_off(first: float, second: float) -> float:
    return abs(math.degrees((first - second + math.pi) % (2 * math.pi) - math.pi))


def bearing(source, target) -> float:
    return math.atan2(target[1] - source[1], target[0] - source[0])


def lit_orb_spot(trace: Trace, lit: int):
    guid = next((int(note["txt"]) for note in notes(trace, "thorim.lightningorb")
                 if note["t"] == lit and str(note.get("txt")).isdigit() and str(note.get("txt")) != "0"), None)
    return at(trace, guid, lit, NEAREST) if guid else None


def camp_spot_moves(trace: Trace) -> dict:
    """Each bot's `(time, slot, spot)` camp spots, in time order."""
    spots = collections.defaultdict(list)
    for note in notes(trace, CAMP_SPOT):
        if found := CAMP_SPOT_NOTE.match(str(note.get("txt"))):
            spots[note.get("g")].append((note["t"], int(found[1]), (float(found[2]), float(found[3]))))
    return spots


def ring_walk_crosses_cone(start, end, boss, orb) -> bool:
    axis = bearing(boss, orb)
    off = angle_off(bearing(boss, start), axis)
    if off <= CONE_STEP_EDGE:
        return False
    edge = CONE_STEP_EDGE if off <= RING_CONE_HALF else RING_CONE_HALF
    samples = int(dist2(start, end) / CONE_WALK_SAMPLE) + 1
    for index in range(1, samples + 1):
        fraction = index / samples
        sample = (start[0] + (end[0] - start[0]) * fraction, start[1] + (end[1] - start[1]) * fraction)
        if angle_off(bearing(boss, sample), axis) <= edge:
            return True
    return False


def quantile(values, fraction: float):
    ordered = sorted(values)
    return ordered[int(fraction * (len(ordered) - 1))] if ordered else None


def yd(value) -> str:
    return "-" if value is None else f"{value:.1f}"


def share(hits: int, total: int) -> str:
    return f"{100.0 * hits / total:.1f}%" if total else "-"


def segment_gap(point, start, end) -> float:
    dx, dy = end[0] - start[0], end[1] - start[1]
    length = dx * dx + dy * dy
    along = 0.0 if not length else max(0.0, min(1.0, ((point[0] - start[0]) * dx + (point[1] - start[1]) * dy)
                                                / length))
    return dist2(point, (start[0] + dx * along, start[1] + dy * along))


def legs_ahead(bunny) -> list:
    legs = list(zip(SIF_BLIZZARD_PATH, SIF_BLIZZARD_PATH[1:]))
    leg = min(range(len(legs)), key=lambda index: segment_gap(bunny, *legs[index]))
    return [(bunny, legs[leg][1])] + legs[leg + 1:]


def path_ahead_gap(point, bunny) -> float:
    return min(segment_gap(point, start, end) for start, end in legs_ahead(bunny))


def segment_crossing(start, end, first, second):
    rx, ry = end[0] - start[0], end[1] - start[1]
    sx, sy = second[0] - first[0], second[1] - first[1]
    across = rx * sy - ry * sx
    if not across:
        return None
    qx, qy = first[0] - start[0], first[1] - start[1]
    along_walk = (qx * sy - qy * sx) / across
    along_leg = (qx * ry - qy * rx) / across
    if not (0.0 <= along_walk <= 1.0 and 0.0 <= along_leg <= 1.0):
        return None
    return start[0] + rx * along_walk, start[1] + ry * along_walk


def crossing_lead(start, end, bunny) -> float | None:
    run = 0.0
    for first, second in legs_ahead(bunny):
        hit = segment_crossing(start, end, first, second)
        if hit:
            return run + dist2(first, hit)
        run += dist2(first, second)
    return None


def chain_casts(trace: Trace, start: int, players: set) -> list[list[dict]]:
    rows = [rec for rec in trace.of("dmg")
            if rec.get("sp") in CHAIN_LIGHTNING and rec["t"] >= start and rec.get("d") in players]
    casts: list[list[dict]] = []
    for rec in rows:
        if casts and rec["t"] - casts[-1][-1]["t"] <= CAST_GAP_MS:
            casts[-1].append(rec)
        else:
            casts.append([rec])
    return casts


class Phase2:
    def __init__(self, trace: Trace, start: int):
        self.trace = trace
        self.start = start
        self.boss = thorim_guid(trace)
        self.tanks = tanks_of(trace)
        self.players = set(trace.roles)
        self.pets = set(trace.owners)
        self.slot_events = sorted(
            (note["t"], note.get("g"), int(found.group(1)))
            for note in notes(trace, "thorim.ringspot")
            if (found := RINGSPOT.match(str(note.get("txt")))))
        self.victims: list[tuple[int, int, tuple]] = []
        self.end = start
        self._walk()

    def slots_at(self, when: int) -> dict:
        slots: dict = {}
        for t, guid, slot in self.slot_events:
            if t > when:
                break
            slots[guid] = slot
        return slots

    def _walk(self) -> None:
        counters = collections.Counter()
        lists = collections.defaultdict(list)
        self.waiting_offsets: list[tuple[float, float]] = []
        event = 0
        slots: dict = {}
        previous_t = None
        boss_hp = []
        for snap in frames(self.trace):
            when = snap["t"]
            if when < self.start:
                continue
            while event < len(self.slot_events) and self.slot_events[event][0] <= when:
                slots[self.slot_events[event][1]] = self.slot_events[event][2]
                event += 1
            rows = {row[0]: row for row in snap.get("u", [])}
            boss = rows.get(self.boss)
            if not boss or boss[5] <= 0 or boss[3] > FLOOR_Z:
                previous_t = when
                continue
            self.end = when
            boss_hp.append((when, boss[5]))
            victim = boss[7] if len(boss) > 7 else 0
            self.victims.append((when, victim, (boss[1], boss[2])))
            floor = {guid: row for guid, row in rows.items()
                     if guid != self.boss and row[5] > 0 and row[3] <= FLOOR_Z}
            tanks_up = [guid for guid in floor if guid in self.tanks]
            if previous_t is not None and tanks_up and victim not in self.tanks:
                counters["loose_ms"] += when - previous_t
            previous_t = when
            if when < self.start + SETTLED_MS or victim not in self.tanks:
                continue
            spot = (boss[1], boss[2])
            counters["held"] += 1
            lists["boss_off_spot"].append(dist2(spot, TANK_SPOT))
            facing = angle_off(boss[4], bearing(spot, TANK_SPOT))
            lists["facing"].append(facing)
            counters["facing_off"] += facing > FACING_OFF_DEG

            ring = {guid: row for guid, row in floor.items()
                    if guid in slots and guid in self.players and dist2(row[1:3], spot) <= RING_REACH}
            camp = {guid: row for guid, row in floor.items()
                    if guid in self.players and guid not in slots and guid not in self.tanks}
            bodies = {guid: row for guid, row in floor.items()
                      if guid not in self.tanks and (guid in self.players or guid in self.pets)}
            holder = floor.get(victim)
            if holder and any(dist2(row[1:3], holder[1:3]) <= CHAIN_JUMP for row in ring.values()):
                counters["holder_ring"] += 1
            for guid in tanks_up:
                if guid == victim:
                    continue
                tank = floor[guid]
                counters["waiting"] += 1
                self.waiting_offsets.append((tank[1] - TANK_SPOT[0], tank[2] - TANK_SPOT[1]))
                counters["waiting_stacked"] += bool(holder) and dist2(tank[1:3], holder[1:3]) <= STACKED_YD
                gap = dist2(tank[1:3], spot)
                lists["waiting_boss"].append(gap)
                counters["waiting_out"] += gap > MELEE_EDGE
                near = [g for g, row in bodies.items() if dist2(row[1:3], tank[1:3]) <= CHAIN_JUMP]
                counters["waiting_body"] += bool(near)
                counters["waiting_ring"] += any(g in ring for g in near)
                counters["waiting_slot2"] += any(g in ring and slots.get(g) == 2 for g in near)
            if len(ring) >= 3:
                counters["ring_snaps"] += 1
                counters["ring_pair"] += any(
                    slots[a] != slots[b] and dist2(ra[1:3], rb[1:3]) <= CHAIN_JUMP
                    for a, ra in ring.items() for b, rb in ring.items() if a < b)
            for guid, row in ring.items():
                lists["ring_boss"].append(dist2(row[1:3], spot))
                counters["ring_bodies"] += 1
                counters["ring_front"] += angle_off(bearing(spot, row[1:3]), boss[4]) < 90.0
                if when <= self.start + UPTIME_END_MS:
                    counters["uptime_rows"] += 1
                    counters["uptime_on"] += len(row) > 7 and row[7] == self.boss
            for row in camp.values():
                lists["camp_boss"].append(dist2(row[1:3], spot))
            counters["camp_tank"] += any(
                dist2(row[1:3], floor[guid][1:3]) <= CHAIN_JUMP for row in camp.values() for guid in tanks_up)
        self.counters = counters
        self.lists = lists
        self.boss_hp = boss_hp

    def victim_at(self, when: int):
        found = None
        for t, victim, _ in self.victims:
            if t > when:
                break
            found = victim
        return found

    def trades(self) -> list[float]:
        moved = []
        for index in range(1, len(self.victims)):
            t, victim, spot = self.victims[index]
            _, before, before_spot = self.victims[index - 1]
            if victim == before or victim not in self.tanks or before not in self.tanks:
                continue
            later = [s for when, v, s in self.victims[index:] if when >= t + TRADE_LOOK_MS]
            if later:
                moved.append(dist2(before_spot, later[0]))
        return moved

    def swaps(self) -> tuple[list[float], int]:
        delays, unanswered = [], 0
        for rec in self.trace.of("aura"):
            if rec.get("sp") != UNBALANCING_STRIKE or rec.get("r") or rec["t"] < self.start:
                continue
            struck = rec.get("d")
            if struck not in self.tanks:
                continue
            answer = next((t for t, victim, _ in self.victims
                           if rec["t"] <= t <= rec["t"] + SWAP_WAIT_MS and victim in self.tanks and victim != struck),
                          None)
            if answer is None:
                unanswered += 1
            else:
                delays.append((answer - rec["t"]) / 1000.0)
        return delays, unanswered

    def opening(self) -> tuple[tuple[int, float] | None, float | None, float | None]:
        first = None
        previous = None
        for when, victim, _ in self.victims:
            if previous in self.tanks and victim in self.tanks and victim != previous:
                first = when
                break
            previous = victim
        taker_off = None
        if first is not None:
            taker = self.victim_at(first)
            for snap in frames(self.trace):
                if snap["t"] >= first:
                    break
                row = next((row for row in snap.get("u", []) if row[0] == taker), None)
                if row:
                    taker_off = dist2(row[1:3], TANK_SPOT)
        dragged = None
        if first is not None:
            dragged = max((dist2(spot, TANK_SPOT) for when, _, spot in self.victims
                           if first <= when <= first + DRAG_LOOK_MS), default=None)
        early = [(t, hp) for t, hp in self.boss_hp if t <= self.start + OPENING_MS]
        rate = None
        if len(early) >= 2 and early[-1][0] > early[0][0]:
            rate = (early[0][1] - early[-1][1]) / ((early[-1][0] - early[0][0]) / 1000.0)
        return ((first, taker_off) if first is not None else None), dragged, rate

    def pickup(self) -> tuple[int | None, int, int]:
        taken = next((when for when, victim, _ in self.victims if victim in self.tanks), None)
        until = taken if taken is not None else self.end
        swings = [rec for rec in self.trace.of("dmg")
                  if self.start <= rec["t"] <= until and rec.get("s") == self.boss and not rec.get("sp")
                  and rec.get("d") in self.players and rec.get("d") not in self.tanks]
        return taken, len(swings), sum(rec.get("a", 0) for rec in swings)

    def ring_moves_per_minute(self) -> float | None:
        ring = {guid for _, guid, _ in self.slot_events}
        minutes = (self.end - self.start - SETTLED_MS) / 60000.0
        if not ring or minutes <= 0:
            return None
        moves = sum(1 for rec in self.trace.of("move")
                    if rec.get("g") in ring and rec.get("ok") and rec.get("by") == RING_MOVER
                    and self.start + SETTLED_MS <= rec["t"] <= self.end)
        return moves / len(ring) / minutes

    def chain_casts(self) -> list[list[dict]]:
        return chain_casts(self.trace, self.start, self.players)

    def stalls(self) -> list[tuple[int, int, float, float]]:
        held = [(t, hp) for (t, hp), (_, victim, _) in zip(self.boss_hp, self.victims) if victim in self.tanks]
        found = []
        index = 0
        while index < len(held):
            begin, floor = held[index]
            top = floor
            last = index
            while (last + 1 < len(held) and held[last + 1][1] >= top - STALL_HP
                   and held[last + 1][0] - held[last][0] <= STALL_GAP_MS):
                last += 1
                top = max(top, held[last][1])
            if held[last][0] - begin >= STALL_MS:
                found.append((begin, held[last][0], floor, top))
                index = last + 1
            else:
                index += 1
        return found

    def unreach_spans(self) -> list[tuple[int, int, int]] | None:
        marks = notes(self.trace, "thorim.unreach")
        if not marks:
            return None
        spans = []
        for index, rec in enumerate(marks):
            flagged = int(rec.get("txt") or 0)
            stop = marks[index + 1]["t"] if index + 1 < len(marks) else self.end
            if flagged and stop > self.start:
                spans.append((max(rec["t"], self.start), stop, flagged))
        return spans

    def stale_flag_ms(self, spans: list[tuple[int, int, int]]) -> int:
        stale = 0
        for (when, victim, _), (after, _, _) in zip(self.victims, self.victims[1:]):
            for begin, stop, flagged in spans:
                if begin <= when < stop and victim != flagged:
                    stale += min(after, stop) - when
        return stale

    def tank_hazards(self) -> dict:
        tally = collections.defaultdict(lambda: [0, 0])
        for rec in self.trace.of("dmg"):
            guid = rec.get("d")
            if rec["t"] < self.start or guid not in self.tanks:
                continue
            spell = rec.get("sp")
            if spell in BLIZZARD:
                kind = "Blizzard"
            elif spell == LIGHTNING_CHARGE:
                kind = "Lightning Charge"
            elif spell in FROST_NOVA:
                kind = "Frost Nova"
            else:
                continue
            who = "holder" if self.victim_at(rec["t"]) == guid else "waiting"
            tally[(kind, who)][0] += 1
            tally[(kind, who)][1] += rec.get("a", 0)
        return tally


def chain_line(phase: Phase2) -> str:
    trace = phase.trace
    casts = phase.chain_casts()
    hits = sum(len(cast) for cast in casts)
    on_tank = [rec for cast in casts for rec in cast if rec["d"] in phase.tanks]
    by_slot = collections.Counter()
    slot_damage = collections.Counter()
    crossings = 0
    for cast in casts:
        slots = phase.slots_at(cast[0]["t"])
        ordered = sorted(cast, key=lambda rec: rec.get("a", 0))
        for rec in ordered:
            slot = slots.get(rec["d"])
            if slot is not None and rec["d"] not in phase.tanks:
                by_slot[slot] += 1
                slot_damage[slot] += rec.get("a", 0)
        crossings += sum(1 for first, second in zip(ordered, ordered[1:])
                         if first["d"] in phase.tanks and second["d"] not in phase.tanks
                         and slots.get(second["d"]) is not None)
    deaths = sum(1 for death in combat_deaths(trace)
                 if death["t"] >= phase.start and blow_spell(death) in CHAIN_LIGHTNING)
    slot_text = "/".join(str(by_slot[slot]) for slot in range(3))
    return (f"casts {len(casts)}, hits on players {hits}; on tanks {len(on_tank)} "
            f"({sum(rec.get('a', 0) for rec in on_tank) // 1000}k), on slot 0/1/2 {slot_text} "
            f"(slot 2 {slot_damage[2] // 1000}k); tank-to-ring hops {crossings}; deaths {deaths}")


def tank_death_line(phase: Phase2) -> str:
    deaths = [death for death in combat_deaths(phase.trace)
              if death["t"] >= phase.start and death["g"] in phase.tanks]
    if not deaths:
        return "none"
    kinds = collections.Counter(mechanic(phase.trace, death) for death in deaths)
    first = (deaths[0]["t"] - phase.start) / 1000.0
    return f"{len(deaths)}, first at +{first:.1f} s: " + ", ".join(f"{name} {n}" for name, n in kinds.most_common())


def strike_heal_spans(trace: Trace) -> dict | None:
    marks = notes(trace, STRIKE_HEAL)
    if not marks:
        return None
    spans = collections.defaultdict(list)
    opened: dict = {}
    for note in marks:
        guid = note.get("g")
        if str(note.get("txt")) == "holder":
            opened.setdefault(guid, note["t"])
        elif guid in opened:
            spans[guid].append((opened.pop(guid), note["t"]))
    for guid, begin in opened.items():
        spans[guid].append((begin, None))
    return spans


def strike_reads(trace: Trace, start: int) -> list[dict]:
    healers = {guid for guid, role in trace.roles.items() if role == "heal"}
    tanks = tanks_of(trace)
    casts = [rec for rec in trace.of("cast") if rec.get("s") in healers]
    heals = [rec for rec in trace.of("heal") if rec.get("s") in healers]
    spans = strike_heal_spans(trace)
    reads = []
    for hit in trace.of("dmg"):
        if hit.get("sp") != UNBALANCING_STRIKE or hit["t"] < start:
            continue
        struck, begin = hit.get("d"), hit["t"] - STRIKE_LEAD_MS
        window = [rec for rec in casts if begin <= rec["t"] <= hit["t"]]
        holding = None if spans is None else sum(
            1 for marks in spans.values()
            if any(on <= hit["t"] and (off is None or off >= begin) for on, off in marks))
        reads.append({"t": hit["t"], "struck": struck, "tank": struck in tanks, "hp": hit.get("hp"),
                      "a": hit.get("a", 0), "ab": hit.get("ab", 0), "dead": hit.get("ok", 0) > 0,
                      "casts": len(window), "aimed": sum(1 for rec in window if rec.get("tgt") == struck),
                      "landed": sum(rec.get("a", 0) - rec.get("oh", 0) for rec in heals
                                    if begin <= rec["t"] <= hit["t"] and rec.get("d") == struck),
                      "holding": holding})
    return reads


def percent(value) -> str:
    return "-" if value is None else f"{value:.0f}%"


def strike_totals(reads: list[dict]) -> str:
    if not reads:
        return "none"
    hp = [read["hp"] for read in reads if read["hp"] is not None]
    killed = [read for read in reads if read["dead"]]
    at = ", ".join(percent(read["hp"]) for read in killed)
    holding = [read["holding"] for read in reads if read["holding"] is not None]
    held = f"strike heal on p50 {quantile(holding, .5)} healers" if holding else f"no {STRIKE_HEAL} probe"
    return (f"{len(reads)}, the struck at the hit p50 {percent(quantile(hp, .5))} min {percent(min(hp, default=None))}"
            f", killed {len(killed)}{f' (at {at})' if killed else ''}; healer casts in the {STRIKE_LEAD_MS // 1000} s "
            f"before aimed at him {sum(read['aimed'] for read in reads)} of {sum(read['casts'] for read in reads)}; "
            f"{held}")


def strike_line(phase: Phase2) -> str:
    late = [read for read in strike_reads(phase.trace, phase.start)
            if read["tank"] and read["t"] - phase.start >= STRIKE_HEAL_FROM_MS]
    return f"on tanks from +{STRIKE_HEAL_FROM_MS // 1000} s {strike_totals(late)}"


def holder_band(hp: float) -> str:
    return next(label for edge, label in HOLDER_BANDS if edge is None or hp < edge)


def holder_cast_reads(trace: Trace, start: int) -> list[dict]:
    boss = thorim_guid(trace)
    tanks = tanks_of(trace)
    healers = {guid for guid, role in trace.roles.items() if role == "heal"}
    until = first_tank_death(trace, start)
    snaps = frames(trace)
    stamps = [snap["t"] for snap in snaps]
    reads = []
    for rec in trace.of("cast"):
        if rec.get("s") not in healers or rec.get("tr") or rec["t"] < start + SETTLED_MS:
            continue
        if until is not None and rec["t"] >= until:
            break
        index = bisect.bisect_right(stamps, rec["t"]) - 1
        if index < 0:
            continue
        rows = {row[0]: row for row in snaps[index].get("u", [])}
        spot = rows.get(boss)
        holder = spot[7] if spot and len(spot) > 7 else None
        if holder not in tanks or holder not in rows or rows[holder][5] <= 0:
            continue
        target, spell = rec.get("tgt"), rec.get("sp")
        if spell in HEALER_DISPELS:
            kind = "dispel"
        elif spell == WAND_SHOOT:
            kind = "wand"
        elif target == holder:
            kind = "holder"
        elif not target:
            kind = "untargeted"
        elif not is_player(target) and not is_player(trace.owners.get(target, 0)):
            kind = "enemy"
        else:
            kind = "other"
        other = rows.get(target)
        reads.append({"t": rec["t"], "healer": rec["s"], "band": holder_band(rows[holder][5]), "kind": kind,
                      "other hp": other[5] if kind == "other" and other else None})
    return reads


def holder_cast_counts(reads: list[dict]) -> collections.Counter:
    return collections.Counter(read["kind"] for read in reads)


def holder_line(phase: Phase2) -> str:
    low = [read for read in holder_cast_reads(phase.trace, phase.start) if read["band"] == HOLDER_BANDS[0][1]]
    counts = holder_cast_counts(low)
    return (f"healer casts with the holder {HOLDER_BANDS[0][1]} from +{SETTLED_MS // 1000} s to the first tank death "
            f"{len(low)}: on him {counts['holder']}, dispels {counts['dispel']}, wand {counts['wand']}, others "
            f"{counts['other']}, enemies {counts['enemy']}")


def untouchable_line(phase: Phase2) -> str:
    stalls = phase.stalls()
    stall_text = (f"held without losing health {len(stalls)}x, "
                  f"{sum(stop - begin for begin, stop, _, _ in stalls) / 1000.0:.1f} s"
                  + "".join(f"; +{(begin - phase.start) / 1000.0:.1f}..+{(stop - phase.start) / 1000.0:.1f} s "
                            f"{low:.1f}% to max {high:.1f}%" for begin, stop, low, high in stalls))
    spans = phase.unreach_spans()
    if spans is None:
        return f"no thorim.unreach probe (a build before it); {stall_text}"
    steps = [rec for rec in phase.trace.of("move")
             if rec.get("ok") and rec.get("by") == UNREACH_MOVER and phase.start <= rec["t"] <= phase.end]
    by_victim = sum(1 for rec in steps if phase.victim_at(rec["t"]) == rec.get("g"))
    total = sum(stop - begin for begin, stop, _ in spans) / 1000.0
    longest = max(((stop - begin) / 1000.0 for begin, stop, _ in spans), default=0.0)
    named = collections.Counter(phase.trace.name(guid) for _, _, guid in spans)
    who = ", ".join(f"{name} {n}" for name, n in named.most_common(3)) or "nobody"
    return (f"cannot-reach flag {len(spans)}x, {total:.1f} s, longest {longest:.1f} s ({who}), "
            f"{phase.stale_flag_ms(spans) / 1000.0:.1f} s of it naming someone he was not on; "
            f"step moves {len(steps)}, {by_victim} by his victim; {stall_text}")


def opening_line(phase: Phase2) -> str:
    trade, dragged, rate = phase.opening()
    trade_text = "no tank-to-tank trade"
    if trade:
        first, taker_off = trade
        trade_text = (f"first trade +{(first - phase.start) / 1000.0:.1f} s, the taker {yd(taker_off)} yd off the "
                      f"tank spot, Thorim up to {yd(dragged)} yd off it in the next {DRAG_LOOK_MS // 1000} s")
    rate_text = "-" if rate is None else f"{rate:.2f}"
    lust, down = lust_and_landing(phase.trace, phase.start)
    lust_text, down_text = ("-" if when is None else f"+{when / 1000.0:.1f} s" for when in (lust, down))
    return (f"{trade_text}; {rate_text} %/s over the first {OPENING_MS // 1000} s; Heroism {lust_text}, corridor "
            f"ranged down {down_text}")


def lust_and_landing(trace: Trace, start: int) -> tuple[int | None, int | None]:
    lust = next((rec["t"] - start for rec in trace.of("cast")
                 if rec.get("sp") in LUST and rec.get("s") in trace.roles and rec["t"] >= start), None)
    waiting = {guid for guid in gauntlet_dps(trace) if trace.role(guid) == "ranged"}
    down = None
    for snap in frames(trace):
        if snap["t"] < start:
            continue
        if not waiting or snap["t"] > start + OPENING_MS:
            break
        landed = {row[0] for row in snap.get("u", []) if row[0] in waiting and row[5] > 0 and row[3] <= FLOOR_Z}
        if landed:
            down = snap["t"] - start
            waiting -= landed
    return lust, down


def pickup_line(phase: Phase2) -> str:
    taken, swings, damage = phase.pickup()
    taken_text = "no tank on him" if taken is None else f"a tank on him at +{(taken - phase.start) / 1000.0:.1f} s"
    return (f"{taken_text}; before it Thorim's melee on non-tanks {damage // 1000}k from {swings} "
            f"swing{'' if swings == 1 else 's'}")


def healer_line(phase: Phase2) -> str:
    trace = phase.trace
    healers = {guid for guid, role in trace.roles.items() if role == "heal"}
    marks: dict = {}
    for snap in frames(trace):
        for mark in HEALER_MARKS_S:
            when = phase.start + mark * 1000
            if mark in marks or snap["t"] < when or when > phase.end:
                continue
            power = [row[6] for row in snap.get("u", []) if row[0] in healers and len(row) > 6 and row[5] > 0]
            marks[mark] = (sum(power) / len(power) if power else None, len(power))
    mana = "/".join("-" if mark not in marks or marks[mark][0] is None else f"{marks[mark][0]:.0f}"
                    for mark in HEALER_MARKS_S)
    alive = "/".join(str(marks[mark][1]) if mark in marks else "-" for mark in HEALER_MARKS_S)
    until = first_tank_death(trace, phase.start) or phase.end
    span = max((until - phase.start) / 1000.0, 1.0)
    window = range(phase.start, until)
    taken = sum(rec.get("a", 0) for rec in trace.of("dmg") if rec.get("d") in phase.tanks and rec["t"] in window)
    healed = sum(rec.get("a", 0) - rec.get("oh", 0) for rec in trace.of("heal")
                 if rec.get("d") in phase.tanks and rec["t"] in window)
    absorbed = sum(rec.get("a", 0) for rec in trace.of("abs") if rec.get("d") in phase.tanks and rec["t"] in window)
    marks_text = "/".join(f"+{mark}" for mark in HEALER_MARKS_S)
    return (f"mana at {marks_text} s {mana}% (alive {alive}); on the tanks to the first tank death "
            f"{taken / span / 1000.0:.1f}k/s taken, {healed / span / 1000.0:.1f}k/s healed, "
            f"{absorbed / span / 1000.0:.1f}k/s absorbed")


def show_phase2(trace: Trace) -> None:
    print("PHASE 2")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    phase = Phase2(trace, start)
    c, lists = phase.counters, phase.lists
    print(f"  from {clock(start)}, {'hard' if hard_mode(trace) else 'normal'} mode, "
          f"{(phase.end - start) / 1000.0:.1f} s on the floor; settled snapshots with a tank holding him {c['held']}")
    print(f"  chain lightning   {chain_line(phase)}")
    print(f"  tank deaths       {tank_death_line(phase)}")
    print(f"  strikes           {strike_line(phase)}")
    print(f"  tank takes        {takes_line(phase)}")
    print(f"  late holds        {late_hold_line(phase)}")
    print(f"  healers           {healer_line(phase)}")
    print(f"  holder casts      {holder_line(phase)}")
    print(f"  untouchable       {untouchable_line(phase)}")
    print(f"  pickup            {pickup_line(phase)}")
    print(f"  opening           {opening_line(phase)}")
    print(f"  thorim spot       off the tank spot p50 {yd(quantile(lists['boss_off_spot'], .5))} "
          f"p90 {yd(quantile(lists['boss_off_spot'], .9))} yd; facing off the tank-spot axis "
          f"p50 {yd(quantile(lists['facing'], .5))} p90 {yd(quantile(lists['facing'], .9))} deg, "
          f"over {FACING_OFF_DEG:.0f} deg {share(c['facing_off'], c['held'])}")
    moved = phase.trades()
    delays, unanswered = phase.swaps()
    print(f"  trades            {len(moved)} tank-to-tank, Thorim moved p50 {yd(quantile(moved, .5))} "
          f"p90 {yd(quantile(moved, .9))} yd across one; strike to swap p50 {yd(quantile(delays, .5))} "
          f"max {yd(max(delays) if delays else None)} s, {unanswered} unanswered; "
          f"on a non-tank with a tank up {c['loose_ms'] / 1000.0:.1f} s")
    offsets = phase.waiting_offsets
    offset = (f"({quantile([o[0] for o in offsets], .5):+.1f}, {quantile([o[1] for o in offsets], .5):+.1f})"
              if offsets else "-")
    moves = collections.Counter()
    for rec in trace.of("move"):
        guid = rec.get("g")
        if rec["t"] < start + SETTLED_MS or guid not in phase.tanks or not rec.get("ok"):
            continue
        if phase.victim_at(rec["t"]) in (guid, None):
            continue
        moves[rec.get("by") or "?"] += 1
    move_text = ", ".join(f"{name} {n}" for name, n in moves.most_common(4)) or "none"
    print(f"  waiting tank      offset from the tank spot {offset} yd, on the holder "
          f"{share(c['waiting_stacked'], c['waiting'])}, from Thorim "
          f"p50 {yd(quantile(lists['waiting_boss'], .5))} p90 {yd(quantile(lists['waiting_boss'], .9))} yd, "
          f"past {MELEE_EDGE:.1f} yd {share(c['waiting_out'], c['waiting'])}; moves: {move_text}")
    print(f"  bridges           waiting tank within {CHAIN_JUMP:.0f} yd of a non-tank body "
          f"{share(c['waiting_body'], c['waiting'])}, of a ring body {share(c['waiting_ring'], c['waiting'])}, "
          f"of slot 2 {share(c['waiting_slot2'], c['waiting'])}; holder of a ring body "
          f"{share(c['holder_ring'], c['held'])}")
    print(f"  melee ring        off Thorim p50 {yd(quantile(lists['ring_boss'], .5))} yd, in his front arc "
          f"{share(c['ring_front'], c['ring_bodies'])}, two slots within {CHAIN_JUMP:.0f} yd "
          f"{share(c['ring_pair'], c['ring_snaps'])}, on Thorim to +{UPTIME_END_MS // 1000} s "
          f"{share(c['uptime_on'], c['uptime_rows'])}, moves per ring bot a minute "
          f"{yd(phase.ring_moves_per_minute())}")
    print(f"  camp              off Thorim p50 {yd(quantile(lists['camp_boss'], .5))} yd, "
          f"a camp body within {CHAIN_JUMP:.0f} yd of a tank {share(c['camp_tank'], c['held'])}")
    hazards = phase.tank_hazards()
    parts = []
    for kind in ("Blizzard", "Lightning Charge", "Frost Nova"):
        holder, waiting = hazards[(kind, "holder")], hazards[(kind, "waiting")]
        parts.append(f"{kind} {holder[0]} ({holder[1] // 1000}k) / {waiting[0]} ({waiting[1] // 1000}k)")
    print(f"  tank hazards      holder / waiting: {', '.join(parts)}")
    if len(phase.boss_hp) >= 2:
        (t0, hp0), (t1, hp1) = phase.boss_hp[0], phase.boss_hp[-1]
        rate = (hp0 - hp1) / ((t1 - t0) / 1000.0) if t1 > t0 else 0.0
        print(f"  thorim health     {hp0:.1f}% to {hp1:.1f}%, {rate:.2f} %/s")


class RingBlizzard:
    def __init__(self, trace: Trace, start: int):
        self.trace = trace
        self.start = start
        self.boss = thorim_guid(trace)
        self.ring = collections.defaultdict(list)
        for note in notes(trace, "thorim.ringspot"):
            if found := RINGSPOT_SOLVED.match(str(note.get("txt"))):
                self.ring[note.get("g")].append(
                    (note["t"], int(found.group(1)), math.radians(int(found.group(3)))))
        self.steps = collections.defaultdict(list)
        for note in notes(trace, "thorim.ringstep"):
            self.steps[note.get("g")].append((note["t"], str(note.get("txt")) == "1"))
        self.probed = bool(self.steps)
        self.hits = [rec for rec in trace.of("dmg") if rec.get("sp") in BLIZZARD and rec.get("d") in self.ring]
        self.orders = collections.defaultdict(list)
        for rec in trace.of("move"):
            if rec.get("ok") and rec.get("g") in self.ring:
                self.orders[rec["g"]].append(rec["t"])
        self.bunny_track: list[tuple[int, float, float]] = []
        self.zone_track: list[tuple[int, list]] = []
        self.casts = self._casts()

    def _casts(self) -> list[dict]:
        bunnies = {guid for guid, entry in self.trace.entries.items() if entry == NPC_SIF_BLIZZARD}
        seen: dict = {}
        for snap in frames(self.trace):
            if snap["t"] < self.start:
                continue
            zones = [(zone[1], zone[2]) for zone in snap.get("hz", []) if zone[0] in BLIZZARD]
            if zones:
                self.zone_track.append((snap["t"], zones))
            for row in snap.get("u", []):
                if row[0] in bunnies:
                    self.bunny_track.append((snap["t"], row[1], row[2]))
                    first, _ = seen.get(row[0], (snap["t"], snap["t"]))
                    seen[row[0]] = (first, snap["t"])
        spans = sorted(seen.values())
        casts = []
        for index, (first, last) in enumerate(spans):
            end = last + BLIZZARD_ZONE_MS
            if index + 1 < len(spans):
                end = min(end, spans[index + 1][0])
            casts.append({"begin": first, "end": end})
        return casts

    @staticmethod
    def _latest(events: list, when: int):
        found = None
        for event in events:
            if event[0] > when:
                break
            found = event
        return found

    def stepped(self, guid, when: int) -> bool:
        event = self._latest(self.steps.get(guid, []), when)
        return bool(event and event[1])

    def read(self, cast: dict) -> dict:
        begin, end = cast["begin"], cast["end"]
        covered = collections.Counter()
        in_zone = collections.Counter()
        stays = collections.defaultdict(list)
        inside_since: dict = {}
        stepped_ms = 0
        out_ms = 0
        bridged_ms = 0
        previous = None
        snaps = [snap for snap in frames(self.trace) if begin <= snap["t"] < end]
        for snap in snaps:
            when = snap["t"]
            dt = min(when - previous, 1000) if previous is not None else 0
            previous = when
            rows = {row[0]: row for row in snap.get("u", [])}
            boss = rows.get(self.boss)
            if not boss or boss[5] <= 0 or boss[3] > FLOOR_Z:
                continue
            spot = (boss[1], boss[2])
            zones = [(zone[1], zone[2]) for zone in snap.get("hz", []) if zone[0] in BLIZZARD]
            marks = zones + [(row[1], row[2]) for guid, row in rows.items()
                             if self.trace.entries.get(guid) == NPC_SIF_BLIZZARD]
            points = {}
            slot_of = {}
            for guid, events in self.ring.items():
                event = self._latest(events, when)
                if event:
                    slot_of[guid] = event[1]
                    points[event[1]] = (spot[0] + RING_RADIUS * math.cos(event[2]),
                                        spot[1] + RING_RADIUS * math.sin(event[2]))
            for slot, point in points.items():
                if any(dist2(point, mark) < RING_BLIZZARD_CLEARANCE for mark in marks):
                    covered[slot] += dt
            for guid in self.ring:
                row = rows.get(guid)
                alive = row is not None and row[5] > 0 and row[3] <= FLOOR_Z
                inside = alive and any(dist2(row[1:3], zone) <= BLIZZARD_REACH for zone in zones)
                if inside:
                    in_zone[guid] += dt
                    inside_since[guid] = inside_since.get(guid, 0) + dt
                elif guid in inside_since:
                    stays[guid].append(inside_since.pop(guid))
                if alive and self.stepped(guid, when):
                    stepped_ms += dt
                    out_ms += dt if dist2(row[1:3], spot) > MELEE_EDGE else 0
                    bridged_ms += dt if self._in_other_slot_jump(guid, row, rows, slot_of, points) else 0
        for guid, stay in inside_since.items():
            stays[guid].append(stay)

        ticks = collections.Counter()
        damage = collections.Counter()
        for rec in self.hits:
            if begin <= rec["t"] < end:
                ticks[rec["d"]] += 1
                damage[rec["d"]] += rec.get("a", 0)
        step_moves = [rec for rec in self.trace.of("move")
                      if begin <= rec["t"] < end and rec.get("ok") and rec.get("by") == BLIZZARD_MOVER
                      and rec.get("g") in self.ring]
        leads, crossing_ticks = [], 0
        for rec in step_moves:
            lead = self.crossing(rec)
            if lead is None:
                continue
            leads.append(lead)
            following = next((t for t in self.orders.get(rec["g"], []) if t > rec["t"]), None)
            until = min(following if following is not None else rec["t"] + STEP_OVERRUN_MS,
                        rec["t"] + STEP_OVERRUN_MS)
            crossing_ticks += sum(1 for hit in self.hits if hit["d"] == rec["g"] and rec["t"] <= hit["t"] < until)
        deaths = sum(1 for death in combat_deaths(self.trace)
                     if begin <= death["t"] < end and death["g"] in self.ring
                     and blow_spell(death) in BLIZZARD)
        walks = []
        walk_ticks = 0
        for guid, events in self.steps.items():
            for when, on in events:
                if on or not begin <= when < end or guid not in self.ring:
                    continue
                back = self._back_in_reach(guid, when)
                if back is None:
                    continue
                walks.append((back - when) / 1000.0)
                walk_ticks += sum(1 for rec in self.hits if rec["d"] == guid and when <= rec["t"] <= back)
        return {"covered": covered, "in_zone": in_zone, "stays": stays, "ticks": ticks, "damage": damage,
                "steps": len(step_moves), "onto_path": sum(1 for rec in step_moves if self.onto_path(rec)),
                "overrun": sum(1 for rec in step_moves if self.overrun(rec)), "deaths": deaths,
                "stepped_ms": stepped_ms, "out_ms": out_ms, "bridged_ms": bridged_ms, "walks": walks,
                "walk_ticks": walk_ticks, "leads": leads, "crossing_ticks": crossing_ticks}

    @staticmethod
    def _in_other_slot_jump(guid, row, rows: dict, slot_of: dict, points: dict) -> bool:
        own = slot_of.get(guid)
        spots = []
        for other, slot in slot_of.items():
            body = rows.get(other)
            if slot != own and body is not None and body[5] > 0 and body[3] <= FLOOR_Z:
                spots += [body[1:3], points[slot]]
        return any(dist2(row[1:3], other) <= RING_CHAIN_CLEARANCE for other in spots)

    def crossing(self, move: dict) -> float | None:
        bunny = self._latest(self.bunny_track, move["t"])
        start = at(self.trace, move["g"], move["t"], NEAREST, CHAIN_POSITION_MS)
        if "x" not in move or not bunny or not start or move["t"] - bunny[0] > BUNNY_FRESH_MS:
            return None
        return crossing_lead(start, (move["x"], move["y"]), bunny[1:])

    def onto_path(self, move: dict) -> bool:
        bunny = self._latest(self.bunny_track, move["t"])
        if "x" not in move or not bunny or move["t"] - bunny[0] > BUNNY_FRESH_MS:
            return False
        return path_ahead_gap((move["x"], move["y"]), bunny[1:]) < RING_BLIZZARD_CLEARANCE

    def overrun(self, move: dict) -> bool:
        if "x" not in move:
            return False
        spot = (move["x"], move["y"])
        return any(dist2(spot, zone) <= BLIZZARD_REACH for when, zones in self.zone_track
                   if move["t"] <= when <= move["t"] + STEP_OVERRUN_MS for zone in zones)

    def _back_in_reach(self, guid, when: int):
        for snap in frames(self.trace):
            if snap["t"] < when:
                continue
            rows = {row[0]: row for row in snap.get("u", [])}
            boss, row = rows.get(self.boss), rows.get(guid)
            if not boss or not row or row[5] <= 0:
                return None
            if dist2(row[1:3], boss[1:3]) <= MELEE_EDGE:
                return snap["t"]
        return None


def step_points(read: dict) -> str:
    leads = read["leads"]
    across = (f", {len(leads)} across it with the bunny p50 {yd(quantile(leads, .5))} yd short of the crossing, "
              f"{read['crossing_ticks']} ticks before the next order" if leads else ", 0 across it")
    return (f"{read['onto_path']} onto the bunny's path ahead, {read['overrun']} under a zone within "
            f"{STEP_OVERRUN_MS // 1000} s{across}")


def ring_blizzard_line(blizzard: RingBlizzard, label: str, read: dict) -> str:
    trace = blizzard.trace
    covered = ", ".join(f"{slot} {ms / 1000.0:.1f} s" for slot, ms in sorted(read["covered"].items())) or "none"
    who = []
    for guid, ms in sorted(read["in_zone"].items(), key=lambda item: -item[1]):
        stays = read["stays"].get(guid, [])
        who.append(f"{trace.name(guid)} {ms / 1000.0:.1f} s ({len(stays)}x, longest "
                   f"{max(stays, default=0) / 1000.0:.1f} s, {read['ticks'][guid]} ticks "
                   f"{read['damage'][guid] // 1000}k)")
    hit_only = [guid for guid in read["ticks"] if guid not in read["in_zone"]]
    who += [f"{trace.name(guid)} 0.0 s ({read['ticks'][guid]} ticks {read['damage'][guid] // 1000}k)"
            for guid in hit_only]
    if blizzard.probed:
        walks = read["walks"]
        steps = (f"steps {read['steps']} ({step_points(read)}), stepped {read['stepped_ms'] / 1000.0:.1f} bot-s, "
                 f"out of reach {read['out_ms'] / 1000.0:.1f} of them, in another slot's jump "
                 f"{read['bridged_ms'] / 1000.0:.1f}; walk back p50 {yd(quantile(walks, .5))} "
                 f"max {yd(max(walks) if walks else None)} s, {read['walk_ticks']} ticks on the way")
    else:
        steps = "no thorim.ringstep probe (a build before it)"
    return (f"{label}: slot points covered {covered}; in it {', '.join(who) or 'nobody'}; "
            f"deaths {read['deaths']}; {steps}")


def show_blizzard(trace: Trace) -> None:
    print("RING BLIZZARD")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    blizzard = RingBlizzard(trace, start)
    if not blizzard.casts:
        print("  no Sif Blizzard in phase 2")
        return
    total = {"covered": collections.Counter(), "in_zone": collections.Counter(),
             "stays": collections.defaultdict(list), "ticks": collections.Counter(),
             "damage": collections.Counter(), "steps": 0, "onto_path": 0, "overrun": 0, "deaths": 0,
             "stepped_ms": 0, "out_ms": 0, "bridged_ms": 0, "walks": [], "walk_ticks": 0, "leads": [],
             "crossing_ticks": 0}
    for index, cast in enumerate(blizzard.casts, 1):
        read = blizzard.read(cast)
        label = (f"blizzard {index} +{(cast['begin'] - start) / 1000.0:.1f}..+{(cast['end'] - start) / 1000.0:.1f} s")
        print(f"  {ring_blizzard_line(blizzard, label, read)}")
        for key in ("covered", "in_zone", "ticks", "damage"):
            total[key].update(read[key])
        for guid, stays in read["stays"].items():
            total["stays"][guid] += stays
        for key in ("steps", "onto_path", "overrun", "deaths", "stepped_ms", "out_ms", "bridged_ms", "walk_ticks",
                    "crossing_ticks"):
            total[key] += read[key]
        total["walks"] += read["walks"]
        total["leads"] += read["leads"]
    stays = [stay / 1000.0 for values in total["stays"].values() for stay in values]
    print(f"  all: ring melee in a zone {sum(total['in_zone'].values()) / 1000.0:.1f} bot-s, stays p50 "
          f"{yd(quantile(stays, .5))} max {yd(max(stays) if stays else None)} s, "
          f"{sum(total['ticks'].values())} ticks {sum(total['damage'].values()) // 1000}k, deaths {total['deaths']}"
          + (f"; steps {total['steps']} ({step_points(total)}), stepped {total['stepped_ms'] / 1000.0:.1f} bot-s, "
             f"out of reach {total['out_ms'] / 1000.0:.1f}, in another slot's jump "
             f"{total['bridged_ms'] / 1000.0:.1f}; walk back p50 {yd(quantile(total['walks'], .5))} max "
             f"{yd(max(total['walks']) if total['walks'] else None)} s, {total['walk_ticks']} ticks on the way"
             if blizzard.probed else ""))


class ChainBridges:
    def __init__(self, trace: Trace, start: int):
        self.trace = trace
        self.start = start
        self.tanks = tanks_of(trace)
        self.casts = chain_casts(trace, start, set(trace.roles))
        self.slots = collections.defaultdict(list)
        self.solved = collections.defaultdict(list)
        for note in notes(trace, "thorim.ringspot"):
            if found := RINGSPOT.match(str(note.get("txt"))):
                self.slots[note.get("g")].append((note["t"], int(found.group(1))))
            if found := RINGSPOT_SOLVED.match(str(note.get("txt"))):
                self.solved[int(found.group(1))].append((note["t"], int(found.group(3))))
        self.steps = collections.defaultdict(list)
        for note in notes(trace, "thorim.ringstep"):
            self.steps[note.get("g")].append((note["t"], str(note.get("txt")) == "1"))
        self.lust = collections.defaultdict(list)
        for rec in trace.of("aura"):
            if rec.get("sp") not in LUST:
                continue
            spans = self.lust[rec.get("d")]
            if not rec.get("r"):
                spans.append((rec["t"], rec["t"] + (rec.get("dur") or LUST_MS)))
            elif spans and spans[-1][1] > rec["t"]:
                spans[-1] = (spans[-1][0], rec["t"])
        self.died = collections.defaultdict(list)
        for death in combat_deaths(trace):
            if blow_spell(death) in CHAIN_LIGHTNING:
                self.died[death["g"]].append(death["t"])

    def group(self, guid, when: int) -> tuple[str, bool]:
        if guid in self.tanks:
            return "tank", False
        slot = RingBlizzard._latest(self.slots.get(guid, []), when)
        if slot is None:
            return "camp", False
        step = RingBlizzard._latest(self.steps.get(guid, []), when)
        return f"slot {slot[1]}", bool(step and (step[1] or when - step[0] <= CHAIN_STEP_BACK_MS))

    def solved_gap(self, when: int) -> float | None:
        bearings = [found[1] for rows in self.solved.values()
                    if (found := RingBlizzard._latest(rows, when)) is not None]
        gaps = [angle_off(math.radians(first), math.radians(second))
                for index, first in enumerate(bearings) for second in bearings[index + 1:]]
        return min(gaps) if gaps else None

    def lusted(self, guid, when: int) -> bool:
        return any(begin <= when <= end for begin, end in self.lust.get(guid, []))

    def gap(self, first, second, when: int):
        a = at(self.trace, first, when, NEAREST, CHAIN_POSITION_MS)
        b = at(self.trace, second, when, NEAREST, CHAIN_POSITION_MS)
        return dist2(a, b) if a and b else None

    def read(self, cast: list[dict]) -> list[dict]:
        segments: list[dict] = []
        for rec in cast:
            guid, when = rec["d"], rec["t"]
            group, stepped = self.group(guid, when)
            dead = any(when <= t <= when + CHAIN_DEATH_MS for t in self.died.get(guid, []))
            if not segments or segments[-1]["group"] != group:
                previous = segments[-1] if segments else None
                segments.append({
                    "group": group, "hits": 0, "stepped": False, "dead": 0,
                    "from": previous["group"] if previous else None,
                    "gap": self.gap(previous["last"], guid, when) if previous else None,
                    "lust": bool(previous) and self.lusted(previous["last"], when) and self.lusted(guid, when)})
            segment = segments[-1]
            segment["hits"] += 1
            segment["stepped"] |= stepped
            segment["dead"] += dead
            segment["last"] = guid
        return segments


def group_kind(group: str) -> str:
    return "slot" if group.startswith("slot") else group


def crossing_kind(segments: list[dict], index: int) -> str:
    return f"{group_kind(segments[index]['from'])} to {group_kind(segments[index]['group'])}"


def segment_text(segment: dict) -> str:
    name = segment["group"] + (" stepped" if segment["stepped"] else "")
    text = f"{name} x{segment['hits']}" + (f" {segment['dead']} dead" if segment["dead"] else "")
    if segment["from"] is None:
        return text
    gap = "?" if segment["gap"] is None else f"{segment['gap']:.1f}"
    return f"{gap} yd{' (lust)' if segment['lust'] else ''} to {text}"


def show_chains(trace: Trace) -> None:
    print("CHAIN LIGHTNING")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    bridges = ChainBridges(trace, start)
    if not bridges.casts:
        print("  no Chain Lightning on a player")
        return
    first_tank = next((death["t"] for death in combat_deaths(trace)
                       if death["t"] >= start and death["g"] in bridges.tanks), None)
    crossings = collections.Counter()
    stepped_crossings = collections.Counter()
    deaths = collections.Counter()
    stepped_deaths = collections.Counter()
    early = 0
    close = collections.Counter()
    for cast in bridges.casts:
        segments = bridges.read(cast)
        dead = sum(segment["dead"] for segment in segments)
        early += dead if first_tank is None or cast[0]["t"] < first_tank else 0
        gap = bridges.solved_gap(cast[0]["t"])
        if gap is not None and gap < SLOT_SEPARATION_DEG - 1.0:
            close["casts"] += 1
            close["slot to slot"] += sum(1 for index in range(1, len(segments))
                                         if crossing_kind(segments, index) == "slot to slot")
        print(f"  +{(cast[0]['t'] - start) / 1000.0:.1f} s: {len(cast)} hit{'' if len(cast) == 1 else 's'}, "
              f"{dead} dead; "
              + ", ".join(segment_text(segment) for segment in segments))
        deaths["in the seed's group"] += segments[0]["dead"]
        for index in range(1, len(segments)):
            kind = crossing_kind(segments, index)
            crossings[kind] += 1
            deaths[f"after {kind}"] += segments[index]["dead"]
            if segments[index]["stepped"] or segments[index - 1]["stepped"]:
                stepped_crossings[kind] += 1
                stepped_deaths[kind] += segments[index]["dead"]
    hits = sum(len(cast) for cast in bridges.casts)

    def counted(counter: collections.Counter) -> str:
        return ", ".join(f"{name} {n}" for name, n in counter.most_common() if n) or "none"

    print(f"  all: casts {len(bridges.casts)}, hits {hits}, deaths {sum(deaths.values())}, {early} before the first "
          f"tank death ({counted(deaths)}; through a stepped slot: {counted(stepped_deaths)}); crossings "
          f"{counted(crossings)}; through a stepped slot: {counted(stepped_crossings)}; casts with two slots solved "
          f"under {SLOT_SEPARATION_DEG:.0f} deg apart {close['casts']} (slot to slot crossings {close['slot to slot']})")


def cone_casts(trace: Trace, start: int) -> list[int]:
    stamps = ([rec["t"] for rec in trace.of("cast") if rec.get("sp") == LIGHTNING_CHARGE and rec["t"] >= start]
              or [rec["t"] for rec in trace.of("dmg") if rec.get("sp") == LIGHTNING_CHARGE and rec["t"] >= start])
    casts: list[int] = []
    for when in stamps:
        if not casts or when - casts[-1] > CAST_GAP_MS:
            casts.append(when)
    return casts


def lit_orbs(trace: Trace, start: int) -> list[int]:
    lit: list[int] = []
    dark = True
    for note in notes(trace, "thorim.lightningorb"):
        was_dark, dark = dark, str(note.get("txt")) in ("", "0")
        if note["t"] >= start and was_dark and not dark:
            lit.append(note["t"])
    return lit


class ShelterWalks:
    def __init__(self, trace: Trace, start: int):
        self.trace = trace
        self.start = start
        self.camp = {note.get("g") for note in notes(trace, "thorim.rangedslot")}
        self.boss = thorim_guid(trace)
        self.shelters = [note for note in notes(trace, "thorim.shelter") if " orb " in str(note.get("txt"))]
        self.moves = [rec for rec in trace.of("move") if rec.get("by") == RING_MOVER and "x" in rec]
        self.hits = [rec for rec in trace.of("dmg") if rec.get("sp") == LIGHTNING_CHARGE]
        self.slows = [rec for rec in trace.of("aura") if rec.get("sp") in SLOWS and not rec.get("r")]
        self.deaths = [death for death in combat_deaths(trace) if blow_spell(death) == LIGHTNING_CHARGE]
        self.spots = camp_spot_moves(trace)

    def read(self, lit: int, cast: int) -> dict:
        walkers: dict = {}
        for note in self.shelters:
            if lit - SHELTER_LEAD_MS <= note["t"] <= cast:
                text = str(note.get("txt"))
                walker = walkers.setdefault(note.get("g"), {"step": False, "exit": False, "row": None})
                walker["step"] |= text.endswith(SHELTER_STEPS)
                walker["exit"] |= text.endswith(" exit")
                if walker["row"] is None:
                    walker["row"] = next((spot for when, _, spot in reversed(self.spots.get(note.get("g"), []))
                                          if when <= note["t"]), None)
        hit = {rec["d"] for rec in self.hits if abs(rec["t"] - cast) <= CAST_GAP_MS}
        dead = {death["g"] for death in self.deaths if abs(death["t"] - cast) <= CHAIN_DEATH_MS}
        orb = lit_orb_spot(self.trace, lit)
        boss = at(self.trace, self.boss, lit, NEAREST, CHAIN_POSITION_MS)
        for guid, walker in walkers.items():
            heading = [rec for rec in self.moves if rec.get("g") == guid and lit - SHELTER_LEAD_MS <= rec["t"] <= cast]
            row = walker["row"]
            walker["row_in_cone"] = bool(row and orb and boss and
                                         angle_off(bearing(boss, row), bearing(boss, orb)) <= CAMP_CONE_HALF)
            begin = at(self.trace, guid, lit, NEAREST, CHAIN_POSITION_MS)
            end = at(self.trace, guid, cast, NEAREST, CHAIN_POSITION_MS)
            target = (heading[-1]["x"], heading[-1]["y"]) if heading else None
            walker["walk"] = dist2(begin, target) if begin and target else None
            walker["left"] = dist2(end, target) if end and target else None
            walker["hit"] = guid in hit
            walker["dead"] = guid in dead
            walker["slowed"] = sorted({SLOWS[rec["sp"]] for rec in self.slows
                                       if rec.get("d") == guid and lit - SLOW_LOOK_MS <= rec["t"] <= cast})
        return {"walkers": walkers, "off_walk": sorted(guid for guid in hit if guid in self.camp and guid not in walkers),
                "dead_off_walk": sum(1 for guid in dead if guid in self.camp and guid not in walkers)}


def shelter_walk_text(trace: Trace, guid, walker: dict) -> str:
    there = walker["left"] is not None and walker["left"] <= SHELTER_ARRIVED
    where = "there" if there else f"short {yd(walker['left'])}"
    kind = "exit" if walker["exit"] else "step" if walker["step"] else "row"
    return (f"{trace.name(guid)} {kind} {yd(walker['walk'])} yd {where}"
            + (f" slowed {', '.join(walker['slowed'])}" if walker["slowed"] else "")
            + (" dead" if walker["dead"] else ""))


def cone_windows(trace: Trace, start: int) -> list[tuple[int, int]]:
    casts = cone_casts(trace, start)
    windows: list[tuple[int, int]] = []
    for when in lit_orbs(trace, start):
        cast = next((t for t in casts if CONE_LEAD_MS[0] <= t - when <= CONE_LEAD_MS[1]), None)
        if cast is not None:
            windows.append((when, cast))
    return windows


def walk_areas(trace: Trace) -> list[Area]:
    """Each Lightning Charge cone, which the shared grounds do not know."""
    start = phase2_start(trace)
    areas = []
    for lit, cast in cone_windows(trace, start) if start is not None else []:
        boss, orb = at(trace, thorim_guid(trace), cast, NEAREST), lit_orb_spot(trace, lit)
        if boss and orb:
            areas.append(cone("Lightning Charge", cast, boss, bearing(boss, orb), CONE_YD, 2 * CONE_HALF))
    return areas


def first_tank_death(trace: Trace, start: int) -> int | None:
    return next((death["t"] for death in combat_deaths(trace)
                 if death["t"] >= start and death["g"] in tanks_of(trace)), None)


def show_shelters(trace: Trace) -> None:
    print("CAMP SHELTERS")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    if not lit_orbs(trace, start):
        print("  no thorim.lightningorb probe or no lit orb in phase 2")
        return
    walks = ShelterWalks(trace, start)
    first_tank = first_tank_death(trace, start)
    total = collections.Counter()
    for when, cast in cone_windows(trace, start):
        read = walks.read(when, cast)
        walkers = read["walkers"]
        there = sum(1 for walker in walkers.values()
                    if walker["left"] is not None and walker["left"] <= SHELTER_ARRIVED)
        hit = [guid for guid, walker in walkers.items() if walker["hit"]]
        in_cone = [walker for walker in walkers.values() if walker["row_in_cone"]]
        early = first_tank is None or cast < first_tank
        counts = {"walks": len(walkers), "steps": sum(walker["step"] for walker in walkers.values()), "there": there,
                  "hit": len(hit), "dead": sum(walker["dead"] for walker in walkers.values()),
                  "slowed hit": sum(1 for guid in hit if walkers[guid]["slowed"]),
                  "off a walk": len(read["off_walk"]), "dead off a walk": read["dead_off_walk"],
                  "rows in cone": len(in_cone), "rows in cone stepped": sum(walker["step"] for walker in in_cone),
                  "rows in cone hit": sum(walker["hit"] for walker in in_cone),
                  "rows in cone dead": sum(walker["dead"] for walker in in_cone),
                  "exits": sum(walker["exit"] for walker in walkers.values()),
                  "exits hit": sum(walker["exit"] and walker["hit"] for walker in walkers.values()),
                  "exits dead": sum(walker["exit"] and walker["dead"] for walker in walkers.values())}
        for key, n in counts.items():
            total[key] += n
            if early:
                total["early " + key] += n
        cone_text = (f"; rows in the live cone {len(in_cone)} (stepped {counts['rows in cone stepped']}, hit "
                     f"{counts['rows in cone hit']})" if in_cone else "")
        cone_text += (f"; cone exits {counts['exits']} (hit {counts['exits hit']})" if counts["exits"] else "")
        print(f"  +{(when - start) / 1000.0:.1f} s: walks {counts['walks']} (steps {counts['steps']}), there "
              f"{there}, hit {counts['hit']}, dead {counts['dead']}; camp hit off a walk {counts['off a walk']}"
              + cone_text + "".join(f"; {shelter_walk_text(trace, guid, walkers[guid])}" for guid in hit))
    print(f"  all: walks {total['walks']} (steps {total['steps']}), there {total['there']}, hit {total['hit']} "
          f"({total['slowed hit']} slowed), dead {total['dead']}; camp hit off a walk {total['off a walk']}, dead "
          f"{total['dead off a walk']}; rows in the live cone {total['rows in cone']} (stepped "
          f"{total['rows in cone stepped']}, hit {total['rows in cone hit']}, dead {total['rows in cone dead']}); "
          f"before the first tank death walks {total['early walks']} (steps {total['early steps']}), hit "
          f"{total['early hit']}, dead {total['early dead']}; cone exits {total['exits']} (hit {total['exits hit']}, "
          f"dead {total['exits dead']}; before the first tank death {total['early exits']}, hit "
          f"{total['early exits hit']}, dead {total['early exits dead']})")


def aura_spans(trace: Trace, spells, guids) -> dict:
    spans: dict = collections.defaultdict(list)
    opened: dict = {}
    for rec in trace.of("aura"):
        if rec.get("sp") not in spells or rec.get("d") not in guids:
            continue
        key = (rec["d"], rec["sp"])
        if rec.get("r"):
            begun = opened.pop(key, None)
            if begun is not None:
                spans[rec["d"]].append((begun[0], rec["t"]))
        elif key not in opened:
            opened[key] = (rec["t"], rec.get("dur") or 0)
    for (guid, _), (begin, duration) in opened.items():
        spans[guid].append((begin, begin + duration if duration > 0 else None))
    return spans


def covered(spans, when: int) -> bool:
    return any(begin <= when and (end is None or when < end) for begin, end in spans)


class SlowDispels:
    def __init__(self, trace: Trace):
        self.trace = trace
        self.boss = thorim_guid(trace)
        self.camp = {note.get("g") for note in notes(trace, "thorim.rangedslot")}
        self.slows = aura_spans(trace, SIF_SLOWS, self.camp)
        self.roots = aura_spans(trace, FROST_NOVA, self.camp)
        self.lifted = [rec for rec in trace.of("aura") if rec.get("sp") in SIF_SLOWS and rec.get("r")]
        self.dispels = [{"t": note["t"], "healer": note.get("g"), "walker": int(note["txt"])}
                        for note in notes(trace, SLOW_DISPEL) if str(note.get("txt")).isdigit()]
        self.samples = track(trace, self.camp, ("t", "x", "y", "hp"))
        self.hits = [rec for rec in trace.of("dmg") if rec.get("sp") == LIGHTNING_CHARGE]
        self.deaths = [death for death in combat_deaths(trace) if blow_spell(death) == LIGHTNING_CHARGE]

    def slowed_in_cone(self, lit: int, cast: int) -> dict:
        orb = lit_orb_spot(self.trace, lit)
        if not orb:
            return {}
        until = min(cast, lit + CONE_WARNING_MS)
        found: dict = {}
        for guid, rows in self.samples.items():
            for when, x, y, hp in rows:
                if when < lit or when > until or hp <= 0:
                    continue
                boss = at(self.trace, self.boss, when, NEAREST, CHAIN_POSITION_MS)
                if (boss and angle_off(bearing(boss, (x, y)), bearing(boss, orb)) <= CAMP_CONE_HALF
                        and covered(self.slows.get(guid, ()), when) and not covered(self.roots.get(guid, ()), when)):
                    found[guid] = when
                    break
        return found

    def read(self, lit: int, cast: int) -> dict:
        slowed = self.slowed_in_cone(lit, cast)
        hit = {rec["d"] for rec in self.hits if abs(rec["t"] - cast) <= CAST_GAP_MS}
        dead = {death["g"] for death in self.deaths if abs(death["t"] - cast) <= CHAIN_DEATH_MS}
        dispels = []
        for dispel in self.dispels:
            if not lit <= dispel["t"] <= cast:
                continue
            took = any(rec.get("d") == dispel["walker"] and 0 <= rec["t"] - dispel["t"] <= DISPEL_TOOK_MS
                       for rec in self.lifted)
            dispels.append(dict(dispel, took=took, after=dispel["t"] - lit, slowed=dispel["walker"] in slowed,
                                hit=dispel["walker"] in hit, dead=dispel["walker"] in dead))
        freed = {dispel["walker"] for dispel in dispels}
        return {"slowed": slowed, "dispels": dispels,
                "hit": {guid for guid in slowed if guid in hit}, "dead": {guid for guid in slowed if guid in dead},
                "freed hit": {guid for guid in freed if guid in hit}, "freed dead": {guid for guid in freed if guid in dead}}


def slow_dispel_text(trace: Trace, dispel: dict) -> str:
    return (f"{trace.name(dispel['walker'])} by {trace.name(dispel['healer'])} +{dispel['after'] / 1000.0:.1f} s"
            + ("" if dispel["took"] else " slow kept") + ("" if dispel["slowed"] else " off the slowed")
            + (" dead" if dispel["dead"] else " hit" if dispel["hit"] else ""))


def show_slowdispel(trace: Trace) -> None:
    print("SIF SLOW DISPELS")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    if not lit_orbs(trace, start):
        print("  no thorim.lightningorb probe or no lit orb in phase 2")
        return
    reader = SlowDispels(trace)
    first_tank = first_tank_death(trace, start)
    total = collections.Counter()
    delays: list[int] = []
    for when, cast in cone_windows(trace, start):
        read = reader.read(when, cast)
        dispels = read["dispels"]
        counts = {"orbs": 1, "slowed": len(read["slowed"]), "dispels": len(dispels),
                  "took": sum(dispel["took"] for dispel in dispels),
                  "off": sum(not dispel["slowed"] for dispel in dispels),
                  "hit": len(read["hit"]), "dead": len(read["dead"]),
                  "freed hit": len(read["freed hit"]), "freed dead": len(read["freed dead"])}
        delays += [dispel["after"] for dispel in dispels]
        early = first_tank is None or cast < first_tank
        for key, n in counts.items():
            total[key] += n
            if early:
                total["early " + key] += n
        if counts["slowed"] or dispels:
            print(f"  +{(when - start) / 1000.0:.1f} s: slowed in the cone {counts['slowed']}, dispelled "
                  f"{counts['dispels']} (took the slow {counts['took']}), hit {counts['hit']} (dispelled "
                  f"{counts['freed hit']}), dead {counts['dead']} (dispelled {counts['freed dead']})"
                  + "".join(f"; {slow_dispel_text(trace, dispel)}" for dispel in dispels))
    probe = "" if reader.dispels else f"; no {SLOW_DISPEL} probe"
    print(f"  all: orbs {total['orbs']}, slowed in the cone {total['slowed']}, dispelled {total['dispels']} (took the "
          f"slow {total['took']}, off the slowed {total['off']}, p50 +{quantile(delays, 0.5) / 1000.0 if delays else 0:.1f}"
          f" s after the lit), hit {total['hit']} (dispelled {total['freed hit']}), dead {total['dead']} (dispelled "
          f"{total['freed dead']}); before the first tank death orbs {total['early orbs']}, slowed "
          f"{total['early slowed']}, dispelled {total['early dispels']}, hit {total['early hit']} (dispelled "
          f"{total['early freed hit']}), dead {total['early dead']} (dispelled {total['early freed dead']})" + probe)


class RingCone:
    def __init__(self, trace: Trace):
        self.trace = trace
        self.boss = thorim_guid(trace)
        self.ring = {note.get("g") for note in notes(trace, "thorim.ringspot")}
        probes = notes(trace, RING_CONE_HOLD)
        self.probed = bool(probes)
        self.holds = [note for note in probes if str(note.get("txt")) == "hold"]
        self.moves = [rec for rec in trace.of("move") if rec.get("g") in self.ring]
        self.hits = [rec for rec in trace.of("dmg") if rec.get("sp") == LIGHTNING_CHARGE and rec.get("d") in self.ring]
        self.deaths = {death["g"]: death["t"] for death in combat_deaths(trace)
                       if blow_spell(death) == LIGHTNING_CHARGE}

    def read(self, lit: int, cast: int) -> dict:
        held = {note.get("g") for note in self.holds if lit - SHELTER_LEAD_MS <= note["t"] <= cast}
        boss = at(self.trace, self.boss, cast, NEAREST, CHAIN_POSITION_MS)
        hits: dict = {}
        for guid in sorted({rec["d"] for rec in self.hits if abs(rec["t"] - cast) <= CAST_GAP_MS}):
            window = [rec for rec in self.moves if rec.get("g") == guid and lit - SHELTER_LEAD_MS <= rec["t"] <= cast]
            walks = [rec for rec in window if rec.get("ok")]
            if any(rec.get("r") == "blocked" for rec in window):
                kind = "blocked"
            elif walks:
                kind = "walking"
            elif guid in held:
                kind = "held"
            else:
                kind = "standing"
            where = at(self.trace, guid, cast, NEAREST, CHAIN_POSITION_MS)
            hits[guid] = {"kind": kind, "mover": walks[-1].get("by") if walks else None,
                          "far": bool(where and boss and dist2(where, boss) > RING_REACH),
                          "dead": abs(self.deaths.get(guid, -CHAIN_DEATH_MS * 10) - cast) <= CHAIN_DEATH_MS}
        return {"held": held, "hits": hits, "crossing": self.crossing_steps(lit, cast)}

    def crossing_steps(self, lit: int, cast: int) -> set:
        orb = lit_orb_spot(self.trace, lit)
        crossing = set()
        for rec in self.moves:
            if (not orb or rec.get("by") != BLIZZARD_MOVER or not rec.get("ok") or "x" not in rec
                    or not lit <= rec["t"] <= cast):
                continue
            boss = at(self.trace, self.boss, rec["t"], NEAREST, CHAIN_POSITION_MS)
            where = at(self.trace, rec["g"], rec["t"], NEAREST, CHAIN_POSITION_MS)
            if boss and where and ring_walk_crosses_cone(where, (rec["x"], rec["y"]), boss, orb):
                crossing.add(rec["g"])
        return crossing


def ring_hit_text(trace: Trace, guid, hit: dict) -> str:
    return (f"{trace.name(guid)} {hit['kind']}" + (f" ({hit['mover']})" if hit["mover"] else "")
            + (", past reach" if hit["far"] else "") + (", dead" if hit["dead"] else ""))


def show_ringcone(trace: Trace) -> None:
    print("RING CONE")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    if not lit_orbs(trace, start):
        print("  no thorim.lightningorb probe or no lit orb in phase 2")
        return
    cone = RingCone(trace)
    first_tank = first_tank_death(trace, start)
    total = collections.Counter()
    for when, cast in cone_windows(trace, start):
        read = cone.read(when, cast)
        hits, held, crossing = read["hits"], read["held"], read["crossing"]
        dead = sum(hit["dead"] for hit in hits.values())
        held_hit = sum(1 for guid in held if guid in hits)
        crossing_hit = sum(1 for guid in crossing if guid in hits)
        early = first_tank is None or cast < first_tank
        for key, n in (("hit", len(hits)), ("dead", dead), ("held walks", len(held)), ("held walks hit", held_hit),
                       ("crossing", len(crossing)), ("crossing hit", crossing_hit),
                       ("far", sum(hit["far"] for hit in hits.values())),
                       *((kind, sum(hit["kind"] == kind for hit in hits.values())) for kind in RING_HIT_KINDS)):
            total[key] += n
            if early:
                total["early " + key] += n
        if not hits and not held and not crossing:
            continue
        held_text = f"held {len(held)} ({held_hit} hit)" if cone.probed else "held -"
        crossing_text = f"; Blizzard steps across it {len(crossing)} ({crossing_hit} hit)" if crossing else ""
        print(f"  +{(when - start) / 1000:.1f} s: ring hit {len(hits)}, dead {dead}; {held_text}{crossing_text}"
              + "".join(f"; {ring_hit_text(trace, guid, hit)}" for guid, hit in hits.items()))
    kinds = ", ".join(f"{kind} {total[kind]}" for kind in RING_HIT_KINDS)
    held_text = (f"held walks {total['held walks']}, {total['held walks hit']} hit" if cone.probed
                 else "no thorim.ringconehold probe (a build before it)")
    print(f"  all: ring hit {total['hit']} ({kinds}; past reach {total['far']}), dead {total['dead']}; {held_text}; "
          f"Blizzard steps across the lit cone {total['crossing']}, {total['crossing hit']} hit; "
          f"before the first tank death hit {total['early hit']}, dead {total['early dead']}")


def thunder_orb_index(trace: Trace, guid, when: int) -> int | None:
    where = at(trace, guid, when, NEAREST) if guid else None
    if not where:
        return None
    return next((index for index, spot in enumerate(THUNDER_ORB_SPOTS) if dist2(where, spot) <= ORB_MATCH), None)


class ChainWaits:
    def __init__(self, trace: Trace, start: int):
        self.trace = trace
        self.camp = {note.get("g") for note in notes(trace, "thorim.rangedslot")}
        self.orbs = {note["t"]: int(note["txt"]) for note in notes(trace, "thorim.lightningorb")
                     if str(note.get("txt")).isdigit() and str(note.get("txt")) != "0"}
        self.shelters = notes(trace, "thorim.shelter")
        self.walks = notes(trace, CAMP_CHAIN_WAIT)
        self.chains = chain_casts(trace, start, set(trace.roles))
        self.cones = [rec for rec in trace.of("dmg") if rec.get("sp") == LIGHTNING_CHARGE]
        self.deaths = [(death["g"], death["t"], blow_spell(death)) for death in combat_deaths(trace)]

    def orb_of(self, lit: int) -> int | None:
        index = thunder_orb_index(self.trace, self.orbs.get(lit), lit)
        if index is not None:
            return index
        for note in self.shelters:
            if lit - SHELTER_LEAD_MS <= note["t"] <= lit + WAIT_LOOK_MS:
                if found := SHELTER_ORB.match(str(note.get("txt"))):
                    return int(found.group(1))
        return None

    def died(self, guid, when: int, spells) -> bool:
        return any(g == guid and spell in spells and abs(t - when) <= CHAIN_DEATH_MS for g, t, spell in self.deaths)

    def read(self, lit: int) -> dict:
        waits: dict = {}
        for note in self.shelters:
            if not lit - SHELTER_LEAD_MS <= note["t"] <= lit + WAIT_LOOK_MS:
                continue
            text = str(note.get("txt"))
            if text.endswith(" wait"):
                waits.setdefault(note["g"], {"from": note["t"], "until": None, "step": False})
            elif note["g"] in waits and waits[note["g"]]["until"] is None:
                waits[note["g"]].update(until=note["t"], step=text.endswith(SHELTER_STEPS))
        chain = next((cast for cast in self.chains if CHAIN_LOOK_MS[0] <= cast[0]["t"] - lit <= CHAIN_LOOK_MS[1]),
                     [])
        land = chain[0]["t"] if chain else None
        hops = [index + 1 for index, rec in enumerate(chain) if rec["d"] in self.camp]
        step_walks = {note["g"] for note in self.walks
                      if lit - SHELTER_LEAD_MS <= note["t"] <= lit + WAIT_LOOK_MS and note.get("txt") == "wait step"}
        out = {"waits": waits, "camp_hops": hops,
               "camp_dead": sum(self.died(rec["d"], rec["t"], CHAIN_LIGHTNING) for rec in chain if rec["d"] in self.camp),
               "landed": 0, "standing": 0, "walking": 0, "chain_dead": 0, "cone_hit": 0, "cone_dead": 0, "steps": 0,
               "step_walks": sum(1 for guid in waits if guid in step_walks), "lengths": []}
        hit_at = {rec["d"]: rec["t"] for rec in chain}
        for guid, wait in waits.items():
            until = wait["until"]
            if until is not None:
                out["lengths"].append(until - wait["from"])
            out["landed"] += land is not None and wait["from"] <= land and (until is None or
                                                                             land <= until + RELEASE_SLACK_MS)
            if guid in hit_at:
                out["standing" if until is None or hit_at[guid] <= until else "walking"] += 1
                out["chain_dead"] += self.died(guid, hit_at[guid], CHAIN_LIGHTNING)
            cone = next((rec["t"] for rec in self.cones
                         if rec["d"] == guid and CONE_LEAD_MS[0] <= rec["t"] - lit <= CONE_LEAD_MS[1]), None)
            if cone is not None:
                out["cone_hit"] += 1
                out["cone_dead"] += self.died(guid, cone, (LIGHTNING_CHARGE,))
            out["steps"] += wait["step"]
        return out


def show_chainwait(trace: Trace) -> None:
    print("CHAIN WAITS")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    lits = lit_orbs(trace, start)
    if not lits:
        print("  no thorim.lightningorb probe or no lit orb in phase 2")
        return
    waits = ChainWaits(trace, start)
    first_tank = first_tank_death(trace, start)
    total = collections.Counter()
    by_orb: dict[int, collections.Counter] = collections.defaultdict(collections.Counter)
    lengths: list[int] = []
    for lit in lits:
        orb = waits.orb_of(lit)
        if orb not in CHAIN_WAIT_ORBS:
            continue
        read = waits.read(lit)
        n = len(read["waits"])
        early = first_tank is None or lit < first_tank
        lengths += read["lengths"]
        for key, value in (("lit", 1), ("bridged", len(read["camp_hops"]) >= CAMP_CHAIN_BRIDGE),
                           ("camp dead", read["camp_dead"]), ("waits", n), ("landed", read["landed"]),
                           ("standing", read["standing"]), ("walking", read["walking"]),
                           ("chain dead", read["chain_dead"]), ("cone hit", read["cone_hit"]),
                           ("cone dead", read["cone_dead"]), ("steps", read["steps"]),
                           ("step walks", read["step_walks"])):
            total[key] += value
            by_orb[orb][key] += value
            if early:
                total["early " + key] += value
                by_orb[orb]["early " + key] += value
        if not n and not read["camp_hops"]:
            continue
        hops = ", ".join(str(hop) for hop in read["camp_hops"]) or "-"
        guarded = f", guarding a cone step {read['step_walks']}" if waits.walks else ""
        waited = (f" (released by the landing {read['landed']}, by the cap {n - read['landed']}); waiters hit by the "
                  f"chain standing {read['standing']} / walking {read['walking']}, dead {read['chain_dead']}; by the "
                  f"cone {read['cone_hit']}, dead {read['cone_dead']}; steps {read['steps']}{guarded}") if n else ""
        print(f"  +{(lit - start) / 1000.0:.1f} s orb {orb}: chain camp hops {hops}, {read['camp_dead']} dead; "
              f"waits {n}{waited}")
    step_walks = str(total["step walks"]) if waits.walks else f"- (no {CAMP_CHAIN_WAIT} probe, a build before it)"
    print(f"  all: orbs 0-2 lit {total['lit']}, chains with {CAMP_CHAIN_BRIDGE}+ camp hits {total['bridged']}, camp "
          f"chain deaths {total['camp dead']} ({total['early camp dead']} before the first tank death); waits "
          f"{total['waits']} (released by the landing {total['landed']}, by the cap "
          f"{total['waits'] - total['landed']}), wait p50 {yd(quantile([v / 1000.0 for v in lengths], .5))} max "
          f"{yd(max(lengths) / 1000.0 if lengths else None)} s; waiters hit by the chain standing {total['standing']} / "
          f"walking {total['walking']}, dead {total['chain dead']}; by the cone {total['cone hit']}, dead "
          f"{total['cone dead']} ({total['early cone dead']} before the first tank death); steps after a wait "
          f"{total['steps']}; waits guarding a cone step {step_walks}")
    for orb, counts in sorted(by_orb.items()):
        print(f"  orb {orb}: lit {counts['lit']}, camp chain deaths {counts['camp dead']} ({counts['early camp dead']} "
              f"before the first tank death); waits {counts['waits']} ({counts['early waits']} before it); waiters hit "
              f"by the chain standing {counts['standing']} / walking {counts['walking']}, dead {counts['chain dead']}; "
              f"by the cone {counts['cone hit']}, dead {counts['cone dead']} ({counts['early cone dead']} before it)")


class RingChainWaits:
    def __init__(self, trace: Trace, start: int):
        probes = notes(trace, RING_CHAIN_WAIT)
        self.probed = bool(probes)
        self.spans: list[tuple] = []
        opened: dict = {}
        for note in probes:
            text = str(note.get("txt"))
            if text.startswith("wait"):
                opened.setdefault(note.get("g"), (note["t"], text.split()[-1]))
            elif note.get("g") in opened:
                begin, kind = opened.pop(note.get("g"))
                self.spans.append((note.get("g"), begin, note["t"], kind))
        self.spans += [(guid, begin, None, kind) for guid, (begin, kind) in opened.items()]
        self.chains = chain_casts(trace, start, set(trace.roles))
        self.cones = [rec for rec in trace.of("dmg") if rec.get("sp") == LIGHTNING_CHARGE]
        self.deaths = [(death["g"], death["t"], blow_spell(death)) for death in combat_deaths(trace)]

    def died(self, guid, when: int, spells) -> bool:
        return any(g == guid and spell in spells and abs(t - when) <= CHAIN_DEATH_MS for g, t, spell in self.deaths)

    def read(self, lit: int) -> dict:
        spans = [span for span in self.spans if lit - SHELTER_LEAD_MS <= span[1] <= lit + WAIT_LOOK_MS]
        chain = next((cast for cast in self.chains if CHAIN_LOOK_MS[0] <= cast[0]["t"] - lit <= CHAIN_LOOK_MS[1]),
                     [])
        land = chain[0]["t"] if chain else None
        hit_at = {rec["d"]: rec["t"] for rec in chain}
        out = collections.Counter(waits=len(spans))
        lengths = []
        for guid, begin, end, kind in spans:
            out[kind] += 1
            if end is not None:
                lengths.append(end - begin)
            out["landed"] += land is not None and begin <= land and (end is None or land <= end + RELEASE_SLACK_MS)
            if guid in hit_at:
                out["standing" if end is None or hit_at[guid] <= end else "walking"] += 1
                out["chain dead"] += self.died(guid, hit_at[guid], CHAIN_LIGHTNING)
            cone = next((rec["t"] for rec in self.cones
                         if rec["d"] == guid and CONE_LEAD_MS[0] <= rec["t"] - lit <= CONE_LEAD_MS[1]), None)
            if cone is not None:
                out["cone hit"] += 1
                out["cone dead"] += self.died(guid, cone, (LIGHTNING_CHARGE,))
        return {"counts": out, "lengths": lengths}


def ring_wait_counts(counts: collections.Counter) -> str:
    return (f"walk {counts['walk']}, step {counts['step']}; released by the landing {counts['landed']}, by the cap "
            f"{counts['waits'] - counts['landed']}")


def show_ringwait(trace: Trace) -> None:
    print("RING CHAIN WAITS")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    lits = lit_orbs(trace, start)
    if not lits:
        print("  no thorim.lightningorb probe or no lit orb in phase 2")
        return
    waits = RingChainWaits(trace, start)
    if not waits.probed:
        print(f"  no {RING_CHAIN_WAIT} probe (a build before it)")
        return
    first_tank = first_tank_death(trace, start)
    total = collections.Counter()
    lengths: list[int] = []
    for lit in lits:
        read = waits.read(lit)
        counts = read["counts"]
        early = first_tank is None or lit < first_tank
        lengths += read["lengths"]
        total["lit"] += 1
        total["with a wait"] += bool(counts["waits"])
        for key, value in counts.items():
            total[key] += value
            if early:
                total["early " + key] += value
        if not counts["waits"]:
            continue
        print(f"  +{(lit - start) / 1000.0:.1f} s: waits {counts['waits']} ({ring_wait_counts(counts)}); waiters hit "
              f"by the chain standing {counts['standing']} / walking {counts['walking']}, dead {counts['chain dead']}; "
              f"by the cone {counts['cone hit']}, dead {counts['cone dead']}")
    seconds = [value / 1000.0 for value in lengths]
    print(f"  all: lit orbs {total['lit']}, with a wait {total['with a wait']}; waits {total['waits']} "
          f"({ring_wait_counts(total)}), wait p50 {yd(quantile(seconds, .5))} max {yd(max(seconds, default=None))} s; "
          f"waiters hit by the chain standing {total['standing']} / walking {total['walking']}, dead "
          f"{total['chain dead']} ({total['early chain dead']} before the first tank death); by the cone "
          f"{total['cone hit']}, dead {total['cone dead']} ({total['early cone dead']} before the first tank death)")


def chain_timing(trace: Trace, start: int) -> dict:
    boss = thorim_guid(trace)
    casts = sorted(rec["t"] for rec in trace.of("cast")
                   if rec.get("sp") in CHAIN_LIGHTNING and rec.get("s") == boss and rec["t"] >= start)
    landings = [cast[0]["t"] for cast in chain_casts(trace, start, set(trace.roles))]
    first_tank = first_tank_death(trace, start)
    deaths = [death["t"] for death in combat_deaths(trace) if blow_spell(death) in CHAIN_LIGHTNING
              and death["t"] >= start and (first_tank is None or death["t"] <= first_tank)]
    read = {"lits": 0, "uncast": 0, "starts": [], "landings": [], "bands": collections.Counter(), "late dead": 0,
            "early dead": 0, "drift": []}
    for lit in lit_orbs(trace, start):
        read["lits"] += 1
        cast = next((t for t in casts if CHAIN_CAST_LOOK_MS[0] <= t - lit <= CHAIN_CAST_LOOK_MS[1]), None)
        land = next((t for t in landings if CHAIN_CAST_LOOK_MS[0] <= t - lit <= CHAIN_LAND_LOOK_MS), None)
        if land is not None:
            read["landings"].append(land - lit)
        if cast is None:
            read["uncast"] += 1
            continue
        delay = cast - lit
        read["starts"].append(delay)
        band = next(label for limit, label in CHAIN_START_BANDS if limit is None or delay <= limit)
        read["bands"][band] += 1
        dead = sum(1 for t in deaths if 0 <= t - cast <= CHAIN_KILL_LOOK_MS)
        read["early dead"] += dead
        read["late dead"] += dead if delay > CHAIN_WAIT_CAP_MS else 0
    for before, after in zip(casts, casts[1:]):
        cycles = round((after - before) / CHAIN_PERIOD_MS)
        if cycles >= 1:
            read["drift"].append(after - before - cycles * CHAIN_PERIOD_MS)
    return read


def show_chaintiming(trace: Trace) -> None:
    print("CHAIN TIMING")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    if not lit_orbs(trace, start):
        print("  no thorim.lightningorb probe or no lit orb in phase 2")
        return
    read = chain_timing(trace, start)

    def seconds(values: list[int]) -> str:
        values = [value / 1000.0 for value in values]
        return (f"p50 {yd(quantile(values, .5))} p90 {yd(quantile(values, .9))} max "
                f"{yd(max(values, default=None))} s")

    bands = ", ".join(f"{label} {read['bands'][label]}" for _, label in CHAIN_START_BANDS)
    print(f"  lit orbs {read['lits']}, with a cast {len(read['starts'])}, without {read['uncast']}; cast start after "
          f"the lit {seconds(read['starts'])}, landing {seconds(read['landings'])}")
    print(f"  starts {bands}; chain deaths before the first tank death {read['early dead']}, "
          f"{read['late dead']} in casts started past {CHAIN_WAIT_CAP_MS / 1000.0:.1f} s")
    drift = [value / 1000.0 for value in read["drift"]]
    print(f"  each cast past a whole {CHAIN_PERIOD_MS // 1000} s cycle after the one before: p50 "
          f"{yd(quantile(drift, .5))} p90 {yd(quantile(drift, .9))} max {yd(max(drift, default=None))} s over "
          f"{len(drift)} gaps")


class CampReactions:
    def __init__(self, trace: Trace, start: int):
        self.camp = {note.get("g") for note in notes(trace, "thorim.rangedslot")}
        self.shelters = [note for note in notes(trace, "thorim.shelter") if " orb " in str(note.get("txt"))]
        self.breaks = notes(trace, CAST_BREAK)
        self.moves = [rec for rec in trace.of("move") if rec.get("g") in self.camp and "x" in rec and rec["t"] >= start]
        self.hits = [rec for rec in trace.of("dmg") if rec.get("sp") == LIGHTNING_CHARGE]
        self.deaths = [death for death in combat_deaths(trace) if blow_spell(death) == LIGHTNING_CHARGE]

    def refused(self, lit: int, cast: int) -> set:
        last: dict = {}
        out = set()
        for rec in self.moves:
            if rec["t"] > cast:
                break
            guid = rec.get("g")
            if rec.get("ok"):
                last[guid] = rec
            elif (rec["t"] >= lit - SHELTER_LEAD_MS and rec.get("by") == RING_MOVER and rec.get("r") == "wait"
                  and guid in last and dist2((rec["x"], rec["y"]), (last[guid]["x"], last[guid]["y"])) >= STALL_GAP):
                out.add(guid)
        return out

    def read(self, lit: int, cast: int) -> dict:
        reactions: dict = {}
        for note in self.shelters:
            if lit - SHELTER_LEAD_MS <= note["t"] <= cast:
                reactions.setdefault(note.get("g"), note["t"] - lit)
        walkers = set(reactions)
        return {"reactions": reactions, "late": {guid for guid, ms in reactions.items() if ms > REACT_LATE_MS},
                "hit": walkers & {rec["d"] for rec in self.hits if abs(rec["t"] - cast) <= CAST_GAP_MS},
                "dead": walkers & {death["g"] for death in self.deaths if abs(death["t"] - cast) <= CHAIN_DEATH_MS},
                "breaks": [note for note in self.breaks if lit - SHELTER_LEAD_MS <= note["t"] <= cast],
                "refused": walkers & self.refused(lit, cast)}


def show_reaction(trace: Trace) -> None:
    print("CAMP REACTION")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    if not lit_orbs(trace, start):
        print("  no thorim.lightningorb probe or no lit orb in phase 2")
        return
    camp = CampReactions(trace, start)
    first_tank = first_tank_death(trace, start)
    total = collections.Counter()
    delays: list[int] = []
    spells = collections.Counter()
    for lit, cast in cone_windows(trace, start):
        read = camp.read(lit, cast)
        if not read["reactions"]:
            continue
        late, hit, dead = read["late"], read["hit"], read["dead"]
        delays += read["reactions"].values()
        spells.update(str(note.get("txt")) for note in read["breaks"])
        counts = {"walkers": len(read["reactions"]), "late": len(late), "breaks": len(read["breaks"]),
                  "refused": len(read["refused"]), "late hit": len(hit & late), "prompt hit": len(hit - late),
                  "late dead": len(dead & late), "prompt dead": len(dead - late)}
        for key, n in counts.items():
            total[key] += n
            if first_tank is None or cast < first_tank:
                total["early " + key] += n
        values = [ms / 1000.0 for ms in read["reactions"].values()]
        print(f"  +{(lit - start) / 1000.0:.1f} s: shelters {counts['walkers']}, reaction p50 "
              f"{yd(quantile(values, .5))} max {yd(max(values))} s, past {REACT_LATE_MS / 1000.0:.1f} s "
              f"{counts['late']}; cast breaks {counts['breaks']}, re-targets refused {counts['refused']}; hit "
              f"{len(hit)} ({counts['late hit']} late), dead {len(dead)} ({counts['late dead']} late)")
    seconds = [ms / 1000.0 for ms in delays]
    broken = ", ".join(f"{name} {n}" for name, n in spells.most_common(5)) or "none"
    print(f"  all: shelters {total['walkers']}, reaction p50 {yd(quantile(seconds, .5))} p90 "
          f"{yd(quantile(seconds, .9))} s, past {REACT_LATE_MS / 1000.0:.1f} s {total['late']} "
          f"({share(total['late'], total['walkers'])}); cast breaks {total['breaks']} ({broken}); re-targets refused "
          f"by the bot's own walk {total['refused']}; cone hits late {total['late hit']} / prompt "
          f"{total['prompt hit']}, dead {total['late dead']} / {total['prompt dead']}")
    print(f"  before the first tank death: shelters {total['early walkers']}, past {REACT_LATE_MS / 1000.0:.1f} s "
          f"{total['early late']}; cast breaks {total['early breaks']}; re-targets refused {total['early refused']}; "
          f"cone hits late {total['early late hit']} / prompt {total['early prompt hit']}, dead "
          f"{total['early late dead']} / {total['early prompt dead']}")


def sif_landings(trace: Trace, start: int) -> list[tuple[int, tuple[float, float]]]:
    sifs = {guid for guid, entry in trace.entries.items() if entry == NPC_SIF}
    landings = []
    for rows in track(trace, sifs, cols=("t", "x", "y", "z")).values():
        last = None
        for when, x, y, z in rows:
            if z > FLOOR_Z:
                continue
            if (last is None or dist2((x, y), last) > SIF_MOVED) and when >= start:
                landings.append((when, (x, y)))
            last = (x, y)
    return sorted(landings)


class FrostNovas:
    def __init__(self, trace: Trace, start: int | None = None):
        self.trace = trace
        sifs = {guid for guid, entry in trace.entries.items() if entry == NPC_SIF}
        self.camp = {note.get("g") for note in notes(trace, "thorim.rangedslot")}
        self.casts = [rec for rec in trace.of("cast") if rec.get("sp") in FROST_NOVA and rec.get("s") in sifs]
        self.roots = [rec for rec in trace.of("aura") if rec.get("sp") in FROST_NOVA]
        self.steps = [note for note in notes(trace, NOVA_STEP) if str(note.get("txt")) == "step"]
        self.marks = collections.defaultdict(list)
        for note in notes(trace, NOVA_STEP):
            self.marks[note.get("g")].append((note["t"], str(note.get("txt"))))
        self.moving = track(trace, set(self.marks), cols=("t", "moving"))
        self.places = track(trace, set(self.marks), cols=("t", "x", "y"))
        self.breaks = notes(trace, NOVA_BREAK)
        self.blizzard_steps = [rec for rec in trace.of("move")
                               if rec.get("by") == BLIZZARD_MOVER and rec.get("ok") and rec.get("g") in self.camp]
        self.hits = [rec for rec in trace.of("dmg") if rec.get("sp") == LIGHTNING_CHARGE]
        self.deaths = [death for death in combat_deaths(trace) if blow_spell(death) == LIGHTNING_CHARGE]
        self.spots = collections.defaultdict(list)
        for note in notes(trace, "thorim.rangedslot"):
            if str(note.get("txt")).isdigit():
                self.spots[note.get("g")].append((note["t"], int(note["txt"])))
        self.chains = chain_casts(trace, start, set(trace.roles)) if start is not None else []
        self.chain_deaths = collections.defaultdict(list)
        for death in combat_deaths(trace):
            if blow_spell(death) in CHAIN_LIGHTNING:
                self.chain_deaths[death["g"]].append(death["t"])

    def camp_spot(self, guid, when: int) -> int | None:
        found = RingBlizzard._latest(self.spots.get(guid, []), when)
        return found[1] if found else None

    def chain_hops(self, landed: int, stepped: set) -> tuple[int, int]:
        hops = dead = 0
        for cast in self.chains:
            if not landed <= cast[0]["t"] <= landed + NOVA_CHAIN_LOOK_MS:
                continue
            crossed = None
            for index in range(1, len(cast)):
                first, second = cast[index - 1]["d"], cast[index]["d"]
                if first not in self.camp or second not in self.camp or not ({first, second} & stepped):
                    continue
                spots = self.camp_spot(first, cast[index]["t"]), self.camp_spot(second, cast[index]["t"])
                if None in spots or spots[0] == spots[1]:
                    continue
                hops += 1
                crossed = index if crossed is None else crossed
            if crossed is not None:
                dead += sum(any(rec["t"] <= t <= rec["t"] + CHAIN_DEATH_MS for t in self.chain_deaths.get(rec["d"], []))
                            for rec in cast[crossed:])
        return hops, dead

    def walk_backs(self, landed: int) -> tuple[list[tuple], set]:
        backs, held = [], set()
        for guid, marks in self.marks.items():
            last = None
            for when, txt in marks:
                if landed + NOVA_WINDOW_MS - SHELTER_LEAD_MS <= when <= landed + WALK_BACK_LOOK_MS:
                    if txt == "wait":
                        held.add(guid)
                    elif txt == "none" and last in ("step", "wait"):
                        backs.append((guid, when))
                        break
                last = txt
        return backs, held

    def arrival(self, guid, begin: int) -> int:
        rows = self.moving.get(guid, [])
        for when, moving in rows[bisect.bisect_left(rows, (begin + SNAPSHOT_MS,)):]:
            if when > begin + WALK_BACK_MAX_MS:
                break
            if not moving:
                return when
        return begin + WALK_BACK_MAX_MS

    def walk_back_chains(self, backs: list[tuple]) -> tuple[int, int]:
        first = {}
        for guid, begin in backs:
            end = self.arrival(guid, begin)
            for number, cast in enumerate(self.chains):
                if not begin <= cast[0]["t"] <= end:
                    continue
                index = next((index for index, rec in enumerate(cast) if rec["d"] == guid), None)
                if index is not None:
                    first.setdefault(number, []).append(index)
        hits = sum(len(indexes) for indexes in first.values())
        dead = sum(any(rec["t"] <= t <= rec["t"] + CHAIN_DEATH_MS for t in self.chain_deaths.get(rec["d"], []))
                   for number, indexes in first.items() for rec in self.chains[number][min(indexes):])
        return hits, dead

    def place(self, guid, when: int) -> tuple[float, float] | None:
        rows = self.places.get(guid, [])
        index = bisect.bisect_right(rows, (when, math.inf, math.inf)) - 1
        return rows[index][1:3] if index >= 0 else None

    def freed(self, guid, root: int) -> int:
        return next((rec["t"] for rec in self.roots if rec.get("r") and rec.get("d") == guid and rec["t"] > root),
                    root + ROOT_MS)

    def read(self, landed: int, spot: tuple[float, float]) -> dict | None:
        cast = next((rec for rec in self.casts if landed <= rec["t"] <= landed + NOVA_CAST_LOOK_MS), None)
        if cast is None:
            return None
        due = cast["t"] + cast.get("ct", 0)
        applied = [rec for rec in self.roots
                   if not rec.get("r") and cast["t"] <= rec["t"] <= due + NOVA_ROOT_LOOK_MS]
        root = min((rec["t"] for rec in applied), default=due)
        rooted = {rec["d"] for rec in applied} & self.camp
        before, after = rows_before(self.trace, landed), rows_before(self.trace, root)

        def away(rows: dict, guid):
            row = rows.get(guid)
            if not row or len(row) < 6 or row[5] <= 0 or row[3] > FLOOR_Z:
                return None
            return dist2(row[1:3], spot)

        near = {guid for guid in self.camp if (gap := away(before, guid)) is not None and gap < NOVA_STEP_REACH}
        hit, dead = set(), set()
        for guid in rooted:
            reach = self.freed(guid, root) + CONE_WARNING_MS
            hit |= {rec["d"] for rec in self.hits if rec.get("d") == guid and root <= rec["t"] <= reach}
            dead |= {death["g"] for death in self.deaths if death["g"] == guid and root <= death["t"] <= reach}
        steppers = {note.get("g") for note in self.steps if landed - SHELTER_LEAD_MS <= note["t"] <= root}
        blizzard_in = {rec["g"] for rec in self.blizzard_steps
                       if rec["g"] in rooted and landed - SHELTER_LEAD_MS <= rec["t"] <= root and "x" in rec
                       and dist2((rec["x"], rec["y"]), spot) < NOVA_STEP_REACH}
        hops, hop_dead = self.chain_hops(landed, steppers)
        backs, held = self.walk_backs(landed)
        back_hits, back_dead = self.walk_back_chains(backs)

        def stood(guid) -> bool:
            began = min(note["t"] for note in self.steps
                        if note.get("g") == guid and landed - SHELTER_LEAD_MS <= note["t"] <= root)
            first, last = self.place(guid, began), self.place(guid, min(began + NOVA_STOOD_MS, root))
            return bool(first and last) and dist2(first, last) < NOVA_STOOD_YD

        return {"cast": cast["t"] - landed, "root": root - landed, "near": near, "stepped": near & steppers,
                "stood": {guid for guid in near & steppers if stood(guid)},
                "hops": hops, "hop dead": hop_dead, "backs": len(backs), "held": len(held),
                "back hits": back_hits, "back dead": back_dead,
                "clear": {guid for guid in near if (gap := away(after, guid)) is not None and gap >= NOVA_ROOT_REACH},
                "rooted": rooted, "blizzard rooted": blizzard_in,
                "breaks": [note for note in self.breaks if landed <= note["t"] <= root],
                "hit": hit, "dead": dead}


def show_frostnova(trace: Trace) -> None:
    print("FROST NOVA")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    landings = sif_landings(trace, start)
    if not landings:
        print("  Sif never landed on the floor in phase 2 (normal mode)")
        return
    novas = FrostNovas(trace, start)
    first_tank = first_tank_death(trace, start)
    total = collections.Counter()
    for landed, spot in landings:
        read = novas.read(landed, spot)
        if read is None:
            continue
        near, rooted = read["near"], read["rooted"]
        counts = {"landings": 1, "near": len(near), "stepped": len(read["stepped"]), "stood": len(read["stood"]),
                  "stood rooted": len(read["stood"] & rooted), "clear": len(read["clear"]),
                  "near rooted": len(near & rooted), "rooted": len(rooted),
                  "blizzard rooted": len(read["blizzard rooted"]), "breaks": len(read["breaks"]),
                  "hit": len(read["hit"]), "dead": len(read["dead"]), "hops": read["hops"],
                  "hop dead": read["hop dead"], "backs": read["backs"], "held": read["held"],
                  "back hits": read["back hits"], "back dead": read["back dead"]}
        for key, n in counts.items():
            total[key] += n
            if first_tank is None or landed < first_tank:
                total["early " + key] += n
        print(f"  +{(landed - start) / 1000.0:.1f} s at ({spot[0]:.0f}, {spot[1]:.0f}): nova +{read['cast'] / 1000.0:.1f} "
              f"s, root +{read['root'] / 1000.0:.1f} s; camp within {NOVA_STEP_REACH:.0f} yd {counts['near']} (stepped "
              f"{counts['stepped']}, of them still {NOVA_STOOD_MS / 1000.0:.1f} s on {counts['stood']} (rooted "
              f"{counts['stood rooted']}), past {NOVA_ROOT_REACH:.0f} yd at the root {counts['clear']}, rooted "
              f"{counts['near rooted']}), camp rooted {counts['rooted']} (after a Blizzard step inside "
              f"{NOVA_STEP_REACH:.0f} yd {counts['blizzard rooted']}); casts broken {counts['breaks']}; rooted camp "
              f"hit by the cone {counts['hit']}, dead {counts['dead']}; chain hops between camp spots through a "
              f"stepper {counts['hops']}, dead {counts['hop dead']}; walks back {counts['backs']} (held for the chain "
              f"{counts['held']}), chain hits on them in flight {counts['back hits']}, dead {counts['back dead']}")

    def line(prefix: str) -> str:
        return (f"landings {total[prefix + 'landings']}, camp within {NOVA_STEP_REACH:.0f} yd {total[prefix + 'near']} "
                f"(stepped {total[prefix + 'stepped']}, of them still {NOVA_STOOD_MS / 1000.0:.1f} s on "
                f"{total[prefix + 'stood']} (rooted {total[prefix + 'stood rooted']}), past {NOVA_ROOT_REACH:.0f} yd "
                f"at the root "
                f"{total[prefix + 'clear']}, rooted {total[prefix + 'near rooted']}), camp rooted "
                f"{total[prefix + 'rooted']} (after a Blizzard step inside {NOVA_STEP_REACH:.0f} yd "
                f"{total[prefix + 'blizzard rooted']}); casts broken {total[prefix + 'breaks']}; rooted camp hit by "
                f"the cone {total[prefix + 'hit']}, dead {total[prefix + 'dead']}; chain hops between camp spots "
                f"through a stepper {total[prefix + 'hops']}, dead {total[prefix + 'hop dead']}; walks back "
                f"{total[prefix + 'backs']} (held for the chain {total[prefix + 'held']}), chain hits on them in "
                f"flight {total[prefix + 'back hits']}, dead {total[prefix + 'back dead']}")

    print(f"  all: {line('')}")
    print(f"  before the first tank death: {line('early ')}")


def spree_read(trace: Trace, bridges: ChainBridges, rogue, begin: int, lits: list[int], cones: list[dict]) -> dict:
    prior = [lit for lit in lits if lit <= begin]
    since = begin - prior[-1] if prior else None
    read = {"since": since, "window": since is not None and SPREE_WINDOW_MS[0] <= since <= SPREE_WINDOW_MS[1],
            "hop": None, "hops": 0, "crossing": False, "dead past": 0,
            "cone": any(rec["d"] == rogue and 0 <= rec["t"] - begin <= SPREE_LOOK_MS[1] for rec in cones)}
    for cast in bridges.casts:
        if not SPREE_LOOK_MS[0] <= cast[0]["t"] - begin <= SPREE_LOOK_MS[1]:
            continue
        guids = [rec["d"] for rec in cast]
        if rogue not in guids:
            continue
        index = guids.index(rogue)
        groups = [bridges.group(rec["d"], rec["t"])[0] for rec in cast]
        own = groups[index]
        read.update(hop=index + 1, hops=len(cast),
                    crossing=(index > 0 and groups[index - 1] != own) or (index + 1 < len(cast) and
                                                                         groups[index + 1] != own),
                    **{"dead past": sum(1 for rec, group in zip(cast[index + 1:], groups[index + 1:])
                                        if group != own and any(rec["t"] <= t <= rec["t"] + CHAIN_DEATH_MS
                                                                for t in bridges.died.get(rec["d"], [])))})
        break
    return read


def show_spree(trace: Trace) -> None:
    print("KILLING SPREE")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    ring = {note.get("g") for note in notes(trace, "thorim.ringspot")}
    sprees = [(rec["d"], rec["t"]) for rec in trace.of("aura")
              if rec.get("sp") == KILLING_SPREE and not rec.get("r") and rec.get("d") in ring and rec["t"] >= start]
    if not sprees:
        print("  no Killing Spree from a ring bot in phase 2")
        return
    bridges = ChainBridges(trace, start)
    lits = lit_orbs(trace, start)
    cones = [rec for rec in trace.of("dmg") if rec.get("sp") == LIGHTNING_CHARGE]
    first_tank = first_tank_death(trace, start)
    total = collections.Counter()
    for rogue, begin in sprees:
        read = spree_read(trace, bridges, rogue, begin, lits, cones)
        early = first_tank is None or begin < first_tank
        total["sprees"] += 1
        total["before a lit"] += read["since"] is None
        total["window"] += read["window"]
        total["chain"] += read["hop"] is not None
        total["crossing"] += read["crossing"]
        total["dead past"] += read["dead past"]
        total["early dead past"] += read["dead past"] if early else 0
        total["cone"] += read["cone"]
        since = "before the first lit orb" if read["since"] is None else f"{read['since'] / 1000.0:.1f} s after the lit"
        chain = ("no chain" if read["hop"] is None else
                 f"chain hop {read['hop']} of {read['hops']}{', at a crossing' if read['crossing'] else ''}, "
                 f"{read['dead past']} dead past it")
        print(f"  +{(begin - start) / 1000.0:.1f} s {trace.name(rogue)}: {since}; {chain}; cone "
              f"{'hit' if read['cone'] else 'no'}")
    print(f"  all: sprees {total['sprees']} (before the first lit orb {total['before a lit']}, "
          f"{SPREE_WINDOW_MS[0] / 1000.0:.1f}-{SPREE_WINDOW_MS[1] / 1000.0:.1f} s after the lit {total['window']}); "
          f"in a chain {total['chain']} (at a crossing {total['crossing']}, {total['dead past']} dead past it, "
          f"{total['early dead past']} before the first tank death); in the cone {total['cone']}")


class StalledWalks:
    def __init__(self, trace: Trace, start: int):
        self.samples = track(trace, set(trace.roles), cols=("t", "x", "y", "z", "hp", "moving"))
        self.stamps = {guid: [row[0] for row in rows] for guid, rows in self.samples.items()}
        acts = collections.defaultdict(list)
        for rec in trace.of("act"):
            if rec["t"] >= start and rec.get("vd") == "OK" and rec.get("a") not in STALL_MOVERS:
                acts[rec.get("g")].append((rec["t"], rec.get("a")))
        self.spans: dict = collections.defaultdict(list)
        issued: dict = {}
        for rec in trace.of("move"):
            guid = rec.get("g")
            if rec["t"] < start or rec.get("by") not in STALL_MOVERS or "x" not in rec:
                continue
            target = (rec["x"], rec["y"])
            fresh = guid not in issued or dist2(issued[guid][1], target) > STALL_GAP
            if rec.get("ok") and fresh:
                issued[guid] = (rec["t"], target)
                continue
            kind = "refused" if rec.get("r") == "dup" else ("re-issued" if rec.get("ok") else None)
            row = self.sample(guid, rec["t"])
            if (kind is None or fresh or rec["t"] - issued[guid][0] <= STALL_GRACE_MS or row is None or row[4] <= 0
                    or row[3] > FLOOR_Z or row[5] or dist2(row[1:3], target) <= STALL_GAP):
                continue
            spans = self.spans[guid]
            if spans and (rec["t"] - spans[-1]["end"] <= STALL_JOIN_MS or
                          self.resumed(guid, spans[-1]["end"]) + STALL_SLACK_MS >= rec["t"]):
                span = spans[-1]
            else:
                span = {"begin": rec["t"], "refused": 0, "re-issued": 0,
                        "after": [name for when, name in acts.get(guid, []) if issued[guid][0] <= when <= rec["t"]]}
                spans.append(span)
            span["end"] = rec["t"]
            span["gap"] = dist2(row[1:3], target)
            span[kind] += 1
        for guid, spans in self.spans.items():
            for span in spans:
                span["end"] = self.resumed(guid, span["end"])

    def sample(self, guid, when: int):
        stamps = self.stamps.get(guid)
        if not stamps:
            return None
        index = bisect.bisect_right(stamps, when)
        options = [i for i in (index - 1, index) if 0 <= i < len(stamps)]
        pick = min(options, key=lambda i: abs(stamps[i] - when))
        return self.samples[guid][pick] if abs(stamps[pick] - when) <= CHAIN_POSITION_MS else None

    def resumed(self, guid, last: int) -> int:
        end = last
        stamps = self.stamps[guid]
        for index in range(bisect.bisect_right(stamps, last), len(stamps)):
            row = self.samples[guid][index]
            if row[0] > last + STALL_TAIL_MS or row[4] <= 0 or row[5]:
                break
            end = row[0]
        return end

    def during(self, guid, when: int) -> bool:
        return any(span["begin"] - STALL_SLACK_MS <= when <= span["end"] + STALL_SLACK_MS
                   for span in self.spans.get(guid, []))


def tank_charges(trace: Trace, start: int) -> int:
    tanks = tanks_of(trace)
    boss = thorim_guid(trace)
    charges = 0
    for rec in trace.of("act"):
        if rec["t"] < start or rec.get("vd") != "OK" or rec.get("a") not in TANK_CHARGES or rec.get("g") not in tanks:
            continue
        rows = rows_before(trace, rec["t"])
        own, held = rows.get(rec.get("g")), rows.get(boss)
        victim = held[7] if held and len(held) > 7 else 0
        charges += bool(own and own[3] <= FLOOR_Z and victim in tanks and victim != rec.get("g"))
    return charges


def show_stalled(trace: Trace) -> None:
    print("STALLED WALKS")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    walks = StalledWalks(trace, start)
    first_tank = first_tank_death(trace, start)
    total = collections.Counter()
    roles = collections.Counter()
    seconds = 0.0
    every = sorted(((span["begin"], guid, span) for guid, spans in walks.spans.items() for span in spans),
                   key=lambda item: item[0])
    for _, guid, span in every:
        length = span["end"] - span["begin"]
        total["stalls"] += 1
        total["refused"] += span["refused"]
        total["re-issued"] += span["re-issued"]
        seconds += length / 1000.0
        if length < STALL_SHOWN_MS:
            continue
        total["long"] += 1
        total["early long"] += first_tank is None or span["begin"] < first_tank
        roles[trace.role(guid)] += 1
        after = f" after {', '.join(span['after'][-3:])}" if span["after"] else ""
        print(f"  +{(span['begin'] - start) / 1000.0:.1f} s {trace.name(guid)} ({trace.role(guid)}): "
              f"{length / 1000.0:.1f} s {yd(span['gap'])} yd short (refused {span['refused']}, re-issued "
              f"{span['re-issued']}){after}")
    for rec in trace.of("dmg"):
        if rec.get("sp") == LIGHTNING_CHARGE and rec["t"] >= start and walks.during(rec.get("d"), rec["t"]):
            total["cone"] += 1
    for death in combat_deaths(trace):
        if death["t"] >= start and walks.during(death["g"], death["t"]):
            total["dead"] += 1
    bridges = ChainBridges(trace, start)
    for cast in bridges.casts:
        stalled = [index for index, rec in enumerate(cast) if walks.during(rec["d"], rec["t"])]
        if not stalled:
            continue
        total["chains"] += 1
        total["dead past"] += sum(1 for rec in cast[stalled[0] + 1:]
                                  if any(rec["t"] <= t <= rec["t"] + CHAIN_DEATH_MS for t in bridges.died.get(rec["d"], [])))
    by_role = ", ".join(f"{role} {n}" for role, n in sorted(roles.items())) or "none"
    print(f"  all: stalls {total['stalls']} ({seconds:.1f} bot-s; refused {total['refused']}, re-issued "
          f"{total['re-issued']}), {STALL_SHOWN_MS / 1000.0:.1f} s or longer {total['long']} ({by_role}; "
          f"{total['early long']} before the first tank death); cone hits on a stalled bot {total['cone']}, deaths "
          f"while stalled {total['dead']}; chains through a stalled bot {total['chains']}, {total['dead past']} dead "
          f"past it; charges from a tank while the other held him {tank_charges(trace, start)}")


def ring_slot_bearings(trace: Trace) -> dict:
    bearings = collections.defaultdict(list)
    for note in notes(trace, "thorim.ringspot"):
        if found := RINGSPOT_SOLVED.match(str(note.get("txt"))):
            bearings[note.get("g")].append((note["t"], math.radians(int(found.group(3)))))
    return bearings


def show_drift(trace: Trace) -> None:
    print("RING DRIFT")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    bearings = ring_slot_bearings(trace)
    if not bearings:
        print("  no thorim.ringspot probe")
        return
    boss = thorim_guid(trace)
    end = first_tank_death(trace, start)
    steps = collections.defaultdict(list)
    for note in notes(trace, "thorim.ringstep"):
        steps[note.get("g")].append((note["t"], str(note.get("txt")) == "1"))
    moves = [rec for rec in trace.of("move") if rec.get("ok") and rec.get("g") in bearings and rec["t"] >= start
             and (end is None or rec["t"] < end)]
    last_by: dict = {}
    cursor = 0
    total = collections.Counter()
    by_mover = collections.Counter()
    previous = None
    for snap in frames(trace):
        when = snap["t"]
        if end is not None and when >= end:
            break
        while cursor < len(moves) and moves[cursor]["t"] <= when:
            last_by[moves[cursor]["g"]] = moves[cursor].get("by") or "-"
            cursor += 1
        dt = min(when - previous, 1000) if previous is not None else 0
        previous = when
        if when < start + SETTLED_MS:
            continue
        rows = {row[0]: row for row in snap.get("u", [])}
        spot = rows.get(boss)
        if not spot or spot[5] <= 0:
            continue
        for guid, events in bearings.items():
            row = rows.get(guid)
            event = RingBlizzard._latest(events, when)
            stepped = RingBlizzard._latest(steps.get(guid, []), when)
            if not row or row[5] <= 0 or row[3] > FLOOR_Z or not event or (stepped and stepped[1]):
                continue
            total["ms"] += dt
            off = angle_off(bearing(spot[1:3], row[1:3]), event[1])
            if off > DRIFT_DEG[0]:
                total["off"] += dt
                by_mover[last_by.get(guid, "-")] += dt
            if off > DRIFT_DEG[1]:
                total["far off"] += dt
            if dist2(row[1:3], spot[1:3]) > MELEE_EDGE:
                total["out"] += dt
    reach = [rec for rec in moves if rec.get("by") == REACH_MOVER and "x" in rec]
    reach_off = 0
    for rec in reach:
        event = RingBlizzard._latest(bearings[rec["g"]], rec["t"])
        here = at(trace, boss, rec["t"], NEAREST, CHAIN_POSITION_MS)
        if event and here and angle_off(bearing(here, (rec["x"], rec["y"])), event[1]) > DRIFT_DEG[0]:
            reach_off += 1
    ms = total["ms"]
    movers = ", ".join(f"{name} {share(n, ms)}" for name, n in by_mover.most_common(3)) or "nobody"
    until = f"the first tank death (+{(end - start) / 1000.0:.1f} s)" if end is not None else "the end"
    print(f"  +{SETTLED_MS // 1000} s to {until}: ring melee not stepped out {ms / 1000.0:.1f} bot-s; past "
          f"{DRIFT_DEG[0]:.0f} deg off their slot's solved bearing {share(total['off'], ms)} (last moved by {movers}), "
          f"past {DRIFT_DEG[1]:.0f} deg {share(total['far off'], ms)}; past {MELEE_EDGE:.1f} yd from him "
          f"{share(total['out'], ms)}")
    print(f"  phase 2 to {until}: reach melee moves {len(reach)}, {reach_off} ending past {DRIFT_DEG[0]:.0f} deg "
          f"off the slot")


def front_half_marks(trace: Trace, begin: int, end: int | None) -> tuple[list[int], list[int], list[bool]]:
    boss = thorim_guid(trace)
    tanks = tanks_of(trace)
    melee = {guid for guid, role in trace.roles.items() if role == "melee"}
    times: list[int] = []
    counts: list[int] = []
    waiting: list[bool] = []
    for snap in frames(trace):
        when = snap["t"]
        if when < begin:
            continue
        if end is not None and when >= end:
            break
        rows = {row[0]: row for row in snap.get("u", [])}
        spot = rows.get(boss)
        if not spot or spot[5] <= 0 or spot[3] > FLOOR_Z:
            continue
        victim = spot[7] if len(spot) > 7 else 0
        front = [guid for guid, row in rows.items()
                 if guid != boss and row[5] > 0 and row[3] <= FLOOR_Z and dist2(row[1:3], spot[1:3]) <= SWING_REACH
                 and angle_off(bearing(spot[1:3], row[1:3]), spot[4]) < FRONT_HALF_DEG]
        times.append(when)
        counts.append(sum(1 for guid in front if guid in melee))
        waiting.append(any(guid in tanks and guid != victim for guid in front))
    return times, counts, waiting


def mean_s(values: list[int]) -> str:
    return f"{sum(values) / len(values) / 1000.0:.2f}" if values else "-"


def swing_ratio(gap: int, stacks: int) -> float:
    return gap * (1.0 + CHARGE_HASTE * stacks) / SWING_MS


def tank_hold_spans(trace: Trace) -> dict:
    stamps = [rec["t"] for rec in trace.records if "t" in rec]
    last = max(stamps) if stamps else 0
    spans: dict = collections.defaultdict(list)
    since: dict = {}
    for note in notes(trace, TANK_HOLD):
        guid = note.get("g")
        if note.get("txt") == "hold":
            since.setdefault(guid, note["t"])
        elif guid in since:
            spans[guid].append((since.pop(guid), note["t"]))
    for guid, begin in since.items():
        spans[guid].append((begin, last))
    return spans


def hold_line(trace: Trace, boss) -> str:
    if not notes(trace, TANK_HOLD):
        return "  waiting tank hold: no thorim.tankhold probe"
    spans = tank_hold_spans(trace)

    def held(guid, when: int) -> bool:
        return any(begin <= when < end for begin, end in spans.get(guid, ()))

    total = sum(end - begin for runs in spans.values() for begin, end in runs)
    count = sum(len(runs) for runs in spans.values())
    acts = collections.Counter(rec.get("a") for rec in trace.of("act")
                               if rec.get("vd") == "OK" and held(rec.get("g"), rec["t"]))
    on_him = [rec for rec in trace.of("cast") if rec.get("tgt") == boss and held(rec.get("s"), rec["t"])]
    taunts = sum(1 for rec in on_him if rec.get("sp") in TAUNT_SPELLS)
    rest = [rec for rec in on_him if rec.get("sp") not in TAUNT_SPELLS | TAUNT_RIDERS]
    casts = collections.Counter(trace.spells.get(rec.get("sp"), f"spell {rec.get('sp')}")
                                for rec in rest if not rec.get("tr"))
    procs = collections.Counter(trace.spells.get(rec.get("sp"), f"spell {rec.get('sp')}")
                                for rec in rest if rec.get("tr"))

    def top(counts: collections.Counter, size: int) -> str:
        return ", ".join(f"{name} {n}" for name, n in counts.most_common(size)) or "none"

    return (f"  waiting tank hold: {total / 1000.0:.1f} s over {count} holds; in them melee started "
            f"{acts.get('melee', 0)}x, swings stopped {acts.get(STOP_SWING_ACTION, 0)}x, taunts {taunts}, other casts "
            f"on him {sum(casts.values())} ({top(casts, 4)}), procs on him {sum(procs.values())} ({top(procs, 3)})")


def show_swings(trace: Trace) -> None:
    print("THORIM SWINGS")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    boss = thorim_guid(trace)
    tanks = tanks_of(trace)
    end = first_tank_death(trace, start)
    begin = start + SETTLED_MS
    charges = sorted(rec["t"] for rec in trace.of("cast")
                     if rec.get("s") == boss and rec.get("sp") == LIGHTNING_CHARGE_BUFF and rec["t"] >= start)
    swings = [rec for rec in trace.of("dmg") if rec.get("s") == boss and not rec.get("sp") and rec["t"] >= begin
              and (end is None or rec["t"] < end)]
    on_tanks = [rec for rec in swings if rec.get("d") in tanks]
    times, counts, waiting = front_half_marks(trace, begin, end)
    gaps: list[tuple[int, str, bool, bool, float]] = []
    for first, second in zip(swings, swings[1:]):
        if first.get("d") != second.get("d") or first.get("d") not in tanks:
            continue
        low = max(bisect.bisect_right(times, first["t"]) - 1, 0)
        high = bisect.bisect_right(times, second["t"])
        if high <= low:
            continue
        front = sum(counts[low:high]) / (high - low)
        label = next(name for edge, name in FRONT_BUCKETS if edge is None or front < edge)
        gap = second["t"] - first["t"]
        ratio = swing_ratio(gap, bisect.bisect_right(charges, first["t"]))
        gaps.append((gap, label, any(waiting[low:high]), ratio < PARRY_CUT, ratio))
    stop = end if end is not None else (times[-1] if times else begin)
    span = max((stop - begin) / 1000.0, 1.0)
    raw = [rec.get("a", 0) + rec.get("ab", 0) for rec in on_tanks]
    each = f"{sum(raw) / len(raw) / 1000.0:.1f}" if raw else "-"
    until = f"the first tank death (+{(end - start) / 1000.0:.1f} s)" if end is not None else "the end"
    stacks = bisect.bisect_right(charges, stop)
    single = [gap for gap in gaps if ONE_SWING[0] <= gap[4] < ONE_SWING[1]]
    print(f"  +{SETTLED_MS // 1000} s to {until}: landed swings on the tanks {len(on_tanks)}, "
          f"{len(on_tanks) / span:.2f}/s, {each}k each with absorbs; Lightning Charge stacks {stacks}; gaps on one tank "
          f"{len(gaps)}, parry-cut {share(sum(1 for gap in gaps if gap[3]), len(gaps))} (under {PARRY_CUT} of his "
          f"{SWING_MS / 1000.0:.1f} s swing hasted {CHARGE_HASTE * 100:.0f}% a stack), mean "
          f"{mean_s([gap[0] for gap in gaps])} s; one-swing gaps {len(single)}, at a slowed pace "
          f"{share(sum(1 for gap in single if gap[4] >= SLOWED_PACE), len(single))}")
    shares, means, cuts = [], [], []
    for _, label in FRONT_BUCKETS:
        bucket = [gap for gap in gaps if gap[1] == label]
        shares.append(share(len(bucket), len(gaps)))
        means.append(mean_s([gap[0] for gap in bucket]))
        cuts.append(share(sum(1 for gap in bucket if gap[3]), len(bucket)))
    labels = " / ".join(label for _, label in FRONT_BUCKETS)
    print(f"  melee within {SWING_REACH:.1f} yd in his front half {labels}: gaps {' / '.join(shares)}, mean "
          f"{' / '.join(means)} s, parry-cut {' / '.join(cuts)}; the waiting tank there in "
          f"{share(sum(1 for gap in gaps if gap[2]), len(gaps))} of the gaps")
    print(hold_line(trace, boss))


def pet_takes(trace: Trace, phase: Phase2) -> list[dict]:
    howls = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("sp") == TWIN_HOWL:
            howls[rec.get("s")].append(rec["t"])
    takes: list[dict] = []
    current = None
    previous = None
    for when, victim, _ in phase.victims:
        if current is not None:
            if victim in phase.tanks:
                current["back"] = when
                current = None
            elif victim in trace.roles:
                current["players"].append(victim)
        if current is None and victim in trace.owners and victim != previous:
            howled = next((t for t in reversed(howls.get(victim, [])) if when - TWIN_HOWL_MS <= t <= when), None)
            current = {"t": when, "pet": victim, "howled": howled, "back": None, "players": []}
            takes.append(current)
        previous = victim
    for take in takes:
        take["end"] = take["back"] if take["back"] is not None else phase.end
    return takes


def show_pettaunts(trace: Trace) -> None:
    print("PET TAUNTS")
    if not mine(trace):
        return
    start = phase2_start(trace)
    howls = [rec["t"] for rec in trace.of("cast") if rec.get("sp") == TWIN_HOWL]
    before = sum(1 for t in howls if start is None or t < start)
    toggles = collections.Counter(str(note.get("txt", "")) for note in notes(trace, GUARDIAN_TAUNT))
    listed = ", ".join(f"{txt} {count}" for txt, count in sorted(toggles.items()))
    turned = f"{listed} ({GUARDIAN_TAUNT})" if toggles else f"none, or no {GUARDIAN_TAUNT} probe"
    print(f"  Twin Howl casts phase 1 / phase 2: {before} / {len(howls) - before}; guardian taunt autocasts "
          f"toggled {turned}")
    if start is None:
        print("  phase 2 never started")
        return
    takes = pet_takes(trace, Phase2(trace, start))
    spans = [take["end"] - take["t"] for take in takes]
    longest = f"{max(spans) / 1000.0:.1f}" if spans else "-"
    print(f"  phase 2: Thorim on a pet or guardian {len(takes)}x; off the tanks after them "
          f"{sum(spans) / 1000.0:.1f} s, longest {longest} s")
    for take in takes:
        howled = take["howled"]
        cast = (f"{(take['t'] - howled) / 1000.0:.1f} s after its Twin Howl" if howled is not None
                else f"no Twin Howl of its own in the {TWIN_HOWL_MS // 1000} s before")
        back = (f"back on a tank after {(take['back'] - take['t']) / 1000.0:.1f} s" if take["back"] is not None
                else "not back on a tank")
        others = sorted({trace.name(guid) for guid in take["players"]})
        via = f", on the way {', '.join(others)}" if others else ""
        print(f"    +{(take['t'] - start) / 1000.0:6.1f} {trace.name(take['pet'])} {cast}, {back}{via}")


def show_strikes(trace: Trace) -> None:
    print("UNBALANCING STRIKES")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    reads = strike_reads(trace, start)
    for read in reads:
        held = "" if read["holding"] is None else f"; strike heal on {read['holding']} healers"
        print(f"  +{(read['t'] - start) / 1000.0:6.1f} {trace.name(read['struck'])} ({trace.role(read['struck'])}) at "
              f"{percent(read['hp'])}: {read['a'] / 1000.0:.1f}k, {read['ab'] / 1000.0:.1f}k absorbed, "
              f"{'killed' if read['dead'] else 'lived'}; healer casts in the {STRIKE_LEAD_MS // 1000} s before "
              f"{read['aimed']} of {read['casts']} aimed at him, {read['landed'] / 1000.0:.1f}k landed on him{held}")
    on_tanks = [read for read in reads if read["tank"]]
    late = [read for read in on_tanks if read["t"] - start >= STRIKE_HEAL_FROM_MS]
    early = [read for read in on_tanks if read["t"] - start < STRIKE_HEAL_FROM_MS]
    print(f"  on tanks before +{STRIKE_HEAL_FROM_MS // 1000} s: {strike_totals(early)}")
    print(f"  on tanks from +{STRIKE_HEAL_FROM_MS // 1000} s: {strike_totals(late)}")
    print(f"  on others: {len(reads) - len(on_tanks)}, killed {sum(read['dead'] for read in reads if not read['tank'])}")


def strike_debuffs(trace: Trace) -> dict:
    spans = collections.defaultdict(list)
    opened: dict = {}
    for rec in trace.of("aura"):
        if rec.get("sp") != UNBALANCING_STRIKE:
            continue
        guid = rec.get("d")
        if not rec.get("r"):
            opened.setdefault(guid, rec["t"])
        elif guid in opened:
            spans[guid].append((opened.pop(guid), rec["t"]))
    for guid, begin in opened.items():
        spans[guid].append((begin, None))
    return spans


def tank_takes(trace: Trace, start: int) -> list[dict]:
    tanks = tanks_of(trace)
    boss = thorim_guid(trace)
    snaps = frames(trace)
    stamps = [snap["t"] for snap in snaps]
    acts = collections.defaultdict(list)
    for rec in trace.of("act"):
        if rec.get("g") in tanks and rec.get("vd") == "OK" and rec.get("a") in (SWAP_ACTION, PICKUP_ACTION):
            acts[rec["g"]].append(rec)
    deaths = collections.defaultdict(list)
    for death in combat_deaths(trace):
        if death["g"] in tanks:
            deaths[death["g"]].append(death["t"])
    debuffs = strike_debuffs(trace)
    reads = []
    for rec in trace.of("cast"):
        taker = rec.get("s")
        if taker not in tanks or rec.get("sp") not in TAKE_TAUNTS or rec["t"] < start or rec.get("tr"):
            continue
        index = bisect.bisect_right(stamps, rec["t"]) - 1
        rows = {row[0]: row for row in snaps[index].get("u", [])} if index >= 0 else {}
        spot = rows.get(boss)
        holder = spot[7] if spot and len(spot) > 7 else None
        act = next((a["a"] for a in reversed(acts[taker]) if rec["t"] - TAKE_ACT_MS <= a["t"] <= rec["t"]), None)
        died = [t for t in deaths[taker] if t < rec["t"]]
        later = next((t for t in deaths[taker] if t > rec["t"]), None)
        struck = next((begin for begin, end in debuffs.get(holder, [])
                       if begin <= rec["t"] and (end is None or end >= rec["t"])), None)
        reads.append({"t": rec["t"], "taker": taker, "by": TAKE_KINDS.get(act, "class"),
                      "hp": rows[taker][5] if taker in rows else None, "holder": holder,
                      "struck": None if struck is None else rec["t"] - struck,
                      "after death": rec["t"] - died[-1] if died else None,
                      "lived": None if later is None else later - rec["t"]})
    return reads


def take_low(read: dict) -> bool:
    return read["hp"] is not None and read["hp"] < SWAP_TAKER_MIN


def take_dead_soon(read: dict) -> bool:
    return read["lived"] is not None and read["lived"] < TAKE_DIED_MS


def swap_holds(trace: Trace, start: int) -> int | None:
    marks = notes(trace, SWAP_HOLD)
    if not marks:
        return None
    return sum(1 for note in marks if note["t"] >= start and str(note.get("txt")) == "low")


def take_counts(reads: list[dict], by: str) -> str:
    mine_reads = [read for read in reads if read["by"] == by]
    low = [read for read in mine_reads if take_low(read)]
    return (f"{TAKE_LABELS[by]} {len(mine_reads)}, under {SWAP_TAKER_MIN:.0f}% {len(low)} "
            f"(dead within {TAKE_DIED_MS // 1000} s {sum(1 for read in low if take_dead_soon(read))})")


def takes_line(phase: Phase2) -> str:
    reads = tank_takes(phase.trace, phase.start)
    holds = swap_holds(phase.trace, phase.start)
    held = f"no {SWAP_HOLD} probe" if holds is None else f"swaps held for the taker's health {holds}"
    return f"{take_counts(reads, 'swap')}; {take_counts(reads, 'pickup')}; {held}"


def show_takes(trace: Trace) -> None:
    print("TANK TAKES")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    classes = {member.get("g"): CLASS_NAMES.get(member.get("c"), "?") for member in trace.header.get("roster", [])}
    reads = tank_takes(trace, start)
    for read in reads:
        after = "" if read["after death"] is None else f", {read['after death'] / 1000.0:.1f} s after its death"
        struck = "" if read["struck"] is None else f" struck {read['struck'] / 1000.0:.1f} s before"
        lived = "lived" if read["lived"] is None else f"dead {read['lived'] / 1000.0:.1f} s later"
        print(f"  +{(read['t'] - start) / 1000.0:6.1f} {trace.name(read['taker'])} ({classes.get(read['taker'], '?')}) "
              f"{read['by']} at {percent(read['hp'])}{after}; from {trace.name(read['holder'])} "
              f"({trace.role(read['holder'])}){struck}; {lived}")
    revived = [read for read in reads if read["after death"] is not None and read["after death"] <= TAKE_AFTER_DEATH_MS]
    holds = swap_holds(trace, start)
    held = f"no {SWAP_HOLD} probe" if holds is None else f"swaps held for the taker's health {holds}"
    print(f"  all: takes {len(reads)}; {take_counts(reads, 'swap')}; {take_counts(reads, 'pickup')}; "
          f"{take_counts(reads, 'class')}; within {TAKE_AFTER_DEATH_MS // 1000} s of the taker's death {len(revived)} "
          f"(dead within {TAKE_DIED_MS // 1000} s {sum(1 for read in revived if take_dead_soon(read))}); {held}")


def missed_strikes(trace: Trace, start: int, end: int) -> list[int]:
    landed = sorted(begin for spans in strike_debuffs(trace).values() for begin, _ in spans if start <= begin <= end)
    missed = []
    for strike, after in zip(landed, landed[1:] + [end]):
        due = strike + STRIKE_PERIOD_MS
        while due + 2 * STRIKE_MISSED_MS < after:
            missed.append(due)
            due += STRIKE_PERIOD_MS
    return missed


def tank_holds(trace: Trace, start: int) -> list[dict]:
    boss = thorim_guid(trace)
    tanks = tanks_of(trace)
    charges = sorted(rec["t"] for rec in trace.of("cast")
                     if rec.get("s") == boss and rec.get("sp") == LIGHTNING_CHARGE_BUFF and rec["t"] >= start)
    takes: list[dict] = []
    health: dict = collections.defaultdict(list)
    holder = None
    last = start
    for snap in frames(trace):
        if snap["t"] < start:
            continue
        rows = {row[0]: row for row in snap.get("u", [])}
        spot = rows.get(boss)
        if not spot or spot[5] <= 0 or spot[3] > FLOOR_Z:
            continue
        last = snap["t"]
        for guid in tanks & rows.keys():
            health[guid].append((snap["t"], rows[guid][5]))
        victim = spot[7] if len(spot) > 7 else 0
        if victim in tanks and victim != holder:
            holder = victim
            takes.append({"t": snap["t"], "tank": victim})
    missed = missed_strikes(trace, start, last)
    holds: list[dict] = []
    for take, after in zip(takes, takes[1:] + [None]):
        end = after["t"] if after else last
        hp_at = {when: next((hp for t, hp in reversed(health[take["tank"]]) if t <= when), None)
                 for when in [take["t"]] + [due + STRIKE_MISSED_MS for due in missed]}
        cuts = [due + STRIKE_MISSED_MS for due in missed
                if due - take["t"] > LATE_HOLD_OPEN_MS and due + STRIKE_MISSED_MS < end
                and hp_at[due + STRIKE_MISSED_MS]]
        for begin, stop in zip([take["t"]] + cuts, cuts + [end]):
            holds.append({"t": begin, "end": stop, "tank": take["tank"], "hp": hp_at[begin],
                          "stacks": bisect.bisect_right(charges, begin), "extended": begin != take["t"]})
    deaths = collections.defaultdict(list)
    for death in combat_deaths(trace):
        deaths[death["g"]].append(death["t"])
    paladins = {member.get("g") for member in trace.header.get("roster", []) if member.get("c") == CLASS_PALADIN}
    healers = {guid for guid, role in trace.roles.items() if role == "heal"}
    casts = [rec for rec in trace.of("cast") if not rec.get("tr") and rec["t"] >= start - LATE_HOLD_LEAD_MS]
    for hold in holds:
        begin, end, tank = hold["t"] - LATE_HOLD_LEAD_MS, hold["end"], hold["tank"]
        hold["late"] = hold["stacks"] >= LATE_HOLD_STACKS
        hold["opens"] = hold["stacks"] >= (PALADIN_HOLD_STACKS if tank in paladins else LATE_HOLD_STACKS)
        hold["health"] = [(t, hp) for t, hp in health[tank] if hold["t"] <= t <= end]
        hold["opener"] = next((rec for rec in casts if rec.get("s") == tank and rec.get("sp") in HOLD_COOLDOWNS
                               and begin <= rec["t"] <= hold["t"] + LATE_HOLD_OPEN_MS), None)
        hold["fallbacks"] = [] if hold["opener"] else [
            rec for rec in casts if rec.get("s") == tank and rec.get("sp") in HOLD_FALLBACKS
            and begin <= rec["t"] <= hold["t"] + LATE_HOLD_OPEN_MS]
        hold["bare"] = hold["late"] and tank not in paladins and not hold["opener"]
        hold["external"] = next((rec for rec in casts if rec.get("tgt") == tank and rec.get("sp") in HOLD_EXTERNALS
                                 and (rec["sp"] != HAND_OF_SACRIFICE or rec.get("s") in healers)
                                 and begin <= rec["t"] < end), None)
        hands = [rec for rec in casts if rec.get("tgt") == tank and rec.get("sp") == HAND_OF_SACRIFICE
                 and rec.get("s") not in healers and begin <= rec["t"] < end]
        hold["hand"], hold["again"] = (hands + [None, None])[:2]
        hold["wrath"] = next((rec for rec in reversed(casts) if rec.get("s") == tank and rec.get("sp") == AVENGING_WRATH
                              and hold["t"] - WRATH_MARKER_MS <= rec["t"] <= hold["t"] + LATE_HOLD_OPEN_MS), None)
        hold["locked"] = bool(tank in paladins and hold["opens"] and not hold["opener"] and hold["wrath"])
        hold["shield"] = next((rec for rec in casts if hold["hand"] and rec.get("s") == hold["hand"]["s"]
                               and rec.get("sp") == DIVINE_SHIELD
                               and hold["hand"]["t"] - HAND_SHIELD_MS <= rec["t"] <= hold["hand"]["t"]), None)
        hold["died"] = next((t for t in deaths[tank] if hold["t"] <= t <= end), None)
    return holds


def lowest(hold: dict):
    return min((hp for _, hp in hold["health"]), default=None)


def health_at(hold: dict, when: int):
    return next((hp for t, hp in reversed(hold["health"]) if t <= when), hold["hp"])


def hold_opened(hold: dict) -> bool:
    return bool(hold["opener"] or hold["fallbacks"])


def opened_text(hold: dict) -> str:
    casts = [hold["opener"]] if hold["opener"] else hold["fallbacks"]
    if not casts:
        locked = (f" (Avenging Wrath {(hold['wrath']['t'] - hold['t']) / 1000.0:+.1f} s)" if hold["locked"] else "")
        return f"no cooldown in the opening{locked}" if hold["opens"] else "its own saved"
    names = {**HOLD_COOLDOWNS, **HOLD_FALLBACKS}
    return "opened " + ", ".join(f"{names[rec['sp']]} {(rec['t'] - hold['t']) / 1000.0:+.1f} s" for rec in casts)


def hold_end_text(hold: dict) -> str:
    if hold["died"] is not None:
        return f"dead {(hold['died'] - hold['t']) / 1000.0:+.1f} s"
    return f"held {(hold['end'] - hold['t']) / 1000.0:.1f} s, lowest {percent(lowest(hold))}"


def spent_text(trace: Trace, start: int, hold: dict) -> str:
    casts = [rec for rec in trace.of("cast")
             if not rec.get("tr") and start - LATE_HOLD_LEAD_MS <= rec["t"] <= hold["died"]]
    own = [HOLD_HELD_BACK[rec["sp"]] for rec in casts
           if rec.get("s") == hold["tank"] and rec.get("sp") in HOLD_HELD_BACK]
    healers = {guid for guid, role in trace.roles.items() if role == "heal"}
    given = [HOLD_EXTERNALS[rec["sp"]] for rec in casts
             if rec.get("s") in healers and rec.get("sp") in HOLD_EXTERNALS]
    return (f"own cooldowns spent in phase 2 {', '.join(own) or 'none'}, healers' externals "
            f"{', '.join(given) or 'none'}")


def late_counts(holds: list[dict]) -> str:
    late = [hold for hold in holds if hold["late"]]
    return (f"{len(late)} from {LATE_HOLD_STACKS} stacks, opened with a cooldown "
            f"{sum(1 for hold in late if hold_opened(hold))} of {sum(1 for hold in late if hold['opens'])} due (Barkskin "
            f"or Frenzied Regeneration {sum(1 for hold in late if hold['fallbacks'])}), an external "
            f"{sum(1 for hold in late if hold['external'])}, neither "
            f"{sum(1 for hold in late if not hold_opened(hold) and not hold['external'])}, "
            f"holder dead in its hold {sum(1 for hold in late if hold['died'] is not None)}, past "
            f"{LATE_HOLD_TAIL_MS // 1000} s {sum(1 for hold in late if died_late(hold))}")


def died_late(hold: dict) -> bool:
    return hold["died"] is not None and hold["died"] - hold["t"] >= LATE_HOLD_TAIL_MS


def late_hold_line(phase: Phase2) -> str:
    return late_counts(tank_holds(phase.trace, phase.start))


def show_lateholds(trace: Trace) -> None:
    print("LATE HOLDS")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    classes = {member.get("g"): CLASS_NAMES.get(member.get("c"), "?") for member in trace.header.get("roster", [])}
    holds = tank_holds(trace, start)
    elected = [(note["t"], int(note["txt"])) for note in notes(trace, HOLD_EXTERNAL)
               if str(note.get("txt")).isdigit()]
    for hold in holds:
        if not hold["late"]:
            if hold["died"] is not None:
                print(f"  +{(hold['t'] - start) / 1000.0:6.1f} {trace.name(hold['tank'])} "
                      f"({classes.get(hold['tank'], '?')}) at {percent(hold['hp'])}, {hold['stacks']} stacks: begun "
                      f"before the late holds, {spent_text(trace, start, hold)}; "
                      f"dead +{(hold['died'] - hold['t']) / 1000.0:.1f} s")
            continue
        opened = opened_text(hold)
        external = hold["external"]
        given = (f"{HOLD_EXTERNALS[external['sp']]} from {trace.name(external.get('s'))} at "
                 f"{percent(health_at(hold, external['t']))} {(external['t'] - hold['t']) / 1000.0:+.1f} s"
                 if external else "no external")
        if not external and elected:
            given += f" ({elected_names(trace, elected, hold['t'], hold['end'])})"
        missed = ", a missed strike later" if hold["extended"] else ""
        print(f"  +{(hold['t'] - start) / 1000.0:6.1f} {trace.name(hold['tank'])} ({classes.get(hold['tank'], '?')}) "
              f"at {percent(hold['hp'])}, {hold['stacks']} stacks{missed}: {opened}; {given}; {hold_end_text(hold)}")
    picks = [note for note in notes(trace, HOLD_PICK) if note["t"] >= start]
    probe = (f"; the opening's pick none {sum(1 for note in picks if str(note.get('txt')) == 'none')} ({HOLD_PICK})"
             if picks else f"; no {HOLD_PICK} probe")
    early = sum(1 for hold in holds if not hold["late"] and hold["died"] is not None)
    extended = sum(1 for hold in holds if hold["late"] and hold["extended"])
    noted = sum(1 for note in notes(trace, HOLD_EXTENDED) if note["t"] >= start)
    locked = sum(1 for hold in holds if hold["locked"])
    print(f"  late holds {late_counts(holds)}; paladins due under Avenging Wrath's marker {locked}{probe}; holder "
          f"dead in a hold begun before them {early}; after a missed strike {extended} ({HOLD_EXTENDED} {noted})")
    used = {id(rec) for hold in holds if hold["late"] for rec in [hold["opener"], *hold["fallbacks"]] if rec}
    held_back = {**HOLD_HELD_BACK, DIVINE_SHIELD: "Divine Shield"}
    given = {id(hold["external"]) for hold in holds if hold["late"] and hold["external"]}
    tanks = tanks_of(trace)
    healers = {guid for guid, role in trace.roles.items() if role == "heal"}
    paired = [(snap["t"], sum(1 for row in snap.get("u", []) if row[0] in tanks and (row[5] or 0) > 0) >= 2)
              for snap in frames(trace) if snap["t"] >= start]
    stamps = [t for t, _ in paired]
    spent = {True: collections.Counter(), False: collections.Counter()}
    for rec in trace.of("cast"):
        if rec["t"] < start or rec.get("tr"):
            continue
        pair = bool(paired) and paired[max(bisect.bisect_right(stamps, rec["t"]) - 1, 0)][1]
        if rec.get("s") in tanks and rec.get("sp") in held_back and id(rec) not in used:
            spent[pair][f"{held_back[rec['sp']]} by a tank"] += 1
        elif rec.get("s") in healers and rec.get("sp") in HOLD_EXTERNALS and id(rec) not in given:
            spent[pair][f"{HOLD_EXTERNALS[rec['sp']]} on a {trace.role(rec.get('tgt'))}"] += 1
    listed = {pair: ", ".join(f"{name} {n}" for name, n in counts.most_common()) or "none"
              for pair, counts in spent.items()}
    print(f"  phase 2 outside the late holds with two tanks up: {listed[True]}; with fewer: {listed[False]}")


def show_holds(trace: Trace) -> None:
    print("TANK HOLDS")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    boss = thorim_guid(trace)
    classes = {member.get("g"): CLASS_NAMES.get(member.get("c"), "?") for member in trace.header.get("roster", [])}
    damage = [rec for rec in trace.of("dmg") if rec["t"] >= start]
    heals = [rec for rec in trace.of("heal") if rec["t"] >= start]
    for hold in tank_holds(trace, start):
        tank, begin, end = hold["tank"], hold["t"], hold["end"]
        span = max((end - begin) / 1000.0, 0.1)
        took = [rec for rec in damage if rec.get("d") == tank and begin <= rec["t"] < end]
        swings = sum(1 for rec in took if rec.get("s") == boss and not rec.get("sp"))
        rates = [sum(rec.get("a", 0) for rec in took), sum(rec.get("ab", 0) for rec in took),
                 sum(rec.get("a", 0) - rec.get("oh", 0) for rec in heals
                     if rec.get("d") == tank and begin <= rec["t"] < end)]
        taken, absorbed, healed = (f"{total / span / 1000.0:.1f}k/s" for total in rates)
        low = next((t for t, hp in hold["health"] if hp < HOLD_LOW_PCT), None)
        dipped = f", under {HOLD_LOW_PCT:.0f}% from {(low - begin) / 1000.0:+.1f} s" if low is not None else ""
        cover = [HOLD_COOLDOWNS[hold["opener"]["sp"]]] if hold["opener"] else []
        cover += [HOLD_FALLBACKS[rec["sp"]] for rec in hold["fallbacks"]]
        cover += [HOLD_EXTERNALS[hold["external"]["sp"]]] if hold["external"] else []
        cover += [f"Hand of Sacrifice from a {trace.role(hold['hand'].get('s'))}"] if hold["hand"] else []
        missed = ", a missed strike later" if hold["extended"] else ""
        died = f"; dead {(hold['died'] - begin) / 1000.0:+.1f} s" if hold["died"] is not None else ""
        print(f"  +{(begin - start) / 1000.0:6.1f} {trace.name(tank)} ({classes.get(tank, '?')}), {hold['stacks']} "
              f"stacks{missed}, {span:.1f} s: swings landed {swings}, {taken} taken, {absorbed} absorbed, {healed} "
              f"healed; lowest {percent(lowest(hold))}{dipped}; {', '.join(cover) or 'no cooldown'}{died}")


def elected_names(trace: Trace, notes_at: list[tuple[int, int]], begin: int, end: int) -> str:
    before = [guid for t, guid in notes_at if t <= begin][-1:]
    named = sorted({trace.name(guid) for guid in before + [guid for t, guid in notes_at if begin < t < end] if guid})
    return f"{', '.join(named)} elected" if named else "nobody elected"


def hand_kind(trace: Trace, hold: dict) -> str:
    if trace.role(hold["hand"].get("s")) == "tank":
        return "waiting tank"
    return "shielded damage dealer" if hold["shield"] else "unshielded damage dealer"


def show_hands(trace: Trace) -> None:
    print("HANDS OF SACRIFICE")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    classes = {member.get("g"): CLASS_NAMES.get(member.get("c"), "?") for member in trace.header.get("roster", [])}
    elected = [(note["t"], int(note["txt"])) for note in notes(trace, HAND_CASTER) if str(note.get("txt")).isdigit()]
    holds = tank_holds(trace, start)
    first = first_tank_death(trace, start)
    bare = [hold for hold in holds if hold["bare"]]
    for hold in bare:
        hand, shield = hold["hand"], hold["shield"]
        if hand:
            caster = hand.get("s")
            row = next((row for snap in reversed(frames(trace)) if snap["t"] <= hand["t"]
                        for row in snap.get("u", []) if row[0] == caster), None)
            shielded = f", shielded {(shield['t'] - hand['t']) / 1000.0:+.1f} s" if shield else ""
            given = (f"Hand of Sacrifice from {trace.name(caster)} ({hand_kind(trace, hold)}) at "
                     f"{percent(row[5] if row else None)} {(hand['t'] - hold['t']) / 1000.0:+.1f} s{shielded}, the "
                     f"holder at {percent(health_at(hold, hand['t']))}")
            if hold["again"]:
                given += (f", again from {trace.name(hold['again'].get('s'))} "
                          f"{(hold['again']['t'] - hold['t']) / 1000.0:+.1f} s")
        else:
            given = "no Hand" + (f" ({elected_names(trace, elected, hold['t'], hold['end'])})" if elected else "")
        print(f"  +{(hold['t'] - start) / 1000.0:6.1f} {trace.name(hold['tank'])} ({classes.get(hold['tank'], '?')}) "
              f"at {percent(hold['hp'])}, {hold['stacks']} stacks: {given}; {hold_end_text(hold)}")
    counted = [hold for hold in bare if first is None or hold["t"] < first]
    handed = [hold for hold in counted if hold["hand"]]
    plain = [hold for hold in counted if not hold["hand"]]
    again = [hold for hold in counted if hold["again"]]
    kinds = collections.Counter(hand_kind(trace, hold) for hold in handed)
    wait = quantile([hold["hand"]["t"] - hold["t"] for hold in handed], 0.5)
    print(f"  to the first tank death: bare holds {len(counted)}; a Hand {len(handed)} ("
          + ", ".join(f"{kind} {kinds[kind]}" for kind in ("shielded damage dealer", "unshielded damage dealer",
                                                            "waiting tank"))
          + f"), p50 {'-' if wait is None else f'{wait / 1000.0:+.1f} s'}, holder dead {dead_holds(handed)}, past "
          f"{LATE_HOLD_TAIL_MS // 1000} s {sum(1 for hold in handed if died_late(hold))}; none {len(plain)}, holder "
          f"dead {dead_holds(plain)}; a second Hand {len(again)}, holder dead {dead_holds(again)}")
    end = first if first is not None else math.inf
    paladins = {guid for guid, name in classes.items() if name == "paladin" and trace.role(guid) != "heal"}
    dealers = paladins - tanks_of(trace)
    casts = [rec for rec in trace.of("cast")
             if rec.get("s") in paladins and not rec.get("tr") and start <= rec["t"] < end]
    hands = [rec for rec in casts if rec.get("sp") == HAND_OF_SACRIFICE]
    used = {id(hold["hand"]) for hold in handed} | {id(hold["again"]) for hold in again}
    deaths = [(death["g"], death["t"]) for death in combat_deaths(trace)]
    fell = sum(1 for hold in handed if any(guid == hold["hand"].get("s") and
                                           hold["hand"]["t"] <= t <= hold["hand"]["t"] + HAND_DEAD_MS
                                           for guid, t in deaths))
    shields = [rec for rec in casts if rec.get("sp") == DIVINE_SHIELD and rec.get("s") in dealers]
    idle = sum(1 for rec in shields
               if not any(hand["s"] == rec["s"] and rec["t"] <= hand["t"] <= rec["t"] + HAND_SHIELD_MS
                          for hand in hands))
    charges = sorted(rec["t"] for rec in trace.of("cast") if rec.get("s") == thorim_guid(trace)
                     and rec.get("sp") == LIGHTNING_CHARGE_BUFF and rec["t"] >= start)
    late, near = (charges[count - 1] if len(charges) >= count else math.inf
                  for count in (LATE_HOLD_STACKS, HAND_RESERVE_STACKS))
    other = sum(1 for rec in hands if rec["t"] >= late and id(rec) not in used)
    wraths = sum(1 for rec in casts if rec.get("sp") == AVENGING_WRATH and rec.get("s") in dealers and rec["t"] >= near)
    vetoes = sum(1 for rec in trace.of("veto") if rec.get("m") == HAND_WRATH_HOLD and start <= rec["t"] < end)
    reserves = [next((note for note in notes(trace, key)
                      if note["t"] >= start and str(note.get("txt")).isdigit() and int(note["txt"])), None)
                for key in HAND_RESERVES]
    kept = ", ".join(f"{trace.name(int(note['txt']))} from +{(note['t'] - start) / 1000.0:.1f} s"
                     for note in reserves if note) or "nobody"
    print(f"  casters dead within {HAND_DEAD_MS // 1000} s {fell}; Divine Shields by a damage dealer {len(shields)}, "
          f"with no Hand within {HAND_SHIELD_MS // 1000} s {idle}; other Hands by these paladins from "
          f"{LATE_HOLD_STACKS} stacks {other}")
    print(f"  kept off Avenging Wrath first: {kept}; Avenging Wraths by a damage dealer from {HAND_RESERVE_STACKS} "
          f"stacks {wraths}; `{HAND_WRATH_HOLD}` veto rows {vetoes}")


def mana_at(snaps: list[dict], stamps: list[int], guid, when: int):
    index = bisect.bisect_right(stamps, when) - 1
    row = next((row for row in snaps[index].get("u", []) if row[0] == guid), None) if index >= 0 else None
    return row[6] if row and len(row) > 6 and row[5] > 0 else None


def show_innervates(trace: Trace) -> None:
    print("INNERVATES")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    snaps = frames(trace)
    stamps = [snap["t"] for snap in snaps]
    counts = collections.Counter()
    for rec in trace.of("cast"):
        if rec.get("sp") != INNERVATE or rec.get("tr") or rec["t"] < start:
            continue
        caster, target = rec.get("s"), rec.get("tgt")
        own, before = (mana_at(snaps, stamps, guid, rec["t"]) for guid in (caster, target))
        after = mana_at(snaps, stamps, target, rec["t"] + INNERVATE_LOOK_MS)
        on = "itself" if target == caster else f"{trace.name(target)} ({trace.role(target)}) at {percent(before)}"
        print(f"  +{(rec['t'] - start) / 1000.0:6.1f} {trace.name(caster)} ({trace.role(caster)}) at {percent(own)} on "
              f"{on}, {percent(after)} {INNERVATE_LOOK_MS // 1000} s later")
        counts["casts"] += 1
        counts["itself"] += target == caster
        counts["healer"] += target != caster and trace.role(target) == "heal"
        counts["dealer"] += target != caster and trace.role(target) == "heal" and trace.role(caster) == "ranged"
    vetoes = sum(1 for rec in trace.of("veto") if rec.get("m") == INNERVATE_HOLD and rec["t"] >= start)
    print(f"  all: casts {counts['casts']}, on another healer {counts['healer']} (by a ranged damage dealer "
          f"{counts['dealer']}), on itself {counts['itself']}; `{INNERVATE_HOLD}` veto rows {vetoes}")


def dead_holds(holds: list[dict]) -> int:
    return sum(1 for hold in holds if hold["died"] is not None)


def tank_flips(trace: Trace, start: int) -> list[dict]:
    end = first_tank_death(trace, start)
    tanks = tanks_of(trace)
    shields = aura_spans(trace, (DIVINE_SHIELD,), tanks)
    debuffs = strike_debuffs(trace)
    taunts = [rec for rec in trace.of("cast") if rec.get("sp") in TAKE_TAUNTS and not rec.get("tr")]
    holds = [hold for hold in tank_holds(trace, start) if not hold["extended"]]
    flips = []
    for before, hold in zip(holds, holds[1:]):
        when, taker = hold["t"], hold["tank"]
        if when < start + SETTLED_MS or (end is not None and when >= end):
            continue
        if any(rec.get("s") == taker and when + FLIP_TAUNT_MS[0] <= rec["t"] <= when + FLIP_TAUNT_MS[1]
               for rec in taunts):
            continue
        struck = next((begin for begin, stop in debuffs.get(taker, [])
                       if begin <= when and (stop is None or when < stop)), None)
        flips.append({"t": when, "from": before["tank"], "to": taker, "held": hold["end"] - when,
                      "shielded": covered(shields.get(before["tank"], []), when),
                      "struck": None if struck is None else when - struck})
    return flips


def show_flips(trace: Trace) -> None:
    print("TANK FLIPS")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    classes = {member.get("g"): CLASS_NAMES.get(member.get("c"), "?") for member in trace.header.get("roster", [])}
    flips = tank_flips(trace, start)
    for flip in flips:
        why = "under the holder's Divine Shield" if flip["shielded"] else "on threat"
        struck = "" if flip["struck"] is None else f", struck {flip['struck'] / 1000.0:.1f} s before"
        print(f"  +{(flip['t'] - start) / 1000.0:6.1f} {trace.name(flip['from'])} ({classes.get(flip['from'], '?')}) to "
              f"{trace.name(flip['to'])} ({classes.get(flip['to'], '?')}){struck}: {why}, held "
              f"{flip['held'] / 1000.0:.1f} s")
    boss = thorim_guid(trace)
    tanks = tanks_of(trace)
    end = first_tank_death(trace, start)
    snaps = frames(trace)
    stamps = [snap["t"] for snap in snaps]
    cast = holding = 0
    for rec in trace.of("cast"):
        if rec.get("s") not in tanks or rec.get("sp") != DIVINE_SHIELD or not start <= rec["t"] < (end or math.inf):
            continue
        cast += 1
        index = bisect.bisect_right(stamps, rec["t"]) - 1
        spot = next((row for row in snaps[index].get("u", []) if row[0] == boss), None) if index >= 0 else None
        holding += bool(spot and len(spot) > 7 and spot[7] == rec["s"])
    late = [flip for flip in flips if flip["t"] >= start + STRIKE_HEAL_FROM_MS]
    print(f"  to the first tank death: flips {len(flips)}, from +{STRIKE_HEAL_FROM_MS // 1000} s {len(late)}; under the "
          f"holder's Divine Shield {sum(1 for flip in flips if flip['shielded'])}, onto a struck tank "
          f"{sum(1 for flip in flips if flip['struck'] is not None)}; Divine Shields by a tank {cast}, while holding him "
          f"{holding}")


def holder_cast_text(reads: list[dict]) -> str:
    counts = holder_cast_counts(reads)
    hp = [read["other hp"] for read in reads if read["other hp"] is not None]
    on_him = f" ({counts['holder'] / len(reads):.0%})" if reads else ""
    return (f"casts {len(reads)}, on him {counts['holder']}{on_him}, dispels {counts['dispel']}, "
            f"wand {counts['wand']}, on others {counts['other']} (their health p50 {percent(quantile(hp, .5))}), "
            f"on enemies {counts['enemy']}, untargeted {counts['untargeted']}")


def show_holderheals(trace: Trace) -> None:
    print("HEALER CASTS BY THE HOLDER'S HEALTH")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    until = first_tank_death(trace, start)
    reads = holder_cast_reads(trace, start)
    end = f"the first tank death (+{(until - start) / 1000.0:.1f} s)" if until is not None else "the end"
    print(f"  +{SETTLED_MS // 1000} s to {end}, Thorim on a tank:")
    classes = {member.get("g"): CLASS_NAMES.get(member.get("c"), "?") for member in trace.header.get("roster", [])}
    for _, label in HOLDER_BANDS:
        band = [read for read in reads if read["band"] == label]
        print(f"  holder {label}: {holder_cast_text(band)}")
        by_healer = collections.defaultdict(list)
        for read in band:
            by_healer[read["healer"]].append(read)
        for guid, mine_reads in sorted(by_healer.items(), key=lambda item: trace.name(item[0])):
            counts = holder_cast_counts(mine_reads)
            print(f"    {trace.name(guid)} ({classes.get(guid, '?')}) {len(mine_reads)}: on him {counts['holder']}, "
                  f"dispels {counts['dispel']}, wand {counts['wand']}")
    holds = sum(1 for rec in trace.of("veto") if rec.get("m") == DISPEL_HOLD and rec["t"] >= start)
    print(f"  `{DISPEL_HOLD}` veto rows in phase 2: {holds}")


def gauntlet_marks(trace: Trace) -> dict:
    marks = {"lever": next((note["t"] for note in notes(trace, "thorim.leverpulled")), None),
             "dominion": next((rec["t"] for rec in trace.of("cast") if rec.get("sp") == TOUCH_OF_DOMINION), None)}
    seen: dict = {}
    snaps = frames(trace)
    for snap in snaps:
        for row in snap.get("u", []):
            entry = trace.entries.get(row[0])
            if entry not in (NPC_RUNIC_COLOSSUS, NPC_RUNE_GIANT):
                continue
            mark = seen.setdefault(entry, {"engaged": None, "last": None, "hp": None})
            if mark["engaged"] is None and row[5] < ENGAGED_HP:
                mark["engaged"] = snap["t"]
            mark["last"], mark["hp"] = snap["t"], row[5]
    final = snaps[-1]["t"] if snaps else None
    for entry, key in ((NPC_RUNIC_COLOSSUS, "colossus"), (NPC_RUNE_GIANT, "giant")):
        mark = seen.get(entry, {})
        gone = mark.get("last") is not None and mark["last"] != final and mark["hp"] < DEAD_HP
        marks[key] = mark.get("engaged")
        marks[key + " dead"] = mark["last"] if gone else None
    return marks


def span_s(first, second) -> str:
    return "-" if first is None or second is None else f"{(second - first) / 1000.0:.1f}"


def show_gauntlet(trace: Trace) -> None:
    print("GAUNTLET")
    if not mine(trace):
        return
    marks = gauntlet_marks(trace)
    start = phase2_start(trace)
    lever = clock(marks["lever"]) if marks["lever"] is not None else "-"
    print(f"  lever {lever}; Colossus engaged {span_s(marks['lever'], marks['colossus'])} s after it, dead after "
          f"{span_s(marks['colossus'], marks['colossus dead'])} s; Giant engaged "
          f"{span_s(marks['colossus dead'], marks['giant'])} s later, dead after "
          f"{span_s(marks['giant'], marks['giant dead'])} s; phase 2 {span_s(marks['giant dead'], start)} s after his "
          f"death")
    mode = "never started" if start is None else ("hard mode" if hard_mode(trace) else "normal mode")
    print(f"  Touch of Dominion to phase 2 {span_s(marks['dominion'], start)} s of its {DOMINION_MS // 1000} s, {mode}")
    show_colossus_approach(trace, marks["colossus"])
    show_lever_openings(trace, marks["lever"])


def colossus_approach(trace: Trace, engaged) -> dict | None:
    deaths = [pack["to"] for pack in corridor_packs(trace)]
    if engaged is None or not deaths or None in deaths or max(deaths) > engaged:
        return None
    since = max(deaths)
    walks = collections.Counter()
    dodges = collections.Counter()
    for rec in trace.of("move"):
        if not rec.get("ok") or not since <= rec["t"] < engaged:
            continue
        if rec.get("by") == LEAD_MOVER:
            walks[rec.get("g")] += 1
        elif rec.get("by") == SMASH_DODGE:
            dodges[rec.get("g")] += 1
    leader = walks.most_common(1)[0][0] if walks else None
    return {"since": since, "leader": leader, "walks": walks[leader], "dodges": dodges[leader]}


def show_colossus_approach(trace: Trace, engaged) -> None:
    approach = colossus_approach(trace, engaged)
    if approach is None:
        return
    lead = ("no lead walk" if approach["leader"] is None else
            f"the lead {trace.name(approach['leader'])} walked {approach['walks']}x, "
            f"`{SMASH_DODGE}` {approach['dodges']}x")
    print(f"  Colossus engaged {span_s(approach['since'], engaged)} s after the last corridor pack died; {lead}")


def gate_arrivals(trace: Trace, since: int) -> dict:
    return {guid: next((t for t, x, y in rows if t >= since and dist2((x, y), GATE) <= GATE_NEAR), None)
            for guid, rows in track(trace, gauntlet_dps(trace), ("t", "x", "y")).items()}


def show_lever_openings(trace: Trace, lever) -> None:
    snaps = frames(trace)
    _, last = pack_stalls(trace, lever if lever is not None else (snaps[-1]["t"] if snaps else 0))
    for rec in trace.of("cast"):
        if rec.get("sp") != LEVER_OPENING:
            continue
        caster = rec.get("s")
        player = ", player" if caster in trace.humans else ""
        print(f"  Opening cast {clock(rec['t'])} by {trace.name(caster)} ({trace.role(caster)}{player}), "
              f"{span_s(last, rec['t'])} s after the last start-pack mob alive")
    if last is None or lever is None:
        return
    arrived = gate_arrivals(trace, last)
    early = sorted(guid for guid, when in arrived.items() if when is not None and when <= lever)
    late = sorted((when - lever, guid) for guid, when in arrived.items() if when is not None and when > lever)
    never = sorted(guid for guid, when in arrived.items() if when is None)
    print(f"  gate opened {span_s(last, lever)} s after the last start-pack mob alive, {len(early)} of {len(arrived)} "
          f"gauntlet damage dealers within {GATE_NEAR:.0f} yd of it; after: "
          + (", ".join(f"{trace.name(guid)} +{gap / 1000.0:.1f} s" for gap, guid in late) or "-")
          + "; never: " + (", ".join(trace.name(guid) for guid in never) or "-"))


def corridor_packs(trace: Trace) -> list[dict]:
    snaps = frames(trace)
    final = snaps[-1]["t"] if snaps else None
    home: dict = {}
    hurt: dict = {}
    alive: dict = {}
    for snap in snaps:
        for row in snap.get("u", []):
            if trace.entries.get(row[0]) not in CORRIDOR_TRASH or len(row) < 6:
                continue
            home.setdefault(row[0], row[2])
            if row[5] < ENGAGED_HP:
                hurt.setdefault(row[0], snap["t"])
            if row[5] > 0:
                alive[row[0]] = snap["t"]
    packs = []
    for number, low, high in ((1, PACK_SPLIT_Y, math.inf), (2, RAMP_Y, PACK_SPLIT_Y)):
        members = [guid for guid, y in home.items() if low <= y < high]
        engaged = [hurt[guid] for guid in members if guid in hurt]
        if not engaged:
            continue
        lasts = [alive.get(guid) for guid in members]
        dead = max(lasts) if all(last is not None and last != final for last in lasts) else None
        packs.append({"pack": number, "members": set(members), "from": min(engaged), "to": dead,
                      "end": dead if dead is not None else final})
    return packs


def gauntlet_squad(trace: Trace) -> set:
    return {note["g"] for note in notes(trace, "thorim.squad") if str(note.get("txt")) == GAUNTLET_SQUAD}


def balcony_reached(rows: list[tuple], since: int, spot) -> int | None:
    return next((t for t, x, y, z in rows
                 if t >= since and z > FLOOR_Z and (dist2((x, y), spot) <= BALCONY_NEAR or y > spot[1])), None)


def first_of(marks: dict):
    return min(((when, guid) for guid, when in marks.items() if when is not None), default=(None, None))


def balcony_run(trace: Trace, died: int | None, start: int | None) -> dict:
    rows = track(trace, gauntlet_squad(trace), ("t", "x", "y", "z")) if died is not None else {}
    trigger = {guid: balcony_reached(spots, died, BALCONY_TRIGGER) for guid, spots in rows.items()}
    jump = {guid: balcony_reached(spots, died, BALCONY_JUMP) for guid, spots in rows.items()
            if trace.role(guid) == "tank"}
    (first, scout), (edge, tank) = first_of(trigger), first_of(jump)
    down = None
    if start is not None and tank is not None:
        down = next((t for t, _, _, z in rows[tank] if t >= max(start, edge) and z < FLOOR_Z), None)
    return {"first": first, "scout": scout, "edge": edge, "tank": tank, "down": down}


def balcony_release(trace: Trace, start: int) -> int | None:
    seen = [(note["t"], int(note["txt"])) for note in notes(trace, BALCONY_RELEASE)]
    return next((why for when, why in reversed(seen) if when <= start), 0 if seen else None)


def tank_depth(trace: Trace, pack: dict) -> float | None:
    tanks = {guid for guid in gauntlet_squad(trace) if trace.role(guid) == "tank"}
    return quantile([y for rows in track(trace, tanks, ("t", "y")).values() for t, y in rows
                     if pack["from"] + PACK_SETTLED_MS <= t <= pack["end"]], 0.5)


def show_pace(trace: Trace) -> None:
    print("PACE")
    if not mine(trace):
        return
    marks = gauntlet_marks(trace)
    start = phase2_start(trace)
    packs = {pack["pack"]: pack for pack in corridor_packs(trace)}
    first, second = packs.get(1), packs.get(2)
    print(f"  gate to pack 1 {span_s(marks['lever'], first and first['from'])} s; pack 1 dead to pack 2 "
          f"{span_s(first and first['to'], second and second['from'])} s; pack 2 dead to the Colossus "
          f"{span_s(second and second['to'], marks['colossus'])} s")
    both = max(0, first["end"] - second["from"]) if first and second else 0
    depths = [(number, tank_depth(trace, pack)) for number, pack in packs.items()]
    print(f"  two packs up {both / 1000.0:.1f} s; the tank's y "
          + (", ".join(f"pack {number} {'-' if y is None else f'{y:.0f}'}" for number, y in depths) or "-"))
    run = balcony_run(trace, marks["giant dead"], start)
    print(f"  Giant dead to the first bot at the trigger {span_s(marks['giant dead'], run['first'])} s"
          + (f" ({trace.name(run['scout'])})" if run["scout"] is not None else "")
          + f", to the tank at the jump {span_s(marks['giant dead'], run['edge'])} s"
          + (f" ({trace.name(run['tank'])})" if run["tank"] is not None else ""))
    why = balcony_release(trace, start) if start is not None else None
    if start is None:
        reason = "never started"
    elif why is None:
        reason = f"started, no `{BALCONY_RELEASE}` probe"
    else:
        reason = f"started {BALCONY_RELEASES.get(why, why)}"
    print(f"  phase 2 {reason}; the first bot waited {span_s(run['first'], start)} s for it, the tank in the arena "
          f"{span_s(start, run['down'])} s after it; Touch of Dominion to phase 2 {span_s(marks['dominion'], start)} s, "
          + ("hard mode" if hard_mode(trace) else "normal mode"))
    squad = gauntlet_squad(trace)
    gained = [rec for rec in trace.of("aura") if not rec.get("r") and rec.get("d") in squad]
    died = marks["giant dead"]
    speeds = collections.Counter(RUN_SPEEDS[rec["sp"]] for rec in gained if rec.get("sp") in RUN_SPEEDS
                                 and died is not None and died <= rec["t"] and (start is None or rec["t"] <= start))
    caught = []
    for rec in gained:
        if rec.get("sp") in PARALYTIC_FIELD:
            spot = at(trace, rec["d"], rec["t"])
            caught.append(trace.name(rec["d"]) + (f" at ({spot[0]:.1f}, {spot[1]:.1f})" if spot else ""))
    early = sum(1 for death in combat_deaths(trace) if start is None or death["t"] < start)
    print("  on the run: " + ", ".join(f"{name} {speeds[name]}" for name in RUN_SPEEDS.values())
          + "; caught in a Paralytic Field: " + (", ".join(caught) or "-") + f"; deaths before phase 2: {early}")


def acolyte_standoff(trace: Trace, pack: dict, melee: set) -> float:
    seconds = 0.0
    previous = None
    for snap in frames(trace):
        if snap["t"] < pack["from"] or snap["t"] > pack["end"]:
            continue
        gap = min(snap["t"] - previous, STANDOFF_GAP_MS) / 1000.0 if previous is not None else 0.0
        previous = snap["t"]
        rows = {row[0]: row for row in snap.get("u", [])}
        for guid in melee:
            row = rows.get(guid)
            if row is None or len(row) < 9 or row[5] <= 0 or row[8] or row[7] not in pack["members"]:
                continue
            target = rows.get(row[7])
            if (target is not None and trace.entries.get(row[7]) == CORRIDOR_ACOLYTE
                    and dist2(row[1:3], target[1:3]) > ACOLYTE_STANDOFF):
                seconds += gap
    return seconds


def smash_depth(x: float) -> float:
    if x > SMASH_MIDDLE_X:
        return x - (SMASH_LEFT_HAND_X + SMASH_CLEARANCE)
    return (SMASH_RIGHT_HAND_X - SMASH_CLEARANCE) - x


def show_corridor(trace: Trace) -> None:
    print("CORRIDOR")
    if not mine(trace):
        return
    packs = corridor_packs(trace)
    if not packs:
        print("  no corridor pack fought")
        return
    squad = {note["g"] for note in notes(trace, "thorim.squad") if str(note.get("txt")) == GAUNTLET_SQUAD}
    dps = gauntlet_dps(trace)
    spans = [(pack["from"], pack["end"]) for pack in packs]
    rows = track(trace, squad, ("t", "moving", "dealt"))

    def dealt_at(guid, when):
        before = [sample[2] for sample in rows.get(guid, []) if sample[0] <= when]
        return before[-1] if before else 0

    melee = {guid for guid in squad if trace.role(guid) == "melee"}
    for pack, (start, end) in zip(packs, spans):
        seconds = max((end - start) / 1000.0, 1.0)
        dealt = sum(dealt_at(guid, end) - dealt_at(guid, start) for guid in squad)
        moving = [sample[1] for guid in dps for sample in rows.get(guid, []) if start <= sample[0] <= end]
        share = 100.0 * sum(1 for flag in moving if flag) / len(moving) if moving else 0.0
        print(f"  pack {pack['pack']} engaged {clock(start)}, dead after {span_s(pack['from'], pack['to'])} s, squad "
              f"{dealt / seconds / 1000.0:.1f}k/s, damage dealers moving {share:.0f}%, melee standing off the "
              f"Acolyte {acolyte_standoff(trace, pack, melee):.1f} bot-s")

    def fighting(when):
        return any(start <= when <= end for start, end in spans)

    crossings = collections.Counter()
    short = collections.Counter()
    before = collections.Counter()
    last_move: dict = {}
    for rec in trace.of("move"):
        guid = rec.get("g")
        if guid not in squad or not rec.get("ok"):
            continue
        if rec.get("by") == SMASH_DODGE and fighting(rec["t"]) and "x" in rec:
            here = at(trace, guid, rec["t"])
            if here is not None:
                role = trace.role(guid)
                if dist2(here[:2], (rec["x"], rec["y"])) < SMASH_SHORT:
                    short[role] += 1
                    previous = last_move.get(guid)
                    before[previous.get("by") if previous else "-"] += 1
                else:
                    crossings[role] += 1
        last_move[guid] = rec

    def by_role(counter):
        return ", ".join(f"{role} {count}" for role, count in sorted(counter.items())) or "-"

    print(f"  Runic Smash dodges in the pack fights: crossings {sum(crossings.values())} ({by_role(crossings)}), "
          f"short re-dodges {sum(short.values())} ({by_role(short)}); the move before a re-dodge: "
          + (", ".join(f"{mover} {count}" for mover, count in before.most_common()) or "-"))
    def middle_band(entry, on_tank):
        fought = [row for pack in packs for snap in frames(trace) if pack["from"] <= snap["t"] <= pack["end"]
                  for row in snap.get("u", []) if row[0] in pack["members"] and trace.entries.get(row[0]) == entry
                  and len(row) > 7 and row[5] > 0 and (not on_tank or trace.role(row[7]) == "tank")]
        inside = sum(1 for row in fought if smash_depth(row[1]) < 0)
        return f"{100.0 * inside / len(fought) if fought else 0.0:.0f}% of {len(fought)} rows"

    vetoes = collections.Counter(rec.get("m") for rec in trace.of("veto") if rec.get("m") in SMASH_HOLDS)
    print(f"  in the middle band both smashes reach: guards on a tank {middle_band(CORRIDOR_GUARD, True)}, the "
          f"acolyte {middle_band(CORRIDOR_ACOLYTE, False)}; "
          + ", ".join(f"`{hold}` vetoes {vetoes[hold]}" for hold in SMASH_HOLDS))


def on_rim(row) -> bool:
    return (row[3] >= RIM_Z and RIM_BOX[0] < row[1] < RIM_BOX[1] and RIM_BOX[2] < row[2] < RIM_BOX[3]
            and dist2(row[1:3], ARENA_CENTRE) >= RIM_RADIUS)


def rim_stretches(trace: Trace, end: int) -> list[dict]:
    began: dict = {}
    stretches = []

    def close(guid):
        stretch = began.pop(guid)
        if stretch["to"] - stretch["from"] >= RIM_MIN_MS:
            stretches.append(stretch)

    for snap in frames(trace):
        if snap["t"] < 0:
            continue
        up = {}
        for row in snap.get("u", []):
            pack = trace.entries.get(row[0]) in START_PACK and snap["t"] <= end
            if len(row) > 5 and row[5] > 0 and (pack or row[0] in trace.roles) and on_rim(row):
                up[row[0]] = row
        for guid, row in up.items():
            stretch = began.setdefault(guid, {"g": guid, "from": snap["t"], "top": row})
            stretch["to"] = snap["t"]
            if row[3] > stretch["top"][3]:
                stretch["top"] = row
        for guid in [guid for guid in began if guid not in up]:
            close(guid)
    for guid in list(began):
        close(guid)
    return sorted(stretches, key=lambda stretch: stretch["from"])


def pack_stalls(trace: Trace, end: int) -> tuple[list[dict], int | None]:
    health: dict = {}
    stalls = []
    stall = None
    last = None
    for snap in frames(trace):
        if snap["t"] < 0 or snap["t"] > end:
            continue
        alive = {row[0]: row[5] for row in snap.get("u", [])
                 if trace.entries.get(row[0]) in START_PACK and len(row) > 5 and row[5] > 0}
        hurt = any(guid not in health or hp < health[guid] for guid, hp in alive.items())
        gone = any(guid not in alive for guid in health)
        health = alive
        if alive:
            last = snap["t"]
        if stall and (hurt or gone or not alive):
            stalls.append(stall)
            stall = None
        if alive and not hurt:
            stall = stall or {"from": snap["t"], "alive": sorted(alive)}
            stall["to"] = snap["t"]
    if stall:
        stalls.append(stall)
    return [stall for stall in stalls if stall["to"] - stall["from"] >= PACK_STALL_MS], last


def show_startpack(trace: Trace) -> None:
    print("START PACK")
    if not mine(trace):
        return
    snaps = frames(trace)
    if not snaps:
        print("  no snapshots")
        return
    lever = gauntlet_marks(trace)["lever"]
    end = lever if lever is not None else snaps[-1]["t"]
    stalls, last = pack_stalls(trace, end)
    print(f"  lever {clock(lever) if lever is not None else 'never pulled'}; last pack mob alive "
          f"{clock(last) if last is not None else '-'}")
    stretches = rim_stretches(trace, end)
    moves = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok"):
            moves[rec.get("g")].append(rec)
    for stretch in stretches:
        guid, top = stretch["g"], stretch["top"]
        who = trace.name(guid)
        after = ""
        if guid in trace.roles:
            before = [rec for rec in moves[guid] if rec["t"] <= stretch["from"]]
            who += f" ({trace.role(guid)})"
            after = f", after {(before[-1].get('by') or '-') if before else '-'}"
        print(f"  {clock(stretch['from'])}-{clock(stretch['to'])} {who} "
              f"{(stretch['to'] - stretch['from']) / 1000.0:.1f} s on the rim, up to z {top[3]:.1f} at "
              f"({top[1]:.1f}, {top[2]:.1f}){after}")
    for stall in stalls:
        print(f"  {clock(stall['from'])}-{clock(stall['to'])} no pack mob losing health "
              f"{(stall['to'] - stall['from']) / 1000.0:.1f} s, alive: "
              + ", ".join(trace.name(guid) for guid in stall["alive"]))
    bots = [stretch for stretch in stretches if stretch["g"] in trace.roles]
    mobs = [stretch for stretch in stretches if stretch["g"] not in trace.roles]
    seconds = [sum(stretch["to"] - stretch["from"] for stretch in kind) / 1000.0 for kind in (mobs, bots, stalls)]
    sought = [note for note in notes(trace, PACK_SEEK) if str(note.get("txt")) != "0"]
    seeks, drops = (sum(1 for rec in trace.of("move") if rec.get("ok") and rec.get("by") == mover)
                    for mover in (PACK_SEEK_MOVER, RIM_DROP_MOVER))
    holds = sum(1 for rec in trace.of("veto") if rec.get("m") == RIM_FLEE_HOLD)
    print(f"  all: on the rim mobs {len(mobs)}, {seconds[0]:.1f} s, bots {len(bots)}, {seconds[1]:.1f} s; stalls of "
          f"{PACK_STALL_MS // 1000} s {len(stalls)}, {seconds[2]:.1f} s; `{PACK_SEEK}` latches {len(sought)}, "
          f"`{PACK_SEEK_MOVER}` moves {seeks}, `{RIM_DROP_MOVER}` jumps {drops}, `{RIM_FLEE_HOLD}` vetoes {holds}")


def gauntlet_dps(trace: Trace) -> set:
    squads = {note["g"]: str(note.get("txt")) for note in notes(trace, "thorim.squad")}
    return {guid for guid, squad in squads.items()
            if squad == GAUNTLET_SQUAD and trace.role(guid) in ("melee", "ranged")}


def giant_idle_stretches(trace: Trace, giant, start: int, end: int, dps: set) -> list[dict]:
    moves = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("g") in dps and rec.get("ok"):
            moves[rec["g"]].append(rec)
    began: dict = {}
    stretches = []
    last = None

    def close(guid):
        first, row, giant_row = began.pop(guid)
        if last - first < GIANT_IDLE_MS:
            return
        before = [rec for rec in moves[guid] if rec["t"] <= first]
        stretches.append({"g": guid, "from": first, "to": last,
                          "away": dist2(row[1:3], giant_row[1:3]) if giant_row else None,
                          "bearing": math.degrees(bearing(giant_row[1:3], row[1:3])) % 360 if giant_row else None,
                          "up": row[3] - giant_row[3] if giant_row else None,
                          "mover": (before[-1].get("by") or "-") if before else "-"})

    for snap in frames(trace):
        if snap["t"] < start:
            continue
        if snap["t"] > end:
            break
        rows = {row[0]: row for row in snap.get("u", []) if len(row) > 7}
        for guid in dps:
            row = rows.get(guid)
            idle = row is not None and row[5] > 0 and not row[7]
            if idle and guid not in began:
                began[guid] = (snap["t"], row, rows.get(giant))
            elif not idle and guid in began:
                close(guid)
        last = snap["t"]
    for guid in list(began):
        close(guid)
    return sorted(stretches, key=lambda stretch: stretch["from"])


def show_giantsight(trace: Trace) -> None:
    print("GIANT SIGHT")
    if not mine(trace):
        return
    marks = gauntlet_marks(trace)
    start, end = marks["giant"], marks["giant dead"]
    giant = next((guid for guid, entry in trace.entries.items() if entry == NPC_RUNE_GIANT), None)
    if giant is None or start is None or end is None:
        print("  no Rune Giant fight")
        return
    dps = gauntlet_dps(trace)
    stretches = giant_idle_stretches(trace, giant, start, end, dps)
    print(f"  Giant engaged {clock(start)}, dead {clock(end)} ({(end - start) / 1000.0:.1f} s); gauntlet damage dealers "
          f"{len(dps)}")
    for stretch in stretches:
        place = (f"{yd(stretch['away'])} yd from him at {stretch['bearing']:.0f} deg, {stretch['up']:+.1f} yd up"
                 if stretch["away"] is not None else "the Giant unseen")
        print(f"  {clock(stretch['from'])}-{clock(stretch['to'])} {trace.name(stretch['g'])} "
              f"({trace.role(stretch['g'])}) {(stretch['to'] - stretch['from']) / 1000.0:.1f} s, {place}, after "
              f"{stretch['mover']}")
    seconds = collections.Counter()
    for stretch in stretches:
        seconds[trace.role(stretch["g"])] += (stretch["to"] - stretch["from"]) / 1000.0
    steps = sum(1 for rec in trace.of("move") if rec.get("ok") and rec.get("by") == GIANT_SIGHT_STEP
                and start <= rec["t"] <= end)
    holds = sum(1 for rec in trace.of("veto") if rec.get("m") == GIANT_SIGHT_HOLD and start <= rec["t"] <= end)
    print(f"  all: stretches without a target over {GIANT_IDLE_MS // 1000} s {len(stretches)}, "
          f"{sum(seconds.values()):.1f} bot-seconds (melee {seconds['melee']:.1f}, ranged {seconds['ranged']:.1f}); "
          f"`{GIANT_SIGHT_STEP}` moves {steps}, `{GIANT_SIGHT_HOLD}` vetoes {holds}")


def ramp_adds(trace: Trace) -> dict | None:
    marks = gauntlet_marks(trace)
    since = marks["colossus dead"]
    giant = next((guid for guid, entry in trace.entries.items() if entry == NPC_RUNE_GIANT), None)
    if since is None or giant is None:
        return None
    snaps = frames(trace)
    final = snaps[-1]["t"] if snaps else None
    adds: dict = {}
    aggro = None
    for snap in snaps:
        if snap["t"] < since:
            continue
        rows = {row[0]: row for row in snap.get("u", []) if len(row) > 7}
        giant_row = rows.get(giant)
        summon_spots = [RUNE_GIANT_SPAWN[:2]] + ([giant_row[1:3]] if giant_row is not None else [])
        for guid, row in rows.items():
            if trace.entries.get(guid) not in RAMP_ADDS or row[2] >= RAMP_Y:
                continue
            add = adds.get(guid)
            if add is None:
                if row[5] <= 0:
                    continue
                summoned = any(dist2(row[1:3], spot) <= GIANT_SUMMON_NEAR for spot in summon_spots)
                add = adds[guid] = {"g": guid, "summoned": summoned, "engaged": None, "victim": None, "last": None,
                                    "at aggro": None}
            if add["engaged"] is None and (row[7] or row[5] < ENGAGED_HP):
                add["engaged"], add["victim"] = snap["t"], row[7]
            if row[5] > 0:
                add["last"] = snap["t"]
        if aggro is None and giant_row is not None and giant_row[7]:
            aggro = snap["t"]
            for guid, add in adds.items():
                row = rows.get(guid)
                if row is not None and row[5] > 0:
                    add["at aggro"] = (dist2(row[1:3], giant_row[1:3]), row[5])
    for add in adds.values():
        add["dead"] = add["last"] if add["last"] is not None and add["last"] != final else None
    return {"since": since, "aggro": aggro, "giant dead": marks["giant dead"],
            "adds": sorted(adds.values(), key=lambda add: (add["engaged"] is None, add["engaged"] or 0))}


def show_ramp(trace: Trace) -> None:
    print("RAMP")
    if not mine(trace):
        return
    ramp = ramp_adds(trace)
    if ramp is None or not ramp["adds"]:
        print("  no ramp fight")
        return
    since = ramp["since"]

    def after(when):
        return "-" if when is None else f"+{(when - since) / 1000.0:.1f} s"

    fortified = 0
    extra = 0.0
    for add in ramp["adds"]:
        gone = add["dead"] is not None and ramp["aggro"] is not None and add["dead"] <= ramp["aggro"]
        where = "dead already" if gone else "not seen"
        if add["at aggro"] is not None:
            away, health = add["at aggro"]
            where = f"{away:.1f} yd off him at {health:.0f}%"
            if away <= FORTIFICATION_RADIUS:
                fortified += 1
                extra += health / 100.0 * trace.maxhp.get(add["g"], 0)
                where += ", Runic Fortification"
        victim = f"{trace.name(add['victim'])} ({trace.role(add['victim'])})" if add["victim"] else "-"
        print(f"  {'summoned ' if add['summoned'] else ''}{trace.name(add['g'])} engaged {after(add['engaged'])} on "
              f"{victim}; at the Giant's engage {where}; dead {after(add['dead'])}")
    spawn = [add for add in ramp["adds"] if not add["summoned"]]
    deaths = [add["dead"] for add in spawn]
    dead = max(deaths) if deaths and None not in deaths else None
    print(f"  from the Colossus's death: Giant engaged {after(ramp['aggro'])}, ramp adds dead {after(dead)}, Giant "
          f"dead {after(ramp['giant dead'])}; Runic Fortification on {fortified}, +{extra / 1000.0:.0f}k health; "
          f"summoned by the Giant {len(ramp['adds']) - len(spawn)}")
    guards = [add["engaged"] for add in spawn
              if trace.entries.get(add["g"]) == NPC_IRON_HONOR_GUARD and add["engaged"] is not None]
    last_guard = max(guards) if guards else None
    print(f"  Giant engaged {span_s(last_guard, ramp['aggro'])} s after the last Iron Honor Guard engaged")


def gap_s(first, second) -> float | None:
    return None if first is None or second is None else (second - first) / 1000.0


def door_fight(trace: Trace, key: str, start, end) -> dict:
    """One giant's fight against his doors: `door` yd between them at his death, `lived`, `idle` seconds a living
    gauntlet damage dealer spent without a target, `faced` percent of his tank's steps with him in its front half,
    `reached` percent of the living melee's time within `GIANT_REACH` yd of him, `shot` percent of the living
    ranged's time standing with a target."""
    entry, doors = GIANT_DOORS[key]
    giant = next((guid for guid, known in trace.entries.items() if known == entry), None)
    out = dict.fromkeys((f"{key} door", f"{key} lived", f"{key} idle", f"{key} faced", f"{key} reached", f"{key} shot"))
    if giant is None or start is None or end is None:
        return out
    dps = gauntlet_dps(trace)
    tanks = {guid for guid in gauntlet_squad(trace) if trace.role(guid) == "tank"}
    idle = walked = faced = fought = reached = ranged = shot = 0
    before = None
    last: dict = {}
    for snap in frames(trace):
        if not start <= snap["t"] <= end:
            continue
        rows = {row[0]: row for row in snap.get("u", []) if len(row) > 8}
        gap = snap["t"] - before if before is not None else 0
        before = snap["t"]
        idle += gap * sum(1 for guid in dps if guid in rows and rows[guid][5] > 0 and not rows[guid][7])
        him = rows.get(giant)
        if him is None:
            continue
        out[f"{key} door"] = dist2(him[1:3], doors)
        for guid in dps:
            row = rows.get(guid)
            if row is None or row[5] <= 0:
                continue
            if trace.role(guid) == "melee":
                fought += gap
                reached += gap if dist2(row[1:3], him[1:3]) <= GIANT_REACH else 0
            elif guid in last:
                ranged += gap
                shot += gap if row[7] and dist2(row[1:3], last[guid][1:3]) <= GIANT_STILL else 0
        last = rows
        tank = rows.get(him[7]) if him[7] in tanks else None
        if tank is not None and tank[8]:
            walked += gap
            faced += gap if angle_off(bearing(tank[1:3], him[1:3]), tank[4]) <= FRONT_HALF_DEG else 0
    out[f"{key} lived"] = gap_s(start, end)
    out[f"{key} idle"] = idle / 1000.0 / len(dps) if dps else None
    out[f"{key} faced"] = 100.0 * faced / walked if walked else None
    out[f"{key} reached"] = 100.0 * reached / fought if fought else None
    out[f"{key} shot"] = 100.0 * shot / ranged if ranged else None
    return out


def doors_row(trace: Trace) -> dict:
    """What walking both giants back to their doors is judged by, one pull."""
    marks = gauntlet_marks(trace)
    start = phase2_start(trace)
    ramp = ramp_adds(trace) or {"aggro": None, "adds": []}
    died = [add["dead"] for add in ramp["adds"] if not add["summoned"]]
    adds_dead = max(died) if died and None not in died else None
    edge = balcony_run(trace, marks["giant dead"], start)["edge"]
    squad = gauntlet_squad(trace)
    row = {**door_fight(trace, "colossus", marks["colossus"], marks["colossus dead"]),
           **door_fight(trace, "giant", marks["giant"], marks["giant dead"]),
           "giant after adds": gap_s(adds_dead, marks["giant dead"]),
           "walk to giant": gap_s(marks["colossus dead"], ramp["aggro"]),
           "walk to jump": gap_s(marks["giant dead"], edge), "clock": gap_s(marks["colossus dead"], edge),
           "hard": start is not None and hard_mode(trace)}
    climbs = [note["t"] for note in notes(trace, GIANT_CLIMB) if str(note.get("txt")) == "1"]
    row["climb"] = gap_s(adds_dead, climbs[0]) if climbs else None
    row["at doors"] = None
    if adds_dead is not None and marks["giant dead"] is not None:
        tanks = {guid for guid in squad if trace.role(guid) == "tank"}
        near = [t for spots in track(trace, tanks, ("t", "x", "y", "z")).values() for t, x, y, z in spots
                if adds_dead <= t <= marks["giant dead"] and z > FLOOR_Z
                and dist2((x, y), GIANT_DOORS["giant"][1]) <= AT_DOORS]
        row["at doors"] = gap_s(adds_dead, min(near, default=None))
    hits = [(rec.get("sp"), trace.role(rec.get("d"))) for rec in trace.of("dmg") if rec.get("d") in squad]
    row["cast"] = collections.Counter(str(note.get("txt")) for note in notes(trace, GIANT_BURST))
    row["bursts"] = sum(row["cast"].values())
    row["smash hits"] = sum(len(landing["victims"]) for landing in smash_landings(trace))
    row["cone hits"] = sum(1 for spell, _ in hits if spell == COLOSSUS_SMASH)
    row["charges"] = sum(1 for spell, _ in hits if spell in CHARGE)
    row["stomps"] = sum(1 for spell, role in hits if spell in STOMP and role in ("ranged", "heal"))
    row["deaths"] = sum(1 for death in combat_deaths(trace)
                        if death["g"] in squad and (start is None or death["t"] < start))
    return row


def doors_text(rows: list[dict]) -> list[str]:
    lines = []
    for key, unit, text, was, aim in DOOR_AIMS:
        values = [row[key] for row in rows if row[key] is not None]
        spread = f" (p10 {quantile(values, 0.1):.1f}, p90 {quantile(values, 0.9):.1f}, n {len(values)})" \
            if len(values) > 1 else ""
        middle = f"{statistics.median(values):.1f}" if values else "-"
        lines.append(f"{middle} {unit} {text}{spread}; was {'-' if was is None else was}, aim {aim}")
    for key, text, was, aim in DOOR_COUNTS:
        lines.append(f"{sum(row[key] for row in rows) / max(len(rows), 1):.2f} {text} a pull; was {was}, aim {aim}")
    cast = sum((row["cast"] for row in rows), collections.Counter())
    if cast:
        lines.append(f"`{GIANT_BURST}`: " + ", ".join(f"{name} {count}" for name, count in cast.most_common()))
    climbs = [row["climb"] for row in rows if row["climb"] is not None]
    lines.append(f"`{GIANT_CLIMB}` in {len(climbs)} of {len(rows)} pull(s)"
                 + (f", {statistics.median(climbs):.1f} s after the last ramp add's death" if climbs else "")
                 + f"; hard mode kept in {sum(row['hard'] for row in rows)} of {len(rows)}")
    return lines


def show_doors(trace: Trace) -> None:
    print("DOORS")
    if not mine(trace):
        return
    for line in doors_text([doors_row(trace)]):
        print(f"  {line}")


def ahead_row(trace: Trace) -> dict | None:
    """What the heals timed before his swings are judged by, one pull; None before phase 2."""
    start = phase2_start(trace)
    if start is None:
        return None
    ends = trace.of("end")
    stop = ends[-1]["t"] if ends else trace.records[-1].get("t", start)
    first = first_tank_death(trace, start)
    held = first if first is not None else stop
    boss = thorim_guid(trace)
    tanks = tanks_of(trace)
    healed = UnderWay(trace, AHEAD, stop)
    swings = [(rec["t"], healed(rec["d"], rec["t"])) for rec in trace.of("dmg")
              if rec.get("s") == boss and rec.get("d") in tanks and rec["t"] >= start
              and rec.get("sp", 0) in (0, UNBALANCING_STRIKE)]
    healers = {guid for guid, role in trace.roles.items() if role == "heal"}
    mana = {}
    for mark in AHEAD_MANA_S:
        when = start + mark * 1000
        snap = next((snap for snap in frames(trace) if snap["t"] >= when), None) if when < held else None
        power = [row[6] for row in snap.get("u", []) if row[0] in healers and len(row) > 6 and row[5] > 0] if snap else []
        mana[mark] = sum(power) / len(power) if power else None
    return {**prediction_row(trace, AHEAD, SPIKE), "start": start, "ms": stop - start, "held": held - start,
            "under": (sum(under for _, under in swings), len(swings)),
            "bursts": [{**death, "under": healed(death["tank"], death["first"]),
                        "his": sum(rec["a"] for rec in death["hits"] if rec.get("s") == boss)}
                       for death in burst_deaths(trace) if death["t"] >= start],
            "mana": mana, "lost": sum(start <= death["t"] < held for death in combat_deaths(trace)),
            "hard": hard_mode(trace), "kill": bool(ends) and ends[-1].get("out") == "kill",
            "quality": quality_row(trace, AHEAD, SPIKE, [(start, stop)], {"Lightning Charge": (LIGHTNING_CHARGE,)})}


def show_ahead(trace: Trace) -> None:
    print("HEALS AHEAD")
    row = ahead_row(trace) if mine(trace) else None
    if row is None:
        return
    print(f"  {ahead_line([row], max(row['ms'] / 60000, 1 / 60))}")
    if row["healers"]:
        print("  casts ahead by healer: " + ", ".join(f"{trace.name(guid)} {count}"
                                                      for guid, count in row["healers"].most_common()))
    print(f"  {spike_line([row])}")
    print(f"  a cast heal under way at {share(*row['under'])} of his {row['under'][1]} hits on a tank")
    mana = "/".join("-" if row["mana"][mark] is None else f"{row['mana'][mark]:.0f}" for mark in AHEAD_MANA_S)
    print(f"  to the first tank death, +{row['held'] / 1000:.0f} s: healer mana at +120/+160 s {mana}%, "
          f"{row['lost']} raid death(s)")
    print(f"  tanks dead within 4 s from 60% or more, the raid up: {len(row['bursts'])}")
    for death in row["bursts"]:
        print(f"    +{(death['t'] - row['start']) / 1000:.1f} s {trace.name(death['tank'])}: {len(death['hits'])} hits "
              f"in {(death['t'] - death['first']) / 1000:.1f} s for {death['damage'] // 1000}k, "
              f"{death['his'] // 1000}k his; {'a' if death['under'] else 'no'} cast heal under way at the first")
    for line in quality_lines([row["quality"]]):
        print(f"  {line}")


def ahead_text(rows: list[dict]) -> list[str]:
    """`ahead_row` over a window's pulls, each figure beside its value before those heals and its aim."""
    bursts = [death for row in rows for death in row["bursts"]]
    under = [sum(row["under"][index] for row in rows) for index in (0, 1)]
    down = sum(bool(row["bursts"]) for row in rows)
    minutes = max(sum(row["ms"] for row in rows) / 60000, 1 / 60)
    held = max(sum(row["held"] for row in rows) / 60000, 1 / 60)
    lost = sum(row["lost"] for row in rows)
    mana = []
    for mark in AHEAD_MANA_S:
        values = [row["mana"][mark] for row in rows if row["mana"][mark] is not None]
        mana.append(f"{statistics.mean(values):.0f}% (n {len(values)})" if values else "-")
    spread = "" if not bursts else (
        f"; median {statistics.median_high(len(death['hits']) for death in bursts)} hits in "
        f"{statistics.median((death['t'] - death['first']) / 1000 for death in bursts):.1f} s for "
        f"{statistics.median(death['damage'] for death in bursts) / 1000:.0f}k, a cast heal under way at the first in "
        f"{sum(death['under'] for death in bursts)}")
    return [
        f"a tank dead within 4 s from 60% or more, the raid up: {down} of {len(rows)} pulls, {len(bursts)} "
        f"deaths{spread}; was {AHEAD_WAS['bursts']}, aim 8 of 30 at most",
        f"a cast heal under way at {share(*under)} of his {under[1]} hits on a tank; was {AHEAD_WAS['under']}, aim 60% "
        f"at least",
        f"hard mode kills {sum(row['kill'] and row['hard'] for row in rows)} of {len(rows)}; was {AHEAD_WAS['kills']}, "
        f"aim 24 of 30 at least",
        f"healer mana to the first tank death at +120 s {mana[0]}, at +160 s {mana[1]}; was {AHEAD_WAS['mana']}",
        f"raid deaths before the first tank death {lost / max(len(rows), 1):.2f} a pull, {lost / held:.2f} a minute; was "
        f"{AHEAD_WAS['lost']}",
        ahead_line(rows, minutes),
        spike_line(rows),
        *quality_lines([row["quality"] for row in rows], AHEAD_QUALITY),
    ]


def doors_window(rows: list[dict]) -> str:
    clocks = [row["clock"] for row in rows if row["clock"] is not None]
    return (f"Colossus dead to the tank at the jump {f'{statistics.median(clocks):.1f}' if clocks else '-'} s, hard mode "
            f"kept in {sum(row['hard'] for row in rows)}, squad deaths before phase 2 {sum(row['deaths'] for row in rows)}")


def ahead_window(rows: list[dict]) -> str:
    return (f"{sum(bool(row['bursts']) for row in rows)} with such a death, {sum(row['kill'] for row in rows)} kills, "
            f"{sum(row['kill'] and row['hard'] for row in rows)} in hard mode")


def opening_row(trace: Trace) -> dict | None:
    start = phase2_start(trace)
    if not mine(trace) or start is None:
        return None
    boss = thorim_guid(trace)
    away = [((t - start) / 1000.0, dist2((x, y), TANK_SPOT)) for t, x, y in track(trace, {boss}).get(boss, [])
            if start <= t < start + OPENING_LOOK_MS]
    loose = [t for t, gap in away if gap > OPENING_HOME]
    tanks = tanks_of(trace)
    until = start + OPENING_LOOSE_MS
    swings = [rec for rec in trace.of("dmg") if rec.get("s") == boss and start <= rec["t"] < until
              and rec.get("sp") in (0, None, UNBALANCING_STRIKE) and rec.get("d") in trace.roles]
    casts = [rec for rec in trace.of("cast") if start - OPENING_LEAD_MS <= rec["t"] < until and not rec.get("tr")]
    return {"home": (loose[-1] if loose else 0.0) if away and away[-1][1] <= OPENING_HOME else None,
            "off": sum(b - a for (a, gap), (b, _) in zip(away, away[1:]) if a >= OPENING_DUE_S and gap > OPENING_HOME),
            "loose": sum(rec["d"] not in tanks for rec in swings),
            "dead": sum(start <= death["t"] < until and death["g"] in trace.roles and death["g"] not in tanks
                        for death in combat_deaths(trace)),
            "lust": next(((rec["t"] - start) / 1000.0 for rec in casts
                          if rec.get("sp") in LUSTS and rec["t"] >= start), None),
            "redirects": sum(rec.get("sp") in REDIRECTS and rec.get("tgt") in tanks for rec in casts),
            "elsewhere": sum(rec.get("sp") in REDIRECTS and rec["t"] >= start and rec.get("tgt") not in tanks
                             for rec in casts),
            "face": sum(bool(rec.get("ok")) and rec.get("by") == "tank face" and rec["t"] >= start
                        for rec in trace.of("move"))}


def opening_text(rows: list[dict]) -> list[str]:
    count = len(rows)
    late = [row for row in rows if row["home"] is None or row["home"] > OPENING_LATE_S]
    homes = [row["home"] for row in rows if row["home"] is not None]
    lusts = [row["lust"] for row in rows if row["lust"] is not None]
    middle = lambda values: f"{statistics.median(values):.1f}" if values else "-"
    return [f"Thorim within {OPENING_HOME:.0f} yd of the tank spot for good at a median +{middle(homes)} s, after "
            f"+{OPENING_LATE_S:.0f} s in {len(late)} of {count} pulls; off it after +{OPENING_DUE_S:.0f} s "
            f"{sum(row['off'] for row in rows) / count:.1f} s a pull",
            f"swings and strikes on a non-tank to +{OPENING_LOOSE_MS // 1000} s {sum(row['loose'] for row in rows)}, "
            f"raiders but tanks dead {sum(row['dead'] for row in rows)}",
            f"Heroism at a median +{middle(lusts)} s, after +{OPENING_LATE_S:.0f} s in "
            f"{sum(value > OPENING_LATE_S for value in lusts)}",
            f"Misdirection and Tricks of the Trade on a tank {sum(row['redirects'] for row in rows)}, on anybody else "
            f"{sum(row['elsewhere'] for row in rows)}; tank face walks {sum(row['face'] for row in rows)}"]


def opening_window(rows: list[dict]) -> str:
    return (f"home late in {sum(row['home'] is None or row['home'] > OPENING_LATE_S for row in rows)}, "
            f"{sum(row['off'] for row in rows) / len(rows):.1f} s off the spot a pull, swings on a non-tank "
            f"{sum(row['loose'] for row in rows)}")


def show_opening(trace: Trace) -> None:
    print("OPENING")
    row = opening_row(trace)
    for line in opening_text([row]) if row else ["phase 2 never started"]:
        print(f"  {line}")


def campcone_row(trace: Trace) -> dict | None:
    start = phase2_start(trace)
    if not mine(trace) or start is None:
        return None
    boss = thorim_guid(trace)
    lits: list[int] = []
    for note in notes(trace, LIT_ORB):
        if str(note.get("txt")) not in ("", "0") and note["t"] >= start + CAMP_CONE_FROM_MS \
                and (not lits or note["t"] - lits[-1] > CAMP_CONE_MS):
            lits.append(note["t"])
    role = collections.defaultdict(list)
    for note in notes(trace, PHASE2_ROLE):
        role[note.get("g")].append((note["t"], note.get("txt")))

    def camp(guid, when):
        return next((txt for t, txt in reversed(role[guid]) if t <= when), None) == "ranged"

    orders = [rec for rec in trace.of("move") if rec.get("ok") and rec.get("by") in CAMP_GENERIC_MOVERS]
    ended = collections.defaultdict(list)
    for note in notes(trace, NOVA_STEP):
        if note.get("txt") == "none":
            ended[note.get("g")].append(note["t"])
    deaths = [(death["g"], death["t"]) for death in combat_deaths(trace)]
    row = {"orbs": len(lits), "hits": 0, "dead": 0, "generic": 0, "nova": 0, "orders": 0,
           "stays": sum(note.get("txt") == "stay" for note in notes(trace, CONE_STAY))}
    for lit in lits:
        window = [rec for rec in orders if lit <= rec["t"] <= lit + CAMP_CONE_MS and camp(rec["g"], rec["t"])]
        row["orders"] += len(window)
        for hit in trace.of("dmg"):
            guid = hit.get("d")
            if not lit <= hit["t"] <= lit + CAMP_CONE_MS or hit.get("s") != boss \
                    or hit.get("sp") != LIGHTNING_CHARGE or not camp(guid, hit["t"]):
                continue
            row["hits"] += 1
            row["dead"] += any(who == guid and hit["t"] - 100 <= t <= hit["t"] + 600 for who, t in deaths)
            row["generic"] += any(rec["g"] == guid for rec in window)
            row["nova"] += any(lit < t < hit["t"] for t in ended[guid])
    return row


def campcone_text(rows: list[dict]) -> list[str]:
    total = {key: sum(row[key] for row in rows) for key in rows[0]}
    return [f"{total['orbs']} lit orbs after +{CAMP_CONE_FROM_MS // 1000} s: Lightning Charge hit {total['hits']} camp "
            f"bots, {total['dead']} dead",
            f"of those hits after a class walk ({', '.join(CAMP_GENERIC_MOVERS)}) {total['generic']}, as a Frost Nova "
            f"step ended {total['nova']}",
            f"class walks of the camp under a lit orb {total['orders']}; stood where they were outside the cone "
            f"{total['stays']}"]


def campcone_window(rows: list[dict]) -> str:
    return f"camp hits {sum(row['hits'] for row in rows)}, dead {sum(row['dead'] for row in rows)}"


def show_campcone(trace: Trace) -> None:
    print("CAMP CONE")
    row = campcone_row(trace)
    for line in campcone_text([row]) if row else ["phase 2 never started"]:
        print(f"  {line}")


def novaroots_row(trace: Trace) -> dict | None:
    start = phase2_start(trace)
    if not mine(trace) or start is None:
        return None
    novas = FrostNovas(trace, start)
    orders = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok") and rec.get("g") in novas.camp:
            orders[rec["g"]].append((rec["t"], str(rec.get("by") or "no order")))
    row = {"rooted": 0, "back": 0, "hit": 0, "dead": 0, "movers": collections.Counter(),
           "holds": sum(note.get("txt") == "hold" for note in notes(trace, NOVA_HOLD))}
    for landed, spot in sif_landings(trace, start):
        read = novas.read(landed, spot)
        if read is None:
            continue
        root = landed + read["root"]
        row["rooted"] += len(read["rooted"])
        for guid in read["rooted"]:
            away = [dist2((x, y), spot) for when, x, y in novas.places.get(guid, []) if landed <= when <= root]
            if not away or max(away) < NOVA_CLEAR or away[-1] >= NOVA_CLEAR:
                continue
            row["back"] += 1
            row["hit"] += guid in read["hit"]
            row["dead"] += guid in read["dead"]
            row["movers"][next((by for when, by in reversed(orders[guid]) if when <= root), "no order")] += 1
    return row


def novaroots_text(rows: list[dict]) -> list[str]:
    total = {key: sum(row[key] for row in rows) for key in ("rooted", "back", "hit", "dead", "holds")}
    movers = sum((row["movers"] for row in rows), collections.Counter())
    listed = ", ".join(f"{name} {count}" for name, count in movers.most_common()) or "none"
    return [f"camp bots rooted {total['rooted']}, of them back in after they stood clear {total['back']} ({listed}); "
            f"the cone hit {total['hit']} of those, {total['dead']} dead; walks held for the root {total['holds']}"]


def novaroots_window(rows: list[dict]) -> str:
    return (f"rooted {sum(row['rooted'] for row in rows)}, back in {sum(row['back'] for row in rows)}, "
            f"dead {sum(row['dead'] for row in rows)}")


def show_novaroots(trace: Trace) -> None:
    print("NOVA ROOTS")
    row = novaroots_row(trace)
    for line in novaroots_text([row]) if row else ["phase 2 never started"]:
        print(f"  {line}")


def rebirths_row(trace: Trace) -> dict | None:
    start = phase2_start(trace)
    if not mine(trace) or start is None:
        return None
    rebirth = {spell for spell, name in trace.spells.items() if name == "Rebirth"}
    tries = [rec for rec in trace.of("act") if rec.get("a") in REBIRTH_ACTIONS and rec.get("vd") == "FAILED"]
    casts = [rec for rec in trace.of("cast") if rec.get("sp") in rebirth]
    first_tank = first_tank_death(trace, start)
    end = min(start + DEAD_LOOK_MS, first_tank or start + DEAD_LOOK_MS)
    dead, last = 0, None
    dealers = {guid for guid in trace.roles if trace.role(guid) in ("melee", "ranged")}
    for snap in frames(trace):
        if start <= snap["t"] <= end:
            if last is not None:
                lying = sum(row[0] in dealers and row[5] <= 0 for row in snap.get("u", []))
                dead += lying * min(snap["t"] - last, 1000)
            last = snap["t"]
    return {"casts": len(casts), "form": len(notes(trace, REBIRTH_FORM)), "failed": len(tries),
            "stuck": bool({rec.get("g") for rec in tries} - {rec.get("s") for rec in casts}), "dead": dead / 1000.0}


def rebirths_text(rows: list[dict]) -> list[str]:
    return [f"Rebirth cast {sum(row['casts'] for row in rows)} (out of a form {sum(row['form'] for row in rows)}), "
            f"failed tries {sum(row['failed'] for row in rows)}, pulls with a druid that tried and never cast "
            f"{sum(row['stuck'] for row in rows)}",
            f"damage dealers dead from phase 2 to +{DEAD_LOOK_MS // 1000} s or the first tank death "
            f"{sum(row['dead'] for row in rows) / len(rows):.0f} s a pull"]


def rebirths_window(rows: list[dict]) -> str:
    return (f"casts {sum(row['casts'] for row in rows)}, failed tries {sum(row['failed'] for row in rows)}, tried and "
            f"never cast in {sum(row['stuck'] for row in rows)}, dead {sum(row['dead'] for row in rows) / len(rows):.0f} "
            "s a pull")


def show_rebirths(trace: Trace) -> None:
    print("REBIRTHS")
    row = rebirths_row(trace)
    for line in rebirths_text([row]) if row else ["phase 2 never started"]:
        print(f"  {line}")


def camp_row(trace: Trace) -> dict | None:
    start = phase2_start(trace)
    if not mine(trace) or start is None:
        return None
    camp = {guid for guid, role in trace.roles.items() if role in ("ranged", "heal")}
    healers = {guid for guid in camp if trace.role(guid) == "heal"}
    released = {guid: start + CAMP_OPENING_MS for guid in camp}
    for note in notes(trace, OPENING_RELEASED):
        if note.get("g") in released and str(note.get("txt")) == "1":
            released[note["g"]] = min(released[note["g"]], note["t"])
    deaths = combat_deaths(trace)
    ends = trace.of("end")
    kill = bool(ends) and ends[-1].get("out") == "kill"
    fallen = sorted(death["t"] for death in deaths)
    stop = (fallen[CAMP_COLLAPSE_DEATHS - 1] if not kill and len(fallen) >= CAMP_COLLAPSE_DEATHS
            else frames(trace)[-1]["t"] if frames(trace) else start)
    walked: dict = {}
    seen = far = 0
    before: dict = {}
    for snap in frames(trace):
        if not start <= snap["t"] <= stop:
            continue
        here = {row[0]: (row[1], row[2]) for row in snap.get("u", [])
                if row[0] in camp and row[5] > 0 and row[3] < FLOOR_Z and snap["t"] >= released[row[0]]}
        for guid, spot in here.items():
            walked.setdefault(guid, 0.0)
            when, last = before.get(guid, (None, None))
            gap = min(snap["t"] - when, CAMP_FRAME_MS) / 1000.0 if when is not None else 0.0
            if gap > 0 and CAMP_WALK_YD_S < dist2(last, spot) / gap < CAMP_LEAP_YD_S:
                walked[guid] += gap
            others = [here[healer] for healer in healers if healer in here and healer != guid]
            if len(others) >= 2:
                seen += 1
                far += sum(dist2(spot, other) <= CAMP_HEALER_YD for other in others) < 2
        before = {guid: (snap["t"], spot) for guid, spot in here.items()}
    lost = {"chain": 0, "cone": 0}
    hits = [rec for rec in trace.of("dmg") if rec.get("d") in camp and start <= rec["t"] <= stop
            and (rec.get("sp") == LIGHTNING_CHARGE
                 or rec.get("sp") in CHAIN_LIGHTNING and rec["t"] >= start + CAMP_CHAIN_FROM_MS)]
    for death in deaths:
        blow = next((rec for rec in reversed(hits) if rec["d"] == death["g"]
                     and CAMP_DEATH_MS[0] <= rec["t"] - death["t"] <= CAMP_DEATH_MS[1]), None)
        if blow:
            lost["cone" if blow["sp"] == LIGHTNING_CHARGE else "chain"] += 1
    slots: dict = {}
    moves = 0
    for when, slot, spot in sorted(move for rows in camp_spot_moves(trace).values() for move in rows):
        moves += slot in slots and slots[slot] != spot
        slots[slot] = spot
    return {"walk": sum(walked.values()) / len(walked) if walked else 0.0, "seen": seen, "far": far, "moves": moves,
            "kill": kill and hard_mode(trace), **lost}


def camp_text(rows: list[dict]) -> list[str]:
    count = len(rows)
    chain, cones = (sum(row[key] for row in rows) for key in ("chain", "cone"))
    return [f"walking after the opening {sum(row['walk'] for row in rows) / count:.1f} s a camp bot ({CAMP_WAS['walk']})",
            f"camp deaths to Chain Lightning after +{CAMP_CHAIN_FROM_MS / 1000:.1f} s {chain}, to Lightning Charge "
            f"{cones}: {(chain + cones) / count:.2f} a pull ({CAMP_WAS['deaths']})",
            f"camp bots with under two living healers within {CAMP_HEALER_YD:.0f} yd "
            f"{share(sum(row['far'] for row in rows), sum(row['seen'] for row in rows))} of the time "
            f"({CAMP_WAS['healers']})",
            f"hard kills {sum(row['kill'] for row in rows)} of {count} ({CAMP_WAS['kills']})",
            f"camp spots moved {sum(row['moves'] for row in rows) / count:.1f} times a pull"]


def camp_window(rows: list[dict]) -> str:
    count = len(rows)
    return (f"walking {sum(row['walk'] for row in rows) / count:.1f} s, camp deaths to chains and cones "
            f"{sum(row['chain'] + row['cone'] for row in rows) / count:.2f} a pull, under two healers "
            f"{share(sum(row['far'] for row in rows), sum(row['seen'] for row in rows))}, hard kills "
            f"{sum(row['kill'] for row in rows)}")


def show_camp(trace: Trace) -> None:
    print("CAMP SPOTS")
    row = camp_row(trace)
    for line in camp_text([row]) if row else ["phase 2 never started"]:
        print(f"  {line}")


WINDOWS = {"doors": ("DOORS", doors_row, doors_text, doors_window),
           "ahead": ("HEALS AHEAD", ahead_row, ahead_text, ahead_window),
           "opening": ("OPENING", opening_row, opening_text, opening_window),
           "camp": ("CAMP SPOTS", camp_row, camp_text, camp_window),
           "campcone": ("CAMP CONE", campcone_row, campcone_text, campcone_window),
           "novaroots": ("NOVA ROOTS", novaroots_row, novaroots_text, novaroots_window),
           "rebirths": ("REBIRTHS", rebirths_row, rebirths_text, rebirths_window)}


def window_row(section: str, path: pathlib.Path) -> dict | None:
    return WINDOWS[section][1](Trace(path))


def show_window(arguments: list[str]) -> int:
    parser = argparse.ArgumentParser(description="one section over the pulls of one or more window reports")
    which = parser.add_mutually_exclusive_group(required=True)
    for section in WINDOWS:
        which.add_argument(f"--{section}", dest="section", action="store_const", const=section)
    parser.add_argument("--window", action="store_true", required=True)
    parser.add_argument("--traces", type=pathlib.Path, default=LOG_ROOT)
    parser.add_argument("reports", type=pathlib.Path, nargs="+")
    args = parser.parse_args(arguments)
    comps = {found[2]: found[1] for report in args.reports
             for found in WINDOW_PULL.finditer(report.read_text(encoding="utf-8"))}
    names = sorted(name for name in comps if (args.traces / name).is_file())
    with ProcessPoolExecutor(readers(), initializer=low_priority) as pool:
        read = pool.map(functools.partial(window_row, args.section), [args.traces / name for name in names])
        pulls = {name: row for name, row in zip(names, read) if row is not None}
    title, _, text, by_comp = WINDOWS[args.section]
    print(f"{title} over {len(pulls)} of {len(comps)} pulls")
    for label, half in by_switch(list(pulls.items()), lambda pull: pull[1].get("quality", {}).get("switch")):
        if label:
            print(f"  {label}: {len(half)} pulls")
        for line in text([row for _, row in half]):
            print(f"  {line}")
        for comp in sorted({comps[name] for name, _ in half}):
            rows = [row for name, row in half if comps[name] == comp]
            print(f"  {comp}: {len(rows)} pulls, {by_comp(rows)}")
    return 0


def evade_stretches(trace: Trace, end: int) -> list[dict]:
    seen: dict = {}
    stretches = []

    def close(mob):
        stretch = mob.pop("open", None)
        if stretch and stretch["to"] - stretch["from"] >= EVADE_MIN_MS:
            stretches.append(stretch)

    for snap in frames(trace):
        if snap["t"] > end:
            break
        rows = {row[0]: row for row in snap.get("u", [])}
        for guid, row in rows.items():
            if is_player(guid) or guid in trace.owners or len(row) < 8:
                continue
            mob = seen.setdefault(guid, {"low": row[5], "hp": row[5], "drop": snap["t"]})
            if row[5] < mob["hp"]:
                mob["drop"] = snap["t"]
            mob["low"], mob["hp"] = min(mob["low"], row[5]), row[5]
            victim = row[7]
            if row[5] < EVADE_FULL_HP or not victim or mob["low"] >= EVADE_HURT_HP:
                close(mob)
                continue
            stretch = mob.setdefault("open", {"g": guid, "from": mob["drop"], "full": snap["t"],
                                              "victims": collections.Counter(), "gaps": [], "idle": []})
            stretch["to"] = snap["t"]
            stretch["victims"][victim] += 1
            if victim in rows:
                stretch["gaps"].append(dist2(row[1:3], rows[victim][1:3]))
            stretch["idle"].append(sum(1 for bot in trace.roles if bot in rows and len(rows[bot]) > 7
                                       and rows[bot][5] > 0 and not rows[bot][7]
                                       and dist2(row[1:3], rows[bot][1:3]) <= EVADE_NEAR))
    for mob in seen.values():
        close(mob)
    return sorted(stretches, key=lambda stretch: stretch["from"])


def show_evade(trace: Trace) -> None:
    print("EVADES")
    if not mine(trace):
        return
    snaps = frames(trace)
    if not snaps:
        print("  no snapshots")
        return
    start = phase2_start(trace)
    stretches = evade_stretches(trace, start if start is not None else snaps[-1]["t"])
    recalls = notes(trace, PET_UNREACH)
    on_pets = []
    for stretch in stretches:
        victim = stretch["victims"].most_common(1)[0][0]
        if victim in trace.owners:
            on_pets.append(stretch)
        kind = "pet" if victim in trace.owners else trace.role(victim)
        sent = sum(1 for note in recalls if str(note.get("txt")) == str(stretch["g"])
                   and stretch["from"] <= note["t"] <= stretch["to"] + EVADE_RECALL_SLACK_MS)
        print(f"  {clock(stretch['from'])}-{clock(stretch['to'])} {trace.name(stretch['g'])} "
              f"{(stretch['to'] - stretch['from']) / 1000.0:.1f} s, full from {clock(stretch['full'])}, on "
              f"{trace.name(victim)} ({kind}) {yd(quantile(stretch['gaps'], .5))} yd off; bots within "
              f"{EVADE_NEAR:.0f} yd without a target p50 {quantile(stretch['idle'], .5)}; `{PET_UNREACH}` recalls "
              f"{sent}")
    seconds = sum(stretch["to"] - stretch["from"] for stretch in stretches) / 1000.0
    pet_seconds = sum(stretch["to"] - stretch["from"] for stretch in on_pets) / 1000.0
    end = start if start is not None else snaps[-1]["t"]
    steps = sum(1 for rec in trace.of("move") if rec.get("ok") and rec.get("by") == UNREACH_MOVER and rec["t"] <= end)
    print(f"  all: stretches {len(stretches)}, {seconds:.1f} s (on pets {len(on_pets)}, {pet_seconds:.1f} s); "
          f"`{PET_UNREACH}` recalls {len(recalls)}; `{UNREACH_MOVER}` moves {steps}")


def smash_landings(trace: Trace) -> list[dict]:
    landings: list[dict] = []
    for rec in sorted(trace.of("dmg"), key=lambda rec: rec["t"]):
        if rec.get("sp") != RUNIC_SMASH or not is_player(rec.get("d")):
            continue
        if not landings or rec["t"] - landings[-1]["t"] > SMASH_GROUP_MS:
            landings.append({"t": rec["t"], "lane": SMASH_LANES.get(trace.names.get(rec.get("s"), ""), "?"),
                             "victims": {}})
        victim = landings[-1]["victims"].setdefault(rec["d"], {"hits": 0, "damage": 0})
        victim["hits"] += 1
        victim["damage"] += rec.get("a", 0)
    return landings


def smash_pins(trace: Trace, guid, land: int, snaps: list[dict]) -> list[str]:
    begin = land - SMASH_CAST_MS
    dodges = [rec for rec in trace.of("move")
              if rec.get("g") == guid and rec.get("by") == SMASH_DODGE and begin <= rec["t"] <= land]
    if not dodges:
        return ["no dodge"]
    ordered = dodges[0]["t"]
    rows = [(snap["t"], row) for snap in snaps if ordered <= snap["t"] <= land
            for row in snap.get("u", []) if row[0] == guid and len(row) > 10]
    pins = []
    moved = [trace.spells.get(rec.get("sp"), "") for rec in trace.of("cast")
             if rec.get("s") == guid and not rec.get("tr") and ordered <= rec["t"] <= land
             and trace.spells.get(rec.get("sp"), "") in SMASH_DISPLACERS]
    if moved:
        pins.append(moved[0])
    casts = [row[10] for _, row in rows
             if row[10] and not row[8] and trace.spells.get(row[10]) not in SMASH_SWING_SPELLS]
    if casts:
        pins.append(f"casting {trace.spells.get(casts[0]) or casts[0]}")
    if any(rec.get("r") == "blocked" for rec in dodges):
        pins.append("stunned or rooted")
    if any(rec.get("r") == "wait" for rec in dodges):
        pins.append("re-target refused")
    if not pins and any(rec.get("r") == "dup" for rec in dodges) and any(not row[8] for _, row in rows):
        pins.append("repeat refused")
    if not pins:
        pins.append("walking" if rows and rows[-1][1][8] else "standing")
    return [f"dodge {(land - ordered) / 1000.0:.1f} s before"] + pins


def smash_pin_kind(pins: list[str]) -> str:
    first = pins[1] if len(pins) > 1 else pins[0]
    if first.startswith("casting"):
        return "casting"
    if first in SMASH_DISPLACERS:
        return "charge or leap"
    return first


def show_runicsmash(trace: Trace) -> None:
    print("RUNIC SMASH")
    if not mine(trace):
        return
    landings = smash_landings(trace)
    if not landings:
        print("  no Runic Smash hit on a player")
        return
    snaps = frames(trace)
    dead = [(death["g"], death["t"]) for death in combat_deaths(trace)
            if trace.names.get((death.get("blow") or [death.get("killer")])[0], "") in SMASH_LANES]
    kinds = collections.Counter()
    hits = 0
    for landing in landings:
        texts = []
        for guid, victim in sorted(landing["victims"].items(), key=lambda item: trace.name(item[0])):
            pins = smash_pins(trace, guid, landing["t"], snaps)
            kinds[smash_pin_kind(pins)] += 1
            hits += victim["hits"]
            died = ", dead" if any(who == guid and 0 <= when - landing["t"] <= SMASH_GROUP_MS
                                   for who, when in dead) else ""
            texts.append(f"{trace.name(guid)} ({trace.role(guid)}) {victim['hits']} hit "
                         f"{victim['damage'] / 1000:.0f}k{died}: {', '.join(pins)}")
        print(f"  {clock(landing['t'])} {landing['lane']} lane: " + "; ".join(texts))
    victims = sum(len(landing["victims"]) for landing in landings)
    named = ", ".join(f"{kind} {kinds[kind]}" for kind in SMASH_PIN_KINDS if kinds[kind])
    print(f"  all: landings with a hit {len(landings)}, hits on players {hits}, players hit {victims}, dead "
          f"{len(dead)}; first hold in the lane: {named}")


def rows_before(trace: Trace, when: int) -> dict:
    last = None
    for snap in frames(trace):
        if snap["t"] > when:
            break
        last = snap
    return {row[0]: row for row in last.get("u", [])} if last else {}


def smash_healer_text(trace: Trace, guid, read: dict) -> str:
    landed = ", dead" if read["dead"] else (f", hit {read['hit'] / 1000:.0f}k" if read["hit"] else "")
    return (f"{trace.name(guid)} {yd(read['away'])} yd {read['off']:.0f} deg, {yd(read['from_target'])} yd off his "
            f"target{landed} ({read['mover']})")


def show_colossus(trace: Trace) -> None:
    print("COLOSSUS SMASH")
    if not mine(trace):
        return
    colossi = {guid for guid, entry in trace.entries.items() if entry == NPC_RUNIC_COLOSSUS}
    casts = [rec for rec in trace.of("cast") if rec.get("sp") == COLOSSUS_SMASH and rec.get("s") in colossi]
    if not casts:
        print("  no Smash cast")
        return
    healers = {guid for guid, role in trace.roles.items() if role == "heal"}
    hits = [rec for rec in trace.of("dmg") if rec.get("sp") == COLOSSUS_SMASH]
    deaths = [death for death in combat_deaths(trace) if blow_spell(death) == COLOSSUS_SMASH]
    moves = [rec for rec in trace.of("move") if rec.get("g") in healers and rec.get("ok")]
    total = collections.Counter()
    for cast in casts:
        rows = rows_before(trace, cast["t"])
        colossus = rows.get(cast["s"])
        if not colossus:
            continue
        target = colossus[7] if len(colossus) > 7 else 0
        target_row = rows.get(target)
        landed = {rec["d"]: rec["a"] for rec in hits if cast["t"] <= rec["t"] <= cast["t"] + SMASH_LAND_MS}
        dead = {death["g"] for death in deaths if cast["t"] <= death["t"] <= cast["t"] + SMASH_LAND_MS}
        reads = {}
        for guid in sorted(healers):
            row = rows.get(guid)
            if not row or row[5] <= 0 or dist2(row[1:3], colossus[1:3]) > SMASH_LOOK:
                continue
            last = [rec for rec in moves if rec["g"] == guid and rec["t"] <= cast["t"]]
            reads[guid] = {"away": dist2(row[1:3], colossus[1:3]),
                           "off": angle_off(bearing(colossus[1:3], row[1:3]), colossus[4]),
                           "from_target": dist2(row[1:3], target_row[1:3]) if target_row else None,
                           "hit": landed.get(guid), "dead": guid in dead,
                           "mover": (last[-1].get("by") or "-") if last else "-"}
        total["casts"] += 1
        total["near"] += len(reads)
        total["on target"] += sum(1 for read in reads.values()
                                  if read["from_target"] is not None and read["from_target"] <= SMASH_ON_TARGET)
        total["hit"] += sum(1 for read in reads.values() if read["hit"])
        total["dead"] += sum(read["dead"] for read in reads.values())
        on = f"on {trace.name(target)} ({trace.role(target)})" if target else "on nobody"
        print(f"  {clock(cast['t'])} {on}: " + ("; ".join(smash_healer_text(trace, guid, read)
                                                         for guid, read in reads.items()) or "no healer in reach"))
    print(f"  all: casts {total['casts']}, healers within {SMASH_LOOK:.0f} yd {total['near']}, within "
          f"{SMASH_ON_TARGET:.0f} yd of his target {total['on target']}, hit {total['hit']}, dead {total['dead']}")


def high_victim_stretches(trace: Trace, start: int) -> list[dict]:
    boss = thorim_guid(trace)
    rows: dict = {}
    stretches = []
    current = None
    for snap in frames(trace):
        rows.update((row[0], row) for row in snap.get("u", []) if len(row) > 3)
        if snap["t"] < start:
            continue
        me = rows.get(boss)
        victim = me[7] if me is not None and len(me) > 7 else 0
        spot = rows.get(victim) if victim else None
        high = spot is not None and spot[3] > FLOOR_Z and me[3] < FLOOR_Z
        if current and (not high or current["g"] != victim):
            stretches.append(current)
            current = None
        if not high:
            continue
        far = dist2(me[1:3], TANK_SPOT)
        current = current or {"g": victim, "from": snap["t"], "z": spot[3], "far": far}
        current["to"], current["far"] = snap["t"], max(current["far"], far)
    if current:
        stretches.append(current)
    return stretches


def show_highvictim(trace: Trace) -> None:
    print("HIGH VICTIM")
    if not mine(trace):
        return
    start = phase2_start(trace)
    if start is None:
        print("  phase 2 never started")
        return
    released = collections.defaultdict(list)
    for note in notes(trace, OPENING_RELEASED):
        if str(note.get("txt")) == "1":
            released[note.get("g")].append(note["t"])
    stretches = [stretch for stretch in high_victim_stretches(trace, start)
                 if stretch["to"] - stretch["from"] >= HIGH_VICTIM_MIN_MS]
    for stretch in stretches:
        guid = stretch["g"]
        free = next((t for t in released[guid] if t >= stretch["from"]), None)
        let_go = f"released from the opening hold +{(free - start) / 1000.0:.1f} s" if free is not None else "no release"
        print(f"  +{(stretch['from'] - start) / 1000.0:.1f} s {trace.name(guid)} ({trace.role(guid)}) at z "
              f"{stretch['z']:.1f} held him {(stretch['to'] - stretch['from']) / 1000.0:.1f} s, he went "
              f"{stretch['far']:.1f} yd off the tank spot; {let_go}")
    longest = max((stretch["to"] - stretch["from"] for stretch in stretches), default=0)
    print(f"  all: {len(stretches)} stretches of {HIGH_VICTIM_MIN_MS / 1000.0:.0f} s or more, "
          f"{sum(stretch['to'] - stretch['from'] for stretch in stretches) / 1000.0:.1f} s, longest "
          f"{longest / 1000.0:.1f} s")


def show_cc(trace: Trace) -> None:
    print("CROWD CONTROL")
    if not mine(trace):
        return
    start = phase2_start(trace)
    counts = collections.Counter()
    for rec in trace.of("cast"):
        spell = trace.spells.get(rec.get("sp"))
        if spell not in CC_SPELL_NAMES or rec.get("tr") or rec.get("s") not in trace.roles:
            continue
        phase = 2 if start is not None and rec["t"] >= start else 1
        counts[(phase, trace.name(rec["s"]), spell, trace.name(rec.get("tgt")))] += 1
    for (phase, caster, spell, target), count in sorted(counts.items()):
        print(f"  phase {phase}: {caster} {spell} on {target} x{count}")
    holds = sum(1 for rec in trace.of("veto") if rec.get("m") == CC_HOLD)
    totals = [sum(count for key, count in counts.items() if key[0] == phase) for phase in (1, 2)]
    print(f"  all: phase 1 {totals[0]}, phase 2 {totals[1]}; `{CC_HOLD}` vetoes {holds}")


SECTIONS = (
    ("deaths", "deaths by mechanic, phase 1 and phase 2 apart", show_deaths),
    ("phase2", "the phase 2 measures the tank spots are judged on", show_phase2),
    ("blizzard", "each Sif Blizzard against the melee ring: who stood in it, ticks, steps, the walk back",
     show_blizzard),
    ("chains", "each Chain Lightning hop by hop: the groups it crossed, how far, who died after which crossing",
     show_chains),
    ("shelters", "each Lightning Charge against the camp: who walked to its slot's spot, a cone step or a cone "
     "exit, who got there, who the cone hit and what slowed them", show_shelters),
    ("slowdispel", "each lit orb against the camp: who stood in the cone under Sif's Volley or Frostbolt, the "
     "dispels healers spent on them, and who the cone hit", show_slowdispel),
    ("ringcone", "each Lightning Charge against the melee ring: who it hit and what they were doing, and the ring "
     "walks held for crossing the lit cone", show_ringcone),
    ("colossus", "each Runic Colossus Smash against the gauntlet healers: how far off his facing and his target "
     "each stood, the move that put it there, who it hit", show_colossus),
    ("runicsmash", "each corridor Runic Smash landing on players: who it hit in which lane, how long before it "
     "their dodge was ordered, and what held them in the lane", show_runicsmash),
    ("chainwait", "each orb 0, 1 or 2 against the camp: shelter walks held for Chain Lightning, how they were "
     "released, the chain's camp hops, and what the chain and the cone did to the waiters", show_chainwait),
    ("ringwait", "each lit orb against the melee ring: walks and steps held for Chain Lightning, how they were "
     "released, how long, and what the chain and the cone did to the waiters", show_ringwait),
    ("chaintiming", "each lit orb's Chain Lightning: how long after the lit it started and landed, the deaths in "
     "casts that started late, and how far each cast ran past a whole cycle after the one before",
     show_chaintiming),
    ("reaction", "each lit orb against the camp: how long each bot took to call its shelter, the casts broken for it, "
     "the re-targets its own walk refused, and the cone's hits on late and prompt bots", show_reaction),
    ("frostnova", "each Sif landing against the camp: who stood within the step radius, stepped, cleared the root "
     "or got rooted, the casts broken for it, the cone on rooted camp bots, and the walks back held for Chain "
     "Lightning or hit by one in flight", show_frostnova),
    ("spree", "each Killing Spree from a ring bot: how long after the lit orb, whether a Chain Lightning crossed "
     "groups through the rogue, and the cone", show_spree),
    ("stalled", "each phase 2 walk left standing short: the booking refusing the repeat or a repeat that moved "
     "nothing, how long, what the cone and the chain did to it, and charges off the off-tank spot", show_stalled),
    ("drift", "ring melee off their slot's solved bearing or past his reach while not stepped out, by the last "
     "mover, and where reach melee walked them", show_drift),
    ("swings", "Thorim's landed swings on the tanks: how fast, the gaps a parry cut short of his Lightning "
     "Charge pace, the melee and waiting tank in his front half over each gap, and the waiting tank's hold",
     show_swings),
    ("strikes", "each Unbalancing Strike: the struck's health at the hit, the damage, whether it killed, and the "
     "healer casts aimed at him in the 3 s before", show_strikes),
    ("holderheals", "healer casts from +15 s to the first tank death by the holder's health: on him, dispels, wand, "
     "on others, on enemies, per healer, and the healer dispel hold's vetoes", show_holderheals),
    ("takes", "each tank taunt on him in phase 2: strike swap, pickup or class taunt, the taker's health and time "
     "since its death, the holder's strike, how long the taker lived, and the swaps held for health", show_takes),
    ("lateholds", "each tank-to-tank take from 6 Lightning Charge stacks: the taker's opening cooldown (a paladin's "
     "from 10), the healer external on it during the hold and its health then, whether it died holding, and the "
     "cooldowns and externals spent outside them, with two tanks up and with fewer", show_lateholds),
    ("holds", "each tank hold in phase 2: stacks, length, landed swings, intake, absorbs and healing a second, lowest "
     "health, when it first fell low, the cooldown and external on it, and whether it died holding", show_holds),
    ("hands", "each late hold of a tank but a paladin with no cooldown of its own: the Hand of Sacrifice a paladin "
     "that does not heal put on it, its Divine Shield before it, whether the holder died, and the Avenging Wraths held "
     "for it", show_hands),
    ("innervates", "each Innervate in phase 2: the caster, its target, their mana then and the target's 13 s later, "
     "and the self casts held for a healer", show_innervates),
    ("flips", "each tank-to-tank change of his victim in phase 2 without the taker's taunt, to the first tank death: "
     "under the holder's Divine Shield or on threat, the taker's Unbalancing Strike, how long it held, and the tanks' "
     "Divine Shields", show_flips),
    ("gauntlet", "the corridor's clock: lever, Colossus and Rune Giant engaged and dead, phase 2, and Touch of "
     "Dominion's 150 s; the walk from the last corridor pack to the Colossus and the lead's smash dodges on it; the "
     "lever's Opening casts and the gauntlet damage dealers at the gate when it opened",
     show_gauntlet),
    ("corridor", "the corridor's two trash packs: how long each took, the squad's damage, its damage dealers' time "
     "on the move, Runic Smash crossings against short re-dodges and the move before them, tank-held guards and the "
     "Acolyte standing in the smash and the smash holds' vetoes", show_corridor),
    ("pace", "the gauntlet's clock between its fights: gate to each corridor pack and the Colossus, the tank's spot at "
     "each pack, the run to the balcony, the wait there for the tank and why it ended, the boots used and the bots a "
     "Paralytic Field caught", show_pace),
    ("highvictim", "each phase 2 stretch of 1 s or more Thorim spent on a victim above the floor line: who, how long, "
     "how far off the tank spot he went, and the opening hold's release", show_highvictim),
    ("cc", "class crowd control casts by phase, caster, spell and target, and the phase 2 cc hold's vetoes", show_cc),
    ("startpack", "the start pack before the lever: mobs and bots up on the arena's rim, stretches without a pack mob "
     "losing health, and the pack seeks, rim drops and rim flee holds", show_startpack),
    ("giantsight", "the Rune Giant fight's gauntlet damage dealers left 3 s or more without a target: where they "
     "stood off him and the move that put them there, and the sight steps and set-behind holds", show_giantsight),
    ("ramp", "the Rune Giant's ramp adds from the Colossus's death: whom each took first, how far off him and how "
     "hurt each stood when he engaged (his Runic Fortification), when they and he died", show_ramp),
    ("doors", "both giants against the doors their deaths open: how far off each died, how long he lived, the damage "
     "dealers' time without a target, the tank's steps facing him, its walk after each, and the Smash, Stomp and "
     "deaths on the squad, each beside its value before the walk back and its aim", show_doors),
    ("ahead", "phase 2's heals timed before his swings: how many, who cast them and how they ended, the instants on a "
     "tank his next swing would kill, the share of his hits on a tank with a cast heal under way, the tanks dead within "
     "4 s from 60%% or more, and the healers' mana and the raid's deaths to the first tank death", show_ahead),
    ("opening", "phase 2's first minute: when Thorim stood by the tank spot for good, his swings on anybody but a "
     "tank, Heroism, the threat redirects by target and the tanks' tank face walks", show_opening),
    ("camp", "the camp after its opening wait: seconds each bot walked, its deaths to Chain Lightning and Lightning "
     "Charge, the time under two living healers stood within 40 yd of a bot, and how often a spot moved", show_camp),
    ("campcone", "Lightning Charge on the camp after +40 s: hits, deaths, the hits after a class walk or as a Frost "
     "Nova step ended, and the bots kept in place outside the cone", show_campcone),
    ("novaroots", "the camp bots Frost Nova rooted after they had stood clear of it, by their last mover, the cone "
     "on them, and the walks held for the root", show_novaroots),
    ("rebirths", "Rebirth casts, failed tries and casts out of a form, and how long damage dealers lay dead",
     show_rebirths),
    ("evade", "each phase 1 mob back at full health on a victim after taking damage (a cannot-reach evade): how "
     "long, whom it was on, the bots near it without a target, and the pet recalls for it", show_evade),
    ("pettaunts", "Twin Howl casts by phase and the guardian taunt autocasts toggled, then each phase 2 stretch "
     "Thorim spent on a pet or guardian: how long after its Twin Howl, how long until a tank held him again, and "
     "the players he hit on the way", show_pettaunts),
)
SUMMARY = ("deaths", "phase2")


def main() -> int:
    if "--window" in sys.argv:
        return show_window(sys.argv[1:])
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
