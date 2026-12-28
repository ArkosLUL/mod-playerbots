#!/usr/bin/env python3
"""Score a Yogg-Saron pull from a RaidObs trace: phases, clouds, portals, the brain room, Crush.

Most of it is in `note` rows: Sara, the knockback, Crush's cone and portal creatures are never sampled. `ObsValue` and
`ObsGuidMap` emit on change only: a quiet key means unchanged, a key missing from the trace never reached the recorder.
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
from raidobs.cooldowns import BURST_SPELLS  # noqa: E402
from raidobs.geometry import at, first_seen, guids_of_entry  # noqa: E402
from raidobs.geometry import track as tracks  # noqa: E402
from raidobs.healing import Judge, judged_row, judged_window, show_judged  # noqa: E402
from raidobs.paths import LOG_ROOT  # noqa: E402
from raidobs.probes import emitted_keys, holder_spans, latch_spans, silent_keys  # noqa: E402
from raidobs.space import show_share, threat_share  # noqa: E402
from raidobs.stuck import IDLE_MS, idle_windows, veto_counts  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, death_records, is_player, notes, roster_guids  # noqa: E402
from raidobs.walks import bots_of  # noqa: E402

NPC_GUARDIAN = 33136
NPC_YOGG_SARON = 33288
NPC_BRAIN = 33890
NPC_INFLUENCE_TENTACLE = 33943
NPC_LAUGHING_SKULL = 33990
NPC_CRUSHER_TENTACLE = 33966

# Entries an Influence Tentacle is disguised as from the moment it is summoned, chosen by spawn point.
# It reverts to 33943 only once damaged, so counting 33943 alone misses the room.
NPC_TENTACLE_DISGUISES = (33433, 33567, 33716, 33717, 33718, 33719, 33720)

SPELL_SANITY = 63050
SPELL_INSANE = 63120
SPELL_INDUCE_MADNESS = 64059
SPELL_LUNATIC_GAZE_SKULL = 64168
SPELL_GRIM_REPRISAL = 64039
SPELL_CRUSH_CONE = 64147
# The multiplier that keeps area damage off a swinging Crusher from inside its reach; its veto rows are the record.
CRUSHER_AREA_HOLD = "yogg-saron crusher area hold multiplier"
CRUSHER_AREA_HOLD_BUFFS = ("bladestorm", "sweeping strikes", "blade flurry")
SPELL_KNOCK_BACK = 64020
SPELL_SHADOW_NOVA_SARA = 65719
SPELL_SQUEEZE = 64126
SPELL_BRAIN_LINK = 63802
SPELL_BRAIN_LINK_DAMAGE = 63803
SPELL_BRAIN_LINK_OK = 63804
# Self-cast when a bot takes a portal. The portal creature is never sampled and a failed click
# leaves nothing, so this is the only proof a portal was used.
SPELL_ILLUSION_ROOM = 63988
SPELL_NITRO_BOOSTS_USE = 55004
SPELL_DASH = 33357
# Warrior Charge and Intercept, the two the brain charge node casts at the Brain.
SPELL_BRAIN_CHARGES = (11578, 20252)
SPELL_DIMINISH_POWER = 64145
DIMINISH_POWER_DAMAGE = 0.80
DIMINISH_POWER_STEP_MS = 500
POWER_BREAK_CRUSH_AFTER_MS = 3000
POWER_BREAK_RECAST_MS = 10000

# A step under this between samples is standing still, and a turn past this while standing is a spin.
WALK_STILL_YD = 0.3
FLIP_TURN = 1.2

# A leftover tentacle last sampled at or under this was killed, not just out of the sweep.
LEFTOVER_DEAD_PCT = 1.0
# A leftover that gained this much in the 20 s after a beacon heal took it. Each mark's heal is 750k over
# 20 s on everything on Yogg's side within 20 yd, and a Corruptor has 745k.
LEFTOVER_BEACON_RISE_PCT = 10.0
SPELL_HAND_OF_PROTECTION = (10278, 5599, 1022)

# 62714 and 65209 both use radius index 18 (15 yd) and the ranged station is 21.5, so a Guardian
# dying more than 6.5 yd from the middle catches the whole raid, not the melee pile.
NOVA_RADIUS = 15.0
RANGED_STATION = 21.5
P1_LEASH = 6.5

# the code's leash on the old orbits, not the clear circle any more: that's PILE_LEASH
P1_CLOUD_FREE_RADIUS = 2.8

# Back line band tolerance and stack radius around the station. The band keeps a bot off the inner
# orbit, the blob keeps the raid's exposure to one bearing.
RANGED_BAND_TOLERANCE = 1.0
RANGED_STACK_RADIUS = 5.0
RANGED_SPOT = (1958.78, -25.587)

HANDOVER_TANK_SPOT = (1973.315, -5.246)
HANDOVER_OWN_NOVA_MS = 1000
HANDOVER_CHASE_S = 4
HANDOVER_LEAD_MS = 1500
HEAL_DISTANCE = 38.5

# How long after the ring to keep watching the gap, and how often. One instant hides it: a healer steps
# out to 31-33 yd for its own nova dodge, and that is when the front line loses it.
HANDOVER_WATCH_MS = 15000
HANDOVER_WATCH_STEP_MS = 500

# Divine Sacrifice's cooldown, for asking whether a press spent early was back when a nova killed.
RAID_COOLDOWN_MS = 120000

# How long after a yogg.p1dodge note its own move may still show up. The note is written in the trigger
# and the move in the action that follows it, so they are one bot tick apart at worst.
DODGE_MOVE_MS = 1500

# A cloud dodge this soon after a step-out is a bot dodging the cloud its own step-out woke.
DODGE_FOLLOWUP_MS = 20000

# 65719 is a flat 25,000 on Sara, so the phase costs her health divided by it, and mod-dungeon-scale moves
# her health with raid size. She is friendly and never sampled, but the `unit` row carries her max health.
NPC_SARA = 33134
SARA_NOVA_DAMAGE = 25000

# Six clouds, one per orbit. One summons on a player within 8.5 yd (its 6 plus both reaches).
# The Guardian lands 10 s later (63031 is a 10 s aura). Sara's timer skips clouds within 20 yd of her.
NPC_OMINOUS_CLOUD = 33292
CLOUD_ORBITS = (15.3, 20.9, 27.4, 41.4, 48.4, 54.1)
CLOUD_SPEED = 2.0
CLOUD_ORBIT_TOLERANCE = 1.5
CLOUD_SUMMON_REACH = 8.5
BACK_LINE_ROLES = ("ranged", "heal")
CLOUD_SUMMON_DELAY_MS = 10000
# Stand inside this and the inner orbit is out of summoning reach, so a melee foot past it is what wakes
# a Guardian from the pile.
PILE_LEASH = CLOUD_ORBITS[0] - CLOUD_SUMMON_REACH
# A battle rez lands within a couple of seconds of the death it answers; past that it is a different one.
REZ_WINDOW_MS = 5000
# How long after coming back a second death still belongs to the first. Longer than this and the bot
# lived through what killed it, and the next death is its own story.
REZ_AGAIN_MS = 60000
INFORM_CLOUD_MIN_RANGE = 20.0
INFORM_CLOUD_REACH = 2.5

# the movers' room gate, still on the code's old orbits: don't derive it from CLOUD_ORBITS
P1_ROOM_RADIUS = 69.3
# The gate reads GetDistance2d(x, y), which takes the bot's own 1.5 yd combat reach off, and the move
# lands up to a bot tick after that read: another ~1 yd at run speed.
ROOM_GATE_SLACK = 2.5
DOOR_MOVERS = ("yogg-saron phase 1 station action", "yogg-saron guardian positioning action")
P1_MOVERS = DOOR_MOVERS + ("yogg-saron phase 1 spacing action", "yogg-saron guardian control action")

# Two Guardian deaths closer than this land both novas on whoever is inside both before the heals catch up.
NOVA_GAP_MS = 6000

# ULDUAR_YOGG_SARON_P1_NOVA_GAP_HEALTH_PCT and ..._P1_NOVA_CHAIN_RADIUS. A nova takes ~2.7% off every other
# Guardian within 15 yd, so one dying beside another that low kills both at once.
NOVA_GAP_HEALTH_PCT = 30.0
NOVA_CHAIN_RADIUS = 18.0
P1_AOE_HOLD_RADIUS = 10.0
GAP_SAMPLE_MAX_MS = 600
P1_AREA_ACTIONS = frozenset({
    "bladestorm", "sweeping strikes", "cleave", "whirlwind", "thunder clap", "shockwave", "divine storm",
    "howling blast", "blood boil", "fan of knives", "blade flurry", "swipe (cat)", "multi-shot", "fire nova",
    "chain lightning", "maul", "hammer of the righteous", "heart strike", "avenger's shield", "consecration",
    "death and decay", "pestilence", "swipe (bear)", "magma totem", "explosive trap", "volley", "blizzard",
    "hurricane", "rain of fire", "mind sear", "seed of corruption", "seed of corruption on attacker",
    "flamestrike", "cone of cold", "blast wave", "dragon's breath", "typhoon", "immolation aura", "holy wrath"})

# Sara's Fervor doubles the nova, so its holder leaves on the widest warning: a Guardian under
# FERVOR_NOVA_HEALTH_PCT within 17 yd. A walk back within 6 s of the aura dropping is still the run's.
SPELL_SARAS_FERVOR = 63138
SPELL_SHADOW_NOVAS = (65209, 62714)
NOVA_TRIGGER_RADIUS = 17.0
# ULDUAR_YOGG_SARON_SHADOW_NOVA_CLEAR_RADIUS. Past this a bot is clear of the blast, so a bot that was
# out here and took the nova anyway was walked back in rather than never leaving.
NOVA_CLEAR_RADIUS = 20.0
# How far back to look for that step-out: anything the bot did earlier belongs to a different Guardian.
NOVA_WALK_BACK_MS = 12000
FERVOR_NOVA_HEALTH_PCT = 50.0

# How far ahead of a step-out to look for the nova it was dodging, and what the walk out of the blast
# costs: 15 yd at a bot's run speed. A warning shorter than the walk is a step-out that arrives late.
STEP_OUT_LEAD_MS = 25000
STEP_OUT_WALK_MS = 2500

# Every health gate a step-out or a button hangs off, widest first, so one nova row can be read against
# all of them at once.
NOVA_WARNING_GATES = (FERVOR_NOVA_HEALTH_PCT, 20.0, 10.0)
NOVA_REACH = 16.2
FERVOR_AFTER_MS = 6000

# The ladder's two gates and the nova's worth. The damage is the unresisted hit, not the median:
# resistance is rolled per hit and the ones that kill roll none.
NOVA_SOON_HEALTH_PCT = 20.0
NOVA_NOW_HEALTH_PCT = 10.0
NOVA_EXPECTED_DAMAGE = 28600

# A trace carries the aura, not the cast name, so the ladder is read by id. Mirrors the table in
# src/Ai/Raid/RaidTankDefensive.cpp.
NOVA_DEFENSIVES = {
    12975: "last stand", 871: "shield wall", 498: "divine protection", 22812: "barkskin",
    22842: "frenzied regeneration", 61336: "survival instincts", 48707: "anti-magic shell",
    55233: "vampiric blood", 48792: "icebound fortitude", 30823: "shamanistic rage",
    31224: "cloak of shadows",
}
NOVA_DEFENSIVE_AURAS = {12976 if spell == 12975 else spell: name for spell, name in NOVA_DEFENSIVES.items()}
SPELL_FEINT = 48659
NOVA_OWN_BUTTONS = {**NOVA_DEFENSIVES, SPELL_FEINT: "feint"}
NOVA_OWN_AURAS = {**NOVA_DEFENSIVE_AURAS, SPELL_FEINT: "feint"}
CLASS_ROGUE = 4
NOVA_EXTERNALS = {33206: "pain suppression", 47788: "guardian spirit", 6940: "hand of sacrifice"}
SPELL_HAND_OF_SACRIFICE = 6940
HAND_OF_SACRIFICE_MS = 12000

# Divine Sacrifice is the cast; Divine Guardian is the raid-wide 20% its talent procs, and the one that
# says the reduction actually reached the raid.
NOVA_RAID_AURAS = {64205: "divine sacrifice", 70940: "divine guardian"}
# The cast, as opposed to the pair of auras it puts on the raid. 30% of raid damage redirected to the
# paladin for 10 s, plus 20% off everyone for 6 s where the second rank of the talent is trained.
SPELL_DIVINE_SACRIFICE = 64205
# The other raid-wide cover: +100% to the caster's own resistance aura for 6 s, so it only does
# anything on the paladin holding one.
SPELL_AURA_MASTERY = 31821
NOVA_RAID_COVERS = {SPELL_DIVINE_SACRIFICE: "divine sacrifice", SPELL_AURA_MASTERY: "aura mastery"}
# Shadow Resistance Aura ranks 1-5 and Prayer of Shadow Protection: both aura 143, 130 at max rank.
# The core takes the highest, not the sum, so holding both is worth one.
SPELL_SHADOW_AURA_RANKS = (19876, 19895, 19896, 27151, 48943)
SPELL_PRAYER_OF_SHADOW_PROTECTION = 48170
# Two novas this close leave no room for a heal between them, which is what killed three melee at once.
NOVA_CHAIN_MS = 6000
FERVOR_MS = 15000
P1_SPACING = "yogg-saron phase 1 spacing action"
# A real summon approaches out to 8.71 centre to centre; a pass is read off every snapshot within 0.7 s
# of the mark, not the single nearest one.
CLOUD_MARK_REACH = 8.7
CLOUD_MARK_WINDOW_MS = 700
STATION_BAND = 1.5
# ULDUAR_YOGG_SARON_BODY_KNOCKBACK_CLEAR_RADIUS: the food guard's radius.
STACK_FOOD_RADIUS = 15.0

# Threat redirects and the single-target taunts, for --threat. Righteous Defense is left out: it is
# aimed at the raid member being hit rather than at a Guardian, so it cannot be ranked against one.
REDIRECT_SPELLS = {34477: "Misdirection", 57934: "Tricks of the Trade"}
TAUNT_SPELLS = {355: "Taunt", 62124: "Hand of Reckoning", 56222: "Dark Command", 2649: "Growl"}

# The same four as bot actions, for the attempts that failed and so never reached a cast row. All of
# them share spell range index 4, which is ULDUAR_YOGG_SARON_P1_TAUNT_RANGE.
TAUNT_ACTIONS = {"taunt", "hand of reckoning", "dark command", "growl"}
TAUNT_RANGE = 30.0

# Tentacle melee range on a player, centre to centre: CombatReach 8 (display 28814) + 1.5 + 4/3 = 10.83.
# No leeway, it never moves. Same as ULDUAR_YOGG_SARON_CRUSHER_REACH_TRIGGER_RADIUS.
CRUSHER_MELEE_RANGE = 11.0

# The tentacle faces whoever it swings at and turns the moment anybody else hits it, so a sample around
# a Crush can name somebody else. The facing nearest the bot the cone landed on is the swing's.
CRUSH_AIM_LAG_MS = 500
# A walk older than this did not put anybody in a cone that tracks a moving victim.
CRUSH_WALK_BLAME_MS = 3000

# 64145 is a channel the tentacle re-casts only once its victim is out of melee range, so counting cast
# starts misses every break followed by a swing. The aura on the raid is the real measure.
SPELL_DIMINISH_POWER = 64145
CLASS_PALADIN = 2
JUDGEMENT_SPELLS = {20271: "Judgement of Light", 53407: "Judgement of Justice", 53408: "Judgement of Wisdom"}

# What a ranged bot hits a Crusher with inside its melee range: a caster's swing shows only as its imbue
# proc, a hunter in Auto Shot's dead zone uses melee abilities. The trace has no DmgClass, so match by name.
MELEE_CLASS_NAMES = {"Flametongue Attack", "Windfury Attack", "Raptor Strike", "Mongoose Bite", "Wing Clip"}

# How soon after a Judgement the channel has to come off to count as that Judgement breaking it.
JUDGEMENT_BREAK_MS = 300

# 64167 on a Laughing Skull triggers 64168 at 30 yd, and the module's node uses the same number.
LAUGHING_SKULL_RADIUS = 30.0

# TEMPSUMMON_TIMED_DESPAWN on every portal, so the whole window a wave offers is this long.
PORTAL_DESPAWN_MS = 25000
SPELL_PORTAL_CLICK_VISUAL = 51347
SPENT_CLICK_WINDOW_MS = 300
PORTAL_LATE_ENTRY_MS = 2000

# Nothing of the encounter stands above it; a longer gap between two snapshots counts as this much.
PLATFORM_MAX_Z = 340.0
OFF_PLATFORM_GAP_MS = 600
OFF_PLATFORM_MIN_S = 20
PLAN_ROUND_MS = 50
PORTAL_NEAR_SPOT_YD = 8.0
BODY_DETOUR_NODE = "yogg-saron body detour action"

# A creature that stops being sampled below this was almost certainly killed; one that vanishes near
# full health was despawned by the phase. Nothing records a creature death, so this is the line.
TENTACLE_SPENT_PCT = 20.0

# 64022 on Yogg triggers a 14 yd knock back every second, and his model sits 4.5 yd above the
# floor, so what lands on the floor is a 13.26 yd ring. Nothing in the world can be swept for it.
KNOCKBACK_RADIUS = 13.3

# A thrown bot's movement generator reads EFFECT_MOTION_TYPE from the flight's first sample; height
# alone misses most throws. A switch to it near the body, on the platform, is the body's knock back.
EFFECT_MOTION_TYPE = 16
LAUNCH_RADIUS = 18.0
PLATFORM_Z = (320.0, 335.0)

# How far back a throw looks for the walk that crossed the ring. A refused re-issue of the same walk
# is not written as issued, so the one that counts can be several throws old.
LAUNCH_BLAME_MS = 30000

BODY = (1980.28, -25.5868)

# Brain Link ticks 63803 and -2 Sanity on both ends past this, nothing inside it. Only the owner
# carries 63802; the partner is only visible as the second raider taking 63803 in the same window.
BRAIN_LINK_RANGE = 20.0

# The boss platform floor is z 325-330 and every illusion room is z 236-244, so this separates them.
BRAIN_LEVEL_Z = 300.0

# How far back a death below the platform is read for what killed it. The reflect deaths ran from full
# or half health to dead in one to three seconds, so five covers the run without the room before it.
REPRISAL_DEATH_WINDOW_MS = 5000

# same as ULDUAR_YOGG_SARON_REPRISAL_RESUME_PCT in the module, change both together
REPRISAL_RESUME_PCT = 70.0
# same as ULDUAR_YOGG_SARON_REPRISAL_STOP_PCT in the module, change both together
REPRISAL_STOP_PCT = 40.0

ILLUSION_ROOMS = ("stormwind", "icecrown", "chamber")
ILLUSION_VISIT_MS = 45000
HEALER_LATE_MS = 5000

# The brain level's floor runs 236 to 244. Anything well above it is in the air, where the Brain's own
# model hangs at 265 and a gap-closer aimed at it leaves the bot with nothing to walk on.
BRAIN_FLOOR_Z = 244.0

# Induce Madness strips the Sanity and teleports in the same effect, and Insane lands a few seconds
# behind it, so an ascent this close in front of a charm is that teleport rather than a portal click.
MADNESS_CHARM_MS = 10000

# The module's ULDUAR_YOGG_SARON_*_MIDDLE: the centroid of each room's Influence Tentacle summon group,
# where the healer is meant to stand while tentacles live.
ROOM_MIDDLES = {
    "stormwind": (1927.1511, 68.507256),
    "icecrown": (1925.6553, -121.59296),
    "chamber": (2104.5667, -25.509348),
}

# The module's ULDUAR_YOGG_SARON_BRAIN_ROOM_MIDDLE and _RADIUS, its "in the brain room" test.
BRAIN_ROOM_MIDDLE = (1980.1971, -27.854689)
BRAIN_ROOM_RADIUS = 50.0
BRAIN_MELEE_SPOT = (1977.0, -25.43)
# Where the Brain hangs, and how far a player's swing reaches it in 3D: display 28951's CombatReach (27 since core
# 2026_11_06_01) plus the player's 1.5 plus 4/3. The floor under it is a bowl 29.0-29.2 yd from the model.
BRAIN_POSITION = (1981.3, -25.43, 265.0)
BRAIN_MELEE_RANGE = 27.0 + 1.5 + 4.0 / 3.0
# Melee this close to the Brain's ground point (2D) count as standing at it.
BRAIN_MELEE_STAND_RADIUS = 15.0
# A reach melee move this soon after a brain spot move by the same bot is the two trading it.
BRAIN_MELEE_TRADE_MS = 1500
# Inside the brain room and short of its far wall, so a bot reads as on the Brain once it stops here.
BRAIN_ARRIVAL_RADIUS = 45.0
CYCLE_STEP_MS = 1000
CYCLE_OPEN_MS = 300
CYCLE_LOOK_MS = 8000
CYCLE_TAIL_MS = 3000
CYCLE_PACE_MIN_MS = 20000
CYCLE_BENCH_MS = 20000
FLEE_TRADE_MS = 1500
BLESSING_WINDOW_MS = 60000
SPELL_BLESSINGS = {20217: "Kings", 25898: "Kings", 48932: "Might", 48934: "Might", 48936: "Wisdom", 48938: "Wisdom",
                   20911: "Sanctuary", 25899: "Sanctuary"}
BRAIN_REACH_SLACK = 1.0
ROOM_RADIUS = 60.0
SPELL_MALADY = (63830, 63881)
SPELL_MALADY_JUMP = 63881
PLATFORM_DODGES = ("yogg-saron phase 2 spacing action", "yogg-saron malady of the mind action")
WALK_JOBS = {"yogg-saron move to enter portal action": "takes its portal",
             "yogg-saron move to exit portal action": "leaves before Induce Madness",
             "yogg-saron illusion room action": "opens the brain room",
             "yogg-saron brain spot action": "reaches the Brain"}
# Phase 3 starts when the Brain drops under this, and the exit leaves from anywhere then.
BRAIN_PHASE_3_PCT = 30.0

# Induce Madness is cast in the tick AddPortals spawns the wave's portals, so the wave note plus the
# cast time is when anyone still underground loses all 100 Sanity.
INDUCE_MADNESS_CAST_MS = 60000
# SPELL_AURA_ALLOW_ONLY_ABILITY: the exit portal casts its spell from the bot untriggered, and these fail it.
ABILITY_LOCKS = {46924: "Bladestorm", 51690: "Killing Spree"}

# Holy Light's range, for "could the healer reach this raider from where it stood".
HEAL_RANGE = 40.0

# Everything phase 2 gives the raid to kill on the platform. With none of them alive the raid has
# nothing to do but top up Sanity.
NPC_CONSTRICTOR_TENTACLE = 33983
NPC_CORRUPTOR_TENTACLE = 33985
PLATFORM_KILLABLE = (NPC_GUARDIAN, NPC_CRUSHER_TENTACLE, NPC_CONSTRICTOR_TENTACLE, NPC_CORRUPTOR_TENTACLE)

# A melee bot that dealt damage this long before a Constrictor grab was busy on something when it came.
CONSTRICTOR_BUSY_MS = 3000

# 64169, the Sanity Well's area aura: +20 Sanity every 2 s within 6 yd, and -50% damage done.
SPELL_SANITY_WELL = 64169

# The recorder writes a Judgement's cast row after the channel break it caused, a millisecond or so
# later in the same tick, so the channel has to be read slightly before the cast.
JUDGEMENT_LEAD_MS = 50

# boss_yoggsaron.cpp yoggPortalLoc, in table order. AddPortals spawns RAID_MODE(4, 10) of them, so a
# 10-man pull only ever gets the first four.
PORTAL_SPOTS = [
    (1964.60, -42.71), (1986.94, -46.21), (1989.50, -6.70), (1965.52, -8.09), (2000.84, -25.40),
    (1960.22, -26.14), (1976.30, -47.83), (1997.69, -37.46), (1998.07, -13.36), (1976.99, -3.96),
]

PHASE_NAMES = {0: "idle", 1: "phase 1", 2: "phase 2", 3: "phase 3"}

# Phase 3. The module's ULDUAR_YOGG_SARON_PHASE_3_MELEE_SPOT, where the tank holds Guardians and the
# healers stand, and ULDUAR_YOGG_SARON_PHASE_3_MELEE_GUARDIAN_RANGE, how close to it melee take one.
NPC_IMMORTAL_GUARDIAN = 33988
PHASE_3_MELEE_SPOT = (1998.5377, -22.90317, 324.8895)
PHASE_3_MELEE_GUARDIAN_RANGE = 20.0
PHASE_3_RANGED_SPOT = (2018.7628, -18.896868, 327.07245)
PHASE_3_STATION_RADIUS = 15.0
PHASE_3_TANK_TAUNT_REACH = 30.0
MELEE_SPOT_SETTLE_MS = 15000
PHASE_3_PILE_SPOTS = (("north", (1998.17, -15.41)), ("south", (1998.10, -30.39)))
PILE_SWING_WEIGHT = 10
PILE_STACK_WEIGHT = 18
EMPOWERED_MAX_STACKS = 9
PILE_DEATH_LOOK_MS = 10000
PILE_SIDES = ("heavier", "tied", "lighter", "alone", "off a pile")
# ULDUAR_YOGG_SARON_PHASE_3_RANGED_STANDBY_SPOTS in the module's order, the ranged spot turned -15, +15,
# -30 and +30 degrees round Yogg, and the clearance from a live Crusher that sends the ranged there.
PHASE_3_RANGED_STANDBY_SPOTS = (("-15", (2019.18, -29.08, 327.154)), ("+15", (2015.72, -9.16, 327.155)),
                                ("-30", (2016.95, -39.03, 327.678)), ("+30", (2010.26, -0.55, 327.291)))
PHASE_3_RANGED_CRUSHER_CLEARANCE = 18.0
# keep equal to ULDUAR_YOGG_SARON_PHASE_3_BESIDE_SPOTS
PHASE_3_BESIDE_SPOTS = ((1995.78, -25.587, 324.889), (1995.252, -21.575, 324.889), (1993.703, -17.837, 324.889))
BESIDE_YD = 5.0
COMBAT_REACH = {NPC_YOGG_SARON: 20.0, NPC_CRUSHER_TENTACLE: 8.0}
SPELL_LUSTS = {32182: "Heroism", 2825: "Bloodlust"}
LUST_AURA_LAG_MS = 1000
BRAIN_LUST_TRIP = 3
BRAIN_LUST_OVER_PCT = 53.0
BRAIN_EARLY_FINISH_MS = 20000
LUST_BURN_LEAD_MS = 2000
# An Immortal Guardian's 5 s channel, 10 and 25. A kick that lands inside the first 1.5 s keeps most of
# its 166,650 heal off.
SPELL_GUARDIAN_DRAIN_LIFE = (64159, 64160)
DRAIN_CUT_MS = 1500
DRAIN_FULL_MS = 4500
# Each Keeper's passive on the raid, in the boss script's Keeper order. Which ones show up is the only
# record of which were freed.
KEEPER_PASSIVES = {62670: "Freya", 62650: "Hodir", 62671: "Mimiron", 62702: "Thorim"}
SPELL_LUNATIC_GAZE_YOGG = 64163
LUNATIC_GAZE_MS = 4000
SPELL_SHADOW_BEACON = 64465
# 64486, the 25-man heal a marked Guardian casts 10 s after the beacon: 37,500 a second for 20 s on
# every ally within 20 yd of its centre, Yogg included.
SPELL_EMPOWERING_SHADOWS = (64468, 64486)
EMPOWERING_SHADOWS_MS = 20000
EMPOWERING_SHADOWS_RADIUS = 20.0
# How long after the cast a Guardian the heal reached is read again.
BEACON_SPLASH_LOOK_MS = 6000
# Cast by a Guardian as it arrives, and by every one again as the raid wipes.
SPELL_SIMPLE_TELEPORT = 64195
GUARDIAN_SPAWN_TELEPORT_MS = 3000
SPELL_WEAKENED = 64162
SPELL_HAND_OF_RECKONING = 62124
TAUNT_COOLDOWN_MS = 8000
TANK_TAUNT_KITS = {1: {355: TAUNT_COOLDOWN_MS},
                   2: {SPELL_HAND_OF_RECKONING: TAUNT_COOLDOWN_MS, 31789: TAUNT_COOLDOWN_MS},
                   6: {56222: TAUNT_COOLDOWN_MS, 49576: 35000},
                   11: {6795: TAUNT_COOLDOWN_MS}}
PILE_SHARE_KITS = {**TANK_TAUNT_KITS, 6: {56222: TAUNT_COOLDOWN_MS}}
TANK_FORMS = {9634: "Dire Bear Form", 5487: "Bear Form", 71: "Defensive Stance", 25780: "Righteous Fury",
              48263: "Frost Presence"}
TANK_FORM_HOLD = "yogg-saron tank form hold"
FORM_DEATH_MS = 500
SPELL_VIGILANCE_TAUNT_RESET = 50725
# What a tank can turn a Guardian back with: the class taunts, Growl 6795 and Righteous Defense 31789,
# whose cast row on the Guardian sits beside the one on the friendly target.
GUARDIAN_TAUNTS = set(TAUNT_SPELLS) | {6795, 31789}
# A tank's taunts by where they land: Righteous Defense's 31789 lands on the ally, its 31790 on each attacker.
TANK_TAUNT_SPELLS = {355, 62124, 56222, 6795, 31790}
# Holds the bot tanks' class taunt actions in phase 3; guardian control casts its own directly.
PHASE_3_TAUNT_HOLD = "yogg-saron phase 3 taunt hold"
SPELL_ARMY_OF_THE_DEAD = 42650
NPC_ARMY_GHOUL = 24207
PHASE_3_ARMY_HOLD = "yogg-saron army hold"
ARMY_RELEASE_LOOK_MS = 10000
ARMY_TANK_DEATH_LOOK_MS = 25000

# Phase 3 split: ranged hit a Guardian only above the floor, otherwise Yogg; under it only in a gaze,
# never once Weakened. Melee stay on Yogg except for a gaze or a beacon-healed Guardian over the floor on a tank.
GUARDIAN_FLOOR_PCT = 30.0
GUARDIAN_WEAKENED_PCT = 10.0
BURN_PCT = 12.0
BURN_LOOK_MS = 60000
NPC_MARKED_IMMORTAL_GUARDIAN = 36064
PROPER_PET_TAG = 2
FACING_REACH = 12.0
# Deafening Roar: 2.3 s cast, then 4 s of silence within 50 yd. Aura Mastery with the caster's own
# Concentration Aura up puts 64364, silence immunity, on the raiders carrying that aura.
SPELL_DEAFENING_ROAR = 64189
SPELL_AURA_MASTERY_IMMUNE = 64364
ROAR_CAST_MS = 2300
# Hunter drags, and how long after a beacon heal its Guardian's hits are counted against its victims.
SPELL_DISTRACTING_SHOT = 20736
SPELL_FEIGN_DEATH = 5384
SPELL_DETERRENCE = 19263
DETERRENCE_COOLDOWN_MS = 90000
DISTRACTING_SHOT_COOLDOWN_MS = 8000
SHOT_BANDS = {"under 18 yd": 18.0, "18-26": 26.0, "26+": math.inf}
SHOT_REACHED = 3
SHOT_HEALABLE_PCT = 90.0
DRAG_WATCH_MS = 20000
DRAG_DEATH_LOOK_MS = 11000
DRAG_DEATH_SLACK_MS = 300
DRAG_COVER_LOOK_MS = 12000
DRAG_COVERS = ("tank", "covered", "bare")
BEACON_DANGER_PCT = 40
MARK_FULL_PCT = 70
MARK_BANDS = ("under 40", "40-70", "70+")
DRAG_CLAIM_GAP_MS = 6000
DRAG_CLAIM_CAP_MS = 15000
# Roster class ids. A paladin's, DK's or druid's taunt matches top threat for good, so only a tank's taunt
# takes a healed Guardian off them. A hunter's shot wears off by itself.
CLASS_HUNTER = 3
CLASS_DEATH_KNIGHT = 6
CLASS_DRUID = 11
CLASS_NAMES = {1: "warrior", 2: "paladin", 3: "hunter", 4: "rogue", 5: "priest", 6: "death knight", 7: "shaman",
               8: "mage", 9: "warlock", 11: "druid"}
TAUNT_DRAGGER_CLASSES = {2, 6, 11}
HANDBACK_KINDS = ("taunt dragger", "hunter", "tank", "other")
# When the module reads a drag taunt as taken or not, by when any taunt has landed, and how stale the
# Guardian's row may be at the check.
BEACON_TAUNT_CHECK_MS = 1500
BEACON_TAUNT_LAND_MS = 1000
MISSED_TAUNT_LOOK_MS = 12000
MISSED_SWING_LOOK_MS = 1000
MISSED_CHANNEL_END_MS = 200
TAUNT_ROW_SLACK_MS = 1000
BEACON_STAGE_SPOTS = ((1990.94, -4.40), (1996.06, -42.75), (2009.52, -6.19))
BEACON_DRAG_SPOTS = ((1983.68, 13.27), (1993.62, -62.23), (2017.05, 5.26))
BEACON_DRAG_NODE = "yogg-saron beacon drag action"
BEACON_WALK_LOOK_MS = 6000
BEACON_LANES = ("north", "south", "northeast")
STAGE_OFF_YD = 5.0
# How long into phase 3 a Nitro Boosts use counts as the walk to the station.
STATION_NITRO_WATCH_MS = 30000

# Phase 3 area rule: a spell needs this many units worth hitting within the trigger's radius of the target
# (distance minus each unit's reach). The actions it holds, by spell name.
PHASE_3_AREA_RADIUS = 8.0
PHASE_3_AREA_MIN_WORTH = 3
PHASE_3_AREA_SPELLS = {"Blizzard", "Flamestrike", "Blast Wave", "Dragon's Breath", "Cone of Cold", "Hurricane",
                       "Typhoon", "Volley", "Mind Sear", "Rain of Fire", "Seed of Corruption", "Fan of Knives",
                       "Swipe (Cat)", "Death and Decay", "Blood Boil", "Cleave", "Fire Nova", "Magma Totem"}
# What a cast at a Guardian in the 3 s before it left its tank is read as: a DoT, or anything hitting an
# area.
FLIP_CAUSE_MS = 3000
FLIP_DOTS = {"Corruption", "Immolate", "Unstable Affliction", "Curse of Agony", "Curse of Doom", "Haunt",
             "Moonfire", "Insect Swarm", "Shadow Word: Pain", "Vampiric Touch", "Devouring Plague",
             "Serpent Sting", "Flame Shock", "Rupture", "Living Bomb"}
FLIP_AREA = PHASE_3_AREA_SPELLS | {"Divine Storm", "Consecration", "Whirlwind", "Thunder Clap", "Blade Flurry",
                                   "Sweeping Strikes", "Multi-Shot", "Chain Lightning", "Starfall",
                                   "Howling Blast", "Pestilence", "Explosive Trap", "Bladestorm", "Holy Wrath",
                                   "Shockwave", "Hellfire", "Arcane Explosion"}

# Base durations in ms of the DoTs `yogg-saron phase 3 yogg dot` keeps on Yogg, plus the ones class rotations put
# there; talents and glyphs only lengthen them, so uptime read from these is a floor.
YOGG_DOTS = {"Corruption": 18000, "Unstable Affliction": 15000, "Immolate": 15000, "Curse of Agony": 24000,
             "Vampiric Touch": 15000, "Shadow Word: Pain": 18000, "Devouring Plague": 24000, "Insect Swarm": 12000,
             "Moonfire": 12000, "Serpent Sting": 15000, "Living Bomb": 12000, "Flame Shock": 18000}

# Phase 2's platform tentacles, and both Crush cones (64147 in 10-man, 65201 in 25-man).
TENTACLE_NAMES = {NPC_CRUSHER_TENTACLE: "Crusher", NPC_CONSTRICTOR_TENTACLE: "Constrictor",
                  NPC_CORRUPTOR_TENTACLE: "Corruptor"}
SPELL_CRUSH_CONES = (64147, 65201)
# How long after a stun lifts a Crush still counts against it: melee get a 4 s lead to leave the reach.
STUN_CRUSH_WATCH_MS = 5000

# A Death Ray's damage, and how long before a hit the walks that took the bot there are read.
SPELL_DEATH_RAY_DAMAGE = (63884, 63883)
DEATH_RAY_LOOK_MS = 3000
DEATH_RAY_DODGERS = ("yogg-saron phase 2 spacing action", "avoid aoe")
DEATH_RAY_CAST_LOOK_MS = 1500
NPC_DEATH_RAY = 33881
DEATH_RAY_WALK_IN_MS = 4000
DEATH_RAY_WALK_PROBES = {"yogg.rayportal": "portal walk", "yogg.raydetour": "body detour",
                         "yogg.raymelee": "reach melee", "yogg.rayspell": "reach spell", "yogg.rayheal": "heal reach",
                         "yogg.raylink": "brain link"}
BRAIN_LINK_WALK = "yogg-saron brain link action"
DEATH_RAY_CHANNELS = frozenset({
    "Mind Flay", "Mind Sear", "Penance", "Divine Hymn", "Hymn of Hope", "Arcane Missiles", "Blizzard", "Evocation",
    "Drain Life", "Drain Soul", "Drain Mana", "Health Funnel", "Rain of Fire", "Hellfire", "Hurricane",
    "Tranquility", "Volley"})

# The phase 3 tank swap: how far apart the Guardians on each tank are read after a swap starts, and how
# long after a taunt its Guardian sitting on the other tank counts as bounced back.
TANK_SWAP_LOOKS_MS = (0, 4000, 8000)
TAUNT_BOUNCE_MS = 4000
TAUNT_FADE_MS = 3000
TAUNT_FADE_LOOK_MS = 300
TAUNT_SHORT_YD = 10.0
TAUNT_FADE_HIT_MS = 2000
STASIS_RELEASE_MS = 3600
STASIS_CAUSE_MS = 1500
DEATH_AFTER_HIT_MS = 1500
SWAP_DEFER_LOOK_MS = 10000
SWAP_SHED_MS = 8000
SWAP_TAKER_PCT = 70.0
CONTROL_TAUNTS = {1: 355, 2: 62124, 6: 56222, 11: 6795}
SPELL_RIGHTEOUS_DEFENSE = 31789
RIGHTEOUS_DEFENSE_ALLY_YD = 40.0
SHED_KILL_LOOK_MS = 12000
BEACON_RETURN_MS = 8000
RETURN_WAIT_MS = 8000
STASIS_MS = 4000
RETURN_WAKE_MS = (-1000, 6000)
FRESH_KILL_MS = 12000
TAKEOVER_TAUNT_MS = 6000
TAKEOVER_KILL_MS = (-1000, 4000)
DRAG_TAUNT_MATCH_MS = 1500
HOLD_BURST = "hold burst until tank engaged"
SPELL_MISDIRECTION = 34477
# A tank's own buttons and the externals it gives or takes, by spell id.
TANK_BUTTONS = {31884: "Avenging Wrath", 498: "Divine Protection", 642: "Divine Shield", 6940: "Hand of Sacrifice",
                48788: "Lay on Hands", 27154: "Lay on Hands", 33206: "Pain Suppression", 47788: "Guardian Spirit"}
SPELL_LAY_ON_HANDS = (633, 2800, 10310, 27154, 48788)
SAVE_BUTTONS = {61336: ("Survival Instincts", 11, 180000, 61336), 22842: ("Frenzied Regeneration", 11, 180000, 22842),
                871: ("Shield Wall", 1, 300000, 871), 12975: ("Last Stand", 1, 180000, 12976),
                498: ("Divine Protection", 2, 180000, 498), 48792: ("Icebound Fortitude", 6, 120000, 48792)}
SAVE_EXTERNALS = {33206: ("Pain Suppression", 180000), 47788: ("Guardian Spirit", 180000),
                  6940: ("Hand of Sacrifice", 120000)}
SAVE_AURAS = {aura: name for name, _, _, aura in SAVE_BUTTONS.values()} | {
    spell: name for spell, (name, _) in SAVE_EXTERNALS.items()}
SAVE_LINE_PCT = 13.0
SAVE_LOW_PCT = 25.0
SAVE_FULL_PCT = 70.0
SAVE_GUARDIANS = 2
SAVE_DANGER_WEIGHT = 450
SAVE_DANGER_GAP_MS = 3000
SAVE_STEP_MS = 250
SAVE_DEATH_LOOK_MS = 3000
SAVE_OWN_SPAN_MS = 100
SAVE_HOLDS = ("yogg-saron tank button hold", "yogg-saron raid save hold", "yogg-saron save mana hold")
# When a healer's mana is read into phase 3, and what counts as a mana cooldown, by spell name.
HEALER_MANA_LOOKS_MS = (0, 60000, 120000, 180000)
HEALER_MANA_SPELLS = {"Mana Tide Totem", "Hymn of Hope", "Divine Plea", "Innervate", "Shadowfiend",
                      "Divine Illumination", "Restore Mana"}
GAZE_NODE = "yogg-saron lunatic gaze trigger"
# Kicks against Drain Life: (name, cooldown ms, range yd), and the slack on range for both units' reach,
# since the trace has positions, not combat reach.
KICK_SPELLS = {57994: ("Wind Shear", 6000, 25.0), 1766: ("Kick", 10000, 5.0), 6552: ("Pummel", 10000, 5.0),
               47528: ("Mind Freeze", 10000, 5.0), 72: ("Shield Bash", 12000, 5.0),
               2139: ("Counterspell", 24000, 30.0), 19647: ("Spell Lock", 24000, 30.0),
               19244: ("Spell Lock", 24000, 30.0)}
KICK_RANGE_SLACK = 6.0
# A kick this far ahead of a Drain Life's aura hit the channel in its first update, which can't be interrupted.
KICK_BEFORE_CHANNEL_MS = 150
# Drain Life ticks once a second from 1 s in. A cut channel's aura closes a little either side of the kick's row.
DRAIN_TICK_MS = 1000
KICK_MATCH_SLACK_MS = 200
MORTAL_STRIKE_SPELLS = (47485, 47486)


def sara_kills_needed(trace: Trace) -> int | None:
    """Guardian deaths inside 15 yd the phase costs, from Sara's own max health."""
    for guid in guids_of_entry(trace, NPC_SARA):
        maxhp = trace.maxhp.get(guid)
        if maxhp:
            return math.ceil(maxhp / SARA_NOVA_DAMAGE)
    return None


def phase_spans(trace: Trace) -> list[tuple[int, int, int]]:
    """(phase, start, end) over the whole file, from the change-only yogg.phase stream."""
    end = trace.records[-1].get("t", 0) if trace.records else 0
    return [(int(value or 0), start, stop)
            for value, start, stop in latch_spans(trace, "yogg.phase", end)]


def phase1_end(spans: list[tuple[int, int, int]]) -> int | None:
    """Where phase 1 stopped. Phase 2's start first: the latch is back on 1 once Sara respawns after a
    wipe, and a trace that lost its opening mark has only that tail left to call phase 1."""
    start2 = next((start for phase, start, _ in spans if phase == 2), None)
    if start2 is not None:
        return start2
    return next((stop for phase, _, stop in spans if phase == 1), None)


def back_to_back(deaths: list[tuple[int, float]],
                 window_ms: int = NOVA_GAP_MS) -> list[tuple[tuple[int, float], tuple[int, float]]]:
    """Consecutive Guardian deaths no further apart than the window, each as (t, radius)."""
    ordered = sorted(deaths)
    return [(a, b) for a, b in zip(ordered, ordered[1:]) if b[0] - a[0] <= window_ms]


def handover_nova_pair(deaths: list[int], down: int, lead_ms: int = 1500) -> tuple[int, int] | None:
    ordered = sorted(deaths)
    first = next((when for when in reversed(ordered) if down - lead_ms <= when <= down), None)
    if first is None:
        return None
    following = next((when for when in ordered if when > first), None)
    return (first, following) if following is not None else None


def handover_novas(novas: list[int], hits: list[int], deaths: list[int], down: int, ring: int,
                   slack_ms: int = 700) -> dict[str, tuple[int, int, int]]:
    counts = {"sara": [0, 0, 0], "window": [0, 0, 0], "after": [0, 0, 0]}
    live = [when for when in novas if when >= down - HANDOVER_LEAD_MS]

    def span(when: int) -> str:
        return "sara" if when <= down + HANDOVER_OWN_NOVA_MS else "window" if when < ring else "after"

    for when in live:
        counts[span(when)][0] += 1
    for index, rows in ((1, hits), (2, deaths)):
        for when in rows:
            near = min(live, key=lambda nova: abs(nova - when), default=None)
            if near is not None and abs(near - when) <= slack_ms:
                counts[span(near)][index] += 1
    return {key: tuple(row) for key, row in counts.items()}


def stepped_to(moves: list[tuple[int, float, float]], spot: tuple[float, float], radius: float) -> set[int]:
    return {guid for guid, x, y in moves if math.dist((x, y), spot) <= radius}


def nova_gaps(times) -> list[int]:
    """Time between consecutive Guardian deaths, in ms."""
    ordered = sorted(times)
    return [b - a for a, b in zip(ordered, ordered[1:])]


def beacon_splash(casters: list[tuple[float, float]], others: dict[int, tuple[float, float]],
                  radius: float = EMPOWERING_SHADOWS_RADIUS) -> list[int]:
    """The other Guardians a beacon heal reached: within `radius` of any caster at the cast. 64486 is an
    area aura applied once, so whoever was in reach then keeps the 20 s heal wherever it walks after."""
    return sorted(guid for guid, spot in others.items()
                  if any(math.dist(spot, caster) <= radius for caster in casters))


def guardian_spawn(first_seen: int, teleports: list[int]) -> int:
    """When a phase 3 Guardian arrived: a Simple Teleport that came with its first sample, else that
    sample. The cast at the wipe is not the arrival."""
    near = [when for when in teleports if when <= first_seen + GUARDIAN_SPAWN_TELEPORT_MS]
    return min(near) if near else first_seen


def kill_kind(on_it: int, non_tanks: int) -> str:
    """`focus` when at least half the bot non-tanks were on the Guardian, `splash` when one at most was,
    so splash or AoE finished it on nobody's schedule, `split` in between."""
    if non_tanks and on_it * 2 >= non_tanks:
        return "focus"
    return "splash" if on_it <= 1 else "split"


def kill_kinds(trace: Trace, deaths: list[tuple[int, int]]) -> list[str]:
    """kill_kind for each (t, guid) death, read off the last snapshot a second before it: by the death
    tick itself bots have already moved on."""
    snaps = trace.of("snap")
    stamps = [snap["t"] for snap in snaps]
    roster = roster_guids(trace)
    kinds = []
    for when, guid in deaths:
        index = bisect.bisect_right(stamps, when - 1000)
        rows = snaps[index - 1].get("u", []) if index else []
        bots = [row for row in rows
                if row[0] in roster and row[0] not in trace.humans and trace.role(row[0]) != "tank"
                and row[5] > 0 and len(row) > 7]
        kinds.append(kill_kind(sum(1 for row in bots if row[7] == guid), len(bots)))
    return kinds


def interpolate(before: tuple, after: tuple | None, when: int) -> tuple[float, float]:
    """Ground position at `when` between two (t, x, y) samples, or `before` itself with no later one.
    A running bot is up to ~3 yd past its last snapshot."""
    if after is None or after[0] <= before[0]:
        return before[1], before[2]
    share = (when - before[0]) / (after[0] - before[0])
    return before[1] + (after[1] - before[1]) * share, before[2] + (after[2] - before[2]) * share


def lower_neighbour(dying: tuple, others: list[tuple],
                    radius: float = NOVA_CHAIN_RADIUS) -> tuple[int, float, float] | None:
    """(guid, hp, distance) of the lowest other living Guardian under the gap floor within `radius` of
    the dying one, every Guardian as (guid, x, y, hp)."""
    best = None
    for guid, x, y, hp in others:
        if guid == dying[0] or not 0 < hp < NOVA_GAP_HEALTH_PCT:
            continue
        far = math.dist((x, y), dying[1:3])
        if far <= radius and (best is None or hp < best[1]):
            best = (guid, hp, far)
    return best


def home_ground(role: str, radius: float) -> bool:
    """Whether a raider this far from the middle stands where phase 1 puts it: the 21.5 yd station for
    ranged and healers, the leash for melee and tanks."""
    if role in ("ranged", "heal"):
        return abs(radius - RANGED_STATION) <= STATION_BAND
    return radius <= P1_LEASH


def came_back(series: list[tuple], trigger: float = NOVA_TRIGGER_RADIUS,
              reach: float = NOVA_REACH) -> tuple[int | None, float]:
    """(t first back inside the nova's reach after getting past the trigger radius, seconds inside from then).
    (None, 0.0) if it never got out or never came back."""
    points = [(t, far) for t, far in series if far is not None]
    out = False
    back_at = None
    inside = 0.0
    for index, (t, far) in enumerate(points):
        if not out:
            out = far >= trigger
            continue
        if far <= reach:
            back_at = t if back_at is None else back_at
            if index + 1 < len(points):
                inside += (points[index + 1][0] - t) / 1000
    return back_at, inside


def missing_probes(trace: Trace) -> list[str]:
    """`yogg.*` keys the source declares and this pull never emitted. Named outright, not resolved off the trace:
    a pull filed under the map resolves to no boss, so a trace-keyed check would report every key present."""
    return [key for key, _, _ in silent_keys(emitted_keys(trace), "yogg-saron")]


def show_banner(trace: Trace) -> None:
    gone = missing_probes(trace)
    if gone:
        print(f"probes absent from this trace: {', '.join(gone)}")
        print("  one pull is weak evidence: a phase it never reached stays silent too, and batch.py --probes"
              "\n  shows which of these no pull of this boss has ever written")
    else:
        print("all yogg.* probes present")


def show_phases(trace: Trace) -> None:
    print("PHASES")
    spans = phase_spans(trace)
    if not spans:
        print("  no yogg.phase rows - either a pre-probe trace, or nothing ever read the encounter")
        return

    for phase, start, stop in spans:
        print(f"  {PHASE_NAMES.get(phase, phase):8} {clock(start):>9} -> {clock(stop):>9}"
              f"  ({(stop - start) / 1000.0:6.1f} s)")

    keepers = keepers_from_auras(rec.get("sp") for rec in trace.of("aura") if rec.get("sp") in KEEPER_PASSIVES)
    print(f"\n  Keepers freed           : {', '.join(keepers) or 'none seen'}")

    # t=0 is the `pull src=bossstate` row, written when the boss state goes IN_PROGRESS inside Sara's InitFight.
    # First damage comes 20-30 s later and is not a pull marker.
    engaged = [rec["t"] for rec in notes(trace, "yogg.engaged") if rec.get("txt") == "engaged"]
    if engaged:
        late = min(engaged)
        note = "" if late < 2000 else "   <- nothing yogg-specific ran until here"
        print()
        print(f"  gate opens              : {clock(late)}, {late / 1000.0:.1f} s after the pull{note}")

    # Phase 1 only. Guardians come back in phase 3, but the station they have to die clear of is a
    # phase 1 thing and the ring geometry below means nothing once it is gone.
    p1_end = phase1_end(spans)

    guardians = guids_of_entry(trace, NPC_GUARDIAN)
    born = {guid: pts[0][0] for guid, pts in tracks(trace, guardians).items()}
    if born:
        early = [t for t in born.values() if t < 0]
        in_p1 = [t for t in born.values() if 0 <= t <= (p1_end or 0)]
        print(f"  Guardians in phase 1    : {len(in_p1)}, {len(early)} of them before the pull")

    # Where a Guardian died decides who its nova hits. Creature deaths are not in the `death` stream (roster
    # only), so the nova it casts at Sara on the way out is the only record it died.
    novas = [(rec["t"], rec.get("s")) for rec in trace.of("cast")
             if rec.get("sp") == SPELL_SHADOW_NOVA_SARA and rec["t"] <= (p1_end or 0)]
    where = tracks(trace, guardians)
    deaths = []
    dead = []
    spots = []
    for when, guid in novas:
        pts = [p for p in where.get(guid, []) if p[0] <= when]
        if pts:
            deaths.append((when, math.dist((pts[-1][1], pts[-1][2]), BODY)))
            dead.append((when, guid))
            spots.append((pts[-1][1], pts[-1][2]))
    kinds = dict(zip(deaths, kill_kinds(trace, dead)))
    radii = [radius for _, radius in deaths]
    if radii:
        wide = sum(1 for r in radii if r > RANGED_STATION - NOVA_RADIUS)
        print(f"  Guardian deaths         : {len(radii)}, median {statistics.median(radii):.1f} yd "
              f"from the middle")
        print(f"    reaching the {RANGED_STATION:.1f} yd station (over "
              f"{RANGED_STATION - NOVA_RADIUS:.1f} yd out): {wide} of {len(radii)}")
        print(f"    within {NOVA_RADIUS:.0f} yd of the ranged spot (the back line in the blast): "
              f"{station_catches(spots, RANGED_SPOT, NOVA_RADIUS)} of {len(radii)}")
        pulls = collections.Counter(rec.get("txt") for rec in notes(trace, "yogg.p1pull")
                                    if rec["t"] <= (p1_end or 0))
        print(f"    tank pulls onto the stack (yogg.p1pull): {pulls['pull']}")

        # The only number that says how close the phase came. A kill outside the nova's reach of Sara
        # does nothing at all for it, so 13 deaths can still be 9 kills.
        counted = sum(1 for r in radii if r <= NOVA_RADIUS)
        needed = sara_kills_needed(trace)
        if needed:
            short = needed - counted
            verdict = "enough" if short <= 0 else f"{short} short"
            print(f"    counting for Sara (inside {NOVA_RADIUS:.0f} yd): {counted} of the {needed}"
                  f" she needed - {verdict}")
        else:
            print(f"    counting for Sara (inside {NOVA_RADIUS:.0f} yd): {counted}"
                  f"  (no Sara unit row, so her health is unknown)")

        tally = collections.Counter(kinds.values())
        print(f"    by who was on them    : focus {tally['focus']}, split {tally['split']}, "
              f"splash {tally['splash']}   (bot non-tanks, a second before)")

        pairs = back_to_back(deaths)
        print(f"    under the {NOVA_GAP_MS / 1000:.0f} s gap: {len(pairs)}")
        for a, b in pairs:
            print(f"      {clock(a[0]):>9} at {a[1]:4.1f} yd {kinds[a]:6}, {clock(b[0]):>9} at {b[1]:4.1f} yd "
                  f"{kinds[b]:6}  ({(b[0] - a[0]) / 1000:.3f} s apart)")

        # A death beside a low Guardian: its nova takes a few percent off that one too, so the pair can go in one
        # tick. The bots hold the higher one back; humans, splash and parked Guardians can still line one up.
        chained = chain_deaths(trace, dead, guardians)
        print(f"    another Guardian under {NOVA_GAP_HEALTH_PCT:.0f}% inside {NOVA_CHAIN_RADIUS:.0f} yd: "
              f"{len(chained)}")
        for when, hp, far, after in chained:
            gone = f"it died {after:.3f} s later" if after is not None else "it outlived phase 1"
            print(f"      {clock(when):>9}  {hp:4.1f}% at {far:4.1f} yd, {gone}")

        if p1_end is not None:
            show_nova_gap(trace, dead, p1_end, guardians)
            down = first_seen(trace, guids_of_entry(trace, NPC_YOGG_SARON))
            show_free_low(trace, dead, pairs, min(down, p1_end) if down is not None else p1_end, guardians)

    show_handover(trace)


def show_room(trace: Trace) -> None:
    print("ROOM GATE")
    p1_end = phase1_end(phase_spans(trace))
    if p1_end is None:
        print("  no phase 1 in this trace")
        return
    show_room_gate(trace, p1_end)


def station_catches(spots: list[tuple[float, float]], station: tuple[float, float], reach: float) -> int:
    return sum(1 for spot in spots if math.dist(spot, station) < reach)


def inside_dodge_hits(moves: list[tuple[int, int, bool, float]], hits: list[tuple[int, int, float, bool]],
                      line: float) -> tuple[int, int, int]:
    last: dict[int, tuple[bool, float]] = {}
    events = sorted([(when, 0, guid, dodge, far) for when, guid, dodge, far in moves] +
                    [(when, 1, guid, died, far) for when, guid, far, died in hits])
    dodges_inside = sum(1 for _, _, dodge, far in moves if dodge and far < line)
    caught = dead = 0
    for _, kind, guid, flag, far in events:
        if kind == 0:
            last[guid] = (flag, far)
            continue

        dodge = last.get(guid)
        if dodge and dodge[0] and dodge[1] < line and far < line:
            caught += 1
            dead += int(flag)

    return dodges_inside, caught, dead


def chain_deaths(trace: Trace, dead: list[tuple[int, int]],
                 guardians: set) -> list[tuple[int, float, float, float | None]]:
    """(t, hp, distance, seconds until that one died) for each (t, guid) death with another Guardian under
    the gap floor inside chain range, read off the last snapshot before the death."""
    snaps = trace.of("snap")
    stamps = [snap["t"] for snap in snaps]
    died = {guid: when for when, guid in dead}
    rows = []
    for when, guid in dead:
        index = bisect.bisect_left(stamps, when)
        if not index:
            continue
        here = [(row[0], row[1], row[2], row[5]) for row in snaps[index - 1].get("u", []) if row[0] in guardians]
        dying = next((row for row in here if row[0] == guid), None)
        found = lower_neighbour(dying, here) if dying else None
        if found:
            other, hp, far = found
            after = died.get(other)
            rows.append((when, hp, far, (after - when) / 1000 if after is not None else None))
    return rows


def gap_leak(samples: list[tuple[int, int, int, float, bool]],
             step_ms: int = GAP_SAMPLE_MAX_MS) -> tuple[int, float, float, float]:
    by: dict[tuple[int, int], list[tuple[int, float]]] = collections.defaultdict(list)
    tanked = 0
    for window, guid, when, hp, tank_on in samples:
        by[(window, guid)].append((when, hp))
        tanked += int(tank_on)
    lost = seconds = 0.0
    for points in by.values():
        points.sort()
        for (t_a, hp_a), (t_b, hp_b) in zip(points, points[1:]):
            if t_b - t_a > step_ms or hp_b > hp_a:
                continue
            lost += hp_a - hp_b
            seconds += (t_b - t_a) / 1000
    windows = len({window for window, _ in by})
    rate = lost / seconds if seconds else 0.0
    share = tanked / len(samples) if samples else 0.0
    return windows, rate, seconds, share


def held_rows(rows: list[tuple[int, float, float, float]], gap_running: bool) -> set[int]:
    held = set()
    for guid, x, y, hp in rows:
        if not 0 < hp < NOVA_GAP_HEALTH_PCT or math.dist((x, y), BODY) > P1_AOE_HOLD_RADIUS:
            continue
        if gap_running or lower_neighbour((guid, x, y, hp), [row for row in rows if row[3] < hp]):
            held.add(guid)
    return held


def held_leak(samples: list[tuple[int, int, float, bool]],
              step_ms: int = GAP_SAMPLE_MAX_MS) -> dict[bool, tuple[float, float]]:
    by: dict[int, list[tuple[int, float, bool]]] = collections.defaultdict(list)
    for guid, when, hp, tank_on in samples:
        by[guid].append((when, hp, tank_on))
    lost = {True: 0.0, False: 0.0}
    seconds = {True: 0.0, False: 0.0}
    for points in by.values():
        points.sort()
        for (t_a, hp_a, on), (t_b, hp_b, _) in zip(points, points[1:]):
            if t_b - t_a > step_ms or hp_b > hp_a:
                continue
            lost[on] += hp_a - hp_b
            seconds[on] += (t_b - t_a) / 1000
    return {on: (lost[on] / seconds[on] if seconds[on] else 0.0, seconds[on]) for on in (True, False)}


def actions_in_windows(acts: list[tuple[int, str]], windows: list[tuple[int, int]]) -> collections.Counter:
    return collections.Counter(name for when, name in acts if any(start < when <= stop for start, stop in windows))


def nova_gap_samples(trace: Trace, dead: list[tuple[int, int]], p1_end: int,
                     guardians: set) -> tuple[list[tuple[int, int, int, float, bool]], list[tuple[int, int]]]:
    snaps = trace.of("snap")
    stamps = [snap["t"] for snap in snaps]
    tanks = {guid for guid in roster_guids(trace) if trace.role(guid) == "tank"}
    samples = []
    windows = []
    for when, dying in sorted(dead):
        stop = min(when + NOVA_GAP_MS, p1_end)
        found = False
        for snap in snaps[bisect.bisect_right(stamps, when):bisect.bisect_right(stamps, stop)]:
            rows = snap.get("u", [])
            low = {row[0] for row in rows
                   if row[0] in guardians and row[0] != dying and 0 < row[5] < NOVA_GAP_HEALTH_PCT
                   and math.dist((row[1], row[2]), BODY) <= P1_AOE_HOLD_RADIUS}
            if not low:
                continue
            found = True
            on = {row[7] for row in rows if row[0] in tanks and row[5] > 0 and len(row) > 7}
            samples.extend((when, guid, snap["t"], next(row[5] for row in rows if row[0] == guid), guid in on)
                           for guid in low)
        if found:
            windows.append((when, stop))
    return samples, windows


def show_nova_gap(trace: Trace, dead: list[tuple[int, int]], p1_end: int, guardians: set) -> None:
    samples, windows = nova_gap_samples(trace, dead, p1_end, guardians)
    count, rate, seconds, share = gap_leak(samples)
    acts = [(rec["t"], rec.get("a")) for rec in trace.of("act")
            if rec.get("vd") == "OK" and rec.get("a") in P1_AREA_ACTIONS]
    ran = actions_in_windows(acts, windows)
    top = ", ".join(f"{name} {n}" for name, n in ran.most_common(4)) or "none"
    print(f"    low Guardians in the gap: {count} windows, {rate:.1f}%/s over {seconds:.1f} s, a tank on one "
          f"{share:.0%}; area run: {top}")


def show_free_low(trace: Trace, dead: list[tuple[int, int]], pairs: list[tuple], until: int, guardians: set) -> None:
    died = sorted(when for when, _ in dead)
    bots = {guid for guid in roster_guids(trace) if guid not in trace.humans and trace.role(guid) != "tank"}
    snaps = [snap for snap in trace.of("snap") if 0 <= snap["t"] <= until]
    stamps = []
    seconds = 0.0
    for snap, following in zip(snaps, snaps[1:]):
        index = bisect.bisect_left(died, snap["t"])
        gap_running = index > 0 and snap["t"] - died[index - 1] < NOVA_GAP_MS
        rows = unparked_rows([(row[0], row[5], math.dist((row[1], row[2]), BODY))
                              for row in snap.get("u", []) if row[0] in guardians])
        targets = [row[7] if len(row) > 7 else 0 for row in snap.get("u", []) if row[0] in bots and row[5] > 0]
        if targets and ranged_past_free_low(rows, targets, gap_running) * 2 >= len(targets):
            stamps.append(snap["t"])
            seconds += (following["t"] - snap["t"]) / 1000.0
    runs = group_runs(stamps, GAP_SAMPLE_MAX_MS, 0)
    paired = runs_into_pairs(runs, [first[0] for first, _ in pairs])
    print(f"    focus past a free low one on the stack: {seconds:.1f} s in {len(runs)} runs, "
          f"{paired} followed by a pair under the gap")


def show_room_gate(trace: Trace, p1_end: int) -> None:
    moves = [rec for rec in trace.of("move")
             if rec.get("by") in P1_MOVERS and 0 <= rec.get("t", -1) <= p1_end]
    where = tracks(trace, {rec.get("g", 0) for rec in moves})
    stamps = {guid: [p[0] for p in pts] for guid, pts in where.items()}

    outside: collections.Counter = collections.Counter()
    for rec in moves:
        guid = rec.get("g", 0)
        index = bisect.bisect_right(stamps.get(guid, []), rec["t"])
        if not index:
            continue
        pts = where[guid]
        spot = interpolate(pts[index - 1], pts[index] if index < len(pts) else None, rec["t"])
        if math.dist(spot, BODY) > P1_ROOM_RADIUS + ROOM_GATE_SLACK:
            outside[rec["by"]] += 1

    counts = ", ".join(f"{mover} {count}" for mover, count in outside.most_common()) or "none"
    door = "  (station and leash: the walk in from the door)" if any(m in DOOR_MOVERS for m in outside) else ""
    print(f"  moves begun outside the room (over {P1_ROOM_RADIUS:.1f} yd, "
          f"{ROOM_GATE_SLACK:.1f} yd slack): {counts}{door}")

    roster = roster_guids(trace)
    entered = room_entries(tracks(trace, roster, cols=("t", "x", "y", "hp")), p1_end)
    by_role: dict[str, list[int]] = collections.defaultdict(list)
    never = []
    for guid, when in entered.items():
        if when is None:
            never.append(trace.name(guid))
        else:
            by_role[trace.role(guid)].append(when)
    if by_role or never:
        print("  inside the room after the pull:")
        for role, times in sorted(by_role.items()):
            print(f"    {role:7} {len(times):2}  median {clock(int(statistics.median(times)))}, "
                  f"last {clock(max(times))}")
        if never:
            print(f"    never inside alive in phase 1: {len(never)}  {', '.join(sorted(never))}")

    late = [rec for rec in trace.of("cast")
            if 0 <= rec["t"] <= BLESSING_WINDOW_MS and rec.get("sp") in SPELL_BLESSINGS]
    if late:
        names = collections.Counter(SPELL_BLESSINGS[rec["sp"]] for rec in late)
        print(f"  blessings cast after the pull: {', '.join(f'{name} {n}' for name, n in names.most_common())}, last at"
              f" {clock(max(rec['t'] for rec in late))}  (classes not reached by then fight without them)")


def room_entries(samples: dict[int, list[tuple]], p1_end: int) -> dict[int, int | None]:
    """Per guid, the first (t, x, y, hp) sample from the pull to the end of phase 1 that is alive and inside the
    room, or None for a bot that never got there alive."""
    out: dict[int, int | None] = {}
    for guid, pts in samples.items():
        out[guid] = next((t for t, x, y, hp in pts
                          if 0 <= t <= p1_end and hp > 0 and math.dist((x, y), BODY) <= P1_ROOM_RADIUS), None)
    return out


def show_handover(trace: Trace) -> None:
    """Sara hits 0, Yogg is summoned invisible, and 18 s later ACTION_YOGG_SARON_APPEAR lights the knockback ring and
    summons the Brain. Who was still in the ring, and did the anchor hold them within healer reach?"""
    down = first_seen(trace, guids_of_entry(trace, NPC_YOGG_SARON))
    ring = first_seen(trace, guids_of_entry(trace, NPC_BRAIN))
    if down is None or ring is None or ring <= down:
        return

    print(f"  handover                : {clock(down)} -> {clock(ring)} "
          f"({(ring - down) / 1000.0:.1f} s)")

    roster = roster_guids(trace)
    standing: dict[int, float] = {}
    for snap in trace.of("snap"):
        if abs(snap["t"] - ring) > 400:
            continue
        for row in snap.get("u", []):
            if row[0] in roster and row[5] > 0:
                standing.setdefault(row[0], math.dist((row[1], row[2]), BODY))

    inside: dict[str, list[bool]] = collections.defaultdict(list)
    for guid, far in standing.items():
        inside[trace.role(guid)].append(far <= KNOCKBACK_RADIUS)
    if inside:
        parts = ", ".join(f"{role} {sum(v)} of {len(v)}"
                          for role, v in sorted(inside.items()) if v)
        print(f"    in the {KNOCKBACK_RADIUS} yd ring when it lit: {parts}")

    # Health from the same row, because the dead are out of all of this: a corpse keeps its last spot in
    # the snapshot, then releases to the entrance.
    where = tracks(trace, roster, ("t", "x", "y", "hp"))
    stamps = {guid: [row[0] for row in rows] for guid, rows in where.items()}

    def spots_at(when: int) -> dict[int, tuple[float, float]]:
        found: dict[int, tuple[float, float]] = {}
        for guid, rows in where.items():
            index = bisect.bisect_right(stamps[guid], when)
            if index and rows[index - 1][3] > 0:
                found[guid] = (rows[index - 1][1], rows[index - 1][2])

        return found

    # The spread is the measure of the scatter, and the centre's bearing says which way it went: the
    # back line is one bearing of the 360 and the anchor is the only one that keeps them in reach.
    ring_spots = spots_at(ring)
    front = {guid: spot for guid, spot in ring_spots.items()
             if trace.role(guid) in ("melee", "tank") and guid not in trace.humans}
    healers = [spot for guid, spot in ring_spots.items() if trace.role(guid) == "heal"]
    if front:
        spread = max(math.dist(a, b) for a in front.values() for b in front.values())
        cx = sum(spot[0] for spot in front.values()) / len(front)
        cy = sum(spot[1] for spot in front.values()) / len(front)
        print(f"    front line at the ring: {spread:.1f} yd across {len(front)} bots, centre "
              f"{math.dist((cx, cy), BODY):.1f} yd out at bearing "
              f"{math.degrees(math.atan2(cy - BODY[1], cx - BODY[0])) % 360:.0f} deg, "
              f"{math.dist((cx, cy), RANGED_SPOT):.1f} yd from the station spot")
        for role, spot, what in (("tank", HANDOVER_TANK_SPOT, "anchor"), ("melee", RANGED_SPOT, "ranged spot")):
            own = [where for guid, where in front.items() if trace.role(guid) == role]
            if not own:
                continue
            off = [math.dist(where, spot) for where in own]
            out, total = beyond_reach(own, healers, HEAL_DISTANCE)
            print(f"      {role} from the {what}: median {statistics.median(off):.1f} yd, max {max(off):.1f}"
                  f"   beyond every healer's {HEAL_DISTANCE:.1f} yd: {out} of {total}")

    gaps: dict[int, list[float]] = collections.defaultdict(list)
    for when in range(ring, ring + HANDOVER_WATCH_MS, HANDOVER_WATCH_STEP_MS):
        here = spots_at(when)
        heals = [spot for guid, spot in here.items() if trace.role(guid) == "heal"]
        if not heals:
            continue
        for guid, spot in here.items():
            if trace.role(guid) in ("melee", "tank"):
                gaps[guid].append(min(math.dist(spot, heal) for heal in heals))
    if gaps:
        flat = [gap for one in gaps.values() for gap in one]
        loose = sorted((trace.name(guid) for guid, one in gaps.items()
                        if any(gap > HEAL_DISTANCE for gap in one)))
        print(f"    in the {HANDOVER_WATCH_MS // 1000} s after the ring, out of every healer's reach at "
              f"some point: {len(loose)} of {len(gaps)}")
        print(f"      gap to the nearest healer: median {statistics.median(flat):.1f} yd, "
              f"worst {max(flat):.1f}" + (f"   {', '.join(loose)}" if loose else ""))

    # Whether the walk to the anchor wakes anything. A cloud marks its Guardian 10 s before it arrives, so a
    # walk inside that window shows up as a Guardian after it. Phase 1 ends before any cloud is left near the anchor.
    clouds = guids_of_entry(trace, NPC_OMINOUS_CLOUD)
    guardians = guids_of_entry(trace, NPC_GUARDIAN)
    frames = [(snap["t"], {row[0]: (row[1], row[2]) for row in snap.get("u", [])})
              for snap in trace.of("snap")]
    born: dict[int, int] = {}
    for when, spots in frames:
        for guid in spots:
            if guid in guardians and guid not in born:
                born[guid] = when
    woke = sum(1 for one in born.values() if down <= one - CLOUD_SUMMON_DELAY_MS <= ring)
    at_ring = min(frames, key=lambda frame: abs(frame[0] - ring))[1] if frames else {}
    near = sum(1 for guid in clouds if guid in at_ring
               and math.dist(at_ring[guid], HANDOVER_TANK_SPOT) <= CLOUD_SUMMON_REACH)
    print(f"    Guardians from a cloud marked inside the window: {woke}, clouds within "
          f"{CLOUD_SUMMON_REACH} yd of the anchor when the ring lit: {near}")

    # The bot tank stands at the anchor with the melee and still wants to hold what is left; both walks are
    # forced. More than one crossing is the two trading the tick, and a refused move never got the motion master.
    far = RANGED_STATION - RANGED_BAND_TOLERANCE
    for guid in sorted((one for one in roster
                        if trace.role(one) == "tank" and one not in trace.humans), key=trace.name):
        rows = [row for row in tracks(trace, {guid}).get(guid, []) if down <= row[0] <= ring]
        if not rows:
            continue

        refused: collections.Counter = collections.Counter()
        for rec in trace.of("move"):
            if rec.get("g") == guid and down <= rec["t"] <= ring and not rec.get("ok"):
                refused[rec.get("by")] += 1

        out = [math.dist((row[1], row[2]), BODY) for row in rows]
        turns = crossings(out, P1_CLOUD_FREE_RADIUS, far)
        says = ", ".join(f"{name} {count}" for name, count in refused.most_common(2)) or "none"
        print(f"    {trace.name(guid)}: {turns} crossings between the middle and the anchor, "
              f"{out[-1]:.1f} yd out when the ring lit;  refused: {says}")

    held = collections.Counter(rec.get("txt") for rec in notes(trace, "yogg.handover"))
    if held:
        print(f"    yogg.handover         : {dict(held)}")

    # Nothing fetches a parked Guardian here, so a park leaves the low one to bleed out while the raid
    # burns a fresh one.
    focus = collections.Counter(rec.get("txt") for rec in notes(trace, "yogg.p1focus")
                                if down <= rec["t"] <= ring)
    killed = sum(1 for rec in trace.of("cast")
                 if rec.get("sp") == SPELL_SHADOW_NOVA_SARA and down <= rec["t"] < ring)
    print(f"    Guardian deaths in the window: {killed};  yogg.p1focus in it: {dict(focus) or 'none'}")

    front = {guid for guid in roster if trace.role(guid) in ("tank", "melee")}
    healers = {guid for guid in roster if trace.role(guid) == "heal"}
    steps = [(rec.get("g"), rec.get("x", 0.0), rec.get("y", 0.0)) for rec in trace.of("move")
             if rec.get("by") == P1_SPACING and rec.get("ok") and down <= rec["t"] <= ring and rec.get("g") in front]
    back = stepped_to(steps, BODY, P1_LEASH)
    dodged = collections.Counter(str(rec.get("txt")) for rec in notes(trace, "yogg.p1dodge")
                                 if down <= rec["t"] <= ring and rec.get("g") in healers)
    print(f"    front line stepped back to the middle: tanks {sum(1 for g in back if trace.role(g) == 'tank')}, "
          f"melee {sum(1 for g in back if trace.role(g) == 'melee')};  healer yogg.p1dodge in it: "
          f"{dict(dodged) or 'none'}")

    pair = handover_nova_pair([rec["t"] for rec in trace.of("cast") if rec.get("sp") == SPELL_SHADOW_NOVA_SARA], down)
    if pair:
        first, following = pair
        melee = {guid for guid in roster if trace.role(guid) == "melee"}
        bars = sorted(round(rec.get("hp", 0.0)) for rec in trace.of("dmg")
                      if rec.get("sp") in SPELL_SHADOW_NOVAS and rec.get("d") in melee
                      and abs(rec["t"] - following) <= 300)
        healed = sum(rec.get("a", 0) - rec.get("oh", 0) for rec in trace.of("heal")
                     if first < rec["t"] < following and rec.get("s") in healers and rec.get("d") in melee)
        died = sum(1 for rec in death_records(trace)
                   if rec.get("g") in melee and abs(rec["t"] - following) <= 300)
        span = (following - first) / 1000.0
        print(f"    the nova after Sara's: +{span:.1f} s, melee bars before it {bars}, {died} died;  "
              f"healing on melee between {healed / max(span, 0.1) / 1000:.1f}k/s")

    melee = {guid for guid in roster if trace.role(guid) == "melee"}
    stop = next((end for phase, _, end in phase_spans(trace) if phase == 2), ring)
    split = handover_novas([rec["t"] for rec in trace.of("cast") if rec.get("sp") == SPELL_SHADOW_NOVA_SARA
                            and rec["t"] <= stop],
                           [rec["t"] for rec in trace.of("dmg") if rec.get("sp") in SPELL_SHADOW_NOVAS
                            and rec.get("d") in melee],
                           [rec["t"] for rec in death_records(trace) if rec.get("g") in melee], down, ring)
    said = ", ".join(f"{what} {count}, {hit} hits, {died} died" for what, (count, hit, died) in
                     (("Sara's own", split["sara"]), ("to the ring", split["window"]), ("after it", split["after"])))
    print(f"    novas on the melee: {said}")

    victims = snapshot_rows(trace, guardians)
    on_melee = [(row[0] - down) / 1000 for guid in guardians for row in victims.get(guid, [])
                if down <= row[0] < ring and row[6] > 0 and row[8] in melee]
    samples = {row[0] for guid in guardians for row in victims.get(guid, []) if down <= row[0] < ring}
    step = (ring - down) / 1000 / max(len(samples), 1)
    print(f"    Guardians on a melee in the window: {len(on_melee) * step:.1f} s, "
          f"{sum(1 for when in on_melee if when > HANDOVER_CHASE_S) * step:.1f} s of it past {HANDOVER_CHASE_S} s")

    # With no Guardian left the raid drops combat before the ring lights, and the non-combat engine
    # takes over: food and drink sit a bot down with no AI for up to 18 s.
    guardians = guids_of_entry(trace, NPC_GUARDIAN)
    deaths = {rec.get("s"): rec["t"] for rec in trace.of("cast") if rec.get("sp") == SPELL_SHADOW_NOVA_SARA}
    born = {guid: pts[0][0] for guid, pts in tracks(trace, guardians).items() if pts}
    alive = [guid for guid, when in born.items() if when <= ring and deaths.get(guid, ring + 1) > ring]
    before = [when for when in deaths.values() if when <= ring]
    if alive:
        # How far out they stood is the risk: they follow the front line, and two dying together on top
        # of it kill melee.
        far = sorted(math.dist(spot[:2], BODY) for spot in
                     (at(trace, guid, ring) for guid in alive) if spot)
        where = f"  at {', '.join(f'{one:.1f}' for one in far)} yd out" if far else ""
        print(f"    Guardians alive at the ring: {len(alive)}{where}")
    elif before:
        print(f"    last phase 1 Guardian died {(ring - max(before)) / 1000:.1f} s before the ring")

    # The ones left at the ring die after the barrier, past where the phase 1 nova gap stops. Two 1-2 s
    # apart leave melee no time to be healed between them.
    after = [when for when in deaths.values() if when > ring]
    gaps = nova_gaps(after + [max(before)] if before and after else after)
    if gaps:
        said = ", ".join(f"{gap / 1000.0:.1f}" for gap in gaps)
        print(f"    leftover deaths after the ring: gaps {said} s, under {NOVA_GAP_MS / 1000:.0f} s: "
              f"{sum(1 for gap in gaps if gap < NOVA_GAP_MS)}")
    # Where they detonate, which the leash decides in phase 1 and nothing decides after it.
    roster = roster_guids(trace)
    for guid, when in sorted(deaths.items(), key=lambda one: one[1]):
        if when <= ring:
            continue

        spot = at(trace, guid, when)
        if not spot:
            continue

        caught = [other for other in roster
                  if (seen := at(trace, other, when))
                  and math.dist(seen[:2], spot[:2]) <= NOVA_TRIGGER_RADIUS]
        print(f"      {clock(when):>9}  {math.dist(spot[:2], BODY):4.1f} yd out, {len(caught)} raiders "
              f"inside {NOVA_TRIGGER_RADIUS:.0f} yd")

    left = collections.Counter(rec.get("txt") for rec in notes(trace, "yogg.leftover"))
    if left:
        print(f"    yogg.leftover         : {dict(left)}")

    # The raid may work the next Guardian while a low one waits out its gap, but has to come back once it is
    # free, or that one bleeds out on nobody's schedule.
    died = sorted(deaths.values())
    end = max((when for when in died if when > ring), default=ring)
    ranged = {guid for guid in roster if trace.role(guid) == "ranged" and guid not in trace.humans}
    snaps = [snap for snap in trace.of("snap") if down <= snap["t"] <= end]
    past = 0.0
    for snap, following in zip(snaps, snaps[1:]):
        index = bisect.bisect_left(died, snap["t"])
        gap_running = index > 0 and snap["t"] - died[index - 1] < NOVA_GAP_MS
        rows = [(row[0], row[5]) for row in snap.get("u", []) if row[0] in guardians]
        targets = [row[7] if len(row) > 7 else 0 for row in snap.get("u", [])
                   if row[0] in ranged and row[5] > 0]
        if ranged_past_free_low(rows, targets, gap_running) >= 3:
            past += (following["t"] - snap["t"]) / 1000.0
    print(f"    3+ ranged on a higher Guardian while a low one was free to kill: {past:.1f} s")

    # Whose ground the raid is standing on once the leash is gone.
    spans = [(start, stop) for phase, start, stop in phase_spans(trace) if phase == 2]
    if spans:
        start, stop = spans[0]
        theirs, ours = [], []
        for snap in trace.of("snap"):
            if not start <= snap["t"] <= stop:
                continue

            for row in snap.get("u", []):
                if row[0] in roster:
                    ours.append((row[1], row[2]))
                elif row[0] in guardians:
                    theirs.append((row[1], row[2]))

        for what, spots in (("raid", ours), ("Guardians", theirs)):
            if not spots:
                continue

            out = sorted(math.dist(spot, BODY) for spot in spots)
            arc = sector_share(spots, BODY, 30)
            busiest = sorted(arc.items(), key=lambda one: -one[1])[:3]
            said = ", ".join(f"{edge}-{edge + 30} deg {share * 100:.0f}%" for edge, share in busiest)
            print(f"    phase 2 {what:10}: median {statistics.median(out):4.1f} yd out "
                  f"({out[0]:.1f}-{out[-1]:.1f}), mostly {said}")

    ate = []
    for rec in trace.of("act"):
        if rec.get("a") in ("eat", "drink") and rec.get("vd") == "OK" and 0 <= rec["t"] <= ring:
            spot = at(trace, rec.get("g"), rec["t"])
            if spot and math.dist(spot[:2], BODY) <= STACK_FOOD_RADIUS:
                ate.append((rec["t"], trace.name(rec.get("g")), rec["a"], math.dist(spot[:2], BODY)))
    print(f"    ate or drank inside {STACK_FOOD_RADIUS:.0f} yd: {len(ate)}")
    for when, name, what, far in ate:
        print(f"      {clock(when):>9}  {name:13} {what:5} {far:4.1f} yd")


def fervor_holds(trace: Trace, until: int) -> dict[int, list[tuple[int, int, bool]]]:
    """guid -> (start, end, ran) for each Sara's Fervor a roster member picked up before `until`, `ran`
    being whether the phase 1 dodge moved it while it held the aura."""
    roster = roster_guids(trace)
    opened: dict[int, int] = {}
    spans: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in trace.of("aura"):
        guid = rec.get("d")
        if rec.get("sp") != SPELL_SARAS_FERVOR or guid not in roster or rec["t"] > until:
            continue
        if not rec.get("r"):
            opened.setdefault(guid, rec["t"])
        elif guid in opened:
            spans[guid].append((opened.pop(guid), rec["t"]))
    for guid, start in opened.items():
        spans[guid].append((start, start + FERVOR_MS))

    dodges: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("by") == P1_SPACING:
            dodges[rec.get("g")].append(rec["t"])
    return {guid: [(start, end, any(start <= t <= end for t in dodges[guid])) for start, end in rows]
            for guid, rows in spans.items()}


def show_fervor(trace: Trace) -> None:
    print("SARA'S FERVOR")
    p1_end = phase1_end(phase_spans(trace))
    if p1_end is None:
        print("  no phase 1 in this trace")
        return

    holds = fervor_holds(trace, p1_end)
    runs = sorted(((start, guid, end) for guid, rows in holds.items() for start, end, ran in rows if ran))
    print(f"  holders: {sum(len(rows) for rows in holds.values())}, ran from a nova: {len(runs)}")

    guardians = guids_of_entry(trace, NPC_GUARDIAN)
    snaps = trace.of("snap")
    stamps = [snap["t"] for snap in snaps]
    moves: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        moves[rec.get("g")].append(rec)

    # Past the trigger radius the dodge stands down, and the station, the leash or a reach walks the bot
    # straight back. A run that ends up inside the nova's reach again while holding Fervor was undone.
    back = 0
    for start, guid, end in runs:
        series = []
        for snap in snaps[bisect.bisect_left(stamps, start):bisect.bisect_right(stamps, end)]:
            rows = {row[0]: row for row in snap.get("u", [])}
            me = rows.get(guid)
            if not me or me[5] <= 0:
                continue
            lows = [math.dist(me[1:3], row[1:3]) for other, row in rows.items()
                    if other in guardians and row[5] > 0]
            series.append((snap["t"], min(lows) if lows else None))
        back_at, inside = came_back(series)
        head = f"    {trace.name(guid):13} {trace.role(guid):6} {clock(start):>9} -> {clock(end):>9}"
        if back_at is None:
            # Never getting out reads the same as never coming back, and they are opposite outcomes.
            out = max((far for _, far in series if far is not None), default=None)
            print(f"{head}  " + ("no reading" if out is None else
                                 "stayed out" if out >= NOVA_TRIGGER_RADIUS else
                                 f"never left, closest {min(far for _, far in series if far is not None):.1f} yd"))
            continue
        back += 1
        walkers = collections.Counter(rec.get("by") for rec in moves[guid]
                                      if back_at - 1500 <= rec["t"] <= back_at and rec.get("by") != P1_SPACING)
        print(f"{head}  back inside {NOVA_REACH} yd at {clock(back_at)}, {inside:.1f} s inside, "
              f"walked back by {dict(walkers)}")
    print(f"  back inside the nova while holding: {back} of {len(runs)}")

    died: dict[int, list[int]] = collections.defaultdict(list)
    for rec in death_records(trace):
        died[rec.get("g")].append(rec["t"])
    hits = []
    for rec in trace.of("dmg"):
        guid = rec.get("d")
        if rec.get("sp") not in SPELL_SHADOW_NOVAS or not rec.get("a") or guid not in holds:
            continue
        if any(start <= rec["t"] <= end for start, end, _ in holds[guid]):
            hits.append((rec["t"], guid, rec["a"], any(0 <= t - rec["t"] <= 1500 for t in died[guid])))
    print(f"  novas on Fervor holders: {len(hits)}, lethal {sum(1 for hit in hits if hit[3])}")
    for when, guid, amount, lethal in hits:
        print(f"    {clock(when):>9}  {trace.name(guid):13} {amount:6d}{'  died' if lethal else ''}")

    show_runner_spawns(trace, holds, p1_end, guardians)


def show_runner_spawns(trace: Trace, holds: dict, p1_end: int, guardians: set) -> None:
    """Guardians whose cloud only Fervor runners marked: everybody in reach at the mark was mid-run or
    walking back from one, and off its own ground. Orbit 2 over the stacked station is never one of these."""
    roster = roster_guids(trace)
    clouds = guids_of_entry(trace, NPC_OMINOUS_CLOUD)
    snaps = trace.of("snap")
    stamps = [snap["t"] for snap in snaps]

    def running(guid: int, when: int) -> bool:
        return any(ran and start <= when <= end + FERVOR_AFTER_MS for start, end, ran in holds.get(guid, []))

    born: dict[int, tuple[int, list]] = {}
    for snap in snaps:
        for row in snap.get("u", []):
            if row[0] in guardians and row[0] not in born:
                born[row[0]] = (snap["t"], row[1:3])

    summoned = []
    for when, where in sorted(born.values(), key=lambda value: value[0]):
        if not 0 <= when <= p1_end:
            continue
        spawn = {row[0]: row for row in snaps[min(bisect.bisect_left(stamps, when), len(snaps) - 1)].get("u", [])}
        near = sorted((math.dist(spawn[cloud][1:3], where), cloud) for cloud in clouds if cloud in spawn)
        if not near or near[0][0] > 4.0:
            continue
        cloud = near[0][1]

        mark = when - CLOUD_SUMMON_DELAY_MS
        who: dict[int, tuple[float, int, float]] = {}
        for snap in snaps[bisect.bisect_left(stamps, mark - CLOUD_MARK_WINDOW_MS):
                          bisect.bisect_right(stamps, mark + CLOUD_MARK_WINDOW_MS)]:
            rows = {row[0]: row for row in snap.get("u", [])}
            if cloud not in rows:
                continue
            for member in roster:
                row = rows.get(member)
                if not row:
                    continue
                gap = math.dist(row[1:3], rows[cloud][1:3])
                if gap <= CLOUD_MARK_REACH and (member not in who or gap < who[member][0]):
                    who[member] = (gap, snap["t"], math.dist(row[1:3], BODY))

        if who and all(running(member, t) and not home_ground(trace.role(member), far)
                       for member, (_, t, far) in who.items()):
            summoned.append((when, [(trace.name(member), trace.role(member), far) for member, (_, _, far) in who.items()]))

    print(f"  Guardians only runners summoned: {len(summoned)}")
    for when, who in summoned:
        print(f"    {clock(when):>9}  " + ", ".join(f"{name}/{role} {far:.1f} yd out" for name, role, far in who))


def summon_bands(distance: float) -> tuple[int, ...]:
    """Which cloud orbits can summon a Guardian on a bot this far from the middle, 1-indexed (each reaches 8.5 yd either
    side)."""
    return tuple(index for index, ring in enumerate(CLOUD_ORBITS, 1)
                 if abs(distance - ring) < CLOUD_SUMMON_REACH)


def orbit_label(distance: float) -> str:
    return "+".join(f"orbit{index}" for index in summon_bands(distance)) or "clear"


def orbit_of(radius: float) -> int:
    return next((index for index, ring in enumerate(CLOUD_ORBITS, 1)
                 if abs(radius - ring) < CLOUD_ORBIT_TOLERANCE), 0)


def orbit_lap_s(index: int) -> float:
    return 2.0 * math.pi * CLOUD_ORBITS[index - 1] / CLOUD_SPEED


def inner_orbits() -> list[int]:
    return [index for index, ring in enumerate(CLOUD_ORBITS, 1)
            if ring - INFORM_CLOUD_REACH < INFORM_CLOUD_MIN_RANGE]


def entries(flags: list[bool]) -> int:
    return sum(1 for index, flag in enumerate(flags) if flag and (index == 0 or not flags[index - 1]))


def dodge_followups(rows: list[tuple[int, str]], window_ms: int) -> tuple[int, int]:
    """Cloud dodges, and how many followed a nova or fervor one inside the window, over (t, reason).
    Stepping out of a blast lands the bot where an orbit reaches and the pile it left does not."""
    total = after = 0
    stepped: int | None = None
    for when, reason in sorted(rows):
        if reason in ("nova", "fervor"):
            stepped = when
        elif reason == "cloud":
            total += 1
            if stepped is not None and when - stepped <= window_ms:
                after += 1

    return total, after


def beyond_reach(spots: list[tuple[float, float]], healers: list[tuple[float, float]],
                 reach: float) -> tuple[int, int]:
    """How many of `spots` had no healer within `reach`, and how many spots there were. With no healer
    standing anywhere, nothing is reachable: a raid with its healers dead is not a raid in range."""
    out = sum(1 for spot in spots
              if not any(math.dist(spot, healer) <= reach for healer in healers))

    return out, len(spots)


def nearest_over_track(spots, other, clear_yd: float) -> tuple[float | None, bool]:
    """The nearest this bot got to a point over the samples given, and whether it was ever further out
    than `clear_yd`. A bot that stepped out of a blast and was walked back in answers both."""
    gaps = [math.dist(spot, other) for spot in spots if spot]
    if not gaps:
        return None, False

    return min(gaps), max(gaps) > clear_yd


def sector_share(spots, origin, width: int) -> dict[int, float]:
    """What share of the samples fell in each bearing sector around `origin`, keyed by the sector's
    lower edge in degrees. Bearings wrap, so due east is sector 0 and never 360."""
    if width <= 0:
        return {}

    counted: dict[int, int] = {}
    for spot in spots:
        if not spot:
            continue

        bearing = math.degrees(math.atan2(spot[1] - origin[1], spot[0] - origin[0])) % 360
        edge = int(bearing // width) * width
        counted[edge] = counted.get(edge, 0) + 1

    total = sum(counted.values())

    return {edge: count / total for edge, count in sorted(counted.items())} if total else {}


def ranged_past_free_low(rows, targets, gap_running: bool) -> int:
    """How many of `targets` sit on a Guardian healthier than the lowest one under the gap floor, while that one is free
    to kill (no gap running, no lower one beside it). Rows are (guid, hp) per Guardian; a target of 0 is nobody."""
    if gap_running:
        return 0

    living = {guid: hp for guid, hp in rows if hp > 0}
    low = [(hp, guid) for guid, hp in living.items() if hp < NOVA_GAP_HEALTH_PCT]
    if not low:
        return 0

    floor, lowest = min(low)

    return sum(1 for target in targets if target != lowest and living.get(target, 0) > floor)


def unparked_rows(rows: list[tuple[int, float, float]], leash: float = P1_LEASH) -> list[tuple[int, float]]:
    return [(guid, hp) for guid, hp, far in rows if hp >= NOVA_GAP_HEALTH_PCT or far <= leash]


def runs_into_pairs(runs: list[tuple[int, int]], pair_starts: list[int], window_ms: int = NOVA_GAP_MS) -> int:
    return sum(1 for first, last in runs if any(first <= when <= last + window_ms for when in pair_starts))


def moving_at(spot, before, still_yd: float) -> bool:
    """Whether the bot had moved more than `still_yd` between the two samples. A missing sample counts
    as standing, because not knowing is not evidence of a walk."""
    if not spot or not before:
        return False

    return math.dist(spot, before) > still_yd


def rez_pairs(deaths: list[tuple[int, int]], rezzes: list[int],
              window_ms: int) -> list[tuple[int, int, int | None]]:
    """Each death with the first resurrection inside `window_ms` after it, or None when nobody came.
    Matched on time because a battle rez cast row never names its target."""
    ordered = sorted(rezzes)

    return [(when, guid, next((one for one in ordered if when <= one <= when + window_ms), None))
            for when, guid in sorted(deaths)]


def resisted_share(landed: int, resisted: int) -> float:
    """The share of one hit that resistance took off, 0.0 when the hit landed nothing at all."""
    total = landed + resisted
    return resisted / total if total > 0 else 0.0


def chain_pairs(stamps: list[int], window_ms: int) -> list[tuple[int, int]]:
    """Consecutive stamps no further apart than `window_ms`. Three in a row is two pairs, because the
    middle one is both the end of one chain and the start of the next."""
    ordered = sorted(stamps)
    return [(first, second) for first, second in zip(ordered, ordered[1:])
            if second - first <= window_ms]


def cooldown_gap(presses: list[int], cooldown_ms: int, when: int) -> int | None:
    """How long after `when` the earliest of `presses` comes back off cooldown, or None if one was
    already available then. Nothing pressed is also None: the button was in hand."""
    ready = [press + cooldown_ms for press in presses]
    if not ready or any(back <= when for back in ready):
        return None

    return min(ready) - when


def dodge_zone(distance: float) -> str:
    """Which of phase 1's three bands a spot this far from the middle sits in: cloud-free circle, inner orbit's own
    reach, or past it. "An orbit reaches" cannot tell, the station always has one."""
    if distance <= PILE_LEASH:
        return "core"

    return "inner orbit" if distance <= CLOUD_ORBITS[0] + CLOUD_SUMMON_REACH else "beyond"


def crossings(distances: list[float], near: float, far: float) -> int:
    """How many times a track went from inside `near` to beyond `far`. One is a walk; more is two movers trading the
    tick, each clearing the other's hold, so the bot ends the window mid-stride."""
    count = 0
    inside = False
    for distance in distances:
        if distance <= near:
            inside = True
        elif distance >= far:
            count += inside
            inside = False

    return count


def cloud_exposure(trace: Trace, until: int) -> dict[str, collections.Counter]:
    roster = roster_guids(trace)
    out: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
    for snap in trace.of("snap"):
        if not 0 <= snap["t"] <= until:
            continue
        for row in snap.get("u", []):
            if row[0] not in roster or len(row) <= 5 or row[5] <= 0:
                continue
            distance = math.dist(row[1:3], BODY)
            if distance <= P1_ROOM_RADIUS:
                out[trace.role(row[0])][orbit_label(distance)] += 1
    return out


def show_clouds(trace: Trace) -> None:
    print("CLOUD ORBITS")
    p1_end = phase1_end(phase_spans(trace))
    exposure = cloud_exposure(trace, p1_end) if p1_end is not None else {}
    if not exposure:
        print("  no phase 1 samples inside the room")
        return

    print(f"  phase 1 samples by the orbits that reach them ({' / '.join(f'{ring:.1f}' for ring in CLOUD_ORBITS)} yd,"
          f" {CLOUD_SPEED:.1f} yd/s)")
    for role in sorted(exposure):
        total = sum(exposure[role].values())
        shares = "  ".join(f"{value}: {count * 100.0 / total:4.1f}%" for value, count in exposure[role].most_common(4))
        print(f"  {role:7} {shares}")

    dodges = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.p1dodge"))
    if dodges:
        print(f"\n  phase 1 dodge reasons : {dict(dodges)}")
    station = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.p1station"))
    if station:
        print(f"  station re-issues     : {dict(station)}")
    taunts = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.p1taunt"))
    if taunts:
        print(f"  phase 1 taunts        : {dict(taunts)}  (counts = still inside 15 yd of Sara)")

    show_dodge_destinations(trace)
    show_stepout_leads(trace)
    show_cloud_spawns(trace)


def show_dodge_destinations(trace: Trace) -> None:
    """Where a phase 1 dodge sends a bot, and how many orbits reach it there. Shadow Nova clears at 20 yd, so the
    nearest safe spot is just inside the inner orbit\'s edge, where two reach: the step-out wakes the next Guardian."""
    dodges: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in notes(trace, "yogg.p1dodge"):
        dodges[rec.get("g", 0)].append((rec["t"], str(rec.get("txt", ""))))
    if not dodges:
        return

    issued: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok") and rec.get("by") == "yogg-saron phase 1 spacing action":
            issued[rec.get("g", 0)].append(rec)

    # The note names the reason, the move that follows carries the destination, so the two have to be
    # paired to say anything about where a given reason sends a bot.
    landed: dict[tuple[str, str], list[tuple[float, float]]] = collections.defaultdict(list)
    for guid, items in dodges.items():
        for when, reason in items:
            move = next((rec for rec in issued.get(guid, []) if when <= rec["t"] <= when + DODGE_MOVE_MS),
                        None)
            if not move:
                continue

            spot = (move.get("x", 0.0), move.get("y", 0.0))
            landed[(trace.role(guid), reason)].append(
                (math.dist(spot, BODY), math.dist(spot, RANGED_SPOT)))

    if landed:
        print()
        print(f"  where a dodge lands, from the middle   ({RANGED_STATION:.1f} yd is the station)")
        print("    role    why      n  median    max   an orbit reaches  two do  in the stack")
        for (role, reason), spots in sorted(landed.items()):
            out = sorted(distance for distance, _ in spots)
            count = len(spots)
            reaches = sum(1 for distance, _ in spots if summon_bands(distance))
            both = sum(1 for distance, _ in spots if len(summon_bands(distance)) > 1)
            stack = sum(1 for distance, from_spot in spots
                        if from_spot <= RANGED_STACK_RADIUS
                        and abs(distance - RANGED_STATION) <= RANGED_BAND_TOLERANCE)
            print(f"    {role:7} {reason:7} {count:3} {out[count // 2]:6.1f} {out[-1]:6.1f}"
                  f"   {reaches * 100 // count:14}% {both * 100 // count:6}% {stack * 100 // count:12}%")

    # What can summon where the melee dodge put them, which is the question the columns above cannot
    # answer: at the station band an orbit always reaches, on purpose.
    zones = collections.Counter(dodge_zone(distance)
                                for distance, _ in landed.get(("melee", "cloud"), []))
    if zones:
        parts = "  ".join(f"{zone} {zones[zone]}" for zone in ("core", "inner orbit", "beyond"))
        print(f"    of {sum(zones.values())} melee cloud dodges, by what reaches them there:  {parts}")

    loops = []
    for guid, items in dodges.items():
        if trace.role(guid) not in ("melee", "tank"):
            continue

        total, after = dodge_followups(items, DODGE_FOLLOWUP_MS)
        steps = sum(1 for _, reason in items if reason in ("nova", "fervor"))
        if total or steps:
            loops.append((after, steps, total, trace.name(guid)))

    if loops:
        print()
        print(f"  melee cloud dodges inside {DODGE_FOLLOWUP_MS // 1000} s of the bot's own step-out")
        for after, steps, total, name in sorted(loops, reverse=True):
            print(f"    {name:14} stepped out {steps:3}, dodged a cloud {total:3},"
                  f" of those after a step-out {after:3}")


def show_stepout_leads(trace: Trace) -> None:
    """How long before the nova a melee step-out leaves, by what opened it. Measured to the first Guardian nova (its
    death) from one inside the trigger radius at decision time; health misleads, the opener is often dead by then."""
    p1_end = phase1_end(phase_spans(trace))
    if p1_end is None:
        return

    novas = sorted((rec["t"], rec.get("s")) for rec in trace.of("cast")
                   if rec.get("sp") == SPELL_SHADOW_NOVA_SARA)
    guardians = guids_of_entry(trace, NPC_GUARDIAN)
    issued: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok") and rec.get("by") == "yogg-saron phase 1 spacing action":
            issued[rec.get("g", 0)].append(rec["t"])

    # Who each nova actually hit, so a step-out can be scored on whether it got the bot out rather
    # than on how early it left.
    struck: dict[int, set[int]] = collections.defaultdict(set)
    for rec in trace.of("dmg"):
        if rec.get("sp") in SPELL_SHADOW_NOVAS:
            struck[rec.get("s")].add(rec.get("d"))

    leads: dict[str, list[float]] = collections.defaultdict(list)
    dodged_nothing: collections.Counter = collections.Counter()
    caught: collections.Counter = collections.Counter()
    for rec in notes(trace, "yogg.p1dodge"):
        reason = str(rec.get("txt", ""))
        when = rec["t"]
        guid = rec.get("g", 0)
        if reason not in ("nova", "fervor") or when > p1_end or trace.role(guid) != "melee":
            continue
        if not any(when <= moved <= when + DODGE_MOVE_MS for moved in issued.get(guid, [])):
            continue

        here = at(trace, guid, when)
        if not here:
            continue

        lead = None
        for fired, caster in novas:
            if not when <= fired <= when + STEP_OUT_LEAD_MS or caster not in guardians:
                continue
            spot = at(trace, caster, when)
            if spot and math.dist(spot[:2], here[:2]) <= NOVA_TRIGGER_RADIUS:
                lead = (fired - when) / 1000.0
                caught[reason] += guid in struck.get(caster, set())
                break

        if lead is None:
            dodged_nothing[reason] += 1
        else:
            leads[reason].append(lead)

    if not leads and not dodged_nothing:
        return

    print()
    print(f"  how long before the nova a melee step-out left  (the walk out takes "
          f"{STEP_OUT_WALK_MS / 1000:.1f} s)")
    for reason in ("nova", "fervor"):
        got = sorted(leads.get(reason, []))
        missed = dodged_nothing[reason]
        if not got and not missed:
            continue
        says = (f"median {statistics.median(got):4.1f} s, max {got[-1]:4.1f}" if got
                else "no nova to measure against")
        print(f"    {reason:7} {len(got) + missed:3}  {says}"
              f"   over 5 s early {sum(1 for one in got if one > 5):2}"
              f"   dodged nothing inside {STEP_OUT_LEAD_MS // 1000} s {missed:2}"
              f"   took it anyway {caught[reason]:2} of {len(got)}")


def show_cloud_spawns(trace: Trace) -> None:
    """Which Guardians the raid summoned by standing on a cloud, and which Sara's timer sent. The cloud comes from the
    spawn position, the marker from 10 s earlier (63031 is a 10 s aura), else it blames whoever stands there."""
    frames = [(snap["t"], {row[0]: (row[1], row[2]) for row in snap.get("u", [])})
              for snap in trace.of("snap")]
    if not frames:
        print("\n  no snapshots, so nothing to attribute")
        return

    guardians = guids_of_entry(trace, NPC_GUARDIAN)
    clouds = guids_of_entry(trace, NPC_OMINOUS_CLOUD)
    roster = roster_guids(trace)
    if not clouds:
        print("\n  no Ominous Cloud was ever sampled, so spawns cannot be attributed")
        return

    # What had moved a foot onto the cloud, which is the difference between a bot that walked into one
    # and a bot a dodge put there.
    dodges: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in notes(trace, "yogg.p1dodge"):
        dodges[rec.get("g", 0)].append((rec["t"], str(rec.get("txt", ""))))

    def moved_by(guid: int, when: int) -> tuple[str, float] | None:
        past = [(t, why) for t, why in dodges.get(guid, []) if when - DODGE_FOLLOWUP_MS <= t <= when]
        if not past:
            return None
        t, why = past[-1]

        return why, (when - t) / 1000.0

    def frame_at(when: int):
        return min(frames, key=lambda frame: abs(frame[0] - when))

    cloud_orbit = {}
    for guid in clouds:
        for _, positions in frames:
            if guid in positions:
                cloud_orbit[guid] = orbit_of(math.dist(positions[guid], BODY))
                break

    born: dict[int, tuple[int, tuple[float, float]]] = {}
    for when, positions in frames:
        for guid in positions:
            if guid in guardians and guid not in born:
                born[guid] = (when, positions[guid])

    print("\nCLOUD SPAWNS")
    per_orbit = collections.Counter()
    contact = collections.Counter()
    station_woke = collections.Counter()
    detail = []
    for guid, (when, where) in sorted(born.items(), key=lambda kv: kv[1][0]):
        _, positions = frame_at(when)
        near = sorted((math.dist(positions[cloud], where), cloud)
                      for cloud in clouds if cloud in positions)
        if not near or near[0][0] > 4.0:
            detail.append((when, 0, []))
            continue

        gap, cloud = near[0]
        orbit = cloud_orbit.get(cloud, 0)
        per_orbit[orbit] += 1

        mark = when - CLOUD_SUMMON_DELAY_MS
        _, marked = frame_at(mark)
        _, before = frame_at(mark - 1000)
        who = []
        if cloud in marked:
            inside = [guid2 for guid2 in roster
                      if guid2 in marked and math.dist(marked[guid2], marked[cloud]) <= CLOUD_SUMMON_REACH]
            who = sorted((round(math.dist(marked[guid2], marked[cloud]), 1), trace.name(guid2),
                          trace.role(guid2), moved_by(guid2, mark),
                          (moving_at(marked.get(guid2), before.get(guid2), WALK_STILL_YD),
                           round(math.dist(marked[guid2], BODY), 1)))
                         for guid2 in inside)
            station_woke[orbit] += any(trace.role(guid2) in BACK_LINE_ROLES
                                       and math.dist(marked[guid2], RANGED_SPOT) <= RANGED_STACK_RADIUS
                                       for guid2 in inside)
        if who:
            contact[orbit] += 1
        detail.append((when, orbit, who))

    for when, orbit, who in detail:
        names = ", ".join(f"{name}/{role} {gap}{'w' if step else ''}"
                          + (f" <-{sent[0]} {sent[1]:.0f}s" if sent else "")
                          for gap, name, role, sent, (step, _) in who) or "-"
        ring = f"orbit{orbit}" if orbit else "no cloud"
        print(f"  {clock(when):>9}  {ring:<9}  {names}")

    # The inner orbits are the load-bearing ones: InformCloud skips every cloud within 20 yd of Sara,
    # so Sara's timer can never pick them and every Guardian off them was summoned by a player.
    inner = inner_orbits()
    ours = sum(count for orbit, count in per_orbit.items() if orbit in inner)
    ours += sum(count for orbit, count in contact.items() if orbit not in inner)
    total = sum(per_orbit.values())
    print(f"\n  by orbit: {dict(sorted(per_orbit.items()))}   of {len(born)} Guardians")
    print(f"  the raid's own feet: {ours} of {total}"
          f"   (every orbit {'/'.join(str(i) for i in inner)} spawn, plus any other with a raider"
          f" inside {CLOUD_SUMMON_REACH} yd at the mark)")
    print(f"  Sara's timer: {total - ours}"
          f"   (20-18-16-14-12-10 s, and it can only pick a cloud over"
          f" {INFORM_CLOUD_MIN_RANGE:.0f} yd out)")

    # Melee separately from the back line: the back line's blob is one bearing of the 360 and it pays
    # for the station on purpose, while a melee foot on a cloud is a dodge that went the wrong way.
    feet = [who for _, _, who in detail if any(role == "melee" for _, _, role, _, _ in who)]
    sent = sum(1 for who in feet if any(role == "melee" and moved for _, _, role, moved, _ in who))
    walking = sum(1 for who in feet
                  if any(role == "melee" and step for _, _, role, _, (step, _) in who))
    out = [radial for who in feet for _, _, role, _, (_, radial) in who if role == "melee"]
    if feet:
        print(f"  melee feet: {len(feet)} of {total}, of those with a dodge behind them: {sent}, "
              f"with a melee walking at the mark: {walking}   (w marks a walker above)")
        past = sum(1 for one in out if one > PILE_LEASH)
        print(f"    those melee stood a median {statistics.median(out):.1f} yd out, {past} of {len(out)}"
              f" past the {PILE_LEASH:.1f} yd the inner orbit cannot reach")

    show_station_cost(trace, {cloud: orbit for cloud, orbit in cloud_orbit.items() if orbit}, station_woke, total)


def station_reach(cloud: tuple[float, float], back_line: list[tuple[float, float]]) -> bool:
    return any(math.dist(spot, RANGED_SPOT) <= RANGED_STACK_RADIUS and math.dist(cloud, spot) <= CLOUD_SUMMON_REACH
               for spot in back_line)


def show_station_cost(trace: Trace, cloud_orbit: dict[int, int], woke: collections.Counter, total: int) -> None:
    p1_end = phase1_end(phase_spans(trace))
    if p1_end is None or not cloud_orbit:
        return

    back_line = {guid for guid in roster_guids(trace) if trace.role(guid) in BACK_LINE_ROLES}
    flags: dict[int, list[bool]] = collections.defaultdict(list)
    stamps: list[int] = []
    clouds_at: list[dict[int, tuple[float, float]]] = []
    for snap in trace.of("snap"):
        if not 0 <= snap["t"] <= p1_end:
            continue
        rows = snap.get("u", [])
        spots = [(row[1], row[2]) for row in rows if row[0] in back_line and len(row) > 5 and row[5] > 0]
        here = {row[0]: (row[1], row[2]) for row in rows if row[0] in cloud_orbit}
        stamps.append(snap["t"])
        clouds_at.append(here)
        for cloud, spot in here.items():
            flags[cloud].append(station_reach(spot, spots))

    passes = collections.Counter()
    for cloud, seen in flags.items():
        passes[cloud_orbit[cloud]] += entries(seen)

    steps = collections.Counter()
    for rec in notes(trace, "yogg.p1dodge"):
        guid = rec.get("g", 0)
        if str(rec.get("txt", "")) != "cloud" or guid not in back_line or not 0 <= rec["t"] <= p1_end:
            continue
        index = bisect.bisect_right(stamps, rec["t"]) - 1
        spot = at(trace, guid, rec["t"])
        if index < 0 or not spot or math.dist(spot[:2], RANGED_SPOT) > RANGED_STACK_RADIUS:
            continue
        nearest = min(clouds_at[index].items(), key=lambda item: math.dist(item[1], spot[:2]), default=None)
        if nearest:
            steps[cloud_orbit[nearest[0]]] += 1

    print(f"\n  the station's cost by orbit, phase 1 (a back-line bot within {RANGED_STACK_RADIUS:.0f} yd of the"
          f" {RANGED_STATION:.1f} yd spot in a cloud's {CLOUD_SUMMON_REACH} yd)")
    print("    orbit  radius  lap s  passes  woke  cloud steps there")
    for index in range(1, len(CLOUD_ORBITS) + 1):
        if passes[index] or woke[index] or steps[index]:
            print(f"    {index:5}  {CLOUD_ORBITS[index - 1]:6.1f}  {orbit_lap_s(index):5.0f}  {passes[index]:6}"
                  f"  {woke[index]:4}  {steps[index]:5}")
    print(f"    the station woke {sum(woke.values())} of {total} Guardians on a cloud")


def show_portals(trace: Trace) -> None:
    print("PORTAL WAVES")
    waves = [(rec["t"], int(rec.get("txt", 0))) for rec in notes(trace, "yogg.wave")]
    if waves:
        for when, ordinal in waves:
            print(f"  wave {ordinal:<2} opened at {clock(when)}")
    else:
        print("  no yogg.wave rows - no wave was ever seen, or this trace predates the clock")

    team = sorted({rec.get("g", 0) for rec in notes(trace, "yogg.brainteam") if rec.get("txt") == "1"})
    if team:
        roles = collections.Counter(trace.role(guid) for guid in team)
        names = ", ".join(trace.name(guid) for guid in team)
        print(f"\n  brain team ({len(team)}): {dict(roles)}")
        print(f"    {names}")

    # What the assignment cost: assigned-against-nearest says whether bots walk to the closest spot.
    assigned, nearest = [], []
    for rec in notes(trace, "yogg.portalslot"):
        slot = int(rec.get("txt", 0))
        where = position_at(trace, rec.get("g", 0), rec["t"])
        if not where or not 0 <= slot < len(PORTAL_SPOTS):
            continue
        assigned.append(math.dist(where, PORTAL_SPOTS[slot]))
        nearest.append(min(math.dist(where, spot) for spot in PORTAL_SPOTS))
    if assigned:
        print(f"\n  walk to the assigned spot: median {statistics.median(assigned):.1f} yd"
              f", nearest spot was {statistics.median(nearest):.1f} yd  ({len(assigned)} assignments)")

    states = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.portal"))
    if states:
        print(f"  portal intent rows   : {dict(states)}")

    # Who actually got down. The room is the only proof: the portal creature is not hostile, so no
    # snapshot samples one, and a click that failed leaves nothing else behind.
    arrived = {rec.get("g", 0) for rec in notes(trace, "yogg.room")
               if str(rec.get("txt", "")) in ("stormwind", "icecrown", "chamber", "brain")}
    if team:
        print(f"  reached the brain level: {len(arrived & set(team))} of {len(team)} on the team"
              f" ({len(arrived)} bots in all)")

    show_portal_drop(trace, waves)

    show_rooms(trace, waves)


def walked_for_a_portal(trace: Trace, guids: set[int], start: int, until: int) -> set[int]:
    """Of `guids`, those whose walk-to-a-portal node ran at all. It needs the skull or diamond raid mark, which only a
    Flee click hands back, so a bot teleported out by Induce Madness or killed below never fires it."""
    return {rec.get("g", 0) for rec in trace.of("act")
            if rec.get("a") == "yogg-saron move to enter portal action"
            and rec.get("g") in guids and start <= rec["t"] <= until}


def room_team_roles(roles: dict[int, str]) -> str:
    counts = collections.Counter(roles.values())
    text = " ".join(f"{role} {counts[role]}" for role in sorted(counts))
    return text if counts["heal"] else f"{text}, NO HEALER"


def spent_clicks(clicks: list[tuple[int, int]], entries: list[tuple[int, int]],
                 window_ms: int = SPENT_CLICK_WINDOW_MS) -> dict[int, tuple[int, int | None]]:
    out: dict[int, tuple[int, int | None]] = {}
    for when, guid in sorted(clicks):
        if guid in out:
            continue
        if any(other == guid and 0 <= at_ms - when <= window_ms for at_ms, other in entries):
            continue
        after = [at_ms for at_ms, other in entries if other == guid and at_ms >= when]
        out[guid] = (when, min(after) if after else None)
    return out


def walks_while_holding(intents: list[tuple[int, str]], moves: list[tuple[int, str]], node: str) -> int:
    count = 0
    for when, by in moves:
        if by != node:
            continue
        index = bisect.bisect_right(intents, (when, "￿")) - 1
        if index >= 0 and intents[index][1] == "holding":
            count += 1
    return count


def left_held_spot(intents: list[tuple[int, str]], moves: list[tuple[int, str]], open_ms: int,
                   lead_ms: int = 300) -> list[str] | None:
    before = [(when, intent) for when, intent in intents if when < open_ms]
    if not before or before[-1][1] == "holding":
        return None
    held = [index for index, (_, intent) in enumerate(before) if intent == "holding"]
    if not held:
        return None
    last_hold, left = before[held[-1]][0], before[held[-1] + 1][0]
    return sorted({by for when, by in moves if last_hold - lead_ms <= when <= left})


def rebuild_losses(changes: list[tuple[int, tuple, tuple, tuple]],
                   near_yd: float = PORTAL_NEAR_SPOT_YD) -> list[tuple[int, float, float]]:
    out = []
    for guid, old, new, where in changes:
        from_old, from_new = math.dist(where, old), math.dist(where, new)
        if from_old <= near_yd and from_new > from_old:
            out.append((guid, from_old, from_new))
    return out


def portal_walk_rows(trace: Trace) -> tuple[dict[int, list[tuple[int, str]]], dict[int, list[tuple[int, str]]]]:
    intents: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in notes(trace, "yogg.portal"):
        intents[rec.get("g", 0)].append((rec["t"], str(rec.get("txt", ""))))
    moves: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok"):
            moves[rec.get("g", 0)].append((rec["t"], str(rec.get("by", ""))))
    for rows in intents.values():
        rows.sort()
    return intents, moves


def plan_rounds(rows: list[tuple[int, int, int]], gap_ms: int = PLAN_ROUND_MS) -> dict[int, dict[int, int]]:
    rounds: dict[int, dict[int, int]] = {}
    first = None
    for when, guid, slot in sorted(rows):
        if first is None or when - first > gap_ms:
            first = when
        rounds.setdefault(first, {})[guid] = slot
    return rounds


def show_portal_drop(trace: Trace, waves: list[tuple[int, int]]) -> None:
    """Portals taken against bots told to take one. AddPortals spawns RAID_MODE(4, 10) per wave, one use each, so the
    gap is bots that walked to a used spot or, when the node never ran, never walked."""
    if not waves:
        return

    slot_rows = [(rec["t"], rec.get("g", 0), int(rec.get("txt", 0))) for rec in notes(trace, "yogg.portalslot")]
    assignments = plan_rounds(slot_rows)
    slots: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for when, guid, slot in slot_rows:
        slots[guid].append((when, slot))
    intents, moves = portal_walk_rows(trace)

    detours = sum(walks_while_holding(intents[guid], moves.get(guid, []), BODY_DETOUR_NODE) for guid in intents)
    print(f"\n  body detour walks while holding a portal spot: {detours}")

    print()
    for start, ordinal in waves:
        rounds = [when for when in assignments if when <= start]
        plan = assignments[max(rounds)] if rounds else {}
        stale = (start - max(rounds)) / 1000.0 if rounds else 0.0

        entries = [(rec["t"], rec.get("s")) for rec in trace.of("cast")
                   if rec.get("sp") == SPELL_ILLUSION_ROOM and start <= rec["t"] <= start + PORTAL_DESPAWN_MS]
        took = {guid for _, guid in entries}
        missed = {guid for guid in plan if guid not in took}
        late = sorted(when - start for when, _ in entries if when - start > PORTAL_LATE_ENTRY_MS)
        clicks = [(rec["t"], rec.get("s")) for rec in trace.of("cast")
                  if rec.get("sp") == SPELL_PORTAL_CLICK_VISUAL and start <= rec["t"] <= start + PORTAL_DESPAWN_MS]
        spent = spent_clicks(clicks, entries)
        unplanned = sorted(trace.name(guid) for guid in took if plan and guid not in plan)

        print(f"  wave {ordinal}: {len(took)} of {len(PORTAL_SPOTS)} portals taken,"
              f" {len(plan)} bots assigned a spot, plan was {stale:.0f} s old")
        print(f"    in over {PORTAL_LATE_ENTRY_MS / 1000:.0f} s after the open: {len(late)}"
              f"{' (' + ', '.join(f'{ms / 1000:.1f}' for ms in late) + ' s)' if late else ''};"
              f" clicked a spent portal: {len(spent)}"
              f"{', taken by a bot off the plan: ' + ', '.join(unplanned) if unplanned else ''}")
        for guid, (when, got_in) in sorted(spent.items(), key=lambda item: item[1][0]):
            outcome = f"in {(got_in - when) / 1000:.1f} s later" if got_in is not None else "never got in"
            print(f"      {trace.name(guid):14} {trace.role(guid):6} at +{(when - start) / 1000:.1f} s, {outcome}")

        left_by: collections.Counter = collections.Counter()
        left = 0
        changes = []
        for guid, rows in slots.items():
            wave_intents = [row for row in intents.get(guid, []) if start - PORTAL_DESPAWN_MS <= row[0]]
            nodes = left_held_spot(wave_intents, moves.get(guid, []), start)
            if nodes is not None:
                left += 1
                left_by.update(nodes or ["nothing recorded"])
            old = [slot for when, slot in rows if start - 30000 <= when < start - 50]
            new = [(when, slot) for when, slot in rows if start - 50 <= when <= start + 3000]
            if old and new and old[-1] != new[0][1]:
                where = position_at(trace, guid, new[0][0])
                if where:
                    changes.append((guid, PORTAL_SPOTS[old[-1]], PORTAL_SPOTS[new[0][1]], where))
        losses = rebuild_losses(changes)
        print(f"    left a held spot before the open: {left}"
              f"{' (' + ', '.join(f'{node} {n}' for node, n in left_by.most_common()) + ')' if left else ''};"
              f" moved off a near spot by the open's rebuild: {len(losses)}"
              f"{' (' + ', '.join(f'{trace.name(guid)} {a:.1f} -> {b:.1f} yd' for guid, a, b in losses) + ')' if losses else ''}")
        if missed:
            walked = walked_for_a_portal(trace, missed, start, start + PORTAL_DESPAWN_MS)
            for label, who in (("walked and never got one", missed & walked),
                               ("never walked, the node never ran", missed - walked)):
                if who:
                    print(f"    assigned, {label}: {', '.join(sorted(trace.name(guid) for guid in who))}")


def show_rooms(trace: Trace, waves: list[tuple[int, int]]) -> None:
    """What each wave did with its room. A wave that never reaches `fighting` was stood in, not cleared; every tentacle
    is disguised on arrival, so a bot with none in sight has nothing to reveal one with and the room reads clear."""
    if not waves:
        return

    tentacles = set()
    for entry in (NPC_INFLUENCE_TENTACLE,) + NPC_TENTACLE_DISGUISES:
        tentacles |= guids_of_entry(trace, entry)

    ends = [start for start, _ in waves[1:]] + [trace.records[-1].get("t", 0) if trace.records else 0]
    print()
    for (start, ordinal), stop in zip(waves, ends):
        window = [rec for rec in notes(trace, "yogg.room") if start <= rec["t"] <= stop]
        rooms = collections.Counter(str(rec.get("txt", "")) for rec in window
                                    if str(rec.get("txt", "")) in ("stormwind", "icecrown", "chamber"))
        if not rooms:
            print(f"  wave {ordinal}: nobody reached an illusion room")
            continue

        room, bots = rooms.most_common(1)[0]
        entered = min(rec["t"] for rec in window if str(rec.get("txt", "")) == room)

        states = {str(rec.get("txt", "")) for rec in notes(trace, "yogg.roomstate")
                  if start <= rec["t"] <= stop}
        engaged = [rec["t"] for rec in trace.of("cast")
                   if start <= rec["t"] <= stop and rec.get("tgt") in tentacles]

        if engaged:
            delay = f"{(min(engaged) - entered) / 1000.0:.1f} s to the first cast at a tentacle"
        else:
            delay = "NEVER cast at a tentacle"
        cleared = "cleared" if states & {"tobrain", "atbrain"} else "not cleared"
        team = room_team_roles({rec.get("g", 0): trace.role(rec.get("g", 0)) for rec in window
                                if str(rec.get("txt", "")) == room})
        print(f"  wave {ordinal} {room:10} {bots} bots, entered {clock(entered)}, {delay}, {cleared}, {team}")
        print(f"    states: {', '.join(sorted(states)) or 'none'}")

    show_frozen(trace)
    show_vetoes(trace)


def show_frozen(trace: Trace) -> None:
    """Longest a bot went holding a target and casting nothing: what a vetoed walk looks like from outside, somewhere to
    be and no way to get there."""
    frozen = idle_windows(trace, IDLE_MS)
    if not frozen:
        print(f"\n  nobody held a target for {IDLE_MS / 1000:.0f} s without casting")
        return

    print(f"\n  held a target and cast nothing for over {IDLE_MS / 1000:.0f} s:")
    for window in sorted(frozen, key=lambda w: (w["quiet"], w["start"], w["guid"]), reverse=True)[:8]:
        guid = window["guid"]
        print(f"    {trace.name(guid):14} {trace.role(guid):6} {window['quiet'] / 1000.0:5.1f} s"
              f" from {clock(window['start'])}")


def show_vetoes(trace: Trace) -> None:
    """Which multiplier zeroed which action, and how often. A veto that zeroes a walk with nothing walking in its place
    is a bot standing still."""
    rows = veto_counts(trace)
    if not rows:
        return

    print("\n  multiplier vetoes:")
    for (multiplier, action), count in rows.most_common(10):
        print(f"    {count:5}  {multiplier} -> {action}")


def position_at(trace: Trace, guid: int, when: int):
    """Ground position only: everything here measures across a flat platform."""
    spot = at(trace, guid, when)
    return (spot[0], spot[1]) if spot else None


def burst_by_level(casts: list[tuple[int, int, int, float | None]]) -> tuple[int, list[tuple[int, int, int]]]:
    """Burst casts as (guid, spell, t, caster z): how many went off below the platform, and (guid, spell, t) of each
    one cast on it. A cast with no z sampled counts as neither."""
    below = 0
    above: list[tuple[int, int, int]] = []
    for guid, spell, when, z in casts:
        if z is None:
            continue
        if z < BRAIN_LEVEL_Z:
            below += 1
        else:
            above.append((guid, spell, when))
    return below, above


def show_phase2_burst(trace: Trace) -> None:
    """Phase 2 burst belongs to the Brain: one spent on a platform tentacle is down for the next portal."""
    spans = [(start, stop) for phase, start, stop in phase_spans(trace) if phase == 2]
    casts = []
    for rec in trace.of("cast"):
        guid, spell, when = rec.get("s", 0), rec.get("sp"), rec["t"]
        if (rec.get("tr") or spell not in BURST_SPELLS or trace.role(guid) == "heal"
                or not any(start <= when <= stop for start, stop in spans)):
            continue
        spot = at(trace, guid, when)
        casts.append((guid, spell, when, spot[2] if spot else None))
    if not casts:
        return
    below, above = burst_by_level(casts)
    names = ", ".join(f"{trace.name(guid)} {BURST_SPELLS[spell]} {clock(when)}" for guid, spell, when in above)
    print(f"  phase 2 burst    : {below} below the platform, {len(above)} on it{' - ' + names if names else ''}")


def show_brain(trace: Trace) -> None:
    print("BRAIN ROOM")

    rooms = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.room"))
    if rooms:
        print(f"  room reads       : {dict(rooms)}")

    # The deadlock: a bot that never walks in has no target, the tentacle lives, the door stays shut.
    states = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.roomstate"))
    if states:
        print(f"  room states      : {dict(states)}")
    else:
        print("  no yogg.roomstate rows - nothing was ever in an illusion room")

    brains = guids_of_entry(trace, NPC_BRAIN)
    if brains:
        track = []
        for snap in trace.of("snap"):
            for row in snap.get("u", []):
                if row[0] in brains:
                    track.append((snap["t"], row[5]))
        if track:
            print(f"  Brain health     : {track[0][1]:.1f}% at {clock(track[0][0])}"
                  f" -> {track[-1][1]:.1f}% at {clock(track[-1][0])}"
                  f", low {min(hp for _, hp in track):.1f}%")
    else:
        print("  the Brain was never sampled")

    tentacles = guids_of_entry(trace, NPC_INFLUENCE_TENTACLE)
    if tentacles:
        # Nothing in the trace says a creature died (death and dmg streams are roster only), so report the last
        # health each was sampled at: a few percent if the raid killed it, near full if the phase despawned it.
        last = [rows[-1][1] for rows in tracks(trace, tentacles, ("t", "hp")).values() if rows]
        spent = sum(1 for hp in last if hp <= TENTACLE_SPENT_PCT)
        print(f"  Influence Tentacles seen: {len(tentacles)}, {spent} last seen under "
              f"{TENTACLE_SPENT_PCT:.0f}% health and gone")

    gaze = [rec for rec in trace.of("dmg") if rec.get("sp") == SPELL_LUNATIC_GAZE_SKULL]
    if gaze:
        total = sum(rec.get("a", 0) for rec in gaze)
        print(f"  Lunatic Gaze     : {len(gaze)} hits for {total:,} damage")
    skulls = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.skull"))
    if skulls:
        near = []
        skull_guids = guids_of_entry(trace, NPC_LAUGHING_SKULL)
        for rec in notes(trace, "yogg.skull"):
            here = position_at(trace, rec.get("g", 0), rec["t"])
            seen = [position_at(trace, guid, rec["t"]) for guid in skull_guids]
            far = [math.dist(here, spot) for spot in seen if here and spot]
            if far:
                near.append(min(far))
        tail = ""
        if near:
            out_of_range = sum(1 for gap in near if gap > LAUGHING_SKULL_RADIUS)
            tail = (f", nearest skull median {statistics.median(near):.1f} yd,"
                    f" {out_of_range} of {len(near)} flips with none inside {LAUGHING_SKULL_RADIUS:.0f}")
        print(f"  skulls in arc    : {dict(skulls)}{tail}")

    # A walk faces its path, so only a still bot can turn off a skull.
    ticks = [(rec["t"], rec.get("d", 0)) for rec in trace.of("dmg")
             if rec.get("sp") == SPELL_LUNATIC_GAZE_SKULL and rec.get("d") in roster_guids(trace)]
    if ticks:
        states = skull_tick_states(ticks, snapshot_rows(trace, {victim for _, victim in ticks}))
        total = sum(states.values()) or 1
        print(f"  skull gaze ticks : {len(ticks)}, "
              + ", ".join(f"{name} {states[name] * 100 // total}%"
                          for name in ("walking", "still with a target", "still without")))
    turns = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.skullturn"))
    if turns:
        print(f"  yogg.skullturn   : {dict(turns)}")

    reach = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.tentacle"))
    if reach:
        print(f"  tentacle reach   : {dict(reach)}")

    reprisal = [rec for rec in trace.of("dmg") if rec.get("sp") == SPELL_GRIM_REPRISAL]
    if reprisal:
        total = sum(rec.get("a", 0) for rec in reprisal)
        print(f"  Grim Reprisal    : {len(reprisal)} hits for {total:,} self-inflicted")
    show_reprisal(trace)

    flees: dict[int, list[int]] = collections.defaultdict(list)
    facings: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok") and rec.get("z", BRAIN_LEVEL_Z) < BRAIN_LEVEL_Z and rec.get("by") in (
                "flee", "yogg-saron illusion facing action"):
            (flees if rec["by"] == "flee" else facings)[rec.get("g", 0)].append(rec["t"])
    if flees:
        trades = {guid: flee_trades(own, facings[guid]) for guid, own in flees.items()}
        worst = max(trades, key=lambda guid: trades[guid])
        print(f"  flee below       : {sum(map(len, flees.values()))} moves by {len(flees)} bots, {sum(trades.values())}"
              f" traded with the facing walk (worst {trace.name(worst)} {trades[worst]})")

    madness = [rec for rec in trace.of("dmg") + trace.of("aura") if rec.get("sp") == SPELL_INDUCE_MADNESS]
    exits = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.exit"))
    if exits:
        # A safe after a leaving inside the same cast is the bot talking itself back to the Brain.
        brain_rows = snapshot_rows(trace, guids_of_entry(trace, NPC_BRAIN))
        casts = cast_windows([row for rows in brain_rows.values() for row in rows], SPELL_INDUCE_MADNESS)
        flips, left_in, decided = 0, {}, {}
        for rec in notes(trace, "yogg.exit"):
            guid = rec.get("g", 0)
            window = next((i for i, (start, stop) in enumerate(casts) if start <= rec["t"] <= stop), None)
            if window is None:
                continue
            if rec.get("txt") in ("leaving", "late"):
                decided.setdefault((guid, window), rec["t"])
            if rec.get("txt") != "safe":
                left_in[guid] = window
            elif left_in.get(guid) == window:
                flips += 1
        print(f"  exit decisions   : {dict(exits)}, {flips} back to safe after leaving")
        # The portal does nothing under Bladestorm, so the exit has to cancel it first.
        locks = defensive_spans(trace, max((stop for _, stop in casts), default=0), ABILITY_LOCKS)
        under = exits_under_lock([(guid, when, casts[window][1]) for (guid, window), when in decided.items()], locks)
        cancels = {key: collections.Counter(ABILITY_LOCKS.get(int(text), text) if text.isdigit() else text
                                            for text in (str(rec.get("txt", "")) for rec in notes(trace, key)))
                   for key in ("yogg.exitcancel", "yogg.portalcancel")}
        if under or any(cancels.values()):
            under.sort(key=lambda hit: hit[1])
            names = ", ".join(f"{trace.name(guid)} {name} {clock(when)}" for guid, when, name in under)
            print(f"  exit under a lock: {len(under)}{' - ' + names if names else ''}; cancelled at the exit"
                  f" {dict(cancels['yogg.exitcancel'])}, at the way down {dict(cancels['yogg.portalcancel'])}")

    nitro = [rec for rec in trace.of("cast") if rec.get("sp") == SPELL_NITRO_BOOSTS_USE]
    nitro_notes = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.nitro"))
    if nitro or nitro_notes:
        users = collections.Counter(trace.name(rec.get("s", 0)) for rec in nitro)
        print(f"  Nitro Boosts     : {len(nitro)} used {dict(users)}, probe {dict(nitro_notes)}")
    show_brain_walks(trace)
    if madness:
        print(f"  Induce Madness   : {len(madness)} rows")

    show_madness_caught(trace)
    show_melee_exits(trace)

    spread = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.spread"))
    if spread:
        print(f"  tentacle picks   : {dict(spread)}")

    # Icecrown groups and Stormwind roles, then the wait at the door. Emit on change, so a count is how
    # often bots entered that share, not how long they held it.
    shares = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.share"))
    if shares:
        print(f"  room shares      : {dict(shares)}")
    for key, label in (("yogg.dash", "Dash"), ("yogg.charge", "Brain charges")):
        found = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, key))
        if found:
            print(f"  {label:16} : {dict(found)}")

    show_phase2_burst(trace)
    show_brain_melee(trace)
    show_brain_waves(trace)
    show_stalled_walks(trace)


def melee_reach_share(points: list[tuple[float, float, float]]) -> tuple[int, int]:
    """How many of these positions stand within a swing of the Brain, out of how many."""
    inside = sum(1 for point in points if math.dist(point, BRAIN_POSITION) <= BRAIN_MELEE_RANGE)
    return inside, len(points)


def spot_reach_trades(moves: list[tuple[int, str]]) -> int:
    """One bot's (t, node) moves in time order: reach melee moves that follow a brain spot move within
    BRAIN_MELEE_TRADE_MS, the two handing the bot back and forth."""
    trades, spot_at = 0, None
    for when, node in moves:
        if node == "yogg-saron brain spot action":
            spot_at = when
        elif node == "reach melee" and spot_at is not None and when - spot_at <= BRAIN_MELEE_TRADE_MS:
            trades += 1
            spot_at = None
    return trades


def show_brain_melee(trace: Trace) -> None:
    """Brain team melee standing at the Brain: how much of it they spent within a swing, and how often the brain spot
    walk and reach melee traded them, which happens when the spot is out of reach."""
    team = {rec.get("g", 0) for rec in notes(trace, "yogg.brainteam") if rec.get("txt") == "1"}
    melee = {guid for guid in team if trace.role(guid) == "melee"}
    brain = next(iter(guids_of_entry(trace, NPC_BRAIN)), None)
    if not melee or brain is None:
        return
    points = [tuple(row[2:5]) for rows in snapshot_rows(trace, melee).values() for row in rows
              if row[4] < BRAIN_LEVEL_Z and len(row) > 8 and row[8] == brain
              and math.dist(row[2:4], BRAIN_POSITION[:2]) <= BRAIN_MELEE_STAND_RADIUS]
    if not points:
        return
    inside, total = melee_reach_share(points)
    walks: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok") and rec.get("g") in melee and rec.get("z", BRAIN_LEVEL_Z) < BRAIN_LEVEL_Z:
            walks[rec["g"]].append((rec["t"], str(rec.get("by", ""))))
    trades = sum(spot_reach_trades(moves) for moves in walks.values())
    print(f"  melee at the Brain: within a swing ({BRAIN_MELEE_RANGE:.2f} yd 3D) in {inside * 100 // total}% of"
          f" {total} samples, brain spot <-> reach melee trades {trades}")


def show_brain_walks(trace: Trace) -> None:
    """How fast the walk from a cleared room to the Brain went per role, how often bots below turned on
    the spot, and which brain spot each non-melee was sent to."""
    states: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in notes(trace, "yogg.roomstate"):
        states[rec.get("g", 0)].append((rec["t"], str(rec.get("txt", ""))))
    rows = snapshot_rows(trace, roster_guids(trace))

    walks: dict[str, list[tuple[float, float, float]]] = collections.defaultdict(list)
    for guid, own in states.items():
        walks[trace.role(guid)] += walk_speeds(own, rows.get(guid, []))
    for role, done in sorted(walks.items()):
        if done:
            speed = statistics.median(yards / seconds for seconds, yards, _ in done)
            standing = statistics.median(still for _, _, still in done)
            print(f"  walk to the Brain: {role:6} {len(done):2} walks, median {speed:4.1f} yd/s,"
                  f" standing {standing:4.1f} s")

    turns = collections.Counter()
    for guid, own in rows.items():
        turns[trace.role(guid)] += facing_flips(own, BRAIN_LEVEL_Z)
    if sum(turns.values()):
        print(f"  turns on the spot below (over {FLIP_TURN} rad between samples): {dict(turns)}")

    spots = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.brainspot"))
    if spots:
        print(f"  brain spots      : {dict(spots)}")


def reprisal_deaths(deaths: list[dict], hits: list[dict], window_ms: int = REPRISAL_DEATH_WINDOW_MS) -> list[dict]:
    """Deaths below the platform that Grim Reprisal and the skulls' Lunatic Gaze did most of, over the last seconds of
    damage. Both are the room's own cost; this is the count the reprisal hold exists to bring down."""
    killed = []
    for death in deaths:
        if death.get("z", BRAIN_LEVEL_Z) >= BRAIN_LEVEL_Z:
            continue
        window = [hit for hit in hits
                  if hit.get("d") == death.get("g") and death["t"] - window_ms <= hit["t"] <= death["t"]]
        total = sum(hit.get("a", 0) for hit in window)
        room = sum(hit.get("a", 0) for hit in window
                   if hit.get("sp") in (SPELL_GRIM_REPRISAL, SPELL_LUNATIC_GAZE_SKULL))
        if total and room * 2 > total:
            killed.append(death)
    return killed


def hold_summary(spans: dict[int, list[tuple[str, int, int]]], deaths: list[dict]) -> dict:
    """Reprisal holds from `yogg.reprisal` spans: how many, by how many bots, the median length in
    seconds, and how many ended with the bot dead anyway."""
    holds = [(guid, start, stop) for guid, rows in spans.items() for held, start, stop in rows if held == "1"]
    died = sum(1 for guid, start, stop in holds
               if any(death.get("g") == guid and start <= death["t"] <= stop for death in deaths))
    lengths = [(stop - start) / 1000.0 for _, start, stop in holds]
    return {"holds": len(holds), "bots": len({guid for guid, _, _ in holds}),
            "median": statistics.median(lengths) if lengths else None, "died": died}


def heals_during_holds(holds: dict[int, list[tuple[int, int]]], rooms: dict[int, list[tuple[str, int, int]]],
                       heals: list[dict], healers: set) -> tuple[int, int]:
    def room_at(guid: int, when: int) -> str | None:
        return next((room for room, start, stop in rooms.get(guid, []) if start <= when < stop), None)

    on_held, on_others = 0, 0
    for heal in heals:
        source, when = heal.get("s"), heal["t"]
        room = room_at(source, when) if source in healers else None
        if room not in ("stormwind", "icecrown", "chamber"):
            continue
        held = {guid for guid, spans in holds.items()
                if any(start <= when < stop for start, stop in spans) and room_at(guid, when) == room}
        if not held:
            continue
        if heal.get("d") in held:
            on_held += 1
        elif room_at(heal.get("d"), when) == room:
            on_others += 1
    return on_held, on_others


def held_passed_over(healer: tuple[float, float, float], target_hp: float,
                     mates: list[tuple[float, float, float, float]]) -> bool:
    """Whether a heal on a target at target_hp went past a held room mate (x, y, z, hp) lower than it and under the
    resume line, within heal distance of the healer: the one the reprisal heal should have taken first. Out of
    the healer's sight is the usual reason, which the trace cannot show."""
    return any(hp < min(target_hp, REPRISAL_RESUME_PCT) and math.dist(healer, (x, y, z)) <= HEAL_DISTANCE
               for x, y, z, hp in mates)


def heals_passing_over_held(trace: Trace, holds: dict[int, list[tuple[int, int]]],
                            rooms: dict[int, list[tuple[str, int, int]]]) -> tuple[int, int]:
    """Heal casts by a healer in an illusion room while a room mate was held, and how many of them went past a
    lower held mate in heal distance (`held_passed_over`)."""
    healers = {guid for guid, role in trace.roles.items() if role == "heal"}
    roster = set(trace.roles)
    heal_names = {trace.spells.get(rec.get("sp")) for rec in trace.of("heal") if rec.get("s") in healers}
    heal_names.discard(None)
    rows = snapshot_rows(trace, roster)
    stamps = {guid: [row[0] for row in own] for guid, own in rows.items()}

    def room_at(guid: int, when: int) -> str | None:
        return next((room for room, start, stop in rooms.get(guid, []) if start <= when < stop), None)

    def row_at(guid: int, when: int) -> list | None:
        index = bisect.bisect_right(stamps.get(guid, []), when)
        return rows[guid][index - 1] if index else None

    casts, passed = 0, 0
    for rec in trace.of("cast"):
        healer, target, when = rec.get("s"), rec.get("tgt"), rec["t"]
        if (healer not in healers or rec.get("tr") or target not in roster
                or trace.spells.get(rec.get("sp")) not in heal_names):
            continue
        room = room_at(healer, when)
        if room not in ("stormwind", "icecrown", "chamber"):
            continue
        held = [guid for guid, spans in holds.items() if guid != target and room_at(guid, when) == room
                and any(start <= when < stop for start, stop in spans)]
        own, aim = row_at(healer, when), row_at(target, when)
        if not held or own is None or aim is None:
            continue
        mates = [(row[2], row[3], row[4], row[6]) for row in (row_at(guid, when) for guid in held)
                 if row is not None and row[6] > 0]
        casts += 1
        passed += held_passed_over((own[2], own[3], own[4]), aim[6], mates)
    return casts, passed


def walked_with_held(healer: list[list], held: list[tuple[list[tuple[int, int]], list[list]]],
                     reach: float = HEAL_DISTANCE) -> tuple[int, int]:
    near_ms = walked_ms = 0
    for a, b in zip(healer, healer[1:]):
        step = b[0] - a[0]
        if step > CYCLE_STEP_MS:
            continue
        for spans, rows in held:
            if not any(start <= a[0] < stop for start, stop in spans):
                continue
            row = row_before(rows, a[0])
            if row and math.dist(row[2:5], a[2:5]) <= reach:
                near_ms += step
                walked_ms += step * (math.dist(a[2:4], b[2:4]) > 0.3)
                break
    return near_ms, walked_ms


def flee_trades(flees: list[int], facings: list[int], window_ms: int = FLEE_TRADE_MS) -> int:
    return sum(1 for flee in flees if any(abs(flee - facing) <= window_ms for facing in facings))


def left_up(bots: list[tuple[bool, int, bool]]) -> collections.Counter:
    out: collections.Counter = collections.Counter()
    for alive, sanity, went in bots:
        if went:
            continue
        if not alive:
            out["dead"] += 1
        elif sanity < 40:
            out["Sanity under 40"] += 1
        elif sanity < 60:
            out[f"Sanity {sanity // 10 * 10}-{sanity // 10 * 10 + 9}"] += 1
        else:
            out["Sanity 60+"] += 1
    return out


def before_the_healer(rooms: dict[int, list[tuple[str, int, int]]], hp: dict[int, list[tuple[int, float]]],
                      roles: dict[int, str], deaths: list[dict], late_ms: int = HEALER_LATE_MS,
                      visit_ms: int = ILLUSION_VISIT_MS) -> tuple[int, int, int, int]:
    entries = sorted((start, guid, room) for guid, spans in rooms.items() for room, start, _ in spans
                     if room in ILLUSION_ROOMS)
    visits: list[dict] = []
    for start, guid, room in entries:
        visit = next((v for v in visits if v["room"] == room and start - v["first"] <= visit_ms), None)
        if visit is None:
            visit = {"room": room, "first": start, "in": []}
            visits.append(visit)
        visit["in"].append((start, guid))

    late, under, died = 0, 0, 0
    for visit in visits:
        healer = min((start for start, guid in visit["in"] if roles.get(guid) == "heal"), default=None)
        late += healer is None or healer - visit["first"] > late_ms
        for start, guid in visit["in"]:
            if roles.get(guid) in ("heal", "tank"):
                continue
            stop = start + visit_ms if healer is None else healer
            if any(start <= when < stop and 0 < pct < REPRISAL_STOP_PCT for when, pct in hp.get(guid, [])):
                under += 1
                died += any(death.get("g") == guid and start <= death["t"] <= start + visit_ms for death in deaths)
    return len(visits), late, under, died


def show_reprisal(trace: Trace) -> None:
    deaths = combat_deaths(trace)
    dead = {death.get("g") for death in deaths}
    killed = reprisal_deaths(deaths, [rec for rec in trace.of("dmg") if rec.get("d") in dead])
    if killed:
        waves = [(rec["t"], int(rec.get("txt", 0))) for rec in notes(trace, "yogg.wave")]
        named = []
        for death in killed:
            wave = max((ordinal for when, ordinal in waves if when <= death["t"]), default=0)
            named.append(f"{trace.name(death['g'])}({trace.role(death['g'])}) w{wave}")
        print(f"  reprisal deaths  : {len(killed)} below the platform, mostly reflect and gaze - {', '.join(named)}")

    end = trace.records[-1].get("t", 0) if trace.records else 0
    spans = holder_spans(trace, "yogg.reprisal", end)
    if spans:
        summary = hold_summary(spans, deaths)
        median = f"{summary['median']:.1f} s" if summary["median"] is not None else "-"
        print(f"  reprisal holds   : {summary['holds']} by {summary['bots']} bots, median {median},"
              f" {summary['died']} ended in a death")
        holds = {guid: [(start, stop) for held, start, stop in rows if held == "1"] for guid, rows in spans.items()}
        healers = {guid for guid, role in trace.roles.items() if role == "heal"}
        on_held, on_others = heals_during_holds(holds, holder_spans(trace, "yogg.room", end), trace.of("heal"),
                                                healers)
        by_spell = collections.Counter(rec.get("txt") for rec in notes(trace, "yogg.reprisalheal"))
        print(f"  heals in a hold  : {on_held} on a held bot, {on_others} on others in its room;"
              f" reprisal heal {dict(by_spell) or '-'}")
        casts, passed = heals_passing_over_held(trace, holds, holder_spans(trace, "yogg.room", end))
        print(f"  passed over      : {passed} of {casts} heal casts in a hold went past a lower held mate in heal"
              f" distance (out of the healer's sight, mostly)")
        below = {guid: [row for row in own if row[4] < BRAIN_LEVEL_Z]
                 for guid, own in snapshot_rows(trace, healers | set(holds)).items()}
        near_ms = walked_ms = 0
        for guid in healers:
            near, walked = walked_with_held(below.get(guid, []), [(spans, below.get(mate, []))
                                                                  for mate, spans in holds.items()])
            near_ms, walked_ms = near_ms + near, walked_ms + walked
        if near_ms:
            print(f"  healer on foot   : {walked_ms / 1000:.1f} of the {near_ms / 1000:.1f} s a held mate stood in its"
                  f" reach ({walked_ms * 100 / near_ms:.0f}%)")
        regroup: dict[str, set] = collections.defaultdict(set)
        for rec in notes(trace, "yogg.regroup"):
            regroup[str(rec.get("txt", ""))].add(rec.get("g"))
        if regroup:
            print(f"  regroup walks    : bots per reason {({reason: len(bots) for reason, bots in regroup.items()})}"
                  f"  (sight = out of the healer's sight, walked to 4 yd of it)")

    rooms = holder_spans(trace, "yogg.room", end)
    if any(room in ILLUSION_ROOMS for spans in rooms.values() for room, _, _ in spans):
        roster = roster_guids(trace)
        hp = {guid: [(row[0], row[6]) for row in own] for guid, own in snapshot_rows(trace, roster).items()}
        visits, late, under, died = before_the_healer(rooms, hp, trace.roles, deaths)
        waiting = {guid for guid, rows in holder_spans(trace, "yogg.reprisalwait", end).items()
                   if any(value == "coming" for value, _, _ in rows)}
        print(f"  before the healer: {late} of {visits} room visits had no healer in by"
              f" +{HEALER_LATE_MS / 1000:.0f} s; damage dealers under {REPRISAL_STOP_PCT:.0f}% before one came {under},"
              f" {died} died; held for a healer on its way (yogg.reprisalwait coming) {len(waiting)} bots")


def drag_wave(claims: list[tuple[int, int]], releases: list[tuple[int, int]], deaths: list[tuple[int, int]],
              tanks: set, first: int, last: int, cap_ms: int) -> tuple[list[int], int, list[int]]:
    wave = [(when, guid) for when, guid in claims if first <= when <= last]
    ends = [next((done for done, guid in sorted(releases) if guid == dragger and done >= when), first + cap_ms)
            for when, dragger in wave]
    end = min(max(ends, default=first), first + cap_ms)
    dead = [guid for when, guid in deaths if first <= when <= end and guid not in tanks]
    return [guid for _, guid in wave], end, dead


def pet_piles(victims: dict[int, int], owners: dict[int, int], draggers: set) -> collections.Counter:
    return collections.Counter(owners[victim] for victim in victims.values() if owners.get(victim) in draggers)


def group_runs(stamps: list[int], gap_ms: int, min_ms: int) -> list[tuple[int, int]]:
    """Timestamps folded into (first, last) runs wherever neighbours sit within gap_ms, keeping only
    runs at least min_ms long."""
    runs: list[list[int]] = []
    for when in sorted(stamps):
        if runs and when - runs[-1][1] <= gap_ms:
            runs[-1][1] = when
        else:
            runs.append([when, when])
    return [(first, last) for first, last in runs if last - first >= min_ms]


def target_split(targets: list[int]) -> tuple[int, float]:
    """How many different units a group held in one snapshot, and the share of the group on the
    most-held one. The group must not be empty."""
    counts = collections.Counter(targets)
    return len(counts), max(counts.values()) / len(targets)


def show_madness_caught(trace: Trace) -> None:
    """Who Induce Madness charmed and where each was when it landed. It leaves no damage row, so the Insane aura and the
    teleport's start spot are the record; distance is against this pull's clean exits (Flee portals are not traced)."""
    charmed, clean, caught, rows = madness_split(trace)
    if not charmed:
        return
    ways_out = [(row[2], row[3]) for row in clean]

    verdicts = collections.defaultdict(list)
    for rec in notes(trace, "yogg.exit"):
        verdicts[rec.get("g", 0)].append((rec["t"], str(rec.get("txt", ""))))
    walks = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("by") == "yogg-saron move to exit portal action":
            walks[rec.get("g", 0)].append((rec["t"], str(rec.get("r", ""))))

    names = ", ".join(f"{trace.name(guid)}({trace.role(guid)})"
                      for guid in sorted(charmed, key=lambda guid: trace.name(guid)))
    print(f"  caught by it     : {len(caught)} of {len(charmed)} Insane - {names}")
    locks = defensive_spans(trace, max((when for when, *_ in caught), default=0), ABILITY_LOCKS)
    for when, guid, x, y, z in caught:
        gap = min((math.dist((x, y), spot) for spot in ways_out), default=0.0)
        height = f"{z - BRAIN_FLOOR_Z:.1f} yd in the air" if z > BRAIN_FLOOR_Z else "on the floor"
        print(f"    {clock(when):>10} {trace.name(guid):14} {trace.role(guid):6}"
              f" at ({x:7.1f},{y:6.1f},{z:6.1f}) {height:18}"
              f" {gap:5.1f} yd from the nearest way out, held still"
              f" {held_still(rows[guid], when, 1.0):5.1f} s")
        casting = [(row[0], row[11] if len(row) > 11 else 0) for row in rows[guid] if row[4] < BRAIN_LEVEL_Z]
        left, flips, refused, cast = exit_losses(verdicts[guid], walks[guid], casting, when)
        if left is None:
            through = cast_at_end(casting, when)
            through_note = (f", casting {trace.spell(through[0])} from {through[1]:.1f} s left" if through else "")
            print(f"{'':16}never decided to leave{through_note}")
        else:
            locked, lock_names = lock_overlap(locks.get(guid, []), when - int(left * 1000), when)
            lock = f", under {'/'.join(lock_names)} {locked:4.1f} s" if lock_names else ""
            start = row_before(rows[guid], when - int(left * 1000))
            off = min((math.dist((start[2], start[3]), spot) for spot in ways_out), default=None) if start else None
            from_out = f", {off:4.1f} yd from the nearest way out" if off is not None else ""
            print(f"{'':16}decided with {left:4.1f} s left{from_out}, back to safe {flips}x,"
                  f" exit walk refused {refused:4.1f} s, casting {cast:4.1f} s{lock}")

    teleported = {guid for _, guid, *_ in caught}
    for guid in sorted(set(charmed) - teleported, key=lambda guid: charmed[guid]):
        spot = at(trace, guid, charmed[guid])
        where = "below" if spot and spot[2] < BRAIN_LEVEL_Z else "on the platform"
        print(f"    {clock(charmed[guid]):>10} {trace.name(guid):14} {trace.role(guid):6} drained to 0, {where}")


def exit_timing(rows: list[list], decided: int, end: int,
                charm: int | None) -> tuple[float, float | None, float | None, bool]:
    start = row_before(rows, decided)
    below, up = start, None
    for row in rows:
        if row[0] <= decided:
            continue
        if row[4] >= BRAIN_LEVEL_Z:
            up = row[0]
            break
        below = row
    walked = math.dist(start[2:4], below[2:4]) if start and below and up is not None else None
    charmed = up is not None and charm is not None and 0 <= charm - up <= MADNESS_CHARM_MS
    spare = (end - up) / 1000 if up is not None and not charmed else None
    return (end - decided) / 1000, spare, walked, charmed


def spread_line(values: list[float]) -> str:
    ordered = sorted(values)

    def pick(share: float) -> float:
        return ordered[int(share * (len(ordered) - 1))]

    return (f"median {statistics.median(ordered):.1f} (p10 {pick(0.1):.1f}, p90 {pick(0.9):.1f},"
            f" {ordered[0]:.1f}-{ordered[-1]:.1f})")


def show_melee_exits(trace: Trace) -> None:
    waves = [(rec["t"], int(rec.get("txt", 0))) for rec in notes(trace, "yogg.wave")]
    melee = {rec.get("g", 0) for rec in notes(trace, "yogg.brainteam")
             if rec.get("txt") == "1" and trace.role(rec.get("g", 0)) == "melee"}
    if not waves or not melee:
        return
    decisions = [(rec["t"], rec.get("g", 0), str(rec.get("txt", ""))) for rec in notes(trace, "yogg.exit")
                 if rec.get("txt") in ("leaving", "late") and rec.get("g") in melee]
    charmed, _, _, rows = madness_split(trace)
    phase3 = next((first for phase, first, _ in phase_spans(trace) if phase == 3), None)

    print("  melee exits from the Brain, s left at the decision / on surfacing, tightest first:")
    lefts, spares, walks, walked, late, caught, cut = [], [], [], [], 0, [], 0
    for start, ordinal in waves:
        end = start + INDUCE_MADNESS_CAST_MS
        if phase3 is not None and start <= phase3 <= end:
            cut += 1
            continue
        first: dict[int, tuple[int, str]] = {}
        for when, guid, verdict in decisions:
            if start <= when <= end:
                first.setdefault(guid, (when, verdict))
        pairs = []
        for guid, (when, verdict) in first.items():
            spot = row_before(rows.get(guid, []), when)
            if not spot or spot[4] >= BRAIN_LEVEL_Z or math.dist(spot[2:4], BRAIN_ROOM_MIDDLE) > BRAIN_ROOM_RADIUS:
                continue
            left, spare, yards, was_charmed = exit_timing(rows[guid], when, end, charmed.get(guid))
            lefts.append(left)
            late += verdict == "late"
            if spare is not None:
                spares.append(spare)
                walks.append(left - spare)
            if yards is not None and not was_charmed:
                walked.append(yards)
            if was_charmed:
                caught.append((when, guid, left, yards))
            pairs.append((spare if spare is not None else -1.0, left,
                          "charmed" if was_charmed else f"{spare:.1f}" if spare is not None else "-"))
        if pairs:
            print(f"    wave {ordinal}: " + " ".join(f"{left:.1f}/{up}" for _, left, up in sorted(pairs)))
    if not lefts:
        print("    none")
        return
    print(f"  melee exits      : {len(lefts)}, left at the decision {spread_line(lefts)}, {late} late")
    if spares:
        print(f"    on surfacing   : {spread_line(spares)}, {sum(1 for spare in spares if spare < 1.0)} under 1 s")
        print(f"    decision to up : {spread_line(walks)} s over {statistics.median(walked):.0f} yd median"
              if walked else f"    decision to up : {spread_line(walks)} s")
    print(f"    charmed after deciding: {len(caught)}"
          + "".join(f"; {trace.name(guid)} {clock(when)} with {left:.1f} s left"
                    + (f", {yards:.0f} yd" if yards is not None else "") for when, guid, left, yards in caught))
    if cut:
        print(f"    {cut} wave(s) cut short by phase 3 left out")


def show_brain_waves(trace: Trace) -> None:
    """One row per wave for the brain team: room time, split or one pack, healer spot, the walk onto the Brain, window
    used. "left" is Induce Madness time remaining at the decision to go, "spare" at surfacing."""
    waves = [(rec["t"], int(rec.get("txt", 0))) for rec in notes(trace, "yogg.wave")]
    team = {rec.get("g", 0) for rec in notes(trace, "yogg.brainteam") if rec.get("txt") == "1"}
    if not waves or not team:
        return

    tentacles = set()
    for entry in (NPC_INFLUENCE_TENTACLE,) + NPC_TENTACLE_DISGUISES:
        tentacles |= guids_of_entry(trace, entry)
    brain = next(iter(guids_of_entry(trace, NPC_BRAIN)), None)
    healers = {guid for guid in team if trace.role(guid) == "heal"}

    rows = snapshot_rows(trace, team | ({brain} if brain else set()))
    stamps = {guid: [row[0] for row in guid_rows] for guid, guid_rows in rows.items()}
    snaps = trace.of("snap")
    snap_stamps = [snap["t"] for snap in snaps]
    room_notes = notes(trace, "yogg.room")
    state_notes = notes(trace, "yogg.roomstate")
    share_notes = notes(trace, "yogg.share")
    exit_notes = [rec for rec in notes(trace, "yogg.exit") if rec.get("txt") in ("leaving", "late")]
    behind = [rec for rec in trace.of("move")
              if rec.get("by") == "set behind" and rec.get("ok") and rec.get("g") in team
              and rec.get("z", BRAIN_LEVEL_Z) < BRAIN_LEVEL_Z]

    def near(guid: int, when: int) -> list | None:
        index = bisect.bisect_right(stamps.get(guid, []), when)
        return rows[guid][index - 1] if index else None

    def median_or_dash(values: list[float], fmt: str) -> str:
        return format(statistics.median(values), fmt) if values else "-"

    # The brain hold: the team stops short of 30% while the platform has a tentacle on it, so the stun
    # runs on, and finishes the Brain late in the window.
    hold_notes = [(rec["t"], str(rec.get("txt", ""))) for rec in notes(trace, "yogg.brainhold")]
    phase3 = next((first for phase, first, _ in phase_spans(trace) if phase == 3), None)
    platform_rows = (snapshot_rows(trace, {guid for entry in TENTACLE_NAMES for guid in guids_of_entry(trace, entry)})
                     if hold_notes else {})

    def tentacles_up(when: int) -> int:
        count = 0
        for own in platform_rows.values():
            row = row_before(own, when)
            count += bool(row and when - row[0] <= 1500 and row[6] > 0)
        return count

    ends = [start for start, _ in waves[1:]] + [trace.records[-1].get("t", 0)]
    diminish = source_windows(trace.of("aura"), SPELL_DIMINISH_POWER, ends[-1])
    print("\n  per wave: room clear time, one-target snapshots and the top target's median share, melee walking,"
          f"\n  healer from the room middle and mates past {HEAL_RANGE:.0f} yd, its closest approach and"
          "\n  heals landed, set behind moves, door to the first Brain hit, healer to the Brain, exit"
          "\n  seconds left and spare, Brain lost")
    for (start, ordinal), stop in zip(waves, ends):
        im_end = start + INDUCE_MADNESS_CAST_MS
        down = [row[0] for guid in team for row in rows.get(guid, [])
                if start <= row[0] <= stop and row[4] < BRAIN_LEVEL_Z]
        if not down:
            print(f"    wave {ordinal}: nobody went down")
            continue
        arrived = min(down)

        rooms = collections.Counter(str(rec.get("txt", "")) for rec in room_notes
                                    if start <= rec["t"] <= stop and str(rec.get("txt", "")) in ROOM_MIDDLES)
        room = rooms.most_common(1)[0][0] if rooms else "?"
        middle = ROOM_MIDDLES.get(room)
        door = next((rec["t"] for rec in state_notes
                     if start <= rec["t"] <= stop and rec.get("txt") == "tobrain"), None)
        fight_end = door if door else min(im_end, stop)

        one, shares, held_snaps = 0, [], 0
        for snap in snaps[bisect.bisect_left(snap_stamps, arrived):bisect.bisect_right(snap_stamps, fight_end)]:
            held = [row[7] for row in snap.get("u", [])
                    if row[0] in team and len(row) > 7 and row[3] < BRAIN_LEVEL_Z and row[7] in tentacles]
            if len(held) < 2:
                continue
            distinct, share = target_split(held)
            held_snaps += 1
            one += distinct == 1
            shares.append(share)

        walked = total = 0
        for guid in team - healers:
            pts = [row for row in rows.get(guid, []) if arrived <= row[0] <= fight_end and row[4] < BRAIN_LEVEL_Z]
            for a, b in zip(pts, pts[1:]):
                span = b[0] - a[0]
                if span > 1000:
                    continue
                total += span
                if math.dist((a[2], a[3]), (b[2], b[3])) > 0.3:
                    walked += span

        from_middle, pairs, far = [], 0, 0
        for guid in healers:
            for row in rows.get(guid, []):
                if not (arrived <= row[0] <= fight_end and row[4] < BRAIN_LEVEL_Z and middle):
                    continue
                from_middle.append(math.dist((row[2], row[3]), middle))
                for mate in team - {guid}:
                    other = near(mate, row[0])
                    if other and row[0] - other[0] < 500 and other[4] < BRAIN_LEVEL_Z:
                        pairs += 1
                        far += math.dist(row[2:5], other[2:5]) > HEAL_RANGE

        swings = sum(1 for rec in behind if (door or stop) <= rec["t"] <= min(im_end, stop))

        # What the healer actually did with the room, which the distance alone does not say.
        landed = sum(1 for rec in trace.of("heal")
                     if rec.get("s") in healers and arrived <= rec["t"] <= min(im_end, stop))
        closest = min(from_middle) if from_middle else None

        first_hit = None
        brain_rows = [row for row in rows.get(brain, []) if start <= row[0] <= stop] if brain else []
        for a, b in zip(brain_rows, brain_rows[1:]):
            if b[6] < a[6] and door and b[0] >= door:
                first_hit = b[0]
                break
        lost = brain_rows[0][6] - brain_rows[-1][6] if brain_rows else 0.0

        decided = {}
        for rec in exit_notes:
            if start <= rec["t"] <= stop and rec.get("g") in team:
                decided.setdefault(rec["g"], rec["t"])
        left = [(im_end - when) / 1000 for when in decided.values()]
        spare = []
        for guid, when in decided.items():
            up = next((row[0] for row in rows.get(guid, []) if row[0] > when and row[4] >= BRAIN_LEVEL_Z), None)
            if up:
                spare.append((im_end - up) / 1000)

        at_brain = []
        if brain_rows and door:
            spot = (brain_rows[0][2], brain_rows[0][3])
            until = min(decided.values()) if decided else im_end
            for guid in healers:
                at_brain += [math.dist((row[2], row[3]), spot) for row in rows.get(guid, [])
                             if door + 10000 <= row[0] <= until and row[4] < BRAIN_LEVEL_Z]

        clear = f"{(door - arrived) / 1000:4.1f} s" if door else "  open"
        top = median_or_dash(shares, ".2f")
        walking = f"{walked * 100 / total:3.0f}%" if total else "  -"
        healer = (f"{median_or_dash(from_middle, '4.1f')} yd / {far * 100 / pairs:3.0f}%"
                  if pairs else f"{median_or_dash(from_middle, '4.1f')} yd /   -")
        healer += f" (closest {closest:4.1f}, {landed:3} heals)" if closest is not None else f" ({landed:3} heals)"
        hit = f"{(first_hit - door) / 1000:4.1f} s" if first_hit and door else "   -"
        outside = 0
        if brain_rows and brain_rows[-1][6] >= BRAIN_PHASE_3_PCT:
            outside = decided_outside(decided, rows, BRAIN_ROOM_MIDDLE, BRAIN_ROOM_RADIUS)
        outside_note = f", {outside} decided outside the brain room" if outside else ""
        print(f"    wave {ordinal} {room:9} {clear}  {one:3}/{held_snaps:<3} {top:>4}  {walking}  {healer}"
              f"  behind {swings:2}  hit {hit}  healer@Brain {median_or_dash(at_brain, '4.1f')} yd"
              f"  exit {median_or_dash(left, '4.1f')}/{median_or_dash(spare, '4.1f')} s  Brain -{lost:.1f}%"
              f"{outside_note}")

        carried, left, held, dealt = [], [], [], []
        for guid in team:
            below = [row[0] for row in rows.get(guid, [])
                     if start <= row[0] <= stop and row[4] < BRAIN_LEVEL_Z and row[6] > 0]
            if not below:
                continue
            windows = diminish.get(guid, [])
            carried.append(stacks_at(windows, below[0]))
            left.append(stacks_at(windows, below[-1]))
            if carried[-1]:
                held.append(carried_ms(windows, below[0], below[-1]) / 1000)
            share = diminished_damage(windows, below[0], fight_end) if guid not in healers else None
            if share is not None:
                dealt.append(share)
        if any(carried) or any(left):
            longest = format(max(held), ".1f") if held else "-"
            print(f"      Diminish Power carried below: {sum(1 for n in carried if n)} of {len(carried)},"
                  f" stacks entering {sorted(carried, reverse=True)} leaving {sorted(left, reverse=True)},"
                  f" carried a median {median_or_dash(held, '.1f')} s (max {longest}),"
                  f" damage dealers x{median_or_dash(dealt, '.2f')} until the door")

        if door and brain:
            staged, joined, out, on_brain = 0, 0, [], []
            for guid in team - healers:
                own = [row for row in rows.get(guid, []) if start <= row[0] <= stop]
                at_door = row_before(own, door)
                if not at_door or at_door[4] >= BRAIN_LEVEL_Z:
                    continue
                out.append(math.dist((at_door[2], at_door[3]), BRAIN_MELEE_SPOT))
                before = [rec["txt"] for rec in state_notes if rec.get("g") == guid and start <= rec["t"] < door]
                staged += bool(before) and before[-1] == "staged"
                joined += any(rec.get("g") == guid and start <= rec["t"] < door and rec.get("txt") == "joined"
                              for rec in share_notes)
                when = brain_arrival(own, door, brain)
                if when is not None and when <= im_end:
                    on_brain.append((when - door) / 1000)
            casts = [rec for rec in trace.of("cast") if start <= rec["t"] <= stop and rec.get("s") in team]
            boosts = {"nitro": sum(1 for rec in casts if rec.get("sp") == SPELL_NITRO_BOOSTS_USE),
                      "dash": sum(1 for rec in casts if rec.get("sp") == SPELL_DASH),
                      "charge": sum(1 for rec in casts if rec.get("sp") in SPELL_BRAIN_CHARGES and rec.get("tgt") == brain)}
            print(f"      door open: {staged}/{len(out)} staged, {joined} joined a tentacle,"
                  f" {median_or_dash(out, '.0f')} yd from the melee spot,"
                  f" on the Brain {median_or_dash(on_brain, '.1f')} s / last"
                  f" {format(max(on_brain), '.1f') if on_brain else '-'} s,"
                  f" {', '.join(f'{label} {n}' for label, n in boosts.items())}")

        window = brain_hold_window([note for note in hold_notes if start <= note[0] <= min(im_end, stop)])
        if window and brain_rows:
            held, let_go, why = window
            at_hold = row_before(brain_rows, held)
            at_go = row_before(brain_rows, let_go) if let_go else None
            leak = f", {at_hold[6] - at_go[6]:.1f}% lost while held" if at_hold and at_go else ""
            go = f" at {(im_end - let_go) / 1000:.1f} s left" if let_go else ""
            if phase3 and start <= phase3 <= im_end:
                end = (f"phase 3 {(im_end - phase3) / 1000:.1f} s before the end with {tentacles_up(phase3)}"
                       f" tentacles up")
            else:
                end = f"the Brain survived at {brain_rows[-1][6]:.1f}%"
            print(f"      brain hold: from {(im_end - held) / 1000:.1f} s left at"
                  f" {at_hold[6] if at_hold else 0:.1f}% with {tentacles_up(held)} tentacles up, {why}{go}{leak}; {end}")


def brain_cycles(waves: list[tuple[int, int]], phase3: int | None,
                 series: list[tuple[int, float]]) -> list[tuple[int, float | None, float | None]]:
    """(wave, Brain before, Brain after) for each wave opened before phase 3; the wave phase 3 starts in ends at 30%.
    A reading is None when the Brain's samples stop before the cast it follows ended."""
    def settled(until: int, since: int) -> float | None:
        sample = next(((when, hp) for when, hp in reversed(series) if when <= until), None)
        return sample[1] if sample and sample[0] >= since else None

    out = []
    for index, (start, ordinal) in enumerate(waves):
        if phase3 is not None and start >= phase3:
            break
        stop = waves[index + 1][0] if index + 1 < len(waves) else start + INDUCE_MADNESS_CAST_MS + CYCLE_TAIL_MS
        before = settled(start, waves[index - 1][0] + INDUCE_MADNESS_CAST_MS) if index else 100.0
        if phase3 is not None and phase3 <= stop:
            out.append((ordinal, before, BRAIN_PHASE_3_PCT))
            continue
        out.append((ordinal, before, settled(stop, start + INDUCE_MADNESS_CAST_MS)))
    return out


def on_brain_ms(rows: list[list], brain: int, door: int, until: int, melee: bool) -> int:
    """Time one bot had the Brain targeted from where it can hit it, over its
    [t, guid, x, y, z, o, hp, mana, target, ..] rows: a melee inside a swing, a ranged bot in the brain room."""
    total = 0
    for a, b in zip(rows, rows[1:]):
        if a[0] < door or a[0] >= until or b[0] - a[0] > CYCLE_STEP_MS or len(a) < 9 or a[8] != brain or a[6] <= 0:
            continue
        if melee:
            there = math.dist(a[2:5], BRAIN_POSITION) <= BRAIN_MELEE_RANGE + BRAIN_REACH_SLACK
        else:
            there = math.dist(a[2:4], BRAIN_ROOM_MIDDLE) <= BRAIN_ARRIVAL_RADIUS
        total += b[0] - a[0] if there else 0
    return total


def late_entry_cause(slots: list[tuple[int, int]], rays: list[tuple[int, str]], fears: list[int], start: int,
                     entry: int) -> str:
    """Why a bot entered its portal late, first match: its spot changed at the open, it was feared on the way, a Death
    Ray held its walk, else it was still walking. `slots` and `rays` are its (t, value) note rows, in order."""
    before = [slot for when, slot in slots if when < start - CYCLE_OPEN_MS]
    after = [slot for when, slot in slots if start - CYCLE_OPEN_MS <= when <= entry]
    if before and after and before[-1] != after[-1]:
        return "spot changed"
    if any(start - CYCLE_LOOK_MS <= when <= entry for when in fears):
        return "feared"
    held = [value for when, value in rays if when <= entry]
    if any(value == "held" and when >= start - CYCLE_LOOK_MS for when, value in rays if when <= entry) or (
            held and held[-1] == "held"):
        return "ray"
    return "walking"


def show_cycles(trace: Trace) -> None:
    print(f"CYCLES (phase 3 is the Brain at {BRAIN_PHASE_3_PCT:.0f}%: three waves need"
          f" {(100 - BRAIN_PHASE_3_PCT) / 3:.1f}% each)")
    waves = [(rec["t"], int(rec.get("txt", 0))) for rec in notes(trace, "yogg.wave")]
    phase3 = next((start for phase, start, _ in phase_spans(trace) if phase == 3), None)
    brain = next(iter(guids_of_entry(trace, NPC_BRAIN)), None)
    if not waves or brain is None:
        print("  no portal wave was ever seen")
        return

    roster = set(roster_guids(trace))
    tentacles = set()
    for entry in (NPC_INFLUENCE_TENTACLE,) + NPC_TENTACLE_DISGUISES:
        tentacles |= guids_of_entry(trace, entry)
    rows = snapshot_rows(trace, roster | tentacles | {brain})
    cycles = brain_cycles(waves, phase3, [(row[0], row[6]) for row in rows.get(brain, [])])
    after = ", ".join("?" if hp is None else f"{hp:.1f}" for _, _, hp in cycles)
    print(f"  {len(cycles)} waves, the Brain after each {after};"
          f" phase 3 {clock(phase3) if phase3 is not None else 'never'}")

    slots: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in notes(trace, "yogg.portalslot"):
        slots[rec.get("g", 0)].append((rec["t"], int(rec.get("txt", 0))))
    rays: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in notes(trace, "yogg.rayportal"):
        rays[rec.get("g", 0)].append((rec["t"], str(rec.get("txt", ""))))
    fears: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("aura"):
        if rec.get("sp") in SPELL_MALADY and not rec.get("r"):
            fears[rec.get("d", 0)].append(rec["t"])
    room_notes = notes(trace, "yogg.room")
    doors = [(rec["t"], rec.get("g", 0)) for rec in notes(trace, "yogg.roomstate") if rec.get("txt") == "tobrain"]
    exits = [rec for rec in notes(trace, "yogg.exit") if rec.get("txt") in ("leaving", "late")]

    sanity: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in trace.of("aura"):
        if rec.get("sp") == SPELL_SANITY:
            sanity[rec.get("d", 0)].append((rec["t"], 0 if rec.get("r") else rec.get("st", 1)))

    def sanity_at(guid: int, when: int) -> int:
        seen = [stacks for t, stacks in sanity[guid] if t <= when]
        return seen[-1] if seen else 100

    by_start = {ordinal: start for start, ordinal in waves}
    for ordinal, before, left in cycles:
        start = by_start[ordinal]
        end = min(start + INDUCE_MADNESS_CAST_MS, phase3 if phase3 is not None else start + INDUCE_MADNESS_CAST_MS)
        entered: dict[int, int] = {}
        for rec in trace.of("cast"):
            if rec.get("sp") == SPELL_ILLUSION_ROOM and rec.get("s") in roster and (
                    start <= rec["t"] <= start + PORTAL_DESPAWN_MS):
                entered.setdefault(rec["s"], rec["t"])
        dealers = {guid: when for guid, when in entered.items() if trace.role(guid) != "heal"}
        if not dealers:
            print(f"  wave {ordinal}: nobody went down")
            continue
        rooms = collections.Counter(str(rec.get("txt", "")) for rec in room_notes
                                    if start <= rec["t"] <= end and str(rec.get("txt", "")) in ROOM_MIDDLES)
        room = rooms.most_common(1)[0][0] if rooms else "?"
        delays = sorted((when - start) / 1000 for when in dealers.values())
        causes = collections.Counter(late_entry_cause(slots[guid], rays[guid], fears[guid], start, when)
                                     for guid, when in entered.items() if when - start > PORTAL_LATE_ENTRY_MS)
        late = f" ({', '.join(f'{name} {n}' for name, n in causes.most_common())})" if causes else ""
        roles = collections.Counter(trace.role(guid) for guid in dealers)
        read = before is not None and left is not None
        took = f"Brain {before:.1f} -> {left:.1f}  (-{before - left:.1f}%)" if read else "Brain unsampled"
        print(f"  wave {ordinal} {room:9} {took}")
        print(f"    in: {' '.join(f'{role} {n}' for role, n in sorted(roles.items()))}, mean"
              f" {statistics.mean(delays):.1f} s, last {delays[-1]:.1f} s; over"
              f" {PORTAL_LATE_ENTRY_MS / 1000:.0f} s {sum(causes.values())}{late}")
        melee = [guid for guid in roster if trace.role(guid) == "melee"]
        at_open = {guid: row_before(rows.get(guid, []), start) for guid in melee}
        stayed = left_up([(bool(at_open[guid] and at_open[guid][6] > 0), sanity_at(guid, start - CYCLE_BENCH_MS),
                           guid in entered) for guid in melee])
        lows = [min([stacks for t, stacks in sanity[guid] if when <= t <= end] or [sanity_at(guid, end)])
                for guid, when in entered.items()]
        if stayed or lows:
            print(f"    melee left up: {', '.join(f'{why} {n}' for why, n in sorted(stayed.items())) or 'none'};"
                  f" lowest Sanity below {min(lows) if lows else '-'}")

        door = next((when for when, _ in doors if start <= when < start + INDUCE_MADNESS_CAST_MS), None)
        if door is None:
            print("    the door never opened")
            continue
        hits, kills = [], []
        for guid in tentacles:
            own = [row for row in rows.get(guid, []) if start <= row[0] <= door + CYCLE_OPEN_MS]
            if own and room in ROOM_MIDDLES and math.dist(own[0][2:4], ROOM_MIDDLES[room]) <= ROOM_RADIUS:
                hit = next((row[0] for row in own if row[6] < 100), None)
                if hit is not None:
                    hits.append((hit - start) / 1000)
                kills.append((own[-1][0] - start) / 1000)
        timeline = (f", tentacles {len(kills)}: first hit {min(hits):.1f}-{max(hits):.1f} s,"
                    f" gone {min(kills):.1f}-{max(kills):.1f} s" if hits and kills else "")
        spent, came = 0, []
        for guid in dealers:
            own = [row for row in rows.get(guid, []) if start <= row[0] <= end + CYCLE_TAIL_MS
                   and row[4] < BRAIN_LEVEL_Z]
            spent += on_brain_ms(own, brain, door, end, trace.role(guid) != "ranged")
            arrived = brain_arrival(own, door, brain)
            if arrived is not None and arrived < end:
                came.append((arrived - door) / 1000)
        decided: dict[int, int] = {}
        for rec in exits:
            if start <= rec["t"] <= end and rec.get("g") in dealers:
                decided.setdefault(rec["g"], rec["t"])
        out = [(start + INDUCE_MADNESS_CAST_MS - when) / 1000 for when in decided.values()]
        pace = f", {(before - left) / (spent / 100000):.2f}% per 100 DD-s" if read and spent > CYCLE_PACE_MIN_MS else ""
        print(f"    door +{(door - start) / 1000:.1f} s{timeline}")
        print(f"    on the Brain {len(came)} of {len(dealers)}, median"
              f" +{statistics.median(came) if came else float('nan'):.1f} s after the door, {spent / 1000:.0f} DD-s"
              f"{pace}; left at {statistics.median(out) if out else float('nan'):.1f} s")

    walks = collections.Counter(value for own in rays.values() for _, value in own)
    if walks:
        print(f"  yogg.rayportal   : {dict(walks)}")
    if phase3 is not None:
        stock = collections.Counter()
        for entry, name in TENTACLE_NAMES.items():
            for own in snapshot_rows(trace, guids_of_entry(trace, entry)).values():
                row = row_before(own, phase3)
                stock[name] += bool(row and phase3 - row[0] <= CYCLE_STEP_MS * 2 and row[6] > 0)
        print(f"  tentacles at phase 3: {', '.join(f'{name} {n}' for name, n in stock.items()) or 'none'}")


def brain_arrival(rows: list[list], door: int, brain: int, radius: float = BRAIN_ARRIVAL_RADIUS) -> int | None:
    """When a bot first stood still in the brain room with the Brain targeted, at or after the door
    opened. `rows` are its snapshot rows, [t, guid, x, y, z, o, hp, mana, target, moving, ...]."""
    for row in rows:
        if (row[0] >= door and len(row) > 9 and row[8] == brain and not row[9]
                and math.dist((row[2], row[3]), BRAIN_ROOM_MIDDLE) < radius):
            return row[0]
    return None


def walk_outcomes(walks: list[tuple[int, str]], steps: list[tuple[int, str]]) -> dict:
    """Per bot and node, how its forced walks went: `yogg.walk` branches, and yards still to go at each stall release.
    `walking` with no `arrived` was still going at wave end; `yogg.walkstep` fires per release."""
    out: dict = {}

    def row_for(guid: int, node: str) -> dict:
        return out.setdefault((guid, node), {"branches": collections.Counter(), "short": []})

    for guid, text in walks:
        node, _, branch = text.partition(" ")
        row_for(guid, node)["branches"][branch] += 1
    for guid, text in steps:
        node, _, rest = text.partition(" ")
        row_for(guid, node)["short"].append(float(rest.split()[0]))
    return out


def show_stalled_walks(trace: Trace) -> None:
    """Forced walks below the platform that never got where sent: a forced spline dies after a yard or two and MoveTo
    refuses the same point for MaxWaitForMove, so the walk goes in 5 s hops. Standing still there is a charm."""
    walks = [(rec.get("g", 0), str(rec.get("txt", ""))) for rec in notes(trace, "yogg.walk")]
    steps = [(rec.get("g", 0), str(rec.get("txt", ""))) for rec in notes(trace, "yogg.walkstep")]
    # The exit walk is left out: it uses its portal at INTERACTION_DISTANCE, the same 5 yd that counts as
    # arrived, so a clean exit often records none. `caught by it` above measures that walk.
    below = {"illusion", "healer", "brainspot", "stage"}

    rows = {key: value for key, value in walk_outcomes(walks, steps).items()
            if key[1] in below and ("arrived" not in value["branches"] or value["short"])}
    if not rows:
        return

    print("\n  walks below the platform that stalled or never arrived:")
    for (guid, node), value in sorted(rows.items(), key=lambda kv: (trace.name(kv[0][0]), kv[0][1])):
        branches = ", ".join(f"{name} x{count}" for name, count in sorted(value["branches"].items()))
        short = (f", released {len(value['short'])} times a median"
                 f" {statistics.median(value['short']):.0f} yd short" if value["short"] else "")
        print(f"    {trace.name(guid):14} {trace.role(guid):6} {node:10} {branches}{short}")


def aura_windows(trace: Trace, spell: int) -> list[tuple[int, int, int]]:
    """(guid, applied, removed) per aura window, closed at the last record when it never lifts."""
    end = trace.records[-1].get("t", 0) if trace.records else 0
    open_at: dict[int, int] = {}
    out: list[tuple[int, int, int]] = []
    for rec in sorted((r for r in trace.of("aura") if r.get("sp") == spell), key=lambda r: r["t"]):
        guid = rec.get("d", 0)
        if not rec.get("r"):
            open_at.setdefault(guid, rec["t"])
        elif guid in open_at:
            out.append((guid, open_at.pop(guid), rec["t"]))
    out.extend((guid, start, end) for guid, start in open_at.items())
    return sorted(out, key=lambda w: w[1])


def source_windows(rows: list[dict], spell: int, end: int) -> dict[int, list[tuple[int, int]]]:
    open_at: dict[tuple[int, int], int] = {}
    out: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in sorted((r for r in rows if r.get("sp") == spell), key=lambda r: r["t"]):
        key = (rec.get("d", 0), rec.get("s", 0))
        if not rec.get("r"):
            open_at.setdefault(key, rec["t"])
        elif key in open_at:
            out[key[0]].append((open_at.pop(key), rec["t"]))
    for (target, _), start in open_at.items():
        out[target].append((start, end))
    return dict(out)


def stacks_at(windows: list[tuple[int, int]], when: int) -> int:
    return sum(1 for start, stop in windows if start <= when < stop)


def diminished_damage(windows: list[tuple[int, int]], start: int, stop: int,
                      step: int = DIMINISH_POWER_STEP_MS) -> float | None:
    samples = [DIMINISH_POWER_DAMAGE ** stacks_at(windows, when) for when in range(start, stop, step)]
    return sum(samples) / len(samples) if samples else None


def carried_ms(windows: list[tuple[int, int]], start: int, stop: int, step: int = DIMINISH_POWER_STEP_MS) -> int:
    for when in range(start, stop + 1, step):
        if not stacks_at(windows, when):
            return when - start
    return stop - start


def melee_constrictor_split(rows: dict[int, list[list]], start: int, stop: int,
                            constrictors: set) -> collections.Counter:
    """How the platform melee busy before one Constrictor grab spent it, off `snapshot_rows`: `hit` switched to a
    Constrictor and dealt damage after, `walked` switched and dealt none, `stayed` never switched."""
    out: collections.Counter = collections.Counter()
    for samples in rows.values():
        lead = [row for row in samples if start - CONSTRICTOR_BUSY_MS <= row[0] < start and len(row) > 12]
        if len(lead) < 2 or lead[-1][4] < BRAIN_LEVEL_Z or lead[-1][12] <= lead[0][12]:
            continue
        during = [row for row in samples if start <= row[0] <= stop and len(row) > 12]
        switch = next((row for row in during if row[8] in constrictors), None)
        if switch is None:
            out["stayed"] += 1
        elif during[-1][12] > switch[12]:
            out["hit"] += 1
        else:
            out["walked"] += 1
    return out


def link_ticks_below(ticks: list[tuple[int, int, float | None]]) -> collections.Counter:
    seen = set()
    below: collections.Counter = collections.Counter()
    for when, raider, z in ticks:
        key = (when // 200, raider)
        if key in seen or z is None or z >= BRAIN_LEVEL_Z:
            continue
        seen.add(key)
        below[raider] += 1
    return below


def show_phase2(trace: Trace) -> None:
    """Everything phase 2 is decided by that is not the brain room: who gets held by a Constrictor and
    for how long, whether Brain Linked pairs ever close, and how often two nodes trade a bot."""
    print("PHASE 2")

    roster = roster_guids(trace)
    squeeze = [rec for rec in trace.of("dmg") if rec.get("sp") == SPELL_SQUEEZE]
    grabs = aura_windows(trace, SPELL_SQUEEZE)
    rescues = [rec for rec in trace.of("cast") if rec.get("sp") in SPELL_HAND_OF_PROTECTION]

    if grabs:
        total = sum(rec.get("a", 0) for rec in squeeze)
        longest = max((stop - start) / 1000.0 for _, start, stop in grabs)
        print(f"  Constrictor grabs  : {len(grabs)}, {total:,} damage, longest {longest:.1f} s")
        # Melee only switch from close by: a far one walking over arrives as the ranged finish it.
        melee_rows = snapshot_rows(trace, {guid for guid in roster if trace.role(guid) == "melee"})
        constrictors = guids_of_entry(trace, NPC_CONSTRICTOR_TENTACLE)
        melee_total: collections.Counter = collections.Counter()
        for guid, start, stop in grabs:
            took = sum(rec.get("a", 0) for rec in squeeze
                       if rec.get("d") == guid and start <= rec["t"] <= stop + 500)
            freed = any(rec.get("tgt") == guid and start <= rec["t"] <= stop + 500 for rec in rescues)
            melee = melee_constrictor_split(melee_rows, start, stop, constrictors)
            melee_total += melee
            print(f"    {trace.name(guid):14} {trace.role(guid):6} {clock(start)} -> {clock(stop)}"
                  f"  ({(stop - start) / 1000.0:5.1f} s) {took:>7,}"
                  f"  {'Hand of Protection' if freed else 'rode it out'}"
                  f"  melee hit/walked/stayed {melee['hit']}/{melee['walked']}/{melee['stayed']}")
        print(f"    rescues cast     : {len(rescues)}")
        print(f"    busy melee       : {melee_total['hit']} switched and hit, {melee_total['walked']} switched"
              f" for nothing, {melee_total['stayed']} stayed on their target")
    else:
        print("  no Squeeze rows - nothing was ever grabbed")

    links = aura_windows(trace, SPELL_BRAIN_LINK)
    link_dmg = [rec for rec in trace.of("dmg") if rec.get("sp") == SPELL_BRAIN_LINK_DAMAGE]
    if links:
        print(f"  Brain Link         : {len(links)} links, "
              f"{sum(rec.get('a', 0) for rec in link_dmg):,} damage")
        for guid, start, stop in links:
            # The aura keeps the partner's GUID private, but every second it casts 63803 (apart) or 63804 (together)
            # on that partner, so the cast names the pair. Damage rows name it only once the two are far apart.
            partner = next((rec.get("tgt") for rec in trace.of("cast")
                            if rec.get("sp") in (SPELL_BRAIN_LINK_DAMAGE, SPELL_BRAIN_LINK_OK)
                            and rec.get("s") == guid and rec.get("tgt") not in (None, 0, guid)
                            and start <= rec["t"] <= stop), None)
            if partner is None:
                print(f"    {clock(start)} -> {clock(stop)}  {trace.name(guid):14}"
                      f"  never ticked, so the pair stayed inside {BRAIN_LINK_RANGE:.0f} yd")
                continue

            gaps = []
            for snap in trace.of("snap"):
                if not start <= snap["t"] <= stop:
                    continue
                seen = {row[0]: (row[1], row[2]) for row in snap.get("u", [])
                        if row[0] in (guid, partner)}
                if len(seen) == 2:
                    gaps.append(math.dist(seen[guid], seen[partner]))
            if not gaps:
                continue
            over = sum(1 for gap in gaps if gap > BRAIN_LINK_RANGE)
            print(f"    {clock(start)} -> {clock(stop)}  {trace.name(guid)}({trace.role(guid)})"
                  f" + {trace.name(partner)}({trace.role(partner)})"
                  f"  gap median {statistics.median(gaps):.1f} yd, {over} of {len(gaps)} samples over"
                  f" {BRAIN_LINK_RANGE:.0f}")

        ticked = {rec.get("d") for rec in link_dmg if rec.get("d") in roster}
        rows = snapshot_rows(trace, ticked)
        placed = [(rec["t"], rec["d"], row_before(rows.get(rec["d"], []), rec["t"]))
                  for rec in link_dmg if rec.get("d") in ticked]
        below = link_ticks_below([(when, raider, row[4] if row else None) for when, raider, row in placed])
        linked = sum(1 for rec in notes(trace, "yogg.share") if rec.get("txt") == "linked")
        heavy = ", ".join(f"{trace.name(guid)} {count}" for guid, count in below.most_common() if count >= 10)
        print(f"  Brain Link below   : {sum(below.values())} ticks on {len(below)} raiders"
              f" ({2 * sum(below.values())} Sanity){', 10 or more: ' + heavy if heavy else ''};"
              f" `linked` shares {linked}")
    else:
        print("  no 63802 rows - nothing was ever linked")

    show_handovers(trace)
    show_idle_platform(trace)


def show_idle_platform(trace: Trace) -> None:
    """Phase 2 time with nothing on the platform to kill (Sanity Well time): snapshot runs with no Guardian, Crusher,
    Constrictor or Corruptor alive, counted from the first tentacle so the transformation does not read as idle."""
    killable = set()
    for entry in PLATFORM_KILLABLE:
        killable |= guids_of_entry(trace, entry)
    tentacles = killable - guids_of_entry(trace, NPC_GUARDIAN)
    phase2 = [(start, stop) for phase, start, stop in phase_spans(trace) if phase == 2]
    opened = first_seen(trace, tentacles) if tentacles else None
    if not phase2 or opened is None:
        return

    empty = []
    for snap in trace.of("snap"):
        if not any(start <= snap["t"] <= stop for start, stop in phase2) or snap["t"] < opened:
            continue
        if not any(row[0] in killable and row[5] > 0 for row in snap.get("u", [])):
            empty.append(snap["t"])
    windows = group_runs(empty, 600, 1500)

    sanity: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in trace.of("aura"):
        if rec.get("sp") == SPELL_SANITY and not rec.get("r") and rec.get("st") is not None:
            sanity[rec.get("d", 0)].append((rec["t"], rec["st"]))
    wells = [rec for rec in trace.of("aura") if rec.get("sp") == SPELL_SANITY_WELL and not rec.get("r")]
    idle_notes = [rec for rec in notes(trace, "yogg.sanity") if rec.get("txt") == "idle"]
    roster = roster_guids(trace)

    reasons = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.sanity"))
    if reasons:
        print(f"  sanity walks       : {dict(reasons)}")

    total = sum(stop - start for start, stop in windows)
    print(f"  nothing to kill on the platform: {len(windows)} windows, {total / 1000:.1f} s")
    for start, stop in windows:
        levels = []
        for guid in roster:
            spot = at(trace, guid, start)
            held = [stacks for when, stacks in sanity.get(guid, []) if when <= start]
            if spot and spot[2] >= BRAIN_LEVEL_Z and held:
                levels.append(held[-1])
        at_well = {rec.get("d") for rec in wells if start <= rec["t"] <= stop}
        trips = {rec.get("g") for rec in idle_notes if start <= rec["t"] <= stop}
        under = sum(1 for level in levels if level < 100)
        median = f"{statistics.median(levels):.0f}" if levels else "-"
        print(f"    {clock(start)} -> {clock(stop)}  {(stop - start) / 1000:5.1f} s  Sanity median {median},"
              f" {under} of {len(levels)} upstairs under 100, {len(trips)} idle walks, {len(at_well)} reached a well")


def stun_window(wave: int, door: int, phase3: int | None) -> tuple[int, int] | None:
    """Shattered Illusion's span in one wave. It starts when the brain room door opens, which the Brain
    does in the same branch, and ends when Induce Madness lands or phase 3 starts, whichever is first."""
    end = wave + INDUCE_MADNESS_CAST_MS
    if phase3 is not None:
        end = min(end, phase3)
    return (door, end) if end > door else None


def hp_removed(samples: list[tuple[int, float]], max_hp: int, start: int, end: int) -> float:
    """Health taken off one unit inside [start, end] from its (t, hp%) samples. Only drops count, and a
    drop across `start` counts from the last sample before it."""
    removed = 0.0
    previous = None
    for when, pct in samples:
        if when > end:
            break
        if when >= start and previous is not None:
            removed += max(0.0, previous - pct)
        previous = pct
    return removed / 100.0 * max_hp


def show_tentacles(trace: Trace) -> None:
    """What phase 2 leaves on the platform. Shattered Illusion is the only time the raid gains on it (no spawns,
    Diminish Power or Crush), so each wave reads as stock at the brain door, what the stun took, and when it cleared."""
    print("PLATFORM TENTACLES")

    spans = phase_spans(trace)
    phase2 = next(((start, stop) for phase, start, stop in spans if phase == 2), None)
    phase3 = next((start for phase, start, _ in spans if phase == 3), None)
    if not phase2:
        print("  no phase 2 in this trace")
        return

    tentacles: dict[int, int] = {}
    for entry in TENTACLE_NAMES:
        for guid in guids_of_entry(trace, entry):
            tentacles[guid] = entry
    samples = {guid: [(row[0], row[6]) for row in rows]
               for guid, rows in snapshot_rows(trace, set(tentacles)).items()}
    stamps = {guid: [when for when, _ in rows] for guid, rows in samples.items()}
    if not samples:
        print("  no tentacle was ever sampled")
        return

    def alive(guid: int, when: int) -> float | None:
        index = bisect.bisect_right(stamps[guid], when)
        if not index:
            return None
        sampled, pct = samples[guid][index - 1]
        # A live tentacle is in every snapshot, so a gap this long means it died or despawned.
        return pct if pct > 0 and when - sampled <= 1000 else None

    def stock(when: int) -> tuple[float, list[str]]:
        total, parts = 0.0, []
        for guid in samples:
            pct = alive(guid, when)
            if pct is not None:
                total += pct / 100.0 * trace.maxhp.get(guid, 0)
                parts.append(f"{TENTACLE_NAMES[tentacles[guid]]} {pct:.0f}%")
        return total, parts

    def removed(start: int, end: int) -> float:
        return sum(hp_removed(rows, trace.maxhp.get(guid, 0), start, end) for guid, rows in samples.items())

    waves = [(rec["t"], int(rec.get("txt", 0))) for rec in notes(trace, "yogg.wave")]
    doors = sorted(rec["t"] for rec in notes(trace, "yogg.roomstate") if rec.get("txt") in ("tobrain", "atbrain"))
    team = {rec.get("g", 0) for rec in notes(trace, "yogg.brainteam") if rec.get("txt") == "1"}
    team_heights = tracks(trace, team, ("t", "z"))
    snaps = [snap for snap in trace.of("snap") if phase2[0] <= snap["t"] <= (phase3 or phase2[1])]

    stuns: list[tuple[int, int, int]] = []
    for wave, ordinal in waves:
        door = next((when for when in doors if wave <= when < wave + INDUCE_MADNESS_CAST_MS), None)
        window = stun_window(wave, door, phase3) if door is not None else None
        if not window:
            print(f"  wave {ordinal:<2} {clock(wave)}  no door opened before Induce Madness")
            continue
        start, end = window
        stuns.append((ordinal, start, end))

        at_door, parts = stock(start)
        left, _ = stock(end - 1)
        took = removed(start, end)
        clear = next((snap["t"] for snap in snaps if start <= snap["t"] < end
                      and not any(row[0] in tentacles and row[5] > 0 for row in snap.get("u", []))), None)

        surfaced = []
        for guid, heights in team_heights.items():
            rows = [(when, z) for when, z in heights if wave <= when < wave + 80000]
            below = next((when for when, z in rows if z < BRAIN_LEVEL_Z), None)
            up = next((when for when, z in rows if below is not None and when > below and z >= BRAIN_LEVEL_Z), None)
            if up is not None:
                surfaced.append(up - wave)

        seconds = (end - start) / 1000.0
        cut = " (phase 3)" if phase3 is not None and end == phase3 else ""
        print(f"  wave {ordinal:<2} {clock(wave)}  stun +{(start - wave) / 1000:.1f} -> +{(end - wave) / 1000:.1f}{cut}"
              f"  stock {at_door / 1e6:.2f}M -> {left / 1e6:.2f}M, took {took / 1e6:.2f}M"
              f" ({took / seconds / 1000:.1f}k/s)"
              f"  clear {'+%.1f' % ((clear - wave) / 1000) if clear else 'never'}"
              f"  team up {'+%.1f' % (statistics.median(surfaced) / 1000) if surfaced else '-'}")
        if parts:
            print(f"      at the door: {', '.join(parts)}")

    stunned = [(start, end) for _, start, end in stuns]
    live, cursor = [], phase2[0]
    for start, end in stunned:
        live.append((cursor, start))
        cursor = end
    live.append((cursor, phase3 or phase2[1]))
    for label, windows in (("live", live), ("stunned", stunned)):
        seconds = sum(end - start for start, end in windows) / 1000.0
        took = sum(removed(start, end) for start, end in windows)
        if seconds > 0:
            print(f"  {label:8}: {took / 1e6:.2f}M over {seconds:.0f} s = {took / seconds / 1000:.1f}k/s")

    if phase3 is not None:
        left, _ = stock(phase3)
        standing = [guid for guid in samples if alive(guid, phase3) is not None]
        print(f"  at phase 3 {clock(phase3)}: {len(standing)} alive, {left / 1e6:.2f}M")
        for guid in sorted(standing, key=lambda g: samples[g][0][0]):
            print(f"      {TENTACLE_NAMES[tentacles[guid]]:11} spawned {clock(samples[guid][0][0])}"
                  f"  {alive(guid, phase3):.1f}%")

    # Who used a stun: bot melee and pets holding a Crusher inside one, and any Crush that followed it.
    crushers = {guid for guid, entry in tentacles.items() if entry == NPC_CRUSHER_TENTACLE}
    on_it = collections.Counter()
    for snap in snaps:
        if not any(start <= snap["t"] < end for start, end in stunned):
            continue
        for row in snap.get("u", []):
            if row[7] not in crushers or row[5] <= 0:
                continue
            if row[0] in trace.owners:
                on_it["pet"] += 1
            elif trace.role(row[0]) == "melee" and row[0] not in trace.humans:
                on_it["bot melee"] += 1
    # Each Crush writes two cast rows in the same millisecond, and only one of them names the victim.
    after = collections.Counter()
    for cast in trace.of("cast"):
        victim = cast.get("tgt")
        if cast.get("sp") not in SPELL_CRUSH_CONES or not victim or not any(
                end <= cast["t"] < end + STUN_CRUSH_WATCH_MS for _, end in stunned):
            continue
        after["pet" if victim in trace.owners else trace.role(victim)] += 1
    print(f"  on a stunned Crusher: {dict(on_it) or 'nobody'} (samples)")
    print(f"  Crush within {STUN_CRUSH_WATCH_MS // 1000} s of a stun lifting: {sum(after.values())}"
          f"{' ' + str(dict(after)) if after else ''}")
    engaged = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.stunned"))
    leaving = sum(1 for rec in notes(trace, "yogg.crush")
                  if rec.get("txt") == "reach" and trace.role(rec.get("g", 0)) == "melee")
    if engaged:
        print(f"  yogg.stunned: {dict(engaged)}, melee yogg.crush=reach rows: {leaving}")


def show_handovers(trace: Trace) -> None:
    """Two nodes trading a bot. A successful move handed to a different node inside two seconds is one
    of them undoing the other, and it is what a raid strategy with no movement guard looks like."""
    spans = [(start, stop) for phase, start, stop in phase_spans(trace) if phase == 2]
    if not spans:
        return

    roster = roster_guids(trace)
    last: dict[int, tuple[int, str]] = {}
    per_bot: dict[int, int] = collections.Counter()
    pairs: dict[tuple[str, str], int] = collections.Counter()
    issued: dict[str, int] = collections.Counter()
    for rec in trace.of("move"):
        if not any(start <= rec["t"] <= stop for start, stop in spans):
            continue
        guid, node = rec.get("g", 0), str(rec.get("by", "?"))
        if guid not in roster:
            continue
        issued[node] += 1
        if not rec.get("ok"):
            continue
        before = last.get(guid)
        last[guid] = (rec["t"], node)
        if before and before[1] != node and rec["t"] - before[0] <= 2000:
            per_bot[guid] += 1
            pairs[tuple(sorted((before[1], node)))] += 1

    if not per_bot:
        return

    by_role: dict[str, list[int]] = collections.defaultdict(list)
    for guid, count in per_bot.items():
        by_role[trace.role(guid)].append(count)
    parts = ", ".join(f"{role} {sum(v) / len(v):.0f}/bot" for role, v in sorted(by_role.items()))
    print(f"  node handovers     : {sum(per_bot.values())} in phase 2 ({parts})")
    for (one, two), count in pairs.most_common(3):
        print(f"    {one} <-> {two}: {count}")
    for node, count in issued.most_common(4):
        print(f"    issued {count:5} by {node}")


def show_crush(trace: Trace) -> None:
    print("CRUSH, KNOCKBACK AND DEATH RAYS")

    for key, label in (("yogg.crush", "Crush"), ("yogg.knockback", "body ring"),
                       ("yogg.deathray", "Death Ray")):
        rows = notes(trace, key)
        if not rows:
            print(f"  {label:10}: no {key} rows")
            continue
        per_role: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
        for rec in rows:
            per_role[trace.role(rec.get("g", 0))][str(rec.get("txt", ""))] += 1
        print(f"  {label}:")
        for role in sorted(per_role):
            total = sum(per_role[role].values()) or 1
            shares = "  ".join(f"{value}: {count * 100.0 / total:4.1f}%"
                               for value, count in sorted(per_role[role].items()))
            print(f"    {role:7} {shares}   ({total} transitions)")

    for spell, label in ((SPELL_CRUSH_CONE, "Crush 64147"), (SPELL_KNOCK_BACK, "Knock Back 64020")):
        hits = [rec for rec in trace.of("dmg") if rec.get("sp") == spell]
        if hits:
            total = sum(rec.get("a", 0) for rec in hits)
            killed = sum(1 for rec in hits if rec.get("ok", 0) > 0)
            print(f"  {label}: {len(hits)} hits, {total:,} damage, {killed} killing blows")

    deaths = combat_deaths(trace)
    resets = len(death_records(trace)) - len(deaths)
    if deaths or resets:
        by_role = collections.Counter(trace.role(rec.get("g", 0)) for rec in deaths)
        wiped = f"  (+{resets} to a wipe command)" if resets else ""
        print(f"  deaths by role: {dict(by_role)}{wiped}")

    lanes = [rec for rec in trace.of("haz") if rec.get("shape") == "wedge"]
    circles = [rec for rec in trace.of("haz") if rec.get("sp") == SPELL_KNOCK_BACK]
    print(f"  haz rows: {len(lanes)} Crush wedges, {len(circles)} body rings")

    guard = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.petguard"))
    if guard:
        print(f"  pet guard        : {dict(guard)}")

    detour = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.detour"))
    if detour:
        print(f"  body detour      : {dict(detour)}")

    judged = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.judgement"))
    if judged:
        print(f"  judgement node   : {dict(judged)}")

    vetoes = [rec for rec in trace.of("veto") if rec.get("m") == CRUSHER_AREA_HOLD]
    held = collections.Counter(str(rec.get("a", "")) for rec in vetoes)
    if held:
        print(f"  area held in a swinging Crusher's reach: {dict(held.most_common())}")
    buffs = collections.Counter(f"{rec.get('a')} {trace.role(rec.get('g', 0))}" for rec in vetoes
                                if rec.get("a") in CRUSHER_AREA_HOLD_BUFFS)
    if buffs:
        print(f"    area buffs held by role: {dict(buffs.most_common())}")

    show_launches(trace)
    show_crush_melee(trace)
    show_crush_hits(trace)
    show_crusher_reach(trace)
    show_diminish_power(trace)
    show_power_breaks(trace)
    show_death_rays(trace)


def show_death_rays(trace: Trace) -> None:
    """One line per Death Ray burst on a raider: the last walk that went out in the 3 s before, which is
    often the dodge itself, and whether the Yogg dodge or avoid aoe tried to move it."""
    roster = set(roster_guids(trace))
    hits = sorted((rec["t"], rec.get("d"), rec.get("s")) for rec in trace.of("dmg")
                  if rec.get("sp") in SPELL_DEATH_RAY_DAMAGE and rec.get("d") in roster)
    if not hits:
        return
    moves: dict[int, list[tuple[int, str, bool]]] = collections.defaultdict(list)
    walks: dict[int, list[tuple[int, str, float, float]]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("g") in roster:
            moves[rec.get("g")].append((rec["t"], str(rec.get("by", "")), bool(rec.get("ok"))))
            if rec.get("ok") and rec.get("x") is not None:
                walks[rec.get("g")].append((rec["t"], str(rec.get("by", "")), rec["x"], rec.get("y", 0.0)))
    rays = set(guids_of_entry(trace, NPC_DEATH_RAY))
    rows = snapshot_rows(trace, {victim for _, victim, _ in hits} | rays)
    died: dict[int, list[int]] = collections.defaultdict(list)
    for rec in death_records(trace):
        died[rec.get("g", 0)].append(rec["t"])
    casts: dict[int, list[tuple[int, int, int]]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("s") in roster and rec.get("ct", 0) > 0 and not rec.get("tr"):
            casts[rec["s"]].append((rec["t"], rec["ct"], rec.get("sp", 0)))
    cuts: dict[int, list[int]] = collections.defaultdict(list)
    for rec in notes(trace, "yogg.castcut"):
        cuts[rec.get("g", 0)].append(rec["t"])
    grabs: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for guid, start, stop in aura_windows(trace, SPELL_SQUEEZE):
        grabs[guid].append((start, stop))
    print(f"\n  Death Ray hits     : {len(hits)}")
    last: dict[int, int] = {}
    causes: collections.Counter = collections.Counter()
    killed: collections.Counter = collections.Counter()
    for when, victim, ray in hits:
        burst = when - last.get(victim, -DEATH_RAY_LOOK_MS - 1) <= DEATH_RAY_LOOK_MS
        last[victim] = when
        if burst:
            continue
        mover, tried = ray_hit_movers(moves[victim], when)
        dodges = ", ".join(f"{action} {'walked' if ok else 'refused'}" for action, ok in tried.items()) or "no dodge"
        dead = any(when <= then <= when + DEATH_RAY_LOOK_MS for then in died[victim])
        pinned = cast_pinning(casts[victim], cuts[victim], when, DEATH_RAY_CAST_LOOK_MS)
        grabbed = any(start <= when <= stop for start, stop in grabs[victim])
        if grabbed:
            cast = "; grabbed"
        elif pinned:
            cast = f"; {'cut' if pinned[1] else 'casting'} {trace.spells.get(pinned[0], pinned[0])}"
        else:
            cast = ""
        recent = [row for row in rows.get(victim, []) if when - DEATH_RAY_CAST_LOOK_MS <= row[0] <= when]
        channel = None if pinned else ray_hit_channel(recent, trace.spells)
        if channel and not grabbed:
            cast += f"; channelling {channel}"
        walk_in = ray_walk_in(walks[victim], when)
        if walk_in:
            there = row_before(rows.get(ray, []), walk_in[0])
            gap = f", its end {math.dist(walk_in[2:4], there[2:4]):.0f} yd from the ray" if there else ""
            cast += f"; walked in by {walk_in[1]}{gap}"
        cause = ray_hit_cause(grabbed, "cast" if pinned else None, channel,
                              walk_in[1] if walk_in else None, any(tried.values()))
        causes[cause] += 1
        killed[cause] += dead
        print(f"    {clock(when)}  {trace.name(victim):14} {trace.role(victim):6} last walk {mover}; {dodges}"
              f"{cast}{'; died' if dead else ''}")
    print("  by cause         : " + ", ".join(f"{cause} {count} ({killed[cause]} died)"
                                             for cause, count in causes.most_common()))
    emitted = emitted_keys(trace)
    if any(key in emitted for key in DEATH_RAY_WALK_PROBES):
        holds = {name: sum(1 for rec in notes(trace, key) if rec.get("txt") == "held")
                 for key, name in DEATH_RAY_WALK_PROBES.items()}
        print("  walks held for a ray: " + ", ".join(f"{name} {count}" for name, count in holds.items()))
    cut = collections.Counter(trace.spells.get(int(rec.get("txt", 0) or 0), rec.get("txt"))
                              for rec in notes(trace, "yogg.castcut"))
    if cut:
        print(f"  casts cut for a ray: {dict(cut.most_common(8))}")


def cast_pinning(casts: list[tuple[int, int, int]], cuts: list[int], when: int,
                 look_ms: int) -> tuple[int, bool] | None:
    """The cast-time spell (start, cast ms, spell) one bot had running in the look_ms before a hit at `when`, and
    whether `yogg.castcut` cut it (a cut cast still logs its full cast time); None when nothing pinned it."""
    for start, length, spell in reversed(casts):
        if start <= when and start + length >= when - look_ms:
            return spell, any(start <= mark <= start + length for mark in cuts)
    return None


def merge_spans(spans: list[tuple[int, int]]) -> list[tuple[int, int]]:
    """Overlapping or touching (start, end) spans folded into one, in order."""
    merged: list[list[int]] = []
    for start, end in sorted(spans):
        if merged and start <= merged[-1][1]:
            merged[-1][1] = max(merged[-1][1], end)
        else:
            merged.append([start, end])
    return [(start, end) for start, end in merged]


def snapshot_rows(trace: Trace, guids: set) -> dict[int, list[list]]:
    """Every snapshot row for these guids, as [t, *row], in time order. `at` only gives a position,
    and a Crusher's victim lives in the row's target column."""
    rows: dict[int, list[list]] = collections.defaultdict(list)
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if row[0] in guids:
                rows[row[0]].append([snap["t"], *row])
    return rows


def surfacings(rows: list[list], level_z: float) -> list[tuple[int, float, float, float]]:
    """(t, x, y, z) of the last sample below `level_z` before each crossing up past it. A bot leaves via a Flee portal
    or an Induce Madness teleport, and where it stood tells them apart."""
    out: list[tuple[int, float, float, float]] = []
    below: list | None = None
    for row in rows:
        if row[4] < level_z:
            below = row
        elif below is not None:
            out.append((below[0], below[2], below[3], below[4]))
            below = None
    return out


def madness_teleports(surfaced: list[tuple], charmed_at: dict[int, int], window_ms: int):
    """Ascents split into the ones that clicked a portal and the ones Induce Madness teleported, which
    are the ones a charm follows inside `window_ms`. Each tuple is (t, guid, x, y, z)."""
    clean, caught = [], []
    for row in surfaced:
        charm = charmed_at.get(row[1])
        late = charm is not None and 0 <= charm - row[0] <= window_ms
        (caught if late else clean).append(row)
    return clean, caught


def madness_split(trace: Trace) -> tuple[dict[int, int], list[tuple], list[tuple], dict[int, list[list]]]:
    """Every Insane (guid -> when), the ascents that clicked a portal, the ones Induce Madness teleported, and the rows
    behind them. An Insane with no teleport before it was drained to 0 Sanity."""
    charmed: dict[int, int] = {}
    for rec in trace.of("aura"):
        if rec.get("sp") == SPELL_INSANE and not rec.get("r"):
            charmed.setdefault(rec.get("d", 0), rec["t"])
    rows = snapshot_rows(trace, roster_guids(trace))
    surfaced = sorted((when, guid, x, y, z) for guid, track in rows.items()
                      for when, x, y, z in surfacings(track, BRAIN_LEVEL_Z))
    clean, caught = madness_teleports(surfaced, charmed, MADNESS_CHARM_MS)
    return charmed, clean, caught, rows


def cast_windows(rows: list[list], spell: int) -> list[tuple[int, int]]:
    """(start, end) of each run of samples casting `spell`, off [t, *row] snapshot rows in time order."""
    windows, start, last = [], None, None
    for row in sorted(rows, key=lambda row: row[0]):
        casting = len(row) > 11 and row[11] == spell
        if casting and start is None:
            start = row[0]
        elif not casting and start is not None:
            windows.append((start, last))
            start = None
        if casting:
            last = row[0]
    if start is not None:
        windows.append((start, last))
    return windows


def cast_at_end(casting: list[tuple[int, int]], end: int) -> tuple[int, float] | None:
    """The spell still casting at the last (t, spell) sample up to `end`, and the seconds before `end` it began."""
    before = [(t, spell) for t, spell in casting if t <= end]
    if not before or not before[-1][1]:
        return None
    spell, began = before[-1][1], before[-1][0]
    for t, other in reversed(before):
        if other != spell:
            break
        began = t
    return spell, (end - began) / 1000.0


def exit_losses(verdicts: list[tuple[int, str]], walks: list[tuple[int, str]], casting: list[tuple[int, int]],
                end: int, window_ms: int = INDUCE_MADNESS_CAST_MS) -> tuple[float | None, int, float, float]:
    """Over the `window_ms` before `end`: seconds left at the first leaving or late verdict (None if none), times it
    went back to safe after that, seconds its exit walk was refused, and seconds spent casting after deciding."""
    start = end - window_ms
    first = next((t for t, txt in verdicts if start <= t <= end and txt in ("leaving", "late")), None)
    if first is None:
        return None, 0, 0.0, 0.0

    flips = sum(1 for t, txt in verdicts if first < t <= end and txt == "safe")

    refused, since = 0.0, None
    for t, outcome in walks:
        if not first <= t <= end:
            continue
        if outcome == "wait":
            since = t if since is None else since
        elif since is not None:
            refused += (t - since) / 1000.0
            since = None
    if since is not None:
        refused += (end - since) / 1000.0

    samples = [(t, spell) for t, spell in casting if first <= t <= end]
    cast = sum((nxt - t) / 1000.0 for (t, spell), (nxt, _) in zip(samples, samples[1:] + [(end, 0)]) if spell)

    return (end - first) / 1000.0, flips, refused, cast


def lock_overlap(spans: list[tuple[int, int, str]], start: int, end: int) -> tuple[float, list[str]]:
    """Seconds of [start, end] under any of `spans` as (start, end, name), and their names in first-seen order."""
    seconds, names = 0.0, []
    for began, ended, name in sorted(spans):
        overlap = min(ended, end) - max(began, start)
        if overlap > 0:
            seconds += overlap / 1000.0
            if name not in names:
                names.append(name)
    return seconds, names


def exits_under_lock(decisions: list[tuple[int, int, int]],
                     spans: dict[int, list[tuple[int, int, str]]]) -> list[tuple[int, int, str]]:
    """(guid, decided, name) for each exit decision as (guid, decided, cast end) whose bot carried an ability lock at
    any point from the decision to the end of that Induce Madness cast."""
    hits = []
    for guid, decided, stop in decisions:
        lock = next((name for began, ended, name in spans.get(guid, []) if began <= stop and ended >= decided), None)
        if lock:
            hits.append((guid, decided, lock))
    return hits


def sanity_trips(heights: list[tuple[int, float]], sanity: list[tuple[int, int]],
                 level_z: float) -> list[tuple[int, int, int | None, int | None, int | None]]:
    """Each trip below `level_z` as (down, up, Sanity going down, lowest below, Sanity coming up), inputs in time order.
    A trip still below at the end closes on the last sample."""
    def level(when: int) -> int | None:
        held = [stacks for t, stacks in sanity if t <= when]
        return held[-1] if held else None

    spans, start = [], None
    for t, z in heights:
        if z < level_z and start is None:
            start = t
        elif z >= level_z and start is not None:
            spans.append((start, t))
            start = None
    if start is not None:
        spans.append((start, heights[-1][0]))

    trips = []
    for down, up in spans:
        at_down = level(down)
        seen = [stacks for t, stacks in sanity if down <= t <= up] + ([at_down] if at_down is not None else [])
        trips.append((down, up, at_down, min(seen) if seen else None, level(up)))
    return trips


def walk_speeds(states: list[tuple[int, str]], rows: list[list],
                still_yd: float = WALK_STILL_YD) -> list[tuple[float, float, float]]:
    """(seconds, yards, seconds standing) of each walk from a cleared illusion room to the Brain: a yogg.roomstate
    tobrain followed straight by atbrain."""
    out = []
    for (start, state), (stop, nxt) in zip(states, states[1:]):
        if state != "tobrain" or nxt != "atbrain" or stop <= start:
            continue
        span = [row for row in rows if start <= row[0] <= stop]
        steps = [(b[0] - a[0], math.dist(a[2:4], b[2:4])) for a, b in zip(span, span[1:])]
        if not steps:
            continue
        standing = sum(ms for ms, step in steps if step < still_yd) / 1000.0
        out.append(((stop - start) / 1000.0, sum(step for _, step in steps), standing))
    return out


def facing_flips(rows: list[list], level_z: float, still_yd: float = WALK_STILL_YD,
                 turn: float = FLIP_TURN) -> int:
    """Samples below `level_z` where a bot standing still had turned more than `turn` radians since the
    last one, off [t, guid, x, y, z, o, ...] rows in time order."""
    flips = 0
    for a, b in zip(rows, rows[1:]):
        if b[4] >= level_z or math.dist(a[2:4], b[2:4]) >= still_yd:
            continue
        if abs((b[5] - a[5] + math.pi) % (2 * math.pi) - math.pi) > turn:
            flips += 1
    return flips


def res_into_insane(casts: list[tuple[int, int, int]], deaths: list[tuple[int, int, bool]],
                    insane: list[tuple[int, int]]) -> list[tuple[int, int, int, float | None]]:
    """Resurrections cast on a corpse that died without Sanity, as (t, caster, target, seconds until it went Insane
    again or None). Voice re-applies Insane to anyone without Sanity, so these come back charmed."""
    out = []
    for t, caster, target in casts:
        died = [kept for when, guid, kept in deaths if guid == target and when <= t]
        if not died or died[-1]:
            continue
        again = next((when for when, guid in insane if guid == target and when > t), None)
        out.append((t, caster, target, (again - t) / 1000.0 if again is not None else None))
    return out


def aura_seconds(rows: list[tuple[int, int, bool]], start: int, stop: int) -> float:
    """Unit-seconds an aura was up inside [start, stop], from (t, guid, removed) rows in time order.
    One still up at `stop` counts to there."""
    opened: dict[int, int] = {}
    total = 0
    for t, guid, removed in rows:
        if not removed:
            opened.setdefault(guid, t)
        elif guid in opened:
            began = opened.pop(guid)
            total += max(0, min(t, stop) - max(began, start))
    for began in opened.values():
        total += max(0, stop - max(began, start))
    return total / 1000.0


def decided_outside(decided: dict[int, int], rows: dict[int, list[list]], middle: tuple[float, float],
                    radius: float) -> int:
    """How many exit decisions, guid -> time, came while the bot stood more than `radius` from
    `middle`, read off its last snapshot_rows row at or before the decision."""
    count = 0
    for guid, when in decided.items():
        row = row_before(rows.get(guid, []), when)
        count += bool(row) and math.dist(row[2:4], middle) > radius
    return count


def swings_in_gaze(swings: list[tuple[int, int, int]], gazes: list[tuple[int, int]],
                   taunts: list[tuple[int, int]], victims: dict[int, list[tuple[int, int]]]) -> tuple[int, int]:
    """Of Guardian swings on the raid (t, guardian, victim): how many landed inside a gaze window, and how many of those
    had a taunt cast on that Guardian since it turned on that victim."""
    inside = taunted = 0
    for when, guardian, victim in swings:
        if not any(first <= when <= last for first, last in gazes):
            continue
        inside += 1
        since = when
        for t, target in reversed([sample for sample in victims.get(guardian, []) if sample[0] <= when]):
            if target != victim:
                break
            since = t
        taunted += any(since <= t <= when and target == guardian for t, target in taunts)
    return inside, taunted


def keepers_from_auras(spell_ids) -> list[str]:
    """The freed Keepers, in the boss script's order, from the spell ids of auras seen on the raid."""
    seen = set(spell_ids)
    return [name for spell, name in KEEPER_PASSIVES.items() if spell in seen]


def drain_life_channels(rows: list[tuple[int, int, int, int]]) -> list[tuple[int, int, int]]:
    """Each Drain Life channel as (start, caster, ms), from its aura rows on the victim as (t, caster,
    victim, removed) in time order. A channel still open at the end is left out."""
    opened: dict[tuple[int, int], int] = {}
    channels = []
    for when, caster, victim, removed in rows:
        if not removed:
            opened[(caster, victim)] = when
        elif (caster, victim) in opened:
            began = opened.pop((caster, victim))
            channels.append((began, caster, when - began))
    return channels


def drain_life_spans(rows: list[tuple[int, int, int, int]]) -> list[int]:
    """How long each Drain Life channel ran, in ms, from the same rows as drain_life_channels."""
    return [ms for _, _, ms in drain_life_channels(rows)]


def kick_times_by_target(kicks: list[tuple[int, int]]) -> dict[int, list[int]]:
    """Kick casts as (ms, target) grouped by target, each list sorted."""
    by_target: dict[int, list[int]] = collections.defaultdict(list)
    for when, target in kicks:
        by_target[target].append(when)
    for times in by_target.values():
        times.sort()
    return by_target


def kicks_before_channel(kicks: list[tuple[int, int]], opens: list[tuple[int, int]],
                         window_ms: int = KICK_BEFORE_CHANNEL_MS) -> int:
    """How many kick casts, as (ms, Guardian), came at most `window_ms` before that Guardian's Drain Life opened, from
    opens as (ms, Guardian). A channel can't be interrupted in its first update, so those kicks did nothing."""
    opened = kick_times_by_target(opens)
    count = 0
    for when, guardian in kicks:
        times = opened.get(guardian, [])
        index = bisect.bisect_left(times, when)
        count += index < len(times) and times[index] - when <= window_ms
    return count


def kick_ages(kicks: list[tuple[int, int]], channels: list[tuple[int, int, int]]) -> list[int]:
    """For each channel from drain_life_channels cut short with a kick on its caster inside it, ms from its start to the
    first such kick."""
    by_guardian = kick_times_by_target(kicks)
    ages = []
    for began, caster, ms in channels:
        if ms >= DRAIN_FULL_MS:
            continue
        times = by_guardian.get(caster, [])
        index = bisect.bisect_left(times, began)
        if index < len(times) and times[index] <= began + ms + KICK_MATCH_SLACK_MS:
            ages.append(times[index] - began)
    return ages


def holder_kind(guid: int, tanks: set, classes: dict[int, int]) -> str:
    """Which of HANDBACK_KINDS a healed Guardian's holder is, by its roster class id."""
    if guid in tanks:
        return "tank"
    if classes.get(guid) == CLASS_HUNTER:
        return "hunter"
    return "taunt dragger" if classes.get(guid) in TAUNT_DRAGGER_CLASSES else "other"


def handback_summary(handbacks: list[tuple[str, float | None]]) -> list[tuple[str, int, float | None, int]]:
    """Per holder kind in HANDBACK_KINDS order, from (kind, seconds until a tank had it or None): healed Guardians,
    the median over those a tank got back, and how many it never did."""
    summary = []
    for kind in HANDBACK_KINDS:
        times = [seconds for each, seconds in handbacks if each == kind]
        back = [seconds for seconds in times if seconds is not None]
        if times:
            summary.append((kind, len(times), statistics.median(back) if back else None, len(times) - len(back)))
    return summary


def tank_on_drag(mark_rows: list[list], tank_rows: dict[int, list[list]], draggers: set[int], start: int, end: int,
                 fresh_ms: int = 600) -> tuple[set[int], bool]:
    on: set[int] = set()
    back = False
    for row in mark_rows:
        if not start <= row[0] <= end:
            continue
        victim = row[8]
        if victim in on:
            back = True
        if victim not in draggers:
            continue
        for tank, own in tank_rows.items():
            aimed = row_before(own, row[0])
            if aimed and row[0] - aimed[0] <= fresh_ms and aimed[8] == row[1] and aimed[6] > 0:
                on.add(tank)
    return on, back


def idle_kicker(casts: list[int], cooldown: int, reach: float, began: int, end: int,
                gaps: list[float | None], slack: float = KICK_RANGE_SLACK) -> bool:
    """Whether one bot's kick sat unused through a whole channel from `began` to `end`: none cast inside it or close
    enough before it to still be cooling down, and alive within reach + slack at every probe (gaps: yd to the caster
    each second from 1 s in, None while dead or unseen)."""
    if any(began - cooldown < when <= end for when in casts):
        return False
    return bool(gaps) and all(gap is not None and gap <= reach + slack for gap in gaps)


def guardians_on(victims: dict[int, list[list]], tank: int, when: int, floor: float = 0.0,
                 fresh_ms: int = 1500) -> int:
    """Guardians whose snapshot_rows row just before `when`, no older than `fresh_ms`, has `tank` as its
    target and health over `floor`."""
    count = 0
    for own in victims.values():
        row = row_before(own, when)
        if row and when - row[0] <= fresh_ms and row[8] == tank and row[6] > floor:
            count += 1
    return count


def guardian_weight(health: float) -> int:
    return PILE_SWING_WEIGHT + PILE_STACK_WEIGHT * min(EMPOWERED_MAX_STACKS, max(0, int(health // 10)))


def pile_weight(victims: dict[int, list[list]], tank: int, when: int, fresh_ms: int = 1500) -> int:
    weight = 0
    for own in victims.values():
        row = row_before(own, when)
        if row and when - row[0] <= fresh_ms and row[8] == tank and row[6] >= GUARDIAN_WEAKENED_PCT:
            weight += guardian_weight(row[6])
    return weight


def pile_takes(victims: dict[int, list[list]], tank_rows: dict[int, list[list]],
               stop: int) -> list[tuple[int, int, int, int, int, int]]:
    out = []
    for guid, own in victims.items():
        row = next((row for row in own if row[0] < stop and row[8] in tank_rows), None)
        if not row:
            continue
        others = {other: rows for other, rows in victims.items() if other != guid}
        alive = [tank for tank, rows in tank_rows.items() if (mine := row_before(rows, row[0])) and mine[6] > 0]
        rest = [tank for tank in alive if tank != row[8]]
        if row[8] in alive and rest:
            out.append((row[0], row[8], guardians_on(others, row[8], row[0] - 1),
                        min(guardians_on(others, tank, row[0] - 1) for tank in rest),
                        pile_weight(others, row[8], row[0] - 1),
                        min(pile_weight(others, tank, row[0] - 1) for tank in rest)))
    return sorted(out)


def loose_takes(victims: dict[int, list[list]], tank_rows: dict[int, list[list]],
                stop: int) -> list[tuple[int, int, int, int, int]]:
    out = []
    for guid, own in victims.items():
        others = {other: rows for other, rows in victims.items() if other != guid}
        for before, row in zip(own, own[1:]):
            if (row[0] >= stop or row[8] not in tank_rows or before[8] == row[8] or before[8] in tank_rows
                    or row[6] < GUARDIAN_WEAKENED_PCT):
                continue
            alive = [tank for tank, rows in tank_rows.items() if (mine := row_before(rows, row[0])) and mine[6] > 0]
            rest = sorted((pile_weight(others, tank, row[0] - 1), tank) for tank in alive if tank != row[8])
            if row[8] not in alive or not rest:
                continue
            out.append((row[0], row[8], pile_weight(others, row[8], row[0] - 1), *rest[0]))
    return sorted(out)


def heavier_takes(takes: list[tuple[int, int, int, int, int]], casts: dict[int, dict[int, list[int]]],
                  kits: dict[int, dict[int, int]], resets: dict[int, dict[int, list[int]]]) -> dict[int, tuple[int, int]]:
    out: dict[int, tuple[int, int]] = {}
    for when, taker, mine, light, other in takes:
        if mine <= light:
            continue
        cooling = taunts_cooling(casts.get(other, {}), kits.get(other, {}), when, resets.get(other))
        total, cooled = out.get(taker, (0, 0))
        out[taker] = (total + 1, cooled + cooling)
    return out


def lighter_split(pairs: list[tuple[int, int]]) -> tuple[int, int, int]:
    lighter = sum(1 for mine, rest in pairs if mine < rest)
    tied = sum(1 for mine, rest in pairs if mine == rest)
    return lighter, tied, len(pairs) - lighter - tied


def pile_side(weights: dict[int, int], tank: int | None) -> str:
    """Where `tank`'s pile stands against the heaviest other living tank's: heavier, tied or lighter; `off a pile`
    for a Guardian on no living tank, `alone` with no other tank up."""
    if tank not in weights:
        return "off a pile"
    rest = [weight for other, weight in weights.items() if other != tank]
    if not rest:
        return "alone"
    top = max(rest)
    return "heavier" if weights[tank] > top else "tied" if weights[tank] == top else "lighter"


def ranged_pile_damage(ranged_rows: dict[int, list[list]], victims: dict[int, list[list]],
                       tank_rows: dict[int, list[list]], start: int, stop: int,
                       fresh_ms: int = 1500) -> collections.Counter:
    """Ranged damage into Guardians from `start` to `stop`, by the side (`pile_side`) of the pile the Guardian sat on
    at the start of each snapshot step, read off each bot's dealt column and target."""
    sides: collections.Counter = collections.Counter()
    weights_at: dict[int, dict[int, int]] = {}
    for own in ranged_rows.values():
        steps = [row for row in own if len(row) > 12 and start <= row[0] < stop]
        for previous, row in zip(steps, steps[1:]):
            gain = row[12] - previous[12]
            if gain <= 0 or gain > 200000 or previous[8] not in victims:
                continue
            aimed = row_before(victims[previous[8]], previous[0])
            if not aimed or previous[0] - aimed[0] > fresh_ms:
                continue
            when = previous[0]
            if when not in weights_at:
                weights_at[when] = {tank: pile_weight(victims, tank, when) for tank, rows in tank_rows.items()
                                    if (mine := row_before(rows, when)) and mine[6] > 0}
            sides[pile_side(weights_at[when], aimed[8])] += gain
    return sides


def pile_spot_gap(rows: list[list], start: int, stop: int, assigned: str | None) -> tuple[str, float] | None:
    own = [row[2:4] for row in rows if start <= row[0] < stop and row[6] > 0]
    if not own:
        return None
    gaps = {name: statistics.median(math.dist(spot, xy) for xy in own) for name, spot in PHASE_3_PILE_SPOTS}
    name = assigned if assigned in gaps else min(gaps, key=gaps.get)
    return name, gaps[name]


def ghoul_hold(victims: dict[int, list[list]], ghouls: set, start: int, stop: int,
               step_ms: int = 1000, fresh_ms: int = 1500) -> tuple[int, int | None]:
    peak, last = 0, None
    for when in range(start, stop + 1, step_ms):
        count = 0
        for own in victims.values():
            row = row_before(own, when)
            if row and when - row[0] <= fresh_ms and row[8] in ghouls and row[6] > 0:
                count += 1
        if count:
            peak, last = max(peak, count), when
    return peak, last


def taunt_bounced(victim_rows: list[list], caster: int, when: int, tanks: set,
                  after_ms: int = TAUNT_BOUNCE_MS) -> bool:
    """Whether a Guardian `caster` taunted at `when` sat on another tank `after_ms` later, by its
    snapshot_rows rows."""
    row = row_before(victim_rows, when + after_ms)
    return bool(row) and row[0] > when and row[8] in tanks and row[8] != caster


def ray_hit_movers(moves: list[tuple[int, str, bool]], when: int,
                   window_ms: int = DEATH_RAY_LOOK_MS) -> tuple[str, dict[str, bool]]:
    """Over one bot's (t, action, ok) move rows: the last action whose walk went out in `window_ms` before a Death Ray
    hit ('-' for none), and per dodger that tried, whether one of its walks went out."""
    inside = [(action, ok) for at_ms, action, ok in moves if when - window_ms <= at_ms <= when]
    walked = [action for action, ok in inside if ok]
    tried: dict[str, bool] = {}
    for action, ok in inside:
        if action in DEATH_RAY_DODGERS:
            tried[action] = tried.get(action, False) or ok
    return (walked[-1] if walked else "-"), tried


def ray_walk_in(walks: list[tuple[int, str, float, float]], when: int,
                window_ms: int = DEATH_RAY_WALK_IN_MS) -> tuple[int, str, float, float] | None:
    inside = [walk for walk in walks if when - window_ms <= walk[0] <= when and walk[1] not in DEATH_RAY_DODGERS]
    return inside[-1] if inside else None


def ray_hit_channel(recent: list[list], spells: dict[int, str]) -> str | None:
    held = [spells.get(row[11]) for row in recent if row[11] and spells.get(row[11]) in DEATH_RAY_CHANNELS]
    if not held or any(row[9] for row in recent[-3:]):
        return None
    return held[-1]


def ray_hit_cause(grabbed: bool, cast: str | None, channel: str | None, walk_in: str | None,
                  dodged: bool) -> str:
    if grabbed:
        return "grabbed"
    if cast:
        return "casting"
    if channel:
        return "channelling"
    if walk_in:
        return f"walked in by {walk_in}"
    return "dodge too late" if dodged else "standing"


def guardian_power_shares(health: list[float]) -> tuple[float, float]:
    """Of Immortal Guardian health samples, the share at 90% or more, all nine Empowered stacks, and the
    share under 10%, Weakened."""
    if not health:
        return 0.0, 0.0
    return (sum(1 for hp in health if hp >= 90) / len(health),
            sum(1 for hp in health if hp < 10) / len(health))


def ranged_station(crushers: list[tuple[float, float]]) -> tuple[str, tuple[float, float, float]]:
    """The module's phase 3 ranged station against the live Crushers' (x, y): the ranged spot, else the
    first standby spot clear of every one, else whichever stands furthest from the nearest."""
    def clearance(spot: tuple[float, float, float]) -> float:
        return min((math.dist(spot[:2], crusher) for crusher in crushers), default=math.inf)

    best = ("ranged spot", PHASE_3_RANGED_SPOT)
    if clearance(best[1]) >= PHASE_3_RANGED_CRUSHER_CLEARANCE:
        return best
    for name, spot in PHASE_3_RANGED_STANDBY_SPOTS:
        if clearance(spot) >= PHASE_3_RANGED_CRUSHER_CLEARANCE:
            return name, spot
        if clearance(spot) > clearance(best[1]):
            best = (name, spot)
    return best


def lust_reach(auras: list[dict], when: int, spell: int, roster: set) -> int:
    return len({rec.get("d") for rec in auras
                if rec.get("sp") == spell and not rec.get("r") and rec.get("d") in roster
                and 0 <= rec["t"] - when <= LUST_AURA_LAG_MS})


def phase3_lusts(trace: Trace, roster: set, start: int, stop: int) -> list[tuple[int, int, int]]:
    return sorted((rec["t"], rec.get("s"), rec.get("sp")) for rec in trace.of("cast")
                  if rec.get("sp") in SPELL_LUSTS and rec.get("s") in roster and start <= rec["t"] <= stop)


def skull_tick_states(ticks: list[tuple[int, int]], rows: dict[int, list[list]]) -> collections.Counter:
    """What each skull gaze tick, as (t, victim), found its victim doing on its last snapshot_rows row
    at or before it: walking, still with a target, or still without one."""
    states: collections.Counter = collections.Counter()
    for when, victim in ticks:
        row = row_before(rows.get(victim, []), when)
        if not row:
            continue
        if row[9]:
            states["walking"] += 1
        elif row[8]:
            states["still with a target"] += 1
        else:
            states["still without"] += 1
    return states


def held_still(rows: list[list], when: int, radius: float) -> float:
    """Seconds the bot had been standing within `radius` of where it was at `when`."""
    spot = None
    start = when
    for row in reversed([row for row in rows if row[0] <= when]):
        if spot is None:
            spot = (row[2], row[3])
        if math.dist((row[2], row[3]), spot) > radius:
            break
        start = row[0]
    return (when - start) / 1000.0


def row_before(rows: list[list], when: int) -> list | None:
    stamps = [row[0] for row in rows]
    index = bisect.bisect_right(stamps, when)
    return rows[index - 1] if index else None


def crush_aim_row(rows: list[list], when: int, hit_xy: tuple[float, float],
                  lag_ms: int = CRUSH_AIM_LAG_MS) -> list | None:
    """The Crusher row naming who a swing at `when` was aimed at: of the last sample before the hit and
    the first within `lag_ms` after it, the one facing nearest `hit_xy`, where the cone landed."""
    stamps = [row[0] for row in rows]
    index = bisect.bisect_left(stamps, when)
    candidates = []
    if index:
        candidates.append(rows[index - 1])
    if index < len(rows) and rows[index][0] - when <= lag_ms:
        candidates.append(rows[index])
    if not candidates:
        return None

    def off_facing(row: list) -> float:
        bearing = math.atan2(hit_xy[1] - row[3], hit_xy[0] - row[2])
        return abs((bearing - row[5] + math.pi) % (2 * math.pi) - math.pi)

    return min(candidates, key=off_facing)


def crush_blame(walks: list[dict], guid: int, when: int, spot: tuple[float, float], on_victim: bool,
                window_ms: int = CRUSH_WALK_BLAME_MS) -> dict | None:
    """The walk that had the bot moving in the last `window_ms` before a Crush, or None if it stood still. A refused
    `wait` names the walk still in flight. For the tentacle\'s own victim only a walk ending in its reach counts."""
    blamed = None
    in_flight = False
    for rec in walks:
        if rec.get("g") != guid or rec["t"] > when:
            continue
        if rec.get("r") == "wait":
            in_flight = in_flight or when - rec["t"] <= window_ms
            continue
        if on_victim and math.dist((rec.get("x", 0), rec.get("y", 0)), spot) > CRUSHER_MELEE_RANGE:
            continue
        blamed = rec
    if blamed and (when - blamed["t"] <= window_ms or in_flight):
        return blamed
    return None


def crusher_alive_spans(trace: Trace, crushers: set) -> dict[int, tuple[int, int]]:
    """First and last snapshot each Crusher was sampled alive."""
    spans: dict[int, list[int]] = {}
    for guid, rows in snapshot_rows(trace, crushers).items():
        alive = [row[0] for row in rows if row[6] > 0]
        if alive:
            spans[guid] = [alive[0], alive[-1]]
    return {guid: (start, end) for guid, (start, end) in spans.items()}


def show_crush_hits(trace: Trace) -> None:
    """Every Crush split by who the tentacle was swinging at. A hit on its own victim is a bot in melee range, which
    walking out would have stopped for non-tanks; a hit on anyone else is the cone, and the angle is the answer."""
    crushers = guids_of_entry(trace, NPC_CRUSHER_TENTACLE)
    hits = [rec for rec in trace.of("dmg") if rec.get("sp") == SPELL_CRUSH_CONE and rec.get("s") in crushers]
    if not hits:
        return

    roster = roster_guids(trace)
    rows = snapshot_rows(trace, crushers | roster)
    walks = [rec for rec in trace.of("move") if rec.get("g") in roster]
    melee_hits = [rec for rec in trace.of("cast")
                  if rec.get("tgt") in crushers and trace.spells.get(rec.get("sp"), "") in MELEE_CLASS_NAMES]

    split = collections.Counter()
    kills = []
    for hit in hits:
        victim = row_before(rows.get(hit.get("d"), []), hit["t"])
        crusher = crush_aim_row(rows.get(hit["s"], []), hit["t"], (victim[2], victim[3])) if victim else \
            row_before(rows.get(hit["s"], []), hit["t"])
        aimed_at = crusher[8] if crusher and len(crusher) > 8 else None
        on_victim = aimed_at == hit.get("d")
        role = trace.role(hit.get("d"))
        split[("victim" if on_victim else "cone", "tank" if role == "tank" else "other")] += 1
        if hit.get("ok", 0) <= 0 or not crusher or not victim:
            continue

        spot = (crusher[2], crusher[3])
        gap = math.dist(spot, (victim[2], victim[3]))
        walked = crush_blame(walks, hit["d"], hit["t"], spot, on_victim)
        swung = [trace.spells.get(rec["sp"], "") for rec in melee_hits
                 if rec.get("s") == hit["d"] and rec["tgt"] == hit["s"] and hit["t"] - 3000 <= rec["t"] <= hit["t"]]
        kills.append((hit["t"], hit["d"], role, gap, on_victim, aimed_at, walked, swung))

    parts = ", ".join(f"{kind} ({who}) {count}" for (kind, who), count in sorted(split.items()))
    print(f"  Crush hits by who the tentacle was swinging at: {parts}")

    # Crush only fires on the tentacle's melee swing, so whoever takes most of it is whoever stands in
    # the reach. Nothing in the fight wants a tank in there: an unoccupied Crusher cannot Crush at all.
    taken: collections.Counter = collections.Counter()
    damage: collections.Counter = collections.Counter()
    for hit in hits:
        taken[hit.get("d")] += 1
        damage[hit.get("d")] += hit.get("a", 0)
    total = sum(damage.values()) or 1
    on_tanks = sum(value for guid, value in damage.items() if trace.role(guid) == "tank")
    print(f"  Crush damage by victim: {sum(damage.values()):,} over {len(hits)} hits,"
          f" {on_tanks * 100.0 / total:.0f}% of it on tanks")
    for guid, count in taken.most_common(6):
        print(f"    {trace.name(guid):14} {trace.role(guid):6} {count:3d} hits {damage[guid]:9,d}")
    for when, guid, role, gap, on_victim, aimed_at, walked, swung in kills:
        how = f"walked in by {walked.get('by', '?')}" if walked else "stood still"
        hit_first = f", hit it first with {', '.join(sorted(set(swung)))}" if swung else ""
        kind = "its victim" if on_victim else f"cone at {trace.name(aimed_at)}"
        print(f"    killed {clock(when):>10} {trace.name(guid):14} {role:6} {gap:4.1f} yd, {kind}, {how}{hit_first}")

    # A cone needs something in the reach to swing at, and a pet there is somebody else's death.
    cones = [aimed_at for _, _, _, _, on_victim, aimed_at, _, _ in kills if not on_victim]
    if cones:
        on_pets = sum(1 for aimed_at in cones if aimed_at in trace.owners)
        print(f"  cone kills aimed at a pet: {on_pets} of {len(cones)}")


def show_crusher_reach(trace: Trace) -> None:
    """Ranged and healers inside a Crusher's melee range. Nothing but a melee hit makes a bot its
    victim, and from there every swing is a Crush on it, so standing in there is the whole risk."""
    crushers = guids_of_entry(trace, NPC_CRUSHER_TENTACLE)
    if not crushers:
        return

    backline = {guid for guid, role in trace.roles.items() if role in ("ranged", "heal")}
    inside: collections.Counter = collections.Counter()
    for snap in trace.of("snap"):
        units = {row[0]: row for row in snap.get("u", [])}
        live = [(row[1], row[2]) for guid, row in units.items() if guid in crushers and row[5] > 0]
        if not live:
            continue
        for guid in backline & units.keys():
            row = units[guid]
            if row[5] > 0 and min(math.dist((row[1], row[2]), spot) for spot in live) <= CRUSHER_MELEE_RANGE:
                inside[guid] += 1

    print(f"  ranged/heal samples inside {CRUSHER_MELEE_RANGE:.0f} yd of a live Crusher: {sum(inside.values())}")
    if inside:
        print("    " + ", ".join(f"{trace.name(guid)} {count}" for guid, count in inside.most_common(6)))

    rows = snapshot_rows(trace, crushers)
    walks_in: collections.Counter = collections.Counter()
    for rec in trace.of("move"):
        if rec.get("g") not in backline:
            continue
        spots = [(row[2], row[3]) for row in (row_before(rows[guid], rec["t"]) for guid in rows)
                 if row and row[6] > 0 and rec["t"] - row[0] < 1000]
        if spots and min(math.dist((rec.get("x", 0), rec.get("y", 0)), spot) for spot in spots) <= CRUSHER_MELEE_RANGE:
            walks_in[rec.get("by", "?")] += 1
    if walks_in:
        print(f"  ranged/heal walks aimed inside it: {dict(walks_in.most_common(6))}")

    swings = collections.Counter(
        (trace.name(rec["s"]), trace.spells.get(rec["sp"], "")) for rec in trace.of("cast")
        if rec.get("tgt") in crushers and rec.get("s") in backline and trace.spells.get(rec.get("sp"), "") in MELEE_CLASS_NAMES)
    if swings:
        print(f"  melee-class hits by ranged/heal on a Crusher: {sum(swings.values())}  "
              + ", ".join(f"{who} {spell} {count}" for (who, spell), count in swings.most_common(6)))


def show_diminish_power(trace: Trace) -> None:
    """How long Diminish Power was up (the aura on the raid), and whether a paladin's Judgement broke it. 64148 on the
    tentacle breaks the channel on any melee-class hit, and every Judgement is melee class, from about 19.5 yd."""
    crushers = guids_of_entry(trace, NPC_CRUSHER_TENTACLE)
    alive = crusher_alive_spans(trace, crushers)
    if not alive:
        return

    end = trace.records[-1].get("t", 0) if trace.records else 0
    open_at: dict[tuple[int, int], int] = {}
    per_crusher: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in sorted((r for r in trace.of("aura") if r.get("sp") == SPELL_DIMINISH_POWER), key=lambda r: r["t"]):
        key = (rec.get("s", 0), rec.get("d", 0))
        if not rec.get("r"):
            open_at.setdefault(key, rec["t"])
        elif key in open_at:
            per_crusher[key[0]].append((open_at.pop(key), rec["t"]))
    for (source, _), start in open_at.items():
        per_crusher[source].append((start, end))
    channels = {guid: merge_spans(spans) for guid, spans in per_crusher.items()}

    up = sum(stop - start for spans in channels.values() for start, stop in merge_spans(spans))
    up_any = sum(stop - start for start, stop in merge_spans([s for spans in channels.values() for s in spans]))
    lived = sum(stop - start for start, stop in alive.values())
    breaks = sum(max(0, len(spans) - 1) for spans in channels.values())
    share = up * 100.0 / lived if lived else 0.0
    print(f"  Diminish Power channel: up {up / 1000:.0f} s of {lived / 1000:.0f} s Crusher-alive ({share:.0f}%),"
          f" on the raid {up_any / 1000:.0f} s, {breaks} breaks")

    paladins = {row["g"] for row in trace.header.get("roster", []) if row.get("c") == CLASS_PALADIN}
    judgements = [rec for rec in trace.of("cast")
                  if rec.get("sp") in JUDGEMENT_SPELLS and rec.get("s") in paladins and rec.get("tgt") in crushers]
    if not judgements:
        print("  no paladin Judgement reached a Crusher")
        return

    mid, broke = 0, 0
    for rec in judgements:
        spans = channels.get(rec["tgt"], [])
        before = rec["t"] - JUDGEMENT_LEAD_MS
        if not any(start <= before < stop for start, stop in spans):
            continue
        mid += 1
        if any(before <= stop <= rec["t"] + JUDGEMENT_BREAK_MS for _, stop in spans):
            broke += 1
    who = collections.Counter(trace.name(rec["s"]) for rec in judgements)
    print(f"  Judgements at a Crusher: {len(judgements)} ({dict(who)}), {mid} while it was channelling,"
          f" {broke} followed by the channel dropping within {JUDGEMENT_BREAK_MS} ms")


def power_break_episodes(spans: dict[int, list[tuple[str, int, int]]]) -> list[tuple[int, int, int, int, set]]:
    out = []
    for tank, track in spans.items():
        current = None
        for text, start, stop in track:
            stage, _, key = text.partition(" ")
            crusher = int(key) if key.isdigit() else None
            if current and (crusher != current[1] or (stage != "out" and "out" in current[4])):
                out.append(tuple(current))
                current = None
            if crusher is None:
                continue
            if current is None:
                current = [tank, crusher, start, stop, {stage}]
            else:
                current[3] = stop
                current[4].add(stage)
        if current:
            out.append(tuple(current))
    return sorted(out, key=lambda episode: episode[2])


def inside_any(windows: list[tuple[int, int]], when: int) -> bool:
    return any(start <= when < stop for start, stop in windows)


def carrier_wait(below: dict[int, list[tuple[int, int]]], stacks: dict[int, list[tuple[int, int]]],
                 when: int) -> int | None:
    began = []
    for guid, windows in stacks.items():
        stack = next((start for start, stop in windows if start <= when < stop), None)
        room = next((start for start, stop in below.get(guid, []) if start <= when < stop), None)
        if stack is not None and room is not None:
            began.append(max(stack, room))
    return when - min(began) if began else None


def show_power_breaks(trace: Trace) -> None:
    end = trace.records[-1].get("t", 0) if trace.records else 0
    episodes = power_break_episodes(holder_spans(trace, "yogg.powerbreak", end))
    if not episodes:
        print("  Diminish Power breaks: no yogg.powerbreak claim")
        return

    below: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for guid, applied, removed in aura_windows(trace, SPELL_ILLUSION_ROOM):
        below[guid].append((applied, removed))
    power = sorted((rec for rec in trace.of("aura") if rec.get("sp") == SPELL_DIMINISH_POWER), key=lambda r: r["t"])
    crushes = [rec for rec in trace.of("dmg") if rec.get("sp") == SPELL_CRUSH_CONE]

    lines, taken, broke_after, caught, waits = [], [], [], 0, []
    for tank, crusher, start, stop, stages in episodes:
        wait = carrier_wait(below, source_windows([rec for rec in power if rec.get("s") == crusher],
                                                  SPELL_DIMINISH_POWER, end), start)
        if wait is not None:
            waits.append(wait / 1000)
        drop = next((rec["t"] for rec in power if rec.get("r") and rec.get("s") == crusher
                     and start <= rec["t"] <= stop and inside_any(below.get(rec.get("d"), []), rec["t"])), None)
        hits = [rec for rec in crushes if rec.get("s") == crusher and rec.get("d") == tank
                and start <= rec["t"] <= stop + POWER_BREAK_CRUSH_AFTER_MS]
        back = {rec.get("d") for rec in power if not rec.get("r") and rec.get("s") == crusher and drop is not None
                and drop < rec["t"] <= stop + POWER_BREAK_RECAST_MS and inside_any(below.get(rec.get("d"), []), rec["t"])}
        taken.append(len(hits))
        caught += bool(back)
        if drop is not None:
            broke_after.append((drop - start) / 1000)
        seen = "/".join(stage for stage in ("walk", "hit", "out") if stage in stages)
        broke = f"broke +{(drop - start) / 1000:4.1f} s" if drop is not None else "never broke "
        waited = f"carried below {wait / 1000:4.1f} s before" if wait is not None else "no carrier below   "
        lines.append(f"    {clock(start):>10}  {trace.name(tank):14} Crusher {crusher % 100000:<6} {seen:13} {waited}"
                     f"  {broke}  Crushes on the tank {len(hits)} ({sum(rec.get('a', 0) for rec in hits):,})"
                     f"  caught below again {len(back)}")

    tanks = collections.Counter(trace.name(tank) for tank, *_ in episodes)
    print(f"  Diminish Power breaks: {len(episodes)} claims ({dict(tanks)}), {len(broke_after)} dropped the channel"
          f" off the team a median {statistics.median(broke_after) if broke_after else 0:.1f} s after the claim")
    if waits:
        print(f"    the first carrier below went down a median {statistics.median(waits):.1f} s before the claim,"
              f" max {max(waits):.1f}")
    print(f"    Crushes on the breaking tank per Crusher: median {statistics.median(taken):.0f}, max {max(taken)},"
          f" total {sum(taken)}; the re-cast caught someone below in {caught} of {len(episodes)}")
    for line in lines:
        print(line)


def closest_approach(start: tuple, end: tuple, point: tuple) -> float:
    """How near the straight walk from start to end passes to point, in 2d."""
    leg_x, leg_y = end[0] - start[0], end[1] - start[1]
    leg_squared = leg_x * leg_x + leg_y * leg_y
    along = 0.0
    if leg_squared > 0:
        along = ((point[0] - start[0]) * leg_x + (point[1] - start[1]) * leg_y) / leg_squared
        along = max(0.0, min(1.0, along))
    return math.dist((start[0] + leg_x * along, start[1] + leg_y * along), point[:2])


def body_launches(rows: list[list]) -> list[list]:
    """The rows, snapshot_rows shaped, on which this unit's flight off the body began: effect motion
    where the sample before was not, within LAUNCH_RADIUS of the body, on the platform."""
    launched = []
    for before, after in zip(rows, rows[1:]):
        if after[10] != EFFECT_MOTION_TYPE or before[10] == EFFECT_MOTION_TYPE:
            continue
        if PLATFORM_Z[0] < before[4] < PLATFORM_Z[1] and math.dist(before[2:4], BODY) < LAUNCH_RADIUS:
            launched.append(after)
    return launched


def show_launches(trace: Trace) -> None:
    """Who the body threw, and what walked them in. 64020 deals no damage, so a launch shows only in movement. Blame
    goes to the last walk issued before the throw whose line crossed the ring, not the dodge walk back out."""
    roster = roster_guids(trace)
    rows = snapshot_rows(trace, roster)
    spans = phase_spans(trace)
    walks: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("g") in roster and rec.get("ok") == 1:
            walks[rec["g"]].append(rec)

    launches = []
    for guid, own in rows.items():
        stamps = [row[0] for row in own]
        for row in body_launches(own):
            blame = "nothing walked it in"
            for rec in reversed(walks[guid]):
                if rec["t"] > row[0]:
                    continue
                if row[0] - rec["t"] > LAUNCH_BLAME_MS:
                    break
                index = bisect.bisect_right(stamps, rec["t"])
                if not index:
                    break
                origin = own[index - 1]
                if closest_approach(origin[2:4], (rec.get("x", 0), rec.get("y", 0)), BODY) < KNOCKBACK_RADIUS:
                    blame = rec.get("by", "?")
                    break
            phase = next((phase for phase, first, last in spans if first <= row[0] < last), 0)
            launches.append((row[0], guid, phase, blame))

    if not launches:
        print("  nothing was thrown by the body ring")
        return

    per_phase = collections.Counter(phase for _, _, phase, _ in launches)
    print(f"  thrown by the body ring: {len(launches)}"
          f" ({', '.join(f'{PHASE_NAMES.get(phase, phase)} {count}' for phase, count in sorted(per_phase.items()))})")
    for phase in sorted(per_phase):
        mine = [entry for entry in launches if entry[2] == phase]
        blamed = collections.Counter(entry[3] for entry in mine)
        bots = collections.Counter(trace.name(entry[1]) for entry in mine)
        label = PHASE_NAMES.get(phase, phase)
        print(f"    {label} walked in by: {', '.join(f'{by} {n}' for by, n in blamed.most_common())}")
        print(f"    {label} per bot     : {', '.join(f'{name} {n}' for name, n in bots.most_common())}")
    for when, guid, _, by in sorted(launches)[:10]:
        print(f"    {clock(when):>10} {trace.name(guid):14} {trace.role(guid):6} walked in by {by}")


def show_crush_melee(trace: Trace) -> None:
    """What stood inside a Crusher's melee range. Crush is a 100% proc on its white swing and UpdateAI will not swing at
    a victim out of range, so whatever is in there fires every cone the raid eats, a pet included."""
    crushers = guids_of_entry(trace, NPC_CRUSHER_TENTACLE)
    if not crushers:
        return

    roster = roster_guids(trace)
    closest: dict[int, float] = {}
    for snap in trace.of("snap"):
        spots = {row[0]: (row[1], row[2], row[5]) for row in snap.get("u", [])}
        live = [spot for guid, spot in spots.items() if guid in crushers and spot[2] > 0]
        if not live:
            continue
        for guid, spot in spots.items():
            if guid not in roster and guid not in trace.owners:
                continue
            gap = min(math.dist((spot[0], spot[1]), (other[0], other[1])) for other in live)
            closest[guid] = min(closest.get(guid, gap), gap)

    inside = sorted((gap, guid) for guid, gap in closest.items() if gap <= CRUSHER_MELEE_RANGE)
    if not inside:
        print(f"  nothing came inside {CRUSHER_MELEE_RANGE:.0f} yd of a Crusher")
        return

    # Standing there is half of it; being pointed at it is what keeps a pet coming back, since PetAI
    # re-picks from its own attacker and its owner's victim the moment it has no target of its own.
    aimed: dict[int, int] = collections.Counter()
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if len(row) > 7 and row[7] in crushers and row[0] in trace.owners:
                aimed[row[0]] += 1

    print(f"  inside {CRUSHER_MELEE_RANGE:.0f} yd of a Crusher ({len(inside)}):")
    for gap, guid in inside[:8]:
        kind = trace.role(guid) if guid in roster else "pet"
        print(f"    {trace.name(guid):28} {kind:6} {gap:5.1f} yd")

    if aimed:
        print("  pets with a Crusher targeted:")
        for guid, count in aimed.most_common(6):
            print(f"    {trace.name(guid):28} {count:5} samples")


# Sanity cost of each source on a 25-man bar (spell_yogg_saron_sanity_reduce). Induce Madness is absent:
# it leaves no damage or aura row but the Insane aura, and takes the whole bar.
SANITY_COSTS = {65301: 12, 63830: 3, 63881: 3, 63803: 2, 64168: 2, 64164: 4}
SANITY_NAMES = {65301: "Psychosis", 63830: "Malady of the Mind", 63881: "Malady trigger",
                63803: "Brain Link", 64168: "Lunatic Gaze (skull)", 64164: "Lunatic Gaze (Yogg)"}


def show_sanity_sources(trace: Trace) -> None:
    """Where the Sanity went, reconstructed from the spells that take it. Deduplicated on
    (time, spell, target) because one landed hit can leave both a dmg and an aura row."""
    roster = roster_guids(trace)
    lost: dict[int, int] = collections.Counter()
    seen: set[tuple[int, int, int]] = set()
    for rec in trace.of("dmg", "aura"):
        spell, victim = rec.get("sp"), rec.get("d")
        if spell not in SANITY_COSTS or victim not in roster:
            continue
        if rec.get("e") == "aura" and rec.get("r"):
            continue
        key = (rec["t"], spell, victim)
        if key in seen:
            continue
        seen.add(key)
        lost[spell] += SANITY_COSTS[spell]

    charmed, _, caught, _ = madness_split(trace)
    madness = len(caught) * 100

    total = sum(lost.values()) + madness
    if not total:
        return

    print("  where it went:")
    rows = [("Induce Madness", madness)] if madness else []
    rows += [(SANITY_NAMES[spell], stacks) for spell, stacks in lost.items()]
    for label, stacks in sorted(rows, key=lambda row: -row[1]):
        print(f"    {label:22} {stacks:5}  {stacks * 100.0 / total:4.1f}%")
    print(f"    {'total':22} {total:5}")
    if charmed:
        drained = len(charmed) - len(caught)
        print(f"    Insane: {len(caught)} caught below by Induce Madness (100 each), {drained} drained to 0")


def show_sanity(trace: Trace) -> None:
    print("SANITY")
    rows = [rec for rec in trace.of("aura") if rec.get("sp") == SPELL_SANITY]
    if not rows:
        print("  no 63050 rows - Sanity is seeded once at the pull and never re-applied,"
              " so an empty read here means the pull never started")
        return

    low: dict[int, int] = {}
    for rec in rows:
        # A removal row carries no stack count. Counting it as zero reads every bot as Insane.
        if rec.get("r"):
            continue
        guid, stacks = rec.get("d", 0), rec.get("st", 0)
        low[guid] = min(low.get(guid, stacks), stacks)

    for guid in sorted(low, key=lambda g: low[g]):
        print(f"  {trace.name(guid):18} {trace.role(guid):7} low {low[guid]:3}")

    insane = [guid for guid, stacks in low.items() if stacks <= 0]
    if insane:
        print(f"  went Insane: {', '.join(trace.name(g) for g in insane)}")

    show_sanity_trips(trace, rows)
    show_sanity_sources(trace)
    show_res_into_insane(trace)


def show_sanity_trips(trace: Trace, rows: list[dict]) -> None:
    """Each bot's trips below as Sanity going down > lowest, then what it got back before the next one,
    plus who sat a wave out under the brain team's floor."""
    series: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in rows:
        if not rec.get("r") and rec.get("st") is not None:
            series[rec.get("d", 0)].append((rec["t"], rec["st"]))

    heights = snapshot_rows(trace, set(series))
    lines = []
    for guid, track in heights.items():
        trips = sanity_trips([(row[0], row[4]) for row in track], series[guid], BRAIN_LEVEL_Z)
        if not trips:
            continue
        parts = []
        for index, (down, up, at_down, low, at_up) in enumerate(trips):
            part = f"{at_down}>{low}"
            nxt = trips[index + 1][0] if index + 1 < len(trips) else None
            if nxt is not None and at_up is not None:
                peak = max([stacks for t, stacks in series[guid] if up <= t <= nxt] + [at_up])
                if peak > at_up:
                    part += f" +{peak - at_up}"
            parts.append(part)
        lines.append((trips[0][0], f"    {trace.name(guid):14} {trace.role(guid):6} {', '.join(parts)}"))

    if lines:
        print("  trips below, Sanity down > lowest, then what came back before the next:")
        for _, line in sorted(lines):
            print(line)

    benched = collections.Counter(trace.name(rec.get("g", 0)) for rec in notes(trace, "yogg.benched")
                                  if rec.get("txt") == "1")
    if benched:
        print(f"  benched under the brain team floor: {dict(benched)}")


def show_res_into_insane(trace: Trace) -> None:
    """Rebirths spent on a corpse that died without Sanity, which the Voice charms again on its feet."""
    rebirth = {spell for spell, name in trace.spells.items() if name == "Rebirth"}
    casts = [(rec["t"], rec.get("s", 0), rec.get("tgt", 0)) for rec in trace.of("cast") if rec.get("sp") in rebirth]
    if not casts:
        return
    deaths = sorted((rec["t"], rec.get("g", 0), any(aura[0] == SPELL_SANITY for aura in rec.get("auras", [])))
                    for rec in death_records(trace))
    insane = sorted((rec["t"], rec.get("d", 0)) for rec in trace.of("aura")
                    if rec.get("sp") == SPELL_INSANE and not rec.get("r"))
    wasted = res_into_insane(casts, deaths, insane)
    print(f"  Rebirth: {len(casts)} cast, {len(wasted)} on a corpse with no Sanity")
    for when, caster, target, again in wasted:
        tail = f", Insane again {again:.1f} s later" if again is not None else ""
        print(f"    {clock(when)} {trace.name(caster)} -> {trace.name(target)}{tail}")


def show_threat(trace: Trace) -> None:
    """Who the Guardians were beating on, and what the raid spent changing that. One tank's taunt budget is about one
    cast per Guardian death and each has its own threat table: was it spent where the death spot decides the phase?"""
    print("THREAT")
    spans = phase_spans(trace)
    p1_end = phase1_end(spans)
    if p1_end is None:
        print("  no phase 1 in this trace")
        return

    guardians = guids_of_entry(trace, NPC_GUARDIAN)
    roster = roster_guids(trace)
    tanks = {guid for guid in roster if trace.role(guid) == "tank"}

    held, _ = threat_share(trace, guardians, lambda when: 0 <= when <= p1_end)
    if sum(held.values()):
        show_share(held, "Guardian time on target")
    else:
        print("  no live Guardian was ever sampled with a target")

    split = focus_split(trace, guardians, roster, p1_end)
    if split:
        print(f"  bot non-tanks on one Guardian: {split[0]:4.1f}%   on two or more: {split[1]:4.1f}%"
              f"   (of the time any of them was on one)")

    show_stack_turns(trace, guardians, roster, tanks, p1_end)
    show_held_on_tanks(trace, guardians, tanks, p1_end)

    show_tank_engagement(trace, p1_end, tanks)
    show_taunt_attempts(trace, p1_end, tanks)

    redirects = [rec for rec in trace.of("cast")
                 if rec.get("sp") in REDIRECT_SPELLS and 0 <= rec["t"] <= p1_end]
    if redirects:
        print(f"\n  redirects: {len(redirects)}")
        for rec in redirects:
            target = rec.get("tgt", 0)
            role = trace.role(target) if target in roster else "?"
            print(f"    {clock(rec['t']):>9}  {REDIRECT_SPELLS[rec['sp']]:<20}"
                  f" {trace.name(rec.get('s', 0)):<14} -> {trace.name(target)} ({role})")

    # A taunt is only worth its cooldown if it lands on the Guardian the raid is killing, which is the
    # lowest-health one. Ranking it against the living Guardians is the whole measurement.
    taunts = [rec for rec in trace.of("cast")
              if rec.get("sp") in TAUNT_SPELLS and 0 <= rec["t"] <= p1_end
              and rec.get("s") in roster]
    if not taunts:
        print("\n  no single-target taunt was cast in phase 1")
        return

    frames = [snap for snap in trace.of("snap") if 0 <= snap["t"] <= p1_end]

    print(f"\n  taunts: {len(taunts)}   (rank 1 = the lowest-health Guardian, the one the raid is on)")
    on_focus = 0
    for rec in taunts:
        target = rec.get("tgt", 0)
        snap = min(frames, key=lambda s: abs(s["t"] - rec["t"])) if frames else None
        live = sorted((row[5], row[0]) for row in (snap.get("u", []) if snap else [])
                      if row[0] in guardians and row[5] > 0)
        rank = next((i + 1 for i, (_, guid) in enumerate(live) if guid == target), 0)
        if rank == 1:
            on_focus += 1
        where = position_at(trace, target, rec["t"])
        radius = f"{math.dist(where, BODY):5.1f}" if where else "    ?"
        print(f"    {clock(rec['t']):>9}  {TAUNT_SPELLS[rec['sp']]:<18}"
              f" rank {rank or '?'}/{len(live):<2}  target {radius} yd out")
    print(f"    landed on the focus Guardian: {on_focus} of {len(taunts)}")


def stack_turns(rows: list[tuple[int, int, int, float]], tanks: set, reach: float) -> list[tuple[int, int, int]]:
    last: dict[int, int] = {}
    turns = []
    for when, guardian, target, far in rows:
        if not target:
            continue
        if last.get(guardian) in tanks and target not in tanks and far <= reach:
            turns.append((when, guardian, target))
        last[guardian] = target
    return turns


def show_stack_turns(trace: Trace, guardians: set, roster: set, tanks: set, p1_end: int) -> None:
    rows = [(snap["t"], row[0], row[7], math.dist((row[1], row[2]), BODY))
            for snap in trace.of("snap") if 0 <= snap["t"] <= p1_end
            for row in snap.get("u", []) if row[0] in guardians and len(row) > 7 and row[5] > 0]
    turns = stack_turns(rows, tanks, P1_AOE_HOLD_RADIUS)
    classes = {member["g"]: member.get("c") for member in trace.header.get("roster", [])}
    by = collections.Counter()
    for _, _, target in turns:
        owner = target if target in roster else trace.owners.get(target)
        pet = "" if target in roster else " pet"
        by[f"{CLASS_NAMES.get(classes.get(owner), '?')}{pet}"] += 1
    minutes = p1_end / 60000 or 1
    print(f"  Guardians within {P1_AOE_HOLD_RADIUS:.0f} yd of the middle turning off a tank: {len(turns)}"
          f" ({len(turns) / minutes:.1f}/min)" + (f"  {dict(by.most_common(5))}" if by else ""))


def show_held_on_tanks(trace: Trace, guardians: set, tanks: set, p1_end: int) -> None:
    died = sorted(rec["t"] for rec in trace.of("cast")
                  if rec.get("sp") == SPELL_SHADOW_NOVA_SARA and rec["t"] <= p1_end)
    bots = {guid for guid in tanks if guid not in trace.humans}
    samples = []
    for snap in trace.of("snap"):
        if not 0 <= snap["t"] <= p1_end:
            continue
        index = bisect.bisect_left(died, snap["t"])
        gap_running = index > 0 and snap["t"] - died[index - 1] < NOVA_GAP_MS
        rows = snap.get("u", [])
        here = [(row[0], row[1], row[2], row[5]) for row in rows if row[0] in guardians and row[5] > 0]
        on = {row[7] for row in rows if row[0] in bots and row[5] > 0 and len(row) > 7}
        held = held_rows(here, gap_running)
        samples.extend((guid, snap["t"], hp, guid in on) for guid, _, _, hp in here if guid in held)
    leak = held_leak(samples)
    left = [rec for rec in notes(trace, "yogg.p1leave") if rec["t"] <= p1_end]
    print(f"  held low Guardians (gap or lower neighbour) as a bot tank's target: {leak[True][1]:.1f} s at"
          f" {leak[True][0]:.1f}%/s, as nobody's {leak[False][1]:.1f} s at {leak[False][0]:.1f}%/s;"
          f"  yogg.p1leave {len(left)}")


def stalled_damage(samples: list[tuple[int, int, int]]) -> tuple[int, int]:
    """Longest and total ms over (t, dealt, moving) where `dealt` never changed while `moving` was set: a bot walked
    every tick never stands still to swing."""
    longest = total = run = 0
    previous: tuple[int, int] | None = None
    for when, dealt, moving in samples:
        if previous is not None and dealt == previous[1] and moving:
            run += when - previous[0]
        else:
            longest = max(longest, run)
            total += run
            run = 0
        previous = (when, dealt)

    return max(longest, run), total + run


def move_tug(rows: list[tuple[int, str]]) -> list[tuple[str, str, int]]:
    """Issuer pairs that took turns, and each pair's reversals over (t, issuer): one issuer's move, another's, the
    first's again, a bot pulled two ways instead of walked once."""
    counts: collections.Counter = collections.Counter()
    for first, second, third in zip(rows, rows[1:], rows[2:]):
        if first[1] != second[1] and first[1] == third[1]:
            counts[tuple(sorted((first[1], second[1])))] += 1

    return [(pair[0], pair[1], count) for pair, count in counts.most_common()]


def show_tank_engagement(trace: Trace, p1_end: int, tanks: set) -> None:
    """Whether a phase 1 tank ever stood still long enough to swing. Nothing gives a tank a target of its own (the dps
    resolver stands down, the generic picker keeps the selection), so a stale one has it walking at it."""
    for guid, samples in snapshot_rows(trace, tanks).items():
        inside = [(row[0], row[12], row[9]) for row in samples if 0 <= row[0] <= p1_end]
        if len(inside) < 2:
            continue

        longest, total = stalled_damage(inside)
        span = inside[-1][0] - inside[0][0] or 1
        print(f"\n  {trace.name(guid)}: damage frozen while moving for {total / 1000:5.1f} s of"
              f" {span / 1000:5.1f} ({100.0 * total / span:3.0f}%),"
              f" longest stretch {longest / 1000:5.1f} s")

        moves = [(rec["t"], rec.get("by") or "?") for rec in trace.of("move")
                 if rec.get("g") == guid and rec.get("ok") and 0 <= rec["t"] <= p1_end]
        for first, second, count in move_tug(moves)[:3]:
            print(f"    pulled both ways {count:3d} times: {first} against {second}")


def show_taunt_attempts(trace: Trace, p1_end: int, tanks: set) -> None:
    """The taunts that never left the gun, which cast rows cannot show. The pick has no range test, all four taunts
    reach 30 yd, and CastSpell selects before validating range, so the tank holds what it could not reach."""
    attempts = [rec for rec in trace.of("act")
                if rec.get("a") in TAUNT_ACTIONS and rec.get("g") in tanks and 0 <= rec["t"] <= p1_end]
    if not attempts:
        return

    rows = snapshot_rows(trace, tanks)
    failed = out_of_reach = 0
    print(f"\n  taunt attempts: {len(attempts)}   (over {TAUNT_RANGE:.0f} yd the cast cannot land)")
    for rec in attempts:
        if rec.get("vd") != "OK":
            failed += 1

        aim = taunt_aim(trace, rows.get(rec["g"], []), rec["t"])
        reach = "?" if aim is None else f"{aim[1]:5.1f} yd"
        if aim and aim[1] > TAUNT_RANGE:
            out_of_reach += 1

        print(f"    {clock(rec['t']):>9}  {rec['a']:<18} {rec.get('vd', '?'):<10}"
              f" aimed {reach} away" + (f" at {trace.name(aim[0])}" if aim else ""))
    print(f"    failed: {failed} of {len(attempts)}, of which out of reach: {out_of_reach}")


def taunt_aim(trace: Trace, rows: list[list], when: int) -> tuple[int, float] | None:
    """What a taunt attempt was aimed at and how far off it was, from the tank's first snapshot at or
    after it: the selection is already set by then, whether the cast went out or not."""
    after = next((row for row in rows if row[0] >= when), None)
    if not after or not after[8]:
        return None

    spot = position_at(trace, after[8], after[0])
    return (after[8], math.dist((after[2], after[3]), spot)) if spot else None


def focus_split(trace: Trace, guardians: set, roster: set, p1_end: int) -> tuple[float, float] | None:
    """Share of phase 1 the bot non-tanks spent on one live Guardian against two or more, weighted by the gap to the
    next snapshot. Two at once brings a pair down in lockstep. Humans are left out: nothing picks their target."""
    frames = [snap for snap in trace.of("snap") if 0 <= snap["t"] <= p1_end]
    one = many = 0
    for snap, following in zip(frames, frames[1:]):
        rows = snap.get("u", [])
        live = {row[0] for row in rows if row[0] in guardians and row[5] > 0}
        targets = {row[7] for row in rows
                   if row[0] in roster and row[0] not in trace.humans and len(row) > 7
                   and trace.role(row[0]) != "tank" and row[7] in live}
        span = following["t"] - snap["t"]
        if len(targets) == 1:
            one += span
        elif len(targets) > 1:
            many += span

    total = one + many
    return (one * 100.0 / total, many * 100.0 / total) if total else None


def separation(origin: tuple, first: tuple, second: tuple) -> float:
    """Degrees between two points as seen from origin, 0 to 180, on the ground plane."""
    one = math.atan2(first[1] - origin[1], first[0] - origin[0])
    two = math.atan2(second[1] - origin[1], second[0] - origin[0])
    gap = abs(one - two) % (2 * math.pi)
    return math.degrees(min(gap, 2 * math.pi - gap))


def facing_away(orientation: float, origin: tuple, source: tuple) -> bool:
    """Whether a unit at origin facing orientation has source outside its front 180 degrees, which is
    all Lunatic Gaze tests (HasInArc(M_PI, caster) on the victim)."""
    bearing = math.atan2(source[1] - origin[1], source[0] - origin[0])
    gap = abs(orientation - bearing) % (2 * math.pi)
    return min(gap, 2 * math.pi - gap) > math.pi / 2


def target_kind(target: int, entry: int | None) -> str:
    """What a snapshot's target column points at, in phase 3 terms."""
    if not target:
        return "none"
    if entry == NPC_IMMORTAL_GUARDIAN:
        return "guardian"
    if entry in (NPC_CRUSHER_TENTACLE, NPC_CONSTRICTOR_TENTACLE, NPC_CORRUPTOR_TENTACLE):
        return "tentacle"
    return "yogg" if entry == NPC_YOGG_SARON else "other"


def phase3_taunt_aim(caster: int, aim: str, victim: int | None, tanks: set) -> str:
    """What a tank's phase 3 taunt went on, from `target_kind` of its target and that Guardian's victim just before:
    a rooted `tentacle`, a Guardian already on the caster (`own`) or on `another tank`, a `loose` one, else `other`."""
    if aim != "guardian":
        return "tentacle" if aim == "tentacle" else "other"
    if victim == caster:
        return "own"
    return "another tank" if victim in tanks else "loose"


def first_off_tank(rows: list[list], tanks: set) -> list | None:
    """The first snapshot_rows row on which this Guardian had a victim that was not a tank."""
    return next((row for row in rows if row[8] and row[8] not in tanks), None)


def taunts_run_short(taunts: list[tuple[int, int, int]], rows: dict[int, list[list]], tanks: set,
                     hits: list[tuple[int, int, int]], deaths: list[tuple[int, int]]) -> tuple[int, int, int, int]:
    short = chained = swung = died = 0
    for when, caster, aim in taunts:
        fade = when + TAUNT_FADE_MS
        guardian = row_before(rows.get(aim, []), fade - TAUNT_FADE_LOOK_MS)
        tank = row_before(rows.get(caster, []), fade - TAUNT_FADE_LOOK_MS)
        if not guardian or not tank or guardian[0] <= when or guardian[8] not in tanks:
            continue
        if math.dist(guardian[2:4], tank[2:4]) <= TAUNT_SHORT_YD:
            continue
        short += 1
        chained += any(other != caster and other in tanks and target == aim and when < at <= fade
                       for at, other, target in taunts)
        hit = next(((at, victim) for at, source, victim in hits
                    if source == aim and fade - TAUNT_FADE_LOOK_MS <= at <= fade + TAUNT_FADE_HIT_MS
                    and victim not in tanks), None)
        if hit:
            swung += 1
            died += any(guid == hit[1] and 0 <= at - hit[0] <= DEATH_AFTER_HIT_MS for at, guid in deaths)
    return short, chained, swung, died


def fresh_on_raider(rows: list[list], tanks: set, raiders: set, stop: int) -> tuple[int, bool]:
    on = 0
    for row, after in zip(rows, rows[1:] + [None]):
        if row[0] >= stop:
            break
        if row[8] in tanks:
            return on, True
        if row[8] in raiders and after:
            on += min(after[0], stop) - row[0]
    return on, False


def shed_openings(start: int, holder: int, rows: dict[int, list[list]], guardians: set, raiders: set, ready,
                  window_ms: int = SWAP_SHED_MS, line: float = SWAP_TAKER_PCT) -> dict[int, int]:
    out = {}
    own = rows.get(holder, [])
    for guid in guardians:
        for row in rows.get(guid, []):
            if not start <= row[0] <= start + window_ms or row[8] not in raiders:
                continue
            mine = row_before(own, row[0])
            if mine and mine[6] > 0 and mine[6] >= line and ready(row[0], row, mine):
                out[guid] = row[0]
                break
    return out


def return_wait(released: int, waits: list[int], return_ms: int = BEACON_RETURN_MS) -> int | None:
    return next((at for at in waits if released <= at <= released + return_ms), None)


def return_end(released: int, waits: list[int], return_ms: int = BEACON_RETURN_MS,
               wait_ms: int = RETURN_WAIT_MS) -> int:
    wait = return_wait(released, waits, return_ms)
    return released + return_ms if wait is None else max(released + return_ms, wait + wait_ms + return_ms)


def drag_spans(drag_notes: list[dict], taunts: list[tuple[int, int, int]], cap_ms: int = DRAG_CLAIM_CAP_MS,
               return_ms: int = BEACON_RETURN_MS,
               waits: dict[int, list[int]] | None = None) -> dict[int, list[tuple[int, int]]]:
    out: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for index, rec in enumerate(drag_notes):
        if rec.get("txt") != "claim":
            continue
        dragger, began = rec.get("g"), rec["t"]
        aim = next((aim for when, caster, aim in taunts
                    if caster == dragger and -DRAG_TAUNT_MATCH_MS <= when - began <= DRAG_TAUNT_MATCH_MS), None)
        if aim is None:
            continue
        follow = next((later for later in drag_notes[index + 1:]
                       if later.get("g") == dragger and later.get("txt") in ("claim", "release", "missed")), None)
        end = began + cap_ms if follow is None else follow["t"] + (return_ms if follow.get("txt") == "release" else 0)
        end = min(end, began + cap_ms + return_ms)
        if follow is not None and follow.get("txt") == "release" and waits:
            if return_wait(follow["t"], waits.get(dragger, []), return_ms) is not None:
                end = max(end, return_end(follow["t"], waits[dragger], return_ms))
        out[aim].append((began, end))
    return out


def stasis_release(rows: list[list], tanks: set, owners: dict[int, int]) -> tuple[int, int] | None:
    if len(rows) < 3 or rows[0][8]:
        return None
    first = next((row for row in rows if row[8]), None)
    if not first or first[0] - rows[0][0] >= STASIS_RELEASE_MS or owners.get(first[8], first[8]) in tanks:
        return None
    return first[0], first[8]


def killed_by_fresh(deaths: list[tuple[int, int, int]], rows: dict[int, list[list]], tanks: set,
                    stop: int) -> list[tuple[int, int, int]]:
    return [(when, victim, killer) for when, victim, killer in deaths
            if when <= stop and victim not in tanks and killer in rows
            and not any(row[8] in tanks for row in rows[killer] if row[0] <= when)]


def return_taunt_times(taunts: list[tuple[int, int]], rows: dict[int, list[list]],
                       releases: list[tuple[int, int]], return_ms: int = BEACON_RETURN_MS,
                       waits: dict[int, list[int]] | None = None) -> list[int]:
    out = []
    for when, guardian in taunts:
        before = row_before(rows.get(guardian, []), when)
        if before and any(dragger == before[8] and at <= when <= return_end(at, (waits or {}).get(dragger, []),
                                                                             return_ms)
                          for at, dragger in releases):
            out.append(when)
    return out


def held_returns(waits: list[tuple[int, int]], taunts: list[tuple[int, int]], rows: dict[int, list[list]],
                 deaths: list[tuple[int, int, int]], wait_ms: int = RETURN_WAIT_MS,
                 return_ms: int = BEACON_RETURN_MS) -> list[tuple[int | None, bool]]:
    out = []
    for at, dragger in waits:
        end = at + wait_ms + return_ms
        taken = next((when for when, guardian in sorted(taunts) if at <= when <= end
                      and (before := row_before(rows.get(guardian, []), when)) and before[8] == dragger), None)
        died = any(victim == dragger and at <= when <= (end if taken is None else taken) for when, victim, _ in deaths)
        out.append((None if taken is None else taken - at, died))
    return out


def spawns_at_returns(born: dict[int, int], returns: list[int], deaths: list[tuple[int, int, int]],
                      stop: int) -> tuple[tuple[int, int, int], tuple[int, int, int]]:
    counts = {True: [0, 0, 0], False: [0, 0, 0]}
    for guid, at in born.items():
        wake = at + STASIS_MS
        if wake > stop:
            continue
        overlap = any(RETURN_WAKE_MS[0] <= when - wake <= RETURN_WAKE_MS[1] for when in returns)
        kills = sum(1 for when, _, killer in deaths if killer == guid and at <= when <= min(stop, at + FRESH_KILL_MS))
        counts[overlap][0] += 1
        counts[overlap][1] += bool(kills)
        counts[overlap][2] += kills
    near, rest = counts[True], counts[False]
    return (near[0], near[1], near[2]), (rest[0], rest[1], rest[2])


def draggers_killed(releases: list[tuple[int, int]], deaths: list[tuple[int, int, int]], guardians: set,
                    stop: int, look_ms: int = FRESH_KILL_MS) -> int:
    return sum(1 for at, dragger in releases
               if any(victim == dragger and killer in guardians and at <= when <= min(stop, at + look_ms)
                      for when, victim, killer in deaths))


def taunt_takeovers(rows: dict[int, list[list]], taunts: dict[int, list[int]], hits: dict[int, list[int]],
                    tanks: set, raiders: set, deaths: list[tuple[int, int, int]],
                    stop: int) -> tuple[int, int, int, int]:
    flips = hit = killed_hit = killed_clean = 0
    for guardian, own in rows.items():
        for before, row in zip(own, own[1:]):
            if row[0] > stop:
                break
            if before[8] not in tanks or row[8] not in raiders:
                continue
            taunt = max((when for when in taunts.get(guardian, []) if row[0] - TAKEOVER_TAUNT_MS <= when <= row[0]),
                        default=None)
            if taunt is None:
                continue
            flips += 1
            struck = any(taunt <= when <= row[0] for when in hits.get(guardian, []))
            hit += struck
            kills = sum(1 for when, victim, killer in deaths if killer == guardian and victim in raiders
                        and TAKEOVER_KILL_MS[0] <= when - row[0] <= TAKEOVER_KILL_MS[1])
            if struck:
                killed_hit += kills
            else:
                killed_clean += kills
    return flips, hit, killed_hit, killed_clean


def deferred_tank_deaths(defers: list[tuple[int, str, int]], tank_deaths: list[tuple[int, str]],
                         look_ms: int = SWAP_DEFER_LOOK_MS) -> list[tuple[int, str, int, int]]:
    out = []
    for when, name in tank_deaths:
        last = [(at, pct) for at, holder, pct in defers if holder == name and 0 <= when - at <= look_ms]
        if last:
            out.append((when, name, *last[-1]))
    return out


def cooling_since(casts: list[int], resets: list[int], when: int, cooldown_ms: int) -> bool:
    index = bisect.bisect_right(casts, when)
    if not index or when - casts[index - 1] >= cooldown_ms:
        return False
    after = bisect.bisect_right(resets, casts[index - 1])
    return after == len(resets) or resets[after] > when


def taunts_cooling(casts: dict[int, list[int]], kit: dict[int, int], when: int,
                   resets: dict[int, list[int]] | None = None) -> bool:
    return bool(kit) and all(cooling_since(casts.get(spell, []), (resets or {}).get(spell, []), when, cooldown)
                             for spell, cooldown in kit.items())


def damage_band(entry: int | None, hp: float | None, in_gaze: bool) -> str:
    """Which phase 3 bucket a hit landed in, by its target's entry and health just before: Guardians over the floor,
    between Weakened and the floor (in a gaze or not), Weakened, Yogg, leftover tentacles."""
    if entry == NPC_YOGG_SARON:
        return "yogg"
    if entry in TENTACLE_NAMES:
        return "tentacle"
    if entry == NPC_IMMORTAL_GUARDIAN:
        if hp is None:
            return "guardian ?"
        if hp > GUARDIAN_FLOOR_PCT:
            return "over 30"
        if hp > GUARDIAN_WEAKENED_PCT:
            return "10-30 gaze" if in_gaze else "10-30"
        return "weakened"
    return "other"


def roar_verdict(pressed: bool, silenced: int) -> str:
    """'covered' when Aura Mastery went out and nobody was silenced, 'partial' when raiders were
    silenced anyway, 'uncovered' with no press."""
    if not pressed:
        return "uncovered"
    return "covered" if silenced == 0 else "partial"


def brain_hold_window(rows: list[tuple[int, str]]) -> tuple[int, int | None, str] | None:
    """(held from, let go at, why) over one Induce Madness window\'s `yogg.brainhold` notes, every bot\'s, or None if
    nobody held. Held is the first hold or dots; let go is the first finish or clear after it, else None and "never"."""
    held = next((when for when, txt in rows if txt in ("hold", "dots")), None)
    if held is None:
        return None
    for when, txt in rows:
        if when >= held and txt in ("finish", "clear"):
            return held, when, txt
    return held, None, "never"


def taunt_outcome(rows: list[list], when: int, caster: int, spans: list[tuple[int, int]] | None = None,
                  check_ms: int = BEACON_TAUNT_CHECK_MS) -> str:
    """How a drag taunt at `when` read `check_ms` later: `took` if the Guardian's victim (row[8]) was the caster,
    `didn't take` otherwise, `-` with no fresh row, `channelling` inside a Drain Life span begun before the taunt."""
    check = when + check_ms
    if any(first <= when + BEACON_TAUNT_LAND_MS and check <= last for first, last in spans or ()):
        return "channelling"
    index = bisect.bisect_left([row[0] for row in rows], check)
    if index >= len(rows) or rows[index][0] - check > TAUNT_ROW_SLACK_MS:
        return "-"
    return "took" if rows[index][8] == caster else "didn't take"


def missed_verdicts(missed: list[tuple[int, int]], taunts: list[tuple[int, int, int, int]],
                    swings: list[tuple[int, int, int]], channels: list[tuple[int, int, int]],
                    look_ms: int = MISSED_SWING_LOOK_MS, end_ms: int = MISSED_CHANNEL_END_MS) -> tuple[int, int, int]:
    """The drag code's `missed` verdicts as (ms, dragger), each read against the dragger's last drag taunt in the
    MISSED_TAUNT_LOOK_MS before it, from taunts as (ms, caster, spell, Guardian): (verdicts, those whose Guardian swung
    at the dragger within `look_ms` after, so the taunt had taken, those within `end_ms` of that Guardian's Drain Life
    ending). Swings are (ms, Guardian, victim); channels come from drain_life_channels."""
    total = swung = ended = 0
    for when, dragger in missed:
        total += 1
        aim = max(((at, guardian) for at, caster, _, guardian in taunts
                   if caster == dragger and when - MISSED_TAUNT_LOOK_MS <= at <= when), default=None)
        if aim is None:
            continue
        guardian = aim[1]
        swung += any(source == guardian and victim == dragger and when <= at <= when + look_ms
                     for at, source, victim in swings)
        ended += any(caster == guardian and abs(began + ms - when) <= end_ms for began, caster, ms in channels)
    return total, swung, ended


def dragger_deaths(taunts: list[tuple[int, int, str]], heals: list[int], died_at: dict[int, list[int]],
                   pressed: dict[int, list[int]], struck_at: dict[int, list[int]] | None = None,
                   look_ms: int = DRAG_DEATH_LOOK_MS) -> tuple[int, int, int, int, int, int, int]:
    total = dead = shots = shot_dead = covered = cooling = struck = 0
    for when, dragger, kind in taunts:
        heal = next((at for at in sorted(heals) if when <= at <= when + look_ms), None)
        if heal is None:
            continue
        total += 1
        died = any(when <= at <= heal + DRAG_DEATH_SLACK_MS for at in died_at.get(dragger, ()))
        dead += died
        if kind == "shot":
            shots += 1
            shot_dead += died
            press = min((at for at in pressed.get(dragger, ()) if when <= at <= heal), default=None)
            covered += press is not None
            cooling += any(when - DETERRENCE_COOLDOWN_MS < at < when for at in pressed.get(dragger, ()))
            struck += press is not None and any(when <= at < press for at in (struck_at or {}).get(dragger, ()))
    return total, dead, shots, shot_dead, covered, cooling, struck


def mark_band(health: float) -> str:
    if health < BEACON_DANGER_PCT:
        return MARK_BANDS[0]
    return MARK_BANDS[1] if health < MARK_FULL_PCT else MARK_BANDS[2]


def drag_cover_deaths(covers: list[tuple[int, int, str]], heals: list[int], died_at: dict[int, list[int]],
                      look_ms: int = DRAG_COVER_LOOK_MS) -> dict[tuple[str, str], tuple[int, int]]:
    out: dict[tuple[str, str], list[int]] = collections.defaultdict(lambda: [0, 0])
    for when, dragger, text in covers:
        heal = next((at for at in sorted(heals) if when <= at <= when + look_ms), None)
        cover, _, health = text.partition(" ")
        if heal is None or not health.isdigit():
            continue
        row = out[(cover, mark_band(int(health)))]
        row[0] += 1
        row[1] += any(when <= at <= heal + DRAG_DEATH_SLACK_MS for at in died_at.get(dragger, ()))
    return {key: (drags, dead) for key, (drags, dead) in out.items()}


def hunters_passed(covers: list[tuple[int, int, str]], classes: dict[int, int | None], hunters: set[int],
                   presses: dict[int, list[int]], busy: dict[int, set[int]]) -> list[tuple[int, int, int, list[int]]]:
    out = []
    for when, dragger, text in covers:
        cover, _, health = text.partition(" ")
        if cover != "bare" or classes.get(dragger) not in (CLASS_PALADIN, CLASS_DEATH_KNIGHT) or not health.isdigit():
            continue
        free = [guid for guid in sorted(hunters) if guid not in busy.get(when, set())
                and not any(when - DETERRENCE_COOLDOWN_MS < at <= when for at in presses.get(guid, ()))]
        out.append((when, dragger, int(health), free))
    return out


def mark_drains(channels: list[tuple[int, int, int]], guardian: int, first: int, last: int) -> tuple[float, int, int]:
    """One marked Guardian's Drain Life between its mark and the heal: (seconds channelled inside
    [first, last], channels, of those cut before DRAIN_FULL_MS). Channels are (start, caster, ms)."""
    seconds = 0.0
    count = cut = 0
    for began, caster, ms in channels:
        if caster != guardian or began + ms < first or began > last:
            continue
        count += 1
        cut += ms < DRAIN_FULL_MS
        seconds += (min(began + ms, last) - max(began, first)) / 1000
    return seconds, count, cut


def stage_gap(lane: int, spot: tuple[float, float]) -> float:
    return min(math.dist(spot, BEACON_STAGE_SPOTS[lane]), math.dist(spot, BEACON_DRAG_SPOTS[lane]))


def stage_gaps(picked: list[tuple[str, tuple[float, float] | None]]) -> list[str]:
    """Each stager, in lane order, and how far it stood from its lane's staging or hunter spot, whichever
    is nearer, at the mark. `picked` is (name, where it stood or None)."""
    out = []
    for lane, (name, spot) in enumerate(picked[:len(BEACON_LANES)]):
        if spot is None:
            out.append(f"{name} {BEACON_LANES[lane]} -")
            continue
        out.append(f"{name} {BEACON_LANES[lane]} {stage_gap(lane, spot):.1f} yd")
    return out


def stage_gaze_split(stagers: list[tuple[int, int, float]], gazes: list[int], off_yd: float = STAGE_OFF_YD,
                     gaze_ms: int = LUNATIC_GAZE_MS) -> tuple[int, int, int, int]:
    off_gaze = gazed = off_clear = clear = 0
    for picked, marked, gap in stagers:
        if any(start < marked and start + gaze_ms > picked for start in gazes):
            gazed += 1
            off_gaze += gap > off_yd
        else:
            clear += 1
            off_clear += gap > off_yd
    return off_gaze, gazed, off_clear, clear


def shot_bands(shots: list[tuple[float | None, int]], reached: int = SHOT_REACHED) -> dict[str, tuple[int, int]]:
    out = {band: (0, 0) for band in SHOT_BANDS}
    for near, others in shots:
        band = next((name for name, top in SHOT_BANDS.items() if near is not None and near < top), list(SHOT_BANDS)[-1])
        count, failed = out[band]
        out[band] = (count + 1, failed + (others >= reached))
    return out


def walks_after_taunt(taunts: list[tuple[int, int]], moves: dict[int, list[tuple[int, str]]],
                      node: str = BEACON_DRAG_NODE, look_ms: int = BEACON_WALK_LOOK_MS) -> tuple[int, int, list[int]]:
    walked = others = 0
    lane = []
    for when, dragger in taunts:
        after = [(at, name) for at, name in moves.get(dragger, []) if when < at <= when + look_ms]
        if not after:
            continue
        walked += 1
        others += after[0][1] != node
        first = next((at for at, name in after if name == node), None)
        if first is not None:
            lane.append(first - when)
    return walked, others, lane


def heal_cut_seconds(samples: list[tuple[int, str]], first: int, last: int) -> tuple[float, float, float, float]:
    """Guardian-seconds from `yogg.healcut` samples between `first` and `last`: (beacon heal under a cut, beacon heal in
    all, Drain Life under a cut, Drain Life in all). Each sample ("hot a/b drain c/d") holds until the next."""
    totals = [0.0, 0.0, 0.0, 0.0]
    for index, (when, text) in enumerate(samples):
        until = samples[index + 1][0] if index + 1 < len(samples) else last
        span = (min(until, last) - max(when, first)) / 1000
        parts = text.split()
        if span <= 0 or len(parts) != 4:
            continue
        hot_cut, hot = (int(value) for value in parts[1].split("/"))
        drain_cut, drain = (int(value) for value in parts[3].split("/"))
        for slot, value in enumerate((hot_cut, hot, drain_cut, drain)):
            totals[slot] += value * span
    return totals[0], totals[1], totals[2], totals[3]


def heal_cut_line(seconds: tuple[float, float, float, float]) -> str:
    hot_cut, hot, drain_cut, drain = seconds
    parts = []
    if hot:
        parts.append(f"beacon heal {hot_cut / hot * 100:.0f}% of {hot:.0f} Guardian-s")
    if drain:
        parts.append(f"Drain Life {drain_cut / drain * 100:.0f}% of {drain:.0f} Guardian-s")
    return ", ".join(parts) or "nothing healing"


def beacon_heal_rises(series: list[tuple[int, float]], heals: list[int], look_ms: int = EMPOWERING_SHADOWS_MS,
                      rise_pct: float = LEFTOVER_BEACON_RISE_PCT) -> int:
    """How many of the beacon heals at `heals` a tentacle took: its health rose at least `rise_pct` in the
    `look_ms` after one. `series` is (t, hp) in time order."""
    count = 0
    for when in heals:
        then = next((hp for t, hp in reversed(series) if t <= when), None)
        later = max((hp for t, hp in series if when < t <= when + look_ms), default=None)
        if then is not None and later is not None and later - then >= rise_pct:
            count += 1
    return count


def weighted_counts(stamps: list[int], counts: list[int], split: int, cap_ms: int = 1000) -> tuple[float, float]:
    before = after = 0.0
    for index in range(len(stamps) - 1):
        seconds = min(stamps[index + 1] - stamps[index], cap_ms) / 1000 * counts[index]
        if stamps[index] < split:
            before += seconds
        else:
            after += seconds
    return before, after


def drag_exposure(hits: list[tuple[int, int, int]], heal_at: int, window_ms: int) -> dict[int, tuple[int, int, int]]:
    """Per victim, (total, biggest, count) of one Guardian's hits from its beacon heal to `window_ms`
    after. Hits are (t, victim, amount)."""
    out: dict[int, tuple[int, int, int]] = {}
    for when, victim, amount in hits:
        if heal_at <= when <= heal_at + window_ms:
            total, biggest, count = out.get(victim, (0, 0, 0))
            out[victim] = (total + amount, max(biggest, amount), count + 1)
    return out


def station_arrival(rows: list[list], spots: list[tuple], start: int,
                    radius: float = PHASE_3_STATION_RADIUS) -> int | None:
    """Ms from `start` to the first live snapshot_rows row on the platform within `radius` of any of
    `spots`, which is where the module stops walking a bot to its phase 3 station, or None."""
    for row in rows:
        if (row[0] >= start and row[6] > 0 and row[4] >= BRAIN_LEVEL_Z
                and any(math.dist(row[2:4], spot[:2]) <= radius for spot in spots)):
            return row[0] - start
    return None


def stacked_heals(positions: list[tuple[float, float]], radius: float = EMPOWERING_SHADOWS_RADIUS) -> list[int]:
    """The beacon heals each marked Guardian took at the cast: its own, plus one per other marked
    Guardian within `radius`. 64486 stacks per caster."""
    return [1 + sum(1 for other, there in enumerate(positions) if other != index and math.dist(here, there) <= radius)
            for index, here in enumerate(positions)]


def flip_cause(victim_role: str, spells: set[str]) -> str:
    """Why a Guardian left its tank, from the spells its new victim cast at it just before: `dot` if all DoTs, `aoe` if
    any hit an area, `direct` otherwise; with nothing cast, `heal threat` for a healer, `none` for anyone else."""
    if not spells:
        return "heal threat" if victim_role == "heal" else "none"
    if spells <= FLIP_DOTS:
        return "dot"
    return "aoe" if spells & FLIP_AREA else "direct"


def area_worth(target: tuple[float, float], units: list[tuple[int, float, float, float, bool]],
               radius: float = PHASE_3_AREA_RADIUS) -> tuple[int, bool]:
    """(worth hitting, a loose Guardian) round a target (x, y) by the phase 3 area rule. Units: (entry, x, y, health %,
    tank is its victim). Worth: Yogg, tentacles, Immortals over the floor on a tank. Loose: a Guardian no tank holds."""
    worth = 0
    loose = False
    for entry, x, y, hp, on_tank in units:
        if math.dist(target, (x, y)) - COMBAT_REACH.get(entry, 0.0) > radius:
            continue
        if entry == NPC_IMMORTAL_GUARDIAN:
            loose = loose or not on_tank
            if hp <= GUARDIAN_FLOOR_PCT or not on_tank:
                continue
        worth += 1
    return worth, loose


def show_phase3_arrival(trace: Trace, start: int, rows: dict[int, list[list]], roster: set) -> None:
    """Seconds from phase 3 to each raider's station, by role and for the brain team, the Nitro Boosts
    spent on the walk, and how long the walk sat released behind a target the station can't reach."""
    nitro: dict[int, int] = collections.Counter(
        rec.get("s") for rec in trace.of("cast")
        if rec.get("sp") == SPELL_NITRO_BOOSTS_USE and start <= rec["t"] <= start + STATION_NITRO_WATCH_MS)
    released: dict[int, int] = collections.Counter()
    by_bot: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in notes(trace, "yogg.station"):
        if rec["t"] >= start:
            by_bot[rec.get("g")].append((rec["t"], str(rec.get("txt", ""))))
    groups: dict[str, list[tuple[int, int | None]]] = collections.defaultdict(list)
    ranged_spots = [PHASE_3_RANGED_SPOT] + [spot for _, spot in PHASE_3_RANGED_STANDBY_SPOTS]
    for guid in roster:
        own = rows.get(guid, [])
        then = row_before(own, start)
        if not then or then[6] <= 0:
            continue
        role = trace.role(guid)
        arrived = station_arrival(own, ranged_spots if role == "ranged" else [PHASE_3_MELEE_SPOT], start)
        beside = station_arrival(own, PHASE_3_BESIDE_SPOTS, start, BESIDE_YD) if role == "ranged" else None
        arrived = min((when for when in (arrived, beside) if when is not None), default=None)
        # Change-only notes, so a released stretch runs to the next note or the arrival.
        cap = start + (arrived if arrived is not None else STATION_NITRO_WATCH_MS)
        stamps = by_bot.get(guid, [])
        for (when, txt), (after, _) in zip(stamps, stamps[1:] + [(cap, "")]):
            if txt == "released":
                released[guid] += max(0, min(after, cap) - when)
        groups["brain team" if then[4] < BRAIN_LEVEL_Z else role].append((guid, arrived))
    print("  station arrival    : seconds to within the station radius; Nitro in the first 30 s; released")
    for group in ("ranged", "melee", "heal", "tank", "brain team"):
        members = groups.get(group)
        if not members:
            continue
        times = [arrived / 1000 for _, arrived in members if arrived is not None]
        never = len(members) - len(times)
        boots = sum(nitro[guid] for guid, _ in members)
        held = [released[guid] / 1000 for guid, _ in members if released[guid]]
        timing = f"median {statistics.median(times):4.1f} worst {max(times):4.1f}" if times else "none arrived"
        print(f"    {group:10} {len(members):2}: {timing}{f', {never} never' if never else ''};"
              f" Nitro {boots}; released {len(held)}"
              + (f" (median {statistics.median(held):.1f} s)" if held else ""))
    picks = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.nitro") if rec["t"] >= start)
    if picks:
        print(f"    yogg.nitro       : {dict(picks)}")
    dropped = sum(1 for rec in notes(trace, "yogg.levelwalk") if start <= rec["t"] <= start + STATION_NITRO_WATCH_MS)
    if dropped:
        print(f"    yogg.levelwalk   : {dropped} walks booked on the other level dropped")


def spot_bands(distances: list[float]) -> tuple[float, float, float]:
    if not distances:
        return 0.0, 0.0, 0.0
    near = sum(1 for yd in distances if yd <= PHASE_3_STATION_RADIUS) / len(distances)
    far = sum(1 for yd in distances if yd > PHASE_3_TANK_TAUNT_REACH) / len(distances)
    return near, 1.0 - near - far, far


def show_phase3_melee_spot(trace: Trace, start: int, stop: int, rows: dict[int, list[list]], roster: set,
                           yogg: int | None) -> None:
    tanks = {guid for guid in roster if trace.role(guid) == "tank"}
    until = min((rec["t"] for rec in death_records(trace) if rec.get("g") in tanks and start <= rec["t"] <= stop),
                default=stop)
    distances = [math.dist(row[2:4], PHASE_3_MELEE_SPOT[:2])
                 for guid in roster if trace.role(guid) == "melee" and guid not in trace.humans
                 for row in rows.get(guid, [])
                 if start + MELEE_SPOT_SETTLE_MS <= row[0] <= until and row[6] > 0 and row[8] == yogg]
    near, mid, far = spot_bands(distances)
    print(f"  melee on Yogg      : {len(distances)} samples to the first tank death, from the melee spot"
          f" {near:.0%} within {PHASE_3_STATION_RADIUS:.0f} yd, {mid:.0%} to {PHASE_3_TANK_TAUNT_REACH:.0f},"
          f" {far:.0%} beyond (out of the tanks' taunts)")


def show_phase3_area(trace: Trace, start: int, stop: int, rows: dict[int, list[list]], roster: set,
                     tanks: set, guardians: set, yogg: int | None) -> None:
    """Phase 3 area casts by the bot non-tanks, by how many units round the caster's target were worth
    hitting by the module's rule, and whether a Guardian no tank held stood in the area."""
    tentacles = {guid for entry in TENTACLE_NAMES for guid in guids_of_entry(trace, entry)}
    units = snapshot_rows(trace, tentacles)
    units.update({guid: rows[guid] for guid in guardians | ({yogg} if yogg else set()) if guid in rows})
    stamps = {guid: [row[0] for row in own] for guid, own in units.items()}

    def fresh(guid: int, when: int) -> list | None:
        index = bisect.bisect_right(stamps.get(guid, []), when)
        row = units[guid][index - 1] if index else None
        return row if row and when - row[0] <= 1500 and row[6] > 0 else None

    counts: collections.Counter = collections.Counter()
    by_spell: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
    loose_casts = 0
    for rec in trace.of("cast"):
        caster = rec.get("s")
        name = trace.spells.get(rec.get("sp"), "")
        # Triggered rows are the ticks of a channel or a ground effect, under the same name.
        if (name not in PHASE_3_AREA_SPELLS or rec.get("tr") or caster not in roster or caster in tanks
                or caster in trace.humans or not start <= rec["t"] <= stop):
            continue
        aimed = rec.get("tgt") or (row_before(rows.get(caster, []), rec["t"]) or [0] * 9)[8]
        there = fresh(aimed, rec["t"]) if aimed in units else None
        if not there:
            counts["no target"] += 1
            continue
        # Mind Sear never hits its own target.
        near = [(trace.entries.get(guid), row[2], row[3], row[6], row[8] in tanks)
                for guid in units if (name != "Mind Sear" or guid != aimed) and (row := fresh(guid, rec["t"]))]
        worth, loose = area_worth((there[2], there[3]), near)
        band = f"{min(worth, PHASE_3_AREA_MIN_WORTH)}{'+' if worth >= PHASE_3_AREA_MIN_WORTH else ''}"
        counts[band] += 1
        by_spell[name]["casts"] += 1
        by_spell[name]["under"] += worth < PHASE_3_AREA_MIN_WORTH
        loose_casts += loose
    total = sum(counts.values())
    if total:
        bands = "  ".join(f"{band}: {counts[band]}" for band in ("0", "1", "2", "3+", "no target") if counts[band])
        # From each unit's centre, where the module takes off its size, so the count is a floor: an
        # Empowered Guardian's size is several yards.
        print(f"\n  area spells        : {total} casts by non-tanks, worth hitting by centre distance round the"
              f" target (a lower bound) {bands}; a loose Guardian in the area {loose_casts}")
        print("    by spell (under 3): " + ", ".join(f"{name} {spell['casts']} ({spell['under']})" for name, spell in
                                               sorted(by_spell.items(), key=lambda item: -item[1]["casts"])))
    picks = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.p3area")
                                if start <= rec["t"] <= stop)
    if picks:
        print(f"    yogg.p3area      : {dict(picks)}")
    reach = collections.Counter(" ".join(str(rec.get("txt", "")).split()[:-1]) if " fresh " in str(rec.get("txt", ""))
                                else str(rec.get("txt", "")) for rec in notes(trace, "yogg.p3reach")
                                if start <= rec["t"] <= stop)
    if reach:
        print(f"    yogg.p3reach     : {dict(reach)}")


def dot_uptime(casts: list[tuple[int, int]], start: int, stop: int) -> int:
    """Milliseconds inside [start, stop] covered by (cast time, duration) DoTs, overlaps counted once."""
    spans = [(max(when, start), min(when + duration, stop)) for when, duration in casts
             if when + duration > start and when < stop]
    return sum(end - begin for begin, end in merge_spans(spans))


def show_phase3_yogg_dots(trace: Trace, start: int, stop: int, rows: dict[int, list[list]], roster: set,
                          yogg: int | None) -> None:
    """Each bot ranged dps's DoTs on Yogg, from its casts at him and the base durations in YOGG_DOTS (no creature
    aura rows exist), over the time it was alive; then `yogg.p3dot` casts by spell."""
    if not yogg:
        return
    casts: dict[int, dict[str, list[tuple[int, int]]]] = collections.defaultdict(lambda: collections.defaultdict(list))
    for rec in trace.of("cast"):
        name = trace.spells.get(rec.get("sp"), "")
        if (rec.get("tgt") == yogg and name in YOGG_DOTS and not rec.get("tr") and rec.get("s") in roster
                and start <= rec["t"] <= stop):
            casts[rec["s"]][name].append((rec["t"], YOGG_DOTS[name]))
    lines = []
    for guid in sorted(roster, key=trace.name):
        if trace.role(guid) != "ranged" or guid in trace.humans:
            continue
        own = [row for row in rows.get(guid, []) if start <= row[0] <= stop]
        alive = sum(after[0] - before[0] for before, after in zip(own, own[1:]) if before[6] > 0)
        if alive < 1000:
            continue
        shares = {name: min(100, dot_uptime(spans, start, stop) * 100 // alive)
                  for name, spans in sorted(casts[guid].items())}
        lines.append(f"    {trace.name(guid):14} alive {alive / 1000:4.0f} s  "
                     + ("  ".join(f"{name} {share}%" for name, share in shares.items()) or "none"))
    if lines:
        print("\n  ranged DoTs on Yogg (uptime over each bot's living time, base durations):")
        print("\n".join(lines))
    picks = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.p3dot")
                                if start <= rec["t"] <= stop)
    if picks:
        print(f"    yogg.p3dot       : {dict(picks)}")


def show_beacon_tanks(trace: Trace, heal_at: int, healed: set, rows: dict[int, list[list]], roster: set,
                      tanks: set, flows: list[tuple[int, int, int]], covers: dict[int, list[tuple[int, str]]],
                      died_at: dict[int, list[int]]) -> None:
    """One beacon heal's 20 s from the tanks' side: healed Guardians on each, damage against healing, defensives, death;
    then the raid's damage on them and their end health. Flows are (t, tank, amount), damage negative."""
    stop = heal_at + EMPOWERING_SHADOWS_MS
    for tank in sorted(tanks, key=trace.name):
        then = row_before(rows.get(tank, []), heal_at)
        if not then or then[6] <= 0:
            continue
        window = [amount for when, guid, amount in flows if guid == tank and heal_at <= when <= stop]
        taken = -sum(amount for amount in window if amount < 0)
        landed = sum(amount for amount in window if amount > 0)
        on_it = max((sum(1 for guid in healed if (row := row_before(rows.get(guid, []), when)) and row[8] == tank)
                     for when in range(heal_at, stop + 1, 2000)), default=0)
        spent = sorted({name for when, name in covers[tank] if heal_at - BEACON_SPLASH_LOOK_MS <= when <= stop})
        died = next((when for when in died_at[tank] if heal_at <= when <= stop), None)
        print(f"      tank {trace.name(tank):14}: up to {on_it} healed on it, took {taken / 1000:.0f}k, healed"
              f" {landed / 1000:.0f}k, {('used ' + '/'.join(spent)) if spent else 'nothing used'}"
              + (f", died +{(died - heal_at) / 1000:.1f} s" if died else ""))
    dealt = 0
    for guid in roster:
        own = [row for row in rows.get(guid, []) if len(row) > 12 and heal_at <= row[0] <= stop]
        dealt += sum(max(0, row[12] - previous[12]) for previous, row in zip(own, own[1:]) if previous[8] in healed)
    ends = [row[6] for guid in healed if (row := row_before(rows.get(guid, []), stop))]
    print(f"      raid on the healed Guardians: {dealt / 1000:.0f}k in 20 s,"
          f" health at the end {', '.join(f'{hp:.0f}%' for hp in ends) or '-'}")


def show_phase3_tanks(trace: Trace, start: int, stop: int, rows: dict[int, list[list]], guardians: set,
                      tanks: set, roster: set) -> None:
    """How the Guardians split between the tanks: per 10 s, at each tank swap, after each taunt; then
    Misdirection targets, the tanks' own buttons with their health, and every Lay on Hands of the pull."""
    order = sorted(tanks, key=trace.name)
    if not order:
        return
    victims = {guid: rows.get(guid, []) for guid in guardians}
    print(f"\n  Guardians per tank : all/30%+ per 10 s, {' / '.join(trace.name(tank) for tank in order)}")
    for when in range(start, stop, 10000):
        cells = [f"{guardians_on(victims, tank, when)}/{guardians_on(victims, tank, when, GUARDIAN_FLOOR_PCT)}"
                 for tank in order]
        print(f"    {clock(when)}  {'  '.join(cells)}")
    for rec in notes(trace, "yogg.tankswap"):
        if start <= rec["t"] <= stop:
            looks = "; ".join(f"+{look // 1000} s " + "/".join(str(guardians_on(victims, tank, rec["t"] + look))
                                                                for tank in order) for look in TANK_SWAP_LOOKS_MS)
            print(f"    swap {clock(rec['t'])} by {trace.name(rec.get('g', 0))}, {rec.get('txt', '')}: {looks}")
    first = min(((rec["t"], rec.get("g")) for rec in death_records(trace) if rec.get("g") in tanks
                 and rec["t"] >= start), default=None)
    fell = first[0] if first else stop
    assigned = {rec.get("g", 0): str(rec.get("txt", "")) for rec in notes(trace, "yogg.pilespot") if rec["t"] <= stop}
    spots = []
    for tank in order:
        gap = pile_spot_gap(rows.get(tank, []), start + MELEE_SPOT_SETTLE_MS, fell, assigned.get(tank))
        if gap:
            spots.append(f"{trace.name(tank)} {gap[0]} {gap[1]:.1f} yd")
    death = f"{trace.name(first[1])} +{(fell - start) / 1000:.1f} s" if first else "none"
    print(f"    pile split       : spots {', '.join(spots) or '-'} (median from +{MELEE_SPOT_SETTLE_MS // 1000} s);"
          f" first tank death {death}")
    if fell > start:
        def means(read, span: range, scale: int = 1) -> str:
            return ", ".join(f"{trace.name(tank)} {statistics.mean(read(victims, tank, when) for when in span) / scale:.1f}"
                             for tank in order)

        steps = range(start, fell, 1000)
        last = range(max(start, fell - PILE_DEATH_LOOK_MS), fell, 1000)
        print(f"      to it          : mean Guardians {means(guardians_on, steps)}; mean weight"
              f" {means(pile_weight, steps, PILE_SWING_WEIGHT)}; weight in its last {PILE_DEATH_LOOK_MS // 1000} s"
              f" {means(pile_weight, last, PILE_SWING_WEIGHT)}")
    takes = pile_takes(victims, {tank: rows.get(tank, []) for tank in tanks}, fell)
    by_weight = lighter_split([(take[4], take[5]) for take in takes])
    by_count = lighter_split([(take[2], take[3]) for take in takes])
    print(f"      first takes    : by the lighter pile by weight {by_weight[0]}, tied {by_weight[1]}, heavier"
          f" {by_weight[2]}; by count {by_count[0]}, {by_count[1]}, {by_count[2]}")
    loose = loose_takes(victims, {tank: rows.get(tank, []) for tank in tanks}, fell)
    classes = {member["g"]: member.get("c") for member in trace.header.get("roster", [])}
    casts: dict[int, dict[int, list[int]]] = {tank: collections.defaultdict(list) for tank in tanks}
    resets: dict[int, dict[int, list[int]]] = {tank: collections.defaultdict(list) for tank in tanks}
    for rec in trace.of("cast"):
        if rec.get("s") in casts:
            casts[rec["s"]][rec.get("sp")].append(rec["t"])
        if rec.get("sp") == SPELL_VIGILANCE_TAUNT_RESET and rec.get("tgt") in resets:
            resets[rec["tgt"]][355].append(rec["t"])
    split = lighter_split([(take[2], take[3]) for take in loose])
    heavier = heavier_takes(loose, casts, {tank: PILE_SHARE_KITS.get(classes.get(tank), {}) for tank in tanks},
                            resets)
    print(f"      every take     : by the lighter pile {split[0]}, tied {split[1]}, heavier {split[2]}: "
          + ", ".join(f"{trace.name(tank)} {heavier[tank][0]} ({heavier[tank][1]} with the lighter tank's taunt"
                      f" cooling)" for tank in order if tank in heavier))
    ranged = {guid: rows.get(guid, []) for guid in roster if trace.role(guid) == "ranged" and guid not in trace.humans}
    sides = ranged_pile_damage(ranged, victims, {tank: rows.get(tank, []) for tank in tanks}, start, fell)
    total = sum(sides.values())
    picks = collections.Counter(str(rec.get("txt", "")).split(" ", 1)[0] for rec in notes(trace, "yogg.p3pile")
                                if start <= rec["t"] < fell)
    if total or picks:
        shares = ", ".join(f"{side} {sides[side] * 100 / total:.0f}%" for side in PILE_SIDES if sides[side])
        print(f"      ranged by pile : into Guardians {total / 1e6:.1f}M, {shares or '-'};"
              f" yogg.p3pile picks {dict(picks) or '-'}")
    for key in ("yogg.tankshed", "yogg.tankloh", "yogg.vigilance"):
        picks = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, key) if start <= rec["t"] <= stop)
        if picks:
            print(f"    {key:16} : {dict(picks)}")

    taunts = [(rec["t"], rec.get("s"), rec.get("tgt")) for rec in trace.of("cast")
              if rec.get("s") in tanks and rec.get("sp") in GUARDIAN_TAUNTS and rec.get("tgt") in guardians
              and start <= rec["t"] <= stop]
    for tank in order:
        own = [(when, aim) for when, caster, aim in taunts if caster == tank]
        if own:
            back = sum(1 for when, aim in own if taunt_bounced(victims[aim], tank, when, tanks))
            print(f"    taunts by {trace.name(tank):14}: {len(own)}, on another tank {TAUNT_BOUNCE_MS // 1000} s"
                  f" later {back}")
    aims = collections.Counter()
    for rec in trace.of("cast"):
        if rec.get("s") in tanks and rec.get("sp") in TANK_TAUNT_SPELLS and start <= rec["t"] <= stop:
            aim = rec.get("tgt", 0)
            row = row_before(rows.get(aim, []), rec["t"]) if aim in guardians else None
            aims[phase3_taunt_aim(rec["s"], target_kind(aim, trace.entries.get(aim)), row[8] if row else None, tanks)] += 1
    if aims:
        print(f"    tank taunts by aim: {dict(aims)}")
    landed = [(rec["t"], rec.get("s"), rec.get("tgt")) for rec in trace.of("cast")
              if rec.get("s") in tanks and rec.get("sp") in TANK_TAUNT_SPELLS and rec.get("tgt") in guardians
              and start <= rec["t"] <= stop]
    hits = [(rec["t"], rec.get("s"), rec.get("d")) for rec in trace.of("dmg")
            if rec.get("s") in guardians and rec.get("sp") == 0 and start <= rec["t"] <= stop + TAUNT_FADE_HIT_MS]
    deaths = [(rec["t"], rec.get("g")) for rec in death_records(trace) if start <= rec["t"]]
    short, chained, swung, died = taunts_run_short(landed, rows, tanks, hits, deaths)
    print(f"    taunts run out short of the tank (over {TAUNT_SHORT_YD:.0f} yd off it at the fade): {short},"
          f" chained by another tank before the fade {chained}, a non-tank swung at within"
          f" {TAUNT_FADE_HIT_MS // 1000} s of the fade {swung} ({died} died)")
    show_phase3_fresh(trace, start, stop, rows, guardians, tanks, roster)
    show_phase3_sheds(trace, start, stop, rows, guardians, tanks, roster)
    held = collections.Counter(str(rec.get("a", "")) for rec in trace.of("veto")
                               if rec.get("m") == PHASE_3_TAUNT_HOLD and start <= rec["t"] <= stop)
    if held:
        print(f"    class taunts held : {dict(held)}")
    redirects = collections.Counter(trace.name(rec.get("tgt", 0)) for rec in trace.of("cast")
                                    if rec.get("sp") == SPELL_MISDIRECTION and start <= rec["t"] <= stop)
    if redirects:
        print(f"    Misdirection on  : {dict(redirects)}")
    for tank in order:
        pressed = []
        for rec in trace.of("cast"):
            name = TANK_BUTTONS.get(rec.get("sp"))
            if name and rec.get("s") == tank and start <= rec["t"] <= stop and not rec.get("tr"):
                row = row_before(rows.get(tank, []), rec["t"])
                pressed.append(f"{name} {clock(rec['t'])}" + (f" at {row[6]:.0f}%" if row else ""))
        print(f"    {trace.name(tank):14} buttons: {', '.join(pressed) or 'none'}")
    for rec in trace.of("cast"):
        if rec.get("sp") in SPELL_LAY_ON_HANDS and rec.get("s") in roster and not rec.get("tr"):
            aim = rec.get("tgt") or rec.get("s")
            print(f"    Lay on Hands {clock(rec['t'])} {trace.name(rec.get('s'))} on {trace.name(aim)}"
                  f" ({trace.role(aim)})")


def show_phase3_fresh(trace: Trace, start: int, stop: int, rows: dict[int, list[list]], guardians: set,
                      tanks: set, roster: set) -> None:
    deaths = [rec for rec in death_records(trace) if start <= rec["t"] <= stop]
    tank_deaths = [(rec["t"], trace.name(rec.get("g"))) for rec in deaths if rec.get("g") in tanks]
    first_tank_death = min((when for when, _ in tank_deaths), default=stop)
    spans = [fresh_on_raider(rows[guid], tanks, roster - tanks, first_tank_death) for guid in guardians
             if rows.get(guid) and rows[guid][0][0] < first_tank_death]
    loose = [ms / 1000 for ms, _ in spans if ms]
    timing = (f", median {statistics.median(loose):.1f} s, max {max(loose):.1f} s, {sum(loose):.1f} s in all"
              if loose else "")
    print(f"    fresh on a raider : {len(loose)} of {len(spans)} Guardians before a tank first held them{timing},"
          f" never held {sum(1 for _, held in spans if not held)}  (up to the first tank death)")
    killed = killed_by_fresh([(rec["t"], rec.get("g"), rec.get("killer")) for rec in deaths], rows, tanks,
                             first_tank_death)
    print(f"    raiders killed by a fresh Guardian before the first tank death: {len(killed)}"
          + "".join(f", {trace.name(victim)} {clock(when)}" for when, victim, _ in killed))
    seen = [guid for guid in guardians if len(rows.get(guid, [])) >= 3 and not rows[guid][0][8]]
    woken = {guid: woke for guid in seen if (woke := stasis_release(rows[guid], tanks, trace.owners))}
    hitters = {victim for _, victim in woken.values()}
    casts = [rec for rec in trace.of("cast") if rec.get("s") in hitters and start <= rec["t"] <= stop]
    causes = collections.Counter()
    for guid, (when, victim) in woken.items():
        near = [rec for rec in casts if rec.get("s") == victim and when - STASIS_CAUSE_MS <= rec["t"] <= when + 200]
        pick = next((rec for rec in near if rec.get("tgt") == guid), near[-1] if near else None)
        causes[("pet " if victim in trace.owners else "")
               + (trace.spells.get(pick.get("sp"), str(pick.get("sp"))) if pick else "no cast")] += 1
    woken_killed = killed_by_fresh([(rec["t"], rec.get("g"), rec.get("killer")) for rec in deaths
                                    if rec.get("killer") in woken], rows, tanks, stop)
    print(f"    stasis releases  : {len(woken)} of {len(seen)} Guardians seen from their spawn woken onto a non-tank,"
          f" raiders those killed before a tank held them {len(woken_killed)}"
          + (f"; by {', '.join(f'{name} {count}' for name, count in causes.most_common())}" if causes else ""))
    releases = [(rec["t"], rec.get("g")) for rec in notes(trace, "yogg.beacondrag")
                if rec.get("txt") == "release" and start <= rec["t"] <= first_tank_death]
    held = [(rec["t"], rec.get("g")) for rec in notes(trace, "yogg.returnhold")
            if rec.get("txt") == "wait" and start <= rec["t"] <= first_tank_death]
    waits: dict[int, list[int]] = collections.defaultdict(list)
    for at, dragger in held:
        waits[dragger].append(at)
    tank_taunts = [(rec["t"], rec.get("tgt")) for rec in trace.of("cast")
                   if rec.get("s") in tanks and rec.get("sp") in TANK_TAUNT_SPELLS
                   and rec.get("tgt") in guardians and start <= rec["t"] <= first_tank_death]
    returns = return_taunt_times(tank_taunts, rows, releases, waits=waits)
    born = {guid: rows[guid][0][0] for guid in guardians if rows.get(guid)}
    raider_deaths = [(rec["t"], rec.get("g"), rec.get("killer")) for rec in deaths if rec.get("g") in roster - tanks]
    near, rest = spawns_at_returns(born, returns, raider_deaths, first_tank_death)
    dragger_deaths = draggers_killed(releases, raider_deaths, guardians, first_tank_death)
    print(f"    spawns at returns: {near[0]} of {near[0] + rest[0]} Guardians woke {RETURN_WAKE_MS[0] / 1000:+.0f} to"
          f" {RETURN_WAKE_MS[1] / 1000:+.0f} s from a tank's {len(returns)} return taunts on released marks;"
          f" raiders they killed within {FRESH_KILL_MS // 1000} s of spawning {near[2]} (by {near[1]}),"
          f" the other spawns {rest[2]} (by {rest[1]}); draggers a Guardian killed within"
          f" {FRESH_KILL_MS // 1000} s of their release {dragger_deaths} of {len(releases)}  (up to the first tank death)")
    if held:
        outcomes = held_returns(held, tank_taunts, rows, raider_deaths)
        taken = [ms / 1000 for ms, _ in outcomes if ms is not None]
        timing = (f", taken after a median {statistics.median(taken):.1f} s (max {max(taken):.1f}),"
                  f" {sum(ms >= RETURN_WAIT_MS / 1000 for ms in taken)} at the {RETURN_WAIT_MS // 1000} s cap"
                  if taken else "")
        print(f"    held returns     : {len(held)} of {len(releases)} releases waited for a spare taunt{timing},"
              f" never taken {len(outcomes) - len(taken)}; draggers dead before their return"
              f" {sum(died for _, died in outcomes)}")
    taunted: dict[int, list[int]] = collections.defaultdict(list)
    for when, guardian in tank_taunts:
        taunted[guardian].append(when)
    struck: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("s") in roster - tanks and rec.get("tgt") in guardians and start <= rec["t"] <= first_tank_death:
            struck[rec["tgt"]].append(rec["t"])
    flips, hit, killed_hit, killed_clean = taunt_takeovers({guid: rows[guid] for guid in guardians if guid in rows},
                                                           taunted, struck, tanks, roster - tanks, raider_deaths,
                                                           first_tank_death)
    print(f"    taunt takeovers  : {flips} Guardians left a tank for a raider within {TAKEOVER_TAUNT_MS // 1000} s of"
          f" a tank's taunt on them, {hit} of them hit by non-tanks since that taunt; raiders killed within"
          f" {TAKEOVER_KILL_MS[1] // 1000} s {killed_hit} by those, {killed_clean} by the rest"
          f"  (up to the first tank death)")
    defers = []
    for rec in notes(trace, "yogg.swapdefer"):
        holder, _, pct = str(rec.get("txt", "")).rpartition(" ")
        if start <= rec["t"] <= stop and pct.isdigit():
            defers.append((rec["t"], holder, int(pct)))
    deferred = deferred_tank_deaths(defers, tank_deaths)
    print(f"    swaps deferred for a Guardian on a raider: {len(defers)}"
          + (f" (holder at {', '.join(f'{pct}%' for _, _, pct in defers)})" if defers else "")
          + f"; tank deaths within {SWAP_DEFER_LOOK_MS // 1000} s of one on them: {len(deferred)}"
          + "".join(f", {name} {clock(when)} {(when - at) / 1000:.1f} s after it at {pct}%"
                    for when, name, at, pct in deferred))


def show_phase3_sheds(trace: Trace, start: int, stop: int, rows: dict[int, list[list]], guardians: set,
                      tanks: set, roster: set) -> None:
    deaths = [rec for rec in death_records(trace) if start <= rec["t"] <= stop and rec.get("g") in roster]
    first_tank_death = min((rec["t"] for rec in deaths if rec.get("g") in tanks), default=stop)
    sheds = []
    for rec in notes(trace, "yogg.tankswap"):
        words = str(rec.get("txt", "")).split()
        holder = next((tank for tank in tanks if len(words) > 1 and trace.name(tank) == words[1]), None)
        if holder and holder not in trace.humans and start <= rec["t"] < first_tank_death:
            sheds.append((rec["t"], holder))
    if not sheds:
        return
    classes = {member["g"]: member.get("c") for member in trace.header.get("roster", [])}
    casts: dict[tuple[int, int], list[int]] = collections.defaultdict(list)
    resets: dict[int, list[int]] = collections.defaultdict(list)
    drag_taunts = []
    for rec in trace.of("cast"):
        if rec.get("s") in tanks and not rec.get("tr"):
            casts[(rec["s"], rec.get("sp"))].append(rec["t"])
        if rec.get("sp") == SPELL_VIGILANCE_TAUNT_RESET and rec.get("tgt") in tanks:
            resets[rec["tgt"]].append(rec["t"])
        if (rec.get("sp") in TANK_TAUNT_SPELLS | {SPELL_DISTRACTING_SHOT} and rec.get("s") in roster
                and rec.get("tgt") in guardians):
            drag_taunts.append((rec["t"], rec.get("s"), rec.get("tgt")))
    waits: dict[int, list[int]] = collections.defaultdict(list)
    for rec in notes(trace, "yogg.returnhold"):
        if rec.get("txt") == "wait":
            waits[rec.get("g")].append(rec["t"])
    dragged = drag_spans(notes(trace, "yogg.beacondrag"), drag_taunts, waits=waits)
    raiders = roster - tanks
    opened = killed = 0
    for when, holder in sheds:
        taunt = CONTROL_TAUNTS.get(classes.get(holder))

        def ready(at: int, guardian: list, mine: list, holder: int = holder, taunt: int | None = taunt) -> bool:
            if any(began <= at <= end for began, end in dragged.get(guardian[1], [])):
                return False
            if (taunt and math.dist(mine[2:4], guardian[2:4]) <= PHASE_3_TANK_TAUNT_REACH
                    and not cooling_since(casts[(holder, taunt)], resets[holder] if taunt == 355 else [], at,
                                          TAUNT_COOLDOWN_MS)):
                return True
            victim = row_before(rows.get(guardian[8], []), at)
            return (taunt == SPELL_HAND_OF_RECKONING and victim is not None
                    and math.dist(mine[2:4], victim[2:4]) <= RIGHTEOUS_DEFENSE_ALLY_YD
                    and not cooling_since(casts[(holder, SPELL_RIGHTEOUS_DEFENSE)], [], at, TAUNT_COOLDOWN_MS))

        open_ones = shed_openings(when, holder, rows, guardians, raiders, ready)
        opened += bool(open_ones)
        killed += sum(1 for rec in deaths if rec.get("killer") in open_ones and rec.get("g") in raiders
                      and open_ones[rec["killer"]] <= rec["t"] <= when + SHED_KILL_LOOK_MS)
    shed_taunts = sum(1 for rec in notes(trace, "yogg.tankhold")
                      if start <= rec["t"] <= stop and str(rec.get("txt", "")).startswith("shed"))
    print(f"    swap sheds       : {len(sheds)} before the first tank death, {opened} with a Guardian on a raider the"
          f" holder could taunt ({SWAP_TAKER_PCT:.0f}%+, taunt ready, in reach, not a beacon drag), raiders those"
          f" killed from then to {SHED_KILL_LOOK_MS // 1000} s after the swap {killed}; shed taunts {shed_taunts}")


def show_phase3_army(trace: Trace, start: int, stop: int, rows: dict[int, list[list]], guardians: set,
                     tanks: set) -> None:
    held = sum(1 for rec in trace.of("veto") if rec.get("m") == PHASE_3_ARMY_HOLD and start <= rec["t"] <= stop)
    casts = [(rec["t"], rec.get("s")) for rec in trace.of("cast")
             if rec.get("sp") == SPELL_ARMY_OF_THE_DEAD and not rec.get("tr") and start <= rec["t"] <= stop]
    if not casts:
        print(f"    Army of the Dead : none, held {held}")
        return
    victims = {guid: rows.get(guid, []) for guid in guardians}
    peak, last = ghoul_hold(victims, guids_of_entry(trace, NPC_ARMY_GHOUL), casts[0][0], stop)
    cast_text = ", ".join(f"{clock(when)} (+{(when - start) / 1000:.0f} s) {trace.name(caster)}"
                          for when, caster in casts)
    if last is None:
        print(f"    Army of the Dead : {cast_text}; no Guardian on its ghouls; held {held}")
        return
    before = sum(guardians_on(victims, tank, last) for tank in tanks)
    after = max(sum(guardians_on(victims, tank, last + look) for tank in tanks)
                for look in range(1000, ARMY_RELEASE_LOOK_MS + 1, 1000))
    fell = sum(1 for rec in death_records(trace)
               if rec.get("g") in tanks and last <= rec["t"] <= last + ARMY_TANK_DEATH_LOOK_MS)
    print(f"    Army of the Dead : {cast_text}; Guardians on its ghouls up to {peak}, the last off them {clock(last)},"
          f" on the tanks {before} -> up to {after} in {ARMY_RELEASE_LOOK_MS // 1000} s, tank deaths within"
          f" {ARMY_TANK_DEATH_LOOK_MS // 1000} s {fell}; held {held}")


def show_phase3_burst(trace: Trace, start: int, stop: int, roster: set) -> None:
    cast = collections.Counter(trace.role(rec.get("s")) for rec in trace.of("cast")
                               if rec.get("sp") in BURST_SPELLS and rec.get("s") in roster and not rec.get("tr")
                               and start <= rec["t"] <= stop)
    held = collections.Counter(trace.role(rec.get("g")) for rec in trace.of("veto")
                               if rec.get("m") == HOLD_BURST and rec.get("g") in roster and start <= rec["t"] <= stop)
    print(f"\n  burst cooldowns    : cast by role {dict(cast)}; held by the boss-only gate, veto rows {dict(held)}")


def show_phase3_healers(trace: Trace, start: int, stop: int, rows: dict[int, list[list]], roster: set) -> None:
    """Per healer: mana into phase 3, how often it was put back on the combat engine, which engine its Lunatic Gaze node
    fired on, and the mana cooldowns cast. The non-combat engine has none of them, so a healer stuck on it runs dry."""
    healers = sorted((guid for guid in roster if trace.role(guid) == "heal" and guid not in trace.humans),
                     key=trace.name)
    if not healers:
        return
    switches = collections.Counter(rec.get("g") for rec in notes(trace, "yogg.healerengine")
                                   if start <= rec["t"] <= stop)
    gaze: dict[int, collections.Counter] = collections.defaultdict(collections.Counter)
    for rec in trace.of("cov"):
        for row in rec.get("r", []):
            node = trace.covnodes.get(row[0], {})
            if node.get("node") == GAZE_NODE and len(row) > 2:
                gaze[rec.get("g")][node.get("engine", "?")] += row[2]
    spent: dict[int, collections.Counter] = collections.defaultdict(collections.Counter)
    for rec in trace.of("cast"):
        name = trace.spells.get(rec.get("sp"), "")
        if rec.get("s") in healers and name in HEALER_MANA_SPELLS and start <= rec["t"] <= stop:
            spent[rec.get("s")][name] += 1
    print("\n  healers            : mana % at "
          + "/".join(f"+{look // 1000}" for look in HEALER_MANA_LOOKS_MS)
          + " s, switches to the combat engine, gaze node fires by engine, mana cooldowns")
    for guid in healers:
        mana = []
        for look in HEALER_MANA_LOOKS_MS:
            row = row_before(rows.get(guid, []), start + look) if start + look <= stop else None
            mana.append(f"{row[7]:.0f}" if row and row[6] > 0 else "-")
        fires = " ".join(f"{engine} {count}" for engine, count in sorted(gaze[guid].items())) or "-"
        cooldowns = ", ".join(f"{name} {count}" for name, count in sorted(spent[guid].items())) or "none"
        print(f"    {trace.name(guid):14} {'/'.join(mana):15} switches {switches[guid]:3}  gaze {fires:14} {cooldowns}")


def show_phase3(trace: Trace) -> None:
    """Phase 3: ranged on Guardians while melee stays on Yogg, Guardian damage, beacon heals reaching Yogg, gaze cost.
    Rows are snapshot_rows [t, guid, x, y, z, o, hp, mana, target, moving, movegen, casting, dealt]."""
    print("PHASE 3")
    span = next(((start, stop) for phase, start, stop in phase_spans(trace) if phase == 3), None)
    if not span:
        print("  never reached")
        return
    start, stop = span

    roster = roster_guids(trace)
    yogg = next(iter(guids_of_entry(trace, NPC_YOGG_SARON)), None)
    guardians = {guid for guid in guids_of_entry(trace, NPC_IMMORTAL_GUARDIAN)
                 if (first_seen(trace, [guid]) or 0) >= start - 1000}
    rows = snapshot_rows(trace, roster | guardians | ({yogg} if yogg else set()))
    snaps = [snap for snap in trace.of("snap") if start <= snap["t"] <= stop]

    # Up to the last snapshot anyone on the roster was still alive, so a wipe's tail does not water
    # down the rates.
    alive_end = max((snap["t"] for snap in snaps
                     if any(row[0] in roster and row[5] > 0 for row in snap.get("u", []))), default=stop)
    deaths = sorted(rec["t"] for rec in death_records(trace) if rec.get("g") in roster and start <= rec["t"] <= stop)
    first_death = f"{clock(deaths[0])} (+{(deaths[0] - start) / 1000:.1f} s)" if deaths else "none"
    print(f"  {clock(start)} -> {clock(stop)}, roster alive until {clock(alive_end)}, {len(deaths)} deaths,"
          f" first {first_death}")

    first_station = None
    if snaps:
        crushers = [(row[1], row[2]) for row in snaps[0].get("u", [])
                    if trace.entries.get(row[0]) == NPC_CRUSHER_TENTACLE and row[5] > 0]
        station, _ = ranged_station(crushers)
        near = min((math.dist(PHASE_3_RANGED_SPOT[:2], crusher) for crusher in crushers), default=None)
        first_station = station + (f" (a Crusher {near:.1f} yd from the ranged spot)" if near is not None
                                   and station != "ranged spot" else "")
    crossed = burn_crossing([(row[0], row[6]) for row in rows.get(yogg, []) if start <= row[0] <= stop])
    line = f"{BURN_PCT:.0f}% at +{(crossed - start) / 1000:.1f} s" if crossed else f"never under {BURN_PCT:.0f}%"
    lusts = phase3_lusts(trace, roster, start, stop)
    for when, caster, spell in lusts:
        print(f"  lust               : {SPELL_LUSTS[spell]} by {trace.name(caster)} at +{(when - start) / 1000:.1f} s,"
              f" on {lust_reach(trace.of('aura'), when, spell, roster)}, Yogg {line}")
    if not lusts:
        print(f"  lust               : none in phase 3, Yogg {line}")
    lust_gate = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.lustready"))
    if lust_gate:
        print(f"    yogg.lustready   : {dict(lust_gate)}")

    # A leftover Crusher on the ranged spot kills ranged bots as they walk onto it.
    if first_station:
        print(f"  ranged station     : {first_station} at the start")
    station_notes = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.station")
                                        if start <= rec["t"] <= stop)
    if station_notes:
        print(f"    yogg.station     : {dict(station_notes)}")
    show_phase3_arrival(trace, start, rows, roster)
    show_phase3_melee_spot(trace, start, stop, rows, roster, yogg)

    if yogg and rows.get(yogg):
        line = []
        for when in range(start, alive_end + 1, 10000):
            row = row_before(rows[yogg], when)
            if row:
                line.append(f"{clock(when)} {row[6]:.2f}")
        print(f"  Yogg hp            : {', '.join(line)}")

    print("\n  targets per 10 s, share of alive bots: guardian / tentacle / yogg / none")
    for when in range(start, alive_end, 10000):
        counts: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
        for snap in snaps:
            if not when <= snap["t"] < when + 10000:
                continue
            for row in snap.get("u", []):
                if row[0] not in roster or row[0] in trace.humans or row[5] <= 0 or len(row) <= 7:
                    continue
                role = trace.role(row[0])
                group = "melee" if role in ("melee", "tank") else role
                counts[group][target_kind(row[7], trace.entries.get(row[7]))] += 1
        cells = []
        for group in ("ranged", "melee", "heal"):
            total = sum(counts[group].values())
            if total:
                share = [counts[group][kind] / total for kind in ("guardian", "tentacle", "yogg", "none")]
                cells.append(f"{group} {' '.join(f'{value:.2f}' for value in share)}")
        print(f"    {clock(when)}  {' | '.join(cells)}")

    teleports: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("sp") == SPELL_SIMPLE_TELEPORT:
            teleports[rec.get("s")].append(rec["t"])
    melee_hits = [rec for rec in trace.of("dmg") if rec.get("s") in guardians and rec.get("sp") == 0]
    # The Guardian casts Weakened on itself, and that cast row reaches the file where the aura row may not.
    weakened = {rec.get("d") for rec in trace.of("aura") if rec.get("sp") == SPELL_WEAKENED and not rec.get("r")}
    weakened |= {rec.get("s") for rec in trace.of("cast") if rec.get("sp") == SPELL_WEAKENED}
    # Thorim is not a watched creature, so Titanic Storm never reaches the file. A Guardian that leaves the
    # snapshots at 10% or less while the raid lives is its kill. The sweep drops Guardians once nobody anchors it.
    stormed = 0
    tanks = {guid for guid in roster if trace.role(guid) == "tank"}
    flips = []
    casts_at: dict[int, list[tuple[int, int, str]]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("tgt") in guardians and start <= rec["t"] <= stop:
            casts_at[rec["tgt"]].append((rec["t"], rec.get("s"), trace.spells.get(rec.get("sp"), "")))
    print(f"\n  Immortal Guardians : {len(guardians)}, Weakened {len(weakened & guardians)}")
    for guid in sorted(guardians, key=lambda g: rows[g][0][0] if rows.get(g) else 0):
        own = rows.get(guid)
        if not own:
            continue
        spawned = guardian_spawn(own[0][0], teleports.get(guid, []))
        victim = next((row for row in own if row[8] in roster), None)
        hit = next((rec for rec in melee_hits if rec.get("s") == guid), None)
        lowest = min(row[6] for row in own)
        at_stack = sum(1 for row in own if math.dist(row[2:4], PHASE_3_MELEE_SPOT[:2]) <= PHASE_3_MELEE_GUARDIAN_RANGE)
        gone = own[-1][0] < alive_end - 2000
        stormed += gone and own[-1][6] <= 10
        flip = first_off_tank(own, tanks)
        flip_role = (trace.role(flip[8]) if flip[8] in roster else "other") if flip else ""
        if flip:
            cast = {name for when, caster, name in casts_at[guid]
                    if caster == flip[8] and flip[0] - FLIP_CAUSE_MS <= when <= flip[0]}
            flips.append(((flip[0] - spawned) / 1000, flip_role, flip_cause(flip_role, cast)))
        print(f"    {clock(spawned)}  first victim"
              f" {trace.role(victim[8]) if victim else '-':6} +{max(0, (victim[0] if victim else spawned) - spawned) / 1000:4.1f} s"
              f"  off a tank {flip_role or '-':6} +{max(0, (flip[0] if flip else spawned) - spawned) / 1000:4.1f} s"
              f"  first hit {trace.role(hit['d']) if hit else '-':6}"
              f" +{((hit['t'] if hit else spawned) - spawned) / 1000:4.1f} s  lowest {lowest:5.1f}%"
              f"  at the stack {at_stack * 100 // len(own):3}%  {'gone ' + clock(own[-1][0]) if gone else 'alive'}"
              f"{'  Weakened' if guid in weakened else ''}")
    by_role = collections.Counter(trace.role(rec.get("d")) for rec in melee_hits)
    print(f"    gone at 10% or less (Titanic Storm): {stormed}")
    print(f"    melee hits by victim role: {dict(by_role)}")
    if flips:
        print(f"    first off a tank : {len(flips)} of {len(guardians)}, median"
              f" +{statistics.median(seconds for seconds, _, _ in flips):.1f} s,"
              f" to {dict(collections.Counter(role for _, role, _ in flips))},"
              f" cause {dict(collections.Counter(cause for _, _, cause in flips))}")
    # Without Thorim nothing kills them, so how much of the time they spent at full power is the phase.
    full, weak = guardian_power_shares([row[6] for guid in guardians for row in rows.get(guid, [])
                                        if start <= row[0] <= alive_end and row[6] > 0])
    print(f"    power            : {full:.0%} of Guardian samples at 90% health or more, {weak:.0%} Weakened")
    drains = sorted((rec["t"], rec.get("s", 0), rec.get("d", 0), rec.get("r", 0)) for rec in trace.of("aura")
                    if rec.get("sp") in SPELL_GUARDIAN_DRAIN_LIFE and start <= rec["t"] <= stop)
    channels = drain_life_channels(drains)
    if channels:
        cut = sum(1 for _, _, ms in channels if ms <= DRAIN_CUT_MS)
        full = [(began, caster, ms) for began, caster, ms in channels if ms >= DRAIN_FULL_MS]
        # A kick ready and in reach for the whole channel sat on a bot busy casting. Only at the start says little:
        # the kicker may just be walking in.
        kicks: dict[int, tuple[list[int], int, float]] = {}
        for rec in trace.of("cast"):
            kick = KICK_SPELLS.get(rec.get("sp"))
            if kick and rec.get("s") in roster and rec.get("s") not in trace.humans:
                kicks.setdefault(rec.get("s"), ([], kick[1], kick[2]))[0].append(rec["t"])
        watched = set(kicks) | {caster for _, caster, _ in full}
        stamps = {guid: [row[0] for row in rows.get(guid, [])] for guid in watched}

        def row_at(guid: int, when: int) -> list | None:
            index = bisect.bisect_right(stamps[guid], when)
            return rows[guid][index - 1] if index else None

        def gap(guid: int, caster: int, when: int) -> float | None:
            me, them = row_at(guid, when), row_at(caster, when)
            if not me or not them or me[6] <= 0:
                return None
            return math.dist(me[2:4], them[2:4])

        missed = 0
        for began, caster, ms in full:
            probes = range(began + 1000, began + ms, 1000)
            missed += any(idle_kicker(casts, cooldown, reach, began, began + ms,
                                      [gap(guid, caster, when) for when in probes])
                          for guid, (casts, cooldown, reach) in kicks.items())
        print(f"    Drain Life       : {len(channels)} channels, {cut} cut inside {DRAIN_CUT_MS / 1000:.1f} s,"
              f" {len(full)} ran the full 5 s, {missed} of those with a bot kick ready and in range all through")
        # Each kick saves only the ticks its channel has left, and kicks run on cooldown.
        kick_casts = [(rec["t"], rec.get("tgt", 0)) for rec in trace.of("cast")
                      if rec.get("sp") in KICK_SPELLS and rec.get("s") in roster and rec.get("s") not in trace.humans
                      and start <= rec["t"] <= stop]
        if kick_casts:
            early = kicks_before_channel(kick_casts, [(when, caster) for when, caster, _, removed in drains
                                                      if not removed])
            ages = kick_ages(kick_casts, channels)
            age_text = (f"cut channels kicked a median {statistics.median(ages) / 1000:.1f} s in,"
                        f" {sum(age < DRAIN_TICK_MS for age in ages)} of {len(ages)} before the first tick"
                        if ages else "no cut channel matched")
            print(f"    bot kicks        : {len(kick_casts)} cast, {early} before the channel began (wasted); {age_text}")
        nudges = collections.Counter(str(rec.get("txt", "")).split(" ", 1)[-1] for rec in notes(trace, "yogg.kicknudge")
                                     if start <= rec["t"] <= stop)
        if nudges:
            print(f"    yogg.kicknudge   : {dict(nudges)}")

    # A bot tank's target, and whether its taunt was even available when a Guardian swung at the raid.
    swings = [rec for rec in melee_hits if trace.role(rec.get("d")) != "tank"]
    classes = {member["g"]: member.get("c") for member in trace.header.get("roster", [])}
    bot_tanks = sorted(tanks - set(trace.humans), key=trace.name)
    kit_casts: dict[int, dict[int, list[int]]] = {guid: collections.defaultdict(list) for guid in bot_tanks}
    resets: dict[int, dict[int, list[int]]] = {guid: collections.defaultdict(list) for guid in bot_tanks}
    for rec in trace.of("cast"):
        if rec.get("s") in kit_casts:
            kit_casts[rec["s"]][rec.get("sp")].append(rec["t"])
        if rec.get("sp") == SPELL_VIGILANCE_TAUNT_RESET and rec.get("tgt") in resets:
            resets[rec["tgt"]][355].append(rec["t"])
    cooling = {guid: [taunts_cooling(kit_casts[guid], TANK_TAUNT_KITS.get(classes.get(guid), {}), rec["t"],
                                     resets[guid])
                      for rec in swings] for guid in bot_tanks}
    for guid in bot_tanks:
        kinds = collections.Counter(target_kind(row[8], trace.entries.get(row[8]))
                                    for row in rows.get(guid, []) if start <= row[0] <= alive_end and row[6] > 0)
        total = sum(kinds.values()) or 1
        print(f"  bot tank {trace.name(guid):14}: targets guardian {kinds['guardian'] / total:.2f}"
              f" tentacle {kinds['tentacle'] / total:.2f} yogg {kinds['yogg'] / total:.2f} none {kinds['none'] / total:.2f};"
              f" every taunt it has cooling at {sum(cooling[guid])} of {len(swings)} swings on non-tanks")
    if bot_tanks and swings:
        stamps = {guid: [row[0] for row in rows.get(guid, [])] for guid in bot_tanks}

        def living(guid: int, when: int) -> bool:
            index = bisect.bisect_right(stamps[guid], when)
            return bool(index) and rows[guid][index - 1][6] > 0

        fell = min((rec["t"] for rec in death_records(trace) if rec.get("g") in tanks and rec["t"] >= start),
                   default=stop)
        early = [index for index, rec in enumerate(swings) if rec["t"] < fell]
        dry = sum(1 for index in early
                  if any(living(guid, swings[index]["t"]) for guid in bot_tanks)
                  and all(cooling[guid][index] for guid in bot_tanks if living(guid, swings[index]["t"])))
        print(f"    no bot tank with a taunt ready: {dry} of {len(early)} swings on non-tanks before the first"
              f" tank death")
    held = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.tankhold"))
    if held:
        print(f"    yogg.tankhold    : {dict(held)}")
    show_phase3_tanks(trace, start, alive_end, rows, guardians, tanks, roster)
    show_phase3_army(trace, start, alive_end, rows, guardians, tanks)

    # A Guardian peeled during a gaze goes untaunted until it has swung.
    gazes = [(rec["t"], rec["t"] + LUNATIC_GAZE_MS) for rec in trace.of("cast")
             if rec.get("sp") == SPELL_LUNATIC_GAZE_YOGG and start <= rec["t"] <= alive_end]
    if swings:
        taunt_casts = sorted((rec["t"], rec.get("tgt", 0)) for rec in trace.of("cast")
                             if rec.get("s") in tanks and rec.get("sp") in GUARDIAN_TAUNTS)
        victims = {guid: [(row[0], row[8]) for row in rows.get(guid, [])] for guid in guardians}
        inside, taunted = swings_in_gaze([(rec["t"], rec.get("s", 0), rec.get("d", 0)) for rec in swings],
                                         gazes, taunt_casts, victims)
        print(f"    swings on the raid during a gaze: {inside} of {len(swings)},"
              f" taunted between the turn and the swing {taunted}")

    beacons = [rec["t"] for rec in trace.of("cast") if rec.get("sp") == SPELL_SHADOW_BEACON and start <= rec["t"] <= stop]
    heals = [rec for rec in trace.of("cast") if rec.get("sp") in SPELL_EMPOWERING_SHADOWS and start <= rec["t"] <= stop]
    # What a healed Guardian did to whoever held it: deaths, and the buttons and externals that landed.
    died_at: dict[int, list[int]] = collections.defaultdict(list)
    for rec in death_records(trace):
        died_at[rec.get("g", 0)].append(rec["t"])
    covers: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in trace.of("aura"):
        name = NOVA_DEFENSIVE_AURAS.get(rec.get("sp")) or NOVA_EXTERNALS.get(rec.get("sp"))
        if name and not rec.get("r") and rec.get("d") in roster and start <= rec["t"] <= stop:
            covers[rec.get("d")].append((rec["t"], name))
    hunter_casts = [(rec["t"], rec.get("s"), rec.get("sp"), rec.get("tgt", 0)) for rec in trace.of("cast")
                    if rec.get("sp") in (SPELL_DISTRACTING_SHOT, SPELL_FEIGN_DEATH) and start <= rec["t"] <= stop]
    flows = [(rec["t"], rec.get("d"), -rec.get("a", 0)) for rec in trace.of("dmg")
             if rec.get("d") in tanks and start <= rec["t"] <= stop]
    flows += [(rec["t"], rec.get("d"), rec.get("a", 0) - rec.get("oh", 0)) for rec in trace.of("heal")
              if rec.get("d") in tanks and start <= rec["t"] <= stop]
    # The drags themselves: every taunt at a marked Guardian, the stagers picked before each beacon and the
    # kickers held for the marks.
    drag_taunts = [(rec["t"], rec.get("s"), rec.get("sp"), rec.get("tgt", 0)) for rec in trace.of("cast")
                   if rec.get("sp") in GUARDIAN_TAUNTS | {SPELL_DISTRACTING_SHOT} and rec.get("s") in roster
                   and start <= rec["t"] <= stop]
    by_name = {trace.name(guid): guid for guid in roster}
    stage_picks = [(rec["t"], str(rec.get("txt", ""))[len("pick "):].split()) for rec in notes(trace, "yogg.beaconstage")
                   if str(rec.get("txt", "")).startswith("pick ")]
    kick_notes = [(rec["t"], str(rec.get("txt", ""))) for rec in notes(trace, "yogg.markkick")]
    # How much of the Guardians' healing ran under Mortal Strike's -50%.
    cut_samples = [(rec["t"], str(rec.get("txt", ""))) for rec in notes(trace, "yogg.healcut")]
    drag_notes = notes(trace, "yogg.beacondrag")
    claims = [(rec["t"], rec.get("g", 0)) for rec in drag_notes if rec.get("txt") == "claim"]
    releases = [(rec["t"], rec.get("g", 0)) for rec in drag_notes if rec.get("txt") in ("release", "missed")]
    roster_deaths = [(rec["t"], rec.get("g", 0)) for rec in death_records(trace) if rec.get("g") in roster]
    claim_runs = group_runs([when for when, _ in claims], DRAG_CLAIM_GAP_MS, 0)
    claimed_marks = 0
    every_tank: list[int] = []
    pet_marks: list[int] = []
    print(f"\n  Shadow Beacons     : {len(beacons)}")
    classes = {row["g"]: row.get("c") for row in trace.header.get("roster", [])}
    handbacks: list[tuple[str, float | None]] = []
    bot_tank_rows = {guid: rows.get(guid, []) for guid in tanks - set(trace.humans)}
    marks_seen = 0
    tank_marks = 0
    tank_pulls = 0
    stager_gaps: list[tuple[int, int, float]] = []
    shot_rows: list[tuple[float | None, int]] = []
    fell = min((when for tank in tanks for when in died_at[tank] if when >= start), default=stop)
    lane_notes = [(rec["t"], rec.get("g", 0), str(rec.get("txt", ""))) for rec in notes(trace, "yogg.beaconspot")]
    early_marks = 0
    failed_marks: list[str] = []
    yogg_spot = at(trace, yogg, start) if yogg else None
    for group in group_runs([rec["t"] for rec in heals], 1000, 0):
        casters = [rec for rec in heals if group[0] <= rec["t"] <= group[1]]
        reach = []
        for rec in casters:
            spot = at(trace, rec.get("s"), rec["t"])
            if spot and yogg_spot:
                reach.append(math.dist(spot, yogg_spot))
        before = row_before(rows.get(yogg, []), group[0]) if yogg else None
        after = row_before(rows.get(yogg, []), group[0] + EMPOWERING_SHADOWS_MS) if yogg else None
        change = f"{after[6] - before[6]:+.2f}%" if before and after else "-"
        inside = sum(1 for yards in reach if yards <= EMPOWERING_SHADOWS_RADIUS)
        # The heal lands on every Guardian within 20 yd of a marked one too, which resets the pile.
        marked = {rec.get("s") for rec in casters}
        others: dict[int, tuple[float, float]] = {}
        # Fresh rows only, not health: a Weakened Guardian sits at 1 HP, which the snapshot reads as 0%.
        for guid in guardians - marked:
            row = row_before(rows.get(guid, []), group[0])
            if row and group[0] - row[0] <= 1500:
                others[guid] = (row[2], row[3])
        nearest = []
        spots = []
        for rec in casters:
            spot = at(trace, rec.get("s"), rec["t"])
            if spot:
                spots.append(spot[:2])
                if others:
                    nearest.append(min(math.dist(spot[:2], other) for other in others.values()))
        pile = f", nearest other Guardian {', '.join(f'{yards:.1f}' for yards in nearest)} yd" if nearest else ""
        print(f"    {clock(group[0])}  {len(casters)} heals, Guardians {', '.join(f'{yards:.1f}' for yards in reach)} yd"
              f" from Yogg ({inside} inside {EMPOWERING_SHADOWS_RADIUS:.0f}){pile}, Yogg {change} over the next 20 s")
        # 64486 stacks per caster, so marked Guardians dragged to one spot heal each other.
        stacks = stacked_heals(spots)
        print(f"      marked pairs within {EMPOWERING_SHADOWS_RADIUS:.0f} yd: {(sum(stacks) - len(stacks)) // 2},"
              f" heals each took {stacks}")
        healed = beacon_splash(spots, others)
        if healed:
            changes = []
            for guid in healed:
                then = row_before(rows[guid], group[0])
                later = row_before(rows[guid], group[0] + BEACON_SPLASH_LOOK_MS)
                changes.append(f"{then[6]:.0f} -> {later[6]:.0f}%")
            print(f"      other Guardians it reached: {len(healed)} ({', '.join(changes)}"
                  f" over {BEACON_SPLASH_LOOK_MS // 1000} s)")
        show_beacon_tanks(trace, group[0], marked | set(healed), rows, roster, tanks, flows, covers, died_at)
        mark_at = max((when for when in beacons if when <= group[0]), default=group[0] - 10000)
        picked_at, pick = next(((when, names) for when, names in reversed(stage_picks)
                                if mark_at - 20000 <= when <= mark_at), (0, None))
        if pick is not None:
            stood = []
            for name in pick:
                spot = at(trace, by_name[name], mark_at) if name in by_name else None
                stood.append((name, spot[:2] if spot else None))
            print(f"      staged at the mark: {', '.join(stage_gaps(stood)) or 'nobody'}")
            stager_gaps += [(picked_at, mark_at, stage_gap(lane, spot))
                            for lane, (_, spot) in enumerate(stood[:len(BEACON_LANES)]) if spot]
        run = next(((first, last) for first, last in claim_runs if mark_at - 1000 <= first <= group[0]), None)
        if run:
            claimed_marks += 1
            who, end, dead = drag_wave(claims, releases, roster_deaths, tanks, run[0], run[1], DRAG_CLAIM_CAP_MS)
            standing = [guid for guid in tanks if (row := row_before(rows.get(guid, []), run[0])) and row[6] > 0]
            dragging = len(set(who) & tanks)
            if standing and dragging >= len(standing):
                every_tank.append(len(dead))
            victims = {}
            for guid in guardians - marked:
                row = row_before(rows.get(guid, []), mark_at)
                if row and mark_at - row[0] <= 1500 and row[8]:
                    victims[guid] = row[8]
            piles = pet_piles(victims, trace.owners, set(who))
            if piles:
                pet_marks.append(len(healed))
            print(f"      dragged by: {', '.join(f'{trace.name(guid)} {trace.role(guid)}' for guid in who)};"
                  f" tanks dragging {dragging} of {len(standing)} up; raiders dead to the last release"
                  f" (+{(end - run[0]) / 1000:.1f} s): {len(dead)}; on their pets at the mark:"
                  f" {', '.join(f'{trace.name(owner)} {count}' for owner, count in piles.most_common()) or 'none'}")
        reserve = next((text for when, text in kick_notes
                        if mark_at - 1000 <= when <= mark_at + 3000 and text.startswith("reserve")), None)
        if reserve is not None:
            landed = collections.Counter(text for when, text in kick_notes
                                         if mark_at <= when <= group[0] and text.startswith("kick"))
            print(f"      kick reserve: {reserve[len('reserve '):] or 'nobody'}, kicks on marks {dict(landed)}")
        if cut_samples:
            seconds = heal_cut_seconds(cut_samples, group[0], group[0] + EMPOWERING_SHADOWS_MS)
            print(f"      healing cut over the heal: {heal_cut_line(seconds)}")
        for rec in casters:
            guardian = rec.get("s")
            own = rows.get(guardian, [])
            holder = row_before(own, group[0])
            aimed, pulled = tank_on_drag(own, bot_tank_rows, roster - tanks, mark_at + 1500, group[0])
            marks_seen += 1
            tank_marks += bool(aimed)
            tank_pulls += pulled
            hits = [(hit["t"], hit.get("d", 0), hit.get("a", 0)) for hit in melee_hits if hit.get("s") == guardian]
            exposure = drag_exposure(hits, group[0], DRAG_WATCH_MS)
            parts = []
            for victim, (total, biggest, count) in sorted(exposure.items(), key=lambda item: -item[1][0]):
                if victim in tanks:
                    continue
                died = next((when for when in died_at[victim] if group[0] <= when <= group[0] + DRAG_WATCH_MS), None)
                spent = sorted({name for when, name in covers[victim]
                                if group[0] - BEACON_SPLASH_LOOK_MS <= when <= group[0] + DRAG_WATCH_MS})
                parts.append(f"{trace.name(victim)} {total / 1000:.0f}k in {count} (top {biggest / 1000:.0f}k)"
                             + (f" died +{(died - group[0]) / 1000:.1f} s" if died else "")
                             + (f" used {'/'.join(spent)}" if spent else ""))
            tank_at = next((row[0] for row in own if row[0] >= group[0] and row[8] in tanks), None)
            shots = sum(1 for when, _, spell, aim in hunter_casts if spell == SPELL_DISTRACTING_SHOT and aim == guardian
                        and group[0] - 11000 <= when <= group[0])
            feigns = sum(1 for when, caster, spell, _ in hunter_casts if spell == SPELL_FEIGN_DEATH
                         and group[0] <= when <= group[0] + DRAG_WATCH_MS and holder and caster == holder[8])
            hunter = f", {shots} Distracting Shot, {feigns} Feign Death" if shots or feigns else ""
            shot = max(((when, caster) for when, caster, spell, aim in hunter_casts if spell == SPELL_DISTRACTING_SHOT
                        and aim == guardian and group[0] - 11000 <= when <= group[0]), default=None)
            if shot and (stood := at(trace, shot[1], shot[0])) and (spot := at(trace, guardian, rec["t"])):
                near = [math.dist(stood[:2], row[2:4]) for guid in guardians - marked
                        if (row := row_before(rows.get(guid, []), shot[0])) and shot[0] - row[0] <= 1500
                        and row[6] < SHOT_HEALABLE_PCT]
                shot_rows.append((min(near, default=None), len(beacon_splash([spot[:2]], others))))
            tank = f"+{(tank_at - group[0]) / 1000:.1f} s" if tank_at else "never"
            if holder and holder[8]:
                handbacks.append((holder_kind(holder[8], tanks, classes),
                                  (tank_at - group[0]) / 1000 if tank_at else None))
            print(f"      held by {trace.name(holder[8]) if holder and holder[8] else '-'} at the heal{hunter};"
                  f" a tank had it {tank}; non-tanks hit: {'; '.join(parts) or 'none'}")
            # A missed taunt and a mark's own Drain Life are what kept marks in the pile.
            spans = [(began, began + ms) for began, caster, ms in channels if caster == guardian]
            early_marks += group[0] <= fell
            stood = at(trace, guardian, rec["t"])
            healable = [guid for guid in beacon_splash([stood[:2]] if stood else [], others)
                        if row_before(rows[guid], group[0])[6] < SHOT_HEALABLE_PCT]
            if group[0] <= fell and len(healable) >= SHOT_REACHED and holder:
                who = holder[8]
                lane = next((text for _, guid, text in reversed([note for note in lane_notes if note[0] <= group[0]])
                             if guid == who), "")
                where = at(trace, who, group[0]) if who else None
                behind = f"{math.dist(stood[:2], where[:2]):.0f} yd behind it" if where else "-"
                off = (f", it {math.dist(where[:2], BEACON_DRAG_SPOTS[BEACON_LANES.index(lane)]):.0f} yd off its lane spot"
                       if where and lane in BEACON_LANES and who not in tanks else "")
                drain = mark_drains(channels, guardian, mark_at, group[0])[0]
                failed_marks.append(f"+{(group[0] - start) / 1000:.0f} s reached {len(healable)}: held by"
                                    f" {trace.name(who) if who else '-'} ({holder_kind(who, tanks, classes)}) {lane},"
                                    f" the mark {behind}{off}, Drain Life {drain:.1f} s")
            tried = [f"{trace.name(who)} {trace.spells.get(spell, spell)} {clock(when)}"
                     f" {taunt_outcome(own, when, who, spans)}"
                     for when, who, spell, aim in drag_taunts if aim == guardian and mark_at - 300 <= when <= group[0]]
            seconds, count, cut = mark_drains(channels, guardian, mark_at, group[0])
            print(f"        taunts: {'; '.join(tried) or 'none'}; Drain Life {seconds:.1f} s in {count}"
                  f" channel(s), {cut} cut")
    # A dragger still under a healed Guardian dies there: the time until a tank took it, by who held it.
    back = []
    for kind, count, median, never in handback_summary(handbacks):
        back.append(f"{kind} {count}, " + (f"median +{median:.1f} s" if median is not None else "none back")
                    + (f", {never} never" if never else ""))
    if back:
        print(f"    back on a tank   : {'; '.join(back)}")
    if stager_gaps:
        off_gaze, gazed, off_clear, clear = stage_gaze_split(stager_gaps, [began for began, _ in gazes])
        print(f"    stagers over {STAGE_OFF_YD:.0f} yd off their spot at the mark: with a gaze in the staging"
              f" {off_gaze} of {gazed}, without {off_clear} of {clear}")
    if shot_rows:
        bands = "; ".join(f"{band} {count}, heal reached {SHOT_REACHED}+ others {failed}"
                          for band, (count, failed) in shot_bands(shot_rows).items() if count)
        why = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.beaconshot")
                                  if start <= rec["t"] <= stop)
        print(f"    hunter shots by the nearest Guardian under {SHOT_HEALABLE_PCT:.0f}%: {bands}; yogg.beaconshot"
              f" {dict(why)}")
    if early_marks:
        print(f"    failed marks     : {len(failed_marks)} of {early_marks} before the first tank death healed"
              f" {SHOT_REACHED}+ Guardians under {SHOT_HEALABLE_PCT:.0f}%")
        for text in failed_marks:
            print(f"      {text}")
    taunt_notes = [(rec["t"], rec.get("g", 0)) for rec in drag_notes
                   if rec.get("txt") == "taunt" and start <= rec["t"] <= fell]
    if taunt_notes:
        walk_moves: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
        for rec in trace.of("move"):
            if rec.get("ok") and start <= rec["t"] <= stop:
                walk_moves[rec.get("g", 0)].append((rec["t"], str(rec.get("by", ""))))
        walked, strayed, lane_ms = walks_after_taunt(taunt_notes, walk_moves)
        median = f"median {statistics.median(lane_ms) / 1000:.1f} s" if lane_ms else "none"
        print(f"    first walk after a drag taunt: to the lane {walked - strayed} of {walked}, another node's {strayed};"
              f" to the lane walk {median}, over 1 s {sum(ms > 1000 for ms in lane_ms)}")
    if marks_seen:
        print(f"    a bot tank on a dragged mark: {tank_marks} of {marks_seen} marks, pulled back by it {tank_pulls}")
    if claimed_marks:
        print(f"    every tank dragging: {len(every_tank)} of {claimed_marks} marks, raiders dead inside those"
              f" {sum(every_tank)}")
        print(f"    a dragger's pets held Guardians: {len(pet_marks)} of {claimed_marks} marks, other Guardians"
              f" those heals reached {sum(pet_marks)}")
    drags = collections.Counter(str(rec.get("txt", "")) for rec in drag_notes)
    if drags:
        print(f"    yogg.beacondrag  : {dict(drags)}")
    missed = [(rec["t"], rec.get("g", 0)) for rec in drag_notes if rec.get("txt") == "missed"]
    if missed:
        swings = [(hit["t"], hit.get("s", 0), hit.get("d", 0)) for hit in melee_hits]
        total, swung, ended = missed_verdicts(missed, drag_taunts, swings, channels)
        print(f"    missed taunts    : {total}, the mark on its dragger within {MISSED_SWING_LOOK_MS // 1000} s"
              f" after {swung}, at a Drain Life's end {ended}")
    drag_marks = [(rec["t"], rec.get("g", 0), str(rec.get("txt", ""))) for rec in drag_notes
                  if rec.get("txt") in ("taunt", "shot")]
    if drag_marks:
        pressed: dict[int, list[int]] = collections.defaultdict(list)
        for rec in trace.of("cast"):
            if rec.get("sp") == SPELL_DETERRENCE and rec["t"] <= stop:
                pressed[rec.get("s", 0)].append(rec["t"])
        heal_starts = [group[0] for group in group_runs([rec["t"] for rec in heals], 1000, 0)]
        struck_at: dict[int, list[int]] = collections.defaultdict(list)
        for hit in melee_hits:
            struck_at[hit.get("d", 0)].append(hit["t"])
        total, dead, shots, shot_dead, covered, cooling, struck = dragger_deaths(drag_marks, heal_starts, died_at,
                                                                                 pressed, struck_at)
        print(f"    draggers killed before the heal: {dead} of {total} drag taunts; hunters {shot_dead} of"
              f" {shots} shots, Deterrence pressed on {covered}, cooling at {cooling}, struck before the press"
              f" {struck}")
        cover_rows = [(rec["t"], rec.get("g", 0), str(rec.get("txt", ""))) for rec in notes(trace, "yogg.dragcover")
                      if start <= rec["t"] <= stop]
        def cover_parts(by_cover: dict[tuple[str, str], tuple[int, int]]) -> str:
            return "; ".join(f"{cover} {band} {dead}/{drags}" for (cover, band), (drags, dead)
                             in sorted(by_cover.items(), key=lambda item: (DRAG_COVERS.index(item[0][0])
                                                                            if item[0][0] in DRAG_COVERS else 9,
                                                                            MARK_BANDS.index(item[0][1]))))

        by_cover = drag_cover_deaths(cover_rows, heal_starts, died_at)
        if by_cover:
            print(f"    yogg.dragcover   : killed before the heal / claims, by the dragger's button and the mark's"
                  f" health: {cover_parts(by_cover)}")
        hunters = {guid for guid in roster if classes.get(guid) == CLASS_HUNTER and guid not in trace.humans}
        shot_at: dict[int, list[int]] = collections.defaultdict(list)
        for when, caster, spell, _ in hunter_casts:
            if spell == SPELL_DISTRACTING_SHOT:
                shot_at[caster].append(when)
        busy: dict[int, set[int]] = {}
        for when, _, _ in cover_rows:
            out = {guid for guid in hunters
                   if not (row := row_before(rows.get(guid, []), when)) or row[6] <= 0
                   or any(who == guid and abs(at - when) <= DRAG_CLAIM_GAP_MS for at, who in claims)
                   or any(when - DISTRACTING_SHOT_COOLDOWN_MS < at <= when for at in shot_at[guid])}
            for guardian in guardians:
                row = row_before(rows.get(guardian, []), when)
                if row and when - row[0] <= 1500 and trace.owners.get(row[8], row[8]) in hunters:
                    out.add(trace.owners.get(row[8], row[8]))
            busy[when] = out
        passed = hunters_passed(cover_rows, classes, hunters, pressed, busy)
        if passed:
            skipped = [health for _, _, health, free in passed if free]
            print(f"    hunters passed   : bare paladin/DK claims {len(passed)}, with a free hunter's Deterrence ready"
                  f" {len(skipped)}, of those on 40%+ marks {sum(1 for health in skipped if health >= BEACON_DANGER_PCT)}")
        by_hunter = drag_cover_deaths([row for row in cover_rows if row[1] in hunters], heal_starts, died_at)
        if by_hunter:
            print(f"    hunter claims    : killed before the heal / claims: {cover_parts(by_hunter)}")
    sides = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.beaconspot"))
    if sides:
        print(f"    yogg.beaconspot  : {dict(sides)}")
    for key in ("yogg.dragdef", "yogg.dragext", "yogg.mortalstrike", "yogg.warlockpet", "yogg.beaconbear"):
        picks = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, key) if start <= rec["t"] <= stop)
        if picks:
            print(f"    {key:16} : {dict(picks)}")
    # The rotation's strikes too, which the probe never sees: on Yogg the cut does nothing.
    kinds = {NPC_YOGG_SARON: "Yogg", NPC_IMMORTAL_GUARDIAN: "Guardians"}
    strikes = collections.Counter(kinds.get(trace.entries.get(rec.get("tgt")), "other") for rec in trace.of("cast")
                                  if rec.get("sp") in MORTAL_STRIKE_SPELLS and start <= rec["t"] <= stop)
    if strikes:
        print(f"    Mortal Strike    : {dict(strikes)}")
    if cut_samples:
        print(f"    yogg.healcut     : {heal_cut_line(heal_cut_seconds(cut_samples, start, stop))}")

    # Silences against the Aura Mastery that should have covered them.
    roars = [rec["t"] for rec in trace.of("cast")
             if rec.get("sp") == SPELL_DEAFENING_ROAR and rec.get("s") == yogg and start <= rec["t"] <= stop]
    if roars:
        silences = [(rec["t"], rec.get("d")) for rec in trace.of("aura")
                    if rec.get("sp") == SPELL_DEAFENING_ROAR and not rec.get("r") and rec.get("d") in roster]
        immunes = [(rec["t"], rec.get("d")) for rec in trace.of("aura")
                   if rec.get("sp") == SPELL_AURA_MASTERY_IMMUNE and not rec.get("r") and rec.get("d") in roster]
        masteries = [(rec["t"], rec.get("s")) for rec in trace.of("cast")
                     if rec.get("sp") == SPELL_AURA_MASTERY and rec.get("s") in roster]
        print(f"\n  Deafening Roar     : {len(roars)}")
        for when in roars:
            land = when + ROAR_CAST_MS
            silenced = {guid for t, guid in silences if when <= t <= land + 1500}
            immune = {guid for t, guid in immunes if when - 6000 <= t <= land + 500}
            # Every press, so a second paladin spending its own on the same roar shows.
            presses = [(t, caster) for t, caster in masteries if when - 6000 <= t <= land]
            pressed = ("Aura Mastery by " + ", ".join(f"{trace.name(caster)} at {(t - when) / 1000:+.1f} s"
                                                      for t, caster in presses) if presses else "no Aura Mastery")
            print(f"    {clock(when)}  silenced {len(silenced)}, immune {len(immune)}, {pressed}:"
                  f" {roar_verdict(bool(presses), len(silenced))}")
        presses = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.roar")
                                      if start <= rec["t"] <= stop)
        if presses:
            print(f"    yogg.roar        : {dict(presses)}")

    def inside_gaze(when: int) -> bool:
        return any(first <= when <= last for first, last in gazes)

    if gazes:
        gaze_s = sum(min(last, alive_end) - first for first, last in gazes) / 1000
        rest_s = max((alive_end - start) / 1000 - gaze_s, 0.001)
        casts = [rec["t"] for rec in trace.of("cast") if rec.get("s") in roster and not rec.get("tr")]
        during = sum(1 for when in casts for first, last in gazes if first <= when <= last)
        before = sum(1 for when in casts for first, _ in gazes if first - LUNATIC_GAZE_MS <= when < first)
        heal_in = heal_out = 0
        for rec in trace.of("heal"):
            if rec.get("s") in roster and start <= rec["t"] <= alive_end:
                amount = rec.get("a", 0) - rec.get("oh", 0)
                if inside_gaze(rec["t"]):
                    heal_in += amount
                else:
                    heal_out += amount
        dealt_in = dealt_out = 0
        for guid in roster:
            own = [row for row in rows.get(guid, []) if len(row) > 12 and start - 2000 <= row[0] <= alive_end]
            for previous, row in zip(own, own[1:]):
                if row[0] < start:
                    continue
                gain = max(0, row[12] - previous[12])
                if inside_gaze(row[0]):
                    dealt_in += gain
                else:
                    dealt_out += gain
        print(f"\n  Lunatic Gaze       : {len(gazes)}, {gaze_s:.0f} s of {(alive_end - start) / 1000:.0f}")
        print(f"    cast starts      : {during / len(gazes):.1f} per gaze vs {before / len(gazes):.1f} in the 4 s before")
        print(f"    healing/s        : {heal_in / gaze_s:,.0f} inside vs {heal_out / rest_s:,.0f} outside")
        print(f"    damage/s         : {dealt_in / gaze_s:,.0f} inside vs {dealt_out / rest_s:,.0f} outside")
    picks = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.gaze"))
    if picks:
        print(f"    yogg.gaze        : {dict(picks)}")

    # Where the damage went, by each bot's target and band before each gain. Area damage counts on the
    # target, so a melee bot on Yogg cleaving the pile reads as all Yogg.
    bands: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
    for guid in roster:
        own = [row for row in rows.get(guid, []) if len(row) > 12 and start <= row[0] <= alive_end]
        for previous, row in zip(own, own[1:]):
            gain = row[12] - previous[12]
            if gain <= 0 or gain > 200000:
                continue
            entry = trace.entries.get(previous[8])
            health = None
            if entry == NPC_IMMORTAL_GUARDIAN:
                aimed = row_before(rows.get(previous[8], []), previous[0])
                health = aimed[6] if aimed else None
            bands[trace.role(guid)][damage_band(entry, health, inside_gaze(previous[0]))] += gain
    seconds = max((alive_end - start) / 1000, 0.001)
    order = ("yogg", "over 30", "10-30", "10-30 gaze", "weakened", "tentacle", "guardian ?", "other")

    def split(counter: collections.Counter) -> str:
        whole = sum(counter.values()) or 1
        return "  ".join(f"{band} {counter[band] * 100 / whole:.0f}%" for band in order if counter[band])

    everyone = sum(bands.values(), collections.Counter())
    if everyone:
        print(f"\n  damage split by each bot's target: {sum(everyone.values()) / seconds / 1000:.0f}k/s  {split(everyone)}")
        for role in ("ranged", "melee", "tank", "heal"):
            if sum(bands[role].values()) >= 1000 * seconds:
                print(f"    {role:6}           : {sum(bands[role].values()) / seconds / 1000:.1f}k/s  {split(bands[role])}")
    show_phase3_area(trace, start, alive_end, rows, roster, tanks, guardians, yogg)
    show_phase3_yogg_dots(trace, start, alive_end, rows, roster, yogg)
    show_phase3_burst(trace, start, alive_end, roster)

    healers = [guid for guid in roster if trace.role(guid) == "heal" and guid not in trace.humans]
    if healers and yogg_spot:
        print(f"\n  healers: median distance to the melee spot, facing away from Yogg during gazes")
        for guid in healers:
            own = [row for row in rows.get(guid, []) if start <= row[0] <= alive_end and row[6] > 0]
            if not own:
                continue
            spot = statistics.median(math.dist(row[2:4], PHASE_3_MELEE_SPOT[:2]) for row in own)
            gazing = [row for row in own if inside_gaze(row[0])]
            away = sum(1 for row in gazing if facing_away(row[5], row[2:4], yogg_spot))
            share = f"{away * 100 // len(gazing)}% of {len(gazing)}" if gazing else "-"
            print(f"    {trace.name(guid):14} {spot:5.1f} yd  away {share}")
    show_phase3_healers(trace, start, alive_end, rows, roster)

    show_phase3_leftovers(trace, start, alive_end)
    show_phase3_pets(trace, start, alive_end, rows.get(yogg, []) if yogg else [])


def pet_target_kind(entry: int | None) -> str:
    if not entry:
        return "none"
    if entry == NPC_YOGG_SARON:
        return "Yogg"
    if entry in (NPC_IMMORTAL_GUARDIAN, NPC_MARKED_IMMORTAL_GUARDIAN):
        return "Guardian"
    return TENTACLE_NAMES.get(entry, "other")


def pet_seconds(samples: list[tuple[int, list[str]]], end: int, cap_ms: int = 1000) -> collections.Counter:
    out: collections.Counter = collections.Counter()
    for index, (when, kinds) in enumerate(samples):
        upto = samples[index + 1][0] if index + 1 < len(samples) else end
        seconds = max(0, min(upto - when, cap_ms)) / 1000
        for kind in kinds:
            out[kind] += seconds
    return out


def show_phase3_pets(trace: Trace, start: int, stop: int, yogg_rows: list[list]) -> None:
    roster = roster_guids(trace)
    pets = {guid for guid, owner in trace.owners.items() if owner in roster and guid >> 32 == PROPER_PET_TAG}
    if not pets:
        return
    crossed = burn_crossing([(row[0], row[6]) for row in yogg_rows if start <= row[0] <= stop])
    end = crossed if crossed is not None else stop
    samples = []
    for snap in trace.of("snap"):
        if start <= snap["t"] <= end:
            samples.append((snap["t"], [pet_target_kind(trace.entries.get(row[7]) if row[7] else None)
                                        for row in snap.get("u", [])
                                        if row[0] in pets and len(row) > 7 and row[5] > 0]))
    split = pet_seconds(samples, end)
    total = sum(split.values())
    if not total:
        return
    shares = ", ".join(f"{kind} {seconds * 100 / total:.0f}%" for kind, seconds in split.most_common())
    label = f"to {BURN_PCT:.0f}% (+{(end - start) / 1000:.0f} s)" if crossed is not None else "to the end"
    print(f"\n  proper pets {label}: {total:.0f} pet-s, {shares}")
    guard = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.petguard")
                                if start <= rec["t"] <= stop)
    if guard:
        print(f"    yogg.petguard    : {dict(guard)}")


PET_IDLE_PER_MIN = 2.0
PET_MIN_SAMPLE_MS = 20000


def summon_split(pets: list[tuple[int, float]], pull: int = 0) -> dict[str, tuple[int, float, int]]:
    out = {}
    for label, group in (("before", [rate for born, rate in pets if born < pull]),
                         ("during", [rate for born, rate in pets if born >= pull])):
        idle = sum(1 for rate in group if rate < PET_IDLE_PER_MIN)
        out[label] = (len(group), statistics.median(group) if group else 0.0, idle)
    return out


def show_pets(trace: Trace) -> None:
    print(f"PETS (proper pets in phase 3 to {BURN_PCT:.0f}%: their own casts on enemies and on Yogg, by summon time)")
    span = next(((start, stop) for phase, start, stop in phase_spans(trace) if phase == 3), None)
    yogg = set(guids_of_entry(trace, NPC_YOGG_SARON))
    if not span or not yogg:
        print("  phase 3 never reached")
        return
    start, stop = span
    roster = roster_guids(trace)
    pets = {guid: owner for guid, owner in trace.owners.items() if owner in roster and guid >> 32 == PROPER_PET_TAG}
    rows = snapshot_rows(trace, set(pets) | yogg)
    series = sorted((row[0], row[6]) for guid in yogg for row in rows.get(guid, []) if start <= row[0] <= stop)
    end = burn_crossing(series) or stop
    casts: collections.Counter = collections.Counter()
    on_yogg: collections.Counter = collections.Counter()
    for rec in trace.of("cast"):
        target = rec.get("tgt")
        if (rec.get("s") in pets and start <= rec["t"] <= end and target and not is_player(target)
                and not is_player(trace.owners.get(target, 0))):
            casts[rec["s"]] += 1
            on_yogg[rec["s"]] += target in yogg
    autocast: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in notes(trace, "yogg.petautocast"):
        autocast[rec.get("g")].append((rec["t"], str(rec.get("txt", ""))))

    found = []
    for pet, owner in sorted(pets.items(), key=lambda item: (trace.name(item[1]), item[0])):
        own = [row for row in rows.get(pet, []) if start <= row[0] <= end and row[6] > 0]
        if len(own) < 2 or own[-1][0] - own[0][0] < PET_MIN_SAMPLE_MS:
            continue
        born = rows[pet][0][0]
        alive = own[-1][0] - own[0][0]
        rate = casts[pet] * 60000 / alive
        found.append((born, rate))
        flips = [f"{text} {clock(when)}" for when, text in autocast.get(owner, []) if when >= born - 1000][:3]
        when = "before the pull" if born < 0 else f"at {clock(born)}"
        print(f"  {trace.name(pet):26} summoned {when:16} {rate:5.1f}/min ({on_yogg[pet] * 60000 / alive:.1f} on Yogg)"
              f"{'  idle' if rate < PET_IDLE_PER_MIN else ''}" + (f"  yogg.petautocast: {', '.join(flips)}" if flips else ""))
    split = summon_split(found)
    for label, text in (("before", "summoned before the pull"), ("during", "summoned in the fight")):
        count, median, idle = split[label]
        if count:
            print(f"  {text:25}: {count}, median {median:.1f}/min, idle {idle}")


CASTER_FORM_MANA_FLOOR = 65.0
BATTLE_REZ_NAMES = ("Rebirth", "Reincarnation", "Soulstone Resurrection")
REBIRTH_REACH = 28.5
REBIRTH_CRUSHER_CLEAR = 11.0
REBIRTH_STEP_MS = 1000
REBIRTH_SAMPLE_MS = 1500
BEAR_FORMS = (9634, 5487)


def rebirth_seconds(bear: list[list], bodies: dict[int, list[list]], holders: dict[int, list[list]], crushers: set,
                    start: int, stop: int) -> int:
    def indexed(rows: list[list]) -> tuple[list[int], list[list]]:
        return [row[0] for row in rows], rows

    def sample(track: tuple[list[int], list[list]], when: int) -> list | None:
        index = bisect.bisect_right(track[0], when)
        row = track[1][index - 1] if index else None
        return row if row and when - row[0] <= REBIRTH_SAMPLE_MS else None

    def holds(guid: int, row: list | None, own: list) -> bool:
        if not row or row[6] <= 0:
            return False
        return row[8] == own[1] or (guid in crushers and math.dist(row[2:4], own[2:4]) <= REBIRTH_CRUSHER_CLEAR)

    bear_track = indexed(bear)
    body_tracks = [indexed(rows) for rows in bodies.values()]
    holder_tracks = {guid: indexed(rows) for guid, rows in holders.items()}
    count = 0
    for when in range(start, stop, REBIRTH_STEP_MS):
        own = sample(bear_track, when)
        if not own or own[6] <= 0:
            continue
        near = [row for track in body_tracks if (row := sample(track, when)) and row[6] <= 0
                and math.dist(row[2:5], own[2:5]) <= REBIRTH_REACH]
        if near and not any(holds(guid, sample(track, when), own) for guid, track in holder_tracks.items()):
            count += 1
    return count


def fails_under_floor(fails: list[int], mana: list[tuple[int, float]],
                      floor: float = CASTER_FORM_MANA_FLOOR) -> tuple[int, int]:
    stamps = [when for when, _ in mana]
    under = 0
    for when in fails:
        index = bisect.bisect_right(stamps, when) - 1
        under += index >= 0 and mana[index][1] <= floor
    return len(fails), under


def show_tank_rebirth(trace: Trace, roster: set, cut: int) -> None:
    ring = next((start for phase, start, _ in phase_spans(trace) if phase == 2), None)
    classes = {row["g"]: row.get("c") for row in trace.header.get("roster", [])}
    bears = sorted((guid for guid in roster if trace.role(guid) == "tank" and classes.get(guid) == CLASS_DRUID
                    and guid not in trace.humans), key=trace.name)
    if ring is None or not bears:
        return
    crushers = set(guids_of_entry(trace, NPC_CRUSHER_TENTACLE))
    holders = crushers | set(guids_of_entry(trace, NPC_GUARDIAN))
    rows = snapshot_rows(trace, set(roster) | holders)
    rebirths = {spell for spell, name in trace.spells.items() if name == "Rebirth"}
    died = [(rec["t"], rec["g"]) for rec in death_records(trace) if rec.get("g") in bears]
    for guid in bears:
        own = [rec for rec in trace.of("cast") if rec.get("s") == guid and rec.get("sp") in rebirths
               and ring <= rec["t"] < cut]
        first = min((rec["t"] for rec in own), default=cut)
        said = [str(rec.get("txt", "")) for rec in notes(trace, "yogg.tankrez") if rec.get("g") == guid]
        chance = rebirth_seconds(rows.get(guid, []), {other: rows[other] for other in roster
                                                      if other != guid and other in rows},
                                 {mob: rows[mob] for mob in holders if mob in rows}, crushers, ring, first)
        out = [gap for spell in BEAR_FORMS for gap in
               form_gaps([(rec["t"], bool(rec.get("r"))) for rec in trace.of("aura")
                          if rec.get("d") == guid and rec.get("sp") == spell],
                         [when for when, who in died if who == guid], cut) if ring <= gap[0] < cut]
        struck = sum(1 for rec in trace.of("dmg") if rec.get("d") == guid and rec.get("s") in holders
                     and any(begin <= rec["t"] <= end for begin, end in out))
        casts = ", ".join(f"{clock(rec['t'])} on {trace.name(rec['tgt'])} ({trace.role(rec['tgt'])})"
                          for rec in own if rec.get("tgt")) or "none"
        print(f"  bear tank {trace.name(guid)}: Rebirth in phase 2 {casts}; a body in reach with nothing on it {chance} s"
              f" {'before it' if own else 'and none cast'}; out of its form {len(out)} times,"
              f" {sum(end - begin for begin, end in out) / 1000:.1f} s, hit {struck} times there;"
              f" yogg.tankrez {said or 'none'}")


def show_rez(trace: Trace) -> None:
    print("REZ (battle rezzes and the dead before phase 3)")
    span = next(((start, stop) for phase, start, stop in phase_spans(trace) if phase == 3), None)
    roster = roster_guids(trace)
    cut = span[0] if span else max((rec["t"] for rec in trace.of("snap")), default=0)
    deaths = [rec for rec in death_records(trace) if rec.get("g") in roster and rec["t"] < cut]
    roles = collections.Counter(trace.role(rec["g"]) for rec in deaths)
    print(f"  deaths before {'phase 3' if span else 'the end'}: {len(deaths)} {dict(roles)}")

    rezzes = {spell for spell, name in trace.spells.items() if name in BATTLE_REZ_NAMES}
    for rec in sorted(trace.of("cast"), key=lambda rec: rec["t"]):
        if rec.get("sp") in rezzes and rec.get("s") in roster:
            target = rec.get("tgt")
            onto = f" -> {trace.name(target)} ({trace.role(target)})" if target and target != rec["s"] else ""
            phase = "phase 3" if span and rec["t"] >= span[0] else "before phase 3"
            print(f"    {clock(rec['t'])} {trace.spells[rec['sp']]:23} {trace.name(rec['s'])} ({trace.role(rec['s'])})"
                  f"{onto}, {phase}")

    tries: dict[int, list[int]] = {}
    for rec in trace.of("act"):
        if rec.get("a") == "rebirth" and rec.get("g") in roster and trace.role(rec["g"]) != "tank":
            fails = tries.setdefault(rec["g"], [])
            if rec.get("vd") == "FAILED":
                fails.append(rec["t"])
    rows = snapshot_rows(trace, set(tries))
    for guid in sorted(tries, key=trace.name):
        fails = tries[guid]
        mana = [(row[0], row[7]) for row in rows.get(guid, []) if len(row) > 7]
        total, under = fails_under_floor(fails, mana)
        shifts = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "raid.rebirthform")
                                     if rec.get("g") == guid)
        first = f", first {clock(fails[0])}" if fails else ""
        print(f"  {trace.name(guid):14} ({trace.role(guid)}): Rebirth failed {total}{first}, {under} at or under"
              f" {CASTER_FORM_MANA_FLOOR:.0f}% mana" + (f"; raid.rebirthform {dict(shifts)}" if shifts else ""))

    show_tank_rebirth(trace, roster, cut)
    if span:
        start = span[0]
        own = snapshot_rows(trace, roster)
        dead = [guid for guid in roster if (before := [row for row in own.get(guid, []) if row[0] <= start])
                and before[-1][6] <= 0]
        by_role = collections.Counter(trace.role(guid) for guid in dead)
        names = ", ".join(sorted(trace.name(guid) for guid in dead))
        print(f"  dead when phase 3 opened: {len(dead)} {dict(by_role)}" + (f"  {names}" if names else ""))


PET_FAR_CORRUPTOR_PCT = 50.0
PHASE_3_STATION_REACH = PHASE_3_STATION_RADIUS + 28.5


def phase3_leftovers(rows: dict[int, list[list]], start: int) -> list[tuple[int, list, list, bool]]:
    out = []
    for guid, own in rows.items():
        before = [row for row in own if row[0] <= start]
        after = [row for row in own if row[0] >= start]
        at = before[-1] if before else (after[0] if after else None)
        if at and after and at[6] > 0:
            out.append((guid, at, after[-1], not before))
    return out


def pet_skips_far(entry: int, pct: float, spot: tuple[float, float], thorim: bool = False) -> bool:
    return (not thorim and entry == NPC_CORRUPTOR_TENTACLE and pct > PET_FAR_CORRUPTOR_PCT
            and math.dist(spot, PHASE_3_RANGED_SPOT[:2]) > PHASE_3_STATION_REACH)


CHARGE_ACTIONS = ("charge", "intercept", "feral charge - bear", "feral charge - cat")


def charges_onto(acts: list[tuple[int, int, str]], targets: dict[int, list[list]],
                 guid: int) -> list[tuple[int, int, str]]:
    out = []
    for when, bot, verdict in acts:
        rows = targets.get(bot, [])
        index = bisect.bisect_left([row[0] for row in rows], when)
        row = rows[min(index, len(rows) - 1)] if rows else None
        if row and len(row) > 8 and row[8] == guid:
            out.append((when, bot, verdict))
    return out


def show_phase3_leftovers(trace: Trace, start: int, stop: int) -> None:
    """The tentacles phase 2 left standing: where each one ended, and how long Diminish Power, the
    Crusher's 20% off the raid's damage, sat on the average raider while it lived."""
    tentacles = {guid: entry for entry in TENTACLE_NAMES for guid in guids_of_entry(trace, entry)}
    rows = snapshot_rows(trace, set(tentacles))
    left = phase3_leftovers(rows, start)

    roster = roster_guids(trace)
    if left:
        # Owners rank every Guardian above these, so pets are the ones meant to take them.
        pets = {guid for guid, owner in trace.owners.items() if owner in roster}
        leftover_guids = {guid for guid, _, _, _ in left}
        on: dict[int, set] = collections.defaultdict(set)
        stamps: list[int] = []
        counts: dict[int, list[int]] = {guid: [] for guid in leftover_guids}
        for snap in trace.of("snap"):
            if start <= snap["t"] <= stop:
                stamps.append(snap["t"])
                here: collections.Counter = collections.Counter()
                for row in snap.get("u", []):
                    if row[0] in pets and len(row) > 7 and row[7] in leftover_guids:
                        on[row[7]].add(row[0])
                        here[row[7]] += 1
                for guid in leftover_guids:
                    counts[guid].append(here[guid])
        first_mark = next((rec["t"] for rec in trace.of("cast")
                           if rec.get("sp") == SPELL_SHADOW_BEACON and start <= rec["t"] <= stop), stop)

        # A beacon heal reaching a leftover undoes whatever went into it, so it has to die between two.
        heal_casts = [rec["t"] for rec in trace.of("cast")
                      if rec.get("sp") in SPELL_EMPOWERING_SHADOWS and start <= rec["t"] <= stop]
        heal_times = [first for first, _ in group_runs(heal_casts, 1000, 0)]
        thorim = "Thorim" in keepers_from_auras(rec.get("sp") for rec in trace.of("aura")
                                                if rec.get("sp") in KEEPER_PASSIVES)
        acts = [(rec["t"], rec["g"], str(rec.get("vd", ""))) for rec in trace.of("act")
                if rec.get("a") in CHARGE_ACTIONS and rec.get("g") in roster and start <= rec["t"] <= stop]
        targets = snapshot_rows(trace, {bot for _, bot, _ in acts})

        print(f"\n  phase 2 leftovers  : {len(left)}")
        for guid, at, last, late in sorted(left, key=lambda item: item[2][0]):
            # Sampling stops with the anchor, so a tentacle going quiet is not a kill: only one sampled
            # at the bottom of its health bar is.
            fate = f"killed at +{(last[0] - start) / 1000:.1f} s" if last[6] <= LEFTOVER_DEAD_PCT else "still up"
            names = ", ".join(sorted(trace.name(pet) for pet in on[guid])) or "none"
            healed = beacon_heal_rises([(row[0], row[6]) for row in rows[guid]], heal_times)
            before, after = weighted_counts(stamps, counts[guid], first_mark)
            spot = (at[2], at[3])
            seen = f" (first seen +{(at[0] - start) / 1000:.1f} s)" if late else ""
            skips = pet_skips_far(tentacles[guid], at[6], spot, thorim)
            skip = ", out of reach over 50%: pets skip it" if skips else ""
            print(f"    {TENTACLE_NAMES[tentacles[guid]]:11} {at[6]:5.1f}% at phase 3{seen},"
                  f" {math.dist(spot, PHASE_3_RANGED_SPOT[:2]):.0f} yd from the ranged spot{skip};"
                  f" last seen {clock(last[0])} at {last[6]:.1f}%, {fate}; healed by {healed} beacon(s);"
                  f" pets on it: {names}")
            if before or after:
                print(f"      pet-s on it    : {before:.0f} before the first mark, {after:.0f} from it")
            charges = charges_onto(acts, targets, guid)
            ran = [f"{trace.name(bot)} +{(when - start) / 1000:.1f} s" for when, bot, verdict in charges
                   if verdict == "OK"]
            if charges:
                print(f"      charges onto it: {len(ran)} ran ({', '.join(ran) or 'none'}),"
                      f" {len(charges) - len(ran)} not run")
        spent = sum(1 for rec in notes(trace, "yogg.petguard")
                    if rec.get("txt") == "spent" and start <= rec["t"] <= stop)
        if spent:
            print(f"    yogg.petguard    : {spent} spent rows (pets sent off a spent leftover)")

    applied = [(rec["t"], rec.get("d", 0), bool(rec.get("r"))) for rec in trace.of("aura")
               if rec.get("sp") == SPELL_DIMINISH_POWER and rec.get("d") in roster]
    if applied and stop > start and roster:
        share = aura_seconds(applied, start, stop) / ((stop - start) / 1000.0) / len(roster)
        print(f"    Diminish Power on the average raider: {share * 100:.0f}% of phase 3")


def burn_crossing(series: list[tuple[int, float]], pct: float = BURN_PCT) -> int | None:
    return next((when for when, hp in series if hp < pct), None)


def burn_lust(lusts: list[tuple[int, int, int]], crossed: int) -> tuple[int, int, int] | None:
    return next((cast for cast in lusts if cast[0] >= crossed - LUST_BURN_LEAD_MS), None)


def fall_rate(series: list[tuple[int, float]], start: int, stop: int) -> float | None:
    stamps = [when for when, _ in series]
    first = bisect.bisect_right(stamps, start)
    last = bisect.bisect_right(stamps, stop)
    if not first or last <= first:
        return None
    (began, high), (ended, low) = series[first - 1], series[last - 1]
    return (high - low) / ((ended - began) / 1000) if ended > began else None


def in_front(spot: tuple[float, float], facing: float, other: tuple[float, float]) -> bool:
    bearing = math.atan2(other[1] - spot[1], other[0] - spot[0])
    return abs((bearing - facing + math.pi) % (2 * math.pi) - math.pi) <= math.pi / 2


def facing_split(samples: list[tuple[bool, bool, int]], hits: list[tuple[bool, bool, int]]) -> dict:
    out: dict = {}
    for gaze, front, ms in samples:
        sec, n, dealt = out.get((gaze, front), (0.0, 0, 0))
        out[(gaze, front)] = (sec + ms / 1000, n, dealt)
    for gaze, front, amount in hits:
        sec, n, dealt = out.get((gaze, front), (0.0, 0, 0))
        out[(gaze, front)] = (sec, n + 1, dealt + amount)
    return out


def show_facing(trace: Trace) -> None:
    print(f"TANK FACING (live Guardians on each tank within {FACING_REACH:.0f} yd, phase 3 to the first tank death)")
    span = next(((start, stop) for phase, start, stop in phase_spans(trace) if phase == 3), None)
    if not span:
        print("  phase 3 never reached")
        return
    start, stop = span
    roster = roster_guids(trace)
    tanks = sorted((guid for guid in roster if trace.role(guid) == "tank"), key=trace.name)
    stop = min((rec["t"] for rec in death_records(trace) if rec.get("g") in tanks and start <= rec["t"] <= stop),
               default=stop)
    guardians = guids_of_entry(trace, NPC_IMMORTAL_GUARDIAN) | guids_of_entry(trace, NPC_MARKED_IMMORTAL_GUARDIAN)
    gazes = [(rec["t"], rec["t"] + LUNATIC_GAZE_MS) for rec in trace.of("cast")
             if rec.get("sp") == SPELL_LUNATIC_GAZE_YOGG and start - LUNATIC_GAZE_MS <= rec["t"] <= stop]

    def gazing(when: int) -> bool:
        return any(first <= when < last for first, last in gazes)

    frames = [snap for snap in trace.of("snap") if start <= snap["t"] <= stop]
    stamps = [snap["t"] for snap in frames]
    samples: dict[int, list] = {guid: [] for guid in tanks}
    for index, snap in enumerate(frames[:-1]):
        step = frames[index + 1]["t"] - snap["t"]
        if step > 1000:
            continue
        rows = {row[0]: row for row in snap.get("u", [])}
        for guid in guardians:
            row = rows.get(guid)
            if not row or len(row) < 8 or row[7] not in samples or row[5] < GUARDIAN_WEAKENED_PCT:
                continue
            tank = rows.get(row[7])
            if tank and math.hypot(tank[1] - row[1], tank[2] - row[2]) <= FACING_REACH:
                samples[row[7]].append((gazing(snap["t"]), in_front((tank[1], tank[2]), tank[4], (row[1], row[2])),
                                        step))
    hits: dict[int, list] = {guid: [] for guid in tanks}
    for rec in trace.of("dmg"):
        if rec.get("sp") or rec.get("s") not in guardians or rec.get("d") not in hits or not start <= rec["t"] < stop:
            continue
        index = bisect.bisect_right(stamps, rec["t"]) - 1
        if index < 0:
            continue
        rows = {row[0]: row for row in frames[index].get("u", [])}
        tank, guardian = rows.get(rec["d"]), rows.get(rec["s"])
        if tank and guardian and guardian[5] >= GUARDIAN_WEAKENED_PCT:
            hits[rec["d"]].append((gazing(rec["t"]), in_front((tank[1], tank[2]), tank[4], (guardian[1], guardian[2])),
                                   rec.get("a", 0) + rec.get("ab", 0)))

    for guid in tanks:
        split = facing_split(samples[guid], hits[guid])
        human = " (human)" if guid in trace.humans else ""
        print(f"  {trace.name(guid)}{human}")
        for gaze in (False, True):
            seconds = {front: split.get((gaze, front), (0.0, 0, 0)) for front in (True, False)}
            total = seconds[True][0] + seconds[False][0]
            if not total:
                continue
            parts = []
            for front in (True, False):
                sec, n, dealt = seconds[front]
                rate = f"{n / sec:.2f} hits/s, {dealt / sec / 1000:.1f}k/s" if sec else "-"
                parts.append(f"{'front' if front else 'behind'} {sec:5.0f} s ({sec / total:.0%}) {rate}")
            print(f"    {'gaze' if gaze else 'out '}  " + "   ".join(parts))
        turns = [rec for rec in notes(trace, "yogg.pileface") if rec.get("g") == guid and start <= rec["t"] <= stop]
        if turns:
            print(f"    yogg.pileface    : {len(turns)} turns")
    gaze_rows = collections.Counter(rec.get("txt") for rec in notes(trace, "yogg.gaze")
                                    if rec.get("g") in tanks and start <= rec["t"] <= stop)
    if gaze_rows:
        print(f"  yogg.gaze on tanks : {dict(gaze_rows)}")
    holds = collections.Counter(rec.get("txt") for rec in notes(trace, "yogg.tankhold")
                                if rec.get("txt") in ("attack", "pile attack") and start <= rec["t"] <= stop)
    if holds:
        print(f"  yogg.tankhold      : {dict(holds)}")


def show_burn(trace: Trace) -> None:
    print(f"BURN (ranged leave the Guardians once Yogg is under {BURN_PCT:.0f}%)")
    span = next(((start, stop) for phase, start, stop in phase_spans(trace) if phase == 3), None)
    yogg = next(iter(guids_of_entry(trace, NPC_YOGG_SARON)), None)
    if not span or not yogg:
        print("  phase 3 never reached")
        return
    start, stop = span

    roster = roster_guids(trace)
    guardians = {guid for guid in guids_of_entry(trace, NPC_IMMORTAL_GUARDIAN)
                 if (first_seen(trace, [guid]) or 0) >= start - 1000}
    rows = snapshot_rows(trace, roster | guardians | {yogg})
    series = [(row[0], row[6]) for row in rows.get(yogg, []) if start <= row[0] <= stop]
    alive_end = max((row[0] for guid in roster for row in rows.get(guid, [])
                     if start <= row[0] <= stop and row[6] > 0), default=stop)
    ends = trace.of("end")
    outcome = ends[-1].get("out", "?") if ends else "cut short"
    lowest = min((hp for _, hp in series if hp > 0), default=None)
    crossed = burn_crossing(series)
    tail = f", Yogg lowest {lowest:.2f}%" if lowest is not None and outcome != "kill" else ""
    end_text = f"{outcome} at {clock(ends[-1]['t'])}" if ends else outcome
    if crossed is None:
        print(f"  Yogg never under {BURN_PCT:.0f}%; end: {end_text}{tail}")
        return
    print(f"  Yogg under {BURN_PCT:.0f}% at {clock(crossed)} (+{(crossed - start) / 1000:.1f} s into phase 3);"
          f" end: {end_text}{tail}")

    tanks = sorted((guid for guid in roster if trace.role(guid) == "tank"), key=trace.name)
    deaths = death_records(trace)
    fell = []
    first_fall = None
    for guid in tanks:
        own = [rec["t"] for rec in deaths if rec.get("g") == guid and start <= rec["t"] <= stop]
        died = next((when for when in own if when >= crossed), None)
        if died is not None:
            first_fall = died if first_fall is None else min(first_fall, died)
        else:
            died = max(own, default=None)
        fell.append(f"{trace.name(guid)} {(died - crossed) / 1000:+.1f} s" if died is not None
                    else f"{trace.name(guid)} alive")

    before = fall_rate(series, max(start, crossed - BURN_LOOK_MS), crossed)
    after = fall_rate(series, crossed, min(stop, alive_end, first_fall or alive_end))
    rates = [f"{rate:.2f}%/s" if rate is not None else "-" for rate in (before, after)]
    print(f"  Yogg's fall        : {rates[0]} in the {BURN_LOOK_MS // 1000} s before,"
          f" {rates[1]} after until the first tank death")
    print(f"  from {BURN_PCT:.0f}%           : tank deaths {', '.join(fell) or 'no tanks'};"
          f" roster alive until {(alive_end - crossed) / 1000:+.1f} s")
    lusts = phase3_lusts(trace, roster, start, stop)
    lust = burn_lust(lusts, crossed)
    if lust:
        when, caster, spell = lust
        living = sum(1 for guid in roster if (row := row_before(rows.get(guid, []), when)) and row[6] > 0)
        print(f"  lust               : {SPELL_LUSTS[spell]} by {trace.name(caster)} at {(when - crossed) / 1000:+.1f} s,"
              f" on {lust_reach(trace.of('aura'), when, spell, roster)} of {living} living")
    else:
        last = f", the last at {(lusts[-1][0] - crossed) / 1000:+.1f} s" if lusts else " in phase 3"
        print(f"  lust               : none from {BURN_PCT:.0f}%{last}")

    aims: collections.Counter = collections.Counter()
    for guid in roster:
        if trace.role(guid) != "ranged" or guid in trace.humans:
            continue
        for row in rows.get(guid, []):
            if crossed <= row[0] <= alive_end and row[6] > 0 and len(row) > 8:
                aims[target_kind(row[8], trace.entries.get(row[8]))] += 1
    total = sum(aims.values()) or 1
    late = [row[6] for guid in guardians for row in rows.get(guid, []) if crossed <= row[0] <= alive_end and row[6] > 0]
    early = [row[6] for guid in guardians for row in rows.get(guid, [])
             if crossed - BURN_LOOK_MS <= row[0] < crossed and row[6] > 0]
    print(f"  ranged bots after  : guardian {aims['guardian'] / total:.2f} tentacle {aims['tentacle'] / total:.2f}"
          f" yogg {aims['yogg'] / total:.2f} none {aims['none'] / total:.2f};"
          f" Guardians at 90%+ {guardian_power_shares(early)[0]:.0%} before, {guardian_power_shares(late)[0]:.0%} after")
    burning = [rec for rec in notes(trace, "yogg.burn") if rec.get("txt") == "burn" and rec["t"] >= start]
    if burning:
        print(f"    yogg.burn on {len({rec.get('g') for rec in burning})} bots, first {clock(burning[0]['t'])}")


def burn_span(when: int, heals: list[int], gazes: list[tuple[int, int]], heal_ms: int = EMPOWERING_SHADOWS_MS) -> str:
    if any(first <= when < last for first, last in gazes):
        return "gaze"
    return "heal" if any(at <= when < at + heal_ms for at in heals) else "rest"


def burn_melee_split(steps: list[tuple[int, str, int]], heals: list[int],
                     gazes: list[tuple[int, int]]) -> dict[str, dict[str, tuple[int, int]]]:
    split: dict[str, dict[str, tuple[int, int]]] = collections.defaultdict(dict)
    for when, kind, dealt in steps:
        span = split[burn_span(when, heals, gazes)]
        count, total = span.get(kind, (0, 0))
        span[kind] = (count + 1, total + dealt)
    return dict(split)


def show_burn_melee(trace: Trace) -> None:
    print(f"MELEE UNDER {BURN_PCT:.0f}% (out of a gaze they stay on Yogg; to the first tank death from there)")
    span = next(((start, stop) for phase, start, stop in phase_spans(trace) if phase == 3), None)
    yogg = next(iter(guids_of_entry(trace, NPC_YOGG_SARON)), None)
    if not span or not yogg:
        print("  phase 3 never reached")
        return
    start, stop = span
    roster = roster_guids(trace)
    tanks = {guid for guid in roster if trace.role(guid) == "tank"}
    guardians = {guid for guid in guids_of_entry(trace, NPC_IMMORTAL_GUARDIAN)
                 if (first_seen(trace, [guid]) or 0) >= start - 1000}
    rows = snapshot_rows(trace, roster | guardians | {yogg})
    series = [(row[0], row[6]) for row in rows.get(yogg, []) if start <= row[0] <= stop]
    crossed = burn_crossing(series)
    if crossed is None:
        print(f"  Yogg never under {BURN_PCT:.0f}%")
        return
    alive_end = max((row[0] for guid in roster for row in rows.get(guid, []) if row[0] <= stop and row[6] > 0),
                    default=stop)
    fell = min((rec["t"] for rec in death_records(trace) if rec.get("g") in tanks and crossed <= rec["t"] <= stop),
               default=None)
    end = fell if fell is not None else min(alive_end, stop)
    heals = [group[0] for group in group_runs(sorted(rec["t"] for rec in trace.of("cast")
                                                     if rec.get("sp") in SPELL_EMPOWERING_SHADOWS
                                                     and start <= rec["t"] <= stop), 1000, 0)]
    gazes = [(rec["t"], rec["t"] + LUNATIC_GAZE_MS) for rec in trace.of("cast")
             if rec.get("sp") == SPELL_LUNATIC_GAZE_YOGG and start <= rec["t"] <= stop]

    steps = []
    for guid in roster:
        if trace.role(guid) != "melee" or guid in trace.humans:
            continue
        own = [row for row in rows.get(guid, []) if crossed <= row[0] <= end and row[6] > 0 and len(row) > 12]
        for before, row in zip(own, own[1:]):
            gain = row[12] - before[12]
            steps.append((before[0], target_kind(before[8], trace.entries.get(before[8])),
                          gain if 0 < gain < 1000000 else 0))
    split = burn_melee_split(steps, heals, gazes)
    seconds: collections.Counter = collections.Counter()
    lost: collections.Counter = collections.Counter()
    weight: dict[str, list[int]] = collections.defaultdict(list)
    victims = {guid: rows.get(guid, []) for guid in guardians}
    yogg_rows = [point for point in series if crossed <= point[0] <= end]
    for (when, hp), (after, left) in zip(yogg_rows, yogg_rows[1:]):
        key = burn_span(when, heals, gazes)
        seconds[key] += (after - when) / 1000
        lost[key] += hp - left
        weight[key].append(sum(pile_weight(victims, tank, when) for tank in tanks))
    taken: collections.Counter = collections.Counter()
    for rec in trace.of("dmg"):
        if rec.get("s") in guardians and rec.get("d") in tanks and crossed <= rec["t"] <= end:
            taken[burn_span(rec["t"], heals, gazes)] += rec.get("a", 0)
    until = "the first tank death" if fell is not None else "the end"
    left = f", Yogg {yogg_rows[-1][1]:.1f}%" if yogg_rows else ""
    print(f"  from +{(crossed - start) / 1000:.1f} s, {(end - crossed) / 1000:.1f} s to {until}{left}")
    for key in ("heal", "rest", "gaze"):
        if not seconds[key]:
            continue
        kinds = split.get(key, {})
        total = sum(count for count, _ in kinds.values()) or 1
        share = " ".join(f"{kind} {kinds.get(kind, (0, 0))[0] / total:.2f}"
                         for kind in ("yogg", "guardian", "tentacle", "none"))
        dealt = {kind: kinds.get(kind, (0, 0))[1] / 1e6 for kind in ("yogg", "guardian")}
        print(f"  {key} {seconds[key]:5.1f} s: {share}; {dealt['yogg']:.2f}M at Yogg, {dealt['guardian']:.2f}M at"
              f" Guardians; Yogg {lost[key] / seconds[key]:.2f}%/s; on the tanks weight"
              f" {statistics.mean(weight[key]) / 10:.0f}, {taken[key] / seconds[key] / 1000:.0f}k/s")
    kept = {rec.get("g") for rec in notes(trace, "yogg.meleeburn") if rec.get("txt") == "yogg" and rec["t"] >= start}
    if kept:
        print(f"    yogg.meleeburn kept {len(kept)} melee on Yogg")


def danger_turns(samples: list[tuple[int, int, int]], gap_ms: int = SAVE_DANGER_GAP_MS) -> list[tuple[int, int]]:
    turns: list[tuple[int, int]] = []
    for when, weight, full in samples:
        if full < SAVE_GUARDIANS or weight < SAVE_DANGER_WEIGHT:
            continue
        if turns and when - turns[-1][1] <= gap_ms:
            turns[-1] = (turns[-1][0], when)
        else:
            turns.append((when, when))
    return turns


def cooling_saves(presses: dict[int, list[tuple[int, int]]], cooldowns: dict[int, int],
                  when: int) -> list[tuple[int, int]]:
    return sorted((guid, spell) for guid, own in presses.items() for at, spell in own
                  if at < when < at + cooldowns.get(spell, 0))


def save_cover(wanted: list[int], covers: list[tuple[int, int, str]],
               step_ms: int = SAVE_STEP_MS) -> tuple[float, float, float]:
    covered = bare = longest = 0
    last = None
    for when in wanted:
        if any(begin <= when < end for begin, end, _ in covers):
            covered += step_ms
            bare = 0
        else:
            bare = (bare if last is not None and when - last == step_ms else 0) + step_ms
            longest = max(longest, bare)
        last = when
    return len(wanted) * step_ms / 1000, covered / 1000, longest / 1000


def drag_stage(notes_by_dragger: list[tuple[int, str]], when: int, cap_ms: int = DRAG_CLAIM_CAP_MS,
               return_ms: int = BEACON_RETURN_MS) -> str:
    claimed = released = None
    waits: list[int] = []
    for at, text in notes_by_dragger:
        if at > when:
            break
        if text == "claim":
            claimed, released, waits = at, None, []
        elif text == "missed":
            claimed = released = None
        elif text == "release" and claimed is not None:
            released = at
        elif text == "wait" and released is not None:
            waits.append(at)
    if claimed is None:
        return ""
    if released is not None:
        return "dragger after its heal" if when <= return_end(released, waits, return_ms) else ""
    return "dragger before its heal" if when - claimed <= cap_ms else ""


def dragger_saves(covers: list[tuple[int, int, str]], heals: list[int], saves: list[tuple[int, int]],
                  died_at: dict[int, list[int]]) -> tuple[int, int, int, int]:
    total = dead = saved = saved_dead = 0
    for when, dragger, _ in covers:
        heal = next((at for at in sorted(heals) if when <= at <= when + DRAG_COVER_LOOK_MS), None)
        if heal is None:
            continue
        stop = heal + DRAG_DEATH_SLACK_MS
        died = any(when <= at <= stop for at in died_at.get(dragger, ()))
        given = any(when <= at <= stop and target == dragger for at, target in saves)
        total += 1
        dead += died
        saved += given
        saved_dead += given and died
    return total, dead, saved, saved_dead


def stacked_saves(saves: list[tuple[int, int]], covers: dict[int, list[tuple[int, int, str]]]) -> int:
    return sum(any(begin < when - SAVE_OWN_SPAN_MS and when < end for begin, end, _ in covers.get(target, ()))
               for when, target in saves)


def save_reason(hp: float | None, is_tank: bool, healed: bool, stage: str, danger: bool = False) -> str:
    if stage:
        return stage
    if not is_tank:
        return "non-tank"
    if hp is not None and hp < SAVE_LOW_PCT:
        return "tank under 25%"
    if danger:
        return "tank in danger"
    return "tank after a heal" if healed else "tank"


def ready_saves(presses: list[tuple[int, int]], spells: dict[int, int], when: int) -> list[int]:
    return [spell for spell, cooldown in spells.items()
            if not any(own == spell and 0 <= when - at < cooldown for at, own in presses)]


def show_saves(trace: Trace) -> None:
    print(f"SAVES (the bot tanks' long buttons and the raid's externals, held until Yogg is under {SAVE_LINE_PCT:.0f}%)")
    span = next(((start, stop) for phase, start, stop in phase_spans(trace) if phase == 3), None)
    yogg = next(iter(guids_of_entry(trace, NPC_YOGG_SARON)), None)
    if not span or not yogg:
        print("  phase 3 never reached")
        return
    start, stop = span
    roster = roster_guids(trace)
    tanks = sorted((guid for guid in roster if trace.role(guid) == "tank"), key=trace.name)
    guardians = {guid for guid in guids_of_entry(trace, NPC_IMMORTAL_GUARDIAN)
                 if (first_seen(trace, [guid]) or 0) >= start - 1000}
    rows = snapshot_rows(trace, roster | guardians | {yogg})
    victims = {guid: rows.get(guid, []) for guid in guardians}
    series = [(row[0], row[6]) for row in rows.get(yogg, []) if start <= row[0] <= stop]
    crossed = burn_crossing(series, SAVE_LINE_PCT)
    classes = {member["g"]: member.get("c") for member in trace.header.get("roster", [])}
    heals = [rec["t"] for rec in trace.of("cast") if rec.get("sp") in SPELL_EMPOWERING_SHADOWS
             and start <= rec["t"] <= stop]
    drags: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in notes(trace, "yogg.beacondrag"):
        drags[rec.get("g", 0)].append((rec["t"], str(rec.get("txt", ""))))
    for rec in notes(trace, "yogg.returnhold"):
        if rec.get("txt") == "wait":
            drags[rec.get("g", 0)].append((rec["t"], "wait"))
    for own in drags.values():
        own.sort(key=lambda item: item[0])
    deaths = [rec for rec in death_records(trace) if start <= rec["t"] <= stop]
    dead_at = {guid: min((rec["t"] for rec in deaths if rec.get("g") == guid), default=None) for guid in roster}

    danger_notes = [(rec["t"], rec.get("g")) for key in ("yogg.tanksave", "yogg.raidsave")
                    for rec in notes(trace, key) if str(rec.get("txt", "")).startswith("danger")]
    presses: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    spent: dict[bool, collections.Counter] = {False: collections.Counter(), True: collections.Counter()}
    lines = []
    externals: list[tuple[int, int, int]] = []
    in_danger: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    cooldowns = {spell: cooldown for spell, (_, _, cooldown, _) in SAVE_BUTTONS.items()}
    cooldowns |= {spell: cooldown for spell, (_, cooldown) in SAVE_EXTERNALS.items()}
    names = {spell: row[0] for spell, row in (SAVE_BUTTONS | SAVE_EXTERNALS).items()}
    for rec in trace.of("cast"):
        spell, caster = rec.get("sp"), rec.get("s")
        if rec.get("tr") or caster not in roster or (spell not in SAVE_BUTTONS and spell not in SAVE_EXTERNALS):
            continue
        presses[caster].append((rec["t"], spell))
        if not start <= rec["t"] <= stop or (spell in SAVE_BUTTONS and caster not in tanks):
            continue
        target = rec.get("tgt") if spell in SAVE_EXTERNALS and rec.get("tgt") else caster
        row = row_before(rows.get(target, []), rec["t"])
        hp = row[6] if row else None
        reason = save_reason(hp, target in tanks, any(0 <= rec["t"] - when <= EMPOWERING_SHADOWS_MS for when in heals),
                             drag_stage(drags[target], rec["t"]),
                             any(guid == caster and abs(at - rec["t"]) <= SAVE_OWN_SPAN_MS
                                 for at, guid in danger_notes))
        if spell in SAVE_EXTERNALS:
            externals.append((rec["t"], target, caster))
        if reason == "tank in danger":
            in_danger[caster].append((rec["t"], spell))
        late = crossed is not None and rec["t"] >= crossed
        kind = "own" if spell in SAVE_BUTTONS else "external"
        spent[late][f"{kind}, {reason}"] += 1
        name = names[spell]
        full = guardians_on(victims, target, rec["t"], SAVE_FULL_PCT)
        by = "" if caster == target else f" by {trace.name(caster)}"
        lines.append(f"    +{(rec['t'] - start) / 1000:5.1f} s {name}{by} on {trace.name(target)}"
                     f" at {f'{hp:.0f}%' if hp is not None else '?'}, {full} at {SAVE_FULL_PCT:.0f}%+, {reason}"
                     + (" (burn)" if late else ""))
    line = f"+{(crossed - start) / 1000:.1f} s" if crossed is not None else "never"
    print(f"  Yogg under {SAVE_LINE_PCT:.0f}%: {line}")
    for late, label in ((False, "before it"), (True, "from it")):
        print(f"  pressed {label:9}: " + (", ".join(f"{key} {n}" for key, n in spent[late].most_common()) or "none"))
    for text in lines:
        print(text)
    for key in ("yogg.tanksave", "yogg.raidsave"):
        picks = collections.Counter(" ".join(str(rec.get("txt", "")).split()[:2]) for rec in notes(trace, key)
                                    if start <= rec["t"] <= stop)
        if picks:
            print(f"  {key:16} : {dict(picks)}")
    nobody = collections.Counter(trace.name(rec.get("g", 0)) for rec in notes(trace, "yogg.saveturn")
                                 if start <= rec["t"] <= stop and str(rec.get("txt", "")).endswith("nobody"))
    if nobody:
        print(f"  turns with nobody ready: {dict(nobody)}")
    held = collections.Counter(f"{rec.get('m')}: {rec.get('a')}" for rec in trace.of("veto")
                               if rec.get("m") in SAVE_HOLDS and start <= rec["t"] <= stop)
    if held:
        print(f"  held vetoes      : {dict(held)}")

    covers: dict[int, list[tuple[int, int, str]]] = collections.defaultdict(list)
    for aura, name in SAVE_AURAS.items():
        for guid, begin, end in aura_windows(trace, aura):
            covers[guid].append((begin, end, name))
    raid_names = {name for name, _ in SAVE_EXTERNALS.values()}
    raid_covers = {guid: [span for span in spans if span[2] in raid_names] for guid, spans in covers.items()}
    claims = [(rec["t"], rec.get("g", 0), str(rec.get("txt", ""))) for rec in notes(trace, "yogg.dragcover")
              if start <= rec["t"] <= stop]
    if claims:
        died_at: dict[int, list[int]] = collections.defaultdict(list)
        for rec in deaths:
            died_at[rec.get("g")].append(rec["t"])
        given = [(when, target) for when, target, _ in externals
                 if drag_stage(drags[target], when) == "dragger before its heal"]
        total, dead, saved, saved_dead = dragger_saves(
            claims, [group[0] for group in group_runs(heals, 1000, 0)], given, died_at)
        sent = [rec["t"] for rec in notes(trace, "yogg.dragext") if start <= rec["t"] <= stop]
        node = sum(any(abs(at - when) <= SAVE_OWN_SPAN_MS for at in sent) for when, _ in given)
        print(f"  drags to the heal: {dead} of {total} draggers killed; {saved} got a save, {saved_dead} of them"
              f" killed; saves before the heal {len(given)} (the drag node {node}, class rules {len(given) - node},"
              f" on a running one {stacked_saves(given, raid_covers)})")
    line_end = crossed if crossed is not None else stop
    for tank in tanks:
        until = min(line_end, dead_at[tank] if dead_at[tank] is not None else line_end)
        turns = danger_turns([(row[0], pile_weight(victims, tank, row[0]),
                               guardians_on(victims, tank, row[0], SAVE_FULL_PCT))
                              for row in rows.get(tank, []) if start <= row[0] < until])
        if turns:
            wanted = [when for begin, end in turns for when in range(begin, end + 1, SAVE_STEP_MS)]
            want, covered, bare = save_cover(wanted, covers[tank])
            print(f"  {trace.name(tank):14} before it: in danger {len(turns)} times, {want:.1f} s,"
                  f" a save running {covered:.1f} s, longest without {bare:.1f} s")
    if crossed is not None:
        cooling = cooling_saves({guid: [press for press in own if guid in tanks or press[1] in SAVE_EXTERNALS]
                                 for guid, own in presses.items()}, cooldowns, crossed)
        if cooling:
            print("  cooling at it    : " + ", ".join(f"{names[spell]} {trace.name(guid)}" for guid, spell in cooling))
        for tank in tanks:
            fell = next((rec["t"] for rec in deaths if rec.get("g") == tank and rec["t"] >= crossed), None)
            before = dead_at[tank]
            if before is not None and before < crossed and fell is None:
                continue
            until = fell if fell is not None else stop
            wanted = [when for when in range(crossed, until, SAVE_STEP_MS)
                      if guardians_on(victims, tank, when, SAVE_FULL_PCT) >= SAVE_GUARDIANS]
            want, covered, bare = save_cover(wanted, covers[tank])
            share = f" ({covered / want:.0%})" if want else ""
            print(f"  {trace.name(tank):14} from it: {SAVE_GUARDIANS}+ Guardians at {SAVE_FULL_PCT:.0f}%+ on it"
                  f" {want:.1f} s, a save running {covered:.1f} s{share}, longest without {bare:.1f} s,"
                  f" {f'died +{(fell - crossed) / 1000:.1f} s' if fell is not None else 'alive'}")
    for rec in deaths:
        tank = rec.get("g")
        if tank not in tanks:
            continue
        when = rec["t"]
        own = ready_saves(presses[tank], {spell: cooldown for spell, (_, cls, cooldown, _) in SAVE_BUTTONS.items()
                                          if cls == classes.get(tank)}, when)
        given = []
        for guid in sorted(roster - {tank}, key=trace.name):
            if dead_at[guid] is not None and dead_at[guid] <= when:
                continue
            kit = [6940] if classes.get(guid) == 2 and guid not in tanks else []
            kit += [spell for spell in (33206, 47788) if any(own == spell for _, own in presses[guid])]
            ready = ready_saves(presses[guid], {spell: SAVE_EXTERNALS[spell][1] for spell in kit}, when)
            given += [f"{SAVE_EXTERNALS[spell][0]} {trace.name(guid)}" for spell in ready]
        ran = sorted({name for begin, end, name in covers[tank] if begin <= when - 1 < end
                      or when - SAVE_DEATH_LOOK_MS <= end <= when})
        low = row_before(rows.get(yogg, []), when)
        print(f"  death {trace.name(tank)} +{(when - start) / 1000:.1f} s, Yogg {low[6]:.1f}%" if low else
              f"  death {trace.name(tank)} +{(when - start) / 1000:.1f} s", end="")
        gone = cooling_saves({guid: [press for press in own_presses if guid == tank or press[1] in SAVE_EXTERNALS]
                              for guid, own_presses in in_danger.items()}, cooldowns, when)
        healed_at = max((at for at in heals if at <= when), default=None)
        print(f": running {', '.join(ran) or 'none'}; own ready"
              f" {', '.join(SAVE_BUTTONS[spell][0] for spell in own) or 'none'}; externals ready"
              f" {', '.join(given) or 'none'}"
              + (f"; spent in danger {', '.join(f'{names[spell]} {trace.name(guid)}' for guid, spell in gone)}"
                 if gone else "")
              + (f"; {(when - healed_at) / 1000:.0f} s after a heal" if healed_at is not None else ""))


def nova_warning(series: list[tuple[int, float]], gate: float, when: int) -> float | None:
    """Seconds from the first sample at or under `gate` to `when`, or None when it never got there."""
    first = next((t for t, hp in series if 0 < hp <= gate and t <= when), None)
    return None if first is None else (when - first) / 1000


def nova_cover(spans: list[tuple[int, int, str]], when: int) -> list[str]:
    """Which buffs from (start, end, name) spans were up at `when`."""
    return sorted({name for start, end, name in spans if start <= when <= end})


def nova_preresist(rows: list[dict]) -> tuple[int, int, int]:
    """(hits, hits that resisted nothing, the worst unresisted hit) over `dmg` rows. The unresisted hit is the figure to
    plan against."""
    clean = [rec["a"] for rec in rows if not rec.get("rs")]
    return len(rows), len(clean), max(clean, default=0)


def sacrifice_outcomes(casts: list[tuple[int, int]], moved: dict[int, list[tuple[int, int]]],
                       died: dict[int, list[int]],
                       hand_ms: int = HAND_OF_SACRIFICE_MS) -> list[tuple[int, int, int, bool]]:
    rows = []
    for when, caster in casts:
        took = sum(amount for at, amount in moved.get(caster, []) if when <= at <= when + hand_ms)
        fell = any(when <= at <= when + hand_ms for at in died.get(caster, []))
        rows.append((when, caster, took, fell))
    return rows


def defensive_spans(trace: Trace, until: int, wanted: dict[int, str]) -> dict[int, list[tuple]]:
    """guid -> (start, end, name) for each of `wanted` a roster member carried before `until`. An aura
    still up at the end of the window is closed there rather than dropped."""
    roster = roster_guids(trace)
    opened: dict[tuple[int, int], int] = {}
    spans: dict[int, list[tuple]] = collections.defaultdict(list)
    for rec in trace.of("aura"):
        guid, spell = rec.get("d"), rec.get("sp")
        if spell not in wanted or guid not in roster or rec["t"] > until:
            continue
        key = (guid, spell)
        if not rec.get("r"):
            opened.setdefault(key, rec["t"])
        elif key in opened:
            spans[guid].append((opened.pop(key), rec["t"], wanted[spell]))
    for (guid, spell), start in opened.items():
        spans[guid].append((start, until, wanted[spell]))
    return spans


def ladder_stacks(spans: dict[int, list[tuple[int, int, str]]], until: int) -> list[tuple[int, int, str, str]]:
    found = []
    for guid, rows in spans.items():
        rows = sorted(rows)
        for index, (start, _, name) in enumerate(rows):
            if start > until:
                continue
            running = next((other for begin, end, other in rows[:index] if begin <= start < end and other != name),
                           None)
            if running:
                found.append((start, guid, running, name))
    return sorted(found)


def feint_hits(hits: list[tuple[int, bool]], spans: list[tuple[int, int, str]]) -> tuple[int, int, int, int]:
    feints = [(start, end) for start, end, name in spans if name == "feint"]
    under = [any(start <= when <= end for start, end in feints) for when, _ in hits]
    return (len(hits), sum(under), sum(died for _, died in hits),
            sum(died and covered for (_, died), covered in zip(hits, under)))


def show_novas(trace: Trace) -> None:
    print("SHADOW NOVA")
    p1_end = phase1_end(phase_spans(trace))
    if p1_end is None:
        print("  no phase 1 in this trace")
        return

    roster = roster_guids(trace)
    guardians = guids_of_entry(trace, NPC_GUARDIAN)

    # The whole fight, not just phase 1: nothing in the core despawns the Guardians phase 1 leaves
    # alive, so their death nova outlives the phase that spawned them.
    end = max((snap["t"] for snap in trace.of("snap")), default=p1_end)

    series: dict[int, list[tuple[int, float]]] = collections.defaultdict(list)
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if row[0] in guardians:
                series[row[0]].append((snap["t"], row[5]))

    # One nova per Guardian: it is a death explosion, so a source cannot fire twice.
    hits: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("sp") in SPELL_SHADOW_NOVAS and rec.get("d") in roster:
            hits[rec.get("s")].append(rec)
    if not hits:
        print("  no nova hit a raider")
        return

    own = defensive_spans(trace, end, NOVA_OWN_AURAS)
    ext = defensive_spans(trace, end, NOVA_EXTERNALS)
    raid = defensive_spans(trace, end, NOVA_RAID_AURAS)

    died: dict[int, list[int]] = collections.defaultdict(list)
    for rec in death_records(trace):
        died[rec.get("g")].append(rec["t"])

    covers: list[tuple[int, bool]] = []
    rows_all = [rec for rows in hits.values() for rec in rows]
    total, clean, worst_clean = nova_preresist(rows_all)
    print(f"  novas on raiders: {len(hits)}, {total} hits")
    print(f"  resisted nothing: {clean} of {total}, worst {worst_clean} - this is what kills, so a bot "
          f"is counted at risk when the nova leaves it under {NOVA_EXPECTED_DAMAGE} hp")

    at_risk = covered = 0
    # Two novas in one tick each sit inside the same death's window, and a bot can die more than once a
    # pull, so a death is keyed by who and when rather than by either alone.
    lethal: set[tuple[int, int]] = set()
    lethal_covered: set[tuple[int, int]] = set()
    for source in sorted(hits, key=lambda guid: hits[guid][0]["t"]):
        rows = hits[source]
        when = rows[0]["t"]
        gates = "  ".join(
            f"{int(gate)}%:" + ("-" if warn is None else f"{warn:.1f}s")
            for gate, warn in ((gate, nova_warning(series.get(source, []), gate, when))
                               for gate in NOVA_WARNING_GATES))
        worst = max(rows, key=lambda rec: rec["a"])
        pool = trace.maxhp.get(worst["d"]) or 0
        share = f" ({worst['a'] / pool * 100:.0f}% of pool)" if pool else ""
        roll = " resisted nothing" if not worst.get("rs") else f" resisted {worst['rs']}"
        # The back line stands 21.5 yd out and clears a blast on the stack by about a yard, so one of
        # them taking a nova at all means the Guardian came to them.
        back = sum(1 for rec in rows if trace.role(rec.get("d")) in ("ranged", "heal"))
        caught = f", {back} of them back line" if back else ""
        print(f"    {clock(when):>9}  warning {gates}  {len(rows)} raiders{caught}, "
              f"worst {worst['a']} on {trace.name(worst['d'])}{share},{roll}")

        doomed = []
        for rec in rows:
            guid = rec.get("d")
            mhp = trace.maxhp.get(guid) or 0
            left = mhp * (rec.get("hp") or 100) / 100.0
            if mhp and left - rec["a"] < 0:
                doomed.append(rec)
        if doomed:
            at_risk += 1
            shields = []
            for rec in doomed:
                guid = rec.get("d")
                up = nova_cover(own.get(guid, []), when) + nova_cover(ext.get(guid, []), when)
                shields.append(f"{trace.name(guid)}" + (f" [{', '.join(up)}]" if up else " [nothing]"))
            if any("[" in row and "nothing" not in row for row in shields):
                covered += 1
            print(f"      at risk: {', '.join(shields)}")

        raid_up = sorted({name for guid in roster for name in nova_cover(raid.get(guid, []), when)})
        covers.append((when, bool(raid_up)))
        if raid_up:
            print(f"      raid-wide: {', '.join(raid_up)}")

        killed = {(rec.get("d"), t) for rec in rows for t in died[rec.get("d")]
                  if 0 <= t - rec["t"] <= 1500}
        if killed:
            lethal.update(killed)
            lethal_covered.update((guid, t) for guid, t in killed
                                  if nova_cover(own.get(guid, []), when) or nova_cover(ext.get(guid, []), when))
            print(f"      died: {', '.join(trace.name(guid) for guid, _ in sorted(killed, key=lambda k: k[1]))}")

    print(f"  novas that would have killed somebody: {at_risk}, with a button up on at least one: {covered}")
    print(f"  deaths to a nova: {len(lethal)}, of which had any button up: {len(lethal_covered)}")

    classes = {member["g"]: member.get("c") for member in trace.header.get("roster", [])}
    rogues = [guid for guid in roster if classes.get(guid) == CLASS_ROGUE]
    if rogues:
        sums = [0, 0, 0, 0]
        for guid in rogues:
            own_hits = sorted((rec["t"], any(0 <= t - rec["t"] <= 1500 for t in died[guid]))
                              for rows in hits.values() for rec in rows
                              if rec.get("d") == guid and rec["t"] <= p1_end)
            sums = [a + b for a, b in zip(sums, feint_hits(own_hits, own.get(guid, [])))]
        picks = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "yogg.novadef")
                                    if rec.get("g") in rogues and rec["t"] <= p1_end)
        print(f"  rogues in phase 1: {sums[0]} nova hits, {sums[1]} under Feint; deaths {sums[2]},"
              f" {sums[3]} under Feint; yogg.novadef {dict(picks) or 'none'}")

    # Which novas nothing raid-wide was up for, against which ones killed.
    bare = [when for when, had in covers if not had]
    if covers:
        fell = sum(1 for _, when in lethal if any(abs(when - one) <= 2000 for one in bare))
        print(f"  novas with nothing raid-wide up: {len(bare)} of {len(covers)}, "
              f"deaths on one of those: {fell} of {len(lethal)}")

    # The one-target externals run 2 and 3 minutes against a phase with a nova every 8 s, so count them per victim.
    spent = [(rec["t"], trace.name(rec.get("s")), NOVA_EXTERNALS[rec["sp"]])
             for rec in sorted(trace.of("cast"), key=lambda rec: rec["t"])
             if rec.get("sp") in NOVA_EXTERNALS and rec.get("s") in roster]
    print(f"  one-target externals: {len(spent)} presses")
    for when, who, what in spent:
        says = "on a nova that killed" if any(abs(when - one) <= 4000 for _, one in lethal) else ""
        print(f"    {clock(when):>9}  {who:14} {what:18} {says}")

    hands = [(rec["t"], rec.get("s")) for rec in sorted(trace.of("cast"), key=lambda rec: rec["t"])
             if rec.get("sp") == SPELL_HAND_OF_SACRIFICE and rec.get("s") in roster and rec["t"] <= p1_end]
    held = notes(trace, "yogg.sachold")
    if hands or held:
        moved: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
        for rec in trace.of("dmg"):
            if rec.get("sp") == SPELL_HAND_OF_SACRIFICE and rec.get("d") in roster:
                moved[rec.get("d")].append((rec["t"], rec.get("a", 0)))
        rows = sacrifice_outcomes(hands, moved, died)
        roles = collections.Counter(trace.role(caster) for _, caster, _, _ in rows)
        fell = [f"{trace.name(caster)} ({trace.role(caster)}) {clock(when)}" for when, caster, _, dead in rows if dead]
        print(f"  Hand of Sacrifice in phase 1: {len(rows)} by caster role {dict(roles)}, "
              f"{sum(took for _, _, took, _ in rows):,} moved onto the casters; "
              f"casters dead inside their hand: {len(fell)}" + (f" - {', '.join(fell)}" if fell else ""))
        print(f"    yogg.sachold (held, the caster's own nova plus the transfer would kill it): {len(held)} rows "
              f"on {len({rec.get('g') for rec in held})} bots")

    # A step-out only counts if the bot stays out. Phase 1 is left out because melee stand in the blast
    # there on purpose.
    walked = late = 0
    for source in hits:
        fired = min(rec["t"] for rec in hits[source])
        if fired <= p1_end:
            continue

        spot = at(trace, source, fired)
        if not spot:
            continue

        for rec in hits[source]:
            late += 1
            path = [point[1:3] for point in tracks(trace, [rec.get("d")]).get(rec.get("d"), [])
                    if fired - NOVA_WALK_BACK_MS <= point[0] <= fired]
            if nearest_over_track(path, spot[:2], NOVA_CLEAR_RADIUS)[1]:
                walked += 1
    if late:
        print(f"  hit by a nova after phase 1: {late}, of those clear of {NOVA_CLEAR_RADIUS:.0f} yd at "
              f"some point in the {NOVA_WALK_BACK_MS / 1000:.0f} s before it: {walked}")

    # The handover sends the front line 25 yd round the station ring from the back line, so a Guardian that
    # followed it cannot reach them. One back-line bot caught walked in; the whole stack walked a Guardian in.
    for label, inside in (("in phase 1", lambda t: t <= p1_end), ("after it", lambda t: t > p1_end)):
        hit = {rec.get("d") for rows in hits.values() for rec in rows
               if inside(rec["t"]) and trace.role(rec.get("d")) in ("ranged", "heal")}
        verdict = ", ".join(sorted(trace.name(guid) for guid in hit)) if hit else "none"
        print(f"  back line caught by a nova {label}: {len(hit)} - {verdict}")

    back = {guid for guid in roster if trace.role(guid) in ("ranged", "heal")}
    line = RANGED_STATION - RANGED_BAND_TOLERANCE
    moves = [(rec["t"], rec.get("g"), rec.get("by") == P1_SPACING,
              math.dist((rec.get("x", 0.0), rec.get("y", 0.0)), BODY))
             for rec in trace.of("move")
             if rec["t"] <= p1_end and rec.get("ok") and rec.get("g") in back]
    back_hits = []
    for rows in hits.values():
        for rec in rows:
            guid = rec.get("d")
            spot = at(trace, guid, rec["t"]) if rec["t"] <= p1_end and guid in back else None
            if spot:
                back_hits.append((rec["t"], guid, math.dist(spot[:2], BODY),
                                  any(0 <= t - rec["t"] <= 1500 for t in died[guid])))
    inside, caught, dead = inside_dodge_hits(moves, back_hits, line)
    print(f"  back-line phase 1 dodges landing inside the band ({line:.1f} yd from the middle): {inside} of "
          f"{sum(1 for move in moves if move[2])}; nova hits on one still standing there: {caught}, {dead} died")

    # The raid-wide button shows only as a cast: the aura lands on all 25 whoever pressed. Divine Sacrifice is
    # the press and Divine Guardian the 20% its talent procs alongside, so counting the cast counts once.
    presses = [(rec["t"], trace.name(rec.get("s")), NOVA_RAID_COVERS[rec["sp"]])
               for rec in sorted(trace.of("cast"), key=lambda rec: rec["t"])
               if rec.get("sp") in NOVA_RAID_COVERS and rec.get("s") in roster]
    print(f"  raid-wide mitigation: {len(presses)} presses, {RAID_COOLDOWN_MS // 1000} s each")
    for when, who, what in presses:
        print(f"    {clock(when):>9}  {who:14} {what:16} back at {clock(when + RAID_COOLDOWN_MS)}")
    if lethal:
        first = min(when for _, when in lethal)
        gap = cooldown_gap([when for when, _, _ in presses], RAID_COOLDOWN_MS, first)
        says = "one was in hand" if gap is None else f"the earliest was back {gap / 1000:.1f} s too late"
        print(f"    against the first nova that killed, at {clock(first)}: {says}")

    # A battle rez puts the bot back on a smaller bar with none of its raid buffs, so the next nova kills it
    # from full. trace.maxhp keeps the bar from before the first death, so the killing blow is the only witness.
    back = sorted(spell for spell, name in trace.spells.items()
                  if name in ("Rebirth", "Reincarnation"))
    rezzes = [rec["t"] for rec in trace.of("cast") if rec.get("sp") in back]
    pairs = rez_pairs(sorted((when, guid) for guid, when in lethal), rezzes, REZ_WINDOW_MS)
    if pairs:
        up = sum(1 for _, _, one in pairs if one is not None)
        print(f"  of those deaths, resurrected straight back into it: {up} of {len(pairs)}")
        for when, guid, one in pairs:
            again = [other for other in died[guid] if when < other <= when + REZ_AGAIN_MS]
            says = f"back {(one - when) / 1000:.1f} s later" if one else "stayed down"
            lived = f", died again {(again[0] - when) / 1000:.0f} s on" if one and again else ""
            print(f"    {clock(when):>9}  {trace.name(guid):14} {says}{lived}")

    # What the gate's own figure is worth. Resistance is rolled per hit, so the median is not a floor,
    # but it is what decides whether a single nova can kill the pool the gate is comparing against.
    shares = [resisted_share(rec["a"], rec.get("rs", 0)) for rec in rows_all
              if rec["a"] + rec.get("rs", 0) > 0]
    if shares:
        print(f"  a nova landed a median {statistics.median(rec['a'] for rec in rows_all):,.0f} against "
              f"the {NOVA_EXPECTED_DAMAGE:,} the gate assumes, resisted median "
              f"{statistics.median(shares) * 100:.1f}% (min {min(shares) * 100:.1f}%)")

    # Aura 143 is exclusive, highest only, so ask whether the raid carries 130 itself and whether the paladin
    # can double it to 260. Removals count too: a buff put up before the pull shows only when it comes off.
    def named(guids: set) -> str:
        return ", ".join(sorted(f"{trace.name(one)}{' (human)' if one in trace.humans else ''}"
                                for one in guids)) or "nobody"

    holders = {rec.get("s") for rec in trace.of("aura") if rec.get("sp") in SPELL_SHADOW_AURA_RANKS}
    prayer = {rec.get("s") for rec in trace.of("aura")
              if rec.get("sp") == SPELL_PRAYER_OF_SHADOW_PROTECTION}
    mastery = {rec.get("s") for rec in trace.of("cast") if rec.get("sp") == SPELL_AURA_MASTERY}
    print(f"  the 130 shadow resistance: aura from {named(holders)}, prayer from {named(prayer)}")
    print(f"    Aura Mastery pressed by {named(mastery)}, of those holding the aura: "
          f"{named(holders & mastery)}")

    # Pairs with no room for a heal between them: what the melee pile dies to once stepping out is off the table.
    # A step-out cannot answer it, since the second Guardian is not low when the first detonates.
    landed: dict[int, dict[int, int]] = collections.defaultdict(dict)
    for source in hits:
        for rec in hits[source]:
            landed[rec["d"]][hits[source][0]["t"]] = rec["a"]
    pairs = []
    for guid, mine in landed.items():
        pool = trace.maxhp.get(guid) or 0
        if not pool:
            continue
        for first, second in chain_pairs(list(mine), NOVA_CHAIN_MS):
            pairs.append(((mine[first] + mine[second]) / pool * 100, trace.name(guid), second - first))
    if pairs:
        pairs.sort(reverse=True)
        over = sum(1 for share, _, _ in pairs if share >= 100)
        print(f"  two novas inside {NOVA_CHAIN_MS // 1000} s on one bar: {len(pairs)} pairs, median "
              f"{statistics.median(share for share, _, _ in pairs):.0f}% of it, {over} over the whole bar")
        for share, who, gap in pairs[:3]:
            print(f"    {who:14} {share:5.0f}%  {gap / 1000:.1f} s apart")

    # What each gate is worth as a warning, which is what decides where a gate can sit at all: one
    # shorter than the walk is a step-out that arrives after the blast.
    table = []
    for gate in NOVA_WARNING_GATES:
        got = sorted(warn for source in hits
                     for warn in [nova_warning(series.get(source, []), gate, hits[source][0]["t"])]
                     if warn is not None)
        if got:
            table.append((gate, got))
    if table:
        print(f"  the warning each gate gave  (a step-out walks for {STEP_OUT_WALK_MS / 1000:.1f} s)")
        for gate, got in table:
            tight = sum(1 for one in got if one < STEP_OUT_WALK_MS / 1000.0)
            print(f"    {int(gate):3}%  median {statistics.median(got):5.1f} s   shortest {got[0]:5.1f}"
                  f"   under the walk {tight:3} of {len(got)}")

    # A ladder row nothing picks leaves no verdict anywhere, so the only way to see one is to notice a
    # human of that class pressing what no bot does.
    bots = collections.Counter(rec.get("sp") for rec in trace.of("cast")
                               if rec.get("sp") in NOVA_OWN_BUTTONS and rec.get("s") in roster
                               and rec.get("s") not in trace.humans)
    humans = {rec.get("sp") for rec in trace.of("cast")
              if rec.get("sp") in NOVA_OWN_BUTTONS and rec.get("s") in trace.humans}
    pressed = ", ".join(f"{NOVA_OWN_BUTTONS[spell]} {count}" for spell, count in bots.most_common())
    print(f"  ladder rows a bot cast: {pressed or 'none'}")
    quiet = sorted(NOVA_OWN_BUTTONS[spell] for spell in humans if spell not in bots)
    if quiet:
        print(f"    a human pressed these and no bot did: {', '.join(quiet)}")

    table_rows = set(NOVA_DEFENSIVE_AURAS.values())
    stacked = ladder_stacks({guid: [row for row in rows if row[2] in table_rows]
                             for guid, rows in own.items() if guid not in trace.humans}, p1_end)
    print(f"  ladder row put up over another still running on the same bot, in phase 1: {len(stacked)}")
    for when, guid, running, added in stacked[:8]:
        print(f"    {clock(when):>9}  {trace.name(guid):14} {added} over {running}")


def form_gaps(rows: list[tuple[int, bool]], deaths: list[int], stop: int) -> list[tuple[int, int]]:
    out: list[tuple[int, int]] = []
    off = None
    for when, removed in sorted(rows):
        if removed and off is None and not any(0 <= dead - when <= FORM_DEATH_MS for dead in deaths):
            off = when
        elif not removed and off is not None:
            out.append((off, min([when] + [dead for dead in deaths if dead > off])))
            off = None
    if off is not None:
        out.append((off, min([stop] + [dead for dead in deaths if dead > off])))
    return out


def phase_seconds(gaps: list[tuple[int, int]], spans: list[tuple[int, int, int]]) -> dict[int, float]:
    out: dict[int, float] = collections.defaultdict(float)
    for begin, end in gaps:
        for phase, start, stop in spans:
            overlap = min(end, stop) - max(begin, start)
            if phase and overlap > 0:
                out[phase] += overlap / 1000
    return dict(out)


def show_forms(trace: Trace) -> None:
    print("FORMS")
    spans = phase_spans(trace)
    live = [(start, stop) for phase, start, stop in spans if phase]
    if not live:
        print("  no phase in this trace")
        return
    end = trace.records[-1].get("t", 0) if trace.records else 0
    bots = sorted((guid for guid in roster_guids(trace) if trace.role(guid) == "tank" and guid not in trace.humans),
                  key=trace.name)
    deaths: dict[int, list[int]] = collections.defaultdict(list)
    for rec in death_records(trace):
        deaths[rec.get("g")].append(rec["t"])
    forms: dict[int, dict[int, list[tuple[int, bool]]]] = {guid: collections.defaultdict(list) for guid in bots}
    for rec in trace.of("aura"):
        if rec.get("d") in forms and rec.get("sp") in TANK_FORMS:
            forms[rec["d"]][rec["sp"]].append((rec["t"], bool(rec.get("r"))))

    def inside(when: int) -> bool:
        return any(start <= when < stop for start, stop in live)

    shifts = collections.Counter(rec.get("g") for rec in trace.of("act") if rec.get("g") in forms
                                 and rec.get("a") == "caster form" and rec.get("vd") == "OK" and inside(rec["t"]))
    held = collections.Counter(rec.get("g") for rec in trace.of("veto") if rec.get("g") in forms
                               and rec.get("m") == TANK_FORM_HOLD and inside(rec["t"]))
    for guid in bots:
        texts = []
        for spell, rows in sorted(forms[guid].items()):
            gaps = [gap for gap in form_gaps(rows, deaths[guid], end)
                    if any(gap[0] < stop and gap[1] > start for start, stop in live)]
            by_phase = phase_seconds(gaps, spans)
            split = ", ".join(f"P{phase} {seconds:.1f}" for phase, seconds in sorted(by_phase.items()))
            texts.append(f"{TANK_FORMS[spell]} out {len(gaps)} times, {sum(by_phase.values()):.1f} s"
                         + (f" ({split})" if split else ""))
        print(f"  {trace.name(guid):14}: {'; '.join(texts) or 'no tank form row'}; caster form OK {shifts[guid]},"
              f" hold vetoes {held[guid]}")


def ahead_span(trace: Trace) -> tuple[int, int] | None:
    return next(((start, stop) for phase, start, stop in phase_spans(trace) if phase == 3), None)


def guardian_blow(trace: Trace, rec: dict) -> bool:
    return not rec.get("sp") and trace.entries.get(rec.get("s")) in (NPC_IMMORTAL_GUARDIAN, NPC_MARKED_IMMORTAL_GUARDIAN)


AHEAD_WAS = {"bursts": "was 28 of 60 pulls, 38 deaths, 13 with one under way, aim 8 of 30 at most",
             "kills": "was 46 of 60, aim 25 of 30 at least",
             "under": "was 37%, aim 50% at least",
             "mana": "was 63% and 53%, back out under 50% and 38%",
             "lost": "was 1.33 and 0.44, back out over 0.60 a minute"}
AHEAD = Judge(slug="yogg", title="HEALS AHEAD", pulls=r"603_\d+_yogg-saron_\d+\.ndjson",
              blows="the Guardians' hits of 8k or more on a tank", span=ahead_span, blow=guardian_blow,
              marks=(60, 120), was=AHEAD_WAS)


def ahead_row(trace: Trace) -> dict | None:
    return judged_row(trace, AHEAD)


def show_ahead(trace: Trace) -> None:
    show_judged(trace, AHEAD)


SPELL_LUNATIC_GAZE_HIT = 64164
GAZE_GROUPS = ("melee", "ranged", "hunter", "tank", "heal")
AREA_TAUNT_MS = 6000
AREA_COVER_LOOK_MS = 15000
AREA_AFTER_MS = 2000
SPELL_RIGHTEOUS_DEFENSE = 31789
SPELL_CALL_OF_THE_ELEMENTS = 66842
DEFENSE_LANDS_MS = 700
DEFENSE_FAR_YD = 45.0
TOTEM_REPEAT_MS = 5000
SAVE_NAMES = {**{row[3]: row[0] for row in SAVE_BUTTONS.values()}, **{spell: row[0] for spell, row in SAVE_EXTERNALS.items()}}
HEALTH_BUTTONS = {"Last Stand", "Survival Instincts", "Frenzied Regeneration"}
RAID_SAVE_NAMES = {row[0] for row in SAVE_EXTERNALS.values()}
FLIP_DEATH_MS = 4000
FLIP_THIN_THREAT = 19000
ARMY_LIFE_MS = 44000


def gaze_group(trace: Trace, guid: int) -> str:
    role = trace.role(guid)
    return "hunter" if role == "ranged" and trace.classes.get(guid) == CLASS_HUNTER else role


def sanity_at(rows: list[dict], when: int) -> dict[int, int]:
    """Each raider's last known Sanity stacks at `when`, from its aura rows; a removal carries no count."""
    held: dict[int, int] = {}
    for rec in rows:
        if rec["t"] > when:
            break
        if not rec.get("r"):
            held[rec.get("d", 0)] = rec.get("st", 0)
    return held


def early_turns(spans: dict[int, list[tuple[str, int, int]]], deaths: dict[int, int],
                stop: int) -> list[tuple[int, str, int]]:
    """(guid, way, ms) of each early turn, `yogg.earlyturn` off its "off", cut at the raider's death and the pull's
    end."""
    turns = []
    for guid, own in spans.items():
        until = min(stop, deaths.get(guid, stop))
        begun: tuple[str, int, int] | None = None
        for way, first, last in [*own, ("off", until, until)]:
            last = min(last, until)
            if way != "off" and first < until:
                begun = (way, first, last) if begun is None else (begun[0], begun[1], last)
            elif begun is not None:
                turns.append((guid, begun[0], begun[2] - begun[1]))
                begun = None
    return turns


def area_runs(starts: list[tuple[int, int, str]], covers: list[tuple[int, int, int]]) -> list[dict]:
    """Each area taunt from its `yogg.areataunt` start as (t, taunter, "start <Guardians>"), with the paladin whose
    `yogg.areacover`, as (t, paladin, taunter), came last before it."""
    runs = []
    for when, taunter, text in starts:
        cast = max(((t, paladin) for t, paladin, target in covers
                    if target == taunter and 0 <= when - t <= AREA_COVER_LOOK_MS), default=None)
        runs.append({"t": when, "taunter": taunter, "protector": cast[1] if cast else None,
                     "lead": when - cast[0] if cast else None, "taunted": int(text.split()[1])})
    return runs


def guardian_seconds(rows: dict[int, list[list]], holders: set[int], start: int, stop: int) -> float:
    """Guardian-seconds spent on `holders` between the two times: the attackers a second, summed."""
    total = 0
    for own in rows.values():
        for row, after in zip(own, own[1:]):
            if start <= row[0] < stop and row[6] > GUARDIAN_WEAKENED_PCT and row[8] in holders:
                total += min(after[0] - row[0], 1000)
    return total / 1000


def went_back(rows: dict[int, list[list]], taunter: int, holders: set[int], until: int) -> tuple[int, int]:
    """Of the Guardians on `taunter` at `until`, how many hit one of `holders` AREA_AFTER_MS later, and of how many."""
    back = [after[8] in holders for own in rows.values()
            if (row := row_before(own, until)) and row[8] == taunter and until - row[0] <= 1000
            and (after := row_before(own, until + AREA_AFTER_MS)) and after[0] > until]
    return sum(back), len(back)


def tank_flips(rows: dict[int, list[list]], tanks: set[int], raiders: set[int], start: int,
               until: int) -> list[tuple[int, int, int]]:
    """(t, Guardian, raider) each time a Guardian on one of `tanks` turned straight onto one of `raiders`."""
    out = []
    for guid, own in rows.items():
        holder = None
        for row in own:
            victim = row[8]
            if victim not in tanks and victim not in raiders:
                continue
            if holder in tanks and victim in raiders and start <= row[0] < until:
                out.append((row[0], guid, victim))
            holder = victim
    return sorted(out)


def defense_runs(casts: list[tuple[int, int]], rows: dict[int, list[list]], pile: dict[int, list[list]],
                 tanks: set[int]) -> list[tuple[float, str]]:
    """Each Guardian that turned onto a paladin tank at his Righteous Defense, a cast being (t, tank), as (yards between
    them, whom it went for next within FLIP_DEATH_MS: `tank` for another tank, `raider`, or `stays`)."""
    out = []
    for when, tank in casts:
        for own in pile.values():
            for index in range(1, len(own)):
                row = own[index]
                if row[0] > when + DEFENSE_LANDS_MS:
                    break
                if row[0] < when or row[8] != tank or own[index - 1][8] == tank:
                    continue
                spot = row_before(rows.get(tank, []), row[0])
                after = next((later[8] for later in own[index:] if later[8] and later[8] != tank
                              and later[0] <= row[0] + FLIP_DEATH_MS), None)
                if spot:
                    out.append((math.dist(spot[2:4], row[2:4]),
                                "stays" if after is None else "tank" if after in tanks else "raider"))
                break
    return out


def saves_over_health(spans: dict[int, list[tuple]], tanks: set[int], start: int) -> tuple[int, int]:
    """Of the raid's saves put on a tank from `start` on, how many went on beside a button that only adds health with
    nothing that cuts damage up, and of how many."""
    beside = total = 0
    for guid in tanks:
        own = spans.get(guid, [])
        for first, _, name in own:
            if name not in RAID_SAVE_NAMES or first < start:
                continue
            up = {other for begin, end, other in own if begin < first < end}
            total += 1
            beside += bool(up & HEALTH_BUTTONS) and not up - HEALTH_BUTTONS
    return beside, total


def armies(casts: list[tuple[int, int]], pile: dict[int, list[list]], ghouls: set[int], stop: int) -> list[dict]:
    """Each Army of the Dead as (t, knight): the most Guardians on its ghouls at once and their Guardian-seconds, to the
    next army or the ghouls' end."""
    out = []
    for index, (when, knight) in enumerate(casts):
        until = min(when + ARMY_LIFE_MS, casts[index + 1][0] if index + 1 < len(casts) else stop, stop)
        out.append({"t": when, "knight": knight, "peak": ghoul_hold(pile, ghouls, when, until)[0],
                    "held": guardian_seconds(pile, ghouls, when, until)})
    return out


def brain_losses(waves: list[int], brain: list[list], stop: int) -> list[float]:
    """The Brain's health lost from each portal wave to the next, the last one to `stop`."""
    if not brain:
        return []
    left = [(row_before(brain, when) or brain[0])[6] for when in [*waves, stop]]
    return [before - after for before, after in zip(left, left[1:])]


def brain_lust(waves: list[int], brain: list[list], casts: list[int], stop: int) -> dict | None:
    """The third trip's Brain as its portals open, whether Heroism went out in that trip and when, what the Brain lost
    in it, and whether a fourth trip followed; None short of three waves."""
    if len(waves) < BRAIN_LUST_TRIP or not brain:
        return None
    opens = waves[BRAIN_LUST_TRIP - 1]
    until = waves[BRAIN_LUST_TRIP] if len(waves) > BRAIN_LUST_TRIP else stop
    cast = next((when for when in casts if opens <= when < until), None)
    return {"hp": (row_before(brain, opens) or brain[0])[6], "cast": None if cast is None else (cast - opens) / 1000,
            "lost": brain_losses(waves[BRAIN_LUST_TRIP - 1:BRAIN_LUST_TRIP], brain, until)[0],
            "fourth": len(waves) > BRAIN_LUST_TRIP}


def ray_catches(trace: Trace) -> list[tuple[int, int]]:
    """(when, whom) a Death Ray caught, ticks within DEATH_RAY_LOOK_MS of the last counted once."""
    roster, last, caught = roster_guids(trace), {}, []
    for rec in trace.of("dmg"):
        if rec.get("sp") in SPELL_DEATH_RAY_DAMAGE and rec.get("d") in roster:
            if rec["t"] - last.get(rec["d"], -DEATH_RAY_LOOK_MS - 1) > DEATH_RAY_LOOK_MS:
                caught.append((rec["t"], rec["d"]))
            last[rec["d"]] = rec["t"]
    return caught


def ray_hits(trace: Trace) -> int:
    return len(ray_catches(trace))


def link_ray_hits(trace: Trace) -> int:
    """How many of `ray_hits` caught a raider no Constrictor held, within DEATH_RAY_LOOK_MS of a Brain Link walk."""
    walks: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("ok") and rec.get("by") == BRAIN_LINK_WALK:
            walks[rec["g"]].append(rec["t"])
    grabs = aura_windows(trace, SPELL_SQUEEZE)
    return sum(any(0 <= when - walk <= DEATH_RAY_LOOK_MS for walk in walks[guid])
               and not any(guid == held and first <= when <= last for held, first, last in grabs)
               for when, guid in ray_catches(trace))


def off_platform(trace: Trace) -> tuple[float, int]:
    """Dealer-seconds with a target above PLATFORM_MAX_Z, and the raiders who went up there themselves."""
    dealers = {guid for guid in roster_guids(trace) if trace.role(guid) in ("melee", "ranged")}
    raiders, up, spent, last = set(roster_guids(trace)), set(), 0, None
    for snap in trace.of("snap"):
        units = {unit[0]: unit for unit in snap.get("u", [])}
        high = {guid for guid, unit in units.items() if unit[3] > PLATFORM_MAX_Z}
        if snap["t"] >= 0:
            up |= high & raiders
            if last is not None:
                spent += min(snap["t"] - last, OFF_PLATFORM_GAP_MS) * sum(
                    units[guid][5] > 0 and units[guid][7] in high for guid in dealers & units.keys())
        last = snap["t"]
    return spent / 1000, len(up)


def late_entries(trace: Trace, waves: list[int]) -> tuple[int, int]:
    """Bots into a portal over PORTAL_LATE_ENTRY_MS late, and those whose walk there stood given up meanwhile."""
    walks: dict[int, list[tuple[int, bool]]] = collections.defaultdict(list)
    for rec in notes(trace, "yogg.walk"):
        node, _, state = str(rec.get("txt", "")).partition(" ")
        if node == "enter":
            walks[rec["g"]].append((rec["t"], state == "gaveup"))
    late = given = 0
    for rec in trace.of("cast"):
        if rec.get("sp") != SPELL_ILLUSION_ROOM:
            continue
        start = next((wave for wave in reversed(waves) if wave <= rec["t"] <= wave + PORTAL_DESPAWN_MS), None)
        if start is None or rec["t"] - start <= PORTAL_LATE_ENTRY_MS:
            continue
        late += 1
        own = [walk for walk in walks[rec["s"]] if walk[0] <= rec["t"]]
        ends = [walk[0] for walk in own[1:]] + [rec["t"]]
        given += any(gave and end > start for (_, gave), end in zip(own, ends))
    return late, given


def early_finishes(trace: Trace, waves: list[int]) -> int:
    """Trips whose hold on the Brain was let go with over BRAIN_EARLY_FINISH_MS of Induce Madness left."""
    starts = [rec["t"] for rec in notes(trace, "yogg.brainhold") if rec.get("txt") == "finish"]
    return sum(any(wave <= when < wave + INDUCE_MADNESS_CAST_MS - BRAIN_EARLY_FINISH_MS for when in starts)
               for wave in waves)


def survival_row(trace: Trace) -> dict:
    """What a pull's fight for Sanity and for the tanks came to, whichever Keepers helped and however far it got."""
    roster = roster_guids(trace)
    end = trace.records[-1].get("t", 0) if trace.records else 0
    spans = phase_spans(trace)
    span = next(((start, stop) for phase, start, stop in spans if phase == 3), None)
    ends = trace.of("end")
    kill = bool(ends) and ends[-1].get("out") == "kill"
    charmed, _, caught, _ = madness_split(trace)
    teleported = {row[1] for row in caught}
    ticks = [(rec["t"], rec.get("d", 0)) for rec in trace.of("dmg")
             if rec.get("sp") == SPELL_LUNATIC_GAZE_SKULL and rec.get("d") in roster]
    states = skull_tick_states(ticks, snapshot_rows(trace, {victim for _, victim in ticks}))
    walks = [tuple(int(part) for part in str(rec["txt"]).split()) for rec in notes(trace, "yogg.skullwalk")]
    sanity = [rec for rec in trace.of("aura") if rec.get("sp") == SPELL_SANITY]
    brain = next(iter(guids_of_entry(trace, NPC_BRAIN)), None)
    waves = sorted(rec["t"] for rec in notes(trace, "yogg.wave"))
    brain_rows = snapshot_rows(trace, {brain}).get(brain, []) if brain else []
    opens = span[0] if span else end
    totems: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("sp") == SPELL_CALL_OF_THE_ELEMENTS and rec.get("s") in roster:
            totems[rec["s"]].append(rec["t"])
    row = {"kill": kill, "lost": brain_losses(waves, brain_rows, opens),
           "lust": brain_lust(waves, brain_rows, [when for when, _, _ in phase3_lusts(trace, roster, 0, end)], opens),
           "leashed": sum(rec.get("txt") == "returning" for rec in notes(trace, "yogg.p1leash")),
           "stationed": collections.Counter(
               rec["by"] for rec in trace.of("move")
               if rec.get("by") in ("reach spell", "yogg-saron phase 1 station action") and rec.get("ok")
               and trace.role(rec["g"]) in ("ranged", "heal")
               and any(phase == 1 and first <= rec["t"] < last for phase, first, last in spans)),
           "totems": sum(after - when < TOTEM_REPEAT_MS for calls in totems.values() for when, after in zip(calls, calls[1:])),
           "waves": max((int(rec.get("txt", 0)) for rec in notes(trace, "yogg.wave")), default=0),
           "keepers": keepers_from_auras(rec.get("sp") for rec in trace.of("aura") if rec.get("sp") in KEEPER_PASSIVES),
           "charms": [(when, guid, next((phase for phase, start, stop in spans if start <= when <= stop), 0),
                       guid in teleported) for guid, when in sorted(charmed.items(), key=lambda item: item[1])],
           "walking": states["walking"], "standing": states["still with a target"] + states["still without"],
           "walks": walks, "phase3": None, "rays": ray_hits(trace), "link_rays": link_ray_hits(trace),
           "strays": off_platform(trace), "late": late_entries(trace, waves), "early": early_finishes(trace, waves),
           "dodged": sum(walk.ms for bot in bots_of(trace, end).values() for walk in bot.walks
                         if walk.rule in PLATFORM_DODGES) / 1000,
           "jumps": sum(rec.get("sp") == SPELL_MALADY_JUMP and not rec.get("r") for rec in trace.of("aura")),
           "low": min((rec.get("st", 0) for rec in sanity if not rec.get("r")), default=None)}
    if span is None:
        return row

    start = span[0]
    stop = min(span[1], ends[-1]["t"]) if ends else min(span[1], end)
    tanks = {guid for guid in roster if trace.role(guid) == "tank"}
    guardians = guids_of_entry(trace, NPC_IMMORTAL_GUARDIAN) | guids_of_entry(trace, NPC_MARKED_IMMORTAL_GUARDIAN)
    yogg = next(iter(guids_of_entry(trace, NPC_YOGG_SARON)), None)
    rows = snapshot_rows(trace, roster | guardians | ({yogg} if yogg else set()))
    died: dict[int, int] = {}
    for death in combat_deaths(trace):
        if start <= death["t"] <= stop:
            died.setdefault(death["g"], death["t"])
    held = min((when for guid, when in died.items() if guid in tanks), default=stop)
    series = [(own[0], own[6]) for own in rows.get(yogg, []) if start <= own[0] <= stop]
    crossed = burn_crossing(series)

    alive = {guid: [own for own in rows.get(guid, []) if start <= own[0] <= stop and own[6] > 0] for guid in roster}
    gazes = [rec["t"] for rec in trace.of("cast")
             if rec.get("sp") == SPELL_LUNATIC_GAZE_YOGG and start <= rec["t"] <= stop]
    looks: collections.Counter = collections.Counter()
    for guid, own in alive.items():
        first, last = (own[0][0], own[-1][0]) if own else (stop, start)
        looks[gaze_group(trace, guid)] += sum(first <= when <= last for when in gazes)
    hits = collections.Counter(gaze_group(trace, rec["d"]) for rec in trace.of("dmg")
                               if rec.get("sp") == SPELL_LUNATIC_GAZE_HIT and rec.get("d") in roster)

    turns = early_turns(holder_spans(trace, "yogg.earlyturn", stop), died, stop)
    dealers = sum((own[-1][0] - own[0][0]) / 1000 for guid, own in alive.items()
                  if own and trace.role(guid) in ("melee", "ranged"))
    beside = [min(math.dist(own[2:4], spot[:2]) for spot in PHASE_3_BESIDE_SPOTS) <= BESIDE_YD
              for guid, track in alive.items() if gaze_group(trace, guid) == "ranged" and guid not in trace.humans
              for own in track if own[0] >= start + MELEE_SPOT_SETTLE_MS]

    blows = [rec for rec in trace.of("dmg") if rec.get("s") in guardians and not rec.get("sp")
             and rec.get("d") in tanks and start <= rec["t"] <= stop]
    pile = {guid: rows[guid] for guid in guardians if guid in rows}
    on_tanks = guardian_seconds(pile, tanks, start, held)
    early = [rec for rec in blows if rec["t"] < held]
    rate = len(early) / on_tanks if on_tanks else 0.0
    size = statistics.mean(rec.get("a", 0) + rec.get("ab", 0) for rec in early) if early else 0.0
    runs = area_runs([(rec["t"], rec["g"], str(rec.get("txt", ""))) for rec in notes(trace, "yogg.areataunt")
                      if str(rec.get("txt", "")).startswith("start")],
                     [(rec["t"], rec["g"], int(rec.get("txt", 0))) for rec in notes(trace, "yogg.areacover")])
    for run in runs:
        until = min(run["t"] + AREA_TAUNT_MS, died.get(run["taunter"], stop), stop)
        run["avoided"] = guardian_seconds(pile, {run["taunter"]}, run["t"], until) * rate
        run["landed"] = sum(run["t"] <= rec["t"] < until for rec in blows)
        run["back"] = went_back(pile, run["taunter"], tanks | {other["taunter"] for other in runs} - {run["taunter"]}, until)
        run["lost"] = sum(until <= death["t"] <= until + AREA_TAUNT_MS and death["g"] not in tanks
                          and death.get("killer") in guardians for death in combat_deaths(trace))
        run["yogg"] = next((hp for when, hp in reversed(series) if when <= run["t"]), None)
        run["left"] = (held - run["t"]) / 1000 if tanks & died.keys() else None
    asked = [(guid, first) for guid, own in holder_spans(trace, "yogg.areaduty", stop).items()
             for way, first, _ in own if way.startswith("cover")]
    shouting = {(run["taunter"], run["t"]) for run in runs}

    def shouted(raider: int, when: int) -> bool:
        return any(raider == guid and first <= when <= first + AREA_TAUNT_MS for guid, first in shouting)

    flips = [(gaze_group(trace, raider), 0 <= died.get(raider, stop + FLIP_DEATH_MS + 1) - when <= FLIP_DEATH_MS)
             for when, _, raider in tank_flips(pile, tanks, roster - tanks, start, held) if not shouted(raider, when)]
    threats = [tuple(int(part) for part in str(rec["txt"]).split()[1:]) for rec in notes(trace, "yogg.flip")
               if start <= rec["t"] < held and not shouted(rec["g"], rec["t"])]
    raised = armies([(rec["t"], rec["s"]) for rec in trace.of("cast") if rec.get("sp") == SPELL_ARMY_OF_THE_DEAD
                     and not rec.get("tr") and rec.get("s") in roster and start <= rec["t"] <= stop],
                    pile, guids_of_entry(trace, NPC_ARMY_GHOUL), stop)
    for army in raised:
        army["yogg"] = next((hp for when, hp in reversed(series) if when <= army["t"]), None)
    up = {guid for guid, own in alive.items() if own and own[0][0] <= start + 2000}
    defenses = defense_runs([(rec["t"], rec["s"]) for rec in trace.of("cast") if rec.get("sp") == SPELL_RIGHTEOUS_DEFENSE
                             and rec.get("s") in tanks and start <= rec["t"] < held], rows, pile, tanks)
    under = next((when for when, hp in series if hp < SAVE_LINE_PCT), None)
    saves = saves_over_health(defensive_spans(trace, stop, SAVE_NAMES), tanks, under) if under is not None else (0, 0)
    health = [own[6] for track in pile.values() for own in track if start <= own[0] < held and own[6] > 0]
    row["phase3"] = {
        "start": start, "s": (stop - start) / 1000, "first_tank": (held - start) / 1000 if tanks & died.keys() else None,
        "yogg_then": next((hp for when, hp in reversed(series) if when <= held), None),
        "burn": (stop - crossed) / 1000 if crossed is not None and kill else None,
        "to_burn": (crossed - start) / 1000 if crossed is not None else None,
        "sanity": sorted(stacks for guid, stacks in sanity_at(sanity, start).items() if guid in up),
        "gazes": len(gazes), "looks": looks, "hits": hits, "turns": turns, "dealers": dealers,
        "beside": (sum(beside), len(beside)),
        "beside_deaths": sum(gaze_group(trace, guid) == "ranged" and when < held for guid, when in died.items()),
        "defenses": defenses, "saves": saves,
        "mauled": sum(death["g"] not in tanks and death.get("killer") in guardians and start <= death["t"] < held
                      for death in combat_deaths(trace)),
        "runs": runs, "asked": len(asked), "size": size, "flips": flips, "threats": threats, "armies": raised,
        "full": 100 * guardian_power_shares(health)[0] if health else None}
    return row


SURVIVAL_WAS = {
    "no Keeper": {"kills": "was 22 of 30, three waves in 17", "trips": "was 25, 22, 23 and 1%",
                  "lust": "was 13 of 18, 25%, 12 a fourth", "leashed": "was 7, 129 and 227",
                  "totems": "was 210, in 2 pulls", "charms": "was 0.23 and 0", "low": "was 6",
                  "skulls": "was 65 and 38", "sanity": "was 433 s, 73 and 37",
                  "gaze": "was melee 0.86, ranged 0.53, hunter 0.91, tank 0.95, heal 0.11",
                  "beside": "was 90% and 0.63", "area": "was 2.23 of 3.00, 89% back", "tank": "was 204 s in 14 of 30",
                  "burn": "was 164 s and 53 s", "mauled": "was 1.73",
                  "defenses": "was 10.2, 3.0 over it, 49 of 217 and 41 of 90", "saves": "was 2.5 and 0.3",
                  "dodges": "was 283 s, 2.6 and 17 on 2ec4d1f28", "link": "was 2",
                  "strays": "was 1003, 3 and 1", "late": "was 4.4, 1.13", "early": "was 2",
                  "flips": "was melee 10.1 (0.07), ranged 2.2 (0.20), hunter 2.6 (0.10), heal 2.5 (0.03)",
                  "full": "was 23%"},
    "Freya": {"kills": "was 29 of 30, three waves in 30", "trips": "was 29, 26 and 15%",
              "lust": "was 0 of 1", "leashed": "was 4, 136 and 208", "totems": "was 113, in 2 pulls",
              "charms": "was 0 and 0", "low": "was 33",
              "skulls": "was 51 and 33", "sanity": "was 413 s, 96 and 50",
              "gaze": "was melee 0.92, ranged 0.64, hunter 0.99, tank 0.77, heal 0.09",
              "beside": "was 98% and 0.37", "area": "was 1.20 of 1.40, 91% back", "tank": "was 234 s in 1 of 30",
              "burn": "was 129 s and 41 s", "mauled": "was 0.63",
              "defenses": "was 6.1, 2.1 over it, 10 of 119 and 20 of 64", "saves": "was 1.5 and 0.2",
              "dodges": "was 229 s, 2.7 and 21 on 2ec4d1f28", "link": "was 8",
              "strays": "was 1624, 5 and 1", "late": "was 4.0, 0.77", "early": "was 0",
              "flips": "was melee 8.6 (0.07), ranged 1.4 (0.07), hunter 1.2 (0), heal 1.5 (0.03)",
              "full": "was 26%"}}


def survival_lines(rows: list[dict]) -> list[str]:
    """`survival_row` over a set of pulls, a pull's mean unless it says otherwise, beside `SURVIVAL_WAS` for the same
    Keepers."""
    pulls = max(len(rows), 1)
    late = [row["phase3"] for row in rows if row["phase3"]]
    reached = max(len(late), 1)

    keepers = collections.Counter(", ".join(row["keepers"]) or "no Keeper" for row in rows)
    before = SURVIVAL_WAS.get(next(iter(keepers)), {}) if len(keepers) == 1 else {}

    def was(key: str) -> str:
        return f"; {before[key]}" if key in before else ""

    def middle(values: list[float], unit: str = " s") -> str:
        return f"{statistics.median(values):.0f}{unit} (n {len(values)})" if values else "-"

    waves = collections.Counter(row["waves"] for row in rows)
    trips = [middle([row["lost"][index] for row in rows if len(row["lost"]) > index], "%")
             for index in range(max((len(row["lost"]) for row in rows), default=0))]
    trips3 = [row["lust"] for row in rows if row["lust"]]
    behind = [one for one in trips3 if one["hp"] > BRAIN_LUST_OVER_PCT]
    cast = [one for one in behind if one["cast"] is not None]
    insane = [one for row in rows for one in row["charms"]]
    where = collections.Counter(f"phase {phase}" for _, _, phase, teleported in insane if not teleported)
    walks = [walk for row in rows for walk in row["walks"]]
    lines = [
        f"kills {sum(row['kill'] for row in rows)} of {len(rows)}, phase 3 in {len(late)};"
        f" Keepers: {', '.join(f'{name} {count}' for name, count in keepers.most_common())};"
        f" portal waves: {', '.join(f'{wave} in {count}' for wave, count in sorted(waves.items()))}{was('kills')}",
        f"the Brain's loss by wave: {', '.join(trips) or '-'}{was('trips')}",
        f"Heroism in the third trip: {len(cast)} of the {len(behind)} pulls whose Brain was over"
        f" {BRAIN_LUST_OVER_PCT:.0f}% as it opened, {sum(one['cast'] is not None for one in trips3) - len(cast)} of the other"
        f" {len(trips3) - len(behind)}; behind, the trip took"
        f" {middle([one['lost'] for one in cast], '%')} with it,"
        f" {middle([one['lost'] for one in behind if one['cast'] is None], '%')} without, and"
        f" {sum(one['fourth'] for one in behind)} needed a fourth{was('lust')}",
        f"phase 1: {sum(row['leashed'] for row in rows) / pulls:.0f} walks back to Sara by melee and tanks,"
        f" {sum(row['stationed']['reach spell'] for row in rows) / pulls:.0f} walks of the ranged and healers to a target and"
        f" {sum(row['stationed']['yogg-saron phase 1 station action'] for row in rows) / pulls:.0f} to their place"
        f"{was('leashed')}",
        f"Call of the Elements within {TOTEM_REPEAT_MS // 1000} s of the last:"
        f" {sum(row['totems'] for row in rows)}, over 10 in {sum(row['totems'] > 10 for row in rows)} pulls{was('totems')}",
        f"insane: {sum(not one[3] for one in insane) / pulls:.2f} drained"
        f" ({', '.join(f'{name} {count}' for name, count in sorted(where.items())) or 'none'}),"
        f" {sum(one[3] for one in insane) / pulls:.2f} by Induce Madness{was('charms')}",
        f"lowest Sanity of a pull: median {middle([row['low'] for row in rows if row['low'] is not None], '')}{was('low')}",
        f"skull hits: {sum(row['walking'] for row in rows) / pulls:.0f} walking,"
        f" {sum(row['standing'] for row in rows) / pulls:.0f} standing{was('skulls')}",
        f"sideways walks: {len(walks) / pulls:.0f}, skull seconds in front of them"
        f" {sum(walk[0] for walk in walks) / pulls:.0f} before the turn, {sum(walk[1] for walk in walks) / pulls:.0f} after",
        f"dodges on the platform: a median {middle([row['dodged'] for row in rows])} of walking, all bots;"
        f" Malady of the Mind jumped {sum(row['jumps'] for row in rows) / pulls:.1f} times;"
        f" raiders hit by a Death Ray {sum(row['rays'] for row in rows)} in all pulls{was('dodges')}",
        f"  of them on a Brain Link walk, no Constrictor holding them: {sum(row['link_rays'] for row in rows)}{was('link')}",
        f"dealer-seconds on a target above the platform: {sum(row['strays'][0] for row in rows):.0f}, over"
        f" {OFF_PLATFORM_MIN_S} in {sum(row['strays'][0] > OFF_PLATFORM_MIN_S for row in rows)} pulls; raiders up there"
        f" in {sum(row['strays'][1] > 0 for row in rows)}{was('strays')}",
        f"into a portal over {PORTAL_LATE_ENTRY_MS // 1000} s late: {sum(row['late'][0] for row in rows) / pulls:.1f},"
        f" {sum(row['late'][1] for row in rows) / pulls:.2f} of them with their walk given up{was('late')}",
        f"trips that let the held Brain go with over {BRAIN_EARLY_FINISH_MS // 1000} s left:"
        f" {sum(row['early'] for row in rows)}{was('early')}",
    ]
    if not late:
        return lines
    ticks = []
    for group in GAZE_GROUPS:
        looks = sum(row["looks"][group] for row in late)
        if looks:
            ticks.append(f"{group} {sum(row['hits'][group] for row in late) / looks:.2f}")
    turns = [turn for row in late for turn in row["turns"]]
    spent = sum(ms for _, _, ms in turns) / 1000
    runs = [run for row in late for run in row["runs"]]
    sanity = [stacks for row in late for stacks in row["sanity"]]
    beside = [sum(row["beside"][index] for row in late) for index in (0, 1)]
    flips = collections.Counter(flip[0] for row in late for flip in row["flips"])
    killed = collections.Counter(flip[0] for row in late for flip in row["flips"] if flip[1])
    flipped = ", ".join(f"{group} {flips[group] / reached:.1f} ({killed[group] / reached:.2f} dead in"
                        f" {FLIP_DEATH_MS // 1000} s)" for group in GAZE_GROUPS if flips[group]) or "none"
    threats = [threat for row in late for threat in row["threats"]]
    raised = [army for row in late for army in row["armies"]]
    defenses = [run for row in late for run in row["defenses"]]
    far = [run for run in defenses if run[0] > DEFENSE_FAR_YD]
    near = [run for run in defenses if run[0] <= DEFENSE_FAR_YD]

    def turned(runs: list[tuple[float, str]]) -> str:
        return f"{sum(run[1] == 'raider' for run in runs)} of {len(runs)}"

    lines += [
        f"phase 3 opens at {middle([row['start'] / 1000 for row in late])}, with a median Sanity of"
        f" {middle(sanity, '')}, a pull's lowest"
        f" {middle([row['sanity'][0] for row in late if row['sanity']], '')}{was('sanity')}",
        f"gaze hits a raider and gaze: {', '.join(ticks) or 'none'};"
        f" {sum(row['gazes'] for row in late) / reached:.0f} gazes{was('gaze')}",
        f"early turns: {len(turns) / reached:.1f}, {spent / reached:.0f} s,"
        f" {100 * spent / max(sum(row['dealers'] for row in late), 1):.1f}% of the dealers' time"
        f" ({', '.join(f'{way} {count}' for way, count in collections.Counter(turn[1] for turn in turns).most_common()) or 'none'})",
        f"ranged bots within {BESIDE_YD:.0f} yd of a place beside Yogg, hunters aside:"
        f" {100 * beside[0] / max(beside[1], 1):.0f}% of samples from +{MELEE_SPOT_SETTLE_MS // 1000} s;"
        f" {sum(row['beside_deaths'] for row in late) / reached:.2f} of them dead before the first tank{was('beside')}",
        f"area taunts: {len(runs) / reached:.2f} of {sum(row['asked'] for row in late) / reached:.2f} asked for,"
        f" in {sum(bool(row['runs']) for row in late)} of {len(late)} pulls"
        + (f"; each {statistics.mean(run['taunted'] for run in runs):.1f} Guardians,"
           f" {statistics.mean(run['avoided'] for run in runs):.0f} hits avoided,"
           f" {statistics.mean(run['landed'] for run in runs):.0f} landed on a tank;"
           f" {100 * sum(run['back'][0] for run in runs) / max(sum(run['back'][1] for run in runs), 1):.0f}% of them back on"
           f" a tank {AREA_AFTER_MS // 1000} s after, {sum(run['lost'] for run in runs)} raiders killed by a Guardian in the"
           f" {AREA_TAUNT_MS // 1000} s after" if runs else "") + was("area"),
        f"raiders killed by a Guardian before the first tank death: {sum(row['mauled'] for row in late) / reached:.2f}"
        + was("mauled"),
        f"Guardians a paladin tank's Righteous Defense took there: {len(defenses) / reached:.1f}, {len(far) / reached:.1f} of"
        f" them over {DEFENSE_FAR_YD:.0f} yd off; next onto a raider {turned(near)} nearer, {turned(far)} farther"
        + was("defenses"),
        f"Guardians off a tank onto a raider before the first tank death: {flipped}" + was("flips"),
        f"  the tank's threat there: "
        + (f"a median {statistics.median(own for own, _, _ in threats) / 1000:.0f}k against"
           f" {statistics.median(other for _, other, _ in threats) / 1000:.0f}k,"
           f" under {FLIP_THIN_THREAT // 1000}k in"
           f" {100 * sum(own < FLIP_THIN_THREAT for own, _, _ in threats) / len(threats):.0f}% of {len(threats)}"
           if threats else "no probe"),
        f"Guardian samples at 90%+ health before the first tank death: a median"
        f" {middle([row['full'] for row in late if row['full'] is not None], '%')}{was('full')}",
        f"Army of the Dead: {len(raised) / reached:.2f}, in {sum(bool(row['armies']) for row in late)} of {len(late)} pulls"
        + (f"; at Yogg {middle([army['yogg'] for army in raised if army['yogg'] is not None], '%')}, up to"
           f" {statistics.mean(army['peak'] for army in raised):.1f} Guardians on its ghouls,"
           f" {statistics.mean(army['held'] for army in raised):.0f} Guardian-seconds" if raised else ""),
        f"the raid's saves on a tank under {SAVE_LINE_PCT:.0f}%: {sum(row['saves'][1] for row in late) / reached:.1f},"
        f" {sum(row['saves'][0] for row in late) / reached:.1f} of them beside a button that only adds health{was('saves')}",
        f"first tank death: {middle([row['first_tank'] for row in late if row['first_tank'] is not None])},"
        f" none in {sum(row['first_tank'] is None for row in late)}{was('tank')}",
        f"phase 3 to {BURN_PCT:.0f}%: {middle([row['to_burn'] for row in late if row['to_burn'] is not None])};"
        f" from there to the kill: {middle([row['burn'] for row in late if row['burn'] is not None])}{was('burn')}",
    ]
    return lines


def show_survival(trace: Trace) -> None:
    print("SURVIVAL")
    row = survival_row(trace)
    for line in survival_lines([row]):
        print(f"  {line}")
    if row["charms"]:
        print("  insane: " + ", ".join(f"{trace.name(guid)} {clock(when)} {'taken by Induce Madness' if teleported else 'drained'}"
                                       for when, guid, _, teleported in row["charms"]))
    if not row["phase3"]:
        return
    for run in row["phase3"]["runs"]:
        by = f"{trace.name(run['protector'])}'s protection {run['lead'] / 1000:.1f} s before" if run["protector"] else "no protection seen"
        hp = f"{run['yogg']:.1f}%" if run["yogg"] is not None else "?"
        left = f", {run['left']:+.1f} s to the first tank death" if run["left"] is not None else ""
        print(f"    area taunt +{(run['t'] - row['phase3']['start']) / 1000:.1f} s, Yogg {hp}: {trace.name(run['taunter'])},"
              f" {by}: {run['taunted']} Guardians, {run['avoided']:.0f} hits avoided"
              f" (~{run['avoided'] * row['phase3']['size'] / 1000:.0f}k), {run['landed']} on a tank,"
              f" {run['back'][0]} of {run['back'][1]} back on one after{left}")
    for army in row["phase3"]["armies"]:
        hp = f"{army['yogg']:.1f}%" if army["yogg"] is not None else "?"
        print(f"    Army of the Dead +{(army['t'] - row['phase3']['start']) / 1000:.1f} s, Yogg {hp}:"
              f" {trace.name(army['knight'])}, up to {army['peak']} Guardians on its ghouls, {army['held']:.0f}"
              f" Guardian-seconds")


def survival_read(path: pathlib.Path) -> dict:
    return survival_row(Trace(path))


def survival_window(arguments: list[str]) -> int:
    """`--survival` over the pulls named in window reports, or over traces given themselves, in all and by
    composition."""
    parser = argparse.ArgumentParser(description="--survival over the pulls of window reports, or over traces")
    parser.add_argument("--survival", action="store_true", required=True)
    parser.add_argument("--jobs", type=int, default=2, help="traces read at once, as raids may fight beside this")
    parser.add_argument("--window", action="store_true", required=True)
    parser.add_argument("--traces", type=pathlib.Path, default=LOG_ROOT)
    parser.add_argument("paths", type=pathlib.Path, nargs="+")
    args = parser.parse_args(arguments)
    comps = window_pulls(args.paths, args.traces)
    paths = sorted(path for path in comps if path.is_file())
    with ProcessPoolExecutor(args.jobs) as pool:
        read = dict(zip(paths, pool.map(survival_read, paths)))
    print(f"SURVIVAL over {len(read)} of {len(comps)} pulls")
    for line in survival_lines(list(read.values())):
        print(f"  {line}")
    for comp in sorted(set(comps.values()) - {"-"}):
        rows = [row for path, row in read.items() if comps[path] == comp]
        print(f"  {comp}:")
        for line in survival_lines(rows):
            print(f"    {line}")
    return 0


def window_pulls(paths: list[pathlib.Path], traces: pathlib.Path) -> dict[pathlib.Path, str]:
    """Trace -> composition of each pull a window report names, "-" for a trace given itself."""
    named = re.compile(rf"\((\w)\) \|.*?({AHEAD.pulls})")
    comps: dict[pathlib.Path, str] = {}
    for path in paths:
        if path.suffix == ".ndjson":
            comps[path] = "-"
        else:
            comps.update({traces / found[2]: found[1] for found in named.finditer(path.read_text(encoding="utf-8"))})
    return comps


SECTIONS = (
    ("phases", "phase timeline, the Keepers freed, the pre-pull window, Guardian deaths in the back line's"
     " reach and tank pulls, leftover Guardian deaths after the handover", show_phases),
    ("room", "phase 1 moves begun outside the room, and when each role got inside after the pull", show_room),
    ("clouds", "cloud-orbit exposure per role", show_clouds),
    ("fervor", "Sara's Fervor runs, novas on holders, Guardians runners summoned", show_fervor),
    ("novas", "every Shadow Nova: the warning it gave, who it would have killed, what covered them, ladder rows"
     " stacked on a running one, Hand of Sacrifice's cost to its casters", show_novas),
    ("threat", "who the Guardians were on, and taunts", show_threat),
    ("forms", "each bot tank's time out of its tank form while alive in the encounter by phase, its caster form"
     " shifts and the tank form hold's vetoes", show_forms),
    ("portals", "portal waves, assignments, and who never walked for one", show_portals),
    ("phase2", "Constrictor and what the busy melee did per grab, Brain Link, node handovers", show_phase2),
    ("tentacles", "platform tentacle stock, Shattered Illusion stuns, leftovers at phase 3", show_tentacles),
    ("brain", "brain room, the Brain, skulls, reprisal deaths and holds, Induce Madness, stalled walks,"
     " walk speed to the Brain, turns on the spot, exits decided outside the brain room, skull gaze ticks,"
     " the hold short of phase 3, phase 2 burst below and on the platform", show_brain),
    ("cycles", "each brain room wave: the Brain before and after, how late the team entered and why, the door, the"
     " tentacles' first hits and deaths, arrivals on the Brain, the damage seconds there and what they took, the"
     " tentacles standing at phase 3", show_cycles),
    ("phase3", "Heroism, the ranged station, station arrival and Nitro, Immortal Guardians, why they left"
     " the tanks, their power and Drain Life, the tank split and swaps, swings on the raid during a gaze,"
     " beacon heals, stacked heals, who else they reached, the tanks under them, drags and what the healed"
     " Guardian did to its holder, Deafening Roar and Aura Mastery, Lunatic Gaze, the damage split, area"
     " casts, healer mana, phase 2 leftovers and the pets on them, the proper pets' targets to 12 percent,"
     " Army of the Dead's ghouls", show_phase3),
    ("burn", "phase 3's end against the burn under 12 percent: the crossing, Yogg's fall before and after, tank deaths"
     " and the raid's last life from there, the ranged bots' targets and the Guardians' power after", show_burn),
    ("burnmelee", "the melee under 12 percent to the first tank death, in a beacon's 20 s heal, out of it and in gazes:"
     " targets, damage at Yogg and at the Guardians, Yogg's fall, the weight and the damage on the tanks",
     show_burn_melee),
    ("saves", "phase 3's long tank buttons and externals: when, on whom and why, each tank's time in danger before 13"
     " percent and its cover, what was cooling there, its cover under it with 2+ Guardians at 70 percent or more on"
     " it, what was ready at each tank death", show_saves),
    ("ahead", "phase 3's heals timed before the Guardians' swings: how many, who cast them and how they ended, the"
     " instants on a tank the next swings would kill, the tanks dead within 4 s from 60%% or more, and to the first tank"
     " death the share of the Guardians' hits with a cast heal under way, the healers' mana and the raid's deaths; with"
     " --window <reports or traces> the same over a set of pulls", show_ahead),
    ("survival", "whichever Keepers helped: the insane, skull hits taken walking and standing, sideways walks, Sanity"
     " when phase 3 opens, gaze hits by role, early turns, the ranged beside Yogg, area taunts and the hits they"
     " avoided, Guardians off a tank onto a raider and the threat there, Army of the Dead's ghouls, portal waves,"
     " Heroism in the third trip, the walks back in phase 1, the dodges on the platform with the jumps of Malady of the"
     " Mind and the raiders a Death Ray hit, repeated totem calls, Righteous Defense by distance, the"
     " raid's saves beside a button that only adds health, the first tank death, 12%% to the kill; with"
     " --window <reports or traces> the same over a set of pulls",
     show_survival),
    ("facing", "each tank's live Guardians in front and behind, in and out of gazes, the hits a second and damage"
     " they landed from each side, pile turns and gaze branches", show_facing),
    ("pets", "each proper pet in phase 3 to 12 percent: when it was summoned, its own casts a minute on enemies"
     " and on Yogg, yogg.petautocast", show_pets),
    ("rez", "deaths and battle rezzes before phase 3, each non-tank druid's failed Rebirths against the caster"
     " form mana floor and raid.rebirthform, a bear tank's Rebirth in phase 2 and the seconds it could have cast it,"
     " the dead when phase 3 opened", show_rez),
    ("crush", "Crush and who took it, knockback, Death Rays and the last walk before each", show_crush),
    ("sanity", "Sanity minima, trips below, the bench, Rebirths into Insane", show_sanity),
)
SUMMARY = ("phases", "burn")


def main() -> int:
    if "--window" in sys.argv:
        if "--survival" in sys.argv:
            return survival_window(sys.argv[1:])
        return judged_window(AHEAD, ahead_row, sys.argv[1:])
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
