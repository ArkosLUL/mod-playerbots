# Fact sheet: boss_noth

Script `src/server/scripts/Northrend/Naxxramas/boss_noth.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-25T22:39:32).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_noth

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| MOVE_TO_BALCONY | 110s (StartGroundPhase) | - | TELEPORT 29216 (Teleport) | - | 100-220 |
| CURSE | 15s (StartGroundPhase) | 25s | CURSE_OF_THE_PLAGUEBRINGER 29213 (Curse of the Plaguebringer) | - | 101-206 |
| SUMMON_PLAGUED_WARRIOR_ANNOUNCE | 10s (StartGroundPhase) | 30s | - | - | 102-211 |
| BLINK | 26s [if (Is25ManRaid())] (StartGroundPhase) | 30s | CRIPPLE 29212 (Cripple), BLINK 29208 (Blink) | - | 105-228 |
| BALCONY_SUMMON_ANNOUNCE | 4s (StartBalconyPhase) | 30s | - | - | 116-233 |
| MOVE_TO_GROUND | 70s (StartBalconyPhase) | - | TELEPORT_BACK 29231 (Teleport Return), BERSERK 68378 (Berserk) | - | 117-258 |
| SUMMON_PLAGUED_WARRIOR_REAL | 4s (UpdateAI / EVENT_SUMMON_PLAGUED_WARRIOR_ANNOUNCE) | - | SUMMON_PLAGUED_WARRIORS 29237 (Summon Skeletons) | - | 212-215 |
| BALCONY_SUMMON_REAL | 4s (UpdateAI / EVENT_BALCONY_SUMMON_ANNOUNCE) | - | SUMMON_PLAGUED_WARRIORS 29237 (Summon Skeletons) | - | 234-237 |

## Summons in the script

- boss_noth / SummonHelper: me->SummonCreature(entry, summoningPosition[urand(0, 4)]); (L124)

## Casts outside the timers

- boss_noth / Reset: TELEPORT_BACK 29231 (Teleport Return) (L141)

## Room and boundary

- boss_noth / IsInRoom: if (me->GetExactDist(2684.8f, -3502.5f, 261.3f) > 80.0f) (L130)

## Unit states set in the script (aura states, immunities, flags)

- boss_noth / StartGroundPhase: me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_DISABLE_MOVE); (L97)
- boss_noth / StartGroundPhase: me->SetControlled(false, UNIT_STATE_ROOT); (L98)
- boss_noth / StartBalconyPhase: me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_DISABLE_MOVE); (L113)
- boss_noth / StartBalconyPhase: me->SetControlled(true, UNIT_STATE_ROOT); (L114)
- boss_noth / Reset: me->SetControlled(false, UNIT_STATE_ROOT); (L142)
- boss_noth / EnterEvadeMode: me->SetControlled(false, UNIT_STATE_ROOT); (L149)
- boss_noth / JustDied: me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_DISABLE_MOVE); (L170)

## Raid-mode constants

- boss_noth / UpdateAI / EVENT_CURSE: me->CastCustomSpell(SPELL_CURSE_OF_THE_PLAGUEBRINGER, SPELLVALUE_MAX_TARGETS, RAID_MODE(3, 10), me, false); (L204)
- boss_noth / UpdateAI / EVENT_SUMMON_PLAGUED_WARRIOR_REAL: SummonHelper(NPC_PLAGUED_WARRIOR, RAID_MODE(2, 3)); (L216)
- boss_noth / UpdateAI / EVENT_BALCONY_SUMMON_REAL > 0: SummonHelper(NPC_PLAGUED_CHAMPION, RAID_MODE(2, 4)); (L241)
- boss_noth / UpdateAI / EVENT_BALCONY_SUMMON_REAL > 1: SummonHelper(NPC_PLAGUED_CHAMPION, RAID_MODE(1, 2)); (L244)
- boss_noth / UpdateAI / EVENT_BALCONY_SUMMON_REAL > 1: SummonHelper(NPC_PLAGUED_GUARDIAN, RAID_MODE(1, 2)); (L245)
- boss_noth / UpdateAI / EVENT_BALCONY_SUMMON_REAL > 1: SummonHelper(NPC_PLAGUED_GUARDIAN, RAID_MODE(2, 4)); (L248)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values. A creature's area round a source, destination or target reaches exactly that far, centre to centre; a cone, a ground patch and an area aura on a unit reach further by the target's object size (1.5 yd for a player). Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in `spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### BERSERK 68378 Berserk
- school physical, cast 0 ms, duration 1800 s, range 50000 yd
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 900, tgt UNIT_NEARBY_ENTRY, misc 127
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 150, tgt UNIT_NEARBY_ENTRY
- conditions implicit target effect mask 3, else group 0: OBJECT_ENTRY_GUID 3 34497 0 (Berserk - Target Fjola Lightbane)
- conditions implicit target effect mask 3, else group 1: OBJECT_ENTRY_GUID 3 15954 0 (Berserk - Target Noth the Plaguebringer)

