# Fact sheet: boss_gothik

Script `src/server/scripts/Northrend/Naxxramas/boss_gothik.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-25T22:39:32).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_gothik

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| INTRO_2 | 4s (JustEngagedWith) | - | - | - | 225 |
| INTRO_3 | 9s (JustEngagedWith) | - | - | - | 226 |
| INTRO_4 | 14s (JustEngagedWith) | - | - | - | 227 |
| SUMMON_ADDS | 30s (JustEngagedWith) | Milliseconds(gothikWaves[waveCount][1]) | TELEPORT_LIVE 28026 (Teleport Right) | - | 229-469 |
| CHECK_PLAYERS | 2min (JustEngagedWith) | - | - | MinDistance | 230-490 |
| SHADOW_BOLT | 0s (UpdateAI / EVENT_RESUME_ATTACK); 1s (UpdateAI / EVENT_SUMMON_ADDS) | 1s | SHADOW_BOLT 29317 (Shadow Bolt) | - | 421-474 |
| HARVEST_SOUL | 5s .. 15s (UpdateAI / EVENT_SUMMON_ADDS) | 15s | HARVEST_SOUL 28679 (Harvest Soul) | - | 425-475 |
| RESUME_ATTACK | 2s (UpdateAI / EVENT_TELEPORT) | - | - | - | 441 |
| TELEPORT | 20s (UpdateAI / EVENT_SUMMON_ADDS) | 20s | TELEPORT_LIVE 28026 (Teleport Right), TELEPORT_DEAD 28025 (Teleport Left) | - | 437-476 |
| CHECK_HEALTH | 1s (UpdateAI / EVENT_SUMMON_ADDS) | 1s | - | - | 456-477 |

### npc_boss_gothik_minion

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| DEATH_PLAGUE | 3s (JustEngagedWith / NPC_LIVING_TRAINEE) | 4s .. 7s | DEATH_PLAGUE 55604 (Death Plague) | - | 538-594 |
| ARCANE_EXPLOSION | 2500ms (JustEngagedWith / NPC_DEAD_TRAINEE) | 2500ms | ARCANE_EXPLOSION 27989 (Arcane Explosion) | - | 541-604 |
| SHADOW_MARK | 3s (JustEngagedWith / NPC_LIVING_KNIGHT) | 5s .. 7s | SHADOW_MARK 27825 (Shadow Mark) | - | 544-614 |
| WHIRLWIND | 2s (JustEngagedWith / NPC_DEAD_KNIGHT) | 4s .. 6s | WHIRLWIND 56408 (Whirlwind) | - | 547-624 |
| SHADOW_BOLT_VOLLEY | 3s (JustEngagedWith / NPC_LIVING_RIDER) | 5s | SHADOW_BOLT_VOLLEY 27831 (Shadow Bolt Volley) | - | 550-628 |
| DRAIN_LIFE | 2s .. 3500ms (JustEngagedWith / NPC_DEAD_RIDER) | 8s .. 12s | DRAIN_LIFE 27994 (Drain Life) | - | 553-638 |
| UNHOLY_FRENZY | 5s .. 9s (JustEngagedWith / NPC_DEAD_RIDER) | 15s .. 17s | - | - | 554-642 |
| STOMP | 2s .. 5s (JustEngagedWith / NPC_DEAD_HORSE) | 4s .. 9s | STOMP 27993 (Stomp) | - | 557-652 |

## Health checks

- boss_gothik / UpdateAI / EVENT_TELEPORT: HealthBelowPct 30 (L430)
- boss_gothik / UpdateAI / EVENT_CHECK_HEALTH: HealthBelowPct 30 (L450)

## Summons in the script

- boss_gothik / SummonHelpers / NPC_LIVING_TRAINEE: me->SummonCreature(NPC_LIVING_TRAINEE, PosSummonLiving[0].GetPositionX(), PosSummonLiving[0].GetPositionY(), PosSummonLiving[0].GetPositionZ(), Pos... (L294)
- boss_gothik / SummonHelpers / NPC_LIVING_TRAINEE: me->SummonCreature(NPC_LIVING_TRAINEE, PosSummonLiving[1].GetPositionX(), PosSummonLiving[1].GetPositionY(), PosSummonLiving[1].GetPositionZ(), Pos... (L295)
- boss_gothik / SummonHelpers / NPC_LIVING_TRAINEE: me->SummonCreature(NPC_LIVING_TRAINEE, PosSummonLiving[2].GetPositionX(), PosSummonLiving[2].GetPositionY(), PosSummonLiving[2].GetPositionZ(), Pos... [if (Is25ManRaid())] (L298)
- boss_gothik / SummonHelpers / NPC_LIVING_KNIGHT: me->SummonCreature(NPC_LIVING_KNIGHT, PosSummonLiving[3].GetPositionX(), PosSummonLiving[3].GetPositionY(), PosSummonLiving[3].GetPositionZ(), PosS... (L302)
- boss_gothik / SummonHelpers / NPC_LIVING_KNIGHT: me->SummonCreature(NPC_LIVING_KNIGHT, PosSummonLiving[5].GetPositionX(), PosSummonLiving[5].GetPositionY(), PosSummonLiving[5].GetPositionZ(), PosS... [if (Is25ManRaid())] (L305)
- boss_gothik / SummonHelpers / NPC_LIVING_RIDER: me->SummonCreature(NPC_LIVING_RIDER, PosSummonLiving[4].GetPositionX(), PosSummonLiving[4].GetPositionY(), PosSummonLiving[4].GetPositionZ(), PosSu... (L309)
- npc_gothik_trigger / SpellHit / SPELL_SKULLS_TRAINEE: DoSummon(NPC_DEAD_TRAINEE, me, 0.0f, 15 * IN_MILLISECONDS, TEMPSUMMON_CORPSE_TIMED_DESPAWN); (L733)
- npc_gothik_trigger / SpellHit / SPELL_SKULLS_DK: DoSummon(NPC_DEAD_KNIGHT, me, 0.0f, 15 * IN_MILLISECONDS, TEMPSUMMON_CORPSE_TIMED_DESPAWN); (L736)
- npc_gothik_trigger / SpellHit / SPELL_SKULLS_RIDER: DoSummon(NPC_DEAD_RIDER, me, 0.0f, 15 * IN_MILLISECONDS, TEMPSUMMON_CORPSE_TIMED_DESPAWN); (L739)
- npc_gothik_trigger / SpellHit / SPELL_SKULLS_RIDER: DoSummon(NPC_DEAD_HORSE, me, 0.0f, 15 * IN_MILLISECONDS, TEMPSUMMON_CORPSE_TIMED_DESPAWN); (L740)

## Casts outside the timers

- npc_boss_gothik_minion / JustDied / NPC_LIVING_TRAINEE: ANCHOR_1_TRAINEE 27892 (To Anchor 1) (L567)
- npc_boss_gothik_minion / JustDied / NPC_LIVING_KNIGHT: ANCHOR_1_DK 27928 (To Anchor 1) (L570)
- npc_boss_gothik_minion / JustDied / NPC_LIVING_RIDER: ANCHOR_1_RIDER 27935 (To Anchor 1) (L573)
- npc_gothik_trigger / SpellHit / SPELL_ANCHOR_1_TRAINEE: ANCHOR_2_TRAINEE 27893 (To Anchor 2) (L706)
- npc_gothik_trigger / SpellHit / SPELL_ANCHOR_1_DK: ANCHOR_2_DK 27929 (To Anchor 2) (L709)
- npc_gothik_trigger / SpellHit / SPELL_ANCHOR_1_RIDER: ANCHOR_2_RIDER 27936 (To Anchor 2) (L712)
- npc_gothik_trigger / SpellHit / SPELL_ANCHOR_2_TRAINEE: SKULLS_TRAINEE 27915 (Anchor to Skulls) (L717)
- npc_gothik_trigger / SpellHit / SPELL_ANCHOR_2_DK: SKULLS_DK 27931 (Anchor to Skulls) (L723)
- npc_gothik_trigger / SpellHit / SPELL_ANCHOR_2_RIDER: SKULLS_RIDER 27937 (Anchor to Skulls) (L729)

## Target picks outside the timers

- boss_gothik / JustSummoned: if (Unit* target = SelectTarget(SelectTargetMethod::MinDistance, 0, 200.0f)) (L239)

## Room and boundary

- boss_gothik / IsInRoom: if (me->GetPositionX() > 2767 || me->GetPositionX() < 2618 || me->GetPositionY() > -3285 || me->GetPositionY() < -3435) (L199)

## Unit states set in the script (aura states, immunities, flags)

- boss_gothik / Reset: me->RemoveUnitFlag(UNIT_FLAG_DISABLE_MOVE); (L210)
- boss_gothik / Reset: me->SetImmuneToPC(false); (L211)
- boss_gothik / JustEngagedWith: me->SetUnitFlag(UNIT_FLAG_DISABLE_MOVE); (L228)
- boss_gothik / UpdateAI / EVENT_SUMMON_ADDS: me->RemoveUnitFlag(UNIT_FLAG_DISABLE_MOVE); (L471)
- boss_gothik / UpdateAI / EVENT_SUMMON_ADDS: me->SetImmuneToPC(false); (L472)
- npc_gothik_trigger / -: npc_gothik_triggerAI(Creature* creature) : ScriptedAI(creature) { creature->SetDisableGravity(true); } (L672)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values. A creature's area round a source, destination or target reaches exactly that far, centre to centre; a cone, a ground patch and an area aura on a unit reach further by the target's object size (1.5 yd for a player). Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in `spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### ANCHOR_1_DK 27928 To Anchor 1
- school physical, cast 0 ms, range 100 yd, speed 20 yd/s
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt UNIT_NEARBY_ENTRY, r 100 yd
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 16137 127514 (To Anchor 1 - Target Anchor Living South)
- conditions implicit target effect mask 1, else group 1: OBJECT_ENTRY_GUID 3 16137 127515 (To Anchor 1 - Target Anchor Living North)
- conditions implicit target effect mask 1, else group 2: OBJECT_ENTRY_GUID 3 351047 362100 (To Anchor 1 - Target Anchor Living South - Naxx40)
- conditions implicit target effect mask 1, else group 3: OBJECT_ENTRY_GUID 3 351047 362101 (To Anchor 1 - Target Anchor Living North - Naxx40)
- core src/server/game/Spells/SpellInfoCorrections.cpp:369 SpellMgr::LoadSpellInfoCorrections: `27928, // To Anchor 1`

