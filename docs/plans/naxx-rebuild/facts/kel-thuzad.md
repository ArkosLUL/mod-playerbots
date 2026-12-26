# Fact sheet: boss_kelthuzad

Script `src/server/scripts/Northrend/Naxxramas/boss_kelthuzad.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-25T22:39:32).

## Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

### boss_kelthuzad

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| SPAWN_POOL | 5s (JustEngagedWith) | - | - | - | 280 |
| SUMMON_SOLDIER | 6400ms (JustEngagedWith) | 3100ms | - | - | 281-334 |
| SUMMON_UNSTOPPABLE_ABOMINATION | 10s (JustEngagedWith) | 18s + 500ms | - | - | 282-338 |
| SUMMON_SOUL_WEAVER | 12s (JustEngagedWith) | 30s | - | - | 283-342 |
| PHASE_2 | 228s (JustEngagedWith) | - | - | - | 284 |
| ENRAGE | 15min (JustEngagedWith) | - | BERSERK 28498 (Berserk) | - | 285-365 |
| FLOOR_CHANGE | 15s (JustEngagedWith) | 15s | - | - | 289-324 |
| FROST_BOLT_SINGLE | 2s .. 10s (UpdateAI / EVENT_PHASE_2) | 2s .. 10s | FROST_BOLT_SINGLE 28478 (Frostbolt) | - | 353-369 |
| FROST_BOLT_MULTI | 15s .. 30s (UpdateAI / EVENT_PHASE_2) | 15s .. 30s | FROST_BOLT_MULTI 28479 (Frostbolt) | - | 354-373 |
| DETONATE_MANA | 30s (UpdateAI / EVENT_PHASE_2) | 30s | DETONATE_MANA 27819 (Detonate Mana) | - | 355-423 |
| PHASE_3 | 1s (UpdateAI / EVENT_PHASE_2) | 1s | - | - | 356-446 |
| SHADOW_FISSURE | 25s (UpdateAI / EVENT_PHASE_2) | 25s | SHADOW_FISURE 27810 (Shadow Fissure) | Random | 357-380 |
| FROST_BLAST | 45s (UpdateAI / EVENT_PHASE_2) | 45s | FROST_BLAST 27808 (Frost Blast) | Random | 358-388 |
| CHAINS | 90s [if (Is25ManRaid())] (UpdateAI / EVENT_PHASE_2) | 90s | CHAINS_OF_KELTHUZAD 28410 (Chains of Kel'Thuzad) | Random | 361-399 |
| P3_LICH_KING_SAY | 5s (UpdateAI / EVENT_PHASE_3) | - | - | - | 431 |
| SUMMON_GUARDIAN_OF_ICECROWN | Milliseconds(10000 + (i * 5000)) (UpdateAI / EVENT_P3_LICH_KING_SAY) | - | - | - | 454 |

### boss_kelthuzad_minion

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| MINION_FRENZY | 1s (JustEngagedWith) | 1s | FRENZY 28468 (Frenzy) | - | 565-609 |
| MINION_MORTAL_WOUND | 5s (JustEngagedWith) | 15s | MORTAL_WOUND 28467 (Mortal Wound) | - | 566-601 |
| MINION_BLOOD_TAP | 15s (JustEngagedWith) | 15s | BLOOD_TAP 28470 (Blood Tap) | - | 570-613 |

## Health checks

- boss_kelthuzad / UpdateAI / EVENT_PHASE_3: HealthBelowPct 45 (L427)
- boss_kelthuzad_minion / UpdateAI / EVENT_MINION_FRENZY: HealthBelowPct 35 (L604)

## Summons in the script

- boss_kelthuzad / SpawnHelpers: me->SummonCreature(NPC_UNSTOPPABLE_ABOMINATION, 3656.19f, -5093.78f, 143.33f, 6.08, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000);// abo center (L159)
- boss_kelthuzad / SpawnHelpers: me->SummonCreature(NPC_UNSTOPPABLE_ABOMINATION, 3657.94f, -5087.68f, 143.60f, 6.08, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000);// abo left (L160)
- boss_kelthuzad / SpawnHelpers: me->SummonCreature(NPC_UNSTOPPABLE_ABOMINATION, 3655.48f, -5100.05f, 143.53f, 6.08, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000);// abo right (L161)
- boss_kelthuzad / SpawnHelpers: me->SummonCreature(NPC_SOUL_WEAVER, 3651.73f, -5092.62f, 143.38f, 6.05, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000); // soul behind (L162)
- boss_kelthuzad / SpawnHelpers: me->SummonCreature(NPC_SOLDIER_OF_THE_FROZEN_WASTES, 3660.17f, -5092.45f, 143.37f, 6.07, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000); // ske front left (L163)
- boss_kelthuzad / SpawnHelpers: me->SummonCreature(NPC_SOLDIER_OF_THE_FROZEN_WASTES, 3659.39f, -5096.21f, 143.29f, 6.07, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000); // ske front right (L164)
- boss_kelthuzad / SpawnHelpers: me->SummonCreature(NPC_SOLDIER_OF_THE_FROZEN_WASTES, 3659.29f, -5090.19f, 143.48f, 6.07, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000); // ske left left (L165)
- boss_kelthuzad / SpawnHelpers: me->SummonCreature(NPC_SOLDIER_OF_THE_FROZEN_WASTES, 3657.43f, -5098.03f, 143.41f, 6.07, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000); // ske right right (L166)
- boss_kelthuzad / SpawnHelpers: me->SummonCreature(NPC_SOLDIER_OF_THE_FROZEN_WASTES, 3654.36f, -5090.51f, 143.48f, 6.09, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000); // ske behind left (L167)
- boss_kelthuzad / SpawnHelpers: me->SummonCreature(NPC_SOLDIER_OF_THE_FROZEN_WASTES, 3653.35f, -5095.91f, 143.41f, 6.09, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000); // ske right right (L168)
- boss_kelthuzad / SpawnHelpers: me->SummonCreature(NPC_SOLDIER_OF_THE_FROZEN_WASTES, SummonGroups[i].GetPositionX() + 6 * cos(angle), SummonGroups[i].GetPositionY() + 6 * std::sin... (L176)
- boss_kelthuzad / SpawnHelpers: me->SummonCreature(NPC_UNSTOPPABLE_ABOMINATION, SummonGroups[i].GetPositionX() + dist * cos(angle), SummonGroups[i].GetPositionY() + dist * std::si... (L185)
- boss_kelthuzad / SpawnHelpers: me->SummonCreature(NPC_SOUL_WEAVER, SummonGroups[i].GetPositionX() + 6 * cos(angle), SummonGroups[i].GetPositionY() + 6 * std::sin(angle), SummonGr... (L193)
- boss_kelthuzad / SummonHelper: if (Creature* cr = me->SummonCreature(entry, SpawnPool[urand(0, 6)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 20000)) (L202)
- boss_kelthuzad / UpdateAI / EVENT_SUMMON_GUARDIAN_OF_ICECROWN: if (Creature* cr = me->SummonCreature(NPC_GUARDIAN_OF_ICECROWN, SpawnPool[RAND(0, 1, 3, 4)])) (L459)

## Casts outside the timers

- boss_kelthuzad / JustEngagedWith: KELTHUZAD_CHANNEL 29423 (Kel'Thuzad Channel) (L279)
- spell_kelthuzad_detonate_mana_aura / HandleScript: MANA_DETONATION_DAMAGE 27820 (Mana Detonation) (L673)

## Target picks outside the timers

- boss_kelthuzad / SummonHelper: if (Unit* target = SelectTargetFromPlayerList(100.0f)) (L204)

## Unit states set in the script (aura states, immunities, flags)

- boss_kelthuzad / Reset: me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_DISABLE_MOVE); (L218)
- boss_kelthuzad / EnterEvadeMode: me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_DISABLE_MOVE); (L241)
- boss_kelthuzad / JustEngagedWith: me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_DISABLE_MOVE); (L275)
- boss_kelthuzad / UpdateAI / EVENT_PHASE_2: me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_DISABLE_MOVE); (L349)
- boss_kelthuzad_minion / DoAction: me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE); (L515)
- boss_kelthuzad_minion / DoAction: me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE); (L516)

## Raid-mode constants

- boss_kelthuzad / UpdateAI / EVENT_FROST_BLAST: if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0, true, RAID_MODE(false, true))) (L383)
- boss_kelthuzad / UpdateAI / EVENT_P3_LICH_KING_SAY: for (uint8 i = 0 ; i < RAID_MODE(2, 4); ++i) (L453)

## Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values. A creature's area round a source, destination or target reaches exactly that far, centre to centre; a cone, a ground patch and an area aura on a unit reach further by the target's object size (1.5 yd for a player). Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in `spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every mention of the id under src/server/game (corrections, special cases).

