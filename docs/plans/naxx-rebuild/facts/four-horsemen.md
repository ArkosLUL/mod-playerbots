# Fact sheet: boss_four_horsemen

Script `src/server/scripts/Northrend/Naxxramas/boss_four_horsemen.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-25T22:39:32).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_four_horsemen

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| MARK_CAST | 24s (Reset) | (me->GetEntry() == NPC_LADY_BLAUMEUX || me->GetEntry() == NPC_SIR_ZELIEK) ? 15s : 12s | - | - | 192-299 |
| BERSERK | 10min (Reset) | - | BERSERK 26662 (Berserk) | - | 193-303 |
| PRIMARY_SPELL | 10s .. 15s (Reset) | 15s | - | - | 196-308 |
| SECONDARY_SPELL | 15s (Reset) | 15s | - | - | 200-312 |

## Summons in the script

- boss_four_horsemen / JustDied: if (GameObject* chest = me->GetMap()->SummonGameObject(RAID_MODE(GO_HORSEMEN_CHEST_10, GO_HORSEMEN_CHEST_25), 2514.8f, -2944.9f, 245.55f, 5.51f, 0,... (L260)

## Casts outside the timers

- boss_four_horsemen / UpdateAI: DoCastVictim(TABLE_SPELL_PRIMARY[horsemanId]); (L327)
- boss_four_horsemen / UpdateAI: DoCastAOE(TABLE_SPELL_PUNISH[horsemanId]); (L331)
- spell_four_horsemen_mark_aura / OnApply: MARK_DAMAGE 28836 (Mark) (L383)

## Raid-mode constants

- boss_four_horsemen / JustDied: if (GameObject* chest = me->GetMap()->SummonGameObject(RAID_MODE(GO_HORSEMEN_CHEST_10, GO_HORSEMEN_CHEST_25), 2514.8f, -2944.9f, 245.55f, 5.51f, 0,... (L260)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values. A creature's area round a source, destination or target reaches exactly that far, centre to centre; a cone, a ground patch and an area aura on a unit reach further by the target's object size (1.5 yd for a player). Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in `spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### BERSERK 26662 Berserk
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 500, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 150, tgt UNIT_CASTER
  - e3 APPLY_AURA, LINKED, tgt UNIT_CASTER, triggers 64112

### BLAUMEUX_SHADOW_BOLT 57374 Shadow Bolt
Ids: 10N 57374, 25N 57464, 10H 57374, 25H 57464
- school shadow, cast 2 s, range 55 yd, speed 24 yd/s
- attributes 0:NOT_SHAPESHIFTED, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 10N 2357..2643 / 25N 8483..9517 / 10H 2357..2643 / 25H 8483..9517, tgt UNIT_TARGET_ENEMY
- core src/server/game/Spells/SpellInfoCorrections.cpp:5151 SpellMgr::LoadSpellInfoCorrections: `57374, // Shadow Bolt (Lady Blaumeux 10m)`
- core src/server/game/Spells/SpellInfoCorrections.cpp:5152 SpellMgr::LoadSpellInfoCorrections: `57464, // Shadow Bolt (Lady Blaumeux 25m)`

### BLAUMEUX_UNYIELDING_PAIN 57381 Unyielding Pain
- school shadow, cast 2 s, range 50000 yd
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 5655..6345, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd

### BLAUMEUX_VOID_ZONE 28863 Void Zone
Ids: 10N 28863, 25N 57463, 10H 28863, 25H 57463
- school shadow, cast 0 ms, duration 90 s, range 45 yd
- attributes 0:NOT_SHAPESHIFTED, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER
  - e1 SUMMON, value 1, tgt DEST_TARGET_ENEMY, summons 16697
  - e2 DUMMY, value 10N 3000 / 25N 4500 / 10H 3000 / 25H 4500, tgt UNIT_CASTER, r 1 yd

### KORTHAZZ_METEOR 28884 Meteor
Ids: 10N 28884, 25N 57467, 10H 28884, 25H 57467
- school fire, cast 1.5 s, range 20 yd
- attributes 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 13775..15225 / 25N 47500..52500 / 10H 13775..15225 / 25H 47500..52500, tgt UNIT_DEST_AREA_ENEMY, r 8 yd
- spell_custom_attr SHARE_DAMAGE

### MARK_DAMAGE 28836 Mark
- school shadow, cast 0 ms, range 50000 yd
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 1, tgt UNIT_TARGET_ENEMY

### MARK_OF_BLAUMEUX 28833 Mark of Blaumeux
- school physical, cast 0 ms, duration 25 s, stacks 99
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 45 yd
- script spell_four_horsemen_mark_aura

### MARK_OF_KORTHAZZ 28832 Mark of Korth'azz
- school physical, cast 0 ms, duration 25 s, stacks 99
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 55 yd
- script spell_four_horsemen_mark_aura

### MARK_OF_RIVENDARE 28834 Mark of Rivendare
- school physical, cast 0 ms, duration 25 s, stacks 99
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 55 yd
- script spell_four_horsemen_mark_aura

### MARK_OF_ZELIEK 28835 Mark of Zeliek
- school physical, cast 0 ms, duration 25 s, stacks 99
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 45 yd
- script spell_four_horsemen_mark_aura

### RIVENDARE_UNHOLY_SHADOW 28882 Unholy Shadow
Ids: 10N 28882, 25N 57369, 10H 28882, 25H 57369
- school shadow, cast 0 ms, duration 8 s, range 25 yd
- attributes 0:IS_ABILITY, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:CANT_CRIT
  - e1 SCHOOL_DAMAGE, value 10N 2160..2640 / 25N 4500..5500 / 10H 2160..2640 / 25H 4500..5500, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, PERIODIC_DAMAGE, value 10N 600 / 25N 1500 / 10H 600 / 25H 1500, tgt UNIT_TARGET_ENEMY, every 1 s

