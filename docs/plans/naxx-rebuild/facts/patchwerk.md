# Fact sheet: boss_patchwerk

Script `src/server/scripts/Northrend/Naxxramas/boss_patchwerk.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-25T22:39:32).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_patchwerk

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| HATEFUL_STRIKE | 1500ms (JustEngagedWith) | 1s | HATEFUL_STRIKE_PRIMER 28307 (Hateful Strike Primer) | - | 101-120 |
| BERSERK | 6min (JustEngagedWith) | - | BERSERK 26662 (Berserk) | - | 102-124 |
| HEALTH_CHECK | 1s (JustEngagedWith) | 1s | FRENZY 28131 (Frenzy) | - | 103-138 |
| SLIME_BOLT | 3s (UpdateAI / EVENT_BERSERK) | 3s | SLIME_BOLT 32309 (Slime Bolt) | - | 125-129 |

## Health checks

- boss_patchwerk / UpdateAI / EVENT_HEALTH_CHECK: GetHealthPct <= 5 (L132)

## Casts outside the timers

- spell_patchwerk_hateful_strike_primer / HandleEffect: HATEFUL_STRIKE 28308 (Hateful Strike) (L201)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values. A creature's area round a source, destination or target reaches exactly that far, centre to centre; a cone, a ground patch and an area aura on a unit reach further by the target's object size (1.5 yd for a player). Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in `spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### BERSERK 26662 Berserk
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 500, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 150, tgt UNIT_CASTER
  - e3 APPLY_AURA, LINKED, tgt UNIT_CASTER, triggers 64112

### FRENZY 28131 Frenzy
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 25, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 40, tgt UNIT_CASTER
  - e3 APPLY_AURA, MOD_SCALE, value 25, tgt UNIT_CASTER

### HATEFUL_STRIKE 28308 Hateful Strike
Ids: 10N 28308, 25N 59192, 10H 28308, 25H 59192
- school physical, cast 0 ms, range 5 yd
- attributes 3:NOT_A_PROC, 5:AI_DOESNT_FACE_TARGET
  - e1 SCHOOL_DAMAGE, value 10N 19975..27025 / 25N 79000..81000 / 10H 19975..27025 / 25H 79000..81000, tgt UNIT_TARGET_ENEMY

### HATEFUL_STRIKE_PRIMER 28307 Hateful Strike Primer
- school physical, cast 0 ms
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 3:ONLY_ON_PLAYER, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 30 yd
- spell_dbc row replaces the DBC
- script spell_patchwerk_hateful_strike_primer

### SLIME_BOLT 32309 Slime Bolt
- school nature, cast 0 ms, duration 6 s, range 50 yd, speed 40 yd/s, dispel POISON, stacks 3
- attributes 0:IS_ABILITY, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 8325..9675, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 65 yd
  - e2 APPLY_AURA, PERIODIC_DAMAGE, value 5700..6300, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 65 yd, every 3 s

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