### BERSERK 28498 Berserk
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 500, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 2 s, triggers 28479
  - e3 APPLY_AURA, MOD_SCALE, value 25, tgt UNIT_CASTER

### BLOOD_TAP 28470 Blood Tap
- school physical, cast 0 ms, duration until removed, range 10 yd, stacks 99
- attributes 0:IS_ABILITY, 0:NO_ACTIVE_DEFENSE, 3:ALWAYS_HIT
  - e1 WEAPON_PERCENT_DAMAGE, value 125, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 15, tgt UNIT_CASTER, misc 127
  - e3 APPLY_AURA, MOD_SCALE, value 10, tgt UNIT_CASTER

### CHAINS_OF_KELTHUZAD 28410 Chains of Kel'Thuzad
- school shadow, cast 0 ms, duration 20 s, range 50000 yd, speed 30 yd/s
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, AOE_CHARM, value 99, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 200, tgt UNIT_TARGET_ENEMY, misc 127
  - e3 APPLY_AURA, MOD_HEALING_PCT, value 500, tgt UNIT_TARGET_ENEMY, misc 127

### DETONATE_MANA 27819 Detonate Mana
- school shadow, cast 0 ms, duration 5 s, range 50000 yd
- attributes 0:NO_IMMUNITIES, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_TARGET_ENEMY, every 5 s
- script spell_kelthuzad_detonate_mana_aura