### BLINK 29208 Blink
- school nature, cast 0 ms, duration 1 s
- attributes 0:NOT_SHAPESHIFTED, 1:IMMUNITY_PURGES_EFFECT
  - e1 LEAP, tgt UNIT_CASTER/DEST_CASTER_FRONT, r 20 yd
  - e2 APPLY_AURA, MECHANIC_IMMUNITY, tgt UNIT_CASTER, misc 13
  - e3 APPLY_AURA, MECHANIC_IMMUNITY, tgt UNIT_CASTER, misc 7

### CRIPPLE 29212 Cripple
Ids: 10N 29212, 25N 54814, 10H 29212, 25H 54814
- school shadow, cast 0 ms, duration 15 s, dispel MAGIC
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, MOD_DECREASE_SPEED, value -50, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 45 yd, mechanic SNARE
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value -100, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 45 yd
  - e3 APPLY_AURA, MOD_TOTAL_STAT_PERCENTAGE, value -50, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 45 yd

### CURSE_OF_THE_PLAGUEBRINGER 29213 Curse of the Plaguebringer
Ids: 10N 29213, 25N 54835, 10H 29213, 25H 54835
- school shadow, cast 0 ms, duration 10 s, dispel CURSE
- attributes 0:IS_ABILITY, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd, every 10 s, triggers 29214
- script spell_noth_curse_of_the_plaguebringer_aura_40

### SUMMON_PLAGUED_WARRIORS 29237 Summon Skeletons
- school physical, cast 0 ms, duration 300 s, range 100 yd
- attributes 0:IS_ABILITY, 0:DO_NOT_LOG, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT
  - e1 SUMMON, value 1, tgt DEST_DB, r 1 yd, summons 16984
  - e2 SUMMON, value 1..2, tgt DEST_DB, r 1 yd, summons 16984
  - e3 SUMMON, value 1, tgt DEST_DB, r 1 yd, summons 16984
- core src/server/game/Spells/SpellInfoCorrections.cpp:1668 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_DUMMY; spellInfo->Effects[EFFECT_1].Effect = spellInfo->Effects[EFFECT_2].Effect = 0;`

### TELEPORT 29216 Teleport
- school physical, cast 0 ms
- attributes 0:IS_ABILITY, 0:DO_NOT_LOG
  - e1 TELEPORT_UNITS, tgt UNIT_CASTER/DEST_DB

### TELEPORT_BACK 29231 Teleport Return
- school physical, cast 0 ms
- attributes 0:IS_ABILITY, 0:DO_NOT_LOG
  - e1 TELEPORT_UNITS, tgt UNIT_CASTER/DEST_DB

### 32736 Mortal Strike
From creature 16983 SmartAI UPDATE_IC CAST.
- school physical, cast 0 ms, duration 5 s, range 5 yd
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH
  - e1 WEAPON_PERCENT_DAMAGE, value 100, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, MOD_HEALING_PCT, value -50, tgt UNIT_TARGET_ENEMY, misc 127

### 30138 Shadow Shock
From creature 16983 SmartAI UPDATE_IC CAST.
- school shadow, cast 0 ms
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 2313..2687, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 25 yd

### 54889 Shadow Shock
From creature 16983 SmartAI UPDATE_IC CAST.
- school shadow, cast 0 ms
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 2960..3440, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 25 yd

### 54890 Arcane Explosion
From creature 16981 SmartAI UPDATE_IC CAST.
- school arcane, cast 1.5 s
  - e1 SCHOOL_DAMAGE, value 2313..2687, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 30 yd

### 54891 Arcane Explosion
From creature 16981 SmartAI UPDATE_IC CAST.
- school arcane, cast 1.5 s
  - e1 SCHOOL_DAMAGE, value 2590..3010, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 30 yd

### 15496 Cleave
From creature 16984 template spell.
- school physical, cast 0 ms, range 5 yd
- attributes 0:ON_NEXT_SWING_NO_DAMAGE, 0:IS_ABILITY, 0:DO_NOT_SHEATH, 5:MELEE_CHAIN_TARGETING, 5:TREAT_AS_AREA_EFFECT
  - e1 WEAPON_PERCENT_DAMAGE, value 110, tgt UNIT_TARGET_ENEMY, chain 2

### 29214 Wrath of the Plaguebringer
From 29213 effect 1 trigger.
- school shadow, cast 0 ms, duration 10 s
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 3700..4300, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 15 yd
  - e2 APPLY_AURA, PERIODIC_DAMAGE, value 1313..1687, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 15 yd, every 2 s
- spell_custom_attr NEGATIVE_EFF0, NEGATIVE_EFF1
- core src/server/game/Spells/SpellInfoCorrections.cpp:377 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ALLY); spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ALLY);`

