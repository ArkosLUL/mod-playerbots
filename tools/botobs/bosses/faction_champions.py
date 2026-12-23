#!/usr/bin/env python3
"""Score a Faction Champions pull from a RaidObs trace: focus, CC, kicks, burst, fears, dispels, AoE, adds.

    faction_champions.py <file>            every section
    faction_champions.py <file> --kill     each kill target hold: why, how long, health, who was on it; time a
                                           champion healer lived with a non-healer on the latch
    faction_champions.py <file> --cc       CC duties, CC held on each champion, casts started and landed, CC
                                           ended by its own caster's next cast elsewhere, raid hits on a
                                           champion our Polymorph, Fear or Hex held, each melee druid's
                                           Cyclones and Roots and its time out of Cat Form
    faction_champions.py <file> --heals    champion cast-time heals and channels, the interrupts that followed
                                           and how far into the cast they came
    faction_champions.py <file> --burst    lust, Exhaustion carried in, first burst cooldowns, burst vetoes
    faction_champions.py <file> --fear     fears on the raid, Fear Ward and Tremor Totem
    faction_champions.py <file> --dispel   champion CC on the raid, the dispels on it, UA backlash
    faction_champions.py <file> --purge    raid offensive dispels on champions, kill target or not, and the
                                           champions' Bloodlust, Avenging Wrath and Hand of Freedom
    faction_champions.py <file> --hop      champion shields, fc.physical holds, Mass Dispel, the return
    faction_champions.py <file> --aoe      raid victims per champion crowd-AoE cast, the raid's own splash,
                                           Bladestorm ticks on raiders by how they came in reach, the casts
                                           broken so a dodge can run
    faction_champions.py <file> --adds     champion totems and treants, treant damage, fc.totem holds, raid Greater
                                           Fire Elementals and the CC on their targets
    faction_champions.py <file> --pack     champions round each role, early melee deaths, first kill, stalls, grips
    faction_champions.py <file> --chain    each player's pull: the bot DK links by post and the player's grip,
                                           skipped links, their gaps and carry, the order, what cut each; bot grips
                                           outside a pull: the landing off ARENA_CENTER, Chains of Ice after,
                                           regrips; fc.wall holds
    faction_champions.py <file> --peel     snares and peels on melee champions, trinket poppers on iced ones, the
                                           full-speed chases a snare reached, Disarm against Bladestorm, disarms
                                           on the iced Tauren against the casts they gate, on the Hunter against
                                           his casts and damage, his kill-target time with no rogue and no tank
                                           warrior alive and the DPS warriors' Defensive Stance swaps for him,
                                           externals (Lay on Hands too), the DK champion's Chains of Ice on the raid
                                           and the Hands of Freedom on it, battle res and repeat deaths, taunts
    faction_champions.py <file> --damage   damage to the raid per champion, and how the melee were controlled
    faction_champions.py <file> --personal personal defensives and the health they went up at, per death (the
                                           melee champions' share, the pins, a kite before), healthstones over 70%,
                                           the escapes, Sprint and Dash casts and kites, how far the chasers were
                                           at an escape and after, whether they dropped the bot and it lived, the
                                           Blinks and circle teleports landing within 12 yd of a melee champion, the
                                           kites each melee champion caught, iced or not, its iced ones inside its
                                           strike reach or past it, the re-hops a kite's own walk refused and how
                                           long they waited, the broken casts no hop followed and the half-step
                                           hops
    faction_champions.py <file> --focus    4+ champions on one raid member: episodes, the externals and
                                           immunities in them, fc.nextfocus against each fc.repick
    faction_champions.py <file> --ice      each DK's ice duty: Chains of Ice uptime and gaps, Frost spenders, how
                                           far the champion moved, the share on the DK, its other victims and the
                                           deaths it caused, its wall holds (those with its Chains due) and
                                           grips; melee champions never iced
    faction_champions.py <file> --dots     the warlocks', Shadow Priest's and Balance druid's DoTs on the kill target
                                           and on the champions an ice duty names: casts, uptime, casts anywhere
                                           else, breakable control cast on one of them, the champion health lost off
                                           the kill target, control uptime on healers and casters, how much each of
                                           these bots was chased
    faction_champions.py <file> --stands   stand moves, jumps and path against net, who moved healers and
                                           ranged and how much, each role's spacing from the melee champions and
                                           their damage moving or standing, healing against damage taken, the
                                           Cyclone stand, Nitro Boosts uses and how far each ran
    faction_champions.py <file> --ball     the death ball: who started it and whom the champions picked first,
                                           who they chase, how far the kill target and the raid stand off the
                                           pack, escapees
    faction_champions.py <file> --trinket  fc.opener holds, what set off each champion PvP trinket, the share
                                           the opener AoE burned, those on iced champions and the Chains after
    faction_champions.py <file> --vetoes   the Faction Champions multipliers and rules, by action

What the generic views get wrong here, and what this reads instead:

- **No champion is the boss.** All 28 carry the boss flag, the trace is filed under whichever one
  swung first, and the one that matters changes as they die. `fc.kill` names it, so every section
  keys on that.
- **`postmortem.py --threat` says who the script picked, not who held them.** Champions reset
  threat on a timer and weigh it by distance, health and armour, so time on a tank measures nothing
  a tank did.
- **A creature's death is never recorded.** `death` wants a player and the sweep drops a dead
  creature, so a champion died when it left the snapshots while the fight went on.
- **Heals and auras on a creature are never recorded.** A heal is its cast start and a kick is its
  own cast start, so both counts are upper bounds. Divine Shield, Ice Block or a Cyclone on a
  champion shows as an `immune` switch, the shields and Hand of Protection also as the champion's
  cast, and a purge or Mass Dispel only as its own cast: `--hop` reads a `back` to the shielded
  champion before the shield's own end as the sign it came off early.
- **`fc.ccaura` is the only record of CC on a champion.** It holds the spell of a player's fear,
  stun or confuse aura on the champion (Cyclone, Polymorph, a stun), `0` when none; a fear also
  shows as snapshot moveGen 9, fleeing. Roots aren't in it. `--cc` reads a Fear's landing off
  moveGen and a Cyclone's or Polymorph's off this key, `n/a` without it and always for Roots. A CC
  broken between two samples shows in neither: on 25N 52 of 67 Fears showed.
- **`fc.kill`, `fc.physical`, `fc.chain` and `fc.danger` are raid-wide latches and `fc.switch` an event**, so
  the `g` on any of them is whichever bot's tick made the call. `fc.cc`, `fc.peel`, `fc.totem`, `fc.ice`,
  `fc.link`, `fc.opener`, `fc.cyclone` and `fc.wall` are per bot, keyed on the bot, `0` on a release; `fc.ccaura` is
  keyed on the champion. An `fc.cc` hold is one cast: it ends when the cast lands or 3 s pass with none going. A
  `skull` switch is a player's skull
  taking the latch: bots place no skull here, so the `g` is still a bot, never the player who marked.
- **Exhaustion or Sated applied before the trace shows only as its removal.** `--burst` reads a
  member whose first row of either is a removal as carrying it into the pull. A fresh lust writes
  the lust caster's copy as a removal with time left and the member's own apply a few ms later, so
  that pair is no carry.
- **Mass Dispel is cast at a point**, so its `cast` row names no target. `--hop` pairs it with a
  shield by time, and `--dispel` counts it apart from the dispels aimed at a raider, splitting off
  the casts inside a champion shield's duration, which are most likely the shield duty's.
- **A removal's `dur` is what was left.** A CC removed with time left was dispelled, broken by
  damage, or its holder died; the trace can't tell which.
- **A crowd-AoE victim is a raid player.** `dmg` rows cover players only, while the champion's 3+
  check counts pets too, so a cast can fire on fewer victims than it needed.
- **An instant AoE's `dmg` rows land 0-6 ms before its own `cast` row**, so pairing a hit with the
  latest cast gives it to the cast before or to none. `--aoe` gives a row up to 50 ms before a cast
  to that cast.
- **Hellfire, Fan of Knives, Arcane Explosion and the Unstable Affliction backlash remap**, so every
  id of their spelldifficulty row counts.
- **A champion's victim is its snapshot target.** `--peel` judges a snare by the champion's target in
  the last sample at or before the cast, and `--pack` counts champions within 8 yd centre to centre
  off the same samples, so both lag up to one sample.
- **A corpse is where its death record put it.** `--peel` counts champions round a Rebirth's target
  at that spot, in the last sample before the cast.
- **No champion row before the engage.** The snapshots before it carry raiders only, so the landing
  and the release never show: `--ball` reads the start off the raid's first cast on a champion.
- **A pull made before the engage shows from the engage.** The trace opens there, and `fc.chain`
  is restated on the next read, so `--chain` times the first pull from the trace's opening.
- **An iced champion is no escapee, and Chains of Ice on a champion is read off casts.** No aura on a creature
  is recorded, so a champion counts as iced for 10 s after its `fc.ice` DK's Chains of Ice cast on it, inside the
  duty. `--ball` counts a champion loose only while it is neither iced nor on a tank, and `--ice` reads its uptime
  the same way.
- **A DoT on a champion is read off its cast.** `--dots` counts it on for the spell's talented length from the
  landing, so a broken cast, a miss or a dispel still reads as on. Its owner's spec comes from the talent tab,
  before schema v20 from a cast only that spec has.
- **A grip chain opened before the engage restates its links later.** `fc.link` is a map, so the trace hears the
  open chain's posts on its first write after the trace opens, at the latest when the chain closes.
- **A Nitro Boosts use with no `fc.nitro` note is a walk boost.** The chase notes `fc.nitro` on the bot as it
  starts each run, `focus N`, `melee N`, `contact N` or `next`; `--stands` reads a use with no note on that bot
  within 1 s as `walk`, a boost no rule asks for any more.
- **A bot grip outside a pull is a wall grip or a stray.** `fc.wall` holds the DK's champion from the duty to its
  Chains of Ice; `--chain` reads each such grip's landing off ARENA_CENTER, a regrip being another raider's grip
  on the champion in the 8 s before, which the wall grip should never undo.
- **A trinket's trigger is read off timing.** No aura on a creature is recorded, so `--trinket` names the
  latest opener AoE in the 1.5 s before whose caster stood within 12 yd of the champion, else the latest
  raid or pet fear, stun or confuse cast on it. A cast that missed reads the same as one that landed.
- **A grip's cut is the cast, not the landing.** A root, stun, fear or knock-back cast on the gripped
  champion within 1.2 s of the grip, or a raider's Frost Nova within 12 yd of it, is what cut its pull;
  the trace has no aura on a creature, so a cast that missed reads the same. `no pull` means the
  champion cast no 57604 with the grip, which a root already on it refuses.
- **A CC ended by its own caster is read off timing.** Cyclone, Polymorph, Fear, Banish and Hex hold one
  target per caster, so `--cc` counts an `fc.ccaura` span as broken by its caster when it ends within
  400 ms of that caster's next cast of the spell landing on another champion, over 1 s short of that
  caster's longest hold of the spell: one that ran out as the next landed isn't broken.
- **A re-pick is the bots' reading of the champions' threat.** `fc.repick` is 3+ champions rewriting
  their threat lists within 500 ms; `fc.nextfocus` is the member the bots expect 4+ to pick next, held
  only in the second before. `--focus` scores it against the member with the most champions 1.5 s on.
- **A disarm on a champion never shows.** `--peel` reads Disarm, Dismantle and Psychic Horror casts on
  the Warrior champion against its own Bladestorm casts, and a Frost Nova, which names no target, by
  its caster's `fc.peel` hold.
"""
from __future__ import annotations

import bisect
import collections
import functools
import json
import math
import pathlib
import re
import statistics
import sys

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from raidobs.cli import run_sections  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.geometry import anchor, frames, radius  # noqa: E402
from raidobs.paths import SRC_ROOT  # noqa: E402
from raidobs.probes import emitted_keys, holder_spans, latch_spans, silent_keys  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, notes, roster_guids  # noqa: E402
from raidobs.validity import DIFFICULTY  # noqa: E402

ENCOUNTER = "faction-champions"

# Kill order, which is also the CC order: (spec, healer, Alliance entry, Horde entry).
CHAMPIONS = (
    ("Holy Paladin", True, 34465, 34445),
    ("Disc Priest", True, 34466, 34447),
    ("Resto Shaman", True, 34470, 34444),
    ("Resto Druid", True, 34469, 34459),
    ("Rogue", False, 34472, 34454),
    ("Warrior", False, 34475, 34453),
    ("Hunter", False, 34467, 34448),
    ("Enhancement Shaman", False, 34463, 34455),
    ("Death Knight", False, 34461, 34458),
    ("Retribution Paladin", False, 34471, 34456),
    ("Warlock", False, 34474, 34450),
    ("Shadow Priest", False, 34473, 34441),
    ("Mage", False, 34468, 34449),
    ("Balance Druid", False, 34460, 34451),
)
SPEC_OF = {entry: (rank, spec, healer)
           for rank, (spec, healer, *entries) in enumerate(CHAMPIONS) for entry in entries}
# Felhunter, Cat
CHAMPION_PETS = (35465, 35610)
# The melee formula's champions (`IsFactionChampionMelee`)
MELEE_SPECS = frozenset(("Rogue", "Warrior", "Enhancement Shaman", "Death Knight", "Retribution Paladin"))

KILL = "fc.kill"
SWITCH = "fc.switch"
CC = "fc.cc"
CC_AURA = "fc.ccaura"
TOTEM = "fc.totem"
SWITCH_REASONS = ("first", "dead", "immune", "back", "healer", "skull", "pulled", "reset")

# Champion cast-time heals, every difficulty's id: (name, cast ms, ids). The cast row's own `ct` wins
# when set, and a channel's reads 0.
HEAL_SPELLS = (
    ("Lesser Healing Wave", 1500, (66055, 68115, 68116, 68117)),
    ("Nourish", 1500, (66066, 67965, 67966, 67967)),
    ("Regrowth", 2000, (66067, 67968, 67969, 67970)),
    ("Flash Heal", 1500, (66104, 68023, 68024, 68025)),
    ("Holy Light", 2000, (66112, 68011, 68012, 68013)),
    ("Flash of Light", 1300, (66113, 68008, 68009, 68010)),
    ("Tranquility", 10000, (66086, 67974, 67975, 67976)),
)
HEALS = {spell: (name, ms) for name, ms, ids in HEAL_SPELLS for spell in ids}

# Counterspell, Kick, Pummel, Shield Bash, Mind Freeze, Strangulate, Wind Shear, Spell Lock (both
# felhunter ranks), Silence, Silencing Shot, Hammer of Justice (every rank).
INTERRUPTS = frozenset((2139, 1766, 6552, 72, 47528, 47476, 57994, 19244, 19647, 15487, 34490,
                        853, 5588, 5589, 10308))

# every rank and Polymorph variant a bot can know
CC_SPELLS = {
    **dict.fromkeys((118, 12824, 12825, 12826, 28271, 28272, 61025, 61305, 61721, 61780), "Polymorph"),
    **dict.fromkeys((5782, 6213, 6215), "Fear"),
    33786: "Cyclone",
    **dict.fromkeys((339, 1062, 5195, 5196, 9852, 9853, 26989, 53308), "Entangling Roots"),
    **dict.fromkeys((710, 18647), "Banish"),
    51514: "Hex",
}
# a CC ending this close to its caster's next one landing elsewhere was broken by it, unless it ran about
# as long as that caster's longest hold of the spell: then it ran out as the next one landed
OWN_BREAK_MS = 400
OWN_BREAK_SHORT_MS = 1000
# the start of an fc.ccaura span this long after a cast's landing still belongs to that cast
OWN_LAND_MS = 300
FEAR = "Fear"
# fc.ccaura records fear, stun and confuse auras only, so a root never shows on it
ON_CC_AURA = ("Polymorph", "Cyclone", "Banish")
# the guide's pace: a CC landed at least this often
CC_PACE_MS = 10000
# MotionMaster's FLEEING_MOTION_TYPE, snapshot column 9
MOVEGEN_COLUMN = 9
FLEEING = 9
MANA_COLUMN = 6
POWER_TYPE_COLUMN = 12
POWER_ENERGY = 3
# a CC cast lands inside its cast time plus this, snapshot and refresh lag included
LAND_SLACK_MS = 1000

# Heroism, Bloodlust. The champions' own are 65983 and 65980.
LUST_SPELLS = (32182, 2825)
LUST_DEBUFFS = {57723: "Exhaustion", 57724: "Sated"}
# a fresh lust's removal row and the member's own apply are a few ms apart
REAPPLY_MS = 100

FEARS = {65809: "Fear", 65543: "Psychic Scream", 65930: "Intimidating Shout"}
SPELL_FEAR_WARD = 6346
SPELL_TREMOR_TOTEM = 8143
WARDS = {SPELL_FEAR_WARD: "Fear Ward", SPELL_TREMOR_TOTEM: "Tremor Totem"}

HOLD_BURST = "hold burst until tank engaged"
TOC_BURST = "toc burst window"
BURST_VETOES = (HOLD_BURST, TOC_BURST)
FC_MULTIPLIERS = (
    "faction champions suppress aoe multiplier",
    "faction champions target guard multiplier",
    "faction champions threat redirect veto multiplier",
    "faction champions anti fear totem guard multiplier",
    "faction champions aoe guard multiplier",
    "faction champions physical switch guard multiplier",
    "faction champions dispel guard multiplier",
    "faction champions purge guard multiplier",
    "faction champions cc guard multiplier",
    "faction champions totem guard multiplier",
    "faction champions grip hold",
    "faction champions ice hold",
    "faction champions ice rune reserve",
    "faction champions kill squad wait",
    "faction champions battle res guard",
    "faction champions lay on hands guard",
    "faction champions heroic taunt guard",
    "faction champions grip guard multiplier",
    "faction champions late interrupt multiplier",
    "faction champions concussive guard",
    "faction champions ice guard multiplier",
)
COUNTERSPELL_ACTION = "faction champions counterspell kill target"
ANTI_FEAR_ACTION = "faction champions anti fear"
DISPEL_CC_ACTION = "faction champions dispel cc"
PURGE_ACTION = "faction champions purge kill target"
AVOID_AOE_ACTION = "faction champions avoid aoe"
KILL_TOTEM_ACTION = "faction champions kill totem"

MAGIC, CURSE, POISON, DISEASE = "magic", "curse", "poison", "disease"

# The CC the dispel duty answers and its dispel type, the two silences on healers only. None of them
# remaps.
COUNTED_CC = {
    65801: ("Polymorph", MAGIC),
    65809: ("Fear", MAGIC),
    65543: ("Psychic Scream", MAGIC),
    66008: ("Repentance", MAGIC),
    66613: ("Hammer of Justice", MAGIC),
    66007: ("Hammer of Justice", MAGIC),
    66054: ("Hex", CURSE),
    65877: ("Wyvern Sting", POISON),
    65542: ("Silence", MAGIC),
    66018: ("Strangulate", MAGIC),
}
HEALER_ONLY_CC = (65542, 66018)
# a removal with more than this left came off early
EARLY_MS = 500

# Every rank a bot casts of each raid dispel, and the types it removes
FRIENDLY_DISPELS = {
    **dict.fromkeys((527, 988), frozenset((MAGIC,))),  # Dispel Magic
    4987: frozenset((MAGIC, POISON, DISEASE)),  # Cleanse
    **dict.fromkeys((475, 2782), frozenset((CURSE,))),  # Remove Curse, mage and druid
    51886: frozenset((CURSE, POISON, DISEASE)),  # Cleanse Spirit
    **dict.fromkeys((2893, 8946), frozenset((POISON,))),  # Abolish Poison, Cure Poison
    526: frozenset((POISON, DISEASE)),  # Cure Toxins
}
SPELL_MASS_DISPEL = 32375
# spelldifficulty row, 10N/25N/10H/25H
UA_BACKLASH = (65813, 68157, 68158, 68159)

OFFENSIVE_DISPELS = {
    **dict.fromkeys((370, 8012), "Purge"),
    **dict.fromkeys((527, 988), "Dispel Magic"),
    30449: "Spellsteal",
    19801: "Tranquilizing Shot",
    # the felhunter's ranks 1-7
    **dict.fromkeys((19505, 19731, 19734, 19736, 27276, 27277, 48011), "Devour Magic"),
}

PHYSICAL = "fc.physical"
SPELL_HAND_OF_PROTECTION = 66009
SPELL_DIVINE_SHIELD = 66010
SPELL_ICE_BLOCK = 65802
# spell -> (name, lasts ms)
SHIELDS = {
    SPELL_HAND_OF_PROTECTION: ("Hand of Protection", 10000),
    SPELL_DIVINE_SHIELD: ("Divine Shield", 12000),
    SPELL_ICE_BLOCK: ("Ice Block", 5000),
}
# the shields that suspend fc.kill. Hand of Protection leaves magic open, so the latch stays put
SUSPENDING_SHIELDS = (SPELL_DIVINE_SHIELD, SPELL_ICE_BLOCK)
# fc.kill returns on the first refresh the champion is attackable, so give the shield's end some room
BACK_SLACK_MS = 2000

# (name, cast ids, victim ids, victim record, window ms from the cast start). A victim is a `dmg` row,
# or an aura apply for the two fears. Every spelldifficulty id of a row counts.
CROWD_AOE = (
    ("Bladestorm", (65947,), (65946,), "dmg", 9000),
    ("Hellfire", (65816, 68145, 68146, 68147), (65817, 68142, 68143, 68144), "dmg", 16000),
    ("Fan of Knives", (65955, 68097, 68098, 68099), (65955, 68097, 68098, 68099), "dmg", 1000),
    ("Divine Storm", (66006,), (66006,), "dmg", 1000),
    ("Arcane Explosion", (65800, 68000, 68001, 68002), (65800, 68000, 68001, 68002), "dmg", 1000),
    ("Frost Nova", (65792,), (65792,), "dmg", 1000),
    ("Psychic Scream", (65543,), (65543,), "aura", 1000),
    ("Intimidating Shout", (65930,), (65930,), "aura", 1000),
)
# ticking once a second for the whole window, so hits per victim mean something
CHANNELS = ("Bladestorm", "Hellfire")
# an instant AoE's victim rows land 0-6 ms before its cast row
AOE_LEAD_MS = 50
SPELL_BLADESTORM_TICK = 65946
STORM_IN_YD = 9.0
STORM_LATE_MS = 500
STORM_SAMPLE_GAP_MS = 700
STORM_DODGE_LEAD_MS = 300
STORM_KINDS = (("late", "within 9 yd under 0.5 s"), ("casting", "casting and no dodge"),
               ("dodged", "dodged and still hit"), ("other", "other"))
AOE_BREAK = "fc.aoebreak"

# The Enhancement Shaman's totems and the Balance Druid's Force of Nature, cast id -> name
SUMMONS = {65989: "Grounding Totem", 65990: "Windfury Totem", 65992: "Tremor Totem", 65861: "Force of Nature"}
NPC_TREANT = 36070
# Grounding, Windfury and Tremor Totem, and the treant. The raid's own totems share these entries, so
# a unit counts only with a champion owner.
ADD_ENTRIES = frozenset((5925, 6112, 5913, NPC_TREANT))
NPC_FIRE_ELEMENTAL = 15438

GRIP = "fc.grip"
SPELL_DEATH_GRIP = 49576
PACK_RADIUS = 8.0
PACK_ROLES = ("tank", "melee", "ranged", "heal")
FIRST_MINUTE_MS = 60000
# a stall: health moving under this many points over the span, with this many bots on the kill target
STALL_HP = 3.0
STALL_ATTACKERS = 10
STALL_MS = 20000
# how long after a grip the landing is read
GRIP_SETTLE_MS = 1000
# The champion's own pull after Death Grip, cast with the grip; a root already on refuses it
SPELL_GRIP_PULL = 57604
GRIP_PULL_SLACK_MS = 50
# A raid or pet cast that roots, stuns, fears or knocks its target: id -> name
DEATH_COIL = (6789, 17925, 17926, 27223, 47859, 47860)
HOLDS = {
    **CC_SPELLS,
    53148: "pet Charge", 24394: "Intimidation", 47481: "Gnaw", 7922: "Charge Stun", 20253: "Intercept",
    **dict.fromkeys((853, 5588, 5589, 10308), "Hammer of Justice"), 8643: "Kidney Shot", 1833: "Cheap Shot",
    8983: "Bash", 49802: "Maim", 44572: "Deep Freeze", 47847: "Shadowfury", 46968: "Shockwave",
    12809: "Concussion Blow", 45334: "Feral Charge", 20066: "Repentance", 51514: "Hex",
    2094: "Blind", 60210: "Freezing Arrow", **dict.fromkeys(DEATH_COIL, "Death Coil"),
}
FROST_NOVA = frozenset((122, 865, 6131, 10230, 27088, 42917))
NOVA_REACH = 12.0
# a hold this soon after a grip cut its flight
GRIP_WATCH_MS = 1200

# a bot DK's ice duty, keyed on the DK, the melee champion it keeps in Chains of Ice, `0` on a release; the
# release's reason
ICE = "fc.ice"
ICE_OFF = "fc.iceoff"
# a Chains of Ice slows for 10 s, 45% or more for its first 5; its DK recasts it from 6 s on
CHAINS_MS = 10000
CHAINS_STRONG_MS = 5000
CHAINS_DUE_MS = 6000
# a champion's travel is read over this long
ICE_MOVE_MS = 10000
# a death is a champion's when it did this share of the damage in the DEATH_DAMAGE_MS before
KILL_SHARE = 0.5
# The DK's Frost and Death rune spenders, player ranks: id -> name. Chains of Ice counts off its champion.
FROST_SPENDERS = {**dict.fromkeys((45477, 49896, 49903, 49904, 49909), "Icy Touch"),
                  **dict.fromkeys((49020, 51423, 51424, 51425), "Obliterate"),
                  **dict.fromkeys((49184, 51409, 51410, 51411), "Howling Blast"),
                  **dict.fromkeys((49998, 49999, 45463, 49923, 49924), "Death Strike"),
                  **dict.fromkeys((55090, 55265, 55270, 55271), "Scourge Strike"),
                  **dict.fromkeys((43265, 49936, 49937, 49938), "Death and Decay"),
                  51271: "Unbreakable Armor", 42650: "Army of the Dead"}
# the old stand layout, then the Cyclone stand and the healers' step off the melee
STAND_ACTIONS = ("faction champions ball stand", "faction champions cyclone stand", "faction champions step off")
# a moving sample is the doing of the bot's last accepted move row this recent
MOVER_WINDOW_MS = 4000
# a stand target this far off the one before is a new slot, not the same one restated
SLOT_JUMP = 5.0
SPELL_NITRO = 55004
# a boost's fc.nitro note and the walk it served are the bot's nearest within this
NITRO_MOVE_MS = 1000
NITRO = "fc.nitro"
# the chase notes `focus N`, `melee N`, `contact N` or `next`; a use without a note is a walk boost
NITRO_REASONS = ("focus", "melee", "contact", "next", "walk")
# how far a boosted run got, and how close its chasers were, this long after the use
NITRO_RUN_MS = 5000
# a caster's Nova, Blink, circle teleport or fear off the melee champions on it, the spell's name
ESCAPE = "fc.escape"
SPEED_SPELLS = {2983: "Sprint", 8696: "Sprint", 11305: "Sprint", 1850: "Dash", 9821: "Dash", 33357: "Dash"}
ESCAPE_WATCH_MS = 10000
# a 2.25-reach champion's swings reach 7.7 yd, so only the Tauren two (6.075) hit a bot from past this
ESCAPE_FAR_YD = 8.0
LANDING_SPELLS = ("Blink", "Demonic Circle: Teleport")
LANDING_CLEAR = 12.0
LANDING_MOVED = 8.0
LANDING_LOOK_MS = 1000
# a bot's hop off the melee champions on it, `<chasers> melee, <nearest> yd`
KITE = "fc.kite"
# hops this close together by one bot are one kite
KITE_GAP_MS = 3000
# a kite or Nitro run should end this close to a living healer, the code's KITE_HEAL_REACH
KITE_HEAL_REACH = 30.0
# a kite's healer distance is read this long after its last hop
KITE_HEAL_AFTER_MS = 2000
# a kite whose nearest chaser still hits the bot this soon after its first hop started inside its reach
KITE_CATCH_MS = 2000
KITE_CHASE_YD = 30.0
KITE_CLOSING_COS = 0.1
TAUREN_ENTRIES = frozenset((34453, 34455))
TAUREN_REACH = 6.075
CHAMPION_REACH = 2.25
PLAYER_REACH = 1.5
STRIKE_PAST_REACHES = 4.0 / 3.0 + 2.66 + 5.0 - 2.0
WEAPON_SPECIALS = frozenset(("Mortal Strike", "Overpower", "Stormstrike", "Lava Lash", "Frost Strike",
                             "Crusader Strike", "Eviscerate", "Hemorrhage"))
# the action walking each kite hop; a re-hop it refused that issues later than this was dropped
KITE_ACTION = "faction champions kite"
KITE_WAIT_MAX_MS = 6000
# the chasers' distance after an escape or kite start, and the re-pick that should have dropped the bot
CHASE_LOOKS_MS = (2000, 6000)
DROPPED_MS = 9000
# a melee champion this close to a bot reaches it
CONTACT_YD = 8.0
# a sample's chaser damage counts up to the next sample only when that comes this soon
CHASE_STEP_MS = 1500
CHASE_ROLES = ("heal", "ranged", "melee", "tank", "human")
# a healer's opening, from the first kill target, the engage
OPENING_MS = 10000
# a bot DK's grip of a melee champion to the arena wall, keyed on the DK, the champion, `0` on a release
WALL = "fc.wall"
ARENA_CENTER = anchor("ARENA_CENTER")
WALL_MIN_OFF_CENTRE = radius("WALL_MIN_OFF_CENTRE")
# a bot grip's landing is read this long after it, a Chains of Ice on the champion counts this long after
WALL_LAND_MS = 1500
WALL_CHAIN_MS = 6000
# another raider's grip on the champion this soon before makes a bot's grip a regrip
REGRIP_MS = 8000
SPELL_CHAINS_OF_ICE = 45524
# a grip chain link's skip, `cooldown`, `gone` or `timeout`
LINK_SKIP = "fc.linkskip"
# a chased bot's hard cast broken so its kite can run, the spell's name
CAST_BREAK = "fc.castbreak"
STRANDED_KITE_MS = 1500
STRANDED_DAMAGE_MS = 2000
SHORT_HOP = ", short"
# a pull with no chased run, escape, kite, broken cast, wall grip or skipped link writes none
OPTIONAL_PROBES = frozenset((NITRO, ESCAPE, KITE, CAST_BREAK, WALL, LINK_SKIP, AOE_BREAK))
KICK = "fc.kick"
# champion channels: id -> name, every difficulty
CHANNEL_SPELLS = {**dict.fromkeys((65816, 68145, 68146, 68147), "Hellfire"),
                  **dict.fromkeys((66086, 67974, 67975, 67976), "Tranquility")}
CHANNEL_WATCH_MS = 10000
# the reader's copy of LATE_INTERRUPT_MS: a cast-time spell is kicked this close to its end
LATE_INTERRUPT_MS = 600
# champion buffs the pack purger takes: id -> name
PACK_BUFFS = {65980: "Bloodlust", 65983: "Heroism", 66011: "Avenging Wrath",
              **dict.fromkeys((66115, 68756, 68757, 68758), "Hand of Freedom")}
LUSTS = ("Bloodlust", "Heroism")
PURGE_WATCH_MS = 8000
# The raid's own area and bounce casts, top ranks: id -> name. All vetoed on champions.
OWN_SPLASH = {49938: "Death and Decay", 50842: "Pestilence", 49941: "Blood Boil", 51411: "Howling Blast",
              48819: "Consecration", 53595: "Hammer of the Righteous", 48827: "Avenger's Shield",
              53385: "Divine Storm", 1680: "Whirlwind", 47520: "Cleave", 46924: "Bladestorm",
              47502: "Thunder Clap", 48562: "Swipe (Bear)", 49048: "Multi-Shot", 58434: "Volley",
              51723: "Fan of Knives", 49271: "Chain Lightning", 42921: "Arcane Explosion", 42940: "Blizzard",
              47820: "Rain of Fire", 47836: "Seed of Corruption", 48467: "Hurricane", 53201: "Starfall",
              12328: "Sweeping Strikes", 13877: "Blade Flurry", 62078: "Swipe (Cat)", 58734: "Magma Totem",
              **dict.fromkeys((58699, 58703, 58704), "Searing Totem")}
