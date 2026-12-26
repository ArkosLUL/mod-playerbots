# Fact sheet: boss_anubrekhan

Script `src/server/scripts/Northrend/Naxxramas/boss_anubrekhan.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-25T22:39:32).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_anubrekhan

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| task L135 | 3s (JustEngagedWith) | - | - | - | 135 |

## Summons in the script

- boss_anubrekhan / SummonCryptGuards: me->SummonCreature(NPC_CRYPT_GUARD, cryptguardPositions[0], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000); [if (Is25ManRaid())] (L64)
- boss_anubrekhan / SummonCryptGuards: me->SummonCreature(NPC_CRYPT_GUARD, cryptguardPositions[1], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000); [if (Is25ManRaid())] (L65)
- boss_anubrekhan / JustEngagedWith: me->SummonCreature(NPC_CRYPT_GUARD, cryptguardPositions[2], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000); [if (!Is25ManRaid())] (L123)
- boss_anubrekhan / task L135: me->SummonCreature(NPC_CRYPT_GUARD, cryptguardPositions[2], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000); (L136)

## Casts outside the timers

- boss_anubrekhan / SummonedCreatureDies: SUMMON_CORPSE_SCARABS_10 28864 (Summon Corpse Scarabs (10)) (L90)
- boss_anubrekhan / KilledUnit: SUMMON_CORPSE_SCARABS_5 29105 (Summon Corpse Scarabs (5)) (L107)
- boss_anubrekhan / JustEngagedWith: IMPALE 28783 (Impale) (L128)
- boss_anubrekhan / JustEngagedWith: LOCUST_SWARM 28785 (Locust Swarm) (L133)

## Delayed events (no cast to observe)

- boss_anubrekhan / JustEngagedWith: me->m_Events.AddEventAtOffset([this]() [if (!Is25ManRaid())] (L121)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values. A creature's area round a source, destination or target reaches exactly that far, centre to centre; a cone, a ground patch and an area aura on a unit reach further by the target's object size (1.5 yd for a player). Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in `spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### BERSERK 26662 Berserk
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 500, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 150, tgt UNIT_CASTER
  - e3 APPLY_AURA, LINKED, tgt UNIT_CASTER, triggers 64112

### IMPALE 28783 Impale
Ids: 10N 28783, 25N 56090, 10H 28783, 25H 56090
- school physical, cast 10N 1 s / 25N 0 ms / 10H 1 s / 25H 0 ms, range 45 yd
- attributes 0:IS_ABILITY
  - e1 DUMMY, tgt UNIT_TARGET_ENEMY, r 1 yd
  - e2 SCHOOL_DAMAGE, value 10N 4813..6187 / 25N 5688..7312 / 10H 4813..6187 / 25H 5688..7312, tgt UNIT_CONE_ENEMY_24, r 45 yd, cone 29° (spell_cone)
  - e3 KNOCK_BACK, value 300, tgt UNIT_CONE_ENEMY_24, r 45 yd, cone 29° (spell_cone)

### LOCUST_SWARM 28785 Locust Swarm
Ids: 10N 28785, 25N 54021, 10H 28785, 25H 54021
- school physical, cast 3 s, duration 10N 16 s / 25N 20 s / 10H 16 s / 25H 20 s
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 2 s, triggers 28786
  - e2 APPLY_AURA, MOD_DECREASE_SPEED, value 10N -40 / 25N -25 / 10H -40 / 25H -25, tgt UNIT_CASTER
- script spell_anub_locust_swarm_aura_40

### SUMMON_CORPSE_SCARABS_10 28864 Summon Corpse Scarabs (10)
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD
  - e1 SUMMON, value 10, tgt DEST_CASTER, r 100 yd, summons 16698

### SUMMON_CORPSE_SCARABS_5 29105 Summon Corpse Scarabs (5)
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD
  - e1 SUMMON, value 5, tgt DEST_CASTER, r 100 yd, summons 16698

### 40504 Cleave
From creature 16573 SmartAI UPDATE_IC CAST.
- school physical, cast 0 ms, range 5 yd
- attributes 0:ON_NEXT_SWING_NO_DAMAGE, 0:IS_ABILITY, 0:DO_NOT_SHEATH, 5:MELEE_CHAIN_TARGETING, 5:TREAT_AS_AREA_EFFECT
  - e1 WEAPON_PERCENT_DAMAGE, value 110, tgt UNIT_TARGET_ENEMY, chain 3

### 28969 Acid Spit
From creature 16573 SmartAI UPDATE_IC CAST.
- school nature, cast 0 ms, duration 10 s, range 40 yd, speed 40 yd/s, stacks 99
- attributes 0:DO_NOT_SHEATH, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 500, tgt UNIT_TARGET_ENEMY, every 2 s
- spell_custom_attr SINGLE_AURA_STACK

