#!/usr/bin/env python3
"""Read a Blood-Queen Lana'thel pull from a RaidObs trace: the air phases and every bot duty.

    blood_queen_lana_thel.py <file>               every section
    blood_queen_lana_thel.py <file> --phases      bql.phase: ground, center, air
    blood_queen_lana_thel.py <file> --pace        her health and the players alive each minute and at her Berserk
    blood_queen_lana_thel.py <file> --targets     per bot: the resolver branches it was handed, its brake
    blood_queen_lana_thel.py <file> --tanks       per tank: its role, from when
    blood_queen_lana_thel.py <file> --mirror      each Blood Mirror link: who carried it, its role, the damage, a death
    blood_queen_lana_thel.py <file> --landings    each landing: her and the main tank off the tank spot 6 s later,
                                                  its bql.tankstand and leaps, links off the mirror tank in 15 s
    blood_queen_lana_thel.py <file> --bites       each Frenzied Bloodthirst: who the biter was handed, a damage
                                                  dealer's rank by damage done, the target's pause, how it ended
    blood_queen_lana_thel.py <file> --vampires    vampires, Essence and Frenzy seconds each minute; each Frenzy
                                                  wave's bite delays and bql.bitehold holds
    blood_queen_lana_thel.py <file> --mana        per healer: mana at each minute, when it ran dry; every Innervate
    blood_queen_lana_thel.py <file> --heal        per 30 s: damage the players took against healing and absorbs
    blood_queen_lana_thel.py <file> --collisions  direct heals started on a player another healer's was still being
                                                  cast on: overhealing, targets; bql.healskip handoffs
    blood_queen_lana_thel.py <file> --mirrorheal  the mirror tank's healing per healer while it lived, its last 10 s,
                                                  Beacon of Light, its healer's reach in the opening; bql.mirrorhealer
    blood_queen_lana_thel.py <file> --redirects   each hunter's and rogue's Misdirection or Tricks, by target
    blood_queen_lana_thel.py <file> --firstbite   her first bite: the plan, the Misdirection's 35079 transfer and
                                                  the hunter's brake from its end, Bladestorm and Killing
                                                  Spree before it, the bitten
    blood_queen_lana_thel.py <file> --cc          each mind-controlled vampire: the bots set to control it, a kill
    blood_queen_lana_thel.py <file> --fear        each Incite Terror: how many it feared, the Mass Dispels on them,
                                                  each Tremor Totem's pulse and the party it freed,
                                                  the shadows carrier: feared, its fear guard or ward, a death
    blood_queen_lana_thel.py <file> --pact        each Pact of the Darkfallen member: the place it walked to
    blood_queen_lana_thel.py <file> --meets       each bot bite: Frenzy to bite, the biter's and its target's walk;
                                                  each Pact: its length, its hits on others; both beside the
                                                  figures from before targets walked to their biters
    blood_queen_lana_thel.py <file> --shadows     each Swarming Shadows carrier: the lanes it walked, its walk's
                                                  delay after the warning, lane walks laying trail past her
    blood_queen_lana_thel.py <file> --spread      per bot: ground and air nodes, melee group, shadow dodges, detours
    blood_queen_lana_thel.py <file> --loops       each run of a bot's stand and dodge walks taking turns, its
                                                  bql.detour value; bot-seconds by that value
    blood_queen_lana_thel.py <file> --whirl       each Bloodbolt Whirl: air nodes let go, splashes and deaths around it
    blood_queen_lana_thel.py <file> --splash      each regular Twilight Bloodbolt volley: whom each splash hit
    blood_queen_lana_thel.py <file> --defensives  tank buttons and calls to a human tank
    blood_queen_lana_thel.py <file> --loose       each stretch she struck a player who is no tank: whom, her main
                                                  tank then and its immunity, deaths to her melee or Blood Mirror
    blood_queen_lana_thel.py <file> --covers      each Bloodbolt Whirl: raid cooldowns cast and held for a later one;
                                                  casts outside a Whirl
    blood_queen_lana_thel.py <file> --dispels     Dispel Magic, Cleanse and Cleanse Spirit on a frenzied player,
                                                  and the pacify each lifted
    blood_queen_lana_thel.py <file> --treants     each Force of Nature: her distance from the room centre, each
                                                  treant's and its height; the reads icc bql treant hold vetoed
    blood_queen_lana_thel.py <file> --cheats      this encounter's cheat uses
    blood_queen_lana_thel.py <file> --guide       each video guide tactic: what the pull measured against its pass
                                                  threshold

What the generic views miss here:

- **`bql.phase` follows her own air phase**: `center` from the moment she turns passive to walk to the
  middle of the room (Incite Terror there), `air` from takeoff, gravity off, until she lands, `ground`
  otherwise. Per bot, so a step starts at the first bot to note it.
- **`bql.target` is the resolver branch**: `boss`, `skull`, `brake` (held off her by the threat
  brake), `bite` (frenzied: the bite is all it does) or `kill` (a mind-controlled vampire no bot can
  control). `bql.brake` is `1` while braked: past 90% of her holder's threat until under 80%, every
  tank but the main one, a damage-dealer mirror too, until the first vampire, and until then any other
  damage dealer past 85% of the planned first vampire's threat (`bql.firstvampire`) until under 80%, and
  the Misdirecting hunter from the end of its 35079 transfer onto that player; `--firstbite` lines them up.
- **`bql.tank` is a role per tank**: `1` main (holds her on the tank spot), `2` mirror (stands on the
  main tank, so Blood Mirror takes it; a damage dealer when the raid has one tank), `3` spare (fights in
  a melee group); `0` off the roster. **`bql.tankstand`** is the main tank's stand: `spot` the tank
  spot, `shift` a spot 2-6 yd beside it when a shadow fouls it, `fouled` none clear, `none` fetching
  her; `--landings` reads it at each landing with Charge, Intercept and Feral Charge.
- **Blood Mirror 70838 is on the player linked to her victim**, who takes each hit the victim took again
  as 70821; `--mirror` lists each carrier with its `bql.tank` role and the mirrored damage. **`bql.hold`**
  is `1` while a bot that is no main or mirror tank is held where it stands at the pull, until the mirror
  carries the link or 5.5 s pass, so the mirror is the nearest player to the main tank.
- **`bql.bite` is the player a vampire was handed to bite**, from 8 s before its Frenzy on, `0` once the
  Frenzy ends; two biters may trade picks until one is called. **`bql.bitecall`** is `1` on a pick called
  to walk to its biter, 1 s plus its walk before the Frenzy, until bitten or let go; a human pick, the
  mirror tank, and a pick whose biter carries Swarming Shadows or holds its bite are not called. `--meets`
  sums what both walked, off snapshots: the biter from its Frenzy, the pick from its call. Frenzied
  Bloodthirst is row 2083 (70877, 71474 on 25-man). A window ends `bit` on an Essence of the Blood Queen
  (row 2087) within 1 s, `frenzy` on Uncontrollable Frenzy 70923, the mind control for a bite never made.
  `--bites` ranks a handed damage dealer by the snapshot's cumulative damage done (pets folded in) among
  the roster melee and ranged alive then, no vampire (rows 2082, 2083, 2087), not the biter: `#1 of 12` is
  the top one. **`bql.bitehold`** is `1` while a biter, from 8 s before its Frenzy on, holds its bite
  until the air spread ends (a human bites when he likes), `0` once it may bite; older traces also hold
  `2`, a hold on the ground so the pair's next Frenzy started late enough to wait the next spread out.
  `--vampires` sums Essence (rows 2082, 2087: +100% damage) and Frenzy seconds over the roster to each
  minute, the clearest read of what a bite delay costs, as each one shifts every later wave; a wave is the
  Frenzies starting within 15 s of its first. **`bql.bitewait`** is `1` while a called pick, or one handed
  to a frenzied biter that is not held, pauses its stand walk, the latter from over 3 yd off until bitten
  or handed on, so the biter catches it; `--bites` sums the pause per window.
- **`bql.healskip` is the player a bot healer heals instead** of the one the shared heal pick chose,
  whom another healer's direct heal was still being cast on; `0` otherwise. `--collisions` counts
  direct heals with a cast time (by name) started while another healer's was on the same target,
  and the overhealing on them against the rest. **`bql.mirrorhealer` is `1` on the bot healer that
  heals the mirror tank first**; `--mirrorheal` follows the roster's first mirror (`bql.tank` `2`)
  until it dies: each healer's effective healing on it and its share of the healer's own, the casts on
  a player in its last 10 s and those on it, how long Beacon of Light 53563 sat on it and on the
  main tank, and how long in its first 20 s no `bql.mirrorhealer` holder stood within 38.5 yd of it
  (snapshots).
- **`bql.cc` is the mind-controlled vampire a CC bot holds**, `0` once released. **`bql.kill`** is `1`
  on a vampire no bot could control for 2 s, which the damage dealers then kill.
- **`bql.massdispel` is the feared player a priest centres Mass Dispel on**, `0` once none is worth
  it; a feared Swarming Shadows carrier comes first. Incite Terror is 73070, Mass Dispel 32375. **A
  carrier whose trail outlasts her walk to the centre casts its own fear guard** on the way: Berserker
  Rage 18499, Anti-Magic Shell 48707, Lichborne 49039, Cloak of Shadows 31224, Fear Ward 6346 or
  Divine Shield 642; `--fear` shows it per Incite Terror. **`bql.wardkeeper` is `1` on the priest that
  keeps its Fear Ward** for the first carrier with no guard of its own whose trail outlasts an Incite
  Terror by 0.5 s, at any fear; `--fear` lists whom each keeper warded and when.
- **`bql.tremor` is the node a shaman drops Tremor Totem 8143 on**, 1-45, from 8 s before her walk until
  the Whirl's air nodes let go; it pulses every 3 s from the drop, freeing its party within 30 yd.
  **`bql.tremorparty`** is that shaman's guid on each party member it covers (no tank, nobody on side
  duty), `0` outside the window.
- **`bql.pact` is where a Pact member walks**: the meeting place's `x y`, picked once per Pact for the
  shortest longest walk, or `human` once the bots walk to a human member who didn't come, `none` outside
  a Pact; older traces hold `spot 1` 6 yd south of the centre, `2` and `3` 8 yd either side of it.
  `--meets` counts the Pact's own hits, 71341, on players outside it.
- **`bql.curve` is a carrier's lane**: `1` outer rising, `2` outer falling, `3` inner rising, `4`
  inner falling; `0` once its trail ends. `--shadows` gives each carrier's delay from its warning 71264
  to its first lane walk (a move by `icc bql swarming shadows`), late from 0.5 s, and flags each lane
  walk of 20 yd or more from the carrier's last snapshot position whose stretch walked once its own
  trail 71265 lands (at 7 yd/s from the walk's start) passes within 5 yd of her, through her melee.
- **`bql.slot`** is a ground node 1-30 (healers, ranged), **`bql.airslot`** a node 1-45 from her walk to
  the centre until 3 s after Bloodbolt Whirl 71772 ends, as its last bolts land up to 2.5 s after it,
  **`bql.group`** a melee group 1-5; `0` given up. `--whirl` splits each Whirl's Bloodbolt Splash
  hits (71447 row) and its bolt (71446 row) and splash deaths at the moment the air nodes let go.
  `--splash` gives each splash hit of a regular Twilight Bloodbolt (71818 row) to the bolt of its
  volley whose target stood nearest, a splash never hitting its own target, and counts the hits on
  the main tank or mirror (`bql.tank`). **`bql.groupspot`** is where a melee duty bot stands: `own`
  its group's spot, `shared` the nearest group's when its own found none, `none` off a group spot;
  `--splash` splits the melee bolts by it, and reads her first bite: how far off her and off her line
  to the room centre the bitten player stood, her distance from the ramp spot where she stopped after
  it, and the melee splash before her first walk to the centre.
  **`bql.dodge`** is a bot stepping off a shadow: `melee` (in her reach, ground only), `mirror` (within
  5 yd of the main tank, ground only), `clear`, `blocked`, `none`. **`bql.detour`**
  is a bite, Pact or stand walk round shadows and a ring round her victim (Blood Mirror takes the
  player nearest it) as wide as the mirror tank's distance plus 1 yd, 3 yd at least, inside both ends
  of the walk: `via` a point clear of them, `blocked` none found, `none`. A blocked bite or Pact walk
  goes straight; a blocked stand walk across a shadow, a tank's excepted, stops where it is. A bot
  is dealt a ground or air node its straight walk reaches past every shadow before a nearer one it
  can't. `--loops` finds a stand walk and a dodge taking turns, 5 turns or more each within 0.7 s of
  the last.
- **`bql.defensive` is the tank ladder's pick**, a cast name, `idle` outside a window: any tank or
  damage-dealer mirror under 40%, and the last minute before Berserk for her holder and the mirror.
  `bql.humancall` is a call to a human tank.
- **`bql.coversave` is `1` while a bot holds a raid cooldown dealt for a Whirl** (`icc.cover`, 1-5 in
  `RaidCover` order) because it would not be back for a later Whirl before Berserk; `0` otherwise.
- **`--guide` reads the video guide's tactics off auras, casts and probes**: bot bites landing in an air
  spread (her walk until the Whirl's air nodes let go) with Frenzy left to wait it out (its end past
  the spread's by the run to the first pick at 7 yd/s and 2.5 s; with less the bite is forced, as no
  ground hold keeps a pair's next Frenzy out of it), `bql.bitehold` holds and a mind control after
  one, `bql.bite` picks on an immune player, the first Bloodlust or Heroism against each Whirl's let-go,
  the personal buttons (Anti-Magic Shell, Icebound Fortitude, Barkskin, Cloak of Shadows, Divine
  Protection, Divine Shield) up at each Whirl on its eligible bots (no tank, a paladin, rogue, death
  knight or druid, not frenzied), saved buttons spent off a Whirl at 25% health or more (the lowest
  of the snapshots either side of the cast and the player's health after each of its own damage and
  heal rows in the 1 s up to it, which hold the hits that pushed the button) with the next Whirl
  closer than their shortest cooldown (a player's own casts closer together than it show a talent
  or set bonus, a feral druid's 48 s Barkskin), none the player cast again at that Whirl, none by a
  carrier from 5 s before its Swarming Shadows to 250 ms after (Cloak of Shadows wipes the warning),
  and Swarming Shadows ticks on a bot in the 10 s after its own trail; one under her fear counts apart
  unless the bot also took one in the 0.6 s before the fear landed (a shadow ticks every 0.5 s), as the
  fear's flee is the core's, not the bot's walk.
  Bite timing, lust and saved buttons count only air spreads and Whirls before her Berserk. `pact
  cover` counts Pacts with Aura Mastery or Divine Sacrifice cast from 6 s before one to its end,
  those cast at the last Whirl before Berserk, which needs Divine Sacrifice if the pull casts any (a
  10-man paladin without Divine Guardian never does), and Aura Mastery cast at any Whirl, which fails
  it (it does nothing for a Whirl's shadow and arcane bolts); `first vampire` compares the last
  Misdirection on a player who is no tank before her first bite (the 70867 row), or with no bot hunter
  the last `bql.firstvampire`, with the player she bit and that player's damage rank; `nitro` sorts
  each Nitro Boosts 54861 by walk: `bite` while frenzied, `keeper` the ward keeper in the 8 s before an
  Incite Terror or the pull's end, `mirror` the mirror tank over 15 yd from the main tank, `pact` a
  Pact member, `other`.
- **`bql.pactcover` is the cover a paladin casts for a Pact of the Darkfallen**: `1` Aura Mastery, `2`
  Divine Sacrifice (`RaidCover` order), `0` once cast, once a cover runs, or the Pact ends.
  **`bql.firstvampire`** is `1` on the planned first vampire, the eligible damage dealer with the most
  threat on her from 8 s, whom a hunter Misdirects onto and who stands 7.5 yd (a hunter 17) behind her
  toward the room centre, at least 12.5 yd off the tank spot, until her first bite; `0` once a vampire
  is seen.
"""
from __future__ import annotations

import bisect
import collections
import math
import pathlib
import sys

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import icecrown_citadel as icc  # noqa: E402
from raidobs import geometry  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.probes import emitted_keys, holder_spans, resolve_guids, silent_keys  # noqa: E402
from raidobs.trace import Trace, clock, death_records, first_deaths, notes, roster_guids  # noqa: E402

