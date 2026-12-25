# Fact sheet: boss_loatheb

Script `src/server/scripts/Northrend/Naxxramas/boss_loatheb.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-25T22:39:32).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_loatheb

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| NECROTIC_AURA | 10s (JustEngagedWith) | 20s | NECROTIC_AURA 55593 (Necrotic Aura) | - | 95-128 |
| DEATHBLOOM | 5s (JustEngagedWith) | 30s | DEATHBLOOM 29865 (Deathbloom) | - | 96-132 |
| INEVITABLE_DOOM | 2min (JustEngagedWith) | doomCounter < 6 ? 30s : 15s | INEVITABLE_DOOM 29204 (Inevitable Doom) | - | 97-137 |
| SUMMON_SPORE | 15s (JustEngagedWith) | 35s | SUMMON_SPORE 29234 (Summon Spore) | - | 98-121 |
| BERSERK | 12min (JustEngagedWith) | - | BERSERK 26662 (Berserk) | - | 99-140 |
| NECROTIC_AURA_FADING | 14s (UpdateAI / EVENT_NECROTIC_AURA) | - | - | - | 126 |
| NECROTIC_AURA_REMOVED | 17s (UpdateAI / EVENT_NECROTIC_AURA) | - | - | - | 127 |

## Room and boundary

- boss_loatheb / IsInRoom: if (me->GetExactDist(me->GetHomePosition().GetPositionX(), (L155)
- boss_loatheb / IsInRoom: me->GetHomePosition().GetPositionY(), (L156)
- boss_loatheb / IsInRoom: me->GetHomePosition().GetPositionZ()) > 50.0f) (L157)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values. A creature's area round a source, destination or target reaches exactly that far, centre to centre; a cone, a ground patch and an area aura on a unit reach further by the target's object size (1.5 yd for a player). Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in `spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### BERSERK 26662 Berserk
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 500, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 150, tgt UNIT_CASTER
  - e3 APPLY_AURA, LINKED, tgt UNIT_CASTER, triggers 64112

### DEATHBLOOM 29865 Deathbloom
Ids: 10N 29865, 25N 55053, 10H 29865, 25H 55053
- school nature, cast 0 ms, duration 6 s
- attributes 0:DO_NOT_SHEATH, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 10N 200 / 25N 250 / 10H 200 / 25H 250, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 100 yd, every 1 s

### INEVITABLE_DOOM 29204 Inevitable Doom
Ids: 10N 29204, 25N 55052, 10H 29204, 25H 55052
- school shadow, cast 0 ms, duration 10 s
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:AURA_UNIQUE, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 10N 4000 / 25N 5000 / 10H 4000 / 25H 5000, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 100 yd, every 10 s
- core src/server/game/Spells/Auras/SpellAuraEffects.cpp:2467 AuraEffect::HandleAuraTransform: `target->SetDisplayId(target->getGender() == GENDER_MALE ? 29203 : 29204);`
- core src/server/game/Spells/Auras/SpellAuraEffects.cpp:2853 AuraEffect::HandleAuraTransform: `target->SetDisplayId(target->getGender() == GENDER_MALE ? 29203 : 29204);`

### NECROTIC_AURA 55593 Necrotic Aura
- school shadow, cast 0 ms, duration 17 s
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT
  - e1 APPLY_AURA, MOD_HEALING_PCT, value -100, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd, misc 127

### SUMMON_SPORE 29234 Summon Spore
- school physical, cast 0 ms, duration 90 s, range 60 yd
  - e1 SUMMON, value 1, tgt DEST_CASTER_RADIUS, r 40 yd, summons 16286

### 64112 Berserk
From 26662 effect 3 trigger.
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_INCREASE_SPEED, value 150, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MECHANIC_IMMUNITY_MASK, tgt UNIT_CASTER, misc 1630
  - e3 APPLY_AURA, MOD_SCALE, value 25, tgt UNIT_CASTER
- core src/server/game/Spells/SpellInfo.cpp:2383 SpellInfo::_LoadImmunityInfo: `if (Id == 64112)`

### 55594 Deathbloom
From 29865 linked on aura removal.
- school nature, cast 0 ms
- attributes 3:IGNORE_CASTER_MODIFIERS, 4:NO_CAST_LOG, 4:DO_NOT_LOG_CASTER
  - e1 SCHOOL_DAMAGE, value 1200, tgt UNIT_CASTER

### 55601 Deathbloom
From 55053 linked on aura removal.
- school nature, cast 0 ms
- attributes 3:IGNORE_CASTER_MODIFIERS, 4:NO_CAST_LOG, 4:DO_NOT_LOG_CASTER
  - e1 SCHOOL_DAMAGE, value 1500, tgt UNIT_CASTER

### 29232 Fungal Creep
From creature 16286 SmartAI DEATH CAST.
- school physical, cast 0 ms, duration 90 s, max targets 5
- attributes 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, MOD_THREAT, value -100, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd, misc 127
  - e2 APPLY_AURA, MOD_WEAPON_CRIT_PERCENT, value 50, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd
  - e3 APPLY_AURA, MOD_SPELL_CRIT_CHANCE, value 50, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd

## Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 16286 | Spore | 10N | 1,260 | 1.00 | 2.00 | 2 s | 1 | - | - | - |
| 30068 | Spore | 25N | 3,150 | 1.00 | 2.80 | 2 s | 1 | - | - | - |
| 16286 | Spore | 10H | 1,260 | 1.00 | 2.00 | 2 s | 1 | - | - | - |
| 30068 | Spore | 25H | 3,150 | 1.00 | 2.80 | 2 s | 1 | - | - | - |

SmartAI rows (`smart_scripts`, event params 1-4 as stored):

- 16286 #0 DEATH (0 0 0 0) -> CAST 29232: Cast Spell on Death
- 16286 #1 KILL (0 0 1 0) -> SET_INST_DATA 119: Immortal Achievement - player Kill