CALL_OF_THE_ELEMENTS_SPLASH = {58734, 58699, 58703, 58704}
BREAKABLE_CC = ("Polymorph", "Fear", "Hex")
SPLASH_BREAK_MS = 700
OPENER = "fc.opener"
# The opener's instant AoE fears and Frost Nova, every rank: id -> name
OPENER_SPELLS = {5246: "Intimidating Shout", **dict.fromkeys((10890, 10888, 8124, 8122), "Psychic Scream"),
                 49203: "Hungering Cold", **dict.fromkeys((17928, 5484), "Howl of Terror"),
                 **dict.fromkeys(FROST_NOVA, "Frost Nova")}
# a trinket's trigger is a raid cast this long before it at most
TRINKET_CAUSE_MS = 1500
# What makes a champion trinket (boss_faction_champions.cpp IsCCed): a fear, stun or confuse, or a frost root
# or stun. Nature roots, Hex and the charges' roots don't.
TRINKET_POPPERS = {**{spell: name for spell, name in HOLDS.items()
                      if name not in ("Entangling Roots", "Hex", "pet Charge", "Feral Charge")},
                   2094: "Blind", **dict.fromkeys((1776, 1777, 8629, 11285, 11286, 38764), "Gouge"),
                   **dict.fromkeys((2070, 6770, 11297, 51724), "Sap"), 19503: "Scatter Shot",
                   64044: "Psychic Horror", 33395: "Freeze", 12355: "Impact"}
# the pack: champions this close to where they landed, the kill target left out
BALL_ANCHOR_RADIUS = 25.0
# a champion healer's heal reach
BALL_HEAL_REACH = 40.0
# off the landing spot by this much and not on a tank: loose on the raid
BALL_ESCAPE = 20.0
BALL_WINDOW_MS = 10000
SPELL_PVP_TRINKET = 65547

SNARES = {1715: "Hamstring", 12323: "Piercing Howl", 45524: "Chains of Ice", 2974: "Wing Clip",
          5116: "Concussive Shot",
          **dict.fromkeys((8056, 8058, 10472, 10473, 25464, 49235, 49236), "Frost Shock")}
# A free melee champion runs about 8 yd/s, one under a 50% snare 4 and an iced one less, so a step at 6+ is an
# unslowed run. A snare that holds ends the run, so a "snared" step is mostly the one the snare landed in
RUN_STEP_MS = 500
RUN_FULL_SPEED = 6.0
RUN_NEAR = 15.0
RUN_SNARE_MS = 4000
# the DK champion's Chains of Ice on the raid, a snare that roots its first 10 s, and the player Hand of Freedom
# that strips it on landing
SPELL_CHAMPION_CHAINS = 66020
SPELL_HAND_OF_FREEDOM = 1044
FREEDOM_WATCH_MS = 4000
# champion roots, stuns and slows that pinned a bot before it died: id -> name
PINS = {66020: "Chains of Ice", 65929: "Charge Stun", 1604: "Dazed", 65857: "Entangling Roots", 65792: "Frost Nova"}
DEATH_DAMAGE_MS = 10000
DEATH_PIN_MS = 12000
DEATH_KITE_MS = 5000
PEEL = "fc.peel"
CHAIN = "fc.chain"
# a pull's grips run on past its stop: the last bot DK's grip ends it, the player's comes after
CHAIN_TAIL_MS = 20000
# a pull with no fc.link: the DK tank, the bot DK, then the player
CHAIN_ORDER = ["tank", "bot DK", "human"]
# a bot DK link's post counted from 1, keyed on the DK, `0` once the chain closes
LINK = "fc.link"
# the code's MAX_LINKS: the player grips last while the bots leave a post free
CHAIN_POSTS = 3
# the bots open the next chain within this long of the kill target's death, once a grip is ready
AFTER_KILL_MS = 20000
PEEL_SPELLS = {676: "Disarm", 51722: "Dismantle", 64044: "Psychic Horror", 49576: "Death Grip",
               20066: "Repentance", 2094: "Blind", 60192: "Freezing Arrow", **dict.fromkeys(DEATH_COIL, "Death Coil"),
               **dict.fromkeys((122, 865, 6131, 10230, 27088, 42917), "Frost Nova"),
               **dict.fromkeys((339, 1062, 5195, 5196, 9852, 9853, 26989, 53308), "Entangling Roots")}
# the grip chain's Death Grip, and a Frost Nova or Freezing Arrow, which name no target, count only inside a
# peel hold
HOLD_ONLY_PEELS = ("Death Grip", "Frost Nova", "Freezing Arrow")
DISARMS = frozenset((676, 51722, 64044))
SPELL_BLADESTORM = 65947
WARRIOR_CHAMPIONS = (34475, 34453)
PEEL_DISARMS = frozenset((676, 51722))
DISARM_GATED = {34453: frozenset((65926, 68782, 68783, 68784, 65924, 65936, 65940, 65932, SPELL_BLADESTORM)),
                34455: frozenset((65970, 65974))}
HUNTER_CHAMPIONS = (34448, 34467)
RANGED_DISARM_GATED = frozenset((65883, 67977, 67978, 67979, 65871, 65866, 67983, 67984, 67985, 65880, 65868, 67988,
                                 67989, 67990, 65867, 66207, 65877))
DISARM_MS = 10000
SPELL_DEFENSIVE_STANCE = 71
SPELL_DISARM = 676
BACK_STANCES = frozenset((2457, 2458))
SWAP_DISARM_MS = 3000
DISARM_DR_STEPS = 3
DISARM_DR_RESET_MS = 15000
DISARM_EDGE_MS = 250
EXTERNALS = {**dict.fromkeys((1022, 5599, 10278), "Hand of Protection"), 33206: "Pain Suppression",
             47788: "Guardian Spirit", 6940: "Hand of Sacrifice",
             **dict.fromkeys((633, 2800, 10310, 27154, 48788), "Lay on Hands"), 64205: "Divine Sacrifice"}
EXTERNAL_WATCH_MS = 10000
SPELL_DIVINE_SACRIFICE = 64205
SPELL_DIVINE_GUARDIAN = 70940
# Divine Guardian lands on the raid with the cast, give or take a server tick
GUARDIAN_LAND_MS = 500
RAID_WIDE = {31821: "Aura Mastery", 64843: "Divine Hymn", 51052: "Anti-Magic Zone",
             **dict.fromkeys((740, 8918, 9862, 9863, 26983, 48446, 48447), "Tranquility")}
REBIRTH = frozenset((20484, 20739, 20742, 20747, 20748, 26994, 48477))
CYCLONE = "fc.cyclone"
SPELL_CYCLONE = 33786
# centre to centre, both combat reaches on top: Cyclone's 20 yd, and Wrath's 30 yd with Nature's Reach
CYCLONE_REACH = 23.0
SPELL_REACH = 33.0
# a pulled hold looks this far back for the raid Death Grip that pulled it
PULLED_GRIP_MS = 3000
DANGER = "fc.danger"
# what counts as controlling a melee champion: its CC, stuns and the three disarms
STUNS = {spell: name for spell, name in HOLDS.items() if spell not in CC_SPELLS}
# by spell name, since the healthstone's id goes with its rank
PERSONALS = frozenset(("Divine Protection", "Divine Shield", "Shamanistic Rage", "Barkskin", "Survival Instincts",
                       "Icebound Fortitude", "Anti-Magic Shell", "Vampiric Blood", "Cloak of Shadows", "Evasion",
                       "Ice Block", "Dispersion", "Enraged Regeneration", "Shield Wall", "Last Stand", "Deterrence",
                       "Pain Suppression",
                       "Healthstone", "Master Healthstone", "Fel Healthstone"))
PERSONAL_WATCH_MS = 15000
# a stone heals about this much of a bot's health, so over it most of the heal is lost
HEALTHSTONE_MAX_PCT = 70.0
HEALTHSTONES = frozenset(("Healthstone", "Master Healthstone", "Fel Healthstone"))
# a focus is this many living champions with one raid member as target
FOCUS_MIN = 4
FOCUS_COVER_LEAD_MS = 1000
# the externals, and the two immunities that drop a player from every champion's pick
FOCUS_COVER = {**EXTERNALS, 642: "Divine Shield", 45438: "Ice Block"}
FOCUS_SELF = frozenset((642, 45438))
REPICK = "fc.repick"
NEXT_FOCUS = "fc.nextfocus"
# a re-pick's new focus shows in the snapshots this long after the note
REPICK_SETTLE_MS = 1500
REPICK_PREDICT_MS = 1500
# The class taunts, the druid's and the hunter pet's Growl, and the area ones
TAUNTS = {355: "Taunt", 62124: "Hand of Reckoning", 31789: "Righteous Defense", 56222: "Dark Command",
          6795: "Growl", 694: "Mocking Blow", 1161: "Challenging Shout", 5209: "Challenging Roar",
          **dict.fromkeys((2649, 14916, 14917, 14918, 14919, 14920, 14921, 27047, 61676), "Growl (pet)")}

# the encounter's ICED_DOTS, top rank: id -> name and ms, a Balance druid's with Nature's Splendor
DOTS = {47813: ("Corruption", 18000), 47843: ("Unstable Affliction", 15000), 47864: ("Curse of Agony", 24000),
        48160: ("Vampiric Touch", 15000), 48125: ("Shadow Word: Pain", 18000), 48468: ("Insect Swarm", 14000),
        48463: ("Moonfire", 15000)}
DOT_SPECS = {("warlock", 0): "Affliction", ("warlock", 1): "Demonology", ("priest", 2): "Shadow",
             ("druid", 0): "Balance"}
# Unstable Affliction, Metamorphosis, Demonic Empowerment, Vampiric Touch, Starfire
DOT_SPEC_CASTS = {47843: "Affliction", 47241: "Demonology", 47193: "Demonology", 48160: "Shadow", 48465: "Balance"}
DOT_BROKEN_CC = frozenset(("Polymorph", "Fear", "Hex", "Entangling Roots", "Repentance", "Blind", "Freezing Arrow",
                           "Frost Nova"))
CONTROL_GROUPS = {"Warlock": "casters", "Shadow Priest": "casters", "Mage": "casters", "Balance Druid": "casters"}

BURST_SOURCE = SRC_ROOT / "Ai" / "Base" / "Strategy" / "BurstWindowStrategy.cpp"

# The recorder writes `c` as the WoW class id
CLASS_NAMES = {1: "warrior", 2: "paladin", 3: "hunter", 4: "rogue", 5: "priest", 6: "death knight",
               7: "shaman", 8: "mage", 9: "warlock", 11: "druid"}

# fc.kill and fc.switch are written in one refresh, in either order
SWITCH_SLACK_MS = 500
# a creature gone from the snapshots this long before the last one died; a stall gap runs ~2 s
GONE_SLACK_MS = 2000


@functools.lru_cache(maxsize=2)
def burst_actions(path: pathlib.Path = BURST_SOURCE) -> frozenset[str]:
    """The action names the burst gates count as cooldowns, read off `burstCooldownNames` so a new
    one shows up here without a second edit."""
    try:
        text = path.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return frozenset()
    body = re.search(r"burstCooldownNames\s*=\s*\{(.*?)\};", text, re.S)
    return frozenset(re.findall(r'"([^"]+)"', body.group(1))) if body else frozenset()


def pull_end(trace: Trace) -> int:
    ends = trace.of("end")
    if ends:
        return ends[-1]["t"]
    return trace.records[-1].get("t", 0) if trace.records else 0


def pull_start(trace: Trace) -> int:
    pulls = trace.of("pull")
    return pulls[0]["t"] if pulls else 0


def as_guid(value) -> int:
    text = str(value).strip()
    return int(text) if text.isdigit() else 0


def champions(trace: Trace) -> dict[int, int]:
    """guid -> entry for every champion the trace named, pets left out."""
    return {guid: entry for guid, entry in trace.entries.items() if entry in SPEC_OF}


def spec(trace: Trace, guid: int) -> str:
    found = SPEC_OF.get(trace.entries.get(guid))
    return found[1] if found else "-"


def lineup(trace: Trace) -> list[tuple[int, str, bool]]:
    """`(guid, spec, healer)` per champion, in kill order."""
    rows = [(SPEC_OF[entry], guid) for guid, entry in champions(trace).items()]
    return [(guid, found[1], found[2]) for found, guid in sorted(rows, key=lambda row: (row[0][0], row[1]))]


def class_name(value) -> str:
    if isinstance(value, str) and not value.isdigit():
        return value
    try:
        return CLASS_NAMES.get(int(value), str(value))
    except (TypeError, ValueError):
        return "?"


@functools.lru_cache(maxsize=4)
def classes(trace: Trace) -> dict[int, str]:
    """guid -> class name, from the header roster and from `unit` rows for anyone who joined later.
    `Trace` keeps no class, so the unit rows are read off the file again."""
    out = {}
    try:
        with trace.path.open("r", encoding="utf-8", errors="replace") as fh:
            for line in fh:
                if '"unit"' not in line:
                    continue
                try:
                    rec = json.loads(line)
                except json.JSONDecodeError:
                    continue
                if rec.get("e") == "unit" and "c" in rec:
                    out[rec["g"]] = class_name(rec["c"])
    except OSError:
        pass
    out.update((member["g"], class_name(member.get("c"))) for member in trace.header.get("roster", []))
    return out


def raid_caster(trace: Trace, guid) -> int | None:
    """The roster member behind a cast: the caster, or the owner of its pet."""
    roster = roster_guids(trace)
    if guid in roster:
        return guid
    owner = trace.owners.get(guid)
    return owner if owner in roster else None


def held_at(spans, when: int) -> int:
    """The guid a `(guid, start, stop)` span list held at a time, else 0."""
    for guid, start, stop in spans:
        if start <= when < stop:
            return guid
    return 0


def kill_spans(trace: Trace) -> list[tuple[int, int, int]]:
    """`(guid, start, stop)` per value `fc.kill` held, a cleared latch as guid 0."""
    return [(as_guid(value), start, stop) for value, start, stop in latch_spans(trace, KILL, pull_end(trace))]


def cc_holds(trace: Trace) -> dict[int, list[tuple[int, int, int]]]:
    """Per bot, `(target, start, stop)` for each `fc.cc` assignment it held."""
    out = {}
    for bot, spans in holder_spans(trace, CC, pull_end(trace)).items():
        held = [(as_guid(value), start, stop) for value, start, stop in spans if as_guid(value)]
        if held:
            out[bot] = held
    return out


def aura_spans(trace: Trace, spell: int) -> dict[int, list[tuple[int, int]]]:
    """Per target, apply to remove. An aura still up when the file ends runs to the end."""
    end = pull_end(trace)
    opened: dict[int, int] = {}
    out: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in trace.of("aura"):
        if rec.get("sp") != spell:
            continue
        guid = rec.get("d", 0)
        if rec.get("r"):
            if guid in opened:
                out[guid].append((opened.pop(guid), rec["t"]))
        elif guid not in opened:
            opened[guid] = rec["t"]
    for guid, start in opened.items():
        out[guid].append((start, end))
    return out


class Samples:
    """Snapshot rows by guid, so a view can ask for one unit over a span without rescanning."""

    def __init__(self, trace: Trace):
        self.stamps: list[int] = []
        self.rows: dict[int, tuple[list[int], list[list]]] = {}
        for snap in frames(trace):
            self.stamps.append(snap["t"])
            for row in snap.get("u", []):
                stamps, rows = self.rows.setdefault(row[0], ([], []))
                stamps.append(snap["t"])
                rows.append(row)

    def between(self, guid: int, low: int, high: int) -> list[list]:
        """Rows in `[low, high)`."""
        found = self.rows.get(guid)
        if not found:
            return []
        return found[1][bisect.bisect_left(found[0], low):bisect.bisect_left(found[0], high)]

    def first_seen(self, guid: int) -> int | None:
        found = self.rows.get(guid)
        return found[0][0] if found else None

    def last_seen(self, guid: int) -> int | None:
        found = self.rows.get(guid)
        return found[0][-1] if found else None

    def onsets(self, guid: int, column: int, value) -> list[int]:
        """Stamps where a column turned to `value`, a first sample already at it included."""
        found = self.rows.get(guid)
        if not found:
            return []
        out = []
        was = None
        for when, row in zip(*found):
            now = row[column] if len(row) > column else None
            if now == value and was != value:
                out.append(when)
            was = now
        return out


def missing_probes(trace: Trace) -> list[str]:
    """`fc.` keys the source declares and this pull never wrote, but those a pull can rightly skip; raid-wide
    `toc.` keys are not ours."""
    return [key for key, _, _ in silent_keys(emitted_keys(trace), encounter_of(trace))
            if key.startswith("fc.") and key not in OPTIONAL_PROBES]


def show_banner(trace: Trace) -> None:
    end = pull_end(trace)
    outcome = trace.of("end")[-1].get("out", "?") if trace.of("end") else "no end record"
    encounter = encounter_of(trace)
    mode = DIFFICULTY.get(trace.header.get("diff"), f"difficulty {trace.header.get('diff')}")
    print(f"{encounter}  {mode}  {outcome} at {clock(end)}  {len(combat_deaths(trace))} death(s)")

    # the probe check matches keys to the encounter, so on another boss it would pass on nothing
    if encounter != ENCOUNTER:
        print("  not a Faction Champions pull, every section below reads empty")
        return

    rows = lineup(trace)
    healers = sum(1 for _, _, healer in rows if healer)
    print(f"lineup, kill order: {healers} healer(s), {len(rows) - healers} dps")
    for guid, name, healer in rows:
        print(f"  {'healer' if healer else 'dps':6} {name:20} {trace.name(guid)}")
    pets = sorted(guid for guid, entry in trace.entries.items() if entry in CHAMPION_PETS)
    if pets:
        print(f"  pets, never picked: {', '.join(trace.name(guid) for guid in pets)}")

    gone = missing_probes(trace)
    print("all fc.* probes present" if not gone else f"probes absent from this trace: {', '.join(gone)}")


def kill_holds(trace: Trace) -> list[dict]:
    """Each span `fc.kill` held a champion, with the switch that opened it and what the raid did. `grip` is
    the raid Death Grip on it in the PULLED_GRIP_MS before the hold, `(by, t)`, or None."""
    samples = Samples(trace)
    raid_grips = grips(trace)
    last = samples.stamps[-1] if samples.stamps else pull_end(trace)
    switches = sorted((rec["t"], str(rec.get("txt", ""))) for rec in notes(trace, SWITCH))
    roster = roster_guids(trace)
    # the latch steers bots only, so healers and humans stay out of the share
    focus = {guid for guid in roster if trace.role(guid) != "heal" and guid not in trace.humans}
    snaps = frames(trace)
    end = pull_end(trace)
    # a kill leaves the last hold open to the end, and that champion's dead either way
    killed = bool(trace.of("end")) and trace.of("end")[-1].get("out") == "kill"

    out = []
    for guid, start, stop in kill_spans(trace):
        if not guid:
            continue
        near = [(abs(when - start), reason) for when, reason in switches
                if abs(when - start) <= SWITCH_SLACK_MS]
        rows = samples.between(guid, start, stop)
        gone = samples.last_seen(guid)

        on = total = 0
        for snap in snaps:
            if not start <= snap["t"] < stop:
                continue
            for row in snap.get("u", []):
                if row[0] in focus and len(row) > 7 and row[5] > 0:
                    total += 1
                    on += row[7] == guid

        pulls = [(grip["by"], grip["t"]) for grip in raid_grips
                 if grip["target"] == guid and start - PULLED_GRIP_MS <= grip["t"] <= start + SWITCH_SLACK_MS]
        out.append({
            "grip": pulls[-1] if pulls else None,
            "guid": guid,
            "start": start,
            "stop": stop,
            "reason": min(near)[1] if near else None,
            "hp_start": rows[0][5] if rows else None,
            "hp_end": rows[-1][5] if rows else None,
            "died": (killed and stop >= end)
                    or (gone is not None and gone + GONE_SLACK_MS < last and gone <= stop + GONE_SLACK_MS),
            "share": on / total if total else None,
        })
    return out


def healer_off_latch(trace: Trace) -> list[tuple[int, int]]:
    """`(start, stop)` spans, by snapshot, where a champion healer lived while `fc.kill` held a non-healer."""
    healers = {guid for guid, _, healer in lineup(trace) if healer}
    if not healers:
        return []
    spans = kill_spans(trace)
    snaps = [snap for snap in frames(trace) if snap["t"] >= 0]
    out: list[tuple[int, int]] = []
    for snap, after in zip(snaps, snaps[1:]):
        alive = any(row[0] in healers and row[5] > 0 for row in snap.get("u", []))
        kill = held_at(spans, snap["t"])
        if not alive or not kill or kill in healers:
            continue
        if out and out[-1][1] == snap["t"]:
            out[-1] = (out[-1][0], after["t"])
        else:
            out.append((snap["t"], after["t"]))
    return out


def pulled_grip(trace: Trace, hold: dict) -> str:
    if not hold["grip"]:
        return "  no grip"
    by, when = hold["grip"]
    return f"  grip by {trace.name(by)} at {clock(when)}"


def show_kill(trace: Trace) -> None:
    print("KILL TARGET")
    holds = kill_holds(trace)
    if not holds:
        print("  fc.kill never held a champion")
        return

    print(f"  {'at':>9} {'length':>7} {'target':20} {'spec':20} {'why':7} {'hp start>end':>13}"
          f" {'died':>5} {'on it':>6}")
    for hold in holds:
        hp = ("-" if hold["hp_start"] is None
              else f"{hold['hp_start']:.0f} > {hold['hp_end']:.0f}")
        share = "-" if hold["share"] is None else f"{hold['share'] * 100:.0f}%"
        print(f"  {clock(hold['start']):>9} {(hold['stop'] - hold['start']) / 1000:6.1f}s"
              f" {trace.name(hold['guid'])[:20]:20} {spec(trace, hold['guid'])[:20]:20}"
              f" {hold['reason'] or 'carried':7} {hp:>13} {'yes' if hold['died'] else '-':>5} {share:>6}"
              + (pulled_grip(trace, hold) if hold["reason"] == "pulled" else ""))

    reasons = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, SWITCH))
    ordered = ([reason for reason in SWITCH_REASONS if reasons[reason]]
               + sorted(reason for reason in reasons if reason not in SWITCH_REASONS))
    print("\n  fc.switch: " + (", ".join(f"{reason} {reasons[reason]}" for reason in ordered) or "none"))
    off = healer_off_latch(trace)
    if off:
        longest = max(off, key=lambda span: span[1] - span[0])
        print(f"  a champion healer alive with a non-healer on fc.kill: {sum(b - a for a, b in off) / 1000:.1f}s"
              f" in {len(off)} span(s), longest {(longest[1] - longest[0]) / 1000:.1f}s from {clock(longest[0])}")
    else:
        print("  a champion healer alive with a non-healer on fc.kill: never")
    print("  on it is the share of non-healer bot samples whose target was the kill target; why dead"
          " includes the target leaving combat; died is the champion leaving the snapshots mid-fight,"
          " or the hold still open at a kill; a pulled hold names the raid Death Grip on it in the"
          f" {PULLED_GRIP_MS // 1000} s before")


def cc_aura_onsets(trace: Trace) -> dict[int, list[tuple[int, int]]]:
    """Per champion, `(t, spell)` each time `fc.ccaura` turned to a spell."""
    return {guid: [(start, as_guid(value)) for value, start, _ in spans if as_guid(value)]
            for guid, spans in holder_spans(trace, CC_AURA).items()}


def cc_aura_held(trace: Trace) -> dict[int, collections.Counter]:
    """Per champion, ms `fc.ccaura` held each spell. One still held at the end runs to it."""
    out = {}
    for guid, spans in holder_spans(trace, CC_AURA, pull_end(trace)).items():
        held = collections.Counter()
        for value, start, stop in spans:
            if as_guid(value):
                held[as_guid(value)] += stop - start
        if held:
            out[guid] = held
    return out


def fear_uptime(trace: Trace) -> dict[int, tuple[int, int]]:
    """Per champion, `(feared, samples)` over its snapshot samples from the pull while alive."""
    targets = champions(trace)
    start = pull_start(trace)
    out: dict[int, list[int]] = {}
    for snap in frames(trace):
        if snap["t"] < start:
            continue
        for row in snap.get("u", []):
            if row[0] in targets and row[5] > 0:
                counts = out.setdefault(row[0], [0, 0])
                counts[0] += len(row) > MOVEGEN_COLUMN and row[MOVEGEN_COLUMN] == FLEEING
                counts[1] += 1
    return {guid: (feared, total) for guid, (feared, total) in out.items()}


def targeted_share(trace: Trace) -> dict[int, tuple[int, int]]:
    """Per champion, `(targeted, samples)` over its live samples from the pull: targeted is a sample where a
    living raid member or raid pet had it as target, which rules out Polymorph, Fear and Hex."""
    targets = champions(trace)
    start = pull_start(trace)
    raid: dict[int, bool] = {}
    out: dict[int, list[int]] = {}
    for snap in frames(trace):
        if snap["t"] < start:
            continue
        rows = snap.get("u", [])
        aimed = set()
        for row in rows:
            if row[0] in targets or len(row) <= 7 or row[5] <= 0:
                continue
            if row[0] not in raid:
                raid[row[0]] = raid_caster(trace, row[0]) is not None
            if raid[row[0]]:
                aimed.add(row[7])
        for row in rows:
            if row[0] in targets and row[5] > 0:
                counts = out.setdefault(row[0], [0, 0])
                counts[0] += row[0] in aimed
                counts[1] += 1
    return {guid: (on, total) for guid, (on, total) in out.items()}


def cc_casts(trace: Trace) -> dict[int, dict]:
    """Per roster caster, its CC casts on champions, where they went against the assignment, and
    `landed`, spell name to casts landed, None where the trace can't say. A cast lands when, within
    its cast time plus LAND_SLACK_MS, its target turned to fleeing (Fear) or `fc.ccaura` on it turned
    to that spell (Cyclone, Polymorph); each such turn goes to the first cast whose window holds it."""
    targets = champions(trace)
    holds = cc_holds(trace)
    kill = kill_spans(trace)
    roster = roster_guids(trace)
    samples = Samples(trace)
    fears = {guid: samples.onsets(guid, MOVEGEN_COLUMN, FLEEING) for guid in targets}
    auras = cc_aura_onsets(trace)
    has_aura = bool(notes(trace, CC_AURA))
    claimed: set[tuple[str, int, int]] = set()
    out: dict[int, dict] = {}
    for rec in trace.of("cast"):
        caster, target = rec.get("s"), rec.get("tgt")
        if rec.get("tr") or rec.get("sp") not in CC_SPELLS or target not in targets or caster not in roster:
            continue
        name = CC_SPELLS[rec["sp"]]
        row = out.setdefault(caster, {"casts": 0, "assigned": 0, "kill": 0, "spells": collections.Counter(),
                                      "landed": {}})
        row["casts"] += 1
        row["assigned"] += held_at(holds.get(caster, []), rec["t"]) == target
        row["kill"] += held_at(kill, rec["t"]) == target
        row["spells"][name] += 1

        if name == FEAR:
            kind, turns = "fear", fears[target]
        elif has_aura and name in ON_CC_AURA:
            kind, turns = "aura", [when for when, spell in auras.get(target, []) if spell == rec["sp"]]
        else:
            row["landed"][name] = None
            continue
        high = rec["t"] + (rec.get("ct") or 0) + LAND_SLACK_MS
        turn = next((when for when in turns if rec["t"] <= when <= high and (kind, target, when) not in claimed),
                    None)
        if turn is not None:
            claimed.add((kind, target, turn))
        row["landed"][name] = row["landed"].get(name, 0) + (turn is not None)
    return out


def cc_duties(trace: Trace) -> dict[int, dict]:
    """Per bot, its `fc.cc` holds: `duties`, `cast` (those its own CC cast on the champion went out in),
    `spells` (a Counter of the first such cast's spell per hold) and `median` hold length in ms."""
    casts = [(rec["t"], rec.get("s"), rec.get("tgt"), CC_SPELLS[rec["sp"]]) for rec in trace.of("cast")
             if rec.get("sp") in CC_SPELLS and not rec.get("tr")]
    out = {}
    for bot, spans in cc_holds(trace).items():
        row = {"duties": len(spans), "cast": 0, "spells": collections.Counter(),
               "median": statistics.median(stop - start for _, start, stop in spans)}
        for target, start, stop in spans:
            names = [name for when, by, aim, name in casts if by == bot and aim == target and start <= when <= stop]
            if names:
                row["cast"] += 1
                row["spells"][names[0]] += 1
        out[bot] = row
    return out


def cc_pace(trace: Trace, rows: dict[int, dict] | None = None) -> tuple[int, float]:
    """`(landed, seconds)` from the pull to the end, the casts whose landing can't be read left out."""
    rows = cc_casts(trace) if rows is None else rows
    landed = sum(count for row in rows.values() for count in row["landed"].values() if count is not None)
    return landed, (pull_end(trace) - pull_start(trace)) / 1000


def own_breaks(trace: Trace) -> dict[int, collections.Counter]:
    """Per roster caster, `holds`, the `fc.ccaura` spans of a CC it put on a champion, and `broken`, those
    that ended within 400 ms of its next cast of that spell landing on another champion and over 1 s short
    of its longest hold of that spell, which is the spell's run with the diminishing returns it met."""
    targets = champions(trace)
    roster = roster_guids(trace)
    lands = [(rec["t"] + (rec.get("ct") or 0), rec["s"], rec["sp"], rec["tgt"]) for rec in trace.of("cast")
             if not rec.get("tr") and rec.get("sp") in CC_SPELLS and rec.get("tgt") in targets
             and rec.get("s") in roster]
    holds = []
    for guid, spans in holder_spans(trace, CC_AURA, pull_end(trace)).items():
        for value, start, stop in spans:
            spell = as_guid(value)
            put = [land for land in lands if land[3] == guid and land[2] == spell
                   and start - LAND_SLACK_MS <= land[0] <= start + OWN_LAND_MS]
            if not put:
                continue
            caster = put[-1][1]
            near = any(land[1] == caster and land[2] == spell and land[3] != guid
                       and abs(land[0] - stop) <= OWN_BREAK_MS for land in lands)
            holds.append((caster, spell, stop - start, near))
    longest: dict[tuple[int, int], int] = {}
    for caster, spell, length, _ in holds:
        longest[(caster, spell)] = max(longest.get((caster, spell), 0), length)
    out: dict[int, collections.Counter] = collections.defaultdict(collections.Counter)
    for caster, spell, length, near in holds:
        out[caster]["holds"] += 1
        out[caster]["broken"] += near and length < longest[(caster, spell)] - OWN_BREAK_SHORT_MS
    return dict(out)


def cc_spell_name(trace: Trace, spell: int) -> str:
    return f"{CC_SPELLS[spell]} {spell}" if spell in CC_SPELLS else trace.spell(spell)


def cat_casters(trace: Trace) -> list[dict]:
    cats = {member["g"] for member in trace.header.get("roster", [])
            if member.get("r") == "melee" and class_name(member.get("c")) == "druid"}
    rows = {bot: {"bot": bot, "cyclones": 0, "roots": 0, "samples": 0, "out": 0, "longest": None, "mana": None}
            for bot in cats}
    if not rows:
        return []
    targets = champions(trace)
    for rec in trace.of("cast"):
        row = rows.get(rec.get("s"))
        if row is None or rec.get("tr") or rec.get("tgt") not in targets:
            continue
        name = CC_SPELLS.get(rec.get("sp"))
        row["cyclones"] += name == "Cyclone"
        row["roots"] += name == "Entangling Roots"
    start = pull_start(trace)
    since: dict[int, int] = {}
    for snap in frames(trace):
        if snap["t"] < start:
            continue
        live = {unit[0]: unit for unit in live_rows(snap, cats) if len(unit) > POWER_TYPE_COLUMN}
        for bot in cats - live.keys():
            since.pop(bot, None)
        for bot, unit in live.items():
            row = rows[bot]
            row["samples"] += 1
            row["mana"] = unit[MANA_COLUMN] if row["mana"] is None else min(row["mana"], unit[MANA_COLUMN])
            if unit[POWER_TYPE_COLUMN] == POWER_ENERGY:
                since.pop(bot, None)
                continue
            row["out"] += 1
            row["longest"] = max(row["longest"] or 0, snap["t"] - since.setdefault(bot, snap["t"]))
    return [rows[bot] for bot in sorted(rows)]