### FRENZY 28468 Frenzy
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_SHEATH
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 150, tgt UNIT_CASTER, misc 1
  - e2 APPLY_AURA, MOD_SCALE, value 30, tgt UNIT_CASTER

### FROST_BLAST 27808 Frost Blast
- school physical, cast 0 ms, duration 5 s, range 50000 yd
- attributes 0:NO_IMMUNITIES, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, MOD_STUN, tgt DEST_TARGET_ENEMY/UNIT_DEST_AREA_ENEMY, r 10 yd
  - e2 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt DEST_TARGET_ENEMY/UNIT_DEST_AREA_ENEMY, r 10 yd, every 1 s
- script spell_kelthuzad_frost_blast
- core src/server/game/Spells/Auras/SpellAuraEffects.cpp:6135 AuraEffect::HandlePeriodicTriggerSpellAuraTick: `case 27808:`
- core src/server/game/Spells/Auras/SpellAuraEffects.cpp:6140 AuraEffect::HandlePeriodicTriggerSpellAuraTick: `caster->CastSpell(target, 27808, true);`

### FROST_BOLT_MULTI 28479 Frostbolt
Ids: 10N 28479, 25N 55807, 10H 28479, 25H 55807
- school frost, cast 0 ms, duration 4 s, speed 24 yd/s, dispel MAGIC
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 2:CANT_CRIT
  - e1 SCHOOL_DAMAGE, value 10N 4500..5500 / 25N 7200..8800 / 10H 4500..5500 / 25H 7200..8800, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd
  - e2 APPLY_AURA, MOD_DECREASE_SPEED, value -50, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd, mechanic SNARE
- script spell_kelthuzad_frostbolt_40

### FROST_BOLT_SINGLE 28478 Frostbolt
Ids: 10N 28478, 25N 55802, 10H 28478, 25H 55802
- school frost, cast 2 s, duration 4 s, range 40 yd, speed 24 yd/s, dispel MAGIC
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 10N 10063..12937 / 25N 29250..30750 / 10H 10063..12937 / 25H 29250..30750, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, MOD_DECREASE_SPEED, value -50, tgt UNIT_TARGET_ENEMY, mechanic SNARE