ENCOUNTER = "blood-queen-lana-thel"
TITLE = "Blood-Queen Lana'thel"
NPC_BLOOD_QUEEN = 37955
BERSERK = 26662
PACE_MARKS = (60000, 120000, 180000, 240000, 300000)
CARRIER_FEAR_GUARDS = (18499, 48707, 49039, 31224, 6346, 642)
GUARD_LEAD_MS = 5000
GUARD_TAIL_MS = 250
FEAR_DEATH_MS = 12000
FRENZIED_BLOODTHIRST = (70877, 71474)
ESSENCE_OF_THE_BLOOD_QUEEN = (70879, 71525, 71530, 71531)
QUEEN_ESSENCE = (70867, 71473, 71532, 71533)
VAMPIRE_AURAS = FRENZIED_BLOODTHIRST + ESSENCE_OF_THE_BLOOD_QUEEN + QUEEN_ESSENCE
DEALT_COLUMN = 11
HP_COLUMN = 5
DAMAGE_ROLES = ("melee", "ranged")
BLOOD_MIRROR_LINK = 70838
BLOOD_MIRROR_DAMAGE = 70821
INNERVATE = 29166
MANA_MARKS = (60000, 120000, 180000, 240000, 300000)
MANA_SAMPLE_MS = 2000
OOM_PCT = 5.0
HEAL_BIN_MS = 30000
HEAL_COLUMNS = ("taken", "healers", "others", "absorbed", "over")
DIRECT_HEALS = frozenset({"Holy Light", "Flash of Light", "Greater Heal", "Flash Heal", "Binding Heal", "Healing Wave",
                          "Lesser Healing Wave", "Chain Heal", "Nourish", "Regrowth", "Healing Touch"})
HEAL_LAND_EARLY_MS = 300
HEAL_LAND_LATE_MS = 700
CRITICAL_PCT = 25.0
MEDIUM_PCT = 65.0
HEAL_BANDS = ("under 25%", "25-65%", "65% and up")
MIRROR_HEALER = "bql.mirrorhealer"
MIRROR_LAST_MS = 10000
MIRROR_OPENING_MS = 20000
HEAL_REACH_YD = 38.5
BEACON_OF_LIGHT = 53563
REDIRECTS = {34477: "Misdirection", 57934: "Tricks"}
REDIRECT_COOLDOWN_MS = 30000
UNCONTROLLABLE_FRENZY = 70923
PACT_OF_THE_DARKFALLEN = 71340
PACT_SPLASH = 71341
PACT_CAST_MS = 1000
PACT_END_SLACK_MS = 100
BITE_CALL = "bql.bitecall"
WALK_STEP_YD = 0.3
MEETS_BEFORE = {
    1: {"bite_p50": 2.7, "bite_p90": 5.4, "biter_yd": 19.0, "target_s": 0.0, "target_yd": 0.3,
        "pact_s": 3.3, "pact_p90": 4.5, "pact_hits": 19.5},
    3: {"bite_p50": 3.1, "bite_p90": 5.5, "biter_yd": 20.1, "target_s": 0.0, "target_yd": 0.1,
        "pact_s": 3.3, "pact_p90": 4.9, "pact_hits": 19.3},
}
SWARMING_SHADOWS = (71264, 71265)
INCITE_TERROR = 73070
MASS_DISPEL = 32375
FEAR_WARD = 6346
TREMOR_TOTEM = 8143
TREMOR_PULSE_MS = 3000
TREMOR_LOOK_MS = 12000
PULSE_SLACK_MS = 500
WARD_LEAD_MS = 8000
BLOODBOLT_WHIRL = 71772
WHIRL_BOLTS = (71446, 71478, 71479, 71480)
WHIRL_SPLASHES = (71447, 71481, 71482, 71483)
WHIRL_SPAN_MS = 12000
REGULAR_BOLTS = (71818, 71819, 71820, 71821)
VOLLEY_MS = 4000
SPLASH_MATCH_MS = 100
HER_MOVED_YD = 1.0
HER_MOVED_MS = 1000
# her fear lasts 4 s; one removed this long before that was dispelled
FEAR_MS = 4000
FEAR_EARLY_MS = 500
# fear auras starting this close together are one Incite Terror
FEAR_WAVE_MS = 1000
OUTCOME_SLACK_MS = 1000
MERGE_GAP_MS = 500
TARGET_BRANCHES = ("boss", "skull", "brake", "bite", "kill")
TANK_ROLES = {"1": "main", "2": "mirror", "3": "spare", "0": "off"}
LANES = {"1": "outer rising", "2": "outer falling", "3": "inner rising", "4": "inner falling"}
DEFENSIVE = "bql.defensive"
HUMAN_CALL = "bql.humancall"
# a button counts for a window from this long before it opens until this long after it closes
WINDOW_LEAD_MS = 1500
WINDOW_TAIL_MS = 1500
COVER_DEALT = "icc.cover"
COVER_SAVE = "bql.coversave"
# icc.cover writes the RaidCover enum value, so these keys follow its order
RAID_COVERS = {"1": "Aura Mastery", "2": "Divine Sacrifice", "3": "Anti-Magic Zone", "4": "Divine Hymn",
               "5": "Tranquility"}
# match by id, a channel's ticks share its name
COVER_SPELLS = {31821: "Aura Mastery", 64205: "Divine Sacrifice", 51052: "Anti-Magic Zone", 64843: "Divine Hymn",
                48447: "Tranquility"}
# cast names, any rank
TANK_BUTTONS = frozenset({"Last Stand", "Shield Wall", "Divine Protection", "Barkskin", "Frenzied Regeneration",
                          "Survival Instincts", "Anti-Magic Shell", "Vampiric Blood", "Icebound Fortitude"})
IMMUNITIES = {642: "Divine Shield", 1022: "Hand of Protection", 5599: "Hand of Protection",
              10278: "Hand of Protection", 45438: "Ice Block"}
LOOSE_NAMES = 4
BITE_HOLD = "bql.bitehold"
FRENZY_MS = {70877: 15000, 71474: 10000}
AIR_HOLD_SPARE_MS = 2500
VAMPIRE_WAVE_MS = 15000
VAMPIRE_HOLDS = {"1": "air", "2": "ground"}
IMMUNE_GRACE_MS = 500
LUSTS = {2825: "Bloodlust", 32182: "Heroism"}
PERSONALS = {48707: "Anti-Magic Shell", 48792: "Icebound Fortitude", 22812: "Barkskin", 31224: "Cloak of Shadows",
             498: "Divine Protection", 642: "Divine Shield"}
DIVINE_SHIELD = 642
PALADIN, ROGUE, DEATH_KNIGHT, DRUID = 2, 4, 6, 11
PERSONAL_CLASSES = (PALADIN, ROGUE, DEATH_KNIGHT, DRUID)
PERSONAL_PASS = 0.75
SAVED_COOLDOWN_MS = {22812: 60000, 48707: 45000, 48792: 120000, 31224: 60000, 498: 120000}
SAVED_SLACK_MS = 2000
SAVED_NAMES = 4
LAST_RESORT_PCT = 25.0
LAST_RESORT_LOOKBACK_MS = 1000
SHADOW_TICKS = (71268, 72635, 72636, 72637)
FEAR_STOOD_MS = 600
WALK_BACK_MS = 10000
WALK_BACK_PASS = 1.0
HUNTER = 3
PACT_COVER = "bql.pactcover"
PACT_COVER_SPELLS = {31821: "Aura Mastery", 64205: "Divine Sacrifice"}
COVER_RUN_MS = 6000
PACT_COVER_PASS = 2
FRIENDLY_DISPELS = {527: "Dispel Magic", 988: "Dispel Magic", 4987: "Cleanse", 51886: "Cleanse Spirit"}
FRENZY_PACIFY = (72649, 72650)
PACIFY_LIFT_MS = 1500
FORCE_OF_NATURE = 33831
TREANT = 1964
TREANT_SEEN_MS = 2000
TREANT_HOLD = "icc bql treant hold"
UPPER_FLOOR_Z = 395.0
FIRST_VAMPIRE = "bql.firstvampire"
MISDIRECTION = 34477
MISDIRECTION_PROC = 35079
BRAKE = "bql.brake"
BURSTS = {46924: "Bladestorm", 51690: "Killing Spree"}
NITRO = 54861
NITRO_KINDS = ("bite", "keeper", "mirror", "pact", "other")
NITRO_MIRROR_FROM_YD = 15.0
BITE_WAIT = "bql.bitewait"
SHADOW_TRAIL = 71265
SHADOWS_WALK = "icc bql swarming shadows"
PAST_HER_YD = 5.0
PAST_HER_LEG_YD = 20.0
WARNING_MS = 2500
RUN_YD_PER_MS = 0.007
WALK_LATE_MS = 500
STAND_WALK = "icc bql stand"
DODGE_WALK = "icc bql dodge"
LOOP_GAP_MS = 700
LOOP_TURNS = 5
GROUP_SPOT = "bql.groupspot"
TANK_STAND = "bql.tankstand"
TANK_SPOT = (4630.71, 2769.42)
LANDING_SETTLE_MS = 6000
LANDING_LINK_MS = 15000
LEAP_LEAD_MS = 2000
LEAPS = frozenset({"Charge", "Intercept", "Feral Charge - Bear", "Feral Charge - Cat"})
RAMP_SPOT = (4621.51, 2769.42)
ROOM_CENTER = (4595.71, 2769.42)
LATCH_STILL_MS = 1000
LATCH_STILL_YD = 0.3
LATCH_STEP_MS = 250
LATCH_WITHIN_MS = 10000


def mine(trace: Trace) -> bool:
    return encounter_of(trace) == ENCOUNTER


def refuse(trace: Trace, title: str) -> bool:
    print(title)
    if mine(trace):
        return False
    print(f"  not a {TITLE} pull")
    return True


def show_banner(trace: Trace) -> None:
    icc.show_banner(trace)
    if not icc.is_icc(trace):
        return
    if not mine(trace):
        print(f"  not a {TITLE} pull, every section below reads empty")
        return
    gone = [key for key, _, _ in silent_keys(emitted_keys(trace), ENCOUNTER)]
    print(f"probes absent from this trace: {', '.join(gone)}" if gone else "all bql.* probes present")


def show_phases(trace: Trace) -> None:
    if refuse(trace, "PHASES"):
        return
    steps = icc.phase_steps(trace)
    if not steps:
        print("  bql.phase never written")
        return
    print("  bql.phase, each step from the first bot to note it\n")
    print(f"    {'from':>9}  {'held':>9}  phase")
    for value, start, stop in steps:
        print(f"    {clock(start):>9}  {clock(stop - start):>9}  {value}")


def pace_rows(trace: Trace) -> list[tuple[str, int, float, int]]:
    """`(label, t, her health %, roster alive)` at each PACE_MARKS minute the pull reached, then at her
    Berserk cast if she cast it, read off the first snapshot at or past each."""
    queen = next((guid for guid, entry in trace.entries.items() if entry == NPC_BLOOD_QUEEN), None)
    roster = roster_guids(trace)
    wanted = [(clock(mark)[:4], mark) for mark in PACE_MARKS]
    wanted += [("Berserk", rec["t"]) for rec in trace.of("cast")
               if rec.get("sp") == BERSERK and rec.get("s") == queen][:1]
    wanted.sort(key=lambda item: item[1])
    health: dict[int, float] = {}
    rows = []
    for snap in trace.of("snap"):
        sampled = False
        for row in snap.get("u", []):
            if len(row) > 5:
                health[row[0]] = row[5]
                sampled |= row[0] == queen
        while sampled and len(rows) < len(wanted) and snap["t"] >= wanted[len(rows)][1]:
            label, when = wanted[len(rows)]
            rows.append((label, when, health[queen], sum(health.get(guid, 0) > 0 for guid in roster)))
    return rows


def show_pace(trace: Trace) -> None:
    if refuse(trace, "PACE"):
        return
    rows = pace_rows(trace)
    if not rows:
        print("  her health never sampled")
        return
    print("  her health and the players alive at each minute and at her Berserk\n")
    for label, when, hp, alive in rows:
        mark = f"{label} {clock(when)}" if label == "Berserk" else label
        print(f"    {mark:<17}  {hp:5.1f}%  {alive} alive")


def value_counts(trace: Trace, key: str) -> dict[int, collections.Counter]:
    """Per guid: how many spans each value of `key` started."""
    rows: dict[int, collections.Counter] = {}
    for guid, spans in holder_spans(trace, key, icc.pull_end(trace)).items():
        rows[guid] = collections.Counter(value for value, _, _ in spans)
    return rows


def counted(counts: collections.Counter, order: tuple[str, ...] = ()) -> str:
    keys = [key for key in order if counts[key]] + sorted(key for key in counts if key not in order)
    return ", ".join(f"{key} {counts[key]}" for key in keys) or "-"


def show_targets(trace: Trace) -> None:
    if refuse(trace, "TARGETS"):
        return
    rows = value_counts(trace, "bql.target")
    brakes = value_counts(trace, "bql.brake")
    if not rows and not brakes:
        print("  bql.target and bql.brake never written")
        return
    print("  per bot: spans of each resolver branch, threat brake spans\n")
    for guid in sorted(set(rows) | set(brakes), key=trace.name):
        braked = brakes.get(guid, collections.Counter())["1"]
        print(f"    {trace.name(guid)}  {counted(rows.get(guid, collections.Counter()), TARGET_BRANCHES)}"
              f"  brake {braked}")


def show_tanks(trace: Trace) -> None:
    if refuse(trace, "TANKS"):
        return
    spans = holder_spans(trace, "bql.tank", icc.pull_end(trace))
    if not spans:
        print("  bql.tank never written")
        return
    print("  per tank: its role, from when\n")
    for guid in sorted(spans, key=trace.name):
        held = ", ".join(f"{TANK_ROLES.get(value, value)} {clock(start)}" for value, start, _ in spans[guid])
        print(f"    {trace.name(guid)}  {held}")


def aura_windows(trace: Trace, spells) -> list[tuple[int, int, int]]:
    """`(player, start, stop)` per stretch the player held any of `spells`, stretches less than half a
    second apart merged, the last one running to the pull's end."""
    end = icc.pull_end(trace)
    held: dict[int, list[list[int]]] = {}
    open_at: dict[tuple[int, int], int] = {}
    for rec in trace.of("aura"):
        if rec.get("sp") not in spells:
            continue
        key = (rec["d"], rec["sp"])
        if not rec.get("r"):
            open_at.setdefault(key, rec["t"])
        elif key in open_at:
            held.setdefault(rec["d"], []).append([open_at.pop(key), rec["t"]])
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


def timed_values(trace: Trace, key: str, guid: int, start: int, stop: int,
                 skip=("none", "0")) -> list[tuple[str, int]]:
    """`(value, t)` per note `guid` wrote under `key` inside the window, a repeat of the one before folded
    away."""
    out: list[tuple[str, int]] = []
    for rec in sorted(notes(trace, key), key=lambda rec: rec["t"]):
        value = str(rec.get("txt", ""))
        if rec["g"] != guid or not start <= rec["t"] <= stop or value in skip:
            continue
        if not out or out[-1][0] != value:
            out.append((value, rec["t"]))
    return out


def values_inside(trace: Trace, key: str, guid: int, start: int, stop: int, skip=("none", "0")) -> list[str]:
    """The notes `guid` wrote under `key` inside the window, a repeat of the one before folded away."""
    return [value for value, _ in timed_values(trace, key, guid, start, stop, skip)]


def column_samples(trace: Trace, column: int) -> tuple[list[int], list[dict[int, float]]]:
    """Each snapshot's stamp and the `column` of every row it carries, by guid."""
    times: list[int] = []
    samples: list[dict[int, float]] = []
    for snap in trace.of("snap"):
        sample = {row[0]: row[column] for row in snap.get("u", []) if len(row) > column}
        if sample:
            times.append(snap["t"])
            samples.append(sample)
    return times, samples


def sampled_at(samples: tuple[list[int], list[dict[int, float]]], when: int) -> dict[int, float]:
    times, rows = samples
    index = bisect.bisect_right(times, when) - 1
    return rows[index] if index >= 0 else {}


def lowest_around(samples: tuple[list[int], list[dict[int, float]]], guid: int, when: int) -> float | None:
    times, rows = samples
    after = bisect.bisect_right(times, when)
    return min((row[guid] for row in rows[max(after - 1, 0):after + 1] if guid in row), default=None)


def health_after(trace: Trace, row: dict) -> float:
    if row["e"] != "dmg":
        return row["hp"]
    pool = trace.maxhp_at(row.get("d"), row["t"])
    return max(row["hp"] - 100.0 * row.get("a", 0) / pool, 0.0) if pool else row["hp"]


