# Fact sheet: boss_sapphiron

Script `src/server/scripts/Northrend/Naxxramas/boss_sapphiron.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-25T22:39:32).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_sapphiron

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| BERSERK | 15min (JustEngagedWith) | - | BERSERK 26662 (Berserk) | - | 170-244 |
| CLEAVE | 5s (JustEngagedWith) | 10s | CLEAVE 19983 (Cleave) | - | 171-248 |
| TAIL_SWEEP | 10s (JustEngagedWith) | 10s | TAIL_SWEEP 55697 (Tail Sweep) | - | 172-252 |
| LIFE_DRAIN | 17s (JustEngagedWith) | 24s | LIFE_DRAIN 28542 (Life Drain) | - | 173-256 |
| BLIZZARD | 17s (JustEngagedWith) | RAID_MODE(8000ms, 6500ms) | - | Random | 174-273 |
| FLIGHT_START | 45s (JustEngagedWith) | 45s | - | - | 175-281 |
| HUNDRED_CLUB | 5s (JustEngagedWith) | 5s | - | - | 176-396 |
| FLIGHT_LIFTOFF | 500ms (MovementInform) | - | - | - | 197 |
| FLIGHT_ICEBOLT | 3s (UpdateAI / EVENT_FLIGHT_LIFTOFF) | Seconds(uint32(me->GetExactDist(*itr) / 13.0f)) | ICEBOLT_IMMUNITY 31800 (Icebolt), ICEBOLT_CAST 28526 (Icebolt) | - | 296-343 |
| FLIGHT_BREATH | 1s (UpdateAI / EVENT_FLIGHT_ICEBOLT) | - | FROST_MISSILE 30101 (Frost Breath) | - | 347-354 |
| FLIGHT_SPELL_EXPLOSION | 8500ms (UpdateAI / EVENT_FLIGHT_BREATH) | - | FROST_EXPLOSION 28524 (Frost Breath), FROST_BREATH_ANTICHEAT 29318 (Frost Breath) | - | 355-359 |
| LAND | 3250ms (UpdateAI / EVENT_FLIGHT_SPELL_EXPLOSION) | - | - | - | 373 |
| GROUND | 1500ms (UpdateAI / EVENT_LAND) | - | - | - | 378 |

## Health checks

- boss_sapphiron / UpdateAI / EVENT_FLIGHT_START: HealthBelowPct 11 (L277)

## Summons in the script

- boss_sapphiron / InitializeAI: me->SummonGameObject(GO_SAPPHIRON_BIRTH, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), 0, 0, 0, 0, 0, 0); (L104)
- boss_sapphiron / UpdateAI / EVENT_BLIZZARD: cr = me->SummonCreature(NPC_BLIZZARD, *target, TEMPSUMMON_TIMED_DESPAWN, 16000); (L263)
- boss_sapphiron / UpdateAI / EVENT_BLIZZARD: cr = me->SummonCreature(NPC_BLIZZARD, *me, TEMPSUMMON_TIMED_DESPAWN, 16000); (L267)
- boss_sapphiron / UpdateAI / EVENT_FLIGHT_ICEBOLT: me->SummonGameObject(GO_ICE_BLOCK, target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), target->GetOrientation(), 0.0f, 0.0f, 0.... (L306)

## Casts outside the timers

- boss_sapphiron / JustEngagedWith: FROST_AURA 28531 (Frost Aura) (L169)
- boss_sapphiron / JustDied: SAPPHIRON_DIES 29357 (Sapphiron Dies) (L182)
- boss_sapphiron / SpellHitTarget: ICEBOLT_TRIGGER 28522 (Icebolt) (L205)

## Room and boundary

- boss_sapphiron / IsInRoom: if (me->GetExactDist(3523.5f, -5235.3f, 137.6f) > 100.0f) (L113)

## Unit states set in the script (aura states, immunities, flags)

- boss_sapphiron / InitializeAI: me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE); (L106)
- boss_sapphiron / UpdateAI: me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE); (L223)
- boss_sapphiron / UpdateAI / EVENT_FLIGHT_LIFTOFF: me->SetDisableGravity(true); (L294)
- boss_sapphiron / UpdateAI / EVENT_LAND: me->SetDisableGravity(false); (L377)

## Raid-mode constants

- boss_sapphiron / UpdateAI / EVENT_LIFE_DRAIN: me->CastCustomSpell(SPELL_LIFE_DRAIN, SPELLVALUE_MAX_TARGETS, RAID_MODE(2, 5), me, false); (L255)
- boss_sapphiron / UpdateAI / EVENT_BLIZZARD: events.Repeat(RAID_MODE(8000ms, 6500ms)); (L273)
- boss_sapphiron / UpdateAI / EVENT_FLIGHT_LIFTOFF: iceboltCount = RAID_MODE(2, 3); (L297)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values. A creature's area round a source, destination or target reaches exactly that far, centre to centre; a cone, a ground patch and an area aura on a unit reach further by the target's object size (1.5 yd for a player). Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in `spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### BERSERK 26662 Berserk
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 500, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 150, tgt UNIT_CASTER
  - e3 APPLY_AURA, LINKED, tgt UNIT_CASTER, triggers 64112

