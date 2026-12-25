# Fact sheet: boss_grobbulus

Script `src/server/scripts/Northrend/Naxxramas/boss_grobbulus.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-25T22:39:32).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_grobbulus

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| task L78 | same (Reset) | 5s | - | - | 78-92 |
| task L103 | 1200ms (CastBombardSlime) | - | - | - | 103 |
| POISON_CLOUD | 15s (JustEngagedWith) | 15s | POISON_CLOUD 28240 (Poison Cloud) | - | 126-162 |
| MUTATING_INJECTION | 20s (JustEngagedWith) | Milliseconds(6000 + uint32(120 * me->GetHealthPct())) | MUTATING_INJECTION 28169 (Mutating Injection) | Random | 127-177 |
| SLIME_SPRAY | 10s (JustEngagedWith) | 20s | SLIME_SPRAY 28157 (Slime Spray) | - | 128-170 |
| BERSERK | RAID_MODE(720s, 540s) (JustEngagedWith) | - | BERSERK 26662 (Berserk) | - | 129-165 |

## Summons in the script

- spell_grobbulus_slime_spray / HandleHit: GetCaster()->SummonCreature(NPC_FALLOUT_SLIME, target->GetPositionX(), target->GetPositionY(), target->GetPositionZ()); (L298)

## Casts outside the timers

- boss_grobbulus / CastBombardSlime: BOMBARD_SLIME 28280 (Bombard Slime) (L102)
- boss_grobbulus_poison_cloud / UpdateAI: POISON_CLOUD_DAMAGE_AURA 28158 (Poison) (L223)
- spell_grobbulus_mutating_injection_aura / HandleRemove / AURA_REMOVE_BY_ENEMY_SPELL/AURA_REMOVE_BY_EXPIRE: MUTATING_EXPLOSION 28206 (Mutagen Explosion) (L277)

## Raid-mode constants

- boss_grobbulus / JustEngagedWith: events.ScheduleEvent(EVENT_BERSERK, RAID_MODE(720s, 540s)); (L129)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values. A creature's area round a source, destination or target reaches exactly that far, centre to centre; a cone, a ground patch and an area aura on a unit reach further by the target's object size (1.5 yd for a player). Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in `spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### BERSERK 26662 Berserk
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 500, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 150, tgt UNIT_CASTER
  - e3 APPLY_AURA, LINKED, tgt UNIT_CASTER, triggers 64112

### BOMBARD_SLIME 28280 Bombard Slime
- school physical, cast 1 s, duration 240 s, range 100 yd, speed 25 yd/s
- attributes 2:IGNORE_LINE_OF_SIGHT
  - e1 SUMMON, value 1, tgt DEST_DB, summons 16375

### MUTATING_EXPLOSION 28206 Mutagen Explosion
- school nature, cast 0 ms, range 50000 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 9500..10500, tgt DEST_TARGET_ENEMY/UNIT_DEST_AREA_ENEMY, r 20 yd

### MUTATING_INJECTION 28169 Mutating Injection
- school physical, cast 0 ms, duration 10 s, range 50 yd, dispel DISEASE
- attributes 0:NO_IMMUNITIES, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, DUMMY, tgt UNIT_TARGET_ENEMY
- script spell_grobbulus_mutating_injection_aura

### POISON_CLOUD 28240 Poison Cloud
- school physical, cast 0 ms, duration 75 s
  - e1 SUMMON, value 1, tgt DEST_CASTER, summons 16363

### POISON_CLOUD_DAMAGE_AURA 28158 Poison
Ids: 10N 28158, 25N 54362, 10H 28158, 25H 54362
- school nature, cast 0 ms, duration 60 s
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 5:ALWAYS_SHOW_GROUND_TEXTURE
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1 s, triggers 28241
  - e2 DUMMY, tgt DEST_CASTER, r 30 yd
- core src/server/game/Spells/Auras/SpellAuraEffects.cpp:6224 AuraEffect::HandlePeriodicTriggerSpellAuraTick: `case 28158:`
- core src/server/game/Spells/Auras/SpellAuraEffects.cpp:6225 AuraEffect::HandlePeriodicTriggerSpellAuraTick: `case 54362:`

### SLIME_SPRAY 28157 Slime Spray
Ids: 10N 28157, 25N 54364, 10H 28157, 25H 54364
- school nature, cast 0 ms, range 50 yd
- attributes 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 6300..7700 / 25N 11875..13125 / 10H 6300..7700 / 25H 11875..13125, tgt UNIT_CONE_ENEMY_24, r 45 yd, cone 42° (spell_cone)
- script spell_grobbulus_slime_spray

### 28156 Disease Cloud
From creature 16290 permanent aura (creature_template_addon).
- school nature, cast 0 ms, duration until removed
- attributes 0:IS_ABILITY
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, value 1, tgt UNIT_CASTER, every 3 s, triggers 28153

### 54367 Disease Cloud
From creature 29388 permanent aura (creature_template_addon).
- school nature, cast 0 ms
- attributes 0:IS_ABILITY, 0:PASSIVE
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, value 1, tgt UNIT_CASTER, every 2 s, triggers 54368

### 28405 Knockback
From creature 16025 SmartAI UPDATE_IC CAST.
- school physical, cast 0 ms, max targets 5
- attributes 0:IS_ABILITY
  - e1 WEAPON_PERCENT_DAMAGE, value 50, tgt UNIT_CONE_ENEMY_24, r 15 yd, cone 180° (spell_cone)
  - e2 KNOCK_BACK, value 139..161, tgt UNIT_CONE_ENEMY_24, r 15 yd, cone 180° (spell_cone), misc 50