def damage_rank(trace: Trace, dealt: dict[int, float], vampires: dict[int, list[tuple[int, int]]],
                dead: dict[int, int], biter: int, pick: int, when: int) -> tuple[int, int] | None:
    """`(rank, of)` of the handed player's damage done among the damage dealers a bite could take then:
    roster melee and ranged, alive, no vampire, not the biter; None for anyone else."""
    eligible = [guid for guid in roster_guids(trace)
                if trace.role(guid) in DAMAGE_ROLES and guid != biter and guid in dealt
                and dead.get(guid, when + 1) > when
                and not any(start <= when <= stop for start, stop in vampires.get(guid, ()))]
    if pick not in eligible:
        return None
    return 1 + sum(dealt[guid] > dealt[pick] for guid in eligible), len(eligible)


def applied(trace: Trace, guid: int, spells, start: int, stop: int) -> bool:
    return any(rec["d"] == guid and rec.get("sp") in spells and not rec.get("r") and start <= rec["t"] <= stop
               for rec in trace.of("aura"))


def paused_ms(waits: dict[int, list[tuple[str, int, int]]], picks: list[str], start: int, stop: int) -> int:
    return sum(max(0, min(high, stop) - max(low, start))
               for pick in {int(value) for value in picks if value.isdigit()}
               for held, low, high in waits.get(pick, ()) if held == "1")


def picks_held(spans: list[tuple[str, int, int]], start: int, stop: int) -> list[tuple[str, int]]:
    """`(value, t)` per pick held in the window, one handed before it opened stamped at its start."""
    out: list[tuple[str, int]] = []
    for value, low, high in spans:
        if value not in ("none", "0") and high > start and low <= stop and (not out or out[-1][0] != value):
            out.append((value, max(low, start)))
    return out


def bite_rows(trace: Trace) -> list[dict]:
    """Per Frenzied Bloodthirst: `biter`, `start`, `stop`, the `picks` bql.bite handed it inside with
    each one's `ranks` (`damage_rank` then), `paused` ms its picks held their stand walk for it, and
    `outcome`: bit, frenzy, died, or open."""
    dead = first_deaths(trace)
    dealt = column_samples(trace, DEALT_COLUMN)
    waits = holder_spans(trace, BITE_WAIT, icc.pull_end(trace))
    handed = holder_spans(trace, "bql.bite", icc.pull_end(trace))
    vampires: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for guid, start, stop in aura_windows(trace, VAMPIRE_AURAS):
        vampires[guid].append((start, stop))
    rows = []
    for biter, start, stop in aura_windows(trace, FRENZIED_BLOODTHIRST):
        timed = picks_held(handed.get(biter, []), start, stop)
        ranks = [damage_rank(trace, sampled_at(dealt, when), vampires, dead, biter, int(value), when)
                 if value.isdigit() else None for value, when in timed]
        if applied(trace, biter, ESSENCE_OF_THE_BLOOD_QUEEN, stop - OUTCOME_SLACK_MS, stop + OUTCOME_SLACK_MS):
            outcome = "bit"
        elif applied(trace, biter, (UNCONTROLLABLE_FRENZY,), stop - OUTCOME_SLACK_MS, stop + OUTCOME_SLACK_MS):
            outcome = "frenzy"
        elif start <= dead.get(biter, -1) <= stop + OUTCOME_SLACK_MS:
            outcome = "died"
        else:
            outcome = "open"
        picks = [value for value, _ in timed]
        rows.append({"biter": biter, "start": start, "stop": stop, "outcome": outcome, "picks": picks,
                     "ranks": ranks, "paused": paused_ms(waits, picks, start, stop)})
    return rows


def picked(trace: Trace, pick: str, rank: tuple[int, int] | None = None) -> str:
    """A handed player by name and roster role, with its damage rank when it has one."""
    guid = int(pick) if pick.isdigit() else None
    if guid is None or guid not in trace.names:
        return pick
    ranked = f", #{rank[0]} of {rank[1]}" if rank else ""
    return f"{trace.name(guid)} ({trace.role(guid)}{ranked})"


def show_bites(trace: Trace) -> None:
    if refuse(trace, "BITES"):
        return
    rows = bite_rows(trace)
    if not rows:
        print("  no Frenzied Bloodthirst landed")
        return
    print(f"  {len(rows)} frenzy window(s): the biter, each player it was handed (a damage dealer with its rank by"
          " damage done among those a bite could take), how long they paused a stand walk for it, how it ended\n")
    for row in rows:
        picks = " -> ".join(picked(trace, pick, rank) for pick, rank in zip(row["picks"], row["ranks"])) or "-"
        human = " human" if row["biter"] in trace.humans else ""
        paused = f"  paused {row['paused'] / 1000:.1f} s" if row["paused"] else ""
        print(f"    {clock(row['start']):>9}  {clock(row['stop'] - row['start']):>9}  "
              f"{trace.name(row['biter'])}{human}  {picks}{paused}  {row['outcome']}")


def vampire_marks(trace: Trace) -> list[tuple[int, int, float, float]]:
    end = icc.pull_end(trace)
    essence = aura_windows(trace, ESSENCE_OF_THE_BLOOD_QUEEN + QUEEN_ESSENCE)
    frenzy = aura_windows(trace, FRENZIED_BLOODTHIRST)
    either = aura_windows(trace, VAMPIRE_AURAS)

    def held(windows: list[tuple[int, int, int]], mark: int) -> float:
        return sum(max(0, min(stop, mark) - start) for _, start, stop in windows) / 1000

    return [(mark, len({player for player, start, stop in either if start <= mark < stop}),
             held(essence, mark), held(frenzy, mark)) for mark in PACE_MARKS if mark <= end]


def vampire_waves(trace: Trace) -> list[dict]:
    holds = holder_spans(trace, BITE_HOLD, icc.pull_end(trace))
    waves: list[dict] = []
    for row in bite_rows(trace):
        if not waves or row["start"] - waves[-1]["start"] > VAMPIRE_WAVE_MS:
            waves.append({"start": row["start"], "frenzied": 0, "bit": [], "not": 0, "held": collections.Counter()})
        wave = waves[-1]
        wave["frenzied"] += 1
        if row["outcome"] == "bit":
            wave["bit"].append(row["stop"] - row["start"])
        else:
            wave["not"] += 1
        for value, start, stop in holds.get(row["biter"], []):
            if value != "0":
                wave["held"][value] += max(0, min(stop, row["stop"]) - max(start, row["start"]))
    return waves


def show_vampires(trace: Trace) -> None:
    if refuse(trace, "VAMPIRES"):
        return
    marks = vampire_marks(trace)
    waves = vampire_waves(trace)
    if not waves and not any(vampires for _, vampires, _, _ in marks):
        print("  no vampire")
        return
    print("  vampires at each minute, the Essence (+100% damage) and Frenzy seconds summed over the roster so"
          " far; each Frenzy wave: the bite delays and bql.bitehold holds\n")
    for mark, vampires, essence, frenzy in marks:
        print(f"    {clock(mark)[:4]:>5}  {vampires:2} vampire(s)  essence {essence:6.1f} s  frenzy {frenzy:5.1f} s")
    for wave in waves:
        parts = []
        delays = sorted(wave["bit"])
        if delays:
            spread = f"-{delays[-1] / 1000:.1f}" if len(delays) > 1 else ""
            parts.append(f"bit after {delays[0] / 1000:.1f}{spread} s")
        if wave["not"]:
            parts.append(f"{wave['not']} did not bite")
        held = ", ".join(f"{VAMPIRE_HOLDS.get(value, value)} {ms / 1000:.1f} s"
                         for value, ms in sorted(wave["held"].items()) if ms)
        if held:
            parts.append(f"held {held}")
        print(f"    wave {clock(wave['start'])}  {wave['frenzied']} frenzied: {'; '.join(parts)}")


def role_at(spans: list[tuple[str, int, int]], when: int) -> str:
    for value, start, stop in spans:
        if start <= when < stop:
            return TANK_ROLES.get(value, value) if value != "0" else "-"
    return "-"


def mirror_rows(trace: Trace) -> list[dict]:
    end = icc.pull_end(trace)
    roles = holder_spans(trace, "bql.tank", end)
    deaths: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("death"):
        deaths[rec["g"]].append(rec["t"])
    taken = [(rec["d"], rec["t"], rec.get("a", 0)) for rec in trace.of("dmg") if rec.get("sp") == BLOOD_MIRROR_DAMAGE]
    rows = []
    for carrier, start, stop in aura_windows(trace, (BLOOD_MIRROR_LINK,)):
        rows.append({
            "carrier": carrier, "start": start, "stop": stop, "role": role_at(roles.get(carrier, []), start),
            "damage": sum(amount for guid, when, amount in taken if guid == carrier and start <= when <= stop),
            "died": any(start <= when <= stop + OUTCOME_SLACK_MS for when in deaths.get(carrier, [])),
        })
    return rows


def hold_release(trace: Trace) -> int | None:
    released = [start for spans in holder_spans(trace, "bql.hold", icc.pull_end(trace)).values()
                for (value, _, _), (after, start, _) in zip(spans, spans[1:]) if value == "1" and after == "0"]
    return min(released, default=None)


def show_mirror(trace: Trace) -> None:
    if refuse(trace, "MIRROR"):
        return
    rows = mirror_rows(trace)
    if not rows:
        print("  no Blood Mirror landed")
        return
    print(f"  {len(rows)} Blood Mirror link(s): the player carrying 70838, its bql.tank role, the mirrored damage"
          " it took\n")
    for row in rows:
        died = "  died" if row["died"] else ""
        print(f"    {clock(row['start']):>9}  {clock(row['stop'] - row['start']):>9}  {trace.name(row['carrier'])}"
              f" ({trace.role(row['carrier'])}, {row['role']})  {row['damage'] / 1000:.1f}k{died}")
    released = hold_release(trace)
    if released is not None:
        print(f"  opening hold released {clock(released)}")


def landing_rows(trace: Trace) -> list[dict]:
    """Each landing (`bql.phase` air to ground): her and the main tank's distance off the tank spot
    `LANDING_SETTLE_MS` after it, the main tank's `bql.tankstand` from `LEAP_LEAD_MS` before it until
    then, its leaps then, and each Blood Mirror carrier other than the mirror tank linked in
    `LANDING_LINK_MS`."""
    steps = icc.phase_steps(trace)
    landings = [start for (value, start, _), (before, _, _) in zip(steps[1:], steps)
                if value == "ground" and before == "air"]
    if not landings:
        return []
    end = icc.pull_end(trace)
    roles = holder_spans(trace, "bql.tank", end)
    queen = next((guid for guid, entry in trace.entries.items() if entry == NPC_BLOOD_QUEEN), None)
    links = aura_windows(trace, (BLOOD_MIRROR_LINK,))
    at = positions(trace)
    rows = []
    for land in landings:
        main = next((guid for guid, spans in roles.items() if role_at(spans, land) == "main"), None)
        settled = at(land + LANDING_SETTLE_MS)
        rows.append({
            "t": land, "main": main,
            "her": math.dist(settled[queen], TANK_SPOT) if queen in settled else None,
            "tank": math.dist(settled[main], TANK_SPOT) if main in settled else None,
            "stand": values_inside(trace, TANK_STAND, main, land - LEAP_LEAD_MS, land + LANDING_SETTLE_MS, ()),
            "leaps": [(rec["t"], trace.spells.get(rec["sp"], "?")) for rec in trace.of("cast")
                      if rec.get("s") == main and not rec.get("tr") and trace.spells.get(rec.get("sp")) in LEAPS
                      and land - LEAP_LEAD_MS <= rec["t"] <= land + LANDING_SETTLE_MS],
            "links": [(player, start) for player, start, _ in links if land <= start <= land + LANDING_LINK_MS
                      and role_at(roles.get(player, []), start) != "mirror"],
        })
    return rows


def show_landings(trace: Trace) -> None:
    if refuse(trace, "LANDINGS"):
        return
    rows = landing_rows(trace)
    if not rows:
        print("  she never landed")
        return
    print(f"  {len(rows)} landing(s): her and the main tank's distance off the tank spot"
          f" {LANDING_SETTLE_MS // 1000} s later, its bql.tankstand, its leaps, Blood Mirror carriers other than"
          f" the mirror tank in {LANDING_LINK_MS // 1000} s\n")

    def yards(value: float | None) -> str:
        return f"{value:.1f}" if value is not None else "-"

    for row in rows:
        stand = ", ".join(row["stand"]) or "-"
        leaps = ", ".join(f"{name} {clock(when)}" for when, name in row["leaps"]) or "none"
        links = ", ".join(f"{trace.name(player)} ({trace.role(player)}) {clock(when)}"
                          for player, when in row["links"]) or "none"
        print(f"    {clock(row['t']):>9}  her {yards(row['her'])} yd, {trace.name(row['main'])} {yards(row['tank'])}"
              f" yd, stand {stand}; leaps {leaps}; links {links}")


def mana_rows(trace: Trace) -> list[dict]:
    healers = [guid for guid in roster_guids(trace) if trace.role(guid) == "heal"]
    samples: dict[int, list[tuple[int, float]]] = collections.defaultdict(list)
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if row[0] in healers and len(row) > 6 and row[5] > 0:
                samples[row[0]].append((snap["t"], row[6]))
    rows = []
    for guid in sorted(healers, key=trace.name):
        track = samples.get(guid, [])
        marks = [next((pct for when, pct in track if mark <= when < mark + MANA_SAMPLE_MS), None) for mark in MANA_MARKS]
        dry = next((when for when, pct in track if when >= 0 and pct < OOM_PCT), None)
        rows.append({"healer": guid, "marks": marks, "dry": dry})
    return rows


def show_mana(trace: Trace) -> None:
    if refuse(trace, "MANA"):
        return
    rows = mana_rows(trace)
    if not rows:
        print("  no healer on the roster")
        return
    heads = "  ".join(f"{clock(mark)[:4]:>4}" for mark in MANA_MARKS)
    print(f"  per healer: mana % at each mark, when it first fell under {OOM_PCT:.0f}%; Innervates cast\n")
    print(f"    {'healer':<10}  {heads}  dry")
    for row in rows:
        marks = "  ".join(f"{pct:>4.0f}" if pct is not None else f"{'-':>4}" for pct in row["marks"])
        dry = clock(row["dry"]) if row["dry"] is not None else "-"
        print(f"    {trace.name(row['healer']):<10}  {marks}  {dry}")
    casts = [rec for rec in trace.of("cast") if rec.get("sp") == INNERVATE and rec.get("s") in trace.roles]
    print("  innervate  " + (", ".join(f"{clock(rec['t'])} {trace.name(rec['s'])} -> {trace.name(rec.get('tgt'))}"
                                       f" ({trace.role(rec.get('tgt'))})" for rec in casts) or "none"))