### ZELIEK_CONDEMNATION 57377 Condemnation
- school holy, cast 2 s
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 5655..6345, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd

### ZELIEK_HOLY_BOLT 57376 Holy Bolt
Ids: 10N 57376, 25N 57465, 10H 57376, 25H 57465
- school holy, cast 2 s, range 55 yd, speed 24 yd/s
- attributes 0:NOT_SHAPESHIFTED, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 10N 2357..2643 / 25N 8954..10046 / 10H 2357..2643 / 25H 8954..10046, tgt UNIT_TARGET_ENEMY
- core src/server/game/Spells/SpellInfoCorrections.cpp:5153 SpellMgr::LoadSpellInfoCorrections: `57376, // Holy Bolt (Sir Zeliek 10m)`
- core src/server/game/Spells/SpellInfoCorrections.cpp:5154 SpellMgr::LoadSpellInfoCorrections: `57465, // Holy Bolt (Sir Zeliek 25m)`

### ZELIEK_HOLY_WRATH 28883 Holy Wrath
Ids: 10N 28883, 25N 57466, 10H 28883, 25H 57466
- school holy, cast 0 ms, range 45 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 900..1100 / 25N 2700..3300 / 10H 900..1100 / 25H 2700..3300, tgt UNIT_TARGET_ENEMY, chain 10, chain amplitude 1.5

### 64112 Berserk
From 26662 effect 3 trigger.
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_INCREASE_SPEED, value 150, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MECHANIC_IMMUNITY_MASK, tgt UNIT_CASTER, misc 1630
  - e3 APPLY_AURA, MOD_SCALE, value 25, tgt UNIT_CASTER
- core src/server/game/Spells/SpellInfo.cpp:2383 SpellInfo::_LoadImmunityInfo: `if (Id == 64112)`

### 28865 Consumption
From creature 16697 SmartAI UPDATE CAST.
- school shadow, cast 0 ms
- attributes 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 900..1100, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 2 yd
- script spell_gen_consumption

## Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 16063 | Sir Zeliek | 10N | 780,920 | 2.50 | 12.00 | 2 s | 35 | - | - | boss_four_horsemen |
| 30602 | Sir Zeliek | 25N | 2,370,650 | 2.50 | 8.00 | 2 s | 70 | - | - | - |
| 16063 | Sir Zeliek | 10H | 780,920 | 2.50 | 12.00 | 2 s | 35 | - | - | boss_four_horsemen |
| 30602 | Sir Zeliek | 25H | 2,370,650 | 2.50 | 8.00 | 2 s | 70 | - | - | - |
| 16064 | Thane Korth'azz | 10N | 780,920 | 2.50 | 12.00 | 2 s | 35 | - | - | boss_four_horsemen |
| 30603 | Thane Korth'azz | 25N | 2,370,650 | 2.50 | 8.00 | 2 s | 70 | - | - | - |
| 16064 | Thane Korth'azz | 10H | 780,920 | 2.50 | 12.00 | 2 s | 35 | - | - | boss_four_horsemen |
| 30603 | Thane Korth'azz | 25H | 2,370,650 | 2.50 | 8.00 | 2 s | 70 | - | - | - |
| 16065 | Lady Blaumeux | 10N | 780,920 | 2.50 | 12.00 | 2 s | 35 | - | - | boss_four_horsemen |
| 30601 | Lady Blaumeux | 25N | 2,370,650 | 2.50 | 8.00 | 2 s | 70 | - | - | - |
| 16065 | Lady Blaumeux | 10H | 780,920 | 2.50 | 12.00 | 2 s | 35 | - | - | boss_four_horsemen |
| 30601 | Lady Blaumeux | 25H | 2,370,650 | 2.50 | 8.00 | 2 s | 70 | - | - | - |
| 16697 | Void Zone | 10N | 1,068,400 | 6.00 | 10.00 | 1 s | 1 | NOT_SELECTABLE | - | - |
| 30549 | Baron Rivendare | 10N | 780,920 | 2.50 | 12.00 | 2 s | 35 | - | - | boss_four_horsemen |
| 30600 | Baron Rivendare | 25N | 2,370,650 | 2.50 | 8.00 | 2 s | 70 | - | - | - |
| 30549 | Baron Rivendare | 10H | 780,920 | 2.50 | 12.00 | 2 s | 35 | - | - | boss_four_horsemen |
| 30600 | Baron Rivendare | 25H | 2,370,650 | 2.50 | 8.00 | 2 s | 70 | - | - | - |

Immunities (`creature_immunities`):

- Sir Zeliek 16063, Sir Zeliek 30602, Thane Korth'azz 16064, Thane Korth'azz 30603, Lady Blaumeux 16065, Lady Blaumeux 30601: mechanics CHARM,DISORIENTED,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED; effects KNOCK_BACK,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST
- Baron Rivendare 30549, Baron Rivendare 30600: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,DAZE,SAPPED; effects KNOCK_BACK,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST

SmartAI rows (`smart_scripts`, event params 1-4 as stored):

- 16697 #0 UPDATE (0 0 2500 2500) -> CAST 28865: Void Zone - On Update - Cast Consumption
- 16697 #1 AI_INIT (0 0 0 0) -> SET_REACT_STATE 0: Void Zone - On Initialize - Set Reactstate Passive