### ANCHOR_1_RIDER 27935 To Anchor 1
- school physical, cast 0 ms, range 100 yd, speed 20 yd/s
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt UNIT_NEARBY_ENTRY, r 100 yd
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 16137 127514 (To Anchor 1 - Target Anchor Living South)
- conditions implicit target effect mask 1, else group 1: OBJECT_ENTRY_GUID 3 16137 127515 (To Anchor 1 - Target Anchor Living North)
- conditions implicit target effect mask 1, else group 2: OBJECT_ENTRY_GUID 3 351047 362100 (To Anchor 1 - Target Anchor Living South - Naxx40)
- conditions implicit target effect mask 1, else group 3: OBJECT_ENTRY_GUID 3 351047 362101 (To Anchor 1 - Target Anchor Living North - Naxx40)
- core src/server/game/Spells/SpellInfoCorrections.cpp:370 SpellMgr::LoadSpellInfoCorrections: `27935, // To Anchor 1`

### ANCHOR_1_TRAINEE 27892 To Anchor 1
- school physical, cast 0 ms, range 100 yd, speed 20 yd/s
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt UNIT_NEARBY_ENTRY, r 100 yd
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 16137 127514 (To Anchor 1 - Target Anchor Living South)
- conditions implicit target effect mask 1, else group 1: OBJECT_ENTRY_GUID 3 16137 127515 (To Anchor 1 - Target Anchor Living North)
- conditions implicit target effect mask 1, else group 2: OBJECT_ENTRY_GUID 3 351047 362100 (To Anchor 1 - Target Anchor Living South - Naxx40)
- conditions implicit target effect mask 1, else group 3: OBJECT_ENTRY_GUID 3 351047 362101 (To Anchor 1 - Target Anchor Living North - Naxx40)
- core src/server/game/Spells/SpellInfoCorrections.cpp:368 SpellMgr::LoadSpellInfoCorrections: `27892, // To Anchor 1`