def show_cc(trace: Trace) -> None:
    print("CC")
    duties = cc_duties(trace)
    klass = classes(trace)
    if duties:
        print(f"  {'fc.cc holder':14} {'class':8} {'duties':>6} {'cast':>5} {'median':>7}  first cast per duty")
        for bot in sorted(duties, key=trace.name):
            row = duties[bot]
            spells = ", ".join(f"{name} {count}" for name, count in row["spells"].most_common()) or "-"
            print(f"  {trace.name(bot)[:14]:14} {klass.get(bot, '?'):8} {row['duties']:6} {row['cast']:5}"
                  f" {row['median'] / 1000:6.1f}s  {spells}")
    else:
        print("  fc.cc never gave anyone a duty")

    held = cc_aura_held(trace)
    uptime = fear_uptime(trace)
    aimed = targeted_share(trace)
    has_aura = bool(notes(trace, CC_AURA))
    shown = [(guid, name) for guid, name, _ in lineup(trace) if guid in held or guid in uptime]
    if shown:
        print(f"\n  {'on the champion':20} {'spec':20} {'feared':>15} {'targeted':>8}  fc.ccaura held")
        for guid, name in shown:
            feared, total = uptime.get(guid, (0, 0))
            share = f"{feared * 100.0 / total:.1f}% of {total}" if total else "-"
            on, seen = aimed.get(guid, (0, 0))
            targeted = f"{on * 100.0 / seen:.0f}%" if seen else "-"
            spells = (", ".join(f"{cc_spell_name(trace, spell)} {ms / 1000:.1f}s"
                                for spell, ms in held[guid].most_common()) if guid in held
                      else "-" if has_aura else "n/a")
            print(f"  {trace.name(guid)[:20]:20} {name[:20]:20} {share:>15} {targeted:>8}  {spells}")

    rows = cc_casts(trace)
    if not rows:
        print("  no Polymorph, Fear, Cyclone, Banish or Entangling Roots cast on a champion")
        return
    print(f"\n  {'bot':14} {'class':8} {'casts':>5} {'landed':>6} {'on assigned':>12} {'on kill':>8}  spells")
    for bot in sorted(rows, key=trace.name):
        row = rows[bot]
        known = [count for count in row["landed"].values() if count is not None]
        landed = str(sum(known)) if len(known) == len(row["landed"]) else "n/a"
        spells = ", ".join(
            f"{name} {count} ({'landed n/a' if row['landed'][name] is None else str(row['landed'][name]) + ' landed'})"
            for name, count in row["spells"].most_common())
        print(f"  {trace.name(bot)[:14]:14} {klass.get(bot, '?'):8} {row['casts']:5} {landed:>6}"
              f" {row['assigned'] * 100.0 / row['casts']:11.0f}% {row['kill']:8}  {spells}")
    landed, seconds = cc_pace(trace, rows)
    rate = landed * CC_PACE_MS / 1000 / seconds if seconds > 0 else 0.0
    print(f"  landed per 10 s: {rate:.2f} ({landed} in {seconds:.0f} s)")
    for row in cat_casters(trace):
        shape = "no live sample with a power type"
        if row["samples"]:
            shape = (f"out of Cat Form {row['out'] * 100 / row['samples']:.0f}% of {row['samples']} live samples,"
                     f" longest {(row['longest'] or 0) / 1000:.1f} s; lowest mana {row['mana']:.0f}%")
        print(f"  melee druid {trace.name(row['bot'])}: Cyclone {row['cyclones']}, Entangling Roots {row['roots']}"
              f" on champions; {shape}")
    breaks = own_breaks(trace)
    print("  ended by its caster's next one elsewhere: "
          + (", ".join(f"{trace.name(bot)} {count['broken']} of {count['holds']}"
                       for bot, count in sorted(breaks.items(), key=lambda item: trace.name(item[0])))
             or "no CC held to read"))
    hits = splash_hits(trace)
    print(f"  raid hits on a champion our {', '.join(BREAKABLE_CC)} held (ended within"
          f" {SPLASH_BREAK_MS / 1000:.1f} s): "
          + (", ".join(f"{name} {count} ({broke})"
                       for name, (count, broke) in sorted(hits.items(), key=lambda item: (-item[1][0], item[0])))
             or "none"))
    print(f"  feared is the share of the champion's live samples from the pull at moveGen {FLEEING}, fleeing;"
          f" targeted the share with a living raid member or pet targeting it, where Polymorph, Fear and Hex"
          f" wait;"
          f" a cast landed when, inside its cast time + {LAND_SLACK_MS / 1000:.0f} s, its target turned to"
          f" fleeing (Fear) or {CC_AURA} on it to that spell (Cyclone, Polymorph, Banish), n/a without"
          f" {CC_AURA} and for Roots; a CC broken between two samples never shows, so landed is a lower bound;"
          f" a raid hit is a cast row of a raid member or its summon naming a champion while our breakable CC"
          f" held it, which only some spells and procs write (a Starfall star, Deep Wounds, a totem's Attack), so"
          f" it too is a lower bound")


def heal_rows(trace: Trace) -> list[dict]:
    """Every champion cast-time heal, and the first roster or pet interrupt aimed at its caster
    inside the cast."""
    targets = champions(trace)
    kill = kill_spans(trace)
    interrupts = [(rec["t"], rec.get("tgt"), raid_caster(trace, rec.get("s")))
                  for rec in trace.of("cast") if rec.get("sp") in INTERRUPTS]
    interrupts = [row for row in interrupts if row[2] is not None]

    out = []
    for rec in trace.of("cast"):
        caster = rec.get("s")
        if rec.get("tr") or rec.get("sp") not in HEALS or caster not in targets:
            continue
        start = rec["t"]
        name, ms = HEALS[rec["sp"]]
        window = rec.get("ct") or ms
        hit = next(((when, who) for when, tgt, who in interrupts if tgt == caster and start <= when <= start + window),
                   (None, None))
        out.append({"t": start, "caster": caster, "spell": rec["sp"], "name": name, "window": window,
                    "kill": held_at(kill, start) == caster, "by": hit[1], "at": hit[0]})
    return out


def channel_rows(trace: Trace) -> list[dict]:
    """Every champion Hellfire and Tranquility: `t`, `caster`, `name`, and the first raid or pet interrupt
    aimed at the caster within 10 s (`by`, `after` ms), None without one."""
    targets = champions(trace)
    interrupts = [(rec["t"], rec.get("tgt"), raid_caster(trace, rec.get("s")))
                  for rec in trace.of("cast") if rec.get("sp") in INTERRUPTS]
    out = []
    for rec in trace.of("cast"):
        if rec.get("tr") or rec.get("sp") not in CHANNEL_SPELLS or rec.get("s") not in targets:
            continue
        start = rec["t"]
        hit = next(((when, who) for when, tgt, who in interrupts
                    if who is not None and tgt == rec["s"] and start <= when <= start + CHANNEL_WATCH_MS), None)
        out.append({"t": start, "caster": rec["s"], "name": CHANNEL_SPELLS[rec["sp"]],
                    "by": hit[1] if hit else None, "after": hit[0] - start if hit else None})
    return out


def show_heals(trace: Trace) -> None:
    print("HEALS")
    rows = heal_rows(trace)
    if not rows:
        print("  no champion cast-time heal started")
        return

    followed = [row for row in rows if row["by"] is not None]
    print(f"  {len(rows)} cast-time heal(s) started, {len(followed)} followed by an interrupt inside the cast")
    for label, kill in (("the kill target", True), ("another champion", False)):
        part = [row for row in rows if row["kill"] == kill]
        print(f"  on {label}: {sum(1 for row in part if row['by'] is not None)} of {len(part)} followed")

    klass = classes(trace)
    by_class = collections.Counter(klass.get(row["by"], "?") for row in followed)
    if by_class:
        print("  first interrupter by class: " + ", ".join(f"{name} {count}" for name, count in by_class.most_common()))

    per_spell: dict[str, list[int]] = collections.defaultdict(lambda: [0, 0])
    for row in rows:
        entry = per_spell[row["name"]]
        entry[0] += 1
        entry[1] += row["by"] is not None
    print("  " + ", ".join(f"{name} {started} ({stopped} followed)"
                           for name, (started, stopped) in sorted(per_spell.items())))

    timed = [row for row in rows if row["by"] is not None and row["name"] not in CHANNEL_SPELLS.values()]
    if timed:
        gone = [(row["at"] - row["t"]) / row["window"] for row in timed]
        late = sum(1 for row in timed if row["t"] + row["window"] - row["at"] <= LATE_INTERRUPT_MS)
        print(f"  cast-time heals kicked {statistics.median(gone) * 100:.0f}% into the cast (median),"
              f" {late} of {len(timed)} in the last {LATE_INTERRUPT_MS} ms")

    channels = channel_rows(trace)
    if channels:
        print("  channels: " + ", ".join(
            f"{row['name']} {clock(row['t'])} {trace.name(row['caster'])} "
            + ("no interrupt" if row["by"] is None else f"+{row['after'] / 1000:.1f}s by {trace.name(row['by'])}")
            for row in channels))
    print(f"  {COUNTERSPELL_ACTION}: {ok_rows(trace, COUNTERSPELL_ACTION)} OK row(s); {KICK} holds:"
          f" {len(duty_holds(trace, KICK))}")
    print("  a cast row is a start and nothing records a kick landing, so started bounds heals landed"
          " and followed bounds heals stopped")


def burst_rows(trace: Trace) -> tuple[dict | None, dict[int, tuple[int, str]], collections.Counter]:
    """The first raid lust from the pull, each bot's first burst cooldown, and the burst vetoes."""
    start = pull_start(trace)
    roster = roster_guids(trace)
    lust = next((rec for rec in trace.of("cast")
                 if rec.get("sp") in LUST_SPELLS and rec.get("s") in roster and not rec.get("tr")
                 and rec["t"] >= start), None)

    names = burst_actions()
    first: dict[int, tuple[int, str]] = {}
    for rec in trace.of("act"):
        if rec.get("vd") == "OK" and rec.get("a") in names and rec["t"] >= start:
            first.setdefault(rec["g"], (rec["t"], rec["a"]))

    vetoes = collections.Counter((rec.get("m"), rec.get("a")) for rec in trace.of("veto")
                                 if rec.get("m") in BURST_VETOES)
    return lust, first, vetoes


def lust_carriers(trace: Trace) -> list[dict]:
    """Each roster member who carried Exhaustion or Sated into the pull, in removal order: `member`,
    `spell`, `t` it came off, `left` ms at the removal (0 expired, else cleared by a death)."""
    roster = roster_guids(trace)
    start = pull_start(trace)
    rows = [rec for rec in trace.of("aura") if rec.get("sp") in LUST_DEBUFFS and rec.get("d") in roster]
    first: dict[int, int] = {}
    for index, rec in enumerate(rows):
        first.setdefault(rec["d"], index)

    out = []
    for member, index in first.items():
        rec = rows[index]
        if not rec.get("r") or rec["t"] < start:
            continue
        fresh = False
        for later in rows[index + 1:]:
            if later["t"] - rec["t"] > REAPPLY_MS:
                break
            fresh = fresh or (later["d"] == member and later["sp"] == rec["sp"] and not later.get("r"))
        if not fresh:
            out.append({"member": member, "spell": rec["sp"], "t": rec["t"], "left": rec.get("dur") or 0})
    return sorted(out, key=lambda row: (row["t"], row["member"]))


def show_burst(trace: Trace) -> None:
    print("BURST")
    start = pull_start(trace)
    lust, first, vetoes = burst_rows(trace)
    if lust:
        print(f"  lust: {trace.spell(lust['sp'])} by {trace.name(lust.get('s'))} at {clock(lust['t'])}"
              f" ({(lust['t'] - start) / 1000:+.1f} s from the pull)")
    else:
        print("  no raid lust cast")

    carried = lust_carriers(trace)
    if carried:
        expired = [row["t"] for row in carried if not row["left"]]
        last = f"the last expired at {clock(max(expired))}" if expired else "none expired"
        print(f"  Exhaustion or Sated carried into the pull: {len(carried)} of {len(roster_guids(trace))}, {last}")
        for row in carried:
            how = "expired" if not row["left"] else f"cleared, {row['left'] / 1000:.0f} s left"
            print(f"    {trace.name(row['member'])[:14]:14} {LUST_DEBUFFS[row['spell']]:10}"
                  f" {clock(row['t']):>9}  {how}")
    else:
        print("  nobody carried Exhaustion or Sated into the pull")

    klass = classes(trace)
    if first:
        print("  first burst cooldown per bot:")
        for guid, (when, action) in sorted(first.items(), key=lambda item: item[1][0]):
            print(f"    {trace.name(guid)[:14]:14} {klass.get(guid, '?'):8} {action:22} {clock(when):>9}"
                  f" ({(when - start) / 1000:+.1f} s)")
    else:
        print("  no bot ran a burst cooldown")
    never = sorted(trace.name(guid) for guid in roster_guids(trace)
                   if guid not in first and guid not in trace.humans)
    if first and never:
        print(f"  never: {', '.join(never)}")

    if vetoes:
        print("  burst vetoes (rows):")
        for (multiplier, action), count in sorted(vetoes.items(), key=lambda item: (-item[1], item[0])):
            print(f"    {count:5}  {multiplier} -> {action}")
    else:
        print(f"  no {HOLD_BURST} or {TOC_BURST} veto")


def fear_rows(trace: Trace) -> tuple[dict[int, dict], dict[int, collections.Counter]]:
    """Per fear, how many landed on the raid and how long they held; per ward spell, casts by bot."""
    roster = roster_guids(trace)
    fears = {}
    for spell in FEARS:
        spans = [span for guid, found in aura_spans(trace, spell).items() if guid in roster for span in found]
        fears[spell] = {"count": len(spans), "held": sum(stop - start for start, stop in spans)}

    wards: dict[int, collections.Counter] = {spell: collections.Counter() for spell in WARDS}
    for rec in trace.of("cast"):
        if rec.get("sp") in wards and rec.get("s") in roster and not rec.get("tr"):
            wards[rec["sp"]][rec["s"]] += 1
    return fears, wards


def show_fear(trace: Trace) -> None:
    print("FEARS")
    fears, wards = fear_rows(trace)
    for spell, name in FEARS.items():
        row = fears[spell]
        if row["count"]:
            print(f"  {name} {spell}: {row['count']} on the raid, {row['held'] / 1000:.1f} s held")
        else:
            print(f"  {name} {spell}: none on the raid")
    for spell, casts in wards.items():
        who = ", ".join(f"{trace.name(guid)} {count}" for guid, count in casts.most_common())
        print(f"  {WARDS[spell]} {spell}: {who or 'never cast'}")
    print(f"  {ANTI_FEAR_ACTION}: {ok_rows(trace, ANTI_FEAR_ACTION)} OK row(s)")


def ok_rows(trace: Trace, action: str) -> int:
    return sum(1 for rec in trace.of("act") if rec.get("a") == action and rec.get("vd") == "OK")


def cc_auras(trace: Trace) -> list[dict]:
    """Every counted CC on a roster member, in apply order: `member`, `spell`, `start`, `stop`, `left`
    (ms left at the removal, None when unknown or still up at the end), and the first raid dispel cast
    on the member inside it that can remove its type (`at`, `by`), else None."""
    roster = roster_guids(trace)
    end = pull_end(trace)
    opened: dict[tuple[int, int], int] = {}
    spans = []
    for rec in trace.of("aura"):
        spell, member = rec.get("sp"), rec.get("d", 0)
        if spell not in COUNTED_CC or member not in roster:
            continue
        if spell in HEALER_ONLY_CC and trace.role(member) != "heal":
            continue
        if rec.get("r"):
            if (member, spell) in opened:
                spans.append((opened.pop((member, spell)), member, spell, rec["t"], rec.get("dur")))
        elif (member, spell) not in opened:
            opened[(member, spell)] = rec["t"]
    spans += [(start, member, spell, end, None) for (member, spell), start in opened.items()]

    dispels = [(rec["t"], rec.get("tgt"), rec.get("s"), FRIENDLY_DISPELS[rec["sp"]]) for rec in trace.of("cast")
               if rec.get("sp") in FRIENDLY_DISPELS and rec.get("s") in roster and not rec.get("tr")]
    out = []
    for start, member, spell, stop, left in sorted(spans):
        kind = COUNTED_CC[spell][1]
        # an instant dispel and the removal it causes share a stamp
        first = next(((when, who) for when, target, who, removes in dispels
                      if target == member and start <= when <= stop and kind in removes), (None, None))
        out.append({"member": member, "spell": spell, "start": start, "stop": stop, "left": left,
                    "at": first[0], "by": first[1]})
    return out


def mass_dispels_under_cc(trace: Trace, auras: list[dict] | None = None) -> tuple[int, int]:
    """Raid Mass Dispel casts started while a counted CC held anyone on the roster, and how many of
    those started inside a champion shield's duration, where the shield duty is the likelier cause."""
    auras = cc_auras(trace) if auras is None else auras
    roster = roster_guids(trace)
    shields = [(row["t"], row["t"] + SHIELDS[row["spell"]][1]) for row in shield_rows(trace)]
    starts = [rec["t"] for rec in trace.of("cast")
              if rec.get("sp") == SPELL_MASS_DISPEL and rec.get("s") in roster and not rec.get("tr")
              and any(aura["start"] <= rec["t"] <= aura["stop"] for aura in auras)]
    inside = sum(1 for when in starts if any(start <= when < stop for start, stop in shields))
    return len(starts), inside


def backlashes(trace: Trace) -> list[tuple[int, int]]:
    """`(t, member)` per Unstable Affliction backlash landing on the roster."""
    roster = roster_guids(trace)
    return sorted((start, guid) for spell in UA_BACKLASH for guid, spans in aura_spans(trace, spell).items()
                  if guid in roster for start, _ in spans)


def show_dispel(trace: Trace) -> None:
    print("DISPEL")
    auras = cc_auras(trace)
    if not auras:
        print("  no counted CC on the raid")
    else:
        print(f"  {'counted CC on the raid':26} {'auras':>5} {'held':>7} {'removed early':>14} {'drew a dispel':>14}")
        for spell in sorted({aura["spell"] for aura in auras}):
            part = [aura for aura in auras if aura["spell"] == spell]
            held = sum(aura["stop"] - aura["start"] for aura in part) / 1000
            early = sum(1 for aura in part if aura["left"] is not None and aura["left"] > EARLY_MS)
            drew = sum(1 for aura in part if aura["at"] is not None)
            print(f"  {COUNTED_CC[spell][0] + ' ' + str(spell):26} {len(part):5} {held:6.1f}s {early:14} {drew:14}")

        klass = classes(trace)
        latency: dict[str, list[int]] = collections.defaultdict(list)
        for aura in auras:
            if aura["at"] is not None:
                latency[klass.get(aura["by"], "?")].append(aura["at"] - aura["start"])
        if latency:
            print("  first dispel cast inside each, by class: " + ", ".join(
                f"{name} {len(waits)} (median {statistics.median(waits) / 1000:.1f} s, max {max(waits) / 1000:.1f} s)"
                for name, waits in sorted(latency.items(), key=lambda item: -len(item[1]))))
        else:
            print("  no dispel cast on a raider under counted CC")

    under_cc, in_shield = mass_dispels_under_cc(trace, auras)
    print(f"  Mass Dispel: {under_cc} cast(s) while counted CC held a raider, {in_shield} of them inside a"
          " champion shield window, none counted above since a point cast names nobody")
    hits = backlashes(trace)
    who = collections.Counter(trace.name(guid) for _, guid in hits)
    print(f"  Unstable Affliction backlash on the raid: {len(hits)}"
          + (f" ({', '.join(f'{name} {count}' for name, count in who.most_common())})" if hits else ""))
    print(f"  {DISPEL_CC_ACTION}: {ok_rows(trace, DISPEL_CC_ACTION)} OK row(s)")
    print(f"  removed early is a removal with over {EARLY_MS} ms left: dispelled, broken by damage, or"
          " its holder died")


def purge_rows(trace: Trace) -> list[dict]:
    """Every raid or pet offensive dispel cast on a champion: `t`, `by` (the pet's owner for a pet),
    `spell`, and whether the target held `fc.kill` then."""
    targets = champions(trace)
    kill = kill_spans(trace)
    out = []
    for rec in trace.of("cast"):
        target = rec.get("tgt")
        if rec.get("tr") or rec.get("sp") not in OFFENSIVE_DISPELS or target not in targets:
            continue
        by = raid_caster(trace, rec.get("s"))
        if by is None:
            continue
        out.append({"t": rec["t"], "by": by, "spell": rec["sp"], "kill": held_at(kill, rec["t"]) == target})
    return out


def show_purge(trace: Trace) -> None:
    print("PURGE")
    rows = purge_rows(trace)
    if not rows:
        print("  no offensive dispel cast on a champion")
    else:
        on_kill = sum(1 for row in rows if row["kill"])
        print(f"  {len(rows)} offensive dispel(s) on champions, {on_kill} on the kill target")
        klass = classes(trace)
        counts = collections.Counter((row["spell"], klass.get(row["by"], "?"), row["kill"]) for row in rows)
        print(f"    {'spell':26} {'class':8} {'kill':>5} {'other':>6}")
        for spell, name in sorted({(spell, name) for spell, name, _ in counts}):
            print(f"    {OFFENSIVE_DISPELS[spell] + ' ' + str(spell):26} {name:8}"
                  f" {counts[(spell, name, True)]:5} {counts[(spell, name, False)]:6}")
    buffs = pack_buff_rows(trace)
    if buffs:
        print("  champion buffs: " + ", ".join(
            f"{row['name']} {clock(row['t'])} {trace.name(row['target'])} "
            + ("not purged" if row["purged"] is None else f"purged +{(row['purged'] - row['t']) / 1000:.1f}s")
            for row in buffs))
    print(f"  {PURGE_ACTION}: {ok_rows(trace, PURGE_ACTION)} OK row(s)")
    print("  class is the caster's, the owner's for a pet; a champion buff counts purged by a raid offensive"
          f" dispel on it within {PURGE_WATCH_MS // 1000} s, on any champion for a lust")


def pack_buff_rows(trace: Trace) -> list[dict]:
    """Every champion Bloodlust, Heroism, Avenging Wrath and Hand of Freedom: `t`, `caster`, `target` (the
    caster for a self cast), `name`, and `purged`, the first raid offensive dispel after it within 8 s on
    the target, on any champion for a lust, None without one."""
    targets = champions(trace)
    dispels = [(rec["t"], rec.get("tgt")) for rec in trace.of("cast")
               if rec.get("sp") in OFFENSIVE_DISPELS and rec.get("tgt") in targets
               and raid_caster(trace, rec.get("s")) is not None]
    out = []
    for rec in trace.of("cast"):
        if rec.get("sp") not in PACK_BUFFS or rec.get("s") not in targets:
            continue
        name = PACK_BUFFS[rec["sp"]]
        target = rec.get("tgt") or rec["s"]
        purged = next((when for when, on in dispels
                       if rec["t"] <= when <= rec["t"] + PURGE_WATCH_MS and (name in LUSTS or on == target)), None)
        out.append({"t": rec["t"], "caster": rec["s"], "target": target, "name": name, "purged": purged})
    return out


def shield_rows(trace: Trace) -> list[dict]:
    """Every champion Hand of Protection, Divine Shield and Ice Block cast: `t`, `caster`, `spell`,
    `target`, whether that held `fc.kill`, the raid Mass Dispels inside its duration (`mass` the
    first, `masses` how many). For the two that suspend the latch, cast on the kill target: the first
    `back` returning the latch to that champion by the shield's end plus slack (`back`), and whether it
    came before the shield's own end (`early`)."""
    targets = champions(trace)
    kill = kill_spans(trace)
    roster = roster_guids(trace)
    mass = sorted(rec["t"] for rec in trace.of("cast")
                  if rec.get("sp") == SPELL_MASS_DISPEL and rec.get("s") in roster and not rec.get("tr"))
    backs = sorted(rec["t"] for rec in notes(trace, SWITCH) if str(rec.get("txt", "")) == "back")

    def returned_to(guid: int, when: int) -> bool:
        # fc.kill and fc.switch land in one refresh, in either order
        return any(held == guid and abs(opened - when) <= SWITCH_SLACK_MS for held, opened, _ in kill)

    out = []
    for rec in trace.of("cast"):
        caster = rec.get("s")
        if rec.get("tr") or rec.get("sp") not in SHIELDS or caster not in targets:
            continue
        start = rec["t"]
        lasts = SHIELDS[rec["sp"]][1]
        target = rec.get("tgt") or caster
        on_kill = held_at(kill, start) == target
        back = None
        if rec["sp"] in SUSPENDING_SHIELDS and on_kill:
            back = next((when for when in backs
                         if start <= when <= start + lasts + BACK_SLACK_MS and returned_to(target, when)), None)
        inside = [when for when in mass if start <= when < start + lasts]
        out.append({"t": start, "caster": caster, "spell": rec["sp"], "target": target, "kill": on_kill,
                    "mass": inside[0] if inside else None, "masses": len(inside), "back": back,
                    "early": back is not None and back < start + lasts})
    return out


def physical(role: str, klass: str) -> bool:
    """Who the physical switch steers: tanks, melee and hunters."""
    return role in ("tank", "melee") or klass == "hunter"


def physical_holds(trace: Trace) -> list[dict]:
    """Each span `fc.physical` held a champion, and the share of physical bots' samples on it."""
    klass = classes(trace)
    bots = {guid for guid in roster_guids(trace)
            if guid not in trace.humans and physical(trace.role(guid), klass.get(guid, "?"))}
    snaps = frames(trace)
    out = []
    for value, start, stop in latch_spans(trace, PHYSICAL, pull_end(trace)):
        guid = as_guid(value)
        if not guid:
            continue
        on = total = 0
        for snap in snaps:
            if not start <= snap["t"] < stop:
                continue
            for row in snap.get("u", []):
                if row[0] in bots and len(row) > 7 and row[5] > 0:
                    total += 1
                    on += row[7] == guid
        out.append({"guid": guid, "start": start, "stop": stop, "share": on / total if total else None})
    return out


def show_hop(trace: Trace) -> None:
    print("HAND OF PROTECTION AND IMMUNITY SHIELDS")
    rows = shield_rows(trace)
    if rows:
        print(f"  {'at':>9} {'shield':18} {'caster':20} {'on':20} {'kill':>4} {'Mass Dispel':>11} {'back':>12}")
        for row in rows:
            mass = "-" if row["mass"] is None else f"+{(row['mass'] - row['t']) / 1000:.1f}s x{row['masses']}"
            back = ("n/a" if row["spell"] not in SUSPENDING_SHIELDS or not row["kill"]
                    else "-" if row["back"] is None
                    else f"+{(row['back'] - row['t']) / 1000:.1f}s" + (" early" if row["early"] else ""))
            print(f"  {clock(row['t']):>9} {SHIELDS[row['spell']][0]:18} {trace.name(row['caster'])[:20]:20}"
                  f" {trace.name(row['target'])[:20]:20} {'yes' if row['kill'] else '-':>4} {mass:>11} {back:>12}")
    else:
        print("  no champion cast Hand of Protection, Divine Shield or Ice Block")

    holds = physical_holds(trace)
    if holds:
        print(f"\n  {'fc.physical at':>14} {'length':>7} {'target':20} {'spec':20} {'on it':>6}")
        for hold in holds:
            share = "-" if hold["share"] is None else f"{hold['share'] * 100:.0f}%"
            print(f"  {clock(hold['start']):>14} {(hold['stop'] - hold['start']) / 1000:6.1f}s"
                  f" {trace.name(hold['guid'])[:20]:20} {spec(trace, hold['guid'])[:20]:20} {share:>6}")
    else:
        print("  fc.physical never held a champion")
    print("  Mass Dispel: the first raid cast inside the shield's duration, x how many started inside it")
    print(f"  back: the first `back` to the shielded champion by {BACK_SLACK_MS / 1000:.0f} s past the shield's"
          " end, only for the two that suspend fc.kill and only on the kill target; early means before the"
          " shield's own end, so something took it off")
    print("  on it: the share of physical bot samples (tank and melee roles, hunters) whose target was the hold")


def aoe_casts(trace: Trace) -> list[dict]:
    """Every champion crowd-AoE cast, in time order: `t`, `caster`, `name`, and `hits`, roster victim
    to rows from that cast. A row goes to its caster's latest cast of that spell starting no later
    than AOE_LEAD_MS after it, if the row falls before that cast's start plus its window."""
    targets = champions(trace)
    roster = roster_guids(trace)
    cast_of = {spell: index for index, (_, ids, *_) in enumerate(CROWD_AOE) for spell in ids}
    victim_of = {(kind, spell): index for index, (_, _, ids, kind, _) in enumerate(CROWD_AOE) for spell in ids}

    casts: dict[tuple[int, int], list[dict]] = collections.defaultdict(list)
    out = []
    for rec in trace.of("cast"):
        index = cast_of.get(rec.get("sp"))
        if index is None or rec.get("tr") or rec.get("s") not in targets:
            continue
        row = {"t": rec["t"], "caster": rec["s"], "name": CROWD_AOE[index][0], "hits": collections.Counter()}
        casts[(rec["s"], index)].append(row)
        out.append(row)
    stamps = {key: [row["t"] for row in rows] for key, rows in casts.items()}

    for rec in trace.of("dmg", "aura"):
        index = victim_of.get((rec["e"], rec.get("sp")))
        if index is None or rec.get("d") not in roster or rec.get("r"):
            continue
        key = (rec.get("s"), index)
        found = bisect.bisect_right(stamps.get(key, []), rec["t"] + AOE_LEAD_MS) - 1
        if found >= 0 and rec["t"] < casts[key][found]["t"] + CROWD_AOE[index][4]:
            casts[key][found]["hits"][rec["d"]] += 1
    return out


def show_aoe(trace: Trace) -> None:
    print("CROWD AOE")
    rows = aoe_casts(trace)
    if not rows:
        print("  no champion cast a crowd AoE")
    else:
        print(f"  {'spell':18} {'casts':>5} {'victims per cast':>17}  {'hits per victim':>15}  victims x casts")
        for name, *_ in CROWD_AOE:
            part = [row for row in rows if row["name"] == name]
            if not part:
                continue
            victims = [len(row["hits"]) for row in part]
            spread = collections.Counter(victims)
            per_cast = f"{statistics.mean(victims):.1f}, max {max(victims)}"
            per_victim = "-"
            hits = [count for row in part for count in row["hits"].values()]
            if name in CHANNELS and hits:
                per_victim = f"{statistics.mean(hits):.1f}, max {max(hits)}"
            print(f"  {name:18} {len(part):5} {per_cast:>17}  {per_victim:>15}  "
                  + ", ".join(f"{count} x{casts}" for count, casts in sorted(spread.items())))
    splash = own_splash(trace)
    print("  raid splash: " + (", ".join(f"{name} {count}" for name, count in splash.most_common())
                               if splash else "none"))
    print(f"  {AVOID_AOE_ACTION}: {ok_rows(trace, AVOID_AOE_ACTION)} OK row(s)")
    hits = storm_hits(trace)
    if hits:
        kinds = collections.Counter(hit["kind"] for hit in hits)
        damage = collections.Counter()
        for hit in hits:
            damage[hit["kind"]] += hit["amount"]
        others = sum(count for kind, count in kinds.items() if kind != "victim")
        print(f"  Bladestorm ticks on raiders, tanks apart: his victim {kinds['victim']} ({damage['victim'] // 1000}k);"
              f" others {others} ({(sum(damage.values()) - damage['victim']) // 1000}k): "
              + ", ".join(f"{label} {kinds[kind]} ({damage[kind] // 1000}k)" for kind, label in STORM_KINDS))
    breaks = aoe_breaks(trace)
    print(f"  {AOE_BREAK}: {sum(breaks.values())}"
          + (" (" + ", ".join(f"{name} {count}" for name, count in breaks.most_common()) + ")" if breaks else ""))
    print("  a victim is a raid player hit by that cast (a `dmg` row), or feared by it for the two fears,"
          f" from {AOE_LEAD_MS} ms before its cast row; hits per victim is for the two channels, which tick"
          " once a second; a Bladestorm tick's raider came within"
          f" {STORM_IN_YD:.0f} yd of the warrior (centre to centre) at its entry, his victim is his target at the tick,"
          f" late an entry under {STORM_LATE_MS} ms before it, casting a cast-time spell running at the entry with no"
          f" dodge after, dodged a `{AVOID_AOE_ACTION}` OK row from the entry on")