### 54836 Wrath of the Plaguebringer
From 54835 effect 1 trigger.
- school shadow, cast 0 ms, duration 10 s
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 5550..6450, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 30 yd
  - e2 APPLY_AURA, PERIODIC_DAMAGE, value 3150..3850, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 30 yd, every 2 s
- spell_custom_attr NEGATIVE_EFF0, NEGATIVE_EFF1
- core src/server/game/Spells/SpellInfoCorrections.cpp:377 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ALLY); spellInfo->Effects[EFFECT_1].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_SRC_AREA_ALLY);`

## Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 16981 | Plagued Guardian | 10N | 52,430 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 29634 | Plagued Guardian | 25N | 83,888 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16981 | Plagued Guardian | 10H | 52,430 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 29634 | Plagued Guardian | 25H | 83,888 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16983 | Plagued Champion | 10N | 104,264 | 2.50 | 10.00 | 2 s | 7.5 | - | - | - |
| 29633 | Plagued Champion | 25N | 130,330 | 2.50 | 10.00 | 2 s | 13 | - | - | - |
| 16983 | Plagued Champion | 10H | 104,264 | 2.50 | 10.00 | 2 s | 7.5 | - | - | - |
| 29633 | Plagued Champion | 25H | 130,330 | 2.50 | 10.00 | 2 s | 13 | - | - | - |
| 16984 | Plagued Warrior | 10N | 104,264 | 2.50 | 10.00 | 2 s | 7.5 | - | - | - |
| 29632 | Plagued Warrior | 25N | 130,330 | 2.50 | 10.00 | 2 s | 13 | - | - | - |
| 16984 | Plagued Warrior | 10H | 104,264 | 2.50 | 10.00 | 2 s | 7.5 | - | - | - |
| 29632 | Plagued Warrior | 25H | 130,330 | 2.50 | 10.00 | 2 s | 13 | - | - | - |

Immunities (`creature_immunities`):

- Plagued Guardian 16981, Plagued Guardian 29634: mechanics FEAR,SLEEP,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
- Plagued Champion 16983, Plagued Champion 29633: mechanics FEAR,SLEEP,KNOCKOUT,POLYMORPH,BANISH,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
- Plagued Warrior 16984, Plagued Warrior 29632: mechanics CHARM,FEAR,SLEEP,KNOCKOUT,POLYMORPH,BANISH,TURN,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED

SmartAI rows (`smart_scripts`, event params 1-4 as stored):

- 16981 #0 UPDATE_IC (2000 5000 8000 11000) -> CAST 54890: Cast Spell IC
- 16981 #1 UPDATE_IC (2000 5000 8000 11000) -> CAST 54891: Cast Spell IC
- 16981 #2 KILL (0 0 1 0) -> SET_INST_DATA 119: Immortal Achievement - player Kill
- 16983 #0 UPDATE_IC (2000 5000 9000 11000) -> CAST 32736: Cast Spell IC
- 16983 #1 UPDATE_IC (5000 8000 13000 15000) -> CAST 30138: Cast Spell IC
- 16983 #2 UPDATE_IC (5000 8000 13000 15000) -> CAST 54889: Cast Spell IC
- 16983 #3 KILL (0 0 1 0) -> SET_INST_DATA 119: Immortal Achievement - player Kill
- 16984 #0 UPDATE_IC (2000 5000 7000 9000) -> CAST 15496: Cast Spell IC
- 16984 #1 KILL (0 0 1 0) -> SET_INST_DATA 119: Immortal Achievement - player Kill