### ANCHOR_2_DK 27929 To Anchor 2
- school physical, cast 0 ms, range 100 yd, speed 20 yd/s
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt UNIT_NEARBY_ENTRY, r 100 yd
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 16137 127516 (To Anchor 2 - Target Anchor Spectral South)
- conditions implicit target effect mask 1, else group 1: OBJECT_ENTRY_GUID 3 16137 127517 (To Anchor 2 - Target Anchor Spectral North)
- conditions implicit target effect mask 1, else group 2: OBJECT_ENTRY_GUID 3 351047 362102 (To Anchor 2 - Target Anchor Spectral South - Naxx40)
- conditions implicit target effect mask 1, else group 3: OBJECT_ENTRY_GUID 3 351047 362103 (To Anchor 2 - Target Anchor Spectral North - Naxx40)

### ANCHOR_2_RIDER 27936 To Anchor 2
- school physical, cast 0 ms, range 100 yd, speed 20 yd/s
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt UNIT_NEARBY_ENTRY, r 100 yd
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 16137 127516 (To Anchor 2 - Target Anchor Spectral South)
- conditions implicit target effect mask 1, else group 1: OBJECT_ENTRY_GUID 3 16137 127517 (To Anchor 2 - Target Anchor Spectral North)
- conditions implicit target effect mask 1, else group 2: OBJECT_ENTRY_GUID 3 351047 362102 (To Anchor 2 - Target Anchor Spectral South - Naxx40)
- conditions implicit target effect mask 1, else group 3: OBJECT_ENTRY_GUID 3 351047 362103 (To Anchor 2 - Target Anchor Spectral North - Naxx40)

