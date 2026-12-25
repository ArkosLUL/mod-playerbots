# Fact sheet: boss_gluth

Script `src/server/scripts/Northrend/Naxxramas/boss_gluth.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-25T22:39:32).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_gluth

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| MORTAL_WOUND | 10s (JustEngagedWith) | 10s | MORTAL_WOUND 25646 (Mortal Wound) | - | 109-188 |
| ENRAGE | 22s (JustEngagedWith) | 22s | ENRAGE 28371 (Enrage) | - | 110-184 |
| DECIMATE | RAID_MODE(110s, 90s) (JustEngagedWith) | RAID_MODE(110s, 90s) | DECIMATE 28374 (Decimate) | - | 111-193 |
| BERSERK | 6min (JustEngagedWith) | - | BERSERK 26662 (Berserk) | - | 112-179 |
| SUMMON_ZOMBIE | 10s (JustEngagedWith) | 10s | - | - | 113-204 |
| CAN_EAT_ZOMBIE | 1s (JustEngagedWith) | 1s | CHOW_SEARCHER 28404 (Zombie Chow Search), 20000 (Alexander's Test Periodic Aura) | - | 114-210 |

## Summons in the script

- boss_gluth / UpdateAI / EVENT_SUMMON_ZOMBIE: me->SummonCreature(NPC_ZOMBIE_CHOW, zombiePos[1]); [if (Is25ManRaid())] (L199)
- boss_gluth / UpdateAI / EVENT_SUMMON_ZOMBIE: me->SummonCreature(NPC_ZOMBIE_CHOW, zombiePos[2]); [if (Is25ManRaid())] (L200)
- boss_gluth / UpdateAI / EVENT_SUMMON_ZOMBIE: me->SummonCreature(NPC_ZOMBIE_CHOW, zombiePos[0]); (L203)

## Casts outside the timers

- spell_gluth_decimate / HandleScriptEffect: DECIMATE_DAMAGE 28375 (Decimate) (L247)

## Unit states set in the script (aura states, immunities, flags)

- boss_gluth / Reset: me->ApplySpellImmune(SPELL_INFECTED_WOUND, IMMUNITY_ID, SPELL_INFECTED_WOUND, true); (L85)

## Raid-mode constants

- boss_gluth / JustEngagedWith: events.ScheduleEvent(EVENT_DECIMATE, RAID_MODE(110s, 90s)); (L111)
- boss_gluth / UpdateAI / EVENT_DECIMATE: events.Repeat(RAID_MODE(110s, 90s)); (L193)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values. A creature's area round a source, destination or target reaches exactly that far, centre to centre; a cone, a ground patch and an area aura on a unit reach further by the target's object size (1.5 yd for a player). Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in `spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### BERSERK 26662 Berserk
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 500, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 150, tgt UNIT_CASTER
  - e3 APPLY_AURA, LINKED, tgt UNIT_CASTER, triggers 64112

### CHOW_SEARCHER 28404 Zombie Chow Search
- school physical, cast 0 ms, range 10 yd
- attributes 0:DO_NOT_LOG, 2:IGNORE_LINE_OF_SIGHT
  - e1 INSTAKILL, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 10 yd
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 16360 0
- conditions implicit target effect mask 1, else group 0: ALIVE 0 0 0

### DECIMATE 28374 Decimate
Ids: 10N 28374, 25N 54426, 10H 28374, 25H 54426
- school nature, cast 0 ms, duration 3 s, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 2:CANT_CRIT
  - e1 SCRIPT_EFFECT, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 200 yd
  - e2 APPLY_AURA, MOD_STUN, tgt UNIT_CASTER
  - e3 SEND_EVENT, misc 10495
- script spell_gluth_decimate
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 16360 0
- conditions implicit target effect mask 1, else group 0: ALIVE 0 0 0
- conditions implicit target effect mask 1, else group 1: OBJECT_ENTRY_GUID 4 0 0
- conditions implicit target effect mask 1, else group 1: ALIVE 0 0 0

### DECIMATE_DAMAGE 28375 Decimate
- school physical, cast 0 ms, range 50000 yd
- attributes 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 3:IGNORE_CASTER_MODIFIERS, 4:IGNORE_DAMAGE_TAKEN_MODIFIERS
  - e1 SCHOOL_DAMAGE, tgt UNIT_TARGET_ANY
- script spell_gluth_decimate_damage