def storm_hits(trace: Trace) -> list[dict]:
    if encounter_of(trace) != ENCOUNTER:
        return []
    roster = roster_guids(trace)
    warriors = {guid for guid, entry in trace.entries.items() if entry in WARRIOR_CHAMPIONS}
    if not warriors:
        return []
    near: dict[int, list[tuple[int, float, bool]]] = collections.defaultdict(list)
    for snap in frames(trace):
        rows = snap.get("u", [])
        storm = [row for row in rows if row[0] in warriors and row[5] > 0]
        if not storm:
            continue
        for row in rows:
            if row[0] in roster and row[5] > 0:
                gap = min(distance(row, warrior) for warrior in storm)
                near[row[0]].append((snap["t"], gap, any(warrior[7] == row[0] for warrior in storm)))
    casts: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("s") in roster and rec.get("ct") and not rec.get("tr"):
            casts[rec["s"]].append((rec["t"], rec["t"] + rec["ct"]))
    dodges: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("act"):
        if rec.get("a") == AVOID_AOE_ACTION and rec.get("vd") == "OK":
            dodges[rec["g"]].append(rec["t"])
    out = []
    for rec in trace.of("dmg"):
        guid = rec.get("d")
        if rec.get("sp") != SPELL_BLADESTORM_TICK or rec.get("s") not in warriors or trace.roles.get(guid) == "tank":
            continue
        samples = near.get(guid, [])
        index = bisect.bisect_right(samples, (rec["t"], math.inf, True)) - 1
        if index < 0:
            continue
        hit = {"t": rec["t"], "guid": guid, "amount": rec.get("a", 0)}
        if samples[index][2]:
            out.append({**hit, "kind": "victim"})
            continue
        entry = index
        while (entry > 0 and samples[entry - 1][1] <= STORM_IN_YD
               and samples[entry][0] - samples[entry - 1][0] <= STORM_SAMPLE_GAP_MS):
            entry -= 1
        entered = samples[entry][0]
        dodged = any(entered - STORM_DODGE_LEAD_MS <= when <= rec["t"] for when in dodges.get(guid, []))
        casting = any(start <= entered < stop for start, stop in casts.get(guid, []))
        if rec["t"] - entered < STORM_LATE_MS:
            kind = "late"
        elif dodged:
            kind = "dodged"
        elif casting:
            kind = "casting"
        else:
            kind = "other"
        out.append({**hit, "kind": kind})
    return out


def aoe_breaks(trace: Trace) -> collections.Counter:
    return collections.Counter(rec.get("txt", "") for rec in notes(trace, AOE_BREAK))


def own_splash(trace: Trace) -> collections.Counter:
    """The raid's own area and bounce casts from the pull, by name. Bots' only: a player's are their own."""
    if encounter_of(trace) != ENCOUNTER:
        return collections.Counter()
    start = pull_start(trace)
    roster = roster_guids(trace)
    return collections.Counter(OWN_SPLASH[rec["sp"]] for rec in trace.of("cast")
                               if rec.get("sp") in OWN_SPLASH
                               and (not rec.get("tr") or rec["sp"] in CALL_OF_THE_ELEMENTS_SPLASH)
                               and rec["t"] >= start
                               and rec.get("s") in roster and rec.get("s") not in trace.humans)


def splash_hits(trace: Trace) -> dict[str, list[int]]:
    if encounter_of(trace) != ENCOUNTER:
        return {}
    targets = champions(trace)
    held = collections.defaultdict(list)
    for champion, spans in holder_spans(trace, CC_AURA, pull_end(trace)).items():
        if champion in targets:
            held[champion] += [(start, stop) for value, start, stop in spans
                               if CC_SPELLS.get(as_guid(value)) in BREAKABLE_CC]
    out: dict[str, list[int]] = {}
    for rec in trace.of("cast"):
        target, source, spell = rec.get("tgt"), rec.get("s"), rec.get("sp")
        caster = raid_caster(trace, source)
        name = trace.spells.get(spell, str(spell))
        if target not in held or caster is None or spell in CC_SPELLS or name.startswith("Sound Effect"):
            continue
        span = next(((start, stop) for start, stop in held[target] if start + 50 <= rec["t"] < stop), None)
        if span is None:
            continue
        if source != caster:
            name = f"{name} ({trace.name(source).split(' (')[0]})"
        row = out.setdefault(name, [0, 0])
        row[0] += 1
        row[1] += span[1] - rec["t"] <= SPLASH_BREAK_MS
    return out


def summon_casts(trace: Trace) -> list[dict]:
    """Every champion totem and Force of Nature cast: `t`, `caster`, `spell`."""
    targets = champions(trace)
    return [{"t": rec["t"], "caster": rec["s"], "spell": rec["sp"]} for rec in trace.of("cast")
            if rec.get("sp") in SUMMONS and rec.get("s") in targets and not rec.get("tr")]


def add_units(trace: Trace) -> list[dict]:
    """Every champion totem and treant the trace named, by first snapshot: `guid`, `entry`, `first`
    and `last` snapshot (None if never sampled), and its `dmg` rows on the roster as `damage` and
    `victims`."""
    targets = champions(trace)
    roster = roster_guids(trace)
    samples = Samples(trace)
    adds = {guid: entry for guid, entry in trace.entries.items()
            if entry in ADD_ENTRIES and trace.owners.get(guid) in targets}
    damage = collections.Counter()
    victims: dict[int, set[int]] = collections.defaultdict(set)
    for rec in trace.of("dmg"):
        if rec.get("s") in adds and rec.get("d") in roster:
            damage[rec["s"]] += rec.get("a", 0)
            victims[rec["s"]].add(rec["d"])
    out = [{"guid": guid, "entry": entry, "first": samples.first_seen(guid), "last": samples.last_seen(guid),
            "damage": damage[guid], "victims": len(victims[guid])} for guid, entry in adds.items()]
    return sorted(out, key=lambda row: (row["first"] is None, row["first"] or 0, row["guid"]))


def totem_holds(trace: Trace) -> list[dict]:
    """Each `fc.totem` hold: `bot`, `totem`, `start`, `stop`, `gone`, whether the totem's last
    snapshot fell inside the hold before the trace's last one, and `ice`, the bot holding an `fc.ice` duty
    at the hold's start."""
    samples = Samples(trace)
    final = samples.stamps[-1] if samples.stamps else None
    ices = duty_holds(trace, ICE)
    out = []
    for bot, spans in holder_spans(trace, TOTEM, pull_end(trace)).items():
        for value, start, stop in spans:
            totem = as_guid(value)
            if not totem:
                continue
            last = samples.last_seen(totem)
            out.append({"bot": bot, "totem": totem, "start": start, "stop": stop,
                        "gone": last is not None and start <= last < stop and last != final,
                        "ice": any(hold["bot"] == bot and hold["start"] <= start < hold["stop"] for hold in ices)})
    return sorted(out, key=lambda row: (row["start"], row["bot"]))


def raid_fire_elementals(trace: Trace) -> list[dict]:
    """Every raid Greater Fire Elemental (a Fire Elemental Totem's) live from the pull: `guid`, `owner`, `first` and
    `last` snapshot, `samples`, `on_kill` those whose target was the kill target, `victim` the champion other than
    the kill target it targeted most (None for none), and `breaks`, per Polymorph and Fear the `fc.ccaura` spans
    held on a champion that was its target when the span began, in ms."""
    if encounter_of(trace) != ENCOUNTER:
        return []
    targets = champions(trace)
    start = pull_start(trace)
    kills = kill_spans(trace)
    elementals = {guid for guid, entry in trace.entries.items()
                  if entry == NPC_FIRE_ELEMENTAL and raid_caster(trace, guid) is not None}
    aimed: dict[int, tuple[list[int], list[int]]] = {guid: ([], []) for guid in elementals}
    rows = {}
    for snap in frames(trace):
        if snap["t"] < start:
            continue
        for unit in snap.get("u", []):
            guid = unit[0]
            if guid not in elementals or unit[5] <= 0:
                continue
            target = unit[7] if len(unit) > 7 else 0
            aimed[guid][0].append(snap["t"])
            aimed[guid][1].append(target)
            row = rows.setdefault(guid, {"guid": guid, "owner": trace.owners.get(guid), "first": snap["t"],
                                         "samples": 0, "on_kill": 0, "off": collections.Counter(),
                                         "breaks": collections.defaultdict(list)})
            row["last"] = snap["t"]
            row["samples"] += 1
            kill = held_at(kills, snap["t"])
            row["on_kill"] += bool(kill) and target == kill
            if target in targets and target != kill:
                row["off"][target] += 1
    for champion, spans in holder_spans(trace, CC_AURA, pull_end(trace)).items():
        for value, begin, stop in spans:
            name = CC_SPELLS.get(as_guid(value))
            if name not in ("Polymorph", "Fear"):
                continue
            for guid, row in rows.items():
                stamps, picks = aimed[guid]
                at = bisect.bisect_right(stamps, begin) - 1
                if at >= 0 and picks[at] == champion and begin <= row["last"]:
                    row["breaks"][name].append(stop - begin)
    out = []
    for row in rows.values():
        off = row.pop("off")
        row["victim"] = off.most_common(1)[0][0] if off else None
        row["breaks"] = dict(row["breaks"])
        out.append(row)
    return sorted(out, key=lambda row: (row["first"], row["guid"]))


def show_adds(trace: Trace) -> None:
    print("TOTEMS AND TREANTS")
    casts = summon_casts(trace)
    if casts:
        print("  " + ", ".join(f"{SUMMONS[row['spell']]} {clock(row['t'])} ({trace.name(row['caster'])})"
                               for row in casts))
    else:
        print("  no champion cast a totem or Force of Nature")

    units = add_units(trace)
    if units:
        print(f"\n  {'unit':32} {'first':>9} {'last':>9} {'lived':>7}  damage to the raid")
        for row in units:
            seen = row["first"] is not None
            lived = f"{(row['last'] - row['first']) / 1000:6.1f}s" if seen else "-"
            hurt = f"{row['damage']} to {row['victims']} raider(s)" if row["entry"] == NPC_TREANT else ""
            print(f"  {trace.name(row['guid'])[:32]:32} {clock(row['first']) if seen else '-':>9}"
                  f" {clock(row['last']) if seen else '-':>9} {lived:>7}  {hurt}".rstrip())
        treants = [row for row in units if row["entry"] == NPC_TREANT]
        if treants:
            print(f"  treants: {len(treants)}, {sum(row['damage'] for row in treants)} damage to the raid")

    holds = totem_holds(trace)
    if holds:
        print(f"\n  {'fc.totem holder':14} {'at':>9} {'length':>7} {'totem':32} {'gone':>5} {'ice':>4}")
        for row in holds:
            print(f"  {trace.name(row['bot'])[:14]:14} {clock(row['start']):>9}"
                  f" {(row['stop'] - row['start']) / 1000:6.1f}s {trace.name(row['totem'])[:32]:32}"
                  f" {'yes' if row['gone'] else '-':>5} {'yes' if row['ice'] else '-':>4}")
        iced = [row["stop"] - row["start"] for row in holds if row["ice"]]
        print(f"  held by a bot on an ice duty: {len(iced)}"
              + (f", {sum(iced) / 1000:.1f} s in all" if iced else ""))
    else:
        print("  fc.totem never held a totem")
    print(f"  {KILL_TOTEM_ACTION}: {ok_rows(trace, KILL_TOTEM_ACTION)} OK row(s)")

    elementals = raid_fire_elementals(trace)
    print(f"\n  raid Greater Fire Elementals in the pull: {len(elementals)}, which want none")
    for row in elementals:
        victim = trace.name(row["victim"]) if row["victim"] else "-"
        breaks = ", ".join(f"{name} {len(held)} held a median {statistics.median(held) / 1000:.1f}s"
                           for name, held in sorted(row["breaks"].items())) or "no Polymorph or Fear on its target"
        print(f"    {trace.name(row['owner'])[:14]:14} {clock(row['first']):>9} {clock(row['last']):>9}"
              f" on the kill target {row['on_kill'] * 100 // max(row['samples'], 1)}%, off it mostly {victim};"
              f" {breaks}")
    print("  first and last are the unit's snapshots; gone means the totem left the snapshots inside the"
          " hold, killed or run out; ice marks a holder with an fc.ice duty at the hold's start, which wants none;"
          " an elemental's Polymorph and Fear are those that began on the champion it had as target")


def distance(a: list, b: list) -> float:
    """2D, centre to centre, between two snapshot rows or `[_, x, y]` spots."""
    return ((a[1] - b[1]) ** 2 + (a[2] - b[2]) ** 2) ** 0.5


def live_rows(snap: dict, guids) -> list[list]:
    return [row for row in snap.get("u", []) if row[0] in guids and row[5] > 0]


def snap_stamps(trace: Trace) -> list[int]:
    """The snapshots' stamps, in `frames` order."""
    snaps = frames(trace)
    stamps = getattr(trace, "_fc_snap_stamps", None)
    if stamps is None or len(stamps) != len(snaps):
        stamps = [snap["t"] for snap in snaps]
        trace._fc_snap_stamps = stamps
    return stamps


def snap_at(trace: Trace, when: int) -> dict | None:
    """The last snapshot at or before `when`."""
    index = bisect.bisect_right(snap_stamps(trace), when) - 1
    return frames(trace)[index] if index >= 0 else None


def healer_gap(trace: Trace, bot: int, when: int) -> float | None:
    """The bot's distance to the nearest other living roster healer in the last sample at or before `when`, None
    once the bot is dead, without a sample or with no other healer alive."""
    snap = snap_at(trace, when)
    rows = {row[0]: row for row in snap.get("u", [])} if snap else {}
    me = rows.get(bot)
    if not me or me[5] <= 0:
        return None
    roster = roster_guids(trace)
    gaps = [distance(me, row) for guid, row in rows.items()
            if guid != bot and row[5] > 0 and guid in roster and trace.role(guid) == "heal"]
    return min(gaps) if gaps else None


def snap_near(trace: Trace, when: int) -> dict | None:
    """The snapshot nearest `when` on either side, the earlier on a tie."""
    stamps = snap_stamps(trace)
    index = bisect.bisect_left(stamps, when)
    picks = [pick for pick in (index - 1, index) if 0 <= pick < len(stamps)]
    if not picks:
        return None
    return frames(trace)[min(picks, key=lambda pick: abs(stamps[pick] - when))]


def pack_by_role(trace: Trace) -> dict[str, tuple[float, int]]:
    """Per role, `(mean champions within 8 yd, samples)` over the roster's live samples from the pull."""
    targets = champions(trace)
    roster = roster_guids(trace)
    start = pull_start(trace)
    counts: dict[str, list[int]] = collections.defaultdict(list)
    for snap in frames(trace):
        if snap["t"] < start:
            continue
        near = live_rows(snap, targets)
        for row in live_rows(snap, roster):
            counts[trace.role(row[0])].append(sum(1 for champion in near if distance(row, champion) <= PACK_RADIUS))
    return {role: (statistics.mean(values), len(values)) for role, values in counts.items()}


def early_melee_deaths(trace: Trace) -> list[dict]:
    start = pull_start(trace)
    return [death for death in combat_deaths(trace)
            if trace.role(death["g"]) == "melee" and 0 <= death["t"] - start < FIRST_MINUTE_MS]


def melee_to_healer(trace: Trace) -> float | None:
    """Median distance from each live melee sample to the nearest live healer, from the pull."""
    roster = roster_guids(trace)
    start = pull_start(trace)
    gaps = []
    for snap in frames(trace):
        if snap["t"] < start:
            continue
        rows = live_rows(snap, roster)
        healers = [row for row in rows if trace.role(row[0]) == "heal"]
        if not healers:
            continue
        gaps += [min(distance(row, healer) for healer in healers) for row in rows if trace.role(row[0]) == "melee"]
    return statistics.median(gaps) if gaps else None


def first_kill(trace: Trace) -> int | None:
    """ms from the pull to the first kill target that died."""
    died = [hold["stop"] for hold in kill_holds(trace) if hold["died"]]
    return min(died) - pull_start(trace) if died else None


def longest_stall(trace: Trace) -> dict | None:
    """The longest span inside one `fc.kill` hold with 10+ bots on the kill target at every sample and its
    health moving under 3 points: `guid`, `start`, `stop`, `low`, `high`, or None without one."""
    bots = {guid for guid in roster_guids(trace) if guid not in trace.humans}
    series: dict[tuple[int, int], list[tuple[int, float, int]]] = collections.defaultdict(list)
    for guid, start, stop in kill_spans(trace):
        if not guid:
            continue
        for snap in frames(trace):
            if not start <= snap["t"] < stop:
                continue
            target = next((row for row in snap.get("u", []) if row[0] == guid and row[5] > 0), None)
            if target is None:
                continue
            on = sum(1 for row in live_rows(snap, bots) if len(row) > 7 and row[7] == guid)
            series[(guid, start)].append((snap["t"], target[5], on))

    best = None
    for (guid, _), samples in series.items():
        for first in range(len(samples)):
            if samples[first][2] < STALL_ATTACKERS:
                continue
            low = high = samples[first][1]
            last = first
            while last + 1 < len(samples) and samples[last + 1][2] >= STALL_ATTACKERS:
                nlow, nhigh = min(low, samples[last + 1][1]), max(high, samples[last + 1][1])
                if nhigh - nlow >= STALL_HP:
                    break
                low, high, last = nlow, nhigh, last + 1
            length = samples[last][0] - samples[first][0]
            if best is None or length > best["stop"] - best["start"]:
                best = {"guid": guid, "start": samples[first][0], "stop": samples[last][0], "low": low, "high": high}
    return best


def grips(trace: Trace) -> list[dict]:
    """Every raid Death Grip on a champion in time order: `t`, `by`, `target`, `kill`, the other champions
    within 8 yd of it in the last sample before (`before`) and a second after (`after`), how far it moved
    (`moved`, None without both samples), and ms since the raid's grip before it (`since`, None for the
    first)."""
    targets = champions(trace)
    roster = roster_guids(trace)
    kill = kill_spans(trace)
    out = []
    for rec in trace.of("cast"):
        target = rec.get("tgt")
        if rec.get("sp") != SPELL_DEATH_GRIP or rec.get("s") not in roster or target not in targets:
            continue
        counts, spots = [], []
        for snap in (snap_at(trace, rec["t"]), snap_at(trace, rec["t"] + GRIP_SETTLE_MS)):
            rows = live_rows(snap, targets) if snap else []
            row = next((row for row in rows if row[0] == target), None)
            spots.append(row)
            counts.append(None if row is None else
                          sum(1 for other in rows if other[0] != target and distance(row, other) <= PACK_RADIUS))
        out.append({"t": rec["t"], "by": rec["s"], "target": target, "kill": held_at(kill, rec["t"]) == target,
                    "before": counts[0], "after": counts[1],
                    "moved": distance(*spots) if all(spot is not None for spot in spots) else None})
    out.sort(key=lambda row: row["t"])
    for previous, row in zip([None] + out, out):
        row["since"] = None if previous is None else row["t"] - previous["t"]
    return out


def grip_holds(trace: Trace) -> list[dict]:
    """Each `fc.grip` hold: `bot`, `target`, `start`, `stop`, and whether the bot's Death Grip went out
    inside it (`cast`)."""
    casts = [(rec["t"], rec.get("s")) for rec in trace.of("cast") if rec.get("sp") == SPELL_DEATH_GRIP]
    out = []
    for bot, spans in holder_spans(trace, GRIP, pull_end(trace)).items():
        for value, start, stop in spans:
            if as_guid(value):
                out.append({"bot": bot, "target": as_guid(value), "start": start, "stop": stop,
                            "cast": any(by == bot and start <= when <= stop for when, by in casts)})
    return sorted(out, key=lambda row: (row["start"], row["bot"]))


def chain_turns(trace: Trace, start: int, until: int) -> tuple[dict[int, int], list[tuple[int, int, str]]]:
    """`(posts, skips)` inside a chain's window: posts maps each bot DK link to its `fc.link` post counted from 1,
    and skips is `(t, dk, reason)` per `fc.linkskip`."""
    posts = {rec["g"]: as_guid(rec.get("txt")) for rec in notes(trace, LINK)
             if start <= rec["t"] <= until and as_guid(rec.get("txt"))}
    skips = [(rec["t"], rec["g"], str(rec.get("txt", ""))) for rec in notes(trace, LINK_SKIP)
             if start <= rec["t"] <= until]
    return posts, skips


def chain_links(trace: Trace) -> tuple[list[dict], list[dict]]:
    """`(chains, outside)`. A chain is one `fc.chain` span: `target`, `start`, `stop`, `after_kill` (ms
    from the last `dead` switch up to AFTER_KILL_MS before it, else None), `links`, the raid's Death
    Grips on that target from the span's start until the next span or 20 s past its stop, each a `grips` row
    plus `off`, the target's distance off the pack anchor a second after (None without a sample), and `posts`
    and `skips` as `chain_turns` reads them over the same window. `outside` is every bot grip on a champion in
    no chain's window."""
    end = pull_end(trace)
    spans = [(as_guid(value), start, stop) for value, start, stop in latch_spans(trace, CHAIN, end)
             if as_guid(value)]
    deaths = [rec["t"] for rec in notes(trace, SWITCH) if str(rec.get("txt", "")) == "dead"]
    rows = grips(trace)
    anchor = pack_anchor(trace)
    pulls: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("sp") == SPELL_GRIP_PULL:
            pulls[rec.get("s")].append(rec["t"])
    chains, windows = [], []
    for index, (target, start, stop) in enumerate(spans):
        until = min(stop + CHAIN_TAIL_MS, spans[index + 1][1] if index + 1 < len(spans) else end)
        windows.append((start, until))
        links = []
        for row in rows:
            if row["target"] != target or not start <= row["t"] <= until:
                continue
            snap = snap_at(trace, row["t"] + GRIP_SETTLE_MS)
            spot = next(iter(live_rows(snap, {target})), None) if snap else None
            links.append({**row, "off": distance(spot, [0, *anchor]) if spot and anchor else None,
                          "pulled": any(abs(when - row["t"]) <= GRIP_PULL_SLACK_MS for when in pulls.get(target, ())),
                          "cut": grip_cuts(trace, target, row["t"])})
        posts, skips = chain_turns(trace, start, until)
        chains.append({"target": target, "start": start, "stop": stop, "links": links, "posts": posts,
                       "skips": skips,
                       "after_kill": min((start - when for when in deaths if 0 <= start - when <= AFTER_KILL_MS),
                                         default=None)})
    outside = [row for row in rows if row["by"] not in trace.humans
               and not any(start <= row["t"] <= until for start, until in windows)]
    return chains, outside


def grip_cuts(trace: Trace, target: int, when: int) -> list[tuple[int, int, str]]:
    """Raid and pet casts that hold `target` from a grip at `when` to 1.2 s after: (ms after, caster, name). A
    Frost Nova names no target, so it counts when its caster stood within 12 yd of the target."""
    out = []
    for rec in trace.of("cast"):
        after = rec["t"] - when
        spell = rec.get("sp")
        if not 0 <= after <= GRIP_WATCH_MS or (spell not in HOLDS and spell not in FROST_NOVA):
            continue
        if raid_caster(trace, rec.get("s")) is None:
            continue
        if spell in HOLDS and rec.get("tgt") == target:
            out.append((after, rec["s"], HOLDS[spell]))
        elif spell in FROST_NOVA:
            snap = snap_at(trace, rec["t"])
            rows = {row[0]: row for row in snap.get("u", [])} if snap else {}
            if target in rows and rec["s"] in rows and distance(rows[target], rows[rec["s"]]) <= NOVA_REACH:
                out.append((after, rec["s"], "Frost Nova"))
    return out


def outside_grips(trace: Trace) -> list[dict]:
    """Each bot Death Grip on a champion outside a pull: `t`, `by`, `target`, `victim`, the champion's raid target
    in the last sample before (None without one), `off`, its distance off ARENA_CENTER 1.5 s after (None without a
    sample), `chained`, a raid Chains of Ice on it within 6 s, and `regrip`, another raider's Death Grip on it in
    the 8 s before."""
    _, outside = chain_links(trace)
    every = grips(trace)
    roster = roster_guids(trace)
    chains = [(rec["t"], rec.get("tgt")) for rec in trace.of("cast")
              if rec.get("sp") == SPELL_CHAINS_OF_ICE and rec.get("s") in roster]
    out = []
    for row in outside:
        victim = victim_at(trace, row["target"], row["t"])
        snap = snap_at(trace, row["t"] + WALL_LAND_MS)
        spot = next(iter(live_rows(snap, {row["target"]})), None) if snap else None
        out.append({"t": row["t"], "by": row["by"], "target": row["target"],
                    "victim": None if victim is None else victim[0],
                    "off": None if spot is None else math.hypot(spot[1] - ARENA_CENTER[0], spot[2] - ARENA_CENTER[1]),
                    "chained": any(target == row["target"] and 0 <= when - row["t"] <= WALL_CHAIN_MS
                                   for when, target in chains),
                    "regrip": any(other["target"] == row["target"] and other["by"] != row["by"]
                                  and 0 < row["t"] - other["t"] <= REGRIP_MS for other in every)})
    return out


def link_role(trace: Trace, guid: int) -> str:
    if guid in trace.humans:
        return "human"
    return "tank" if trace.role(guid) == "tank" else "bot DK"


def chain_order(trace: Trace, chain: dict) -> tuple[list[str], bool]:
    """Each grip's label and whether the grips came in the order wanted. With `fc.link` the label is the link's
    post and the order is the links by post, skips left out, then the player while fewer than CHAIN_POSTS bot
    links are left; without it the label is the role and the order CHAIN_ORDER."""
    posts = chain["posts"]
    if not posts:
        roles = [link_role(trace, link["by"]) for link in chain["links"]]
        return roles, roles[:len(CHAIN_ORDER)] == CHAIN_ORDER

    skipped = {dk for _, dk, _ in chain["skips"]}
    wanted: list = [dk for dk in sorted(posts, key=posts.get) if dk not in skipped]
    if len(wanted) < CHAIN_POSTS:
        wanted.append("human")
    got = ["human" if link["by"] in trace.humans else link["by"] for link in chain["links"]]
    labels = [f"link {posts[link['by']]}/{len(posts)}" if link["by"] in posts else link_role(trace, link["by"])
              for link in chain["links"]]
    return labels, got[:len(wanted)] == wanted


def show_chain(trace: Trace) -> None:
    print("THE GRIP CHAIN")
    chains, outside = chain_links(trace)
    if not chains:
        print(f"  no chain ({CHAIN} never set)")
    for chain in chains:
        roles, in_order = chain_order(trace, chain)
        verdict = "in order" if in_order else ("order " + ", ".join(roles) if roles else "no grip")
        kind = "pull" if chain["after_kill"] is None else \
            f"chain {chain['after_kill'] / 1000:.1f} s after a kill"
        print(f"\n  {kind} on {trace.name(chain['target'])} at {clock(chain['start'])},"
              f" open {(chain['stop'] - chain['start']) / 1000:.1f} s: {verdict}")
        previous = chain["start"]
        for link, role in zip(chain["links"], roles):
            carry = "-" if link["moved"] is None else f"{link['moved']:.1f}"
            off = "-" if link["off"] is None else f"{link['off']:.1f}"
            cuts = ", ".join(f"{trace.name(who)} {name} +{after}ms" for after, who, name in link["cut"])
            note_text = ("  no pull" if not link["pulled"] else "") + (f"  cut by {cuts}" if cuts else "")
            print(f"    {clock(link['t']):>9} {trace.name(link['by'])[:14]:14} {role:8}"
                  f" +{(link['t'] - previous) / 1000:.1f}s carry {carry:>5} off pack {off:>5}{note_text}")
            previous = link["t"]
        if chain["skips"]:
            print("    skipped: " + ", ".join(f"{trace.name(dk)} ({reason}) at {clock(when)}"
                                           for when, dk, reason in chain["skips"]))
    rows = outside_grips(trace) if outside else []
    if rows:
        print(f"\n  bot grips outside a pull: {len(rows)}")
        print(f"    {'at':>9} {'by':14} {'champion':20} {'its victim':14} {'off centre':>10} {'chains':>6}")
        for row in rows:
            victim = "-" if row["victim"] is None else trace.name(row["victim"])[:14]
            off = "-" if row["off"] is None else f"{row['off']:.0f}"
            print(f"    {clock(row['t']):>9} {trace.name(row['by'])[:14]:14} {trace.name(row['target'])[:20]:20}"
                  f" {victim:14} {off:>10} {'yes' if row['chained'] else '-':>6}"
                  + ("  regrip" if row["regrip"] else ""))
    else:
        print("\n  no bot grip outside a pull")
    walls = duty_holds(trace, WALL)
    every = grips(trace)
    gripped = sum(1 for hold in walls if any(
        row["by"] == hold["bot"] and row["target"] == as_guid(hold["value"])
        and hold["start"] <= row["t"] <= hold["stop"] for row in every))
    print(f"  {WALL} holds: {len(walls)}, {gripped} with the DK's grip inside")
    print(f"  a chain opened within {AFTER_KILL_MS // 1000} s of a dead switch counts as after a kill;"
          f" a pull's grips run from its {CHAIN} until the next one or {CHAIN_TAIL_MS // 1000} s past its"
          f" end; the order wanted is the bot DK links by their {LINK} post, skips left out, then the player while"
          f" fewer than {CHAIN_POSTS} links are left, and with no {LINK} the DK tank, the bot DK, then the player;"
          f" + counts from the pull or the link before; carry is the target's travel, off pack its distance from where the champions"
          f" landed, both {GRIP_SETTLE_MS / 1000:.0f} s after the grip; cut by is a raid or pet hold on the"
          f" champion within {GRIP_WATCH_MS / 1000:.1f} s of the grip, no pull is no {SPELL_GRIP_PULL} cast with it;"
          f" a bot grip outside a pull lands the champion off centre, from ARENA_CENTER {WALL_LAND_MS / 1000:.1f} s"
          f" after, {WALL_MIN_OFF_CENTRE:.0f}+ yd being the wall; chains is a raid Chains of Ice on it within"
          f" {WALL_CHAIN_MS // 1000} s, regrip another raider's grip on it in the {REGRIP_MS // 1000} s before")