### ANCHOR_2_TRAINEE 27893 To Anchor 2
- school physical, cast 0 ms, range 100 yd, speed 20 yd/s
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt UNIT_NEARBY_ENTRY, r 100 yd
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 16137 127516 (To Anchor 2 - Target Anchor Spectral South)
- conditions implicit target effect mask 1, else group 1: OBJECT_ENTRY_GUID 3 16137 127517 (To Anchor 2 - Target Anchor Spectral North)
- conditions implicit target effect mask 1, else group 2: OBJECT_ENTRY_GUID 3 351047 362102 (To Anchor 2 - Target Anchor Spectral South - Naxx40)
- conditions implicit target effect mask 1, else group 3: OBJECT_ENTRY_GUID 3 351047 362103 (To Anchor 2 - Target Anchor Spectral North - Naxx40)
- core src/server/game/Entities/Unit/Unit.cpp:8371 Unit::SpellPctDamageModsDone: `else if (GetEntry() == 27893)`
- core src/server/game/Entities/Unit/Unit.cpp:8699 Unit::SpellDamageBonusDone: `else if (GetEntry() == 27893)`
- core src/server/game/Entities/Unit/Unit.cpp:10116 Unit::MeleeDamageBonusDone: `if (GetEntry() == 27893)`
- core src/server/game/Spells/Spell.cpp:2960 Spell::DoAllEffectOnTarget: `if (unitCaster && unitCaster->GetEntry() == 27893)`
- core src/server/game/Spells/Spell.cpp:8894 Spell::DoAllEffectOnLaunchTarget: `if (unitCaster && (unitCaster->IsTotem() || unitCaster->GetEntry() == 27893))`
- core src/server/game/Spells/SpellEffects.cpp:3818 Spell::EffectWeaponDmg: `if (unitCaster->GetEntry() == 27893)`

### ARCANE_EXPLOSION 27989 Arcane Explosion
Ids: 10N 27989, 25N 56407, 10H 27989, 25H 56407
- school arcane, cast 0 ms, dispel MAGIC
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 SCHOOL_DAMAGE, value 10N 523..577 / 25N 665..735 / 10H 523..577 / 25H 665..735, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 20 yd

### DEATH_PLAGUE 55604 Death Plague
Ids: 10N 55604, 25N 55645, 10H 55604, 25H 55645
- school physical, cast 0 ms, duration 15 s, range 5 yd, mechanic BLEED, dispel DISEASE, stacks 99
- attributes 0:IS_ABILITY, 0:ON_NEXT_SWING, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH, 1:DISCOUNT_POWER_ON_MISS
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 10N 85 / 25N 170 / 10H 85 / 25H 170, tgt UNIT_TARGET_ENEMY, every 3 s, mechanic BLEED
- spell_custom_attr SINGLE_AURA_STACK

### DRAIN_LIFE 27994 Drain Life
Ids: 10N 27994, 25N 55646, 10H 27994, 25H 55646
- school shadow, cast 0 ms, duration 5 s, range 20 yd, dispel MAGIC
- attributes 0:NOT_SHAPESHIFTED, 1:IS_CHANNELED, 1:TRACK_TARGET_IN_CHANNEL, 1:EXCLUDE_CASTER
  - e1 APPLY_AURA, PERIODIC_LEECH, value 10N 1200 / 25N 2400 / 10H 1200 / 25H 2400, tgt UNIT_TARGET_ENEMY, every 1 s, multiple 4

### HARVEST_SOUL 28679 Harvest Soul
- school arcane, cast 0 ms, duration 60 s, stacks 9
- attributes 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, MOD_TOTAL_STAT_PERCENTAGE, value -10, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 100 yd, misc -1

