# Fact sheet: boss_heigan

Script `src/server/scripts/Northrend/Naxxramas/boss_heigan.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-25T22:39:32).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_heigan

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| task L114 | same (StartFightPhase) | 10s | - | - | 114-123 |
| task L124 | 90s (task L114) | - | - | - | 124 |
| task L137 | 1s (StartFightPhase) | - | PLAGUE_CLOUD 29350 (Plague Cloud) | - | 137-138 |
| task L140 | same (StartFightPhase) | 4s | - | - | 140-148 |
| task L149 | 45s (task L140) | - | - | - | 149 |

## Casts outside the timers

- boss_heigan / StartFightPhase: SPELL_DISRUPTION 29310 (Spell Disruption) (L109)
- boss_heigan / StartFightPhase: DECREPIT_FEVER 29998 (Decrepit Fever) (L112)
- boss_heigan / StartFightPhase: TELEPORT_SELF 30211 (Teleport Self) (L135)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values. A creature's area round a source, destination or target reaches exactly that far, centre to centre; a cone, a ground patch and an area aura on a unit reach further by the target's object size (1.5 yd for a player). Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in `spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### DECREPIT_FEVER 29998 Decrepit Fever
Ids: 10N 29998, 25N 55011, 10H 29998, 25H 55011
- school nature, cast 0 ms, duration 21 s, dispel DISEASE
- attributes 0:IS_ABILITY, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, MOD_INCREASE_HEALTH_PERCENT, value -50, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 20 yd
  - e2 APPLY_AURA, PERIODIC_DAMAGE, value 10N 3000 / 25N 4500 / 10H 3000 / 25H 4500, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 20 yd, every 3 s

### PLAGUE_CLOUD 29350 Plague Cloud
- school nature, cast 0 ms, duration 45 s, range 100 yd
- attributes 0:DO_NOT_LOG, 1:NO_REDIRECTION, 1:IS_SELF_CHANNELED, 1:NO_REFLECTION, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 2 s, triggers 30122
- script spell_heigan_plague_cloud_aura_40
- core src/server/game/Spells/Spell.cpp:3835 Spell::prepare: `// Why check duration? 29350: channelled triggers channelled`

### SPELL_DISRUPTION 29310 Spell Disruption
- school shadow, cast 0 ms, duration 10 s
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, HASTE_SPELLS, value -300, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 30 yd

### TELEPORT_SELF 30211 Teleport Self
- school physical, cast 0 ms, range 50000 yd
- attributes 0:IS_ABILITY, 0:DO_NOT_LOG, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT
  - e1 TELEPORT_UNITS, value 1, tgt UNIT_CASTER/DEST_DB

### 30122 Plague Cloud
From 29350 effect 1 trigger.
- school nature, cast 0 ms, range 100 yd
- attributes 1:NO_REDIRECTION, 1:IS_SELF_CHANNELED, 1:NO_REFLECTION, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 7500, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 21 yd
  - e2 DUMMY, tgt DEST_CASTER
- core src/server/game/Miscellaneous/Language.h:1472: `LANG_DEBUG_FACTIONCHANGE_GOLD_FAIL = 30122,`

## Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