def show_pack(trace: Trace) -> None:
    print("THE PACK")
    by_role = pack_by_role(trace)
    if by_role:
        print("  champions within 8 yd, per live sample: " + ", ".join(
            f"{role} {by_role[role][0]:.2f} ({by_role[role][1]})" for role in PACK_ROLES if role in by_role))
    deaths = early_melee_deaths(trace)
    print(f"  melee deaths in the first {FIRST_MINUTE_MS // 1000} s: {len(deaths)}"
          + (f" ({', '.join(trace.name(death['g']) for death in deaths)})" if deaths else ""))
    gap = melee_to_healer(trace)
    print(f"  melee to the nearest healer, median: {'-' if gap is None else f'{gap:.1f} yd'}")
    kill_ms = first_kill(trace)
    print(f"  first kill: {'none' if kill_ms is None else f'{kill_ms / 1000:.1f} s from the pull'}")
    stall = longest_stall(trace)
    if stall:
        length = (stall["stop"] - stall["start"]) / 1000
        print(f"  longest flat span: {trace.name(stall['guid'])} {clock(stall['start'])} for {length:.1f} s,"
              f" {stall['low']:.0f}-{stall['high']:.0f}%" + (" STALL" if length * 1000 >= STALL_MS else ""))
    else:
        print(f"  longest flat span: never {STALL_ATTACKERS}+ bots on the kill target")

    rows = grips(trace)
    if rows:
        print(f"\n  {'grip at':>9} {'by':14} {'on':20} {'kill':>4} {'pack before':>11} {'after':>5} {'moved':>6}"
              f" {'since prev':>10}")
        for row in rows:
            moved = "-" if row["moved"] is None else f"{row['moved']:.1f}"
            before = "-" if row["before"] is None else str(row["before"])
            after = "-" if row["after"] is None else str(row["after"])
            since = "-" if row["since"] is None else f"{row['since'] / 1000:.1f}s"
            who = trace.name(row["by"])[:14] + ("*" if row["by"] in trace.humans else "")
            print(f"  {clock(row['t']):>9} {who:14} {trace.name(row['target'])[:20]:20}"
                  f" {'yes' if row['kill'] else '-':>4} {before:>11} {after:>5} {moved:>6} {since:>10}")
    else:
        print("  no raid Death Grip on a champion")
    holds = grip_holds(trace)
    if holds:
        cast = sum(1 for hold in holds if hold["cast"])
        print(f"  {GRIP} holds: {len(holds)}, {cast} ending in the bot's grip, median"
              f" {statistics.median(hold['stop'] - hold['start'] for hold in holds) / 1000:.1f} s")
    print(f"  the pack is the other champions within {PACK_RADIUS:.0f} yd centre to centre; a stall is"
          f" {STALL_MS // 1000} s or more with {STALL_ATTACKERS}+ bots on the kill target and its health"
          f" moving under {STALL_HP:.0f} points; moved is the target's travel from the sample before the grip"
          f" to one {GRIP_SETTLE_MS / 1000:.0f} s after; since prev counts from the raid's grip before it,"
          f" a human's (*) included")


def victim_at(trace: Trace, champion: int, when: int) -> list | None:
    """The roster row of the champion's target in the last sample at or before `when`."""
    snap = snap_at(trace, when)
    if not snap:
        return None
    rows = {row[0]: row for row in snap.get("u", [])}
    row = rows.get(champion)
    if row is None or len(row) <= 7:
        return None
    victim = rows.get(row[7])
    return victim if victim is not None and row[7] in roster_guids(trace) else None


def snare_casts(trace: Trace) -> list[dict]:
    """Every raid snare on a champion but an ice duty's own Chains of Ice on its champion, which `--ice` reads:
    `t`, `by`, `spell`, `target`, whether its victim then kites from it, not a tank unless that's the DK whose
    ice duty the champion is (`needed`, None when the sample can't say), and whether an ice duty's Chains of Ice
    was on it (`iced`)."""
    targets = champions(trace)
    roster = roster_guids(trace)
    duties = ice_duties(trace)

    def on_duty(dk: int, champion: int, when: int) -> bool:
        return any(bot == dk and iced == champion and start <= when <= stop for bot, iced, start, stop, _ in duties)

    out = []
    for rec in trace.of("cast"):
        if rec.get("sp") not in SNARES or rec.get("tgt") not in targets or rec.get("s") not in roster:
            continue
        if rec["sp"] == SPELL_CHAINS_OF_ICE and on_duty(rec["s"], rec["tgt"], rec["t"]):
            continue
        victim = victim_at(trace, rec["tgt"], rec["t"])
        needed = None if victim is None else \
            trace.role(victim[0]) != "tank" or on_duty(victim[0], rec["tgt"], rec["t"])
        out.append({"t": rec["t"], "by": rec["s"], "spell": SNARES[rec["sp"]], "target": rec["tgt"], "needed": needed,
                    "iced": iced_at(duties, rec["tgt"], rec["t"])})
    return out


def iced_holds(trace: Trace) -> list[dict]:
    """Every raid or pet cast that pops a trinket (TRINKET_POPPERS) aimed at a champion an ice duty holds in Chains
    of Ice (`iced_at`): `t`, `by` (the roster member, a pet's owner), `spell` (its name), `target`, and `trinket`,
    the champion's PvP trinket inside TRINKET_CAUSE_MS after it."""
    targets = champions(trace)
    duties = ice_duties(trace)
    trinkets = champion_trinkets(trace)
    out = []
    for rec in trace.of("cast"):
        name = TRINKET_POPPERS.get(rec.get("sp"))
        target = rec.get("tgt")
        caster = raid_caster(trace, rec.get("s")) if name else None
        if caster is None or target not in targets or not iced_at(duties, target, rec["t"]):
            continue
        trinket = any(champion == target and rec["t"] <= when <= rec["t"] + TRINKET_CAUSE_MS
                      for when, champion in trinkets)
        out.append({"t": rec["t"], "by": caster, "spell": name, "target": target, "trinket": trinket})
    return out


def full_speed_chases(trace: Trace) -> dict[int, list[int]]:
    """Per melee champion, `[steps, snared]` over the RUN_STEP_MS steps from the pull where it ran
    RUN_FULL_SPEED or faster since the step before, within RUN_NEAR of the living raider it had as target, no
    tank, not fleeing and with no ice duty's Chains of Ice on it; snared counts the steps with a raid snare cast on
    it in the RUN_SNARE_MS before."""
    targets = {guid for guid in champions(trace) if spec(trace, guid) in MELEE_SPECS}
    roster = roster_guids(trace)
    duties = ice_duties(trace)
    snared_at: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("sp") in SNARES and rec.get("tgt") in targets and rec.get("s") in roster:
            snared_at[rec["tgt"]].append(rec["t"])
    out: dict[int, list[int]] = {}
    for when in range(pull_start(trace) + RUN_STEP_MS, pull_end(trace) + 1, RUN_STEP_MS):
        now, before = snap_at(trace, when), snap_at(trace, when - RUN_STEP_MS)
        if not now or not before or now["t"] <= before["t"]:
            continue
        rows = {row[0]: row for row in now.get("u", [])}
        earlier = {row[0]: row for row in before.get("u", [])}
        secs = (now["t"] - before["t"]) / 1000
        for guid in targets:
            row, old = rows.get(guid), earlier.get(guid)
            if not row or not old or row[5] <= 0 or len(row) <= MOVEGEN_COLUMN or row[MOVEGEN_COLUMN] == FLEEING:
                continue
            victim = rows.get(row[7]) if row[7] in roster else None
            if victim is None or victim[5] <= 0 or trace.role(row[7]) == "tank":
                continue
            if distance(row, victim) > RUN_NEAR or distance(row, old) / secs < RUN_FULL_SPEED or \
                    iced_at(duties, guid, when):
                continue
            cell = out.setdefault(guid, [0, 0])
            cell[0] += 1
            cell[1] += any(when - RUN_SNARE_MS <= cast_at <= when for cast_at in snared_at[guid])
    return out


def champions_on(trace: Trace, target: int, when: int) -> tuple[int, int]:
    """`(physical, caster)` living champions with `target` as their target in the last sample at or
    before `when`."""
    snap = snap_at(trace, when)
    targets = champions(trace)
    physical = caster = 0
    for row in (snap.get("u", []) if snap else []):
        if row[0] in targets and row[5] > 0 and len(row) > 7 and row[7] == target:
            if spec(trace, row[0]) in MELEE_SPECS or spec(trace, row[0]) == "Hunter":
                physical += 1
            else:
                caster += 1
    return physical, caster


def external_casts(trace: Trace) -> list[dict]:
    """Every raid external on a raid member: `t`, `by`, `spell`, `target`, whether the target died within
    10 s (`died`), `on`, `champions_on` the target at the cast, and for Divine Sacrifice (cast on the
    paladin itself) `reach`, the members Divine Guardian landed on with it, else None."""
    roster = roster_guids(trace)
    deaths = [(death["t"], death["g"]) for death in combat_deaths(trace)]
    guardian = [(rec["t"], rec.get("d")) for rec in trace.of("aura")
                if rec.get("sp") == SPELL_DIVINE_GUARDIAN and not rec.get("r")]
    out = []
    for rec in trace.of("cast"):
        target = rec.get("tgt") or rec.get("s")
        if rec.get("sp") not in EXTERNALS or rec.get("s") not in roster or target not in roster:
            continue
        died = any(guid == target and rec["t"] <= when <= rec["t"] + EXTERNAL_WATCH_MS for when, guid in deaths)
        reach = (len({guid for when, guid in guardian if rec["t"] <= when <= rec["t"] + GUARDIAN_LAND_MS})
                 if rec["sp"] == SPELL_DIVINE_SACRIFICE else None)
        out.append({"t": rec["t"], "by": rec["s"], "spell": EXTERNALS[rec["sp"]], "target": target, "died": died,
                    "on": champions_on(trace, target, rec["t"]), "reach": reach})
    return out


def raid_wide_casts(trace: Trace) -> list[tuple[int, int, str]]:
    """Raid Aura Mastery, Divine Hymn, Tranquility and Anti-Magic Zone casts: `(t, by, name)`."""
    if encounter_of(trace) != ENCOUNTER:
        return []
    roster = roster_guids(trace)
    return [(rec["t"], rec["s"], RAID_WIDE[rec["sp"]]) for rec in trace.of("cast")
            if rec.get("sp") in RAID_WIDE and rec.get("s") in roster and not rec.get("tr")]


def battle_res_casts(trace: Trace) -> list[dict]:
    """Every raid Rebirth: `t`, `by`, `target`, the champions within 8 yd of where the target died, in
    the last sample before the cast (`near`, None without a death record), and `again`, ms from the cast
    to the target's next death, None when it lived."""
    targets = champions(trace)
    roster = roster_guids(trace)
    deaths = sorted((death["t"], death["g"], death) for death in combat_deaths(trace))
    out = []
    for rec in trace.of("cast"):
        if rec.get("sp") not in REBIRTH or rec.get("s") not in roster or rec.get("tr"):
            continue
        target = rec.get("tgt")
        death = next((found for when, guid, found in reversed(deaths) if guid == target and when <= rec["t"]), None)
        near = None
        snap = snap_at(trace, rec["t"])
        if death is not None and "x" in death and snap:
            spot = [0, death["x"], death["y"]]
            near = sum(1 for row in live_rows(snap, targets) if distance(row, spot) <= PACK_RADIUS)
        again = next((when - rec["t"] for when, guid, _ in deaths if guid == target and when > rec["t"]), None)
        out.append({"t": rec["t"], "by": rec["s"], "target": target, "near": near, "again": again})
    return out


def taunt_casts(trace: Trace) -> collections.Counter:
    """`(spell name, bot or human)` -> casts by the raid and its pets on champions. Righteous Defense
    names a friend, so it counts whatever its target."""
    targets = champions(trace)
    out = collections.Counter()
    for rec in trace.of("cast"):
        name = TAUNTS.get(rec.get("sp"))
        caster = raid_caster(trace, rec.get("s"))
        if name is None or caster is None or rec.get("tr"):
            continue
        if name != "Righteous Defense" and rec.get("tgt") not in targets:
            continue
        out[(name, "human" if caster in trace.humans else "bot")] += 1
    return out


def peel_casts(trace: Trace) -> list[dict]:
    """Every raid peel on a champion: `t`, `by`, `spell`, `target`, `duty`, cast inside the caster's
    `fc.peel` hold on that champion, and `iced`, an ice duty's Chains of Ice on it (`iced_at`). Death Grip
    and Frost Nova count only inside a hold, the target being the hold's champion."""
    targets = champions(trace)
    roster = roster_guids(trace)
    duties = ice_duties(trace)
    holds: dict[int, list[tuple[int, int, int]]] = collections.defaultdict(list)
    for hold in duty_holds(trace, PEEL):
        holds[hold["bot"]].append((as_guid(hold["value"]), hold["start"], hold["stop"]))
    out = []
    for rec in trace.of("cast"):
        name = PEEL_SPELLS.get(rec.get("sp"))
        caster = rec.get("s")
        if name is None or caster not in roster or rec.get("tr"):
            continue
        held = held_at(holds.get(caster, []), rec["t"])
        target = rec.get("tgt") if rec.get("tgt") in targets else 0
        if name in HOLD_ONLY_PEELS:
            target = held if held and target in (0, held) else 0
        if not target:
            continue
        out.append({"t": rec["t"], "by": caster, "spell": name, "target": target, "duty": held == target,
                    "iced": iced_at(duties, target, rec["t"])})
    return out


def iced_disarms(trace: Trace) -> list[dict]:
    """Per Tauren champion (Narrhok, Broln): `guid`, the raid's Disarm and Dismantle casts on it while an ice
    duty's Chains of Ice held it (`disarms`, times), and its casts its script skips while disarmed, made while so
    held: within DISARM_MS after one of those disarms (`after`) or not (`other`)."""
    roster = roster_guids(trace)
    duties = ice_duties(trace)
    casts = trace.of("cast")
    out = []
    for guid, entry in sorted(champions(trace).items()):
        gated = DISARM_GATED.get(entry)
        if gated is None:
            continue
        disarms = [rec["t"] for rec in casts
                   if rec.get("tgt") == guid and rec.get("sp") in PEEL_DISARMS and rec.get("s") in roster
                   and not rec.get("tr") and iced_at(duties, guid, rec["t"])]
        after = other = 0
        for rec in casts:
            if rec.get("s") != guid or rec.get("sp") not in gated or not iced_at(duties, guid, rec["t"]):
                continue
            if any(0 <= rec["t"] - when < DISARM_MS for when in disarms):
                after += 1
            else:
                other += 1
        out.append({"guid": guid, "disarms": disarms, "after": after, "other": other})
    return out


def disarm_windows(starts: list[int]) -> list[tuple[int, int]]:
    out = []
    step = 0
    clear = None
    for start in sorted(starts):
        if clear is not None and start - clear > DISARM_DR_RESET_MS:
            step = 0
        if step < DISARM_DR_STEPS:
            stop = start + (DISARM_MS >> step)
            out.append((start, stop))
            clear = stop if clear is None else max(clear, stop)
        step += 1
    return out


def hunter_disarms(trace: Trace) -> list[dict]:
    """Per Hunter champion: `guid`, the raid's Disarm and Dismantle casts on it (`disarms`, times), how many came
    while it held `fc.kill` (`kill`), its casts its script skips under a ranged disarm (all of them but the pet
    call) and its own damage to the raid by the cast that fired it, while one of those disarms held by
    `disarm_windows`, less its last DISARM_EDGE_MS (`after`, `damage_after`), or not (`other`, `damage_other`)."""
    roster = roster_guids(trace)
    casts = trace.of("cast")
    killed = kill_spans(trace)
    out = []
    for guid, entry in sorted(champions(trace).items()):
        if entry not in HUNTER_CHAMPIONS:
            continue
        disarms = [rec["t"] for rec in casts
                   if rec.get("tgt") == guid and rec.get("sp") in PEEL_DISARMS and rec.get("s") in roster
                   and not rec.get("tr")]
        windows = disarm_windows(disarms)
        fired: dict[int, list[int]] = collections.defaultdict(list)
        for rec in casts:
            if rec.get("s") == guid:
                fired[rec.get("sp")].append(rec["t"])
        for times in fired.values():
            times.sort()

        def disarmed(when: int) -> bool:
            return any(start <= when < stop - DISARM_EDGE_MS for start, stop in windows)

        def fired_at(rec: dict) -> int:
            times = fired.get(rec.get("sp"), [])
            at = bisect.bisect_right(times, rec["t"])
            return times[at - 1] if at else rec["t"]

        row = {"guid": guid, "disarms": disarms,
               "kill": sum(held_at(killed, when) == guid for when in disarms),
               "after": 0, "other": 0, "damage_after": 0, "damage_other": 0}
        for rec in casts:
            if rec.get("s") == guid and rec.get("sp") in RANGED_DISARM_GATED:
                row["after" if disarmed(rec["t"]) else "other"] += 1
        for rec in trace.of("dmg"):
            if rec.get("s") == guid and rec.get("d") in roster:
                row["damage_after" if disarmed(fired_at(rec)) else "damage_other"] += rec.get("a", 0)
        out.append(row)
    return out


def stance_swaps(trace: Trace) -> dict:
    """The DPS warriors' Defensive Stance swaps for the Hunter's Disarm, humans and tanks apart: `swaps`, each
    Defensive Stance cast from the pull; `disarmed`, those followed by the same warrior's Disarm within
    SWAP_DISARM_MS, `on_hunter` those on a Hunter champion; `back`, ms from each swap to that warrior's next Battle
    or Berserker Stance, None while none came. Also `uncovered`, ms of samples with a Hunter champion holding
    `fc.kill`, no rogue and no tank warrior of the roster alive."""
    out = {"swaps": 0, "disarmed": 0, "on_hunter": 0, "back": [], "uncovered": 0}
    if encounter_of(trace) != ENCOUNTER:
        return out
    roster = trace.header.get("roster", [])
    warriors = {m["g"] for m in roster if class_name(m.get("c")) == "warrior" and m.get("r") != "tank"
                and not m.get("h")}
    rogues = {m["g"] for m in roster if class_name(m.get("c")) == "rogue"}
    guard_tanks = {m["g"] for m in roster if class_name(m.get("c")) == "warrior" and m.get("r") == "tank"}
    hunters = {guid for guid, entry in champions(trace).items() if entry in HUNTER_CHAMPIONS}
    start = pull_start(trace)
    casts = sorted((rec for rec in trace.of("cast") if rec.get("s") in warriors and rec["t"] >= start
                    and not rec.get("tr")), key=lambda rec: rec["t"])
    for rec in casts:
        if rec.get("sp") != SPELL_DEFENSIVE_STANCE:
            continue
        out["swaps"] += 1
        later = [other for other in casts if other.get("s") == rec.get("s") and other["t"] > rec["t"]]
        disarm = next((other for other in later if other.get("sp") == SPELL_DISARM
                       and other["t"] - rec["t"] <= SWAP_DISARM_MS), None)
        if disarm:
            out["disarmed"] += 1
            out["on_hunter"] += disarm.get("tgt") in hunters
        back = next((other for other in later if other.get("sp") in BACK_STANCES), None)
        out["back"].append(back["t"] - rec["t"] if back else None)
    killed = kill_spans(trace)
    last = None
    for snap in frames(trace):
        when = snap["t"]
        step = when - last if last is not None and when - last <= CHASE_STEP_MS else 0
        last = when
        if when < start or held_at(killed, when) not in hunters:
            continue
        alive = {row[0] for row in snap.get("u", []) if row[5] > 0}
        if not alive & (rogues | guard_tanks):
            out["uncovered"] += step
    return out


def warrior_disarms(trace: Trace) -> list[dict]:
    """Per Warrior champion: `guid`, its Bladestorm casts (`bladestorms`) and the raid's Disarm, Dismantle
    and Psychic Horror casts on it (`disarms`), each a list of times."""
    roster = roster_guids(trace)
    out = []
    for guid, entry in sorted(champions(trace).items()):
        if entry not in WARRIOR_CHAMPIONS:
            continue
        casts = trace.of("cast")
        out.append({"guid": guid,
                    "bladestorms": [rec["t"] for rec in casts
                                    if rec.get("s") == guid and rec.get("sp") == SPELL_BLADESTORM],
                    "disarms": [rec["t"] for rec in casts if rec.get("tgt") == guid and rec.get("sp") in DISARMS
                                and rec.get("s") in roster and not rec.get("tr")]})
    return out


def freedom_rows(trace: Trace) -> tuple[list[dict], collections.Counter]:
    """`(roots, casts)`: every DK champion Chains of Ice landing on a raid member, `t`, `bot`, and `freed`, a
    raid Hand of Freedom on it within 4 s; and the raid's Hand of Freedom casts by target role, humans apart."""
    if encounter_of(trace) != ENCOUNTER:
        return [], collections.Counter()
    roster = roster_guids(trace)
    hands = []
    casts: collections.Counter = collections.Counter()
    for rec in trace.of("cast"):
        if rec.get("sp") != SPELL_HAND_OF_FREEDOM or rec.get("s") not in roster or rec.get("tr"):
            continue
        target = rec.get("tgt") or rec["s"]
        hands.append((rec["t"], target))
        casts["human" if target in trace.humans else trace.role(target)] += 1
    roots = [{"t": rec["t"], "bot": rec["d"],
              "freed": any(target == rec["d"] and 0 <= when - rec["t"] <= FREEDOM_WATCH_MS for when, target in hands)}
             for rec in trace.of("aura")
             if rec.get("sp") == SPELL_CHAMPION_CHAINS and not rec.get("r") and rec.get("d") in roster]
    return roots, casts


def show_peel(trace: Trace) -> None:
    print("PEEL")
    klass = classes(trace)
    snares = snare_casts(trace)
    if snares:
        print(f"  {len(snares)} snare(s) on champions, by spell and class (victim kites from it / on a tank /"
              " unknown; on a champion an ice duty holds in Chains of Ice), an ice duty's own Chains of Ice under"
              " --ice:")
        groups: dict[tuple[str, str], list[dict]] = collections.defaultdict(list)
        for row in snares:
            groups[(row["spell"], klass.get(row["by"], "?"))].append(row)
        for (spell, name), rows in sorted(groups.items()):
            needed = [row["needed"] for row in rows]
            print(f"    {spell:16} {name:12} {len(needed):3}  {needed.count(True)} / {needed.count(False)}"
                  f" / {needed.count(None)}; iced {sum(row['iced'] for row in rows)}")
    else:
        print("  no snare on a champion")
    holds = iced_holds(trace)
    if holds:
        grouped: dict[tuple[str, str], list[bool]] = collections.defaultdict(list)
        for row in holds:
            grouped[(row["spell"], klass.get(row["by"], "?"))].append(row["trinket"])
        print("  trinket poppers aimed at a champion an ice duty holds in Chains of Ice, by spell and class (its"
              " trinket after): " + ", ".join(f"{spell} {name} {len(popped)} ({sum(popped)})"
                                              for (spell, name), popped in sorted(grouped.items())))
    else:
        print("  no trinket popper aimed at a champion an ice duty holds in Chains of Ice")
    chases = full_speed_chases(trace)
    if chases:
        steps = sum(cell[0] for cell in chases.values())
        snared = sum(cell[1] for cell in chases.values())
        print(f"  full-speed chases, a melee champion out of its ice duty's Chains at {RUN_FULL_SPEED:.0f}+ yd/s"
              f" within {RUN_NEAR:.0f} yd of the raider it targets, no tank: {steps * RUN_STEP_MS / 1000:.1f} s,"
              f" snared in"
              f" the {RUN_SNARE_MS // 1000} s before {snared * RUN_STEP_MS / 1000:.1f} s ({snared / steps:.0%}); "
              + ", ".join(f"{trace.name(guid)} {cell[1] * RUN_STEP_MS / 1000:.1f} of"
                          f" {cell[0] * RUN_STEP_MS / 1000:.1f} s"
                          for guid, cell in sorted(chases.items(), key=lambda item: -item[1][0])))
    else:
        print("  full-speed chases: none")

    peels = peel_casts(trace)
    if peels:
        print(f"\n  {len(peels)} peel(s) on champions, by spell and class (on an {PEEL} duty / not; on a champion"
              " an ice duty holds in Chains of Ice):")
        counted: dict[tuple[str, str], list[dict]] = collections.defaultdict(list)
        for row in peels:
            counted[(row["spell"], klass.get(row["by"], "?"))].append(row)
        for (spell, name), rows in sorted(counted.items()):
            duty = [row["duty"] for row in rows]
            print(f"    {spell:16} {name:12} {len(duty):3}  {duty.count(True)} / {duty.count(False)};"
                  f" iced {sum(row['iced'] for row in rows)}")
    else:
        print(f"\n  no peel on a champion")
    peel_holds = duty_holds(trace, PEEL)
    print(f"  {PEEL} holds: {len(peel_holds)}")
    for row in warrior_disarms(trace):
        storms, disarms = row["bladestorms"], row["disarms"]
        first = ("; disarmed before the first Bladestorm: " + ("yes" if disarms and disarms[0] < storms[0] else "no")
                 if storms else "")
        print(f"  {trace.name(row['guid'])} (Warrior): Bladestorm {len(storms)}"
              + (f" (first {clock(storms[0])})" if storms else "")
              + f", disarms {len(disarms)}" + (f" (first {clock(disarms[0])})" if disarms else "") + first)
    for row in iced_disarms(trace):
        disarms = row["disarms"]
        print(f"  {trace.name(row['guid'])} (Tauren): Disarm or Dismantle while iced {len(disarms)}"
              + (f" (first {clock(disarms[0])})" if disarms else "")
              + f"; its disarm-gated casts while iced: {row['after']} within {DISARM_MS // 1000} s after one,"
              f" {row['other']} otherwise")
    for row in hunter_disarms(trace):
        disarms = row["disarms"]
        print(f"  {trace.name(row['guid'])} (Hunter): Disarm or Dismantle {len(disarms)}"
              + (f" (first {clock(disarms[0])}), {row['kill']} on the kill target" if disarms else "")
              + f"; his casts: {row['after']} while one held ({DISARM_MS // 1000} s, halved per DR step),"
              f" {row['other']} otherwise; his damage {row['damage_after'] / 1000:.0f}k while one held,"
              f" {row['damage_other'] / 1000:.0f}k otherwise")
    swaps = stance_swaps(trace)
    back = [ms for ms in swaps["back"] if ms is not None]
    back_text = (f"back to Battle or Berserker Stance after a median {statistics.median(back) / 1000:.1f} s"
                 f" (max {max(back) / 1000:.1f} s), {len(swaps['back']) - len(back)} never") if back else \
        "none back to Battle or Berserker Stance"
    print(f"  Hunter kill target with no rogue and no tank warrior alive: {swaps['uncovered'] / 1000:.1f} s;"
          f" DPS warrior Defensive Stance swaps {swaps['swaps']}, a Disarm within {SWAP_DISARM_MS // 1000} s after"
          f" {swaps['disarmed']} ({swaps['on_hunter']} on the Hunter)"
          + (f", {back_text}" if swaps["swaps"] else ""))

    externals = external_casts(trace)
    if externals:
        print(f"\n  {'external at':>11} {'spell':18} {'by':14} {'on':14} {'role':6} {'champions':>9}"
              f" {'died in 10 s':>12}")
        for row in externals:
            died = "yes" if row["died"] else "-"
            physical_on, caster_on = row["on"]
            reach = f"  Divine Guardian on {row['reach']}" if row["reach"] is not None else ""
            print(f"  {clock(row['t']):>11} {row['spell']:18} {trace.name(row['by'])[:14]:14}"
                  f" {trace.name(row['target'])[:14]:14} {trace.role(row['target']):6}"
                  f" {f'{physical_on}+{caster_on}':>9} {died:>12}{reach}")
    else:
        print("  no Hand of Protection, Pain Suppression, Guardian Spirit, Hand of Sacrifice, Lay on Hands or"
              " Divine Sacrifice on the raid")
    wide = raid_wide_casts(trace)
    print("  raid-wide: " + (", ".join(f"{name} {trace.name(by)} {clock(when)}" for when, by, name in wide)
                             or "none"))
    roots, hands = freedom_rows(trace)
    print(f"  DK champion Chains of Ice on the raid: {len(roots)}, freed by Hand of Freedom within"
          f" {FREEDOM_WATCH_MS // 1000} s: {sum(row['freed'] for row in roots)}; Hand of Freedom casts by target: "
          + (", ".join(f"{role} {count}" for role, count in sorted(hands.items())) or "none"))

    rezzes = battle_res_casts(trace)
    if rezzes:
        print(f"\n  {'rebirth at':>10} {'by':14} {'on':14} {'role':6} {'champions within 8 yd':>21}"
              f" {'died again':>10}")
        for row in rezzes:
            near = "-" if row["near"] is None else str(row["near"])
            again = "-" if row["again"] is None else f"+{row['again'] / 1000:.0f}s"
            print(f"  {clock(row['t']):>10} {trace.name(row['by'])[:14]:14} {trace.name(row['target'])[:14]:14}"
                  f" {trace.role(row['target']):6} {near:>21} {again:>10}")
    else:
        print("  no Rebirth")

    taunts = taunt_casts(trace)
    print("  taunts on champions: " + (", ".join(f"{name} {who} {count}" for (name, who), count
                                               in sorted(taunts.items())) or "none"))
    print("  a snare's victim is the champion's target in the last sample before the cast; disarms are casts,"
          " the disarm itself never shows on a champion; an external's champions are those targeting its"
          " target at the cast, physical + caster; champions round a Rebirth are counted at the target's"
          " death spot")


def fc_vetoes(trace: Trace) -> collections.Counter:
    return collections.Counter((rec.get("m"), rec.get("a")) for rec in trace.of("veto")
                               if rec.get("m") in FC_MULTIPLIERS)


def show_vetoes(trace: Trace) -> None:
    print("FACTION CHAMPIONS VETOES")
    counts = fc_vetoes(trace)
    if not counts:
        print(f"  none of the {len(FC_MULTIPLIERS)} multipliers and rules vetoed anything")
        return
    for multiplier in FC_MULTIPLIERS:
        rows = sorted(((count, action) for (name, action), count in counts.items() if name == multiplier),
                      reverse=True)
        if rows:
            print(f"  {multiplier}")
            for count, action in rows:
                print(f"    {count:5}  {action}")
    print("  veto rows, not ticks: one is written when the verdict changes and again every 10 s it holds")


def pack_anchor(trace: Trace) -> tuple[float, float] | None:
    """Where the champions landed: their centroid in the first snapshot from the pull."""
    targets = champions(trace)
    start = pull_start(trace)
    for snap in frames(trace):
        if snap["t"] < start:
            continue
        rows = live_rows(snap, targets)
        if rows:
            return (statistics.mean(row[1] for row in rows), statistics.mean(row[2] for row in rows))
    return None


def pack_centre(rows: list[list], anchor: tuple[float, float], kill: int) -> tuple[float, float] | None:
    """The middle of the champions within 25 yd of the landing spot, the kill target left out; of all the
    others when none is that close."""
    others = [row for row in rows if row[0] != kill]
    near = [row for row in others if distance(row, [0, *anchor]) <= BALL_ANCHOR_RADIUS]
    pick = near or others
    if not pick:
        return None
    return (statistics.mean(row[1] for row in pick), statistics.mean(row[2] for row in pick))


def ball_windows(trace: Trace) -> list[dict]:
    """Per 10 s from the pull: `start`, champion targets by role (`targets`, a Counter, `other` for
    anything not on the roster), and the median distance of live `ranged` and `heal` to the pack centre."""
    anchor = pack_anchor(trace)
    if anchor is None:
        return []
    targets = champions(trace)
    roster = roster_guids(trace)
    kill = kill_spans(trace)
    start = pull_start(trace)
    windows: dict[int, dict] = {}
    for snap in frames(trace):
        if snap["t"] < start:
            continue
        index = (snap["t"] - start) // BALL_WINDOW_MS
        window = windows.setdefault(index, {"start": start + index * BALL_WINDOW_MS,
                                            "targets": collections.Counter(), "ranged": [], "heal": []})
        rows = live_rows(snap, targets)
        for row in rows:
            victim = row[7] if len(row) > 7 else 0
            window["targets"][trace.role(victim) if victim in roster else "other"] += 1
        centre = pack_centre(rows, anchor, held_at(kill, snap["t"]))
        if centre is None:
            continue
        for row in live_rows(snap, roster):
            role = trace.role(row[0])
            if role in ("ranged", "heal"):
                window[role].append(distance(row, [0, *centre]))
    return [{**window, "ranged": statistics.median(window["ranged"]) if window["ranged"] else None,
             "heal": statistics.median(window["heal"]) if window["heal"] else None}
            for _, window in sorted(windows.items())]


