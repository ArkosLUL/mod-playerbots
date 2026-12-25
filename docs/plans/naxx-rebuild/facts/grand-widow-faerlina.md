# Fact sheet: boss_faerlina

Script `src/server/scripts/Northrend/Naxxramas/boss_faerlina.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-25T22:39:32).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_faerlina

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| task L93 | 1200ms (JustEngagedWith) | - | - | - | 93 |
| task L106 | same (JustEngagedWith) | 1min; 30s | FRENZY 28798 (Frenzy) | - | 106-115 |

## Summons in the script

- boss_faerlina / SummonHelpers: me->SummonCreature(NPC_NAXXRAMAS_WORSHIPPER, 3362.66f, -3620.97f, 261.08f, 4.57276f); (L70)
- boss_faerlina / SummonHelpers: me->SummonCreature(NPC_NAXXRAMAS_WORSHIPPER, 3344.3f, -3618.31f, 261.08f, 4.69494f); (L71)
- boss_faerlina / SummonHelpers: me->SummonCreature(NPC_NAXXRAMAS_WORSHIPPER, 3356.71f, -3620.05f, 261.08f, 4.57276f); (L72)
- boss_faerlina / SummonHelpers: me->SummonCreature(NPC_NAXXRAMAS_WORSHIPPER, 3350.26f, -3619.11f, 261.08f, 4.67748f); (L73)
- boss_faerlina / SummonHelpers: me->SummonCreature(NPC_NAXXRAMAS_FOLLOWER, 3347.49f, -3617.59f, 261.0f, 4.49f); [if (Is25ManRaid())] (L76)
- boss_faerlina / SummonHelpers: me->SummonCreature(NPC_NAXXRAMAS_FOLLOWER, 3359.64f, -3619.16f, 261.0f, 4.56f); [if (Is25ManRaid())] (L77)

## Casts outside the timers

- boss_faerlina / JustEngagedWith: POISON_BOLT_VOLLEY 28796 (Poison Bolt Volley) (L99)
- boss_faerlina / JustEngagedWith: RAIN_OF_FIRE 28794 (Rain of Fire) (L103)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values. A creature's area round a source, destination or target reaches exactly that far, centre to centre; a cone, a ground patch and an area aura on a unit reach further by the target's object size (1.5 yd for a player). Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in `spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### FRENZY 28798 Frenzy
Ids: 10N 28798, 25N 54100, 10H 28798, 25H 54100
- school physical, cast 0 ms, duration 1800 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 150, tgt UNIT_CASTER, misc 1
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 10N 50 / 25N 75 / 10H 50 / 25H 75, tgt UNIT_CASTER
  - e3 APPLY_AURA, MOD_SCALE, value 50, tgt UNIT_CASTER

### POISON_BOLT_VOLLEY 28796 Poison Bolt Volley
Ids: 10N 28796, 25N 54098, 10H 28796, 25H 54098
- school nature, cast 0 ms, duration 8 s, range 100 yd, speed 40 yd/s, dispel POISON, stacks 3
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 2625..3375 / 25N 3375..4125 / 10H 2625..3375 / 25H 3375..4125, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd
  - e2 APPLY_AURA, PERIODIC_DAMAGE, value 10N 1480..1720 / 25N 1900..2100 / 10H 1480..1720 / 25H 1900..2100, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd, every 2 s

### RAIN_OF_FIRE 28794 Rain of Fire
Ids: 10N 28794, 25N 54099, 10H 28794, 25H 54099
- school fire, cast 0 ms, duration 6 s, range 40 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_AURA_ICON, 3:ONLY_ON_PLAYER
  - e1 PERSISTENT_AREA_AURA, PERIODIC_DAMAGE, value 10N 2313..2687 / 25N 2960..3440 / 10H 2313..2687 / 25H 2960..3440, tgt DEST_DYNOBJ_ENEMY, r 10 yd, every 2 s

### WIDOWS_EMBRACE 28732 Widow's Embrace
Ids: 10N 28732, 25N 54097, 10H 28732, 25H 54097
- school arcane, cast 0 ms, duration 30 s
- attributes 0:IS_ABILITY, 0:ALLOW_CAST_WHILE_DEAD, 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_AUTOCAST_AI, 2:IGNORE_LINE_OF_SIGHT, 5:NOT_ON_PLAYER, 5:NOT_ON_PLAYER_CONTROLLED_NPC
  - e1 APPLY_AURA, MOD_CASTING_SPEED_NOT_STACK, value -25, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 15 yd
  - e2 SCRIPT_EFFECT, tgt UNIT_CASTER
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 15953 0
- conditions implicit target effect mask 1, else group 0: ALIVE 0 0 0
- conditions implicit target effect mask 1, else group 1: OBJECT_ENTRY_GUID 3 351007 0
- conditions implicit target effect mask 1, else group 1: ALIVE 0 0 0