### KELTHUZAD_CHANNEL 29423 Kel'Thuzad Channel
- school shadow, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:IS_SELF_CHANNELED, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1 s, triggers 29422

### MANA_DETONATION_DAMAGE 27820 Mana Detonation
- school shadow, cast 0 ms
- attributes 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 1:EXCLUDE_CASTER, 2:CANT_CRIT, 3:ONLY_ON_PLAYER, 3:IGNORE_CASTER_MODIFIERS, 5:IGNORE_AREA_EFFECT_PVP_CHECK
  - e1 SCHOOL_DAMAGE, value 1, tgt DEST_CASTER/UNIT_DEST_AREA_ALLY, r 10 yd

### MORTAL_WOUND 28467 Mortal Wound
- school physical, cast 0 ms, duration 15 s, range 10 yd, stacks 8
- attributes 0:NO_ACTIVE_DEFENSE, 0:NO_IMMUNITIES, 3:ALWAYS_HIT
  - e1 APPLY_AURA, MOD_HEALING_PCT, value -10, tgt UNIT_TARGET_ENEMY, misc 126
  - e2 WEAPON_PERCENT_DAMAGE, value 150, tgt UNIT_TARGET_ENEMY
- spell_custom_attr SINGLE_AURA_STACK

### SHADOW_FISURE 27810 Shadow Fissure
- school shadow, cast 0 ms, duration 10 s, range 50000 yd
- attributes 3:ONLY_ON_PLAYER
  - e1 SUMMON, tgt DEST_TARGET_ENEMY, summons 16129

### VOID_BLAST 27812 Void Blast
- school shadow, cast 0 ms, range 50000 yd
- attributes 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 99001..140999, tgt DEST_CASTER/UNIT_DEST_AREA_ENEMY, r 4 yd
- script spell_kelthuzad_void_blast

### 28458 Dark Blast
From creature 16427 permanent aura (creature_template_addon).
- school shadow, cast 0 ms, duration until removed, proc mask 0x14 chance 100 charges 0
- attributes 0:PASSIVE, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_CASTER, triggers 28457

### 55713 Dark Blast
From creature 30015 permanent aura (creature_template_addon).
- school shadow, cast 0 ms, proc mask 0x14 chance 100 charges 0
- attributes 0:PASSIVE, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_CASTER, triggers 55714

### 28459 Wail of Souls
From creature 16429 template spell.
- school shadow, cast 0 ms, range 40 yd, speed 30 yd/s
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 4250..5750, tgt UNIT_CONE_ENEMY_24, r 30 yd, cone 71° (spell_cone)
  - e2 KNOCK_BACK, value 100, tgt UNIT_CONE_ENEMY_24, r 30 yd, cone 71° (spell_cone), misc 250

### 28460 Wail of Souls
From creature 16429 permanent aura (creature_template_addon).
- school shadow, cast 0 ms, duration until removed, proc mask 0x14 chance 100 charges 0
- attributes 0:PASSIVE
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_CASTER, triggers 28459
- spell_proc: SpellTypeMask 0, ProcFlags 0, Chance 0, Cooldown 5000

### 55717 Wail of Souls
From creature 30018 permanent aura (creature_template_addon).
- school shadow, cast 0 ms, proc mask 0x14 chance 100 charges 0
- attributes 0:PASSIVE
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_CASTER, triggers 55765
- spell_proc: SpellTypeMask 0, ProcFlags 0, Chance 0, Cooldown 5000

### 29422 Kel'Thuzad Channel Effect
From 29423 effect 1 trigger.
- school shadow, cast 0 ms
- attributes 0:DO_NOT_LOG, 1:IS_SELF_CHANNELED
  - e1 DUMMY, tgt UNIT_CASTER

### 28457 Dark Blast
From 28458 effect 1 trigger.
- school shadow, cast 0 ms
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 SCHOOL_DAMAGE, value 3063..3937, tgt DEST_CASTER/UNIT_DEST_AREA_ENEMY, r 100 yd
  - e2 INSTAKILL, tgt UNIT_CASTER