def kill_isolation(trace: Trace) -> list[dict]:
    """Per kill target hold: `guid`, `start`, `stop`, the median distance to the pack centre (`pack`) and the
    share of its samples with no other champion healer within 40 yd (`clear`), None without samples."""
    anchor = pack_anchor(trace)
    if anchor is None:
        return []
    targets = champions(trace)
    healers = {guid for guid, _, healer in lineup(trace) if healer}
    out = []
    for guid, start, stop in kill_spans(trace):
        if not guid:
            continue
        gaps, clear = [], []
        for snap in frames(trace):
            if not start <= snap["t"] < stop:
                continue
            rows = live_rows(snap, targets)
            row = next((row for row in rows if row[0] == guid), None)
            centre = pack_centre(rows, anchor, guid)
            if row is None or centre is None:
                continue
            gaps.append(distance(row, [0, *centre]))
            clear.append(all(distance(row, other) > BALL_HEAL_REACH
                             for other in rows if other[0] in healers and other[0] != guid))
        out.append({"guid": guid, "start": start, "stop": stop,
                    "pack": statistics.median(gaps) if gaps else None,
                    "clear": sum(clear) / len(clear) if clear else None})
    return out


def escapee_seconds(trace: Trace) -> dict[int, float]:
    """Per champion, seconds spent past 20 yd of where the pack landed while neither iced nor on a tank at that
    sample."""
    anchor = pack_anchor(trace)
    if anchor is None:
        return {}
    targets = champions(trace)
    start = pull_start(trace)
    duties = ice_duties(trace)
    out: dict[int, float] = collections.defaultdict(float)
    previous = None
    for snap in frames(trace):
        if snap["t"] < start:
            continue
        if previous is not None:
            step = (snap["t"] - previous) / 1000
            for row in live_rows(snap, targets):
                victim = row[7] if len(row) > 7 else 0
                held = trace.role(victim) == "tank" or iced_at(duties, row[0], snap["t"])
                if distance(row, [0, *anchor]) > BALL_ESCAPE and not held:
                    out[row[0]] += step
        previous = snap["t"]
    return dict(out)


def champion_trinkets(trace: Trace) -> list[tuple[int, int]]:
    """`(t, champion)` for each champion PvP trinket cast."""
    targets = champions(trace)
    return [(rec["t"], rec.get("s")) for rec in trace.of("cast")
            if rec.get("sp") == SPELL_PVP_TRINKET and rec.get("s") in targets]


def duty_holds(trace: Trace, key: str) -> list[dict]:
    """Each hold of a per-bot probe: `bot`, `value`, `start`, `stop`."""
    out = []
    for bot, spans in holder_spans(trace, key, pull_end(trace)).items():
        for value, start, stop in spans:
            if str(value) not in ("", "0"):
                out.append({"bot": bot, "value": value, "start": start, "stop": stop})
    return sorted(out, key=lambda row: (row["start"], row["bot"]))


def first_engage(trace: Trace) -> dict | None:
    """The raid's first cast on a champion: `t`, `by` (the roster member, a pet's owner), `spell`, `target`."""
    targets = champions(trace)
    found = None
    for rec in trace.of("cast"):
        caster = raid_caster(trace, rec.get("s"))
        if rec.get("tr") or rec.get("tgt") not in targets or caster is None:
            continue
        if found is None or rec["t"] < found["t"]:
            found = {"t": rec["t"], "by": caster, "spell": rec.get("sp"), "target": rec["tgt"]}
    return found


def first_picks(trace: Trace) -> list[tuple[int, int, int]]:
    """`(t, champion, victim)` for each champion's first sampled target on the roster, in time order."""
    targets = champions(trace)
    roster = roster_guids(trace)
    seen: dict[int, tuple[int, int]] = {}
    for snap in frames(trace):
        for row in live_rows(snap, targets):
            victim = row[7] if len(row) > 7 else 0
            if row[0] not in seen and victim in roster:
                seen[row[0]] = (snap["t"], victim)
    return sorted((when, guid, victim) for guid, (when, victim) in seen.items())


def ice_duties(trace: Trace) -> list[tuple[int, int, int, int, list[int]]]:
    """`(dk, champion, start, stop, casts)` per `fc.ice` span, casts being the DK's Chains of Ice on the champion
    inside it."""
    chains = [(rec["t"], rec.get("s"), rec.get("tgt")) for rec in trace.of("cast")
              if rec.get("sp") == SPELL_CHAINS_OF_ICE]
    out = []
    for hold in duty_holds(trace, ICE):
        champion = as_guid(hold["value"])
        casts = [when for when, by, target in chains
                 if by == hold["bot"] and target == champion and hold["start"] <= when <= hold["stop"]]
        out.append((hold["bot"], champion, hold["start"], hold["stop"], casts))
    return out


def iced_at(duties: list, champion: int, when: int) -> bool:
    """A duty's Chains of Ice is on the champion: one of its DK's casts inside the duty in the 10 s before."""
    return any(iced == champion and start <= when <= stop and any(cast_at <= when < cast_at + CHAINS_MS
                                                                  for cast_at in casts)
               for _, iced, start, stop, casts in duties)


def covered_spans(casts: list[int], length: int, start: int, stop: int) -> list[tuple[int, int]]:
    """The union of `[cast, cast + length)` over the casts, clipped to `[start, stop)`, in order."""
    spans: list[tuple[int, int]] = []
    for cast_at in sorted(casts):
        low, high = max(cast_at, start), min(cast_at + length, stop)
        if low >= high:
            continue
        if spans and low <= spans[-1][1]:
            spans[-1] = (spans[-1][0], max(spans[-1][1], high))
        else:
            spans.append((low, high))
    return spans


def longest_gap(spans: list[tuple[int, int]], start: int, stop: int) -> int:
    """The longest stretch of `[start, stop)` outside the spans, ms."""
    edges = [start] + [edge for span in spans for edge in span] + [stop]
    return max((edges[index + 1] - edges[index] for index in range(0, len(edges), 2)), default=0)


def champion_kills(trace: Trace, champion: int, deaths: list[tuple[int, int]], start: int, stop: int) -> list[int]:
    """The roster deaths inside `[start, stop]` the champion, its pets included, did KILL_SHARE or more of the
    damage to in the DEATH_DAMAGE_MS before."""
    out = []
    for when, guid in deaths:
        if not start <= when <= stop:
            continue
        hits = [(trace.owners.get(rec.get("s"), rec.get("s")), rec.get("a", 0)) for rec in trace.of("dmg")
                if rec.get("d") == guid and when - DEATH_DAMAGE_MS <= rec["t"] <= when]
        total = sum(amount for _, amount in hits)
        if total and sum(amount for source, amount in hits if source == champion) >= KILL_SHARE * total:
            out.append(guid)
    return out


def ice_rows(trace: Trace) -> list[dict]:
    """Each `fc.ice` span: `bot` (the DK), `champion`, `start`, `stop`, `reason` (its `fc.iceoff` at the stop, None
    without one); `casts`, the DK's Chains of Ice on the champion inside it, and over the span `uptime` and
    `strong`, the share inside 10 s and 5 s of one (None for an empty span), and `gap`, the longest stretch with
    none, ms; `spent`, a Counter of the DK's Frost spenders cast inside it, Chains of Ice on another target
    included; over the champion's live samples, `moved`, its median travel over 10 s (None with no pair that far
    apart), `on`, the share with the DK as target (None without samples), and `others`, its other targets ->
    seconds, a sample counting until the next one; `kills`, the deaths it caused in the span (`champion_kills`);
    `dk_died`, a death of the DK inside the span, and `died`, the champion leaving the snapshots mid-fight by its
    end or the span open at a kill; `walls`, the DK's `fc.wall` holds taken on the champion, `walls_due` those
    with no Chains of Ice of its own on it in the CHAINS_DUE_MS before, and `grips`, its Death Grips on it."""
    duties = ice_duties(trace)
    if not duties:
        return []
    snaps = frames(trace)
    stamps = snap_stamps(trace)
    seen = Samples(trace)
    last = seen.stamps[-1] if seen.stamps else pull_end(trace)
    end = pull_end(trace)
    # a kill leaves the last duties open to the end, and those champions are dead either way
    killed = bool(trace.of("end")) and trace.of("end")[-1].get("out") == "kill"
    deaths = [(rec["t"], rec["g"]) for rec in combat_deaths(trace)]
    offs = [(rec["t"], rec["g"], str(rec.get("txt", ""))) for rec in notes(trace, ICE_OFF)]
    walls = [(rec["t"], rec["g"], as_guid(rec.get("txt"))) for rec in notes(trace, WALL)]
    out = []
    for dk, champion, start, stop, casts in duties:
        spans = covered_spans(casts, CHAINS_MS, start, stop)
        strong = covered_spans(casts, CHAINS_STRONG_MS, start, stop)
        length = stop - start
        spent: collections.Counter = collections.Counter()
        grips = 0
        for rec in trace.of("cast"):
            if rec.get("s") != dk or rec.get("tr") or not start <= rec["t"] <= stop:
                continue
            if rec.get("sp") in FROST_SPENDERS:
                spent[FROST_SPENDERS[rec["sp"]]] += 1
            elif rec.get("sp") == SPELL_CHAINS_OF_ICE and rec.get("tgt") != champion:
                spent["Chains of Ice"] += 1
            elif rec.get("sp") == SPELL_DEATH_GRIP and rec.get("tgt") == champion:
                grips += 1
        held = [when for when, guid, target in walls if guid == dk and target == champion and start <= when <= stop]
        due = [when for when in held if not any(cast_at <= when < cast_at + CHAINS_DUE_MS for cast_at in casts)]
        on = total = 0
        others: collections.Counter = collections.Counter()
        track: list[tuple[int, float, float]] = []
        for index in range(bisect.bisect_left(stamps, start), bisect.bisect_left(stamps, stop)):
            rows = {row[0]: row for row in snaps[index].get("u", [])}
            row = rows.get(champion)
            if row is None or row[5] <= 0:
                continue
            total += 1
            track.append((stamps[index], row[1], row[2]))
            victim = row[7] if len(row) > 7 else 0
            if victim == dk:
                on += 1
            elif victim:
                until = min(stamps[index + 1] if index + 1 < len(stamps) else stop, stop)
                others[victim] += (until - stamps[index]) / 1000
        times = [when for when, _, _ in track]
        travel = []
        for when, x, y in track:
            later = bisect.bisect_left(times, when + ICE_MOVE_MS)
            if later < len(track):
                travel.append(math.hypot(track[later][1] - x, track[later][2] - y))
        gone = seen.last_seen(champion)
        out.append({
            "bot": dk,
            "champion": champion,
            "start": start,
            "stop": stop,
            "reason": next((reason for when, guid, reason in offs if guid == dk and abs(when - stop) <= 50), None),
            "casts": len(casts),
            "uptime": sum(high - low for low, high in spans) / length if length else None,
            "strong": sum(high - low for low, high in strong) / length if length else None,
            "gap": longest_gap(spans, start, stop),
            "spent": spent,
            "moved": statistics.median(travel) if travel else None,
            "on": on / total if total else None,
            "others": others,
            "kills": champion_kills(trace, champion, deaths, start, stop),
            "dk_died": any(guid == dk and start <= when <= stop for when, guid in deaths),
            "died": (killed and stop >= end)
                    or (gone is not None and gone + GONE_SLACK_MS < last and start <= gone <= stop + GONE_SLACK_MS),
            "walls": len(held),
            "walls_due": len(due),
            "grips": grips,
        })
    return out


def share(value: float | None) -> str:
    return "-" if value is None else f"{100 * value:.0f}%"


def show_ice(trace: Trace) -> None:
    print("ICE DUTIES")
    rows = ice_rows(trace)
    dks = sorted({row["bot"] for row in rows}, key=trace.name)
    print(f"  {ICE}: " + (", ".join(trace.name(guid) for guid in dks) if dks else "none"))
    if rows:
        print(f"\n  {'DK':14} {'champion':20} {'spec':12} {'from':>9} {'length':>7} {'casts':>5} {'uptime':>6}"
              f" {'strong':>6} {'gap':>6} {'moved':>5} {'on DK':>5} {'DK died':>7} {'dead':>4}  end")
    for row in rows:
        moved = "-" if row["moved"] is None else f"{row['moved']:.1f}"
        print(f"  {trace.name(row['bot'])[:14]:14} {trace.name(row['champion'])[:20]:20}"
              f" {spec(trace, row['champion'])[:12]:12} {clock(row['start']):>9}"
              f" {(row['stop'] - row['start']) / 1000:6.1f}s {row['casts']:5} {share(row['uptime']):>6}"
              f" {share(row['strong']):>6} {row['gap'] / 1000:5.1f}s {moved:>5} {share(row['on']):>5}"
              f" {'yes' if row['dk_died'] else '-':>7} {'yes' if row['died'] else '-':>4}  {row['reason'] or '-'}")
        spent = ", ".join(f"{name} {count}" for name, count in row["spent"].most_common())
        others = ", ".join(f"{trace.name(guid)} {seconds:.1f}s" for guid, seconds in row["others"].most_common())
        kills = ", ".join(trace.name(guid) for guid in row["kills"])
        print(f"      spent {spent or 'none'}; other victims {others or 'none'}; killed {kills or 'none'};"
              f" wall holds {row['walls']}, Chains due {row['walls_due']}, grips {row['grips']}")
    iced = {row["champion"] for row in rows}
    never = [guid for guid, name, _ in lineup(trace) if name in MELEE_SPECS and guid not in iced]
    print("\n  melee champions never iced: " + (", ".join(trace.name(guid) for guid in never) if never else "none"))
    uptimes = [row["uptime"] for row in rows if row["uptime"] is not None]
    print(f"  uptime, median over the duties: {share(statistics.median(uptimes) if uptimes else None)}")
    print(f"  uptime is the share of the duty inside {CHAINS_MS // 1000} s of the DK's Chains of Ice on its champion,"
          f" strong inside {CHAINS_STRONG_MS // 1000} s, the slow's 45%+ part, gap the longest stretch with none;"
          f" spent counts the DK's Frost spenders in the duty, Chains of Ice on another target included, and wants"
          f" none; moved is the champion's median travel over {ICE_MOVE_MS // 1000} s in yd; on DK the share of its"
          f" live samples with the DK as target; killed the deaths it did {KILL_SHARE:.0%} or more of the damage in"
          f" the {DEATH_DAMAGE_MS // 1000} s before; wall holds are the DK's {WALL} holds taken on its champion,"
          f" Chains due those with none of its Chains of Ice on it in the {CHAINS_DUE_MS // 1000} s before, which"
          f" want none, grips its Death Grips on it; end is the {ICE_OFF} reason the duty ended on")


def dot_casters(trace: Trace) -> dict[int, str]:
    """guid -> spec for the roster's DOT_SPECS: off the talent tab, before schema v20 off a cast only that spec has."""
    if encounter_of(trace) != ENCOUNTER:
        return {}
    klass = classes(trace)
    seen: dict[int, set[int]] = collections.defaultdict(set)
    for rec in trace.of("cast"):
        if rec.get("sp") in DOT_SPEC_CASTS:
            seen[rec.get("s")].add(rec["sp"])
    out = {}
    for guid in roster_guids(trace):
        if trace.role(guid) == "heal":
            continue
        name = DOT_SPECS.get((klass.get(guid), trace.specs[guid])) if guid in trace.specs else next(
            (DOT_SPEC_CASTS[spell] for spell in sorted(seen.get(guid, ()))), None)
        if name:
            out[guid] = name
    return out


def ice_named(duties: list, champion: int, low: int, high: int) -> bool:
    """An ice duty names the champion at some point of `[low, high]`, its Chains of Ice on or not."""
    return any(named == champion and start <= high and low <= stop for _, named, start, stop, _ in duties)


def dot_casts(trace: Trace) -> list[dict]:
    """Each DOTS cast of a `dot_casters` bot on a champion: `t`, `by`, `spell`, `target`, `land`, `until`, the
    spell's length after it, `on`, and `held`, the breakable CC on the target as it landed, None without one.
    `on` is `kill` or `iced` when the latch or an ice duty held the champion between SWITCH_SLACK_MS before the
    start and the landing, else `outside`."""
    casters = dot_casters(trace)
    if not casters:
        return []
    targets = champions(trace)
    kills = kill_spans(trace)
    duties = ice_duties(trace)
    held = {guid: [(CC_SPELLS.get(as_guid(value), PEEL_SPELLS.get(as_guid(value))), start, stop)
                   for value, start, stop in spans]
            for guid, spans in holder_spans(trace, CC_AURA, pull_end(trace)).items()}
    out = []
    for rec in trace.of("cast"):
        caster, target = rec.get("s"), rec.get("tgt")
        if rec.get("tr") or rec.get("sp") not in DOTS or caster not in casters or target not in targets:
            continue
        name, length = DOTS[rec["sp"]]
        low, land = rec["t"] - SWITCH_SLACK_MS, rec["t"] + (rec.get("ct") or 0)
        if any(guid == target and start <= land and low < stop for guid, start, stop in kills):
            on = "kill"
        else:
            on = "iced" if ice_named(duties, target, low, land) else "outside"
        out.append({"t": rec["t"], "by": caster, "spell": name, "target": target, "land": land,
                    "until": land + length, "on": on,
                    "held": next((cc for cc, start, stop in held.get(target, ())
                                  if cc in DOT_BROKEN_CC and start <= land < stop), None)})
    return out


def dot_rows(trace: Trace, casts: list[dict] | None = None) -> list[dict]:
    """Per `dot_casters` bot and DoT it cast on a champion: `by`, `spec`, `spell`, `kill`, `iced` and `outside`
    casts, and over the bot's live samples from the pull times the champions an ice duty names off the latch,
    `named` samples, `reach`, the share within SPELL_REACH, `up`, the share with the DoT on, and `up_reach`, that
    share of the samples in reach (None without any)."""
    casts = dot_casts(trace) if casts is None else casts
    casters = dot_casters(trace)
    targets = champions(trace)
    kills = kill_spans(trace)
    duties = ice_duties(trace)
    start, end = pull_start(trace), pull_end(trace)
    spans: dict[tuple[int, str], dict[int, list[tuple[int, int]]]] = {}
    counts: dict[tuple[int, str], collections.Counter] = {}
    for row in casts:
        key = (row["by"], row["spell"])
        spans.setdefault(key, collections.defaultdict(list))[row["target"]].append((row["land"], row["until"]))
        counts.setdefault(key, collections.Counter())[row["on"]] += 1
    tally = {key: [0, 0, 0, 0] for key in spans}
    for snap in frames(trace):
        when = snap["t"]
        if not start <= when < end:
            continue
        kill = held_at(kills, when)
        named = [row for row in live_rows(snap, targets) if row[0] != kill and ice_named(duties, row[0], when, when)]
        if not named:
            continue
        rows = {row[0]: row for row in live_rows(snap, casters)}
        for (bot, spell), cell in tally.items():
            if bot not in rows:
                continue
            for champion in named:
                near = distance(rows[bot], champion) <= SPELL_REACH
                up = any(low <= when < high for low, high in spans[(bot, spell)][champion[0]])
                cell[0] += 1
                cell[1] += near
                cell[2] += up
                cell[3] += near and up
    out = []
    for (bot, spell), (samples, near, up, both) in tally.items():
        count = counts[(bot, spell)]
        out.append({"by": bot, "spec": casters[bot], "spell": spell, "kill": count["kill"], "iced": count["iced"],
                    "outside": count["outside"], "named": samples, "reach": near / samples if samples else None,
                    "up": up / samples if samples else None, "up_reach": both / near if near else None})
    return sorted(out, key=lambda row: (row["spec"], row["by"], row["spell"]))


def raid_controls(trace: Trace) -> set[tuple[int, int, str, int]]:
    """`(t, by, spell, target)` of each raid CC_SPELLS cast at a target and each `peel_casts` row."""
    roster = roster_guids(trace)
    out = {(rec["t"], rec["s"], CC_SPELLS[rec["sp"]], rec["tgt"]) for rec in trace.of("cast")
           if not rec.get("tr") and rec.get("sp") in CC_SPELLS and rec.get("s") in roster and rec.get("tgt")}
    return out | {(row["t"], row["by"], row["spell"], row["target"]) for row in peel_casts(trace)}


def dotted_controls(trace: Trace, casts: list[dict] | None = None) -> list[dict]:
    """Each raid control a DoT breaks, cast on a champion off the latch while a `dot_casts` DoT ran on it: `t`, `by`,
    `spell`, `target` and `dots`, the DoTs' names."""
    casts = dot_casts(trace) if casts is None else casts
    if not casts:
        return []
    kills = kill_spans(trace)
    out = []
    for when, caster, spell, target in sorted(raid_controls(trace)):
        if spell not in DOT_BROKEN_CC or held_at(kills, when) == target:
            continue
        dots = sorted({row["spell"] for row in casts if row["target"] == target and row["land"] <= when < row["until"]})
        if dots:
            out.append({"t": when, "by": caster, "spell": spell, "target": target, "dots": dots})
    return out


def champion_health_lost(trace: Trace) -> dict[int, tuple[float, float]]:
    """Per champion, health lost from the pull while it was the kill target and while it wasn't, each drop between
    two of its samples; one the latch held at either end counts as on it."""
    if encounter_of(trace) != ENCOUNTER:
        return {}
    kills = kill_spans(trace)
    samples = Samples(trace)
    start, end = pull_start(trace), pull_end(trace) + 1
    out = {}
    for guid in champions(trace):
        lost = [0.0, 0.0]
        rows = samples.rows.get(guid, ([], []))
        pairs = [(when, row) for when, row in zip(*rows) if start <= when < end]
        for (before, was), (after, now) in zip(pairs, pairs[1:]):
            drop = was[5] - now[5]
            if drop > 0:
                off = guid not in (held_at(kills, before), held_at(kills, after))
                lost[off] += drop / 100 * (trace.maxhp_at(guid, before) or 0)
        if any(lost):
            out[guid] = (lost[0], lost[1])
    return out


def off_latch_control(trace: Trace) -> dict[str, tuple[int, int]]:
    """Per CONTROL_GROUPS name, `(controlled, samples)` over its champions' live samples from the pull off the latch:
    a CC in `fc.ccaura` or fleeing."""
    if encounter_of(trace) != ENCOUNTER:
        return {}
    group = {guid: "healers" if healer else CONTROL_GROUPS.get(name) for guid, name, healer in lineup(trace)}
    kills = kill_spans(trace)
    auras = {guid: [(1, start, stop) for value, start, stop in spans if as_guid(value)]
             for guid, spans in holder_spans(trace, CC_AURA, pull_end(trace)).items()}
    start, end = pull_start(trace), pull_end(trace)
    out: dict[str, list[int]] = {}
    for snap in frames(trace):
        when = snap["t"]
        if not start <= when < end:
            continue
        kill = held_at(kills, when)
        for row in live_rows(snap, group):
            if row[0] == kill or not group[row[0]]:
                continue
            cell = out.setdefault(group[row[0]], [0, 0])
            fleeing = len(row) > MOVEGEN_COLUMN and row[MOVEGEN_COLUMN] == FLEEING
            cell[0] += fleeing or bool(held_at(auras.get(row[0], ()), when))
            cell[1] += 1
    return {name: (held, total) for name, (held, total) in out.items()}


def dot_chases(trace: Trace) -> list[dict]:
    """Per `dot_casters` bot, then the other ranged damage dealers together (`by` 0): `spec`, `samples`, its live ones
    from the pull with a melee champion alive, `aimed`, the share with a melee champion after it, and `contact`,
    that champion within CONTACT_YD."""
    casters = dot_casters(trace)
    if not casters:
        return []
    melee = {guid for guid in champions(trace) if spec(trace, guid) in MELEE_SPECS}
    ranged = {guid for guid in roster_guids(trace) if trace.role(guid) == "ranged"}
    start, end = pull_start(trace), pull_end(trace)
    cells: dict[int, list[int]] = {}
    for snap in frames(trace):
        if not start <= snap["t"] <= end:
            continue
        champs = [row for row in live_rows(snap, melee) if len(row) > 7]
        if not champs:
            continue
        for row in live_rows(snap, ranged | set(casters)):
            cell = cells.setdefault(row[0] if row[0] in casters else 0, [0, 0, 0])
            gaps = [distance(row, champ) for champ in champs if champ[7] == row[0]]
            cell[0] += 1
            cell[1] += bool(gaps)
            cell[2] += any(gap <= CONTACT_YD for gap in gaps)
    rows = [{"by": guid, "spec": casters.get(guid, "other ranged"), "samples": total, "aimed": aimed / total,
             "contact": contact / total} for guid, (total, aimed, contact) in cells.items()]
    return sorted(rows, key=lambda row: (not row["by"], row["spec"], row["by"]))


def show_dots(trace: Trace) -> None:
    print("DOTS")
    casts = dot_casts(trace)
    rows = dot_rows(trace, casts)
    if rows:
        print(f"  {'bot':14} {'spec':11} {'DoT':20} {'kill':>4} {'iced':>4} {'outside':>7} {'named':>6} {'reach':>5}"
              f" {'up':>4} {'up in reach':>11}")
        for row in rows:
            print(f"  {trace.name(row['by'])[:14]:14} {row['spec']:11} {row['spell']:20} {row['kill']:4}"
                  f" {row['iced']:4} {row['outside']:7} {row['named']:6} {share(row['reach']):>5} {share(row['up']):>4}"
                  f" {share(row['up_reach']):>11}")
    else:
        print("  no DoT of a warlock, Shadow Priest or Balance druid on a champion")
    stray = [row for row in casts if row["on"] == "outside" or (row["held"] and row["on"] != "kill")]
    print(f"\n  off the rule or on our breakable CC: {len(stray)} of {len(casts)}")
    for row in stray:
        print(f"    {clock(row['t']):>9} {trace.name(row['by'])[:14]:14} {row['spell']:20}"
              f" {trace.name(row['target'])[:20]:20} {spec(trace, row['target']):20} {row['held'] or row['on']}")
    broken = collections.Counter(row["spell"] for row in dotted_controls(trace, casts))
    print("  breakable control cast on a champion one of these DoTs ran on: "
          + ", ".join([str(sum(broken.values()))] + [f"{name} {count}" for name, count in broken.most_common()]))
    lost = champion_health_lost(trace)
    total = sum(on + off for on, off in lost.values())
    aside = sorted(((off, spec(trace, guid)) for guid, (_, off) in lost.items() if off), reverse=True)
    print(f"  champion health lost off the kill target: "
          f"{share(sum(off for off, _ in aside) / total if total else None)} of {total / 1_000_000:.1f}M"
          + "".join(f", {name} {off / 1_000_000:.1f}M" for off, name in aside[:4]))
    held = off_latch_control(trace)
    print("  under control off the latch: "
          + (", ".join(f"{name} {share(on / samples)} of {samples}" for name, (on, samples) in sorted(held.items()))
             or "no sample"))
    for row in dot_chases(trace):
        who = trace.name(row["by"]) if row["by"] else "-"
        print(f"  chased: {who[:14]:14} {row['spec']:12} {share(row['aimed']):>4} of {row['samples']} samples,"
              f" {share(row['contact']):>4} in contact")
    print(f"  named counts the bot's live samples per champion an ice duty names off the latch, reach the share within"
          f" {SPELL_REACH:.0f} yd, up the share inside the spell's length after a cast on it: a cast row is the cast's"
          f" start, so a broken or missed one counts and up is an upper bound; outside is a champion neither the latch"
          f" nor an ice duty held from {SWITCH_SLACK_MS / 1000:.1f} s before the start to the landing; health lost is"
          f" net of healing between two samples; control is {CC_AURA} or moveGen {FLEEING}, chased a melee champion"
          f" with the bot as target, contact it within {CONTACT_YD:.0f} yd")