def heal_rows(trace: Trace) -> list[dict]:
    players = roster_guids(trace)
    healers = {guid for guid in players if trace.role(guid) == "heal"}
    end = icc.pull_end(trace)
    bins: dict[int, collections.Counter] = collections.defaultdict(collections.Counter)

    def inside(rec: dict) -> bool:
        return rec.get("d") in players and 0 <= rec["t"] <= end

    for rec in trace.of("dmg"):
        if inside(rec):
            bins[rec["t"] // HEAL_BIN_MS]["taken"] += rec.get("a", 0) + rec.get("ab", 0)
    for rec in trace.of("heal"):
        if inside(rec):
            row = bins[rec["t"] // HEAL_BIN_MS]
            row["healers" if rec.get("s") in healers else "others"] += rec.get("a", 0) - rec.get("oh", 0)
            row["over"] += rec.get("oh", 0)
    for rec in trace.of("abs"):
        if inside(rec):
            bins[rec["t"] // HEAL_BIN_MS]["absorbed"] += rec.get("a", 0)
    return [{"start": index * HEAL_BIN_MS, **{key: bins[index][key] for key in HEAL_COLUMNS}}
            for index in sorted(bins)]


def show_heal(trace: Trace) -> None:
    if refuse(trace, "HEAL"):
        return
    rows = heal_rows(trace)
    if not rows:
        print("  no damage or healing on the players")
        return
    print(f"  per {HEAL_BIN_MS // 1000} s, in k: damage the players took against effective healing from healers"
          " and from everyone else, absorbs, overhealing\n")
    print("    " + f"{'from':>6}" + "".join(f"{key:>10}" for key in HEAL_COLUMNS))
    for row in rows:
        print("    " + f"{clock(row['start']).split('.')[0]:>6}"
              + "".join(f"{row[key] / 1000:>10.0f}" for key in HEAL_COLUMNS))


def health_band(pct: float | None) -> str:
    if pct is None:
        return "unsampled"
    if pct < CRITICAL_PCT:
        return HEAL_BANDS[0]
    return HEAL_BANDS[1] if pct < MEDIUM_PCT else HEAL_BANDS[2]


def collision_rows(trace: Trace) -> dict:
    """The direct heals with a cast time roster healers started and landed: `casts`, `colliding` those
    started on a player another healer's was still being cast on, `amount` and `over` per kind
    (`colliding`, `rest`), `targets` the colliding by target (`tank`, else the health band at the cast),
    and `handoffs` the heals bql.healskip sent to someone else."""
    healers = {guid for guid in roster_guids(trace) if trace.role(guid) == "heal"}
    casts = sorted((rec["t"], rec["t"] + rec["ct"], rec["s"], rec["tgt"], trace.spells.get(rec.get("sp"), ""))
                   for rec in trace.of("cast")
                   if rec.get("s") in healers and rec.get("tgt") and rec.get("ct", 0) > 0
                   and trace.spells.get(rec.get("sp"), "") in DIRECT_HEALS)
    landed: dict[tuple, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("heal"):
        landed[(rec.get("s"), rec.get("d"), trace.spells.get(rec.get("sp"), ""))].append(rec)
    health = column_samples(trace, HP_COLUMN)
    out = {"casts": 0, "colliding": 0, "amount": collections.Counter(), "over": collections.Counter(),
           "targets": collections.Counter()}
    for start, stop, healer, target, name in casts:
        hit = next((rec for rec in landed.get((healer, target, name), [])
                    if stop - HEAL_LAND_EARLY_MS <= rec["t"] <= stop + HEAL_LAND_LATE_MS), None)
        if hit is None:
            continue
        colliding = any(other != healer and other_target == target and other_start <= start < other_stop
                        for other_start, other_stop, other, other_target, _ in casts)
        kind = "colliding" if colliding else "rest"
        out["casts"] += 1
        out["amount"][kind] += hit.get("a", 0)
        out["over"][kind] += hit.get("oh", 0)
        if colliding:
            out["colliding"] += 1
            tank = trace.role(target) == "tank"
            out["targets"]["tank" if tank else health_band(sampled_at(health, start).get(target))] += 1
    out["handoffs"] = sum(1 for rec in notes(trace, "bql.healskip") if str(rec.get("txt", "")) not in ("0", "none"))
    return out


def show_collisions(trace: Trace) -> None:
    if refuse(trace, "COLLISIONS"):
        return
    row = collision_rows(trace)
    if not row["casts"]:
        print("  no direct heal with a cast time landed")
        return

    def over(kind: str) -> str:
        return f"{row['over'][kind] / row['amount'][kind] * 100:.0f}%" if row["amount"][kind] else "-"

    print(f"  {row['casts']} direct heals with a cast time landed from the healers, {row['colliding']} started on a"
          " player another healer's was still being cast on")
    print(f"  overhealing: those {over('colliding')}, the rest {over('rest')}")
    targets = ", ".join(f"{label} {row['targets'][label]}" for label in ("tank",) + HEAL_BANDS
                        if row["targets"][label])
    print(f"  those by target: {targets or 'none'}")
    print(f"  bql.healskip: {row['handoffs']} heal(s) sent to another player")


def first_holder(spans: dict[int, list[tuple[str, int, int]]], value: str) -> tuple[int, int] | None:
    return min(((start, guid) for guid, held in spans.items() for got, start, _ in held if got == value),
               default=None)


def overlap(windows: list[tuple[int, int, int]], player: int, start: int, stop: int) -> int:
    return sum(max(0, min(stop, held_stop) - max(start, held_start))
               for guid, held_start, held_stop in windows if guid == player)


def opening_reach(trace: Trace, mirror: int, start: int, stop: int,
                  keepers: dict[int, list[tuple[str, int, int]]]) -> tuple[int, float]:
    until = min(stop, start + MIRROR_OPENING_MS)
    times = [snap["t"] for snap in trace.of("snap") if start <= snap["t"] < until]
    at = positions(trace)
    out, far = 0, 0.0
    for when, after in zip(times, times[1:] + [until]):
        frame = at(when)
        held = [guid for guid, spans in keepers.items() if guid in frame and held_at(spans, when) == "1"]
        if mirror not in frame or not held:
            continue
        gap = min(math.dist(frame[mirror], frame[guid]) for guid in held)
        far = max(far, gap)
        if gap > HEAL_REACH_YD:
            out += after - when
    return out, far


def mirror_heal_rows(trace: Trace) -> dict | None:
    """The roster's first mirror tank from when it took `bql.tank` 2 until it died or the pull ended:
    `mirror`, `start`, `stop`, `died`; `healers` per roster healer its effective healing on the mirror
    and its own in all (`on`, `all`), its casts on a player in the mirror's last 10 s and those on it
    (`last`, `last_on`, None unless it died), `assigned` while it held bql.mirrorhealer; `others` the
    effective healing on the mirror from everyone else; `beacon` and `beacon_main` the ms Beacon of
    Light sat on the mirror and on the first main tank; `opening_out` the ms of its first 20 s with no
    bql.mirrorhealer holder in heal reach of it and `opening_far` that holder's largest gap."""
    end = icc.pull_end(trace)
    roles = holder_spans(trace, "bql.tank", end)
    first = first_holder(roles, "2")
    if first is None:
        return None
    start, mirror = first
    main = first_holder(roles, "1")
    died = first_deaths(trace).get(mirror)
    stop = died if died is not None and died > start else end
    healers = {guid: {"on": 0, "all": 0, "last": None, "last_on": None, "assigned": False}
               for guid in roster_guids(trace) if trace.role(guid) == "heal"}
    others = 0
    for rec in trace.of("heal"):
        if not start <= rec["t"] <= stop:
            continue
        amount = rec.get("a", 0) - rec.get("oh", 0)
        row = healers.get(rec.get("s"))
        if row is not None:
            row["all"] += amount
        if rec.get("d") != mirror:
            continue
        if row is not None:
            row["on"] += amount
        else:
            others += amount
    if died is not None:
        roster = roster_guids(trace)
        for row in healers.values():
            row["last"], row["last_on"] = 0, 0
        for rec in trace.of("cast"):
            row = healers.get(rec.get("s"))
            if row is None or rec.get("tgt") not in roster or not died - MIRROR_LAST_MS <= rec["t"] <= died:
                continue
            row["last"] += 1
            row["last_on"] += rec.get("tgt") == mirror
    keepers = holder_spans(trace, MIRROR_HEALER, end)
    for guid, held in keepers.items():
        if guid in healers:
            healers[guid]["assigned"] = any(value == "1" and held_start < stop and held_stop > start
                                            for value, held_start, held_stop in held)
    beacons = aura_windows(trace, (BEACON_OF_LIGHT,))
    out, far = opening_reach(trace, mirror, start, stop, keepers)
    return {"mirror": mirror, "start": start, "stop": stop, "died": died is not None, "healers": healers,
            "others": others, "beacon": overlap(beacons, mirror, start, stop),
            "beacon_main": overlap(beacons, main[1], start, stop) if main else 0,
            "opening_out": out, "opening_far": far}


def show_mirror_heal(trace: Trace) -> None:
    if refuse(trace, "MIRRORHEAL"):
        return
    row = mirror_heal_rows(trace)
    if row is None:
        print("  no mirror tank on the roster")
        return
    span = max(row["stop"] - row["start"], 1)
    until = f"until it died at {clock(row['stop'])}" if row["died"] else "to the end"
    print(f"  the mirror tank {trace.name(row['mirror'])} ({trace.role(row['mirror'])}) from {clock(row['start'])}"
          f" {until}; Beacon of Light on it {row['beacon'] * 100 // span}%, on the main tank"
          f" {row['beacon_main'] * 100 // span}%")
    print(f"  its first {MIRROR_OPENING_MS // 1000} s: {row['opening_out'] / 1000:.1f} s with no {MIRROR_HEALER}"
          f" holder within {HEAL_REACH_YD} yd of it, the nearest at most {row['opening_far']:.1f} yd off")
    print("  per healer while it lived: effective healing on it in k and its share of the healer's, casts on a"
          f" player in its last {MIRROR_LAST_MS // 1000} s and those on it; * holds {MIRROR_HEALER}\n")
    print(f"    {'healer':<12}  {'on it':>6}  {'share':>5}  last")
    for guid in sorted(row["healers"], key=trace.name):
        healer = row["healers"][guid]
        name = trace.name(guid) + (" *" if healer["assigned"] else "")
        share = f"{healer['on'] * 100 // healer['all']}%" if healer["all"] > 0 else "-"
        last = f"{healer['last_on']} of {healer['last']}" if healer["last"] is not None else "-"
        print(f"    {name:<12}  {healer['on'] / 1000:>6.0f}  {share:>5}  {last}")
    print(f"    {'others':<12}  {row['others'] / 1000:>6.0f}")


def redirect_rows(trace: Trace) -> list[dict]:
    """Per roster player that cast Misdirection or Tricks of the Trade: `guid`, `spell`, `casts`, `cap` how
    many its cooldown allows over the pull, and its casts by target: `main` and `mirror` by bql.tank,
    `tank` another tank, `other` anyone else."""
    end = icc.pull_end(trace)
    roles = holder_spans(trace, "bql.tank", end)
    roster = roster_guids(trace)
    cap = end // REDIRECT_COOLDOWN_MS + 1
    rows: dict[int, dict] = {}
    for rec in sorted(trace.of("cast"), key=lambda rec: rec["t"]):
        spell, guid, target = rec.get("sp"), rec.get("s"), rec.get("tgt")
        if spell not in REDIRECTS or guid not in roster:
            continue
        row = rows.setdefault(guid, {"guid": guid, "spell": REDIRECTS[spell], "casts": 0, "cap": cap,
                                     "main": 0, "mirror": 0, "tank": 0, "other": 0})
        row["casts"] += 1
        role = role_at(roles.get(target, []), rec["t"])
        if role in ("main", "mirror"):
            row[role] += 1
        elif trace.role(target) == "tank":
            row["tank"] += 1
        else:
            row["other"] += 1
    return sorted(rows.values(), key=lambda row: (row["spell"], trace.name(row["guid"])))


def show_redirects(trace: Trace) -> None:
    if refuse(trace, "REDIRECTS"):
        return
    rows = redirect_rows(trace)
    if not rows:
        print("  no Misdirection or Tricks of the Trade cast")
        return
    print(f"  casts against the {REDIRECT_COOLDOWN_MS // 1000} s cooldown, by target: her bql.tank main tank, the"
          " mirror, another tank, anyone else\n")
    print(f"    {'bot':<14}  {'spell':<12}  {'casts':>5}  {'cap':>3}  {'main':>4}  {'mirror':>6}  {'tank':>4}  other")
    for row in rows:
        print(f"    {trace.name(row['guid']):<14}  {row['spell']:<12}  {row['casts']:>5}  {row['cap']:>3}  "
              f"{row['main']:>4}  {row['mirror']:>6}  {row['tank']:>4}  {row['other']:>5}")


def show_cc(trace: Trace) -> None:
    if refuse(trace, "CC"):
        return
    windows = aura_windows(trace, (UNCONTROLLABLE_FRENZY,))
    if not windows:
        print("  no Uncontrollable Frenzy landed")
        return
    end = icc.pull_end(trace)
    holders = holder_spans(trace, "bql.cc", end)
    kills = holder_spans(trace, "bql.kill", end)
    print(f"  {len(windows)} mind-controlled vampire(s): the bots bql.cc set on each, when bql.kill marked it\n")
    for victim, start, stop in windows:
        set_on = [guid for guid, spans in holders.items()
                  if any(value == str(victim) and held_from <= stop and start <= held_to
                         for value, held_from, held_to in spans)]
        bots = ", ".join(trace.name(guid) for guid in sorted(set_on, key=trace.name)) or "nobody"
        human = " human" if victim in trace.humans else ""
        marked = [held_from for value, held_from, _ in kills.get(victim, [])
                  if value == "1" and start <= held_from <= stop]
        killed = f"  kill {clock(marked[0])}" if marked else ""
        print(f"    {clock(start):>9}  {clock(stop - start):>9}  {trace.name(victim)}{human}  {bots}{killed}")


def fear_waves(trace: Trace) -> list[dict]:
    """Per Incite Terror: `start`, the `feared` players, how many lost the fear `early`, per priest the
    centres bql.massdispel handed it and the times it cast Mass Dispel, per Swarming Shadows carrier
    whose trail ran as it landed a `carriers` row: `held` ms feared (None unfeared), the `guard` it cast
    as `(t, spell)`, a Fear Ward another player put on it as `(t, caster)` and whether it `died` within
    FEAR_DEATH_MS, and per Tremor Totem dropped for it a `tremors` row: the `shaman`, its `drop`, the
    first `pulse` at or after the fear, the `party` bql.tremorparty gave it, those of them `feared` and
    those `freed` by that pulse."""
    windows = aura_windows(trace, (INCITE_TERROR,))
    waves: list[dict] = []
    for player, start, stop in sorted(windows, key=lambda window: window[1]):
        if not waves or start - waves[-1]["start"] > FEAR_WAVE_MS:
            waves.append({"start": start, "stop": stop, "feared": [], "early": 0, "held": {}, "ends": {}})
        wave = waves[-1]
        wave["feared"].append(player)
        wave["held"][player] = max(wave["held"].get(player, 0), stop - start)
        wave["ends"][player] = max(wave["ends"].get(player, 0), stop)
        wave["stop"] = max(wave["stop"], stop)
        wave["early"] += stop - start < FEAR_MS - FEAR_EARLY_MS

    dead = first_deaths(trace)
    guards = [(rec["t"], rec.get("s"), rec.get("sp")) for rec in trace.of("cast")
              if rec.get("sp") in CARRIER_FEAR_GUARDS]
    wards = [(rec["t"], rec.get("s"), rec["d"]) for rec in trace.of("aura")
             if rec.get("sp") == FEAR_WARD and not rec.get("r") and rec.get("s") != rec["d"]]
    for wave in waves:
        land = wave["start"]
        wave["carriers"] = [{
            "carrier": carrier, "held": wave["held"].get(carrier),
            "guard": next(((when, spell) for when, guid, spell in guards
                           if guid == carrier and land - GUARD_LEAD_MS <= when <= land), None),
            "ward": next(((when, caster) for when, caster, target in wards
                          if target == carrier and land - WARD_LEAD_MS <= when <= land), None),
            "died": land <= dead.get(carrier, -1) <= land + FEAR_DEATH_MS,
        } for carrier, start, stop in aura_windows(trace, SWARMING_SHADOWS) if start <= land <= stop]

    drops = [(rec["t"], rec.get("s")) for rec in trace.of("cast") if rec.get("sp") == TREMOR_TOTEM]
    parties = holder_spans(trace, "bql.tremorparty")
    for wave in waves:
        land = wave["start"]
        last: dict[int, int] = {}
        for when, shaman in drops:
            if land - TREMOR_LOOK_MS <= when <= land + FEAR_MS:
                last[shaman] = when
        wave["tremors"] = []
        for shaman, drop in sorted(last.items(), key=lambda item: item[1]):
            pulse = drop + TREMOR_PULSE_MS * max(1, -(-(land - drop) // TREMOR_PULSE_MS))
            party = sorted(member for member, spans in parties.items()
                           if any(value == str(shaman) and start <= land < stop for value, start, stop in spans))
            feared = [member for member in party if member in wave["held"]]
            freed = [member for member in feared if abs(wave["ends"][member] - pulse) <= PULSE_SLACK_MS]
            wave["tremors"].append({"shaman": shaman, "drop": drop, "pulse": pulse, "party": party,
                                    "feared": feared, "freed": freed})

    casts = [(rec["t"], rec.get("s")) for rec in trace.of("cast") if rec.get("sp") == MASS_DISPEL]
    for wave in waves:
        priests: dict[int, dict] = {}
        for rec in notes(trace, "bql.massdispel"):
            if wave["start"] <= rec["t"] <= wave["stop"] and str(rec.get("txt", "0")) != "0":
                priests.setdefault(rec["g"], {"centres": [], "casts": []})
        for guid, row in priests.items():
            row["centres"] = values_inside(trace, "bql.massdispel", guid, wave["start"], wave["stop"])
        for when, guid in casts:
            if wave["start"] <= when <= wave["stop"]:
                priests.setdefault(guid, {"centres": [], "casts": []})["casts"].append(when)
        wave["priests"] = priests
    return waves


def keeper_wards(trace: Trace) -> dict[int, list[tuple[int, int]]]:
    keepers = [guid for guid, spans in holder_spans(trace, "bql.wardkeeper").items()
               if any(value == "1" for value, _, _ in spans)]
    return {guid: [(rec["t"], rec["d"]) for rec in trace.of("aura")
                   if rec.get("sp") == FEAR_WARD and rec.get("s") == guid and not rec.get("r")]
            for guid in keepers}


def show_fear(trace: Trace) -> None:
    if refuse(trace, "FEAR"):
        return
    waves = fear_waves(trace)
    if not waves:
        print("  no Incite Terror landed")
        return
    wards = keeper_wards(trace)
    keepers = ", ".join(f"{trace.name(guid)} (warded "
                        + (", ".join(f"{trace.name(target)} {clock(when)}" for when, target in rows) or "none") + ")"
                        for guid, rows in sorted(wards.items(), key=lambda item: trace.name(item[0])))
    print(f"  {len(waves)} Incite Terror(s): players feared and freed early, each priest's Mass Dispel centres"
          " and casts, each Tremor Totem's pulse and party, a shadows carrier mid-trail;"
          f" ward keeper {keepers or 'none'}\n")
    for wave in waves:
        land = wave["start"]
        print(f"    {clock(land):>9}  feared {len(wave['feared'])}, freed early {wave['early']}")
        for guid in sorted(wave["priests"], key=trace.name):
            row = wave["priests"][guid]
            centres = " -> ".join(picked(trace, pick) for pick in row["centres"]) or "-"
            casts = ", ".join(f"{(when - land) / 1000:+.1f}s" for when in row["casts"]) or "none"
            print(f"      {trace.name(guid)}  on {centres}  cast {casts}")
        for row in wave["tremors"]:
            print(f"      tremor {trace.name(row['shaman'])}  drop {(row['drop'] - land) / 1000:+.1f}s,"
                  f" pulse {(row['pulse'] - land) / 1000:+.1f}s, party {len(row['party'])}:"
                  f" feared {len(row['feared'])}, freed by it {len(row['freed'])}")
        for row in wave["carriers"]:
            feared = f"feared {row['held'] / 1000:.1f}s" if row["held"] is not None else "not feared"
            guard = (f"{trace.spell(row['guard'][1])} {(row['guard'][0] - land) / 1000:+.1f}s"
                     if row["guard"] else "none")
            ward = (f", ward from {trace.name(row['ward'][1])} {(row['ward'][0] - land) / 1000:+.1f}s"
                    if row["ward"] else "")
            died = ", died" if row["died"] else ""
            print(f"      shadows {picked(trace, str(row['carrier']))}  {feared}, guard {guard}{ward}{died}")


def show_pact(trace: Trace) -> None:
    if refuse(trace, "PACT"):
        return
    windows = aura_windows(trace, (PACT_OF_THE_DARKFALLEN,))
    if not windows:
        print("  no Pact of the Darkfallen landed")
        return
    print(f"  {len(windows)} Pact member window(s): each member and the places bql.pact noted for it\n")
    for member, start, stop in windows:
        spots = " -> ".join(values_inside(trace, "bql.pact", member, start, stop))
        human = " human" if member in trace.humans else ""
        print(f"    {clock(start):>9}  {clock(stop - start):>9}  {trace.name(member)}{human}  {spots or '-'}")


def walked(frames: tuple[list[int], list[dict[int, tuple[float, float]]]], guid: int,
           start: int, stop: int) -> tuple[float, int]:
    """`(yards, ms)` the player moved inside the window, off the snapshots in it."""
    times, places = frames
    yards, moving = 0.0, 0
    for index in range(max(bisect.bisect_right(times, start) - 1, 0), len(times) - 1):
        if times[index + 1] > stop:
            break
        if guid not in places[index] or guid not in places[index + 1]:
            continue
        step = math.dist(places[index][guid], places[index + 1][guid])
        if step >= WALK_STEP_YD:
            yards += step
            moving += times[index + 1] - times[index]
    return yards, moving


def meet_bites(trace: Trace) -> list[dict]:
    """Per bot bite that landed: `biter`, `target`, `start`, `delay` ms from the Frenzy, `gap` yards apart then,
    `yards` the biter walked, `lead` ms the target was called before the Frenzy (None: never), `target_yards`
    and `target_ms` it walked from its call, or from the Frenzy."""
    frames = position_frames(trace)
    at = positions(trace)
    calls = holder_spans(trace, BITE_CALL, icc.pull_end(trace))
    rows = []
    for row in bot_bites(trace):
        target = next((int(pick) for pick in reversed(row["picks"]) if pick.isdigit()), None)
        if row["outcome"] != "bit" or target is None:
            continue
        frame = at(row["start"])
        called = next((low for value, low, high in calls.get(target, ())
                       if value == "1" and low <= row["stop"] <= high + MERGE_GAP_MS), None)
        target_yards, target_ms = walked(frames, target, row["start"] if called is None else called, row["stop"])
        rows.append({"biter": row["biter"], "target": target, "start": row["start"],
                     "delay": row["stop"] - row["start"],
                     "gap": math.dist(frame[row["biter"]], frame[target])
                     if row["biter"] in frame and target in frame else None,
                     "yards": walked(frames, row["biter"], row["start"], row["stop"])[0],
                     "lead": None if called is None else row["start"] - called,
                     "target_yards": target_yards, "target_ms": target_ms})
    return rows


def meet_pacts(trace: Trace) -> list[dict]:
    """Per Pact of two or more members, all alive at its end: `start`, `stop`, `members`, `hits` its splash
    landed on others, `yards` the longest walk of a member, `places` bql.pact noted."""
    dead = first_deaths(trace)
    roster = roster_guids(trace)
    frames = position_frames(trace)
    casts: list[dict] = []
    for member, start, stop in aura_windows(trace, (PACT_OF_THE_DARKFALLEN,)):
        if not casts or start - casts[-1]["start"] >= PACT_CAST_MS:
            casts.append({"start": start, "stop": stop, "members": []})
        casts[-1]["stop"] = max(casts[-1]["stop"], stop)
        casts[-1]["members"].append(member)
    rows = []
    for cast in casts:
        members, start, stop = cast["members"], cast["start"], cast["stop"]
        if len(members) < 2 or any(dead.get(member, stop + 1) <= stop for member in members):
            continue
        hits = sum(rec.get("sp") == PACT_SPLASH and rec["d"] in roster and rec["d"] not in members
                   and start <= rec["t"] <= stop + PACT_END_SLACK_MS for rec in trace.of("dmg"))
        places = dict.fromkeys(place for member in members
                               for place in values_inside(trace, "bql.pact", member, start, stop))
        rows.append({**cast, "hits": hits, "places": list(places),
                     "yards": max(walked(frames, member, start, stop)[0] for member in members)})
    return rows


def meet_figures(bites: list[dict], pacts: list[dict]) -> dict[str, float]:
    def share(values: list[float], part: float) -> float:
        return sorted(values)[min(len(values) - 1, int(len(values) * part))]

    def mean(values: list[float]) -> float:
        return sum(values) / len(values)

    figures = {}
    if bites:
        delays = [row["delay"] / 1000 for row in bites]
        figures |= {"bite_p50": share(delays, 0.5), "bite_p90": share(delays, 0.9),
                    "biter_yd": mean([row["yards"] for row in bites]),
                    "target_s": mean([row["target_ms"] / 1000 for row in bites]),
                    "target_yd": mean([row["target_yards"] for row in bites])}
    if pacts:
        lengths = [(row["stop"] - row["start"]) / 1000 for row in pacts]
        figures |= {"pact_s": mean(lengths), "pact_p90": share(lengths, 0.9),
                    "pact_hits": mean([row["hits"] for row in pacts])}
    return figures


MEET_LINES = (("Frenzy to bite", "p50 {bite_p50:.1f} s, p90 {bite_p90:.1f} s"),
              ("biter walked", "{biter_yd:.1f} yd a bite"),
              ("target walked", "{target_s:.1f} s, {target_yd:.1f} yd a bite"),
              ("Pact length", "mean {pact_s:.1f} s, p90 {pact_p90:.1f} s"),
              ("Pact hits on others", "{pact_hits:.1f} a Pact"))


def show_meets(trace: Trace) -> None:
    if refuse(trace, "MEETS"):
        return
    bites, pacts = meet_bites(trace), meet_pacts(trace)
    if not bites and not pacts:
        print("  no bot bite and no Pact")
        return
    figures = meet_figures(bites, pacts)
    before = MEETS_BEFORE.get(trace.header.get("diff"))
    called = sum(row["lead"] is not None for row in bites)
    print(f"  {len(bites)} bot bite(s), {called} with the target called before it; {len(pacts)} Pact(s); before: all"
          " of this mode's pulls when no target walked and every Pact met 6 yd south of the centre\n")
    for label, text in MEET_LINES:
        try:
            now = text.format(**figures)
        except KeyError:
            continue
        old = text.format(**before) if before else "no pull"
        print(f"    {label:<19}  {now:<26}  before: {old}")
    print()
    for row in bites:
        gap = "" if row["gap"] is None else f", {row['gap']:.1f} yd apart at the Frenzy"
        lead = ("target not called" if row["lead"] is None else
                f"target called {row['lead'] / 1000:.1f} s before it, walked {row['target_ms'] / 1000:.1f} s"
                f" and {row['target_yards']:.1f} yd")
        print(f"    {clock(row['start']):>9}  {trace.name(row['biter'])} bit {trace.name(row['target'])}"
              f" after {row['delay'] / 1000:.1f} s{gap}, walked {row['yards']:.1f} yd; {lead}")
    for row in pacts:
        print(f"    {clock(row['start']):>9}  Pact of {len(row['members'])} for"
              f" {(row['stop'] - row['start']) / 1000:.1f} s: {row['hits']} hit(s) on others, longest walk"
              f" {row['yards']:.1f} yd, met at {' -> '.join(row['places']) or '-'}")


def passing(point: tuple[float, float], start: tuple[float, float], goal: tuple[float, float]) -> float:
    dx, dy = goal[0] - start[0], goal[1] - start[1]
    length = dx * dx + dy * dy
    along = ((point[0] - start[0]) * dx + (point[1] - start[1]) * dy) / length if length else 0.0
    along = max(0.0, min(1.0, along))
    return math.dist(point, (start[0] + along * dx, start[1] + along * dy))


def lane_legs(trace: Trace) -> list[dict]:
    queen = next((guid for guid, entry in trace.entries.items() if entry == NPC_BLOOD_QUEEN), None)
    trails = aura_windows(trace, (SHADOW_TRAIL,))
    at = positions(trace)
    rows = []
    for rec in trace.of("move"):
        if rec.get("by") != SHADOWS_WALK or not rec.get("ok"):
            continue
        frame = at(rec["t"])
        carrier = rec.get("g")
        if carrier not in frame or queen not in frame:
            continue
        start, goal = frame[carrier], (rec["x"], rec["y"])
        length = math.dist(start, goal)
        laid = next((low for player, low, high in trails
                     if player == carrier and low - WARNING_MS <= rec["t"] <= high), None)
        dry = max(0.0, (laid - rec["t"]) * RUN_YD_PER_MS) if laid is not None else length
        passed = None
        if dry < length:
            share = dry / length
            wet = (start[0] + share * (goal[0] - start[0]), start[1] + share * (goal[1] - start[1]))
            passed = passing(frame[queen], wet, goal)
        rows.append({"carrier": carrier, "t": rec["t"], "length": length, "passed": passed})
    return rows


def past_her(leg: dict) -> bool:
    return leg["passed"] is not None and leg["length"] >= PAST_HER_LEG_YD and leg["passed"] <= PAST_HER_YD


def walk_delays(trace: Trace) -> list[tuple[int, int, int | None]]:
    walks = sorted((rec["t"], rec.get("g")) for rec in trace.of("move")
                   if rec.get("by") == SHADOWS_WALK and rec.get("ok"))
    return [(carrier, start, next((when - start for when, guid in walks if guid == carrier and start <= when <= stop),
                                  None))
            for carrier, start, stop in aura_windows(trace, SWARMING_SHADOWS)]


def show_shadows(trace: Trace) -> None:
    if refuse(trace, "SHADOWS"):
        return
    windows = aura_windows(trace, SWARMING_SHADOWS)
    if not windows:
        print("  no Swarming Shadows landed")
        return
    dead = first_deaths(trace)
    crossings = [leg for leg in lane_legs(trace) if past_her(leg)]
    delays = {(carrier, start): delay for carrier, start, delay in walk_delays(trace)}
    print(f"  {len(windows)} Swarming Shadows: the carrier, the lanes bql.curve noted inside, how long after the"
          f" warning its first lane walk came, lane walks of {PAST_HER_LEG_YD:.0f} yd or more laying trail within"
          f" {PAST_HER_YD:.0f} yd of her\n")
    for carrier, start, stop in windows:
        lanes = " -> ".join(LANES.get(code, code) for code in values_inside(trace, "bql.curve", carrier, start, stop))
        died = "  died" if start <= dead.get(carrier, -1) <= stop else ""
        human = " human" if carrier in trace.humans else ""
        delay = delays.get((carrier, start))
        walk = f"walk +{delay / 1000:.1f}s" if delay is not None else "walk -"
        past = "".join(f"  past her {clock(leg['t'])} {leg['length']:.0f} yd at {leg['passed']:.1f}"
                       for leg in crossings if leg["carrier"] == carrier and start <= leg["t"] <= stop)
        print(f"    {clock(start):>9}  {clock(stop - start):>9}  {trace.name(carrier)}{human}  {lanes or '-'}"
              f"  {walk}{past}{died}")
    walked = [delay for delay in delays.values() if delay is not None]
    late = sum(delay >= WALK_LATE_MS for delay in walked)
    print(f"\n  {len(crossings)} lane walk(s) past her; {late} of {len(walked)} carrier(s) walked"
          f" {WALK_LATE_MS / 1000:.1f} s or more after the warning")


def held_values(spans: list[tuple[str, int, int]]) -> tuple[list[str], int]:
    """The distinct values held in order, `0` left out, and how often one went straight to another."""
    held: list[str] = []
    moves = 0
    last = None
    for value, _, _ in spans:
        if value == "0":
            last = None
            continue
        if value not in held:
            held.append(value)
        moves += last is not None and last != value
        last = value
    return held, moves


def spread_rows(trace: Trace) -> list[dict]:
    """Per bot: ground nodes held and node-to-node moves, air nodes held, groups held, shadow dodges by
    value, and bite or Pact walks round shadows by value."""
    end = icc.pull_end(trace)
    rows: dict[int, dict] = {}
    for key, label in (("bql.slot", "ground"), ("bql.airslot", "air"), ("bql.group", "group")):
        for guid, spans in holder_spans(trace, key, end).items():
            rows.setdefault(guid, {"guid": guid})[label] = held_values(spans)
    for key, label in (("bql.dodge", "dodges"), ("bql.detour", "detours")):
        for guid, counts in value_counts(trace, key).items():
            moves = collections.Counter({value: n for value, n in counts.items() if value != "none"})
            rows.setdefault(guid, {"guid": guid})[label] = moves
    return sorted(rows.values(), key=lambda row: trace.name(row["guid"]))


def show_spread(trace: Trace) -> None:
    if refuse(trace, "SPREAD"):
        return
    rows = spread_rows(trace)
    if not rows:
        print("  bql.slot, bql.airslot, bql.group, bql.dodge and bql.detour never written")
        return
    print("  per bot: ground nodes (moves), air nodes, melee group, shadow dodges, walks round shadows\n")
    for row in rows:
        parts = []
        if "ground" in row:
            nodes, moves = row["ground"]
            parts.append(f"ground {'/'.join(nodes) or '-'} (moved {moves})")
        if "air" in row:
            parts.append(f"air {'/'.join(row['air'][0]) or '-'}")
        if "group" in row:
            parts.append(f"group {'/'.join(row['group'][0]) or '-'}")
        parts.append(f"dodges {counted(row.get('dodges', collections.Counter()))}")
        if "detours" in row:
            parts.append(f"detours {counted(row['detours'])}")
        print(f"    {trace.name(row['guid'])}  {'  '.join(parts)}")


def loop_rows(trace: Trace) -> list[dict]:
    detours = holder_spans(trace, "bql.detour", icc.pull_end(trace))
    walks: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("by") in (STAND_WALK, DODGE_WALK) and rec.get("ok"):
            walks[rec.get("g")].append((rec["t"], rec["by"]))
    rows = []
    for guid, seq in walks.items():
        seq.sort()
        first = 0
        while first < len(seq):
            last = first
            while (last + 1 < len(seq) and seq[last + 1][0] - seq[last][0] < LOOP_GAP_MS
                   and seq[last + 1][1] != seq[last][1]):
                last += 1
            if last - first >= LOOP_TURNS:
                start = seq[first][0]
                detour = held_at(detours.get(guid, []), start)
                rows.append({"guid": guid, "start": start, "stop": seq[last][0], "turns": last - first,
                             "detour": detour if detour != "0" else "-"})
            first = last + 1
    return sorted(rows, key=lambda row: (row["start"], trace.name(row["guid"])))


def show_loops(trace: Trace) -> None:
    if refuse(trace, "LOOPS"):
        return
    rows = loop_rows(trace)
    print(f"  stand and dodge walks taking turns, {LOOP_TURNS} turns or more each within {LOOP_GAP_MS} ms of the"
          " last: the bot, the turns, bql.detour at the first\n")
    if not rows:
        print("    none")
        return
    for row in rows:
        print(f"    {clock(row['start']):>9}  {(row['stop'] - row['start']) / 1000:5.1f}s  {trace.name(row['guid'])}"
              f"  {row['turns']} turns  detour {row['detour']}")
    seconds = collections.Counter()
    for row in rows:
        seconds[row["detour"]] += row["stop"] - row["start"]
    print(f"\n  {len(rows)} loop(s), {sum(seconds.values()) / 1000:.1f} bot-seconds: "
          + ", ".join(f"{value} {ms / 1000:.1f}s" for value, ms in sorted(seconds.items())))


def killing_spell(death: dict) -> int:
    rewind = sorted((row for row in death.get("rewind") or [] if len(row) >= 3), key=lambda row: row[0])
    return rewind[-1][2] if rewind else 0


def whirl_rows(trace: Trace) -> list[dict]:
    airslots = holder_spans(trace, "bql.airslot", icc.pull_end(trace))
    hits = [rec for rec in trace.of("dmg") if rec.get("sp") in WHIRL_BOLTS + WHIRL_SPLASHES]
    deaths = death_records(trace)
    rows = []
    for start in sorted(rec["t"] for rec in trace.of("cast") if rec.get("sp") == BLOODBOLT_WHIRL):
        stop = start + WHIRL_SPAN_MS
        inside = [rec for rec in hits if start <= rec["t"] <= stop]
        releases = [held_stop for spans in airslots.values() for value, _, held_stop in spans
                    if value != "0" and start < held_stop <= stop]
        release = max(releases, default=None)
        splashes = [rec for rec in inside if rec.get("sp") in WHIRL_SPLASHES]
        after = [rec for rec in splashes if release is not None and rec["t"] > release]
        rows.append({
            "start": start,
            "release": release,
            "last": max((rec["t"] for rec in inside), default=None),
            "before": len(splashes) - len(after),
            "after": len(after),
            "twice": sum(n >= 2 for n in collections.Counter(rec["d"] for rec in splashes).values()),
            "deaths": [(death["t"], death["g"], killing_spell(death)) for death in deaths
                       if start <= death["t"] <= stop and killing_spell(death) in WHIRL_BOLTS + WHIRL_SPLASHES],
        })
    return rows


def show_whirl(trace: Trace) -> None:
    if refuse(trace, "WHIRL"):
        return
    rows = whirl_rows(trace)
    if not rows:
        print("  no Bloodbolt Whirl cast")
        return
    print(f"  {len(rows)} Bloodbolt Whirl(s): when the air nodes let go and the last bolt landed, Bloodbolt Splash"
          " hits before and after that, deaths to a bolt or splash\n")
    for row in rows:
        release = f"+{(row['release'] - row['start']) / 1000:.1f}s" if row["release"] is not None else "never"
        last = f"+{(row['last'] - row['start']) / 1000:.1f}s" if row["last"] is not None else "-"
        print(f"    {clock(row['start']):>9}  air nodes let go {release}, last bolt {last}")
        print(f"      splashes {row['before']} before, {row['after']} after; {row['twice']} player(s) hit twice")
        for label, early in (("before", True), ("after", False)):
            died = collections.Counter(
                trace.spells.get(spell, f"spell {spell}") for when, _, spell in row["deaths"]
                if (row["release"] is None or when <= row["release"]) == early)
            if died:
                print(f"      died {label}: {counted(died)}")


def position_frames(trace: Trace) -> tuple[list[int], list[dict[int, tuple[float, float]]]]:
    times: list[int] = []
    frames: list[dict[int, tuple[float, float]]] = []
    last: dict[int, tuple[float, float]] = {}
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if len(row) > 2:
                last[row[0]] = (row[1], row[2])
        times.append(snap["t"])
        frames.append(dict(last))
    return times, frames


def positions(trace: Trace):
    times, frames = position_frames(trace)

    def at(when: int) -> dict[int, tuple[float, float]]:
        index = bisect.bisect_right(times, when) - 1
        return frames[index] if index >= 0 else {}

    return at


def held_at(spans: list[tuple[str, int, int]], when: int) -> str:
    return next((value for value, start, stop in spans if start <= when < stop), "0")


def splash_rows(trace: Trace) -> list[dict]:
    volleys: list[dict] = []
    end = icc.pull_end(trace)
    groups = holder_spans(trace, "bql.group", end)
    spots = holder_spans(trace, GROUP_SPOT, end)
    for rec in trace.of("dmg"):
        if rec.get("sp") not in REGULAR_BOLTS or rec.get("d") not in trace.roles:
            continue
        if not volleys or rec["t"] - volleys[-1]["start"] > VOLLEY_MS:
            volleys.append({"start": rec["t"], "bolts": []})
        volleys[-1]["bolts"].append({"t": rec["t"], "target": rec["d"],
                                     "group": held_at(groups.get(rec["d"], []), rec["t"]),
                                     "spot": held_at(spots.get(rec["d"], []), rec["t"]), "hits": 0, "tanks": 0})
    if not volleys:
        return []

    tanks = holder_spans(trace, "bql.tank", end)

    at = positions(trace)
    bolts = [bolt for volley in volleys for bolt in volley["bolts"]]
    for rec in trace.of("dmg"):
        if rec.get("sp") not in WHIRL_SPLASHES:
            continue
        near = [bolt for bolt in bolts if abs(bolt["t"] - rec["t"]) <= SPLASH_MATCH_MS and bolt["target"] != rec["d"]]
        spot = at(rec["t"])
        hit = spot.get(rec["d"])

        def gap(bolt: dict) -> float:
            target = spot.get(bolt["target"])
            return math.dist(target, hit) if target and hit else math.inf

        if near:
            bolt = min(near, key=gap)
            bolt["hits"] += 1
            if role_at(tanks.get(rec["d"], []), rec["t"]) in ("main", "mirror"):
                bolt["tanks"] += 1

    queen = next((guid for guid, entry in trace.entries.items() if entry == NPC_BLOOD_QUEEN), None)
    for volley in volleys:
        now, before = at(volley["start"]).get(queen), at(volley["start"] - HER_MOVED_MS).get(queen)
        volley["moved"] = bool(now and before and math.dist(now, before) > HER_MOVED_YD)
    return volleys


def stopped_at(at, guid: int, start: int) -> tuple[float, float] | None:
    """Where `guid` first stood still for `LATCH_STILL_MS` from `start`, else where it stood
    `LATCH_WITHIN_MS` after it."""
    for when in range(start, start + LATCH_WITHIN_MS, LATCH_STEP_MS):
        here, later = at(when).get(guid), at(when + LATCH_STILL_MS).get(guid)
        if here and later and math.dist(here, later) <= LATCH_STILL_YD:
            return here
    return at(start + LATCH_WITHIN_MS).get(guid)


def first_latch(trace: Trace) -> dict | None:
    """Her first bite: the bitten player's distance from her and its angle off her line to the room centre
    just before it, and her distance from the ramp spot where she stopped after it (her charge to that
    player and any walk back to her victim)."""
    bitten = min(((start, player) for player, start, _ in aura_windows(trace, QUEEN_ESSENCE)), default=None)
    queen = next((guid for guid, entry in trace.entries.items() if entry == NPC_BLOOD_QUEEN), None)
    if bitten is None or queen is None:
        return None
    when, vampire = bitten
    at = positions(trace)
    before, stop = at(when - SPLASH_MATCH_MS), stopped_at(at, queen, when)
    if queen not in before or vampire not in before or stop is None:
        return None
    her, them = before[queen], before[vampire]
    off = math.atan2(them[1] - her[1], them[0] - her[0]) - math.atan2(ROOM_CENTER[1] - her[1], ROOM_CENTER[0] - her[0])
    return {"t": when, "vampire": vampire, "apart": math.dist(her, them),
            "angle": abs(math.degrees(math.atan2(math.sin(off), math.cos(off)))),
            "ramp": math.dist(stop, RAMP_SPOT)}


def splash_deaths(trace: Trace) -> collections.Counter:
    whirls = [rec["t"] for rec in trace.of("cast") if rec.get("sp") == BLOODBOLT_WHIRL]
    died: collections.Counter = collections.Counter()
    for death in death_records(trace):
        spell = killing_spell(death)
        whirl = any(start <= death["t"] <= start + WHIRL_SPAN_MS for start in whirls)
        if spell in REGULAR_BOLTS or (spell in WHIRL_SPLASHES and not whirl):
            died[(trace.spells.get(spell, f"spell {spell}"), trace.role(death["g"]))] += 1
    return died


def show_splash(trace: Trace) -> None:
    if refuse(trace, "SPLASH"):
        return
    volleys = splash_rows(trace)
    if not volleys:
        print("  no regular Twilight Bloodbolt landed")
        return
    print(f"  {len(volleys)} regular Twilight Bloodbolt volley(s): each bolt's target, melee with its bql.group,"
          " and how many players its Bloodbolt Splash hit; moving when she moved over the second before\n")
    for volley in volleys:
        bolts = ", ".join(f"{trace.name(bolt['target'])} ({trace.role(bolt['target'])}"
                          + (f" {bolt['group']}" if bolt["group"] != "0" else "") + f") {bolt['hits']}"
                          for bolt in volley["bolts"])
        print(f"    {clock(volley['start']):>9}  {'moving' if volley['moved'] else 'still':<6}  {bolts}")

    def mean(rows: list[tuple[dict, bool]]) -> str:
        return f"{sum(bolt['hits'] for bolt, _ in rows) / len(rows):.1f}" if rows else "-"

    rows = [(bolt, volley["moved"]) for volley in volleys for bolt in volley["bolts"]]
    melee = [row for row in rows if trace.role(row[0]["target"]) == "melee"]
    rest = [row for row in rows if trace.role(row[0]["target"]) != "melee"]
    print(f"  players hit per splash: on melee {mean(melee)} over {len(melee)} bolt(s) (her still"
          f" {mean([row for row in melee if not row[1]])}, moving {mean([row for row in melee if row[1]])});"
          f" on the rest {mean(rest)} over {len(rest)}")
    if any(bolt["spot"] in ("own", "shared") for bolt, _ in melee):
        print("  on melee by bql.groupspot: " + ", ".join(
            f"{spot} {mean([row for row in melee if row[0]['spot'] == spot])}"
            f" over {sum(row[0]['spot'] == spot for row in melee)}" for spot in ("own", "shared")))
    walk = min((start for value, start, _ in icc.phase_steps(trace) if value != "ground"), default=None)
    early = [row for row in melee if walk is None or row[0]["t"] < walk]
    latch = first_latch(trace)
    if latch:
        print(f"  her first bite {clock(latch['t'])}: {trace.name(latch['vampire'])} stood {latch['apart']:.1f} yd"
              f" off her, {latch['angle']:.0f} degrees off her line to the room centre; she stopped"
              f" {latch['ramp']:.1f} yd off the ramp spot, melee splash {mean(early)} over"
              f" {len(early)} bolt(s) before her first walk")
    print(f"  the main tank or mirror took {sum(bolt['tanks'] for bolt, _ in rows)} of"
          f" {sum(bolt['hits'] for bolt, _ in rows)} splash hit(s)")
    died = splash_deaths(trace)
    if died:
        by_spell: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
        for (spell, role), n in died.items():
            by_spell[spell][role] += n
        print("  died: " + "; ".join(f"{spell} {counted(roles)}" for spell, roles in sorted(by_spell.items())))


def casts_named(trace: Trace, names: frozenset) -> list[tuple[int, int, str]]:
    """`(t, guid, spell name)` for every roster cast of one of `names`, once per ms."""
    roster = roster_guids(trace)
    named = ((rec["t"], rec.get("s"), trace.spells.get(rec.get("sp"), "")) for rec in trace.of("cast")
             if rec.get("s") in roster)
    return sorted({cast for cast in named if cast[2] in names})


def tank_windows(trace: Trace) -> list[tuple[int, int, int, list[str]]]:
    """`(start, stop, tank, values)` per run of non-idle `bql.defensive` values of one tank."""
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
        print("  calls to a human tank  " + ", ".join(f"{resolve_guids(trace, str(rec['txt']))} {clock(rec['t'])}"
                                                    for rec in calls))


def loose_rows(trace: Trace) -> list[dict]:
    end = icc.pull_end(trace)
    queens = {guid for guid, entry in trace.entries.items() if entry == NPC_BLOOD_QUEEN}
    roster = roster_guids(trace)
    roles = holder_spans(trace, "bql.tank", end)
    dead = first_deaths(trace)
    shields = [(IMMUNITIES[spell], player, start, stop) for spell in IMMUNITIES
               for player, start, stop in aura_windows(trace, (spell,))]
    frames = geometry.frames(trace)
    runs: list[dict] = []
    open_run = None
    for index, snap in enumerate(frames):
        row = next((row for row in snap.get("u", []) if row[0] in queens and len(row) >= 8 and row[5] > 0), None)
        victim = row[7] if row else 0
        if not victim or victim not in roster or trace.role(victim) == "tank":
            open_run = None
            continue
        stop = frames[index + 1]["t"] if index + 1 < len(frames) else end
        if open_run is None:
            open_run = {"start": snap["t"], "held": []}
            runs.append(open_run)
        open_run["stop"] = stop
        if not open_run["held"] or open_run["held"][-1] != victim:
            open_run["held"].append(victim)

    deaths = []
    for death in death_records(trace):
        spell = killing_spell(death)
        if spell == BLOOD_MIRROR_DAMAGE:
            deaths.append((death["t"], "Blood Mirror"))
        elif spell == 0 and death.get("killer") in queens:
            deaths.append((death["t"], "melee"))
    for run in runs:
        start = run["start"]
        holders = [guid for guid, spans in roles.items() if held_at(spans, start) == "1"]
        main = next((guid for guid in holders if dead.get(guid, end + 1) > start), holders[0] if holders else None)
        run["main"] = main
        run["alive"] = main is not None and dead.get(main, end + 1) > start
        run["immune"] = next((name for name, player, held_start, held_stop in shields
                              if player == main and held_start - WINDOW_LEAD_MS <= start <= held_stop), None)
        run["deaths"] = collections.Counter(label for when, label in deaths
                                            if start <= when <= run["stop"] + OUTCOME_SLACK_MS)
    return runs


def show_loose(trace: Trace) -> None:
    if refuse(trace, "LOOSE"):
        return
    rows = loose_rows(trace)
    if not rows:
        print("  she never struck a player who is no tank")
        return
    print(f"  {len(rows)} stretch(es) she struck a player who is no tank: whom, her bql.tank main tank then and its"
          " immunity, deaths to her melee or Blood Mirror\n")
    for row in rows:
        held = [f"{trace.name(guid)} ({trace.role(guid)})" for guid in row["held"]]
        if len(held) > LOOSE_NAMES:
            held = held[:LOOSE_NAMES] + [f"+{len(held) - LOOSE_NAMES}"]
        if row["main"] is None:
            main = "no main tank"
        else:
            state = row["immune"] or ("alive" if row["alive"] else "dead")
            main = f"main {trace.name(row['main'])} {state}"
        died = f"  died {counted(row['deaths'])}" if row["deaths"] else ""
        print(f"    {clock(row['start']):>9}  {clock(row['stop'] - row['start']):>9}  {' -> '.join(held)}  {main}"
              f"{died}")


def cover_rows(trace: Trace) -> tuple[list[dict], list[tuple[int, int, str]]]:
    end = icc.pull_end(trace)
    roster = roster_guids(trace)
    casts = sorted({(rec["t"], rec["s"], COVER_SPELLS[rec["sp"]]) for rec in trace.of("cast")
                    if rec.get("sp") in COVER_SPELLS and rec.get("s") in roster})
    dealt = holder_spans(trace, COVER_DEALT, end)
    saves = holder_spans(trace, COVER_SAVE, end)
    rows = []
    inside: set[tuple[int, int, str]] = set()
    for start in sorted(rec["t"] for rec in trace.of("cast") if rec.get("sp") == BLOODBOLT_WHIRL):
        low, high = start - WINDOW_LEAD_MS, start + WHIRL_SPAN_MS
        cast = [entry for entry in casts if low <= entry[0] <= high]
        inside.update(cast)
        held = []
        for guid, spans in saves.items():
            when = next((held_start for value, held_start, _ in spans if value == "1" and low <= held_start <= high),
                        None)
            if when is not None:
                held.append((guid, RAID_COVERS.get(held_at(dealt.get(guid, []), when), "?")))
        rows.append({"start": start, "cast": [(guid, name) for _, guid, name in cast], "held": sorted(held)})
    return rows, [entry for entry in casts if entry not in inside]


def show_covers(trace: Trace) -> None:
    if refuse(trace, "COVERS"):
        return
    rows, outside = cover_rows(trace)
    print(f"  raid cooldowns cast at each Bloodbolt Whirl ({WINDOW_LEAD_MS / 1000:.1f} s before its cast to"
          f" {WHIRL_SPAN_MS // 1000} s after), held there for a later one ({COVER_SAVE}), cast outside a Whirl\n")

    def listed(entries: list[tuple[int, str]]) -> str:
        return ", ".join(f"{name} ({trace.name(guid)})" for guid, name in entries) or "none"

    for row in rows:
        print(f"    {clock(row['start']):>9}  cast {listed(row['cast'])}; held {listed(row['held'])}")
    print("  outside a Whirl: " + (", ".join(f"{name} ({trace.name(guid)}) {clock(when)}"
                                            for when, guid, name in outside) or "none"))


def dispel_rows(trace: Trace) -> tuple[int, list[dict]]:
    roster = roster_guids(trace)
    frenzies = aura_windows(trace, FRENZIED_BLOODTHIRST)
    lifted = [(rec["t"], rec["d"]) for rec in trace.of("aura") if rec.get("sp") in FRENZY_PACIFY and rec.get("r")]
    casts = [rec for rec in trace.of("cast") if rec.get("sp") in FRIENDLY_DISPELS and rec.get("s") in roster]
    rows = []
    for rec in casts:
        when, target = rec["t"], rec.get("tgt")
        if not any(player == target and start <= when <= stop for player, start, stop in frenzies):
            continue
        rows.append({"t": when, "caster": rec["s"], "spell": FRIENDLY_DISPELS[rec["sp"]], "target": target,
                     "lifted": any(player == target and when <= off <= when + PACIFY_LIFT_MS
                                   for off, player in lifted)})
    return len(casts), rows


def show_dispels(trace: Trace) -> None:
    if refuse(trace, "DISPELS"):
        return
    total, rows = dispel_rows(trace)
    print(f"  the roster's dispels on a player in Frenzied Bloodthirst, and whether its pacify (72649, 72650)"
          f" came off within {PACIFY_LIFT_MS / 1000:.1f} s\n")
    healers = sum(trace.role(row["caster"]) == "heal" for row in rows)
    print(f"    {len(rows)} of {total} dispel(s) on a frenzied player, {sum(row['lifted'] for row in rows)}"
          f" lifted its pacify; {healers} by healers")
    for row in rows:
        print(f"    {clock(row['t']):>9}  {trace.name(row['caster'])} {row['spell']} on {trace.name(row['target'])}"
              + (", lifted" if row["lifted"] else ""))


def treant_rows(trace: Trace) -> tuple[list[dict], int]:
    queen = next((guid for guid, entry in trace.entries.items() if entry == NPC_BLOOD_QUEEN), None)
    at = positions(trace)
    treants: dict[int, list[int]] = collections.defaultdict(list)
    for guid, owner in trace.owners.items():
        if trace.entries.get(guid) == TREANT:
            treants[owner].append(guid)
    first: dict[int, tuple[int, float, float, float]] = {}
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if len(row) > 3 and row[0] not in first:
                first[row[0]] = (snap["t"], row[1], row[2], row[3])
    held = sum(rec.get("m") == TREANT_HOLD and rec.get("a") == "force of nature" for rec in trace.of("veto"))
    rows = []
    for rec in trace.of("cast"):
        if rec.get("sp") != FORCE_OF_NATURE:
            continue
        where = at(rec["t"]).get(queen) if queen else None
        spawned = [first[guid] for guid in treants.get(rec["s"], [])
                   if guid in first and rec["t"] <= first[guid][0] <= rec["t"] + TREANT_SEEN_MS]
        rows.append({"t": rec["t"], "druid": rec["s"],
                     "her": geometry.dist2(where, ROOM_CENTER) if where else None,
                     "treants": [(geometry.dist2((x, y), ROOM_CENTER), z) for _, x, y, z in spawned]})
    return rows, held


def show_treants(trace: Trace) -> None:
    if refuse(trace, "TREANTS"):
        return
    rows, held = treant_rows(trace)
    print(f"  each Force of Nature: her distance from the room centre, each treant's at first sight and its"
          f" height, under {UPPER_FLOOR_Z:.0f} below the dais; reads the {TREANT_HOLD} vetoed\n")
    for row in rows:
        her = f"{row['her']:.1f} yd" if row["her"] is not None else "-"
        spawned = ", ".join(f"{dist:.1f} yd z {z:.1f}" + (" FELL" if z < UPPER_FLOOR_Z else "")
                            for dist, z in row["treants"]) or "none seen"
        print(f"    {clock(row['t']):>9}  {trace.name(row['druid'])}: her {her}; treants {spawned}")
    if not rows:
        print("    no Force of Nature cast")
    print(f"  {held} read(s) vetoed by {TREANT_HOLD}")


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


def air_spreads(trace: Trace) -> list[tuple[int, int]]:
    spreads: list[list[int]] = []
    for value, start, stop in icc.phase_steps(trace):
        if value == "ground":
            continue
        if spreads and spreads[-1][1] >= start:
            spreads[-1][1] = stop
        else:
            spreads.append([start, stop])
    for row in whirl_rows(trace):
        for spread in spreads:
            if spread[0] <= row["start"] <= spread[1] and row["release"] is not None:
                spread[1] = row["release"]
    return [(start, stop) for start, stop in spreads]


def bot_bites(trace: Trace) -> list[dict]:
    return [row for row in bite_rows(trace) if row["biter"] not in trace.humans]


def guide_bite_timing(trace: Trace) -> tuple[int, int, int]:
    """`(early, forced, landed)` over bot bites: `early` landed in an air spread before Berserk with Frenzy
    left to wait it out (its end past the spread's by the run to its first pick and 2.5 s, as bql.bitehold
    holds), `forced` landed there as the Frenzy would run out first, `landed` every bot bite."""
    berserk = berserk_at(trace)
    spreads = [(start, stop) for start, stop in air_spreads(trace) if berserk is None or start < berserk]
    ends = {(rec["d"], rec["t"]): rec["t"] + (rec.get("dur") or FRENZY_MS[rec["sp"]]) for rec in trace.of("aura")
            if rec.get("sp") in FRENZY_MS and not rec.get("r")}
    at = positions(trace)
    landed = [row for row in bot_bites(trace) if row["outcome"] == "bit"]
    early = forced = 0
    for row in landed:
        spread = next((stop for start, stop in spreads if start <= row["stop"] <= stop), None)
        if spread is None:
            continue
        frame = at(row["start"])
        pick = next((int(value) for value in row["picks"] if value.isdigit() and value != "0"), None)
        walk = (math.dist(frame[row["biter"]], frame[pick]) / RUN_YD_PER_MS
                if row["biter"] in frame and pick in frame else 0.0)
        end = ends.get((row["biter"], row["start"]), row["start"] + min(FRENZY_MS.values()))
        if end > spread + walk + AIR_HOLD_SPARE_MS:
            early += 1
        else:
            forced += 1
    return early, forced, len(landed)


def guide_bite_holds(trace: Trace) -> dict | None:
    if BITE_HOLD not in emitted_keys(trace):
        return None
    spans = holder_spans(trace, BITE_HOLD, icc.pull_end(trace))
    kinds = collections.Counter(value for held in spans.values() for value, _, _ in held if value != "0")
    controlled = 0
    for row in bot_bites(trace):
        held = any(value != "0" and start <= row["stop"] and row["start"] <= stop
                   for value, start, stop in spans.get(row["biter"], []))
        controlled += held and row["outcome"] == "frenzy"
    return {"air": kinds["1"], "chain": kinds["2"], "controlled": controlled}


def guide_immune_picks(trace: Trace) -> tuple[int, int]:
    shields = aura_windows(trace, tuple(IMMUNITIES))
    picks = [(int(value), start, stop)
             for held in holder_spans(trace, "bql.bite", icc.pull_end(trace)).values()
             for value, start, stop in held if value.isdigit() and value != "0"]
    immune = sum(any(player == pick and (low <= start <= high or min(stop, high) - max(start, low) > IMMUNE_GRACE_MS)
                     for player, low, high in shields)
                 for pick, start, stop in picks)
    return immune, len(picks)


def berserk_at(trace: Trace) -> int | None:
    queen = next((guid for guid, entry in trace.entries.items() if entry == NPC_BLOOD_QUEEN), None)
    return min((rec["t"] for rec in trace.of("cast") if rec.get("sp") == BERSERK and rec.get("s") == queen),
               default=None)


def whirls_before_berserk(trace: Trace) -> list[dict]:
    berserk = berserk_at(trace)
    return [row for row in whirl_rows(trace) if berserk is None or row["start"] < berserk]


def guide_lust(trace: Trace) -> dict | None:
    roster = roster_guids(trace)
    casts = sorted((rec["t"], LUSTS[rec["sp"]]) for rec in trace.of("cast")
                   if rec.get("sp") in LUSTS and rec.get("s") in roster)
    if not casts:
        return None
    releases = [row["release"] if row["release"] is not None else row["start"] + WHIRL_SPAN_MS
                for row in whirls_before_berserk(trace)]
    return {"t": casts[0][0], "name": casts[0][1], "releases": releases}


def guide_personals(trace: Trace) -> list[dict]:
    classes = {member["g"]: member.get("c") for member in trace.header.get("roster", [])}
    dead = first_deaths(trace)
    busy = aura_windows(trace, FRENZIED_BLOODTHIRST + (UNCONTROLLABLE_FRENZY,))
    up = [(spell, player, start, stop) for spell in PERSONALS for player, start, stop in aura_windows(trace, (spell,))]
    rows = []
    for whirl in whirl_rows(trace):
        cast = whirl["start"]
        low, high = cast - WINDOW_LEAD_MS, cast + WHIRL_SPAN_MS
        eligible = sorted(guid for guid in roster_guids(trace)
                          if guid not in trace.humans and trace.role(guid) != "tank"
                          and classes.get(guid) in PERSONAL_CLASSES and dead.get(guid, high + 1) > cast
                          and not any(player == guid and start <= cast <= stop for player, start, stop in busy))
        pressed: dict[int, int] = {}
        for spell, player, start, stop in up:
            if player in eligible and start <= high and low <= stop:
                pressed.setdefault(player, spell)
        paladins = [guid for guid in eligible if classes.get(guid) == PALADIN]
        shields = [guid for guid in paladins if pressed.get(guid) == DIVINE_SHIELD]
        rows.append({"start": cast, "eligible": eligible, "pressed": pressed, "paladins": paladins,
                     "shields": shields})
    return rows


def guide_saved(trace: Trace) -> list[tuple[int, int, int]]:
    roster = roster_guids(trace)
    whirls = [row["start"] for row in whirl_rows(trace)]
    planned = [row["start"] for row in whirls_before_berserk(trace)]
    health = column_samples(trace, HP_COLUMN)
    struck: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("dmg", "heal"):
        if rec.get("hp") is not None:
            struck[rec.get("d")].append(rec)
    trails = aura_windows(trace, SWARMING_SHADOWS)
    casts: dict[tuple[int, int], list[int]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("sp") in SAVED_COOLDOWN_MS:
            casts[(rec.get("s"), rec["sp"])].append(rec["t"])
    cooldown = {}
    for key, times in casts.items():
        times.sort()
        cooldown[key] = min([SAVED_COOLDOWN_MS[key[1]]] + [b - a for a, b in zip(times, times[1:])])
    out = []
    for rec in trace.of("cast"):
        spell, guid, when = rec.get("sp"), rec.get("s"), rec["t"]
        if spell not in SAVED_COOLDOWN_MS or guid not in roster or guid in trace.humans or trace.role(guid) == "tank":
            continue
        if any(start - WINDOW_LEAD_MS <= when <= start + WHIRL_SPAN_MS for start in whirls):
            continue
        if any(player == guid and start - GUARD_LEAD_MS <= when <= stop + GUARD_TAIL_MS
               for player, start, stop in trails):
            continue
        upcoming = [start for start in planned if start > when]
        if not upcoming or upcoming[0] - when >= cooldown[(guid, spell)] - SAVED_SLACK_MS:
            continue
        if any(upcoming[0] - WINDOW_LEAD_MS <= later <= upcoming[0] + WHIRL_SPAN_MS
               for later in casts[(guid, spell)]):
            continue
        lows = [health_after(trace, row) for row in struck.get(guid, ())
                if when - LAST_RESORT_LOOKBACK_MS <= row["t"] <= when]
        sampled = lowest_around(health, guid, when)
        if sampled is not None:
            lows.append(sampled)
        if lows and min(lows) < LAST_RESORT_PCT:
            continue
        out.append((when, guid, spell))
    return sorted(out)


def guide_walk_back(trace: Trace) -> dict:
    roster = {guid for guid in roster_guids(trace) if guid not in trace.humans}
    trails = [(player, start, stop) for player, start, stop in aura_windows(trace, SWARMING_SHADOWS)
              if player in roster]
    fears = [(player, start, stop) for player, start, stop in aura_windows(trace, (INCITE_TERROR,))
             if player in roster]
    ticks = [rec for rec in trace.of("dmg") if rec.get("sp") in SHADOW_TICKS and rec.get("d") in roster]
    after = feared = others = 0
    for rec in ticks:
        own = [(start, stop) for player, start, stop in trails if player == rec["d"]]
        if any(start <= rec["t"] <= stop for start, stop in own):
            continue
        if not any(stop < rec["t"] <= stop + WALK_BACK_MS for _, stop in own):
            others += 1
            continue
        fear = next((start for player, start, stop in fears if player == rec["d"] and start <= rec["t"] <= stop),
                    None)
        if fear is not None and not any(other["d"] == rec["d"] and fear - FEAR_STOOD_MS <= other["t"] < fear
                                        for other in ticks):
            feared += 1
        else:
            after += 1
    via = sum(str(rec.get("txt")) == "via" for rec in notes(trace, "bql.detour"))
    return {"after": after, "feared": feared, "trails": len(trails), "others": others, "via": via}


def bot_class(trace: Trace, klass: int) -> list[int]:
    classes = {member["g"]: member.get("c") for member in trace.header.get("roster", [])}
    return [guid for guid in roster_guids(trace) if guid not in trace.humans and classes.get(guid) == klass]


def pact_spans(trace: Trace) -> list[tuple[int, int]]:
    spans: list[list[int]] = []
    for _, start, stop in aura_windows(trace, (PACT_OF_THE_DARKFALLEN,)):
        if spans and start <= spans[-1][1]:
            spans[-1][1] = max(spans[-1][1], stop)
        else:
            spans.append([start, stop])
    return [(start, stop) for start, stop in spans]


def guide_pact_cover(trace: Trace) -> dict | None:
    pacts = pact_spans(trace)
    if not pacts or not bot_class(trace, PALADIN):
        return None
    roster = roster_guids(trace)
    casts = sorted((rec["t"], PACT_COVER_SPELLS[rec["sp"]]) for rec in trace.of("cast")
                   if rec.get("sp") in PACT_COVER_SPELLS and rec.get("s") in roster)
    covered: collections.Counter = collections.Counter()
    for start, stop in pacts:
        name = next((name for when, name in casts if start - COVER_RUN_MS <= when <= stop), None)
        if name:
            covered[name] += 1
    whirls = whirls_before_berserk(trace)
    last = whirls[-1]["start"] if whirls else None
    rows, _ = cover_rows(trace)
    at_last = sorted({name for row in rows if row["start"] == last for _, name in row["cast"]
                      if name in PACT_COVER_SPELLS.values()})
    mastery = sum(name == "Aura Mastery" for row in rows for _, name in row["cast"])
    sacrifice = any(name == "Divine Sacrifice" for _, name in casts)
    dealt = sum(str(rec.get("txt")) != "0" for rec in notes(trace, PACT_COVER))
    return {"pacts": len(pacts), "covered": covered, "dealt": dealt, "last": last, "at_last": at_last,
            "mastery": mastery, "sacrifice": sacrifice}


def guide_first_vampire(trace: Trace) -> dict | None:
    bitten = min(((start, player) for player, start, _ in aura_windows(trace, QUEEN_ESSENCE)), default=None)
    if bitten is None:
        return None
    when, vampire = bitten
    roster = roster_guids(trace)
    redirected = sorted((rec["t"], rec.get("tgt")) for rec in trace.of("cast")
                        if rec.get("sp") == MISDIRECTION and rec.get("s") in roster and rec["t"] < when
                        and trace.role(rec.get("tgt")) != "tank")
    planned = sorted((start, guid) for guid, spans in holder_spans(trace, FIRST_VAMPIRE, icc.pull_end(trace)).items()
                     for value, start, _ in spans if value == "1")
    rank = damage_rank(trace, sampled_at(column_samples(trace, DEALT_COLUMN), when), {}, first_deaths(trace), 0,
                       vampire, when)
    return {"t": when, "vampire": vampire, "rank": rank, "redirect": redirected[-1] if redirected else None,
            "planned": planned[-1][1] if planned else None, "hunter": bool(bot_class(trace, HUNTER))}


def first_bite_rows(trace: Trace) -> dict | None:
    first = guide_first_vampire(trace)
    if first is None:
        return None
    when = first["t"]
    plans = sorted((start, guid) for guid, spans in holder_spans(trace, FIRST_VAMPIRE, icc.pull_end(trace)).items()
                   for value, start, _ in spans if value == "1" and start < when)
    redirect = None
    if first["redirect"]:
        cast, target = first["redirect"]
        hunter = next(rec["s"] for rec in trace.of("cast") if rec.get("sp") == MISDIRECTION and rec["t"] == cast
                      and rec.get("tgt") == target)
        transfer = next(((start, stop) for player, start, stop in aura_windows(trace, (MISDIRECTION_PROC,))
                         if player == hunter and cast <= start < when), None)
        braked = []
        if transfer and transfer[1] < when:
            braked = [(max(start, transfer[1]), min(stop, when)) for value, start, stop in
                      holder_spans(trace, BRAKE, icc.pull_end(trace)).get(hunter, [])
                      if value == "1" and start < when and stop > transfer[1]]
        redirect = {"hunter": hunter, "cast": cast, "target": target, "transfer": transfer, "braked": braked}
    bursts = sorted((rec["t"], rec["s"], BURSTS[rec["sp"]]) for rec in trace.of("cast") if rec.get("sp") in BURSTS
                    and rec["t"] < when)
    return {"t": when, "vampire": first["vampire"], "plans": plans, "redirect": redirect, "bursts": bursts}


def show_first_bite(trace: Trace) -> None:
    if refuse(trace, "FIRST BITE"):
        return
    row = first_bite_rows(trace)
    if row is None:
        print("  no bite")
        return
    print("  the planned first vampire (bql.firstvampire), the Misdirection on a damage dealer and its 35079"
          " transfer, the hunter's bql.brake from the transfer's end to the bite, Bladestorm and Killing Spree"
          " before it, the player she bit\n")
    plans = ", ".join(f"{trace.name(guid)} {clock(start)}" for start, guid in row["plans"])
    print(f"    planned     {plans or 'none'}")
    redirect = row["redirect"]
    if redirect is None:
        print("    redirect    none")
    else:
        transfer = redirect["transfer"]
        line = (f"{trace.name(redirect['hunter'])} {clock(redirect['cast'])} on {trace.name(redirect['target'])}, "
                + (f"transfer {clock(transfer[0])} to {clock(transfer[1])}" if transfer else "no transfer"))
        if transfer and transfer[1] < row["t"]:
            spans = ", ".join(f"{clock(start)} to " + ("the bite" if stop == row["t"] else clock(stop))
                              for start, stop in redirect["braked"])
            line += f", braked {spans}" if spans else ", not braked before the bite"
        print(f"    redirect    {line}")
    bursts = ", ".join(f"{trace.name(guid)} {name} {clock(when)}" for when, guid, name in row["bursts"])
    print(f"    bursts      {bursts or 'none'}")
    planned = row["plans"][-1][1] if row["plans"] else None
    verdict = "the planned player" if row["vampire"] == planned else "not the planned player"
    print(f"    bitten      {trace.name(row['vampire'])} ({trace.role(row['vampire'])}) {clock(row['t'])}, {verdict}")


def off_main_tank(at, roles: dict[int, list[tuple[str, int, int]]], guid: int, when: int) -> bool:
    main = next((other for other, spans in roles.items() if role_at(spans, when) == "main"), None)
    frame = at(when)
    if main is None or guid not in frame or main not in frame:
        return False
    return math.dist(frame[guid], frame[main]) > NITRO_MIRROR_FROM_YD


def nitro_rows(trace: Trace) -> list[tuple[int, int, str]]:
    end = icc.pull_end(trace)
    roster = roster_guids(trace)
    frenzied = aura_windows(trace, FRENZIED_BLOODTHIRST)
    pacts = aura_windows(trace, (PACT_OF_THE_DARKFALLEN,))
    keepers = holder_spans(trace, "bql.wardkeeper", end)
    roles = holder_spans(trace, "bql.tank", end)
    fears = sorted({rec["t"] for rec in trace.of("aura") if rec.get("sp") == INCITE_TERROR and not rec.get("r")})
    at = positions(trace)
    rows = []
    for when, guid in sorted({(rec["t"], rec.get("s")) for rec in trace.of("cast")
                              if rec.get("sp") == NITRO and rec.get("s") in roster and rec["t"] >= 0}):
        def held(windows: list[tuple[int, int, int]]) -> bool:
            return any(player == guid and start <= when <= stop for player, start, stop in windows)

        if held(frenzied):
            kind = "bite"
        elif (any(value == "1" and start <= when < stop for value, start, stop in keepers.get(guid, []))
              and (end <= when + WARD_LEAD_MS or any(when <= fear <= when + WARD_LEAD_MS for fear in fears))):
            kind = "keeper"
        elif role_at(roles.get(guid, []), when) == "mirror" and off_main_tank(at, roles, guid, when):
            kind = "mirror"
        elif held(pacts):
            kind = "pact"
        else:
            kind = "other"
        rows.append((when, guid, kind))
    return rows


def guide_rows(trace: Trace) -> list[tuple[str, str, str, str]]:
    rows = []
    early, forced, landed = guide_bite_timing(trace)
    rows.append(("bite timing", "n/a" if not landed else "PASS" if early == 0 else "FAIL",
                 f"{early} of {landed} bot bite(s) landed in an air spread before Berserk with Frenzy to wait it"
                 f" out; {forced} more with too little", "0"))

    holds = guide_bite_holds(trace)
    if holds is None:
        rows.append(("bite hold", "n/a", f"{BITE_HOLD} absent", "0 held frenzies end in a mind control"))
    else:
        rows.append(("bite hold", "PASS" if holds["controlled"] == 0 else "FAIL",
                     f"held {holds['air']} in the air, {holds['chain']} on the ground; {holds['controlled']}"
                     " ended in a mind control", "0 held frenzies end in a mind control"))

    immune, picks = guide_immune_picks(trace)
    rows.append(("bite on immune", "n/a" if not picks else "PASS" if immune == 0 else "FAIL",
                 f"{immune} of {picks} pick(s) on a player under an immunity", "0"))

    lust = guide_lust(trace)
    if lust is None:
        rows.append(("lust", "n/a", "no Bloodlust or Heroism cast", "no Whirl lets go after it"))
    else:
        later = [when for when in lust["releases"] if when > lust["t"]]
        released = ", ".join(clock(when) for when in lust["releases"]) or "none"
        rows.append(("lust", "FAIL" if later else "PASS",
                     f"{lust['name']} {clock(lust['t'])}; Whirls let go {released}", "no Whirl lets go after it"))

    personals = guide_personals(trace)
    if not personals or not personals[0]["eligible"]:
        rows.append(("whirl personals", "n/a", "no Whirl with an eligible bot",
                     f"{PERSONAL_PASS:.0%} at the first Whirl"))
    else:
        first = personals[0]
        share = len(first["pressed"]) / len(first["eligible"])
        later = "".join(f"; {clock(row['start'])} {len(row['pressed'])} of {len(row['eligible'])}"
                        for row in personals[1:])
        rows.append(("whirl personals", "PASS" if share >= PERSONAL_PASS else "FAIL",
                     f"{clock(first['start'])} {len(first['pressed'])} of {len(first['eligible'])} eligible"
                     f" (Divine Shield {len(first['shields'])} of {len(first['paladins'])} paladins){later}",
                     f"{PERSONAL_PASS:.0%} at the first Whirl"))

    saved = guide_saved(trace)
    named = ", ".join(f"{trace.name(guid)} {PERSONALS[spell]} {clock(when)}"
                      for when, guid, spell in saved[:SAVED_NAMES])
    more = f" +{len(saved) - SAVED_NAMES}" if len(saved) > SAVED_NAMES else ""
    rows.append(("saved buttons", "PASS" if not saved else "FAIL",
                 f"{len(saved)} spent with a Whirl closer than their cooldown" + (f": {named}{more}" if saved else ""),
                 "0"))

    back = guide_walk_back(trace)
    rate = back["after"] / back["trails"] if back["trails"] else 0.0
    rows.append(("walk back", "n/a" if not back["trails"] else "PASS" if rate <= WALK_BACK_PASS else "FAIL",
                 f"{back['after']} shadow tick(s) over {back['trails']} trail(s) in the {WALK_BACK_MS // 1000} s"
                 f" after, {back['feared']} more under her fear; {back['others']} on others;"
                 f" {back['via']} walk(s) round shadows",
                 f"{WALK_BACK_PASS:.0f} per trail"))

    cover = guide_pact_cover(trace)
    threshold = (f"{PACT_COVER_PASS} Pacts, Divine Sacrifice at the last Whirl before Berserk if the pull casts"
                 f" one, no Aura Mastery at a Whirl")
    if cover is None:
        rows.append(("pact cover", "n/a", "no Pact or no bot paladin", threshold))
    else:
        total = sum(cover["covered"].values())
        split = ", ".join(f"{name} {count}" for name, count in sorted(cover["covered"].items()))
        whirl = ("no Whirl before Berserk" if cover["last"] is None else
                 f"last Whirl before Berserk {clock(cover['last'])}: {', '.join(cover['at_last']) or 'none'}")
        if not cover["sacrifice"]:
            whirl += " (no Divine Sacrifice cast)"
        last_covered = (cover["last"] is None or not cover["sacrifice"]
                        or "Divine Sacrifice" in cover["at_last"])
        passed = total >= PACT_COVER_PASS and last_covered and not cover["mastery"]
        rows.append(("pact cover", "PASS" if passed else "FAIL",
                     f"{total} of {cover['pacts']} Pact(s) covered" + (f" ({split})" if split else "")
                     + f", {cover['dealt']} dealt; {whirl}; Aura Mastery at a Whirl {cover['mastery']}",
                     threshold))

    first = guide_first_vampire(trace)
    bitten_pass = "Misdirection, with no bot hunter the plan, on the player she bites"
    if first is None or not (first["hunter"] or first["planned"]):
        rows.append(("first vampire", "n/a", "no bite, or no bot hunter and no plan", bitten_pass))
    else:
        redirect = first["redirect"]
        if not first["hunter"]:
            aimed, passed = "no bot hunter", first["planned"] == first["vampire"]
        elif redirect:
            aimed = f"Misdirection on {trace.name(redirect[1])} {clock(redirect[0])}"
            passed = redirect[1] == first["vampire"]
        else:
            aimed, passed = "no Misdirection on a damage dealer", False
        plan = f" (planned {trace.name(first['planned'])})" if first["planned"] else ""
        rows.append(("first vampire", "PASS" if passed else "FAIL",
                     f"{aimed}{plan}; she bit {picked(trace, str(first['vampire']), first['rank'])}"
                     f" {clock(first['t'])}", bitten_pass))

    nitro = nitro_rows(trace)
    kinds = collections.Counter(kind for _, _, kind in nitro)
    split = ", ".join(f"{kind} {kinds[kind]}" for kind in NITRO_KINDS if kinds[kind])
    rows.append(("nitro", "PASS" if not kinds["other"] else "FAIL",
                 f"{len(nitro)} used" + (f": {split}" if split else ""),
                 "none outside a bite, keeper, mirror or Pact walk"))
    return rows


def show_guide(trace: Trace) -> None:
    if refuse(trace, "GUIDE"):
        return
    print("  each video guide tactic the strategy plays: its verdict, what this pull measured, the threshold\n")
    for tactic, verdict, measure, threshold in guide_rows(trace):
        print(f"    {tactic:<15}  {verdict:<4}  {measure}  (pass: {threshold})")


SECTIONS = (
    ("phases", "bql.phase: ground, center, air", show_phases),
    ("pace", "her health and the players alive each minute and at her Berserk", show_pace),
    ("targets", "per bot: resolver branches and threat brake", show_targets),
    ("tanks", "per tank: its role, from when", show_tanks),
    ("mirror", "each Blood Mirror link: who carried it, its role, the mirrored damage, a death", show_mirror),
    ("landings", "each landing: her and the main tank off the tank spot, its bql.tankstand and leaps, the links"
     " off the mirror tank", show_landings),
    ("bites", "each Frenzied Bloodthirst: the player handed and how it ended", show_bites),
    ("vampires", "vampires, Essence and Frenzy seconds each minute; each Frenzy wave's bite delays and holds",
     show_vampires),
    ("mana", "per healer: mana at each minute, when it ran dry; every Innervate", show_mana),
    ("heal", "per 30 s: damage the players took against healing, absorbs and overhealing", show_heal),
    ("collisions", "direct heals started on a player another healer's was still being cast on; bql.healskip",
     show_collisions),
    ("mirrorheal", "the mirror tank's healing per healer while it lived, its last 10 s, Beacon of Light,"
     " its healer's reach in the opening; bql.mirrorhealer", show_mirror_heal),
    ("redirects", "each hunter's and rogue's Misdirection or Tricks of the Trade, by target", show_redirects),
    ("firstbite", "her first bite: the plan, the Misdirection's transfer and the hunter's brake after it, Bladestorm"
     " and Killing Spree before it, the player she bit", show_first_bite),
    ("cc", "each mind-controlled vampire: the bots set to control it, a kill", show_cc),
    ("fear", "each Incite Terror: how many it feared, the Mass Dispels on them, the shadows carrier", show_fear),
    ("pact", "each Pact of the Darkfallen member: the place it walked to", show_pact),
    ("meets", "each bot bite and Pact: how long it took, the walks, hits on others, beside the figures before",
     show_meets),
    ("shadows", "each Swarming Shadows carrier: the lanes it walked, lane walks laying trail past her",
     show_shadows),
    ("spread", "per bot: ground and air nodes, melee group, shadow dodges, detours", show_spread),
    ("loops", "each run of a bot's stand and dodge walks taking turns, its bql.detour value", show_loops),
    ("whirl", "each Bloodbolt Whirl: when the air nodes let go, splashes and deaths before and after", show_whirl),
    ("splash", "each regular Twilight Bloodbolt volley: the players each bolt's splash hit", show_splash),
    ("defensives", "tank buttons and calls to a human tank", show_defensives),
    ("loose", "each stretch she struck a player who is no tank: her main tank then, its immunity, the deaths",
     show_loose),
    ("covers", "each Bloodbolt Whirl: raid cooldowns cast and held for a later one; casts outside a Whirl",
     show_covers),
    ("dispels", "dispels on a frenzied player and the pacify they lifted", show_dispels),
    ("treants", "each Force of Nature: her distance from the room centre, where its treants appeared",
     show_treants),
    ("cheats", "this encounter's cheat uses", show_cheats),
    ("guide", "each video guide tactic: what the pull measured against its pass threshold", show_guide),
)


SUMMARY = ("pace", "mirror", "whirl")


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