### ENRAGE 28371 Enrage
Ids: 10N 28371, 25N 54427, 10H 28371, 25H 54427
- school physical, cast 0 ms, duration 8 s, dispel ENRAGE
  - e1 APPLY_AURA, MOD_MELEE_HASTE, value 10N 25 / 25N 100 / 10H 25 / 25H 100, tgt UNIT_CASTER
  - e2 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 10N 25 / 25N 50 / 10H 25 / 25H 50, tgt UNIT_CASTER, misc 127
  - e3 APPLY_AURA, MOD_SCALE, value 25, tgt UNIT_CASTER

### INFECTED_WOUND 29306 Infected Wound
- school nature, cast 0 ms, duration 60 s, range 50000 yd, stacks 99
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES
  - e1 APPLY_AURA, MOD_DAMAGE_TAKEN, value 100, tgt UNIT_TARGET_ENEMY, misc 1
- spell_custom_attr SINGLE_AURA_STACK
- core src/server/game/Spells/SpellInfoCorrections.cpp:1681 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx3 |= SPELL_ATTR3_DOT_STACKING_RULE;`

### MORTAL_WOUND 25646 Mortal Wound
- school physical, cast 0 ms, duration 15 s, range 5 yd, stacks 10
- attributes 0:NO_IMMUNITIES, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, MOD_HEALING_PCT, value -10, tgt UNIT_TARGET_ENEMY, misc 127
- spell_custom_attr SINGLE_AURA_STACK

### 20000 Alexander's Test Periodic Aura
- school physical, cast 0 ms, duration 10 s, range 40 yd, speed 20 yd/s, proc mask 0x15112 chance 100 charges 0
- attributes 1:NO_AUTOCAST_AI, 3:CAN_PROC_FROM_PROCS
  - e1 APPLY_AURA, PERIODIC_ENERGIZE, value 15, tgt UNIT_TARGET_ANY, every 5 s, misc 3
- core src/server/game/Battlegrounds/Battleground.h:155: `INVITATION_REMIND_TIME = 20000, // ms`
- core src/server/game/Battlegrounds/Zones/BattlegroundIC.h:199: `CLOSE_DOORS_TIME = 20000,`
- core src/server/game/Spells/SpellEffects.cpp:4188 Spell::EffectScriptEffect: `overkill->SetMaxDuration(20000);`
- core src/server/game/Spells/SpellEffects.cpp:4189 Spell::EffectScriptEffect: `overkill->SetDuration(20000, true);`
- core src/server/game/Spells/SpellInfoCorrections.cpp:3527 SpellMgr::LoadSpellInfoCorrections: `spellInfo->RecoveryTime = 20000;`

### 29307 Infected Wound
From creature 16360 template spell.
- school nature, cast 0 ms, duration until removed, range 50000 yd, proc mask 0x4 chance 100 charges 0
- attributes 0:IS_ABILITY, 0:PASSIVE, 0:DO_NOT_SHEATH
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_CASTER, triggers 29306
- spell_proc: SpellTypeMask 0, ProcFlags 4, Chance 100, Cooldown 0

### 64112 Berserk
From 26662 effect 3 trigger.
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_INCREASE_SPEED, value 150, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MECHANIC_IMMUNITY_MASK, tgt UNIT_CASTER, misc 1630
  - e3 APPLY_AURA, MOD_SCALE, value 25, tgt UNIT_CASTER
- core src/server/game/Spells/SpellInfo.cpp:2383 SpellInfo::_LoadImmunityInfo: `if (Id == 64112)`

## Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 16360 | Zombie Chow | 10N | 504,000 | 2.50 | 6.00 | 2 s | 7.5 | - | - | - |
| 30303 | Zombie Chow | 25N | 1,008,000 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16360 | Zombie Chow | 10H | 504,000 | 2.50 | 6.00 | 2 s | 7.5 | - | - | - |
| 30303 | Zombie Chow | 25H | 1,008,000 | 2.50 | 8.00 | 2 s | 13 | - | - | - |

Immunities (`creature_immunities`):

- Zombie Chow 16360, Zombie Chow 30303: mechanics FEAR,SLEEP,KNOCKOUT,POLYMORPH,BANISH,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED

SmartAI rows (`smart_scripts`, event params 1-4 as stored):

- 16360 #0 KILL (0 0 1 0) -> SET_INST_DATA 119: Immortal Achievement - player Kill