def stand_rows(trace: Trace) -> list[dict]:
    """Per bot with a stand move (the old layout, the Cyclone stand or a step off): `bot`, `moves` (those move
    rows), `jumps` (targets 5+ yd off the one before), and `path` and `net`, its snapshot path and end-to-end
    distance from its first such move to the pull's end."""
    end = pull_end(trace)
    targets: dict[int, list[tuple[int, float, float]]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("by") in STAND_ACTIONS and rec["t"] <= end:
            targets[rec["g"]].append((rec["t"], rec["x"], rec["y"]))
    if not targets:
        return []
    snaps = frames(trace)
    out = []
    for bot, moves in sorted(targets.items()):
        jumps = sum(1 for a, b in zip(moves, moves[1:]) if math.hypot(a[1] - b[1], a[2] - b[2]) >= SLOT_JUMP)
        spots = [(row[1], row[2]) for snap in snaps if moves[0][0] <= snap["t"] <= end
                 for row in live_rows(snap, {bot})]
        path = sum(math.dist(a, b) for a, b in zip(spots, spots[1:]))
        net = math.dist(spots[0], spots[-1]) if len(spots) > 1 else 0.0
        out.append({"bot": bot, "moves": len(moves), "jumps": jumps, "path": path, "net": net})
    return out


def healer_activity(trace: Trace) -> list[dict]:
    """Per roster healer: `bot`, `samples` (its live snapshot rows over the pull) and the share of them
    `moving` and `casting`; from the first `fc.kill` hold, the engage, `first` (ms to its first untriggered cast
    on a raid member, None for none) and `opening`, its moving share in the OPENING_MS after (None without a
    hold or a sample)."""
    if encounter_of(trace) != ENCOUNTER:
        return []
    start, end = pull_start(trace), pull_end(trace)
    roster = roster_guids(trace)
    healers = {guid for guid in roster if trace.role(guid) == "heal"}
    engage = next((begin for guid, begin, _ in kill_spans(trace) if guid), None)
    counts = {guid: [0, 0, 0, 0, 0] for guid in healers}
    for snap in frames(trace):
        if not start <= snap["t"] <= end:
            continue
        opening = engage is not None and engage <= snap["t"] < engage + OPENING_MS
        for row in live_rows(snap, healers):
            count = counts[row[0]]
            moving = len(row) > 8 and bool(row[8])
            count[0] += 1
            count[1] += moving
            count[2] += len(row) > 10 and bool(row[10])
            count[3] += opening
            count[4] += opening and moving
    first: dict[int, int] = {}
    if engage is not None:
        for rec in trace.of("cast"):
            bot = rec.get("s")
            if bot in healers and bot not in first and not rec.get("tr") and rec.get("tgt") in roster \
                    and rec["t"] >= engage:
                first[bot] = rec["t"] - engage
    return [{"bot": guid, "samples": n, "moving": moving / n, "casting": casting / n, "first": first.get(guid),
             "opening": early_moving / early if early else None}
            for guid, (n, moving, casting, early, early_moving) in sorted(counts.items()) if n]


def mover_rows(trace: Trace) -> list[dict]:
    """Per roster healer and ranged bot: `bot`, `samples` (its live snapshot rows over the pull), `moving` (the
    share of them moving) and `by`, a Counter of moving samples by the mover of its last accepted move row
    within MOVER_WINDOW_MS, `none` without one."""
    if encounter_of(trace) != ENCOUNTER:
        return []
    start, end = pull_start(trace), pull_end(trace)
    bots = {guid for guid in roster_guids(trace) if trace.role(guid) in ("heal", "ranged")}
    timeline = sorted([("move", rec["t"], rec) for rec in trace.of("move")
                       if rec.get("g") in bots and rec.get("ok") and start <= rec["t"] <= end]
                      + [("snap", snap["t"], snap) for snap in frames(trace) if start <= snap["t"] <= end],
                      key=lambda item: (item[1], item[0] == "snap"))
    last: dict[int, tuple[int, str]] = {}
    rows = {guid: {"bot": guid, "samples": 0, "moving": 0, "by": collections.Counter()} for guid in bots}
    for kind, when, rec in timeline:
        if kind == "move":
            last[rec["g"]] = (when, rec.get("by") or rec.get("k") or "?")
            continue
        for row in live_rows(rec, bots):
            out = rows[row[0]]
            out["samples"] += 1
            if len(row) > 8 and row[8]:
                out["moving"] += 1
                move = last.get(row[0])
                out["by"][move[1] if move and when - move[0] <= MOVER_WINDOW_MS else "none"] += 1
    return [{**row, "moving": row["moving"] / row["samples"]}
            for _, row in sorted(rows.items()) if row["samples"]]


def heal_output(trace: Trace) -> dict:
    """Over the pull: `secs`, the raid's `taken` (damage rows on roster members) and `healed` (effective, amount
    less overheal, by roster members), and `healers`, effective healing per roster healer, most first."""
    if encounter_of(trace) != ENCOUNTER:
        return {}
    start, end = pull_start(trace), pull_end(trace)
    roster = roster_guids(trace)
    taken = 0
    healed: collections.Counter = collections.Counter()
    for rec in trace.of("dmg"):
        if rec.get("d") in roster and start <= rec["t"] <= end:
            taken += rec.get("a", 0)
    for rec in trace.of("heal"):
        if rec.get("s") in roster and start <= rec["t"] <= end:
            healed[rec["s"]] += rec.get("a", 0) - rec.get("oh", 0)
    return {"secs": max(end - start, 1) / 1000, "taken": taken, "healed": sum(healed.values()),
            "healers": [(guid, amount) for guid, amount in healed.most_common() if trace.role(guid) == "heal"]}


def nitro_rows(trace: Trace) -> list[dict]:
    """Every raid Nitro Boosts use: `t`, `bot`, `reason`, the text of the bot's `fc.nitro` note nearest it
    within 1 s or `walk` without one, `hp`, the bot's health in the last sample at or before it, the bot's
    move row nearest it within 1 s (`by` its action, `dist` the distance to its target from that sample), None
    without one; `travel`, how far the bot got by the last sample at or before 5 s on, and `chaser`, the nearest
    melee champion that had it as target at the use then, each None once the bot is dead or without a sample;
    `still`, one of those still on it 9 s on, None without any or once the bot is dead; and `heal`, the bot's
    `healer_gap` 5 s on."""
    if encounter_of(trace) != ENCOUNTER:
        return []
    roster = roster_guids(trace)
    moves = list(trace.of("move"))
    runs = [(rec["t"], rec.get("g"), str(rec.get("txt", ""))) for rec in notes(trace, NITRO)]
    out = []
    for rec in trace.of("cast"):
        if rec.get("sp") != SPELL_NITRO or rec.get("s") not in roster:
            continue
        bot = rec["s"]
        why = [(abs(when - rec["t"]), text) for when, guid, text in runs
               if guid == bot and abs(when - rec["t"]) <= NITRO_MOVE_MS]
        near = [move for move in moves if move.get("g") == bot and abs(move["t"] - rec["t"]) <= NITRO_MOVE_MS]
        move = min(near, key=lambda move: abs(move["t"] - rec["t"])) if near else None
        snap = snap_at(trace, rec["t"])
        me = next(iter(live_rows(snap, {bot})), None) if snap else None
        later_snap = snap_at(trace, rec["t"] + NITRO_RUN_MS)
        later = {unit[0]: unit for unit in later_snap.get("u", [])} if later_snap else {}
        there = later.get(bot) if later.get(bot) and later[bot][5] > 0 else None
        chase = chase_after(trace, bot, rec["t"])
        chasers = [unit[0] for unit in (snap.get("u", []) if snap else [])
                   if unit[5] > 0 and len(unit) > 7 and unit[7] == bot and spec(trace, unit[0]) in MELEE_SPECS]
        dists = [distance(there, later[guid]) for guid in chasers if there and guid in later and later[guid][5] > 0]
        out.append({"t": rec["t"], "bot": bot, "reason": min(why)[1] if why else "walk",
                    "hp": me[5] if me else None, "by": move.get("by") if move else None,
                    "dist": math.hypot(me[1] - move["x"], me[2] - move["y"]) if move and me else None,
                    "travel": distance(me, there) if me and there else None,
                    "chaser": min(dists) if dists else None,
                    "still": None if chase["dropped"] is None else not chase["dropped"],
                    "heal": healer_gap(trace, bot, rec["t"] + NITRO_RUN_MS)})
    return out


def nitro_tally(rows: list[dict]) -> list[tuple[str, int]]:
    """Uses per reason, `focus N` counted as `focus`: the chase's reasons first, then anything else by name."""
    counts = collections.Counter(row["reason"].partition(" ")[0] for row in rows)
    return ([(reason, counts[reason]) for reason in NITRO_REASONS if counts[reason]]
            + sorted((reason, count) for reason, count in counts.items() if reason not in NITRO_REASONS))


def cyclone_rows(trace: Trace) -> list[dict]:
    """Per roster bot that cast Cyclone: `bot`, `cyclones` and `damage` (its casts on the kill target of the
    moment) over the pull, and while it held an `fc.cyclone`: `secs`, the median `kill` and `healer`
    distances and `both`, the share of its samples with the kill target within SPELL_REACH and the covered
    healer within CYCLONE_REACH; those four are None without a hold."""
    roster = roster_guids(trace)
    kills = kill_spans(trace)
    end = pull_end(trace)
    casts: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("s") in roster and not rec.get("tr"):
            casts[rec["s"]].append(rec)
    holds = {bot: [(as_guid(value), start, stop) for value, start, stop in spans if as_guid(value)]
             for bot, spans in holder_spans(trace, CYCLONE, end).items()}
    snaps = frames(trace)
    out = []
    for bot in sorted(casts):
        mine = casts[bot]
        if not any(rec["sp"] == SPELL_CYCLONE for rec in mine):
            continue
        row = {"bot": bot, "cyclones": sum(1 for rec in mine if rec["sp"] == SPELL_CYCLONE),
               "damage": sum(1 for rec in mine if rec["sp"] != SPELL_CYCLONE and rec.get("tgt")
                             and rec.get("tgt") == held_at(kills, rec["t"])),
               "secs": None, "kill": None, "healer": None, "both": None}
        held = holds.get(bot, [])
        if held:
            to_kill, to_healer, both = [], [], 0
            for snap in snaps:
                healer = held_at(held, snap["t"])
                if not healer:
                    continue
                rows = {unit[0]: unit for unit in snap.get("u", [])}
                me, kill, cover = rows.get(bot), rows.get(held_at(kills, snap["t"])), rows.get(healer)
                if not me or not kill or not cover:
                    continue
                to_kill.append(distance(me, kill))
                to_healer.append(distance(me, cover))
                both += to_kill[-1] <= SPELL_REACH and to_healer[-1] <= CYCLONE_REACH
            row["secs"] = sum(stop - start for _, start, stop in held) / 1000
            if to_kill:
                row["kill"] = statistics.median(to_kill)
                row["healer"] = statistics.median(to_healer)
                row["both"] = both / len(to_kill)
        out.append(row)
    return out


def show_stands(trace: Trace) -> None:
    print("STANDS")
    rows = stand_rows(trace)
    if rows:
        print(f"  {'bot':14} {'role':7} {'moves':>5} {'jumps':>5} {'path':>6} {'net':>5}")
        for row in rows:
            print(f"  {trace.name(row['bot'])[:14]:14} {trace.role(row['bot']):7} {row['moves']:5} {row['jumps']:5}"
                  f" {row['path']:6.0f} {row['net']:5.0f}")
    else:
        print("  no stand move")
    for row in healer_activity(trace):
        first = "-" if row["first"] is None else f"+{row['first'] / 1000:.1f}s"
        opening = "-" if row["opening"] is None else f"{row['opening'] * 100:.0f}%"
        print(f"  healer {trace.name(row['bot'])[:14]:14} moving {row['moving'] * 100:3.0f}%"
              f"  casting {row['casting'] * 100:3.0f}%  first cast on the raid {first:>6},"
              f" moving {opening} of the first {OPENING_MS // 1000} s")
    spacing = chase_spacing(trace)
    if spacing:
        print(f"  to the nearest melee champion, by role: median yd, within {CONTACT_YD:.0f} yd; samples with one on"
              f" it that close, moving share, its damage to it moving / standing")
    for row in spacing:
        moving = "-" if row["moving"] is None else f"{row['moving'] * 100:.0f}%"
        dps = "/".join("-" if value is None else f"{value / 1000:.1f}k"
                       for value in (row["dps_moving"], row["dps_standing"]))
        print(f"    {row['role']:6} {row['median']:5.1f} yd {row['contact'] * 100:4.0f}%  chased {row['chased']:5}"
              f" moving {moving:>4}  {dps}/s")
    movers = mover_rows(trace)
    if movers:
        print("  moving, by mover:")
    for row in movers:
        top = ", ".join(f"{by} {count / row['samples'] * 100:.0f}%" for by, count in row["by"].most_common(3))
        print(f"    {trace.name(row['bot'])[:14]:14} {trace.role(row['bot']):6} {row['moving'] * 100:3.0f}%"
              + (f": {top}" if top else ""))
    output = heal_output(trace)
    if output:
        print(f"  raid healed {output['healed'] / output['secs'] / 1000:.1f}k/s effective, took"
              f" {output['taken'] / output['secs'] / 1000:.1f}k/s; per healer: "
              + ", ".join(f"{trace.name(guid)} {amount / 1000:.0f}k" for guid, amount in output["healers"]))
    for row in cyclone_rows(trace):
        stand = (f"{CYCLONE} {row['secs']:.0f} s, kill target {row['kill']:.0f} yd, healer {row['healer']:.0f} yd,"
                 f" both in reach {row['both'] * 100:.0f}%" if row["both"] is not None
                 else f"no {CYCLONE} stand")
        print(f"  {trace.name(row['bot'])}: Cyclone {row['cyclones']}, casts on the kill target {row['damage']};"
              f" {stand}")
    boosts = nitro_rows(trace)
    print(f"  Nitro Boosts: {len(boosts)} use(s)"
          + (": " + ", ".join(f"{reason} {count}" for reason, count in nitro_tally(boosts)) if boosts else ""))
    for row in boosts:
        hp = "-" if row["hp"] is None else f"{row['hp']:.0f}%"
        dist = "-" if row["dist"] is None else f"{row['dist']:.0f} yd"
        travel = "-" if row["travel"] is None else f"{row['travel']:.0f}"
        chaser = "-" if row["chaser"] is None else f"{row['chaser']:.0f}"
        still = "-" if row["still"] is None else ("yes" if row["still"] else "no")
        heal = "-" if row["heal"] is None else f"{row['heal']:.0f}"
        print(f"    {clock(row['t']):>9} {trace.name(row['bot'])[:14]:14} {row['reason']:9} {hp:>4}"
              f"  ran {travel:>3} chaser {chaser:>3} still on {still:>3} healer {heal:>3}  {row['by'] or '-'} {dist}")
    travels = [row["travel"] for row in boosts if row["travel"] is not None]
    if travels:
        print(f"  Nitro run in {NITRO_RUN_MS // 1000} s: median {statistics.median(travels):.0f} yd")
        far = sum(1 for row in boosts if row["heal"] is not None and row["heal"] > KITE_HEAL_REACH)
        print(f"  Nitro runs past {KITE_HEAL_REACH:.0f} yd of every healer {NITRO_RUN_MS // 1000} s on:"
              f" {far} of {len(boosts)}")
    print(f"  jumps are stand targets {SLOT_JUMP:.0f}+ yd off the one before; path and net are the bot's snapshot"
          f" path and end-to-end distance from its first stand move; a boost's reason is the bot's {NITRO} note"
          f" within {NITRO_MOVE_MS / 1000:.0f} s, walk without one, its hp the bot's health at the use and its"
          f" move the nearest move row and the distance to its target; ran is how far the bot got"
          f" {NITRO_RUN_MS // 1000} s on and chaser the nearest melee champion on it at the use then, still on one"
          f" of those on it {DROPPED_MS // 1000} s on, healer its nearest other living healer then;"
          f" a role's spacing counts its live samples with a melee"
          f" champion alive, humans apart, its damage per second counting the chasers' hits up to the next sample"
          f" {CHASE_STEP_MS / 1000:.1f} s or less on; in reach is the kill target within"
          f" {SPELL_REACH} yd and the covered healer within {CYCLONE_REACH:.0f} yd, centre to centre; a healer's"
          " moving and casting are shares of its live samples, its first cast on the raid and opening moving share"
          f" count from the first {KILL} hold; a moving sample's mover is the bot's last accepted"
          f" move row within {MOVER_WINDOW_MS / 1000:.0f} s, none without one; healed is heal rows less overheal")


def champion_damage(trace: Trace) -> list[dict]:
    """Per champion, its pets counted in, most first: `guid`, `damage` to the raid, `kills`, `spells` and
    `roles` (Counters of damage by spell name and by victim role)."""
    targets = champions(trace)
    roster = roster_guids(trace)

    def owner(guid):
        return guid if guid in targets else trace.owners.get(guid)

    rows: dict[int, dict] = {}
    for rec in trace.of("dmg"):
        source = owner(rec.get("s"))
        if source not in targets or rec.get("d") not in roster:
            continue
        row = rows.setdefault(source, {"guid": source, "damage": 0, "kills": 0, "spells": collections.Counter(),
                                       "roles": collections.Counter()})
        row["damage"] += rec.get("a", 0)
        row["spells"][trace.spells.get(rec["sp"], f"spell {rec['sp']}") if rec.get("sp") else "melee"] += rec.get("a", 0)
        row["roles"][trace.role(rec["d"])] += rec.get("a", 0)
    for death in combat_deaths(trace):
        source = owner(death.get("killer"))
        if source in rows:
            rows[source]["kills"] += 1
    return sorted(rows.values(), key=lambda row: -row["damage"])


def melee_control(trace: Trace) -> list[dict]:
    """Per melee champion: `guid`, `held` ms under a player's CC (`fc.ccaura`), and the raid's `disarms`,
    `stuns` and `cc` casts on it, `danger` when `fc.danger` ever named it, and `danger_ms` for how long."""
    held = cc_aura_held(trace)
    danger: collections.Counter = collections.Counter()
    for value, start, stop in latch_spans(trace, DANGER, pull_end(trace)):
        danger[as_guid(value)] += stop - start
    out = []
    for guid, name, _ in lineup(trace):
        if name not in MELEE_SPECS:
            continue
        row = {"guid": guid, "held": sum(held.get(guid, {}).values()), "disarms": 0, "stuns": 0, "cc": 0,
               "danger": guid in danger, "danger_ms": danger[guid]}
        for rec in trace.of("cast"):
            if rec.get("tgt") != guid or rec.get("tr") or raid_caster(trace, rec.get("s")) is None:
                continue
            spell = rec.get("sp")
            row["disarms"] += spell in DISARMS
            row["stuns"] += spell in STUNS
            row["cc"] += spell in CC_SPELLS
        out.append(row)
    return out


def show_damage(trace: Trace) -> None:
    print("DAMAGE TO THE RAID")
    rows = champion_damage(trace)
    if not rows:
        print("  no champion damage on the raid")
        return
    total = max(sum(row["damage"] for row in rows), 1)
    print(f"  {'champion':20} {'spec':20} {'damage':>8} {'share':>6} {'kills':>5}  top spells | on roles")
    for row in rows:
        top = ", ".join(f"{name} {amount // 1000}k" for name, amount in row["spells"].most_common(3))
        roles = " ".join(f"{role} {amount * 100 // max(row['damage'], 1)}%"
                         for role, amount in row["roles"].most_common())
        print(f"  {trace.name(row['guid'])[:20]:20} {spec(trace, row['guid'])[:20]:20} {row['damage']:8}"
              f" {row['damage'] * 100 / total:5.0f}% {row['kills']:5}  {top} | {roles}")
    print("\n  melee control (* fc.danger named it):")
    for row in melee_control(trace):
        mark = "*" if row["danger"] else " "
        print(f"   {mark}{trace.name(row['guid'])[:20]:20} held {row['held'] / 1000:5.1f}s, disarms {row['disarms']},"
              f" stuns {row['stuns']}, CC casts {row['cc']}, danger {row['danger_ms'] / 1000:.1f}s")
    print("  pets count for their owner; held is fc.ccaura time, disarms and stuns are casts, since a disarm"
          " never shows on a champion; danger is how long fc.danger named it")


def personal_rows(trace: Trace) -> list[dict]:
    """Every raid personal defensive: `t`, `bot`, `spell`, and `hp`, the bot's health in the last sample
    at or before the cast, None without one."""
    if encounter_of(trace) != ENCOUNTER:
        return []
    roster = roster_guids(trace)
    out = []
    for rec in trace.of("cast"):
        bot = rec.get("s")
        name = trace.spells.get(rec.get("sp"))
        if bot not in roster or rec.get("tr") or name not in PERSONALS:
            continue
        snap = snap_at(trace, rec["t"])
        me = next(iter(live_rows(snap, {bot})), None) if snap else None
        out.append({"t": rec["t"], "bot": bot, "spell": name, "hp": me[5] if me else None})
    return out


def personal_deaths(trace: Trace, rows: list[dict] | None = None) -> list[dict]:
    """Per raid death: `t`, `bot`, `first`, the earliest personal in the 15 s before it, None for none; `melee`,
    the melee champions' share of the champion damage on it in the 10 s before, None without any; `pins`, the
    champion roots, stuns and slows that landed on it in the 12 s before, by name in order of landing; and
    `kited`, an `fc.kite` or `fc.nitro` note on it in the 5 s before."""
    if encounter_of(trace) != ENCOUNTER:
        return []
    rows = personal_rows(trace) if rows is None else rows
    roster = roster_guids(trace)
    targets = champions(trace)
    taken: dict[int, list[tuple[int, int, int]]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        source = rec.get("s") if rec.get("s") in targets else trace.owners.get(rec.get("s"))
        if rec.get("d") in roster and source in targets:
            taken[rec["d"]].append((rec["t"], source, rec.get("a", 0)))
    pinned = [(rec["t"], rec["d"], PINS[rec["sp"]]) for rec in trace.of("aura")
              if rec.get("sp") in PINS and not rec.get("r") and rec.get("d") in roster]
    runs = [(rec["t"], rec.get("g")) for key in (KITE, NITRO) for rec in notes(trace, key)]
    out = []
    for death in combat_deaths(trace):
        bot, when = death["g"], death["t"]
        if bot not in roster:
            continue
        before = [row for row in rows if row["bot"] == bot and when - PERSONAL_WATCH_MS <= row["t"] <= when]
        hits = [(source, amount) for at, source, amount in taken.get(bot, ()) if when - DEATH_DAMAGE_MS <= at <= when]
        total = sum(amount for _, amount in hits)
        melee = sum(amount for source, amount in hits if spec(trace, source) in MELEE_SPECS)
        pins = list(dict.fromkeys(name for at, guid, name in sorted(pinned)
                                  if guid == bot and when - DEATH_PIN_MS <= at <= when))
        out.append({"t": when, "bot": bot, "first": before[0] if before else None,
                    "melee": melee / total if total else None, "pins": pins,
                    "kited": any(guid == bot and when - DEATH_KITE_MS <= at <= when for at, guid in runs)})
    return out


def chase_after(trace: Trace, bot: int, when: int) -> dict:
    """The chase round one moment: `melee` and `others`, living melee and other champions with the bot as target
    in the last sample at or before it, `chaser` and `at`, the nearest of those melee champions (ties to the
    lower guid) and its distance then (None without one), `hp`, then per CHASE_LOOKS_MS offset in `near` the
    distance from the bot to the nearest of those melee champions still alive (None once the bot or all of them
    are dead), `dropped`, none of them on the bot DROPPED_MS later (None without any or once the bot is dead),
    and `lived`, no death of the bot in the ESCAPE_WATCH_MS after."""
    targets = champions(trace)
    snap = snap_at(trace, when)
    rows = snap.get("u", []) if snap else []
    on = [row[0] for row in rows if row[0] in targets and row[5] > 0 and len(row) > 7 and row[7] == bot]
    chasers = [guid for guid in on if spec(trace, guid) in MELEE_SPECS]
    me = next((row for row in rows if row[0] == bot), None)
    first = min(((math.dist(row[1:3], me[1:3]), row[0]) for row in rows if me and row[0] in chasers),
                default=None)

    def later(offset):
        later_snap = snap_at(trace, when + offset)
        return {row[0]: row for row in later_snap.get("u", [])} if later_snap else {}

    near = []
    for offset in CHASE_LOOKS_MS:
        by_guid = later(offset)
        mine = by_guid.get(bot)
        dists = [math.dist(mine[1:3], by_guid[guid][1:3]) for guid in chasers
                 if mine and mine[5] > 0 and guid in by_guid and by_guid[guid][5] > 0]
        near.append(min(dists) if dists else None)
    end = later(DROPPED_MS)
    mine = end.get(bot)
    dropped = None if not chasers or not mine or mine[5] <= 0 else not any(
        guid in end and len(end[guid]) > 7 and end[guid][7] == bot for guid in chasers)
    deaths = [rec["t"] for rec in combat_deaths(trace) if rec["g"] == bot]
    return {"melee": len(chasers), "others": len(on) - len(chasers), "chaser": first[1] if first else None,
            "at": first[0] if first else None, "hp": me[5] if me else None, "near": near, "dropped": dropped,
            "lived": not any(when < t <= when + ESCAPE_WATCH_MS for t in deaths)}


def escape_rows(trace: Trace) -> list[dict]:
    """Every `fc.escape` cast: `t`, `bot`, `spell`, and the `chase_after` fields at it."""
    if encounter_of(trace) != ENCOUNTER:
        return []
    return [{"t": rec["t"], "bot": rec.get("g"), "spell": str(rec.get("txt", "")),
             **chase_after(trace, rec.get("g"), rec["t"])} for rec in notes(trace, ESCAPE)]


def landing_clearances(trace: Trace, escapes: list[dict] | None = None) -> dict[str, list[int]]:
    """Per LANDING_SPELLS spell, `[landed, near]` over its escapes: landed one whose bot's first sample in the
    LANDING_LOOK_MS after has it LANDING_MOVED+ yd off where it stood at the note, near one with a living melee
    champion, on the bot or not, within LANDING_CLEAR of it in that sample."""
    escapes = escape_rows(trace) if escapes is None else escapes
    melee = {guid for guid in champions(trace) if spec(trace, guid) in MELEE_SPECS}
    stamps = snap_stamps(trace)
    snaps = frames(trace)
    out: dict[str, list[int]] = {}
    for row in escapes:
        if row["spell"] not in LANDING_SPELLS:
            continue
        before = snap_at(trace, row["t"])
        start = next((unit for unit in before.get("u", []) if unit[0] == row["bot"]), None) if before else None
        if not start:
            continue
        for snap in snaps[bisect.bisect_right(stamps, row["t"]):]:
            if snap["t"] > row["t"] + LANDING_LOOK_MS:
                break
            units = snap.get("u", [])
            me = next((unit for unit in units if unit[0] == row["bot"]), None)
            if not me or math.dist(me[1:3], start[1:3]) < LANDING_MOVED:
                continue
            cell = out.setdefault(row["spell"], [0, 0])
            cell[0] += 1
            cell[1] += any(unit[0] in melee and unit[5] > 0 and math.dist(unit[1:3], me[1:3]) < LANDING_CLEAR
                           for unit in units)
            break
    return out


def speed_rows(trace: Trace) -> list[dict]:
    """Every raid Sprint or Dash cast in the pull: `t`, `bot`, `spell`, and the `chase_after` fields at it."""
    if encounter_of(trace) != ENCOUNTER:
        return []
    roster = roster_guids(trace)
    start, end = pull_start(trace), pull_end(trace)
    return [{"t": rec["t"], "bot": rec["s"], "spell": SPEED_SPELLS[rec["sp"]],
             **chase_after(trace, rec["s"], rec["t"])} for rec in trace.of("cast")
            if rec.get("sp") in SPEED_SPELLS and rec.get("s") in roster and start <= rec["t"] <= end]


def kite_rows(trace: Trace) -> list[dict]:
    """Every kite, a bot's `fc.kite` hops with under KITE_GAP_MS between them: `t` of its first hop, `bot`,
    `hops`, `secs` from its first hop to its last, `heal`, the bot's `healer_gap` KITE_HEAL_AFTER_MS after its last,
    and the `chase_after` fields at the first."""
    if encounter_of(trace) != ENCOUNTER:
        return []
    kites: list[dict] = []
    last: dict[int, dict] = {}
    for rec in notes(trace, KITE):
        bot, when = rec.get("g"), rec["t"]
        open_kite = last.get(bot)
        if open_kite and when - open_kite["last"] < KITE_GAP_MS:
            open_kite["hops"] += 1
            open_kite["last"] = when
            continue
        last[bot] = {"t": when, "bot": bot, "hops": 1, "last": when}
        kites.append(last[bot])
    return [{"t": kite["t"], "bot": kite["bot"], "hops": kite["hops"], "secs": (kite["last"] - kite["t"]) / 1000,
             "heal": healer_gap(trace, kite["bot"], kite["last"] + KITE_HEAL_AFTER_MS),
             **chase_after(trace, kite["bot"], kite["t"])} for kite in kites]


def kite_catches(trace: Trace, kites: list[dict] | None = None) -> dict[int, list[int]]:
    """Per melee champion, `[starts, caught, iced starts, iced caught]` over the kites it was the nearest living
    melee champion with the bot as target at the first hop of (last sample at or before it, ties to the lower
    guid), caught meaning it dealt the bot damage within KITE_CATCH_MS of that hop, iced an ice duty's Chains of
    Ice on it then (`iced_at`)."""
    kites = kite_rows(trace) if kites is None else kites
    melee = {guid for guid in champions(trace) if spec(trace, guid) in MELEE_SPECS}
    duties = ice_duties(trace)
    hits: dict[tuple[int, int], list[int]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("s") in melee:
            hits[(rec["s"], rec.get("d"))].append(rec["t"])
    out: dict[int, list[int]] = {}
    for kite in kites:
        snap = snap_at(trace, kite["t"])
        rows = snap.get("u", []) if snap else []
        me = next((row for row in rows if row[0] == kite["bot"]), None)
        on = [row for row in rows if row[0] in melee and row[5] > 0 and len(row) > 7 and row[7] == kite["bot"]]
        if not me or not on:
            continue
        chaser = min(on, key=lambda row: (math.dist(row[1:3], me[1:3]), row[0]))[0]
        caught = any(kite["t"] <= when <= kite["t"] + KITE_CATCH_MS for when in hits[(chaser, kite["bot"])])
        iced = iced_at(duties, chaser, kite["t"])
        cell = out.setdefault(chaser, [0, 0, 0, 0])
        cell[0] += 1
        cell[1] += caught
        cell[2] += iced
        cell[3] += iced and caught
    return out


def strike_reach(trace: Trace, champion: int) -> float:
    """How far a champion's melee-range special reaches a bot while both move, centre to centre: its melee range
    plus the leeway plus the spell's 5 yd less MIN_MELEE_REACH (`Spell::CheckRange`), 14.6 yd for the Tauren
    two and 10.7 for the rest."""
    reach = TAUREN_REACH if trace.entries.get(champion) in TAUREN_ENTRIES else CHAMPION_REACH
    return reach + PLAYER_REACH + STRIKE_PAST_REACHES


def iced_kite_starts(trace: Trace, kites: list[dict] | None = None) -> dict[int, list[int]]:
    """Per melee champion, `[inside, inside caught, past, past caught]` over the kites it was the nearest living
    melee champion with the bot as target at the first hop of (as `kite_catches`) while an ice duty held it in
    Chains of Ice: inside is a first hop within its `strike_reach`, caught a white swing or WEAPON_SPECIALS hit
    of it on the bot within KITE_CATCH_MS."""
    kites = kite_rows(trace) if kites is None else kites
    melee = {guid for guid in champions(trace) if spec(trace, guid) in MELEE_SPECS}
    duties = ice_duties(trace)
    hits: dict[tuple[int, int], list[int]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("s") in melee and (not rec.get("sp") or trace.spells.get(rec["sp"]) in WEAPON_SPECIALS):
            hits[(rec["s"], rec.get("d"))].append(rec["t"])
    out: dict[int, list[int]] = {}
    for kite in kites:
        snap = snap_at(trace, kite["t"])
        rows = snap.get("u", []) if snap else []
        me = next((row for row in rows if row[0] == kite["bot"]), None)
        on = [row for row in rows if row[0] in melee and row[5] > 0 and len(row) > 7 and row[7] == kite["bot"]]
        if not me or not on:
            continue
        nearest = min(on, key=lambda row: (math.dist(row[1:3], me[1:3]), row[0]))
        chaser = nearest[0]
        if not iced_at(duties, chaser, kite["t"]):
            continue
        inside = math.dist(nearest[1:3], me[1:3]) <= strike_reach(trace, chaser)
        caught = any(kite["t"] <= when <= kite["t"] + KITE_CATCH_MS for when in hits[(chaser, kite["bot"])])
        cell = out.setdefault(chaser, [0, 0, 0, 0])
        cell[0 if inside else 2] += 1
        cell[1 if inside else 3] += caught
    return out


def kite_waits(trace: Trace) -> dict:
    """The kite's re-hops refused by its own walk still in flight. Per bot, in time order, a KITE_ACTION `wait`
    move while its last issued move was a kite hop opens a wait, and its next issued hop closes it: `waits`, ms
    each, for those within KITE_WAIT_MAX_MS, the rest `dropped`; `hops` counts the issued hops and `damage` the
    melee champions' damage on the bot inside the closed waits."""
    out = {"hops": 0, "waits": [], "dropped": 0, "damage": 0}
    if encounter_of(trace) != ENCOUNTER:
        return out
    melee = {guid for guid in champions(trace) if spec(trace, guid) in MELEE_SPECS}
    hits: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("s") in melee:
            hits[rec.get("d")].append((rec["t"], rec.get("a", 0)))
    moves: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        moves[rec.get("g")].append(rec)
    for bot, rows in moves.items():
        last = None
        opened = None
        for rec in sorted(rows, key=lambda rec: rec["t"]):
            kite = rec.get("by") == KITE_ACTION
            if rec.get("ok"):
                if kite:
                    out["hops"] += 1
                    if opened is not None and rec["t"] - opened <= KITE_WAIT_MAX_MS:
                        out["waits"].append(rec["t"] - opened)
                        out["damage"] += sum(amount for when, amount in hits[bot] if opened <= when < rec["t"])
                    elif opened is not None:
                        out["dropped"] += 1
                    opened = None
                last = rec
            elif kite and rec.get("r") == "wait" and opened is None and last is not None \
                    and last.get("by") == KITE_ACTION:
                opened = rec["t"]
        out["dropped"] += opened is not None
    return out


def stranded_breaks(trace: Trace) -> dict:
    """The kite's cast breaks against its hops: `breaks`, every `fc.castbreak`; `stranded`, those with no `fc.kite`
    hop of the same bot within STRANDED_KITE_MS after, and `damage`, the melee champions' damage on the bot in the
    STRANDED_DAMAGE_MS after each of those; `hops`, every `fc.kite` hop, and `short`, those at the half step."""
    out = {"breaks": 0, "stranded": 0, "damage": 0, "hops": 0, "short": 0}
    if encounter_of(trace) != ENCOUNTER:
        return out
    melee = {guid for guid in champions(trace) if spec(trace, guid) in MELEE_SPECS}
    hops: dict[int, list[int]] = collections.defaultdict(list)
    for rec in notes(trace, KITE):
        hops[rec.get("g")].append(rec["t"])
        out["hops"] += 1
        out["short"] += str(rec.get("txt", "")).endswith(SHORT_HOP)
    for times in hops.values():
        times.sort()
    hits: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("s") in melee:
            hits[rec.get("d")].append((rec["t"], rec.get("a", 0)))
    for rec in notes(trace, CAST_BREAK):
        bot, when = rec.get("g"), rec["t"]
        out["breaks"] += 1
        times = hops.get(bot, [])
        at = bisect.bisect_left(times, when)
        if at < len(times) and times[at] - when <= STRANDED_KITE_MS:
            continue
        out["stranded"] += 1
        out["damage"] += sum(amount for hit, amount in hits[bot] if when <= hit < when + STRANDED_DAMAGE_MS)
    return out


def closing_hops(trace: Trace) -> dict:
    out ={"hops": 0, "closing": 0, "caught": 0, "open_caught": 0}
    if encounter_of(trace) != ENCOUNTER:
        return out
    melee = {guid for guid in champions(trace) if spec(trace, guid) in MELEE_SPECS}
    walks = {(rec.get("g"), rec["t"]): (rec.get("x", 0.0), rec.get("y", 0.0)) for rec in trace.of("move")
             if rec.get("by") == KITE_ACTION and rec.get("ok")}
    hits: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("s") in melee:
            hits[rec.get("d")].append(rec["t"])
    for rec in notes(trace, KITE):
        bot, when = rec.get("g"), rec["t"]
        spot = walks.get((bot, when))
        snap = snap_at(trace, when)
        me = next((row for row in snap.get("u", []) if row[0] == bot), None) if snap and spot else None
        if me is None:
            continue
        step = math.hypot(spot[0] - me[1], spot[1] - me[2])
        chasers = [row for row in live_rows(snap, melee)
                   if len(row) > 7 and row[7] == bot and 0 < distance(row, me) <= KITE_CHASE_YD]
        if not chasers or step <= 0:
            continue
        closing = any(((row[1] - me[1]) * (spot[0] - me[1]) + (row[2] - me[2]) * (spot[1] - me[2]))
                      / (distance(row, me) * step) > KITE_CLOSING_COS for row in chasers)
        caught = any(when <= hit <= when + KITE_CATCH_MS for hit in hits[bot])
        out["hops"] += 1
        out["closing"] += closing
        out["caught" if closing else "open_caught"] += caught
    return out


def chase_spacing(trace: Trace) -> list[dict]:
    """Per role in CHASE_ROLES, humans apart, over the roster's live samples from the pull with a melee champion
    alive: `role`, `samples`, `median` distance to the nearest melee champion, `contact`, the share within
    CONTACT_YD, `chased` samples with one that has the member as target within CONTACT_YD, `moving`, the member's
    moving share of those (None without any), and `dps_moving` and `dps_standing`, those chasers' damage to it per
    second up to the next sample, moving or standing (None without the time)."""
    if encounter_of(trace) != ENCOUNTER:
        return []
    melee = {guid for guid in champions(trace) if spec(trace, guid) in MELEE_SPECS}
    roster = roster_guids(trace)
    start, end = pull_start(trace), pull_end(trace)
    hits: dict[tuple[int, int], list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("s") in melee and rec.get("d") in roster and start <= rec["t"] <= end:
            hits[(rec["s"], rec["d"])].append((rec["t"], rec.get("a", 0)))
    index = {}
    for key, rows in hits.items():
        rows.sort()
        sums = [0]
        for _, amount in rows:
            sums.append(sums[-1] + amount)
        index[key] = ([when for when, _ in rows], sums)

    def dealt(key, low, high):
        if key not in index:
            return 0
        times, sums = index[key]
        return sums[bisect.bisect_left(times, high)] - sums[bisect.bisect_left(times, low)]

    snaps = [snap for snap in frames(trace) if start <= snap["t"] <= end]
    cells: dict[str, dict] = {}
    for snap, after in zip(snaps, snaps[1:] + [None]):
        champs = live_rows(snap, melee)
        if not champs:
            continue
        step = after["t"] - snap["t"] if after and after["t"] - snap["t"] <= CHASE_STEP_MS else 0
        for row in live_rows(snap, roster):
            role = "human" if row[0] in trace.humans else trace.role(row[0])
            cell = cells.setdefault(role, {"dists": [], "chased": 0, "moving": 0, "ms": [0, 0], "damage": [0, 0]})
            near = [(math.dist(row[1:3], champ[1:3]), champ) for champ in champs]
            cell["dists"].append(min(dist for dist, _ in near))
            chasers = [champ[0] for dist, champ in near if dist <= CONTACT_YD and len(champ) > 7 and champ[7] == row[0]]
            if not chasers:
                continue
            moving = int(len(row) > 8 and bool(row[8]))
            cell["chased"] += 1
            cell["moving"] += moving
            if step:
                cell["ms"][moving] += step
                cell["damage"][moving] += sum(dealt((chaser, row[0]), snap["t"], after["t"]) for chaser in chasers)
    out = []
    for role in CHASE_ROLES:
        cell = cells.get(role)
        if not cell:
            continue
        dists = cell["dists"]
        rates = [cell["damage"][moving] * 1000 / cell["ms"][moving] if cell["ms"][moving] else None
                 for moving in (1, 0)]
        out.append({"role": role, "samples": len(dists), "median": statistics.median(dists),
                    "contact": sum(dist <= CONTACT_YD for dist in dists) / len(dists), "chased": cell["chased"],
                    "moving": cell["moving"] / cell["chased"] if cell["chased"] else None,
                    "dps_moving": rates[0], "dps_standing": rates[1]})
    return out


def chase_cells(row: dict) -> str:
    near = " ".join(f"{'-':>4}" if dist is None else f"{dist:4.0f}" for dist in row["near"])
    dropped = "-" if row["dropped"] is None else ("yes" if row["dropped"] else "no")
    hp = "-" if row["hp"] is None else f"{row['hp']:.0f}%"
    return (f" {row['melee']:>5}+{row['others']:<5} {hp:>4} {near:>9} {dropped:>7}  "
            f"{'yes' if row['lived'] else 'no'}")


def show_personal(trace: Trace) -> None:
    print("PERSONAL DEFENSIVES")
    rows = personal_rows(trace)
    by_bot: dict[int, list[dict]] = collections.defaultdict(list)
    for row in rows:
        by_bot[row["bot"]].append(row)
    if not by_bot:
        print("  no personal defensive cast")
    for bot in sorted(by_bot, key=trace.name):
        casts = "; ".join(f"{clock(row['t'])} {row['spell']}" + ("" if row["hp"] is None else f" at {row['hp']:.0f}%")
                          for row in by_bot[bot])
        print(f"  {trace.name(bot)[:14]:14} {trace.role(bot):6} {casts}")
    picks = collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "toc.personal"))
    shown = {name: count for name, count in picks.items() if name not in ("none", "covered", "channel", "")}
    print("  toc.personal picks: " + (", ".join(f"{name} {count}" for name, count in sorted(shown.items()))
                                      or "none"))
    stones = [row for row in rows if row["spell"] in HEALTHSTONES]
    high = [row for row in stones if row["hp"] is not None and row["hp"] > HEALTHSTONE_MAX_PCT]
    print(f"  healthstones over {HEALTHSTONE_MAX_PCT:.0f}%: {len(high)} of {len(stones)}"
          + ("".join(f", {trace.name(row['bot'])} {row['hp']:.0f}%" for row in high)))
    deaths = personal_deaths(trace, rows)
    if deaths:
        print(f"\n  {'death at':>9} {'bot':14} {'role':6} {'melee':>5} {'kited':>5}  {'pinned by':28}"
              f" first personal in the 15 s before")
        for row in deaths:
            first = row["first"]
            text = ("none" if first is None else f"{first['spell']} {clock(first['t'])}"
                    + ("" if first["hp"] is None else f" at {first['hp']:.0f}%"))
            melee = "-" if row["melee"] is None else f"{row['melee'] * 100:.0f}%"
            pins = ", ".join(row["pins"]) or "-"
            print(f"  {clock(row['t']):>9} {trace.name(row['bot'])[:14]:14} {trace.role(row['bot']):6} {melee:>5}"
                  f" {'yes' if row['kited'] else '-':>5}  {pins[:28]:28} {text}")
        melee_deaths = [row for row in deaths if row["melee"] is not None and row["melee"] >= 0.5]
        print(f"  deaths with melee champions doing half the damage or more: {len(melee_deaths)} of {len(deaths)}")
    looks = "/".join(f"+{offset // 1000}s" for offset in CHASE_LOOKS_MS)
    chase_head = f"{'melee+other':>11} {'hp':>4} {looks:>9} {'dropped':>7}  lived 10 s"
    escapes = escape_rows(trace)
    if escapes:
        print(f"\n  {'escape at':>9} {'bot':14} {'spell':24} {chase_head}  nearest")
        for row in escapes:
            nearest = "-" if row["chaser"] is None else f"{trace.name(row['chaser'])} {row['at']:.1f}"
            print(f"  {clock(row['t']):>9} {trace.name(row['bot'])[:14]:14} {row['spell'][:24]:24}{chase_cells(row)}"
                  f"  {nearest}")
        tally = collections.Counter(row["spell"] for row in escapes)
        print("  fc.escape: " + ", ".join(f"{name} {count}" for name, count in tally.most_common()))
        far = collections.Counter(trace.name(row["chaser"]) for row in escapes
                                  if row["at"] is not None and row["at"] > ESCAPE_FAR_YD)
        print(f"  with the nearest melee champion past {ESCAPE_FAR_YD:.0f} yd: {sum(far.values())}"
              + "".join(f", {name} {count}" for name, count in far.most_common()))
        landings = landing_clearances(trace, escapes)
        if landings:
            print(f"  landed within {LANDING_CLEAR:.0f} yd of a melee champion, at the first sample after the jump: "
                  + ", ".join(f"{spell} {near} of {landed}" for spell, (landed, near) in sorted(landings.items())))
    else:
        print("\n  fc.escape: none")
    speeds = speed_rows(trace)
    if speeds:
        print(f"\n  {'speed at':>9} {'bot':14} {'spell':10} {chase_head}")
        for row in speeds:
            print(f"  {clock(row['t']):>9} {trace.name(row['bot'])[:14]:14} {row['spell']:10}{chase_cells(row)}")
        chased = sum(1 for row in speeds if row["melee"])
        print(f"  Sprint and Dash: {len(speeds)} cast(s), {chased} with a melee champion on the bot")
    else:
        print("  Sprint and Dash: none")
    kites = kite_rows(trace)
    if kites:
        print(f"\n  {'kite at':>9} {'bot':14} {'role':6} {'hops':>4} {'secs':>5} {'heal':>4} {chase_head}")
        for row in kites:
            heal = "-" if row["heal"] is None else f"{row['heal']:.0f}"
            print(f"  {clock(row['t']):>9} {trace.name(row['bot'])[:14]:14} {trace.role(row['bot']):6} {row['hops']:4}"
                  f" {row['secs']:5.1f} {heal:>4}{chase_cells(row)}")
        dropped = [row for row in kites if row["dropped"]]
        far = [row for row in kites if row["heal"] is not None and row["heal"] > KITE_HEAL_REACH]
        print(f"  {KITE}: {len(kites)} kite(s), the chasers dropped the bot in {len(dropped)}; ending past"
              f" {KITE_HEAL_REACH:.0f} yd of every healer: {len(far)}")
        catches = kite_catches(trace, kites)
        if catches:
            print(f"  hit by the nearest melee chaser within {KITE_CATCH_MS // 1000} s of the first hop: "
                  + ", ".join(f"{trace.name(guid)} {caught} of {starts} (iced {iced_caught} of {iced})"
                              for guid, (starts, caught, iced, iced_caught)
                              in sorted(catches.items(), key=lambda item: -item[1][0])))
        starts = iced_kite_starts(trace, kites)
        if starts:
            print(f"  iced kites started inside the chaser's strike reach or past it, weapon hits within"
                  f" {KITE_CATCH_MS // 1000} s: "
                  + ", ".join(f"{trace.name(guid)} inside {inside_caught} of {inside}, past {past_caught} of {past}"
                              for guid, (inside, inside_caught, past, past_caught)
                              in sorted(starts.items(), key=lambda item: -(item[1][0] + item[1][2]))))
        waits = kite_waits(trace)
        held = waits["waits"]
        median = f"{statistics.median(held) / 1000:.1f} s" if held else "-"
        print(f"  re-hops refused by the bot's own kite walk: {len(held)} of {waits['hops']} hops, "
              f"{sum(ms > 1000 for ms in held)} over 1 s, waited median {median}, {waits['dropped']} never issued;"
              f" melee champion damage on the bot meanwhile {waits['damage'] / 1000:.0f}k")
    else:
        print(f"  {KITE}: none")
    stranded = stranded_breaks(trace)
    print(f"  {CAST_BREAK}: {stranded['breaks']}, with no hop by the bot within {STRANDED_KITE_MS / 1000:.1f} s"
          f" {stranded['stranded']}, melee champion damage on it in the {STRANDED_DAMAGE_MS // 1000} s after those"
          f" {stranded['damage'] / 1000:.0f}k; half-step hops {stranded['short']} of {stranded['hops']}")
    turns = closing_hops(trace)
    if turns["hops"]:
        rest = turns["hops"] - turns["closing"]
        closing = turns["caught"] / turns["closing"] if turns["closing"] else None
        others = turns["open_caught"] / rest if rest else None
        print(f"  {KITE} hops heading toward a melee champion on the bot: {turns['closing']} of {turns['hops']},"
              f" hit within {KITE_CATCH_MS // 1000} s {turns['caught']} ({share(closing)}),"
              f" the rest {turns['open_caught']} of {rest} ({share(others)})")
    print("  speed rows are every raid Sprint or Dash cast in the pull; hp is the bot's health in the last sample at or"
          " before the cast or first hop; melee and other are the"
          f" champions with the bot as target then, nearest the nearest of those melee champions then and its"
          f" distance, {looks} the nearest one's distance in yd"
          f" after, dropped none of them on the bot {DROPPED_MS // 1000} s after; a kite is a bot's {KITE} hops"
          f" under {KITE_GAP_MS // 1000} s apart, heal its nearest other living healer {KITE_HEAL_AFTER_MS // 1000} s"
          f" after its last hop; a death's melee is the melee champions' share of the champion"
          f" damage on it in the {DEATH_DAMAGE_MS // 1000} s before, kited a {KITE} or {NITRO} note on it in the"
          f" {DEATH_KITE_MS // 1000} s before, pinned by the champion roots, stuns and slows landing on it in the"
          f" {DEATH_PIN_MS // 1000} s before; a champion's strike reach is how far its weapon specials reach a"
          f" bot while both move, the Tauren two {TAUREN_REACH + PLAYER_REACH + STRIKE_PAST_REACHES:.1f} yd, the"
          f" rest {CHAMPION_REACH + PLAYER_REACH + STRIKE_PAST_REACHES:.1f}")


def focus_counts(snap: dict, targets, roster) -> collections.Counter:
    """Living champions per living raid member that is their target, in one snapshot."""
    rows = snap.get("u", [])
    alive = {row[0] for row in rows if row[0] in roster and row[5] > 0}
    return collections.Counter(row[7] for row in rows if row[0] in targets and len(row) > 7 and row[5] > 0
                               and row[7] in alive)


def focus_peaks(trace: Trace) -> collections.Counter:
    """Most champions on one raid member -> how many samples from the pull had that."""
    if encounter_of(trace) != ENCOUNTER:
        return collections.Counter()
    targets, roster, start = champions(trace), roster_guids(trace), pull_start(trace)
    return collections.Counter(max(focus_counts(snap, targets, roster).values(), default=0)
                               for snap in frames(trace) if snap["t"] >= start)


def focus_episodes(trace: Trace) -> list[dict]:
    """Spans with FOCUS_MIN+ living champions on one raid member: `g`, `start`, `stop`, `peak`, `hp` at the
    start, `low`, `died` (a death by 3 s past the end, else None) and `cover`, `(offset, name, by)` per
    external on it or immunity of its own from 1 s before the start to the end."""
    if encounter_of(trace) != ENCOUNTER:
        return []
    targets, roster, start = champions(trace), roster_guids(trace), pull_start(trace)
    open_spans: dict[int, dict] = {}
    done = []
    for snap in frames(trace):
        if snap["t"] < start:
            continue
        counts = focus_counts(snap, targets, roster)
        health = {row[0]: row[5] for row in snap.get("u", []) if row[0] in roster}
        for guid in list(open_spans):
            span = open_spans[guid]
            if counts.get(guid, 0) >= FOCUS_MIN:
                span["stop"] = snap["t"]
                span["peak"] = max(span["peak"], counts[guid])
                span["low"] = min(span["low"], health.get(guid, span["low"]))
            else:
                done.append(open_spans.pop(guid))
        for guid, count in counts.items():
            if count >= FOCUS_MIN and guid not in open_spans:
                open_spans[guid] = {"g": guid, "start": snap["t"], "stop": snap["t"], "peak": count,
                                    "hp": health[guid], "low": health[guid]}
    done.extend(open_spans.values())
    deaths = [(rec["t"], rec["g"]) for rec in combat_deaths(trace)]
    casts = [rec for rec in trace.of("cast") if rec.get("sp") in FOCUS_COVER and not rec.get("tr")]
    for span in done:
        span["died"] = next((when for when, guid in deaths
                             if guid == span["g"] and span["start"] <= when <= span["stop"] + 3000), None)
        span["cover"] = [(rec["t"] - span["start"], FOCUS_COVER[rec["sp"]], rec.get("s")) for rec in casts
                         if span["start"] - FOCUS_COVER_LEAD_MS <= rec["t"] <= span["stop"]
                         and (rec.get("tgt") == span["g"] if rec["sp"] not in FOCUS_SELF
                              else rec.get("s") == span["g"])]
    return sorted(done, key=lambda span: (span["start"], span["g"]))


def repick_checks(trace: Trace) -> list[dict]:
    """Per `fc.repick`: `t`, `predicted`, the last `fc.nextfocus` member held in the 1.5 s up to it (0 for
    none), and `actual` with `count`, the member with the most champions on it 1.5 s later."""
    if encounter_of(trace) != ENCOUNTER:
        return []
    targets, roster = champions(trace), roster_guids(trace)
    spans = [(as_guid(value), begin, stop) for value, begin, stop in latch_spans(trace, NEXT_FOCUS, pull_end(trace))
             if as_guid(value)]
    snaps = list(frames(trace))
    out = []
    for rec in notes(trace, REPICK):
        when = rec["t"]
        held = [guid for guid, begin, stop in spans if begin <= when and stop >= when - REPICK_PREDICT_MS]
        later = next((snap for snap in snaps if snap["t"] >= when + REPICK_SETTLE_MS), None)
        counts = focus_counts(later, targets, roster) if later else collections.Counter()
        actual, count = counts.most_common(1)[0] if counts else (0, 0)
        out.append({"t": when, "predicted": held[-1] if held else 0, "actual": actual, "count": count})
    return out


def show_focus(trace: Trace) -> None:
    print("FOCUS")
    peaks = focus_peaks(trace)
    total = sum(peaks.values())
    if not total:
        print("  no champion in the snapshots")
        return
    print(f"  most champions on one raid member, share of {total} samples: "
          + ", ".join(f"{count}: {100 * samples / total:.0f}%" for count, samples in sorted(peaks.items())))
    episodes = focus_episodes(trace)
    if episodes:
        print(f"\n  {'start':>9} {'length':>6} {'member':14} {'role':6} {'peak':>4} {'hp>low':>9} {'died':>9}  cover")
    for span in episodes:
        cover = ", ".join(f"{name} {offset / 1000:+.1f}s" for offset, name, _ in span["cover"]) or "-"
        died = clock(span["died"]) if span["died"] is not None else "-"
        print(f"  {clock(span['start']):>9} {(span['stop'] - span['start']) / 1000:5.1f}s"
              f" {trace.name(span['g'])[:14]:14} {trace.role(span['g']):6} {span['peak']:4}"
              f" {span['hp']:4.0f}>{span['low']:<4.0f} {died:>9}  {cover}")
    checks = repick_checks(trace)
    if checks:
        right = sum(1 for row in checks if row["predicted"] and row["predicted"] == row["actual"])
        print(f"\n  {REPICK}: {len(checks)}, {NEXT_FOCUS} named the member with the most champions"
              f" {REPICK_SETTLE_MS / 1000:.1f} s later after {right} of them")
        for row in checks:
            predicted = trace.name(row["predicted"]) if row["predicted"] else "-"
            actual = f"{trace.name(row['actual'])} {row['count']}" if row["actual"] else "-"
            print(f"    {clock(row['t']):>9} predicted {predicted[:14]:14} then {actual}")
    else:
        print(f"\n  no {REPICK}")
    print(f"  a focus is {FOCUS_MIN}+ living champions with one raid member as target; cover is an external"
          f" on it or its own Divine Shield or Ice Block from {FOCUS_COVER_LEAD_MS / 1000:.0f} s before the"
          f" start, timed from the start; died is a death by 3 s past the end")


def show_ball(trace: Trace) -> None:
    print("THE DEATH BALL")
    engage = first_engage(trace)
    if engage:
        who = "human" if engage["by"] in trace.humans else "bot"
        print(f"  first raid cast on a champion: {clock(engage['t'])} {trace.name(engage['by'])} ({who})"
              f" {trace.spell(engage['spell'])} on {trace.name(engage['target'])}")
    picks = first_picks(trace)
    if picks:
        roles = collections.Counter(trace.role(victim) for _, _, victim in picks)
        print(f"  first picks: tank {roles['tank']} of {len(picks)} ({100 * roles['tank'] // len(picks)}%), "
              + ", ".join(f"{role} {roles[role]}" for role in PACK_ROLES[1:]))
    windows = ball_windows(trace)
    if not windows:
        print("  no champion in the snapshots")
        return
    print(f"  {'from':>8} {'champion targets tank/melee/ranged/heal/other %':47} {'ranged':>7} {'heal':>6}")
    for window in windows:
        total = sum(window["targets"].values()) or 1
        shares = "/".join(f"{100 * window['targets'][role] // total:3d}"
                          for role in ("tank", "melee", "ranged", "heal", "other"))
        ranged = "-" if window["ranged"] is None else f"{window['ranged']:.1f}"
        heal = "-" if window["heal"] is None else f"{window['heal']:.1f}"
        print(f"  {clock(window['start']):>8} {shares:47} {ranged:>7} {heal:>6}")

    rows = kill_isolation(trace)
    if rows:
        print(f"\n  {'kill target':20} {'from':>9} {'length':>7} {'off pack':>8} {'clear of healers':>16}")
        for row in rows:
            pack = "-" if row["pack"] is None else f"{row['pack']:.1f}"
            clear = "-" if row["clear"] is None else f"{100 * row['clear']:.0f}%"
            print(f"  {trace.name(row['guid'])[:20]:20} {clock(row['start']):>9}"
                  f" {(row['stop'] - row['start']) / 1000:6.1f}s {pack:>8} {clear:>16}")

    loose = escapee_seconds(trace)
    if loose:
        print("\n  escapees, s off the landing spot neither iced nor on a tank: " + ", ".join(
            f"{trace.name(guid)} {seconds:.0f}" for guid, seconds in sorted(loose.items(), key=lambda kv: -kv[1])
            if seconds >= 1))
    print(f"  the pack centre is the champions within {BALL_ANCHOR_RADIUS:.0f} yd of where they landed (their"
          f" centroid in the first snapshot), the kill target left out; clear means no other champion healer"
          f" within {BALL_HEAL_REACH:.0f} yd; ranged and heal are medians to the pack centre in yd")


def opener_holds(trace: Trace) -> list[dict]:
    """Each `fc.opener` hold: `bot`, `spell`, `start`, `stop`, and `cast`, whether the bot cast an opener spell
    inside it."""
    casts = [(rec["t"], rec.get("s")) for rec in trace.of("cast") if rec.get("sp") in OPENER_SPELLS]
    return [{"bot": hold["bot"], "spell": as_guid(hold["value"]), "start": hold["start"], "stop": hold["stop"],
             "cast": any(by == hold["bot"] and hold["start"] <= when <= hold["stop"] for when, by in casts)}
            for hold in duty_holds(trace, OPENER)]


def trinket_triggers(trace: Trace) -> list[dict]:
    """Per champion PvP trinket cast: `t`, `champion`, and the cast that set it off in the 1.5 s before: the
    latest opener AoE whose caster stood within 12 yd of it in the snapshot nearest the cast, else the latest
    raid or pet cast on it that pops a trinket (TRINKET_POPPERS): `spell`, `by` and `at`, all None when neither
    shows; `aoe`, whether it was the AoE, and `opener`, whether its caster (a pet's owner) held `fc.opener`
    then."""
    trinkets = champion_trinkets(trace)
    if not trinkets:
        return []
    casts = [rec for rec in trace.of("cast") if raid_caster(trace, rec.get("s")) is not None]
    holds = duty_holds(trace, OPENER)
    out = []
    for when, champion in trinkets:
        window = [rec for rec in casts if when - TRINKET_CAUSE_MS <= rec["t"] <= when]
        cause = None
        for rec in reversed(window):
            if rec.get("sp") not in OPENER_SPELLS:
                continue
            snap = snap_near(trace, rec["t"])
            rows = {row[0]: row for row in snap.get("u", [])} if snap else {}
            if champion in rows and rec["s"] in rows and distance(rows[champion], rows[rec["s"]]) <= NOVA_REACH:
                cause = rec
                break
        aoe = cause is not None
        if cause is None:
            aimed = [rec for rec in window if rec.get("tgt") == champion and rec.get("sp") in TRINKET_POPPERS]
            cause = aimed[-1] if aimed else None
        row = {"t": when, "champion": champion, "spell": None, "by": None, "at": None, "aoe": False,
               "opener": False}
        if cause is not None:
            caster = raid_caster(trace, cause["s"])
            row.update(spell=cause.get("sp"), by=cause["s"], at=cause["t"], aoe=aoe,
                       opener=any(hold["bot"] == caster and hold["start"] <= cause["t"] <= hold["stop"]
                                  for hold in holds))
        out.append(row)
    return out


def iced_trinkets(trace: Trace, rows: list[dict] | None = None) -> list[dict]:
    """The `trinket_triggers` rows whose champion an ice duty held in Chains of Ice (`iced_at`), each with `back`,
    ms from the trinket to that duty DK's next Chains of Ice on it inside the duty, None without one."""
    rows = trinket_triggers(trace) if rows is None else rows
    duties = ice_duties(trace)
    out = []
    for row in rows:
        if not iced_at(duties, row["champion"], row["t"]):
            continue
        after = [cast_at for _, iced, start, stop, casts in duties
                 if iced == row["champion"] and start <= row["t"] <= stop for cast_at in casts if cast_at > row["t"]]
        out.append({**row, "back": min(after) - row["t"] if after else None})
    return out


def trigger_name(trace: Trace, spell: int | None) -> str:
    if spell is None:
        return "none seen"
    return OPENER_SPELLS.get(spell) or TRINKET_POPPERS.get(spell) or trace.spells.get(spell) or f"spell {spell}"


def show_trinket(trace: Trace) -> None:
    print("TRINKETS")
    holds = opener_holds(trace)
    print(f"  {OPENER} holds: {len(holds)}" + (f", {sum(hold['cast'] for hold in holds)} with the holder's cast"
                                                if holds else ""))
    for hold in holds:
        print(f"    {clock(hold['start']):>9}-{clock(hold['stop']):<9} {trace.name(hold['bot'])[:14]:14}"
              f" {trigger_name(trace, hold['spell']):18} {'cast' if hold['cast'] else '-'}")
    rows = trinket_triggers(trace)
    if not rows:
        print("  no champion PvP trinket")
        return
    print(f"\n  {'at':>9} {'champion':20} {'spec':20} {'trigger':20} {'by':14} {'before':>6} {'aoe':>3} {'opener':>6}")
    for row in rows:
        seen = row["spell"] is not None
        before = f"{(row['t'] - row['at']) / 1000:.1f}s" if seen else "-"
        print(f"  {clock(row['t']):>9} {trace.name(row['champion'])[:20]:20} {spec(trace, row['champion'])[:20]:20}"
              f" {trigger_name(trace, row['spell'])[:20]:20} {(trace.name(row['by']) if seen else '-')[:14]:14}"
              f" {before:>6} {'yes' if row['aoe'] else '-':>3} {'yes' if row['opener'] else '-':>6}")
    tally = collections.Counter(trigger_name(trace, row["spell"]) for row in rows)
    print("\n  by trigger: " + ", ".join(f"{name} {count}" for name, count in
                                       sorted(tally.items(), key=lambda kv: (-kv[1], kv[0]))))
    burned = [row for row in rows if row["spell"] in OPENER_SPELLS]
    print(f"  burned by opener AoE: {len(burned)} of {len(rows)} ({100 * len(burned) / len(rows):.0f}%),"
          f" {sum(row['opener'] for row in burned)} by an {OPENER} holder")
    iced = iced_trinkets(trace, rows)
    if iced:
        backs = [row["back"] for row in iced if row["back"] is not None]
        tally = collections.Counter(trigger_name(trace, row["spell"]) for row in iced)
        print(f"  on a champion an ice duty held in Chains of Ice: {len(iced)}, "
              + ", ".join(f"{name} {count}" for name, count in sorted(tally.items(), key=lambda kv: (-kv[1], kv[0])))
              + (f"; its DK's Chains back a median {statistics.median(backs) / 1000:.1f} s after, never"
                 f" {len(iced) - len(backs)}" if backs else "; its DK's Chains never back"))
    else:
        print("  on a champion an ice duty held in Chains of Ice: none")
    print(f"  a trigger is the latest opener AoE (a fear or Frost Nova) in the {TRINKET_CAUSE_MS / 1000:.1f} s"
          f" before the trinket whose caster stood within {NOVA_REACH:.0f} yd of the champion (aoe), else the"
          f" latest raid or pet fear, stun or confuse on it; before is how long ahead of the trinket it went out;"
          f" opener marks a caster holding {OPENER} at its cast")


SECTIONS = (
    ("kill", "each kill target hold: why, how long, health, who was on it, a healer alive off the latch",
     show_kill),
    ("cc", "CC duties, CC held and fear uptime per champion, casts started and landed, the pace, raid hits"
           " on breakable CC", show_cc),
    ("heals", "champion cast-time heals and the interrupts that followed", show_heals),
    ("burst", "lust, Exhaustion or Sated carried in, first burst cooldown per bot, burst vetoes", show_burst),
    ("fear", "fears on the raid, Fear Ward and Tremor Totem", show_fear),
    ("dispel", "champion CC on the raid, the dispels on it, Unstable Affliction backlash", show_dispel),
    ("purge", "raid offensive dispels on champions, kill target or not, by spell and class", show_purge),
    ("hop", "champion shields, fc.physical holds, Mass Dispel after a shield, the return", show_hop),
    ("aoe", "raid victims per champion crowd-AoE cast, hits per victim for the channels, Bladestorm ticks on"
            " raiders by how they came, casts broken for a dodge", show_aoe),
    ("adds", "champion totems and treants, treant damage, fc.totem holds, raid Greater Fire Elementals",
     show_adds),
    ("pack", "champions round each role, early melee deaths, first kill, longest stall, grips", show_pack),
    ("chain", "each player's pull: the bot DK links by post and the player's grip, skipped links, gaps, carry,"
     " order; bot grips outside a pull", show_chain),
    ("peel", "snares and peels on melee champions, full-speed chases, Disarm against Bladestorm, externals,"
             " battle res, taunts",
     show_peel),
    ("ice", "each DK's ice duty: Chains of Ice uptime and gaps, Frost spenders, how far the champion moved, the"
     " share on the DK, its other victims and the deaths it caused, its wall holds (those with its Chains due)"
     " and grips; melee champions never iced", show_ice),
    ("dots", "the DoT specs' DoTs on the kill target and the ice-named champions: uptime, casts anywhere else, the"
     " champion health lost off the kill target, control on healers and casters, how much they were chased",
     show_dots),
    ("stands", "stand moves, jumps and path against net, healers moving and casting, movers, healing, the Cyclone"
              " stand, Nitro Boosts"
     " uses by reason", show_stands),
    ("damage", "damage to the raid per champion, and how the melee were controlled", show_damage),
    ("personal", "personal defensives and the health they went up at, per death, escapes and kites", show_personal),
    ("focus", "champions piled on one raid member: the episodes, the cover in them, the re-pick predictions",
     show_focus),
    ("ball", "the death ball: the start and first picks, champion targets by role, kill target off the pack,"
     " escapees", show_ball),
    ("trinket", "fc.opener holds, what set off each champion PvP trinket, the share the opener AoE burned",
     show_trinket),
    ("vetoes", "the Faction Champions multipliers and rules, by action", show_vetoes),
)


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner)


if __name__ == "__main__":
    sys.exit(main())