### 56098 Acid Spit
From creature 16573 SmartAI UPDATE_IC CAST.
- school nature, cast 0 ms, duration 10 s, range 40 yd, speed 40 yd/s, stacks 99
- attributes 0:DO_NOT_SHEATH, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 600, tgt UNIT_TARGET_ENEMY, every 2 s
- spell_custom_attr SINGLE_AURA_STACK

### 8269 Frenzy
From creature 16573 SmartAI HEALTH_PCT CAST.
- school physical, cast 0 ms, duration 120 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_DONE, value 50, tgt UNIT_CASTER, misc 1
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 60, tgt UNIT_CASTER
  - e3 APPLY_AURA, MOD_SCALE, value 15, tgt UNIT_CASTER

### 64112 Berserk
From 26662 effect 3 trigger.
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_INCREASE_SPEED, value 150, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MECHANIC_IMMUNITY_MASK, tgt UNIT_CASTER, misc 1630
  - e3 APPLY_AURA, MOD_SCALE, value 25, tgt UNIT_CASTER
- core src/server/game/Spells/SpellInfo.cpp:2383 SpellInfo::_LoadImmunityInfo: `if (Id == 64112)`

### 28786 Locust Swarm
From 28785 effect 1 trigger.
- school nature, cast 0 ms, duration 6 s, stacks 99
- attributes 0:IS_ABILITY, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 1313..1687, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 25 yd, every 2 s
  - e2 APPLY_AURA, MOD_SILENCE, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 25 yd
  - e3 APPLY_AURA, MOD_PACIFY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 25 yd

### 54022 Locust Swarm
From 54021 effect 1 trigger.
- school nature, cast 0 ms, duration 6 s, stacks 99
- attributes 0:IS_ABILITY, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 875..1125, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 30 yd, every 2 s
  - e2 APPLY_AURA, MOD_SILENCE, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 30 yd
  - e3 APPLY_AURA, MOD_PACIFY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 30 yd

## Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 16573 | Crypt Guard | 10N | 234,594 | 2.50 | 10.00 | 1 s | 7.5 | - | Ground 1, Swim 1 | - |
| 29256 | Crypt Guard | 25N | 521,320 | 2.50 | 8.00 | 2 s | 13 | - | Ground 1, Swim 1 | - |
| 16573 | Crypt Guard | 10H | 234,594 | 2.50 | 10.00 | 1 s | 7.5 | - | Ground 1, Swim 1 | - |
| 29256 | Crypt Guard | 25H | 521,320 | 2.50 | 8.00 | 2 s | 13 | - | Ground 1, Swim 1 | - |
| 16698 | Corpse Scarab | 10N | 12,600 | 2.08 | 15.00 | 1 s | 1 | - | - | - |
| 29267 | Corpse Scarab | 25N | 25,200 | 2.08 | 8.00 | 2 s | 1 | - | - | - |
| 16698 | Corpse Scarab | 10H | 12,600 | 2.08 | 15.00 | 1 s | 1 | - | - | - |
| 29267 | Corpse Scarab | 25H | 25,200 | 2.08 | 8.00 | 2 s | 1 | - | - | - |

Immunities (`creature_immunities`):

- Crypt Guard 16573, Crypt Guard 29256: mechanics DISORIENTED,DISTRACT,FEAR,ROOT,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,BANDAGE,POLYMORPH,BANISH,SHIELD,SHACKLE,MOUNT,TURN,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
- Corpse Scarab 16698, Corpse Scarab 29267: mechanics CHARM,FEAR,SLEEP,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED

SmartAI rows (`smart_scripts`, event params 1-4 as stored):

- 16573 #0 UPDATE_IC (7000 9000 7000 9000) -> CAST 40504: Cast Spell IC
- 16573 #1 UPDATE_IC (500 500 4000 7000) -> CAST 28969: Crypt Guard - In Combat - CastVictim Acid Spit
- 16573 #2 UPDATE_IC (500 500 4000 7000) -> CAST 56098: Crypt Guard - In Combat - CastVictim Acid Spit
- 16573 #3 HEALTH_PCT (0 29 120000 120000) -> CAST 8269: Crypt Guard - On 30% HP - CastSelf Frenzy
- 16573 #4 KILL (0 0 1 0) -> SET_INST_DATA 119: Immortal Achievement - player Kill
- 16573 #5 HEALTH_PCT (0 29 120000 120000) -> TALK 0: Crypt Guard - On 30% HP - Say EMOTE_FRENZY
- 16573 #6 AGGRO (0 0 0 0) -> CALL_FOR_HELP 60: Crypt Guard - On Aggro - Call For Help
- 16698 #0 KILL (0 0 1 0) -> SET_INST_DATA 119: Immortal Achievement - player Kill