### SHADOW_BOLT 29317 Shadow Bolt
Ids: 10N 29317, 25N 56405, 10H 29317, 25H 56405
- school shadow, cast 1 s, range 45 yd, speed 35 yd/s
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 SCHOOL_DAMAGE, value 10N 2880..3520 / 25N 4500..5500 / 10H 2880..3520 / 25H 4500..5500, tgt UNIT_TARGET_ENEMY

### SHADOW_BOLT_VOLLEY 27831 Shadow Bolt Volley
Ids: 10N 27831, 25N 55638, 10H 27831, 25H 55638
- school shadow, cast 1.5 s, speed 20 yd/s
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 10N 3800..4200 / 25N 5700..6300 / 10H 3800..4200 / 25H 5700..6300, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 100 yd
- script spell_gothik_shadow_bolt_volley

### SHADOW_MARK 27825 Shadow Mark
- school physical, cast 0 ms, duration 15 s
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH
  - e1 APPLY_AURA, DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 8 yd
  - e2 NORMALIZED_WEAPON_DMG, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 8 yd

### SKULLS_DK 27931 Anchor to Skulls
- school physical, cast 0 ms, range 100 yd, speed 20 yd/s
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt UNIT_TARGET_ANY

### SKULLS_RIDER 27937 Anchor to Skulls
- school physical, cast 0 ms, range 100 yd, speed 20 yd/s
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt UNIT_TARGET_ANY

### SKULLS_TRAINEE 27915 Anchor to Skulls
- school physical, cast 0 ms, range 100 yd, speed 20 yd/s
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt UNIT_TARGET_ANY

### STOMP 27993 Stomp
- school physical, cast 0 ms, duration 8 s, mechanic SNARE
- attributes 0:IS_ABILITY
  - e1 SCHOOL_DAMAGE, value 2313..2687, tgt UNIT_CONE_ENEMY_54, r 10 yd, cone 54°
  - e2 APPLY_AURA, MOD_DECREASE_SPEED, value -60, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd

### TELEPORT_DEAD 28025 Teleport Left
- school physical, cast 0 ms
- attributes 0:DO_NOT_DISPLAY, 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 TELEPORT_UNITS, value 1, tgt UNIT_CASTER/DEST_DB

### TELEPORT_LIVE 28026 Teleport Right
- school physical, cast 0 ms
- attributes 0:DO_NOT_DISPLAY, 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 TELEPORT_UNITS, value 1, tgt UNIT_CASTER/DEST_DB

### UNHOLY_FRENZY 55648 Unholy Frenzy
Ids: 10N 55648, 25N 27995, 10H 55648, 25H 27995
- school shadow, cast 0 ms, duration 20 s, range 30 yd, dispel MAGIC
- attributes 1:EXCLUDE_CASTER
  - e1 APPLY_AURA, MOD_MELEE_HASTE, value 10N 50 / 25N 100 / 10H 50 / 25H 100, tgt UNIT_TARGET_ALLY

### WHIRLWIND 56408 Whirlwind
- school physical, cast 0 ms
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 3:NOT_A_PROC, 5:TREAT_AS_AREA_EFFECT
  - e1 WEAPON_PERCENT_DAMAGE, value 100, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 5 yd

### 10848 Shroud of Death
From creature 16148 permanent aura (creature_template_addon).
- school holy, cast 0 ms, duration until removed
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

### 55606 Unholy Aura
From creature 16150 template spell.
Ids: 10N 55606, 25N 55608, 10H 55606, 25H 55608
- school shadow, cast 0 ms, duration until removed
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, value 1, tgt UNIT_CASTER, every 2 s, triggers 55607

### 55607 Unholy Aura
From 55606 effect 1 trigger.
- school shadow, cast 0 ms
- attributes 0:DO_NOT_SHEATH, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 SCHOOL_DAMAGE, value 350, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 45 yd

### 55609 Unholy Aura
From 55608 effect 1 trigger.
- school shadow, cast 0 ms
- attributes 0:DO_NOT_SHEATH, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 SCHOOL_DAMAGE, value 500, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 45 yd

## Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 16124 | Unrelenting Trainee | 10N | 10,080 | 2.50 | 10.00 | 1.8 s | 1 | - | - | npc_boss_gothik_minion |
| 29987 | Unrelenting Trainee | 25N | 25,200 | 2.50 | 8.00 | 2 s | 1 | - | - | - |
| 16124 | Unrelenting Trainee | 10H | 10,080 | 2.50 | 10.00 | 1.8 s | 1 | - | - | npc_boss_gothik_minion |
| 29987 | Unrelenting Trainee | 25H | 25,200 | 2.50 | 8.00 | 2 s | 1 | - | - | - |
| 16125 | Unrelenting Death Knight | 10N | 32,583 | 2.50 | 10.00 | 2 s | 7.5 | - | - | npc_boss_gothik_minion |
| 29985 | Unrelenting Death Knight | 25N | 84,715 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16125 | Unrelenting Death Knight | 10H | 32,583 | 2.50 | 10.00 | 2 s | 7.5 | - | - | npc_boss_gothik_minion |
| 29985 | Unrelenting Death Knight | 25H | 84,715 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16126 | Unrelenting Rider | 10N | 52,132 | 2.50 | 12.00 | 2 s | 7.5 | - | - | npc_boss_gothik_minion |
| 29986 | Unrelenting Rider | 25N | 134,810 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16126 | Unrelenting Rider | 10H | 52,132 | 2.50 | 12.00 | 2 s | 7.5 | - | - | npc_boss_gothik_minion |
| 29986 | Unrelenting Rider | 25H | 134,810 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16127 | Spectral Trainee | 10N | 10,080 | 2.78 | 10.00 | 2 s | 7.5 | - | - | npc_boss_gothik_minion |
| 30264 | Spectral Trainee | 25N | 26,066 | 2.78 | 8.00 | 2 s | 13 | - | - | - |
| 16127 | Spectral Trainee | 10H | 10,080 | 2.78 | 10.00 | 2 s | 7.5 | - | - | npc_boss_gothik_minion |
| 30264 | Spectral Trainee | 25H | 26,066 | 2.78 | 8.00 | 2 s | 13 | - | - | - |
| 16137 | Naxxramas Military Sub-Boss Trigger | 10N | 2 | 2.50 | 8.00 | 2 s | 4.2 | NOT_SELECTABLE | Ground 1, Swim 1, Flight 1 | npc_gothik_trigger |
| 16148 | Spectral Death Knight | 10N | 32,583 | 2.50 | 10.00 | 2 s | 7.5 | - | - | npc_boss_gothik_minion |
| 29990 | Spectral Death Knight | 25N | 78,198 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16148 | Spectral Death Knight | 10H | 32,583 | 2.50 | 10.00 | 2 s | 7.5 | - | - | npc_boss_gothik_minion |
| 29990 | Spectral Death Knight | 25H | 78,198 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16149 | Spectral Horse | 10N | 15,640 | 4.00 | 9.70 | 2 s | 7.5 | - | - | npc_boss_gothik_minion |
| 29989 | Spectral Horse | 25N | 39,099 | 4.00 | 8.00 | 2 s | 13 | - | - | - |
| 16149 | Spectral Horse | 10H | 15,640 | 4.00 | 9.70 | 2 s | 7.5 | - | - | npc_boss_gothik_minion |
| 29989 | Spectral Horse | 25H | 39,099 | 4.00 | 8.00 | 2 s | 13 | - | - | - |
| 16150 | Spectral Rider | 10N | 52,132 | 2.50 | 12.00 | 2 s | 7.5 | - | - | npc_boss_gothik_minion |
| 29988 | Spectral Rider | 25N | 130,330 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 16150 | Spectral Rider | 10H | 52,132 | 2.50 | 12.00 | 2 s | 7.5 | - | - | npc_boss_gothik_minion |
| 29988 | Spectral Rider | 25H | 130,330 | 2.50 | 8.00 | 2 s | 13 | - | - | - |

Immunities (`creature_immunities`):

- Unrelenting Trainee 16124, Unrelenting Trainee 29987: mechanics BANISH,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
- Unrelenting Death Knight 16125: mechanics DISORIENTED,FEAR,KNOCKOUT,BANISH,TURN,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
- Unrelenting Death Knight 29985, Spectral Death Knight 29990: mechanics FEAR,HORROR
- Unrelenting Rider 16126, Unrelenting Rider 29986: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,BANISH,SHACKLE,MOUNT,TURN,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
- Spectral Trainee 16127, Spectral Trainee 30264: mechanics DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
- Spectral Death Knight 16148: mechanics DISORIENTED,SNARE,KNOCKOUT,BANISH,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
- Spectral Horse 16149, Spectral Horse 29989: mechanics DISORIENTED,FEAR,BANISH,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
- Spectral Rider 16150, Spectral Rider 29988: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,BANISH,SHACKLE,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