- script spell_kelthuzad_dark_blast_40

### 55714 Dark Blast
From 55713 effect 1 trigger.
- school shadow, cast 0 ms
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 SCHOOL_DAMAGE, value 4375..5625, tgt DEST_CASTER/UNIT_DEST_AREA_ENEMY, r 100 yd
  - e2 INSTAKILL, tgt UNIT_CASTER

### 55765 Wail of Souls
From 55717 effect 1 trigger.
- school shadow, cast 0 ms, range 40 yd, speed 30 yd/s
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 6375..8625, tgt UNIT_CONE_ENEMY_24, r 30 yd, cone 71° (spell_cone)
  - e2 KNOCK_BACK, value 100, tgt UNIT_CONE_ENEMY_24, r 30 yd, cone 71° (spell_cone), misc 250

## Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 16129 | Shadow Fissure | 10N | 3,331 | 2.50 | 6.00 | 2 s | 3.95 | - | Flight 1, Rooted 1 | trigger_periodic |
| 16427 | Soldier of the Frozen Wastes | 10N | 1,600 | 1.00 | 2.90 | 2 s | 7.5 | - | - | boss_kelthuzad_minion |
| 30015 | Soldier of the Frozen Wastes | 25N | 4,400 | 0.50 | 2.10 | 2 s | 13 | - | - | - |
| 16427 | Soldier of the Frozen Wastes | 10H | 1,600 | 1.00 | 2.90 | 2 s | 7.5 | - | - | boss_kelthuzad_minion |
| 30015 | Soldier of the Frozen Wastes | 25H | 4,400 | 0.50 | 2.10 | 2 s | 13 | - | - | - |
| 16428 | Unstoppable Abomination | 10N | 75,600 | 1.00 | 4.50 | 2 s | 7.5 | - | - | boss_kelthuzad_minion |
| 30048 | Unstoppable Abomination | 25N | 207,900 | 1.75 | 5.60 | 2 s | 13 | - | - | - |
| 16428 | Unstoppable Abomination | 10H | 75,600 | 1.00 | 4.50 | 2 s | 7.5 | - | - | boss_kelthuzad_minion |
| 30048 | Unstoppable Abomination | 25H | 207,900 | 1.75 | 5.60 | 2 s | 13 | - | - | - |
| 16429 | Soul Weaver | 10N | 56,700 | 1.00 | 0.70 | 2 s | 7.5 | - | - | boss_kelthuzad_minion |
| 30018 | Soul Weaver | 25N | 151,200 | 0.25 | 1.40 | 2 s | 13 | - | - | - |
| 16429 | Soul Weaver | 10H | 56,700 | 1.00 | 0.70 | 2 s | 7.5 | - | - | boss_kelthuzad_minion |
| 30018 | Soul Weaver | 25H | 151,200 | 0.25 | 1.40 | 2 s | 13 | - | - | - |
| 16441 | Guardian of Icecrown | 10N | 2,520,000 | 12.00 | 12.00 | 1.25 s | 7.5 | - | - | boss_kelthuzad_minion |
| 30057 | Guardian of Icecrown | 25N | 6,300,000 | 3.12 | 10.00 | 1.25 s | 13 | - | - | - |
| 16441 | Guardian of Icecrown | 10H | 2,520,000 | 12.00 | 12.00 | 1.25 s | 7.5 | - | - | boss_kelthuzad_minion |
| 30057 | Guardian of Icecrown | 25H | 6,300,000 | 3.12 | 10.00 | 1.25 s | 13 | - | - | - |

Immunities (`creature_immunities`):

- Soldier of the Frozen Wastes 16427, Soldier of the Frozen Wastes 30015: mechanics FEAR,SLEEP,KNOCKOUT,POLYMORPH,BANISH,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
- Unstoppable Abomination 16428, Unstoppable Abomination 30048, Soul Weaver 16429, Soul Weaver 30018: mechanics DISORIENTED,FEAR,ROOT,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
- Guardian of Icecrown 16441, Guardian of Icecrown 30057: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,DAZE,DISCOVERY,IMMUNE_SHIELD,SAPPED