### CLEAVE 19983 Cleave
- school physical, cast 0 ms, range 5 yd
- attributes 0:ON_NEXT_SWING_NO_DAMAGE, 0:IS_ABILITY, 0:DO_NOT_SHEATH, 1:NO_REDIRECTION, 1:NO_REFLECTION, 5:MELEE_CHAIN_TARGETING, 5:TREAT_AS_AREA_EFFECT
  - e1 WEAPON_DAMAGE, value 50, tgt UNIT_TARGET_ENEMY, chain 10

### FROST_AURA 28531 Frost Aura
Ids: 10N 28531, 25N 55799, 10H 28531, 25H 55799
- school frost, cast 0 ms, duration until removed
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AREA_AURA_ENEMY, PERIODIC_DAMAGE, value 10N 1200 / 25N 1600 / 10H 1200 / 25H 1600, tgt UNIT_CASTER, r 100 yd, every 2 s
- script spell_sapphiron_frost_aura_40

### FROST_BREATH_ANTICHEAT 29318 Frost Breath
- school frost, cast 0 ms, range 50000 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 112500..187500, tgt DEST_DB/UNIT_DEST_AREA_ENEMY, r 70 yd

### FROST_EXPLOSION 28524 Frost Breath
- school frost, cast 0 ms, range 50000 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER, 3:ALLOW_AURA_WHILE_DEAD
  - e1 SCHOOL_DAMAGE, value 112500..187500, tgt DEST_CASTER/UNIT_DEST_AREA_ENEMY, r 100 yd
- script spell_sapphiron_frost_explosion

### FROST_MISSILE 30101 Frost Breath
- school physical, cast 0 ms, speed 4 yd/s
- attributes 0:DO_NOT_LOG, 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ALLOW_AURA_WHILE_DEAD
  - e1 DUMMY, tgt DEST_CASTER, r 1 yd
- core src/server/game/Miscellaneous/Language.h:1449: `LANG_DEBUG_LOOT_ITEM_QUEST = 30101,`

### ICEBOLT_CAST 28526 Icebolt
- school frost, cast 2 s, range 50000 yd
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCRIPT_EFFECT, tgt UNIT_CASTER
- core src/server/game/Spells/SpellInfoCorrections.cpp:1675 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY);`

### ICEBOLT_IMMUNITY 31800 Icebolt
- school frost, cast 0 ms, duration 27 s
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 2:CANT_CRIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, SCHOOL_IMMUNITY, tgt UNIT_CASTER, misc 127
- spell_dbc row replaces the DBC

### ICEBOLT_TRIGGER 28522 Icebolt
- school frost, cast 0 ms, duration 25 s, range 50000 yd, speed 50 yd/s
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 2:CANT_CRIT
  - e1 APPLY_AURA, MOD_STUN, tgt UNIT_TARGET_ENEMY
  - e2 SCHOOL_DAMAGE, value 7125..7875, tgt DEST_TARGET_ENEMY/UNIT_DEST_AREA_ENEMY, r 10 yd
  - e3 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_TARGET_ENEMY, every 1 s
- script spell_sapphiron_icebolt_40

### LIFE_DRAIN 28542 Life Drain
Ids: 10N 28542, 25N 55665, 10H 28542, 25H 55665
- school shadow, cast 0 ms, duration 12 s, dispel CURSE
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, PERIODIC_LEECH, value 10N 2188..2812 / 25N 4500..5500 / 10H 2188..2812 / 25H 4500..5500, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 100 yd, every 3 s, multiple 2

### SAPPHIRON_DIES 29357 Sapphiron Dies
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG
  - e1 DUMMY, tgt UNIT_CASTER

### SUMMON_BLIZZARD 28560 Summon Blizzard
- school frost, cast 0 ms
  - e1 SCRIPT_EFFECT, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 100 yd

### TAIL_SWEEP 55697 Tail Sweep
Ids: 10N 55697, 25N 55696, 10H 55697, 25H 55696
- school physical, cast 0 ms, range 30 yd, mechanic STUN
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 1500..2500 / 25N 2188..2812 / 10H 1500..2500 / 25H 2188..2812, tgt UNIT_CONE_ENEMY_24, r 30 yd, rear cone 82° (spell_cone)
  - e2 KNOCK_BACK, value 150, tgt UNIT_CONE_ENEMY_24, r 30 yd, rear cone 82° (spell_cone), misc 300

### 28547 Chill
From creature 16474 template spell.
Ids: 10N 28547, 25N 55699, 10H 28547, 25H 55699
- school frost, cast 0 ms, duration 10 s
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 PERSISTENT_AREA_AURA, PERIODIC_DAMAGE, value 10N 3500..4500 / 25N 5550..6450 / 10H 3500..4500 / 25H 5550..6450, tgt DEST_CASTER/DEST_DYNOBJ_ENEMY, r 3 yd, every 2 s
  - e2 PERSISTENT_AREA_AURA, MOD_DECREASE_SPEED, value -50, tgt DEST_CASTER/DEST_DYNOBJ_ENEMY, r 3 yd
- script spell_sapphiron_chill_40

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
| 16474 | Blizzard | 10N | 3,331 | 3.00 | 3.00 | 2 s | 0.05 | - | Ground 1 | trigger_periodic |
| 30000 | Blizzard | 25N | 42 | 2.81 | 8.00 | 3 s | 1 | - | Flight 1 | - |
| 16474 | Blizzard | 10H | 3,331 | 3.00 | 3.00 | 2 s | 0.05 | - | Ground 1 | trigger_periodic |
| 30000 | Blizzard | 25H | 42 | 2.81 | 8.00 | 3 s | 1 | - | Flight 1 | - |