### 54356 Unstoppable Enrage
From creature 16025 SmartAI HEALTH_PCT CAST.
- school physical, cast 0 ms, duration until removed, dispel ENRAGE
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 1:IMMUNITY_PURGES_EFFECT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 25, tgt UNIT_CASTER, misc 1
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 50, tgt UNIT_CASTER
  - e3 APPLY_AURA, MECHANIC_IMMUNITY, tgt UNIT_CASTER, misc 12

### 64112 Berserk
From 26662 effect 3 trigger.
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_INCREASE_SPEED, value 150, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MECHANIC_IMMUNITY_MASK, tgt UNIT_CASTER, misc 1630
  - e3 APPLY_AURA, MOD_SCALE, value 25, tgt UNIT_CASTER
- core src/server/game/Spells/SpellInfo.cpp:2383 SpellInfo::_LoadImmunityInfo: `if (Id == 64112)`

### 28241 Poison
From 28158 effect 1 trigger.
- school nature, cast 0 ms
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 0:DO_NOT_SHEATH, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 5:IGNORE_CASTER_REQUIREMENETS
  - e1 SCHOOL_DAMAGE, value 2775..3225, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 30 yd
- script spell_grobbulus_poison_cloud_poison_damage_40

### 54363 Poison
From 54362 effect 1 trigger.
- school nature, cast 0 ms
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 0:DO_NOT_SHEATH, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 5:IGNORE_CASTER_REQUIREMENETS
  - e1 SCHOOL_DAMAGE, value 3700..4300, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 30 yd
- script spell_grobbulus_poison

### 28153 Disease Cloud
From 28156 effect 1 trigger.
- school nature, cast 0 ms
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 0:DO_NOT_SHEATH, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 555..645, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 15 yd
- script spell_disease_cloud_damage_40

### 54368 Disease Cloud
From 54367 effect 1 trigger.
- school nature, cast 0 ms
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 0:DO_NOT_SHEATH, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:TREAT_AS_PERIODIC, 6:NO_PUSHBACK
  - e1 SCHOOL_DAMAGE, value 602..698, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 15 yd

## Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 16025 | Stitched Giant | 10N | 215,696 | 2.50 | 10.00 | 2 s | 7.5 | - | - | - |
| 29371 | Stitched Giant | 25N | 539,240 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16025 | Stitched Giant | 10H | 215,696 | 2.50 | 10.00 | 2 s | 7.5 | - | - | - |
| 29371 | Stitched Giant | 25H | 539,240 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16290 | Fallout Slime | 10N | 75,600 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 29388 | Fallout Slime | 25N | 189,000 | 3.75 | 8.00 | 2 s | 13 | - | - | - |
| 16290 | Fallout Slime | 10H | 75,600 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 29388 | Fallout Slime | 25H | 189,000 | 3.75 | 8.00 | 2 s | 13 | - | - | - |
| 16363 | Grobbulus Cloud | 10N | 17,010 | 0.01 | 0.01 | 2 s | 1 | NOT_SELECTABLE | Flight 1 | boss_grobbulus_poison_cloud |
| 29379 | Grobbulus Cloud | 25N | 17,010 | 2.50 | 8.00 | 2 s | 1 | NOT_SELECTABLE | Flight 1 | - |
| 16363 | Grobbulus Cloud | 10H | 17,010 | 0.01 | 0.01 | 2 s | 1 | NOT_SELECTABLE | Flight 1 | boss_grobbulus_poison_cloud |
| 29379 | Grobbulus Cloud | 25H | 17,010 | 2.50 | 8.00 | 2 s | 1 | NOT_SELECTABLE | Flight 1 | - |
| 16375 | Sewage Slime | 10N | 100,800 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 29354 | Sewage Slime | 25N | 252,000 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16375 | Sewage Slime | 10H | 100,800 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 29354 | Sewage Slime | 25H | 252,000 | 2.50 | 8.00 | 2 s | 13 | - | - | - |

Immunities (`creature_immunities`):

- Stitched Giant 16025: mechanics DISORIENTED,FEAR,GRIP,ROOT,SLOW_ATTACK,SILENCE,SLEEP,SNARE,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,INFECTED,TURN,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
- Stitched Giant 29371: mechanics FEAR,HORROR
- Fallout Slime 16290, Fallout Slime 29388: mechanics DISORIENTED,DISARM,DISTRACT,FEAR,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
- Sewage Slime 16375, Sewage Slime 29354: mechanics DISORIENTED,FEAR,ROOT,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED

SmartAI rows (`smart_scripts`, event params 1-4 as stored):

- 16025 #0 UPDATE_IC (5100 10400 18800 21300) -> CAST 28405: Stitched Giant - In combat - Cast target Knockback
- 16025 #1 HEALTH_PCT (0 29 0 0) -> CAST 54356: Stitched Giant - At 30% HP - Cast self Unstoppable Enrage
- 16290 #0 KILL (0 0 1 0) -> SET_INST_DATA 119: Immortal Achievement - player Kill
- 16375 #0 UPDATE_OOC (1000 1000 0 0) -> CAST 28156: Sewage Slime - Out of Combat - Cast 'Disease Cloud'