### 56107 Berserker Charge
From creature 16505 SmartAI UPDATE_IC CAST.
- school physical, cast 0 ms, range 40 yd, speed 27 yd/s
- attributes 0:IS_ABILITY, 7:ATTACK_ON_CHARGE_TO_UNIT
  - e1 CHARGE, tgt UNIT_TARGET_ENEMY
  - e2 KNOCK_BACK, value 120, tgt UNIT_TARGET_ENEMY, misc 175
  - e3 SCHOOL_DAMAGE, value 5100..6900, tgt UNIT_TARGET_ENEMY

### 54093 Silence
From creature 16505 SmartAI UPDATE_IC CAST.
- school nature, cast 0 ms, duration 6 s, mechanic SILENCE
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 APPLY_AURA, MOD_SILENCE, value 1, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd

### 54095 Fireball
From creature 16506 template spell.
Ids: 10N 54095, 25N 54096, 10H 54095, 25H 54096
- school fire, cast 2.5 s, range 45 yd, speed 24 yd/s
- attributes 0:NOT_SHAPESHIFTED
  - e1 SCHOOL_DAMAGE, value 10N 2025..2475 / 25N 2475..3025 / 10H 2025..2475 / 25H 2475..3025, tgt UNIT_TARGET_ENEMY

## Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 16505 | Naxxramas Follower | 10N | 208,528 | 2.50 | 10.00 | 2 s | 7.5 | - | - | - |
| 29273 | Naxxramas Follower | 25N | 419,440 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16505 | Naxxramas Follower | 10H | 208,528 | 2.50 | 10.00 | 2 s | 7.5 | - | - | - |
| 29273 | Naxxramas Follower | 25H | 419,440 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16506 | Naxxramas Worshipper | 10N | 83,888 | 2.50 | 10.00 | 2 s | 7.5 | - | - | - |
| 29274 | Naxxramas Worshipper | 25N | 209,720 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16506 | Naxxramas Worshipper | 10H | 83,888 | 2.50 | 10.00 | 2 s | 7.5 | - | - | - |
| 29274 | Naxxramas Worshipper | 25H | 209,720 | 2.50 | 8.00 | 2 s | 13 | - | - | - |

Immunities (`creature_immunities`):

- Naxxramas Follower 16505, Naxxramas Follower 29273, Naxxramas Worshipper 29274: mechanics DISORIENTED,DISTRACT,FEAR,ROOT,SLEEP,SNARE,FREEZE,KNOCKOUT,BANDAGE,POLYMORPH,BANISH,SHIELD,SHACKLE,MOUNT,TURN,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
- Naxxramas Worshipper 16506: mechanics CHARM,DISORIENTED,DISTRACT,FEAR,ROOT,SLEEP,SNARE,FREEZE,KNOCKOUT,BANDAGE,POLYMORPH,BANISH,SHIELD,SHACKLE,MOUNT,TURN,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED

SmartAI rows (`smart_scripts`, event params 1-4 as stored):

- 16505 #0 UPDATE_IC (1000 1000 16000 21000) -> CAST 56107: Naxxramas Follower - In Combat - Cast 'Berserker Charge'
- 16505 #1 UPDATE_IC (5000 7000 11000 15000) -> CAST 54093: Naxxramas Follower - In Combat - Cast 'Silence'
- 16505 #2 KILL (0 0 1 0) -> SET_INST_DATA 119: Naxxramas Follower - On Killed Unit - Set Instance Data 119 to 0
- 16505 #3 AGGRO (0 0 0 0) -> CALL_FOR_HELP 15: Naxxramas Follower - On Aggro - Call For Help
- 16506 #0 UPDATE_IC (3000 5000 2500 2500) -> CAST 54095: Naxxramas Worshipper - In Combat - Cast 'Fireball'
- 16506 #1 DEATH (0 0 0 0) -> CAST 28732: Naxxramas Worshipper - On Just Died - Cast 'Widow`s Embrace' (Normal Dungeon)
- 16506 #2 KILL (0 0 1 0) -> SET_INST_DATA 119: Naxxramas Worshipper - On Killed Unit - Set Instance Data 119 to 0
- 16506 #3 AGGRO (0 0 0 0) -> CALL_FOR_HELP 15: Naxxramas Worshipper - On Aggro - Call For Help
