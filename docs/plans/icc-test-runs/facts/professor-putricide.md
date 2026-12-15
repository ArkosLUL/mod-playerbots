# Professor Putricide: fight-model facts

Generated 2026-12-15 by `tools/botobs/fightmodel.py`: `static` on
`boss_professor_putricide.cpp` with that day's world DB and server DBCs;
`measure` on the 10 newest 25N and 25H traces of window 156 (build `50b75b0cb`).
Regenerate: `fightmodel.py static <script> --out <file>`, `fightmodel.py measure
--boss professor-putricide --diff 1 --diff 3`.

## Gaps

Checked against the State in [the polish log](../polish/professor-putricide.md)
and [the raid doc](../../../raids/icecrown-citadel/professor-putricide.md); a
fact either already holds is left out. Contradictions were settled from the core
source.

**Contradicts**

1. Not every hit but Unbound Plague is Nature and Shadow (polish log L28-29;
   raid doc, row "A hunter keeps Aspect of the Wild up": "the Shadow aura alone
   helps only Unbound Plague"). Choking Gas (25H 6.8-7.2k a second within 3 yd),
   Choking Gas Explosion (25H 29.3-30.8k within 10 yd) and Mutated Plague's raid
   tick are Shadow only, so Shadow resistance cuts them in full (Spells: 71278,
   71279, 72454). No decision changes: `IccPutricideResistSchools`
   (`PutricideCommon.cpp:121`) already asks for both schools.

**Missing**

2. Bomb gas costs heroic melee and hunters every swing and shot: Choking Gas and
   its explosion carry -100% hit on heroic, -75% on normal (raid doc: -75%
   everywhere), as a debuff lasting 15 s after the last gas tick and 20 s after
   the explosion (Spells: 71278 e2, 71279 e2).

## Fact sheet: boss_professor_putricide

Script `src/server/scripts/Northrend/IcecrownCitadel/boss_professor_putricide.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-15T11:55:16).

### Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

#### boss_professor_putricide

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| BERSERK | 10min (JustEngagedWith) | - | BERSERK2 47008 (Berserk) | - | 307-543 |
| SLIME_PUDDLE | 10s (JustEngagedWith) | 35s | SLIME_PUDDLE_TRIGGER 70341 (Slime Puddle) | Random | 308-552 |
| UNSTABLE_EXPERIMENT | 30s .. 35s (JustEngagedWith) | 35s .. 40s | UNSTABLE_EXPERIMENT 70351 (Unstable Experiment) | - | 309-558 |
| UNBOUND_PLAGUE | 20s [if (IsHeroic())] (JustEngagedWith) | 90s; 3500ms | UNBOUND_PLAGUE 70911 (Unbound Plague), UNBOUND_PLAGUE_SEARCHER 70917 (Unbound Plague Search Periodic) | Random, UnboundPlagueTargetSelector | 311-628 |
| TABLE_DRINK_STUFF | IsHeroic() ? 25s : 0ms (MovementInform / POINT_TABLE_COMBAT) | - | CREATE_CONCOCTION 71621 (Create Concoction), GUZZLE_POTIONS 71893 (Guzzle Potions) | - | 463-577 |
| PHASE_TRANSITION | Milliseconds(sSpellMgr->GetSpellForDifficultyFromSpell(spell, me)->CalcCastTime() + 2250) (UpdateAI / EVENT_TABLE_DRINK_STUFF > 2); Milliseconds(sSpellMgr->GetSpellForDifficultyFromSpell(spell, me)->CalcCastTime() + 2250) (UpdateAI / EVENT_TABLE_DRINK_STUFF > 3) | - | - | - | 571-578 |
| RESUME_ATTACK | 5500ms (UpdateAI / EVENT_PHASE_TRANSITION > 2); 8500ms (UpdateAI / EVENT_PHASE_TRANSITION > 3) | - | TEAR_GAS_CANCEL 71620 (Tear Gas Cancel) | - | 594-614 |
| MALLEABLE_GOO | randtime(25s, 28s) + heroicDelay (ChangePhase / 1) | 25s .. 30s | MALLEABLE_GOO 70852 (Malleable Goo) [if (Is25ManRaid())], MALLEABLE_GOO 70852 (Malleable Goo) [else of if (Is25ManRaid())] | Random, MalleableGooSelector | 634-725 |
| CHOKING_GAS_BOMB | randtime(35s, 40s) + heroicDelay (ChangePhase / 1) | 35s .. 40s | CHOKING_GAS_BOMB 71255 (Choking Gas Bomb) | - | 655-726 |
| MUTATED_PLAGUE | 10s (ChangePhase / 2) | 10s | MUTATED_PLAGUE 72451 (Mutated Plague) | - | 660-731 |
| GO_TO_TABLE | 2500ms [if (!IsHeroic())] (ChangePhase) | - | TEAR_GAS_PERIODIC_TRIGGER 73170 (Tear Gas Periodic Trigger) | - | 561-686 |

### Health checks

- boss_professor_putricide / DamageTaken / 1: HealthAbovePct 80 (L403)
- boss_professor_putricide / DamageTaken / 2: HealthAbovePct 35 (L409)

### Summons in the script

- spell_putricide_mutated_transformation / HandleSummon: TempSummon* summon = caster->GetMap()->SummonCreature(entry, pos, properties, duration, caster, GetSpellInfo()->Id); (L1463)

### Casts outside the timers

- boss_professor_putricide / JustEngagedWith: OOZE_TANK_PROTECTION 71770 (Ooze Spell Tank Protection) (L305)
- boss_professor_putricide / JustDied: UNHOLY_INFUSION_CREDIT 71518 (Unholy Infusion Credit) [if (Is25ManRaid() && me->HasAura(SPELL_SHADOWS_FATE))] (L348)
- boss_professor_putricide / JustDied: MUTATED_PLAGUE_CLEAR 72618 (Mutated Plague Clear) (L350)
- boss_professor_putricide / JustSummoned / NPC_GROWING_OOZE_PUDDLE: GROW 70347 (Grow) (L368)
- boss_professor_putricide / JustSummoned / NPC_GAS_CLOUD: GASEOUS_BLOAT_PROC 70215 (Gaseous Bloat) (L373)
- boss_professor_putricide / JustSummoned / NPC_VOLATILE_OOZE: OOZE_ERUPTION_SEARCH_PERIODIC 70457 (Ooze Eruption Search Periodic) (L379)
- boss_professor_putricide / JustSummoned / NPC_CHOKING_GAS_BOMB: CHOKING_GAS_BOMB_PERIODIC 71259 (Choking Gas Bomb Periodic Trigger) (L383)
- boss_professor_putricide / JustSummoned / NPC_CHOKING_GAS_BOMB: CHOKING_GAS_EXPLOSION_TRIGGER 71280 (Choking Gas Bomb Periodic Explosion Trigger) (L384)
- boss_professor_putricide / MovementInform / POINT_FESTERGUT: GASEOUS_BLIGHT_LARGE 69157 (Gaseous Blight) (L433)
- boss_professor_putricide / DoAction / ACTION_FESTERGUT_GAS: RELEASE_GAS_VISUAL 69125 (Gaseous Blight) (L480)
- boss_professor_putricide / ChangePhase: TEAR_GAS 71617 (Tear Gas) [if (!IsHeroic())] (L685)
- boss_professor_putricide / ChangePhase: UNSTABLE_EXPERIMENT 70351 (Unstable Experiment) [else of if (!IsHeroic())] (L691, L692)
- boss_professor_putricide / ChangePhase: OOZE_VARIABLE 74118 (Ooze Variable) [else of if (!IsHeroic()); if (Is25ManRaid())] (L710)
- boss_professor_putricide / ChangePhase: GAS_VARIABLE 74119 (Gas Variable) [else of if (!IsHeroic()); if (Is25ManRaid())] (L715)
- npc_volatile_ooze / CastMainSpell: VOLATILE_OOZE_ADHESIVE 70447 (Volatile Ooze Adhesive) (L847)
- npc_gas_cloud / CastMainSpell: GASEOUS_BLOAT 70672 (Gaseous Bloat) (L870)
- spell_putricide_unstable_experiment / HandleScript: GetCaster()->CastSpell(target, uint32(GetSpellInfo()->Effects[stage].CalcValue()), true, nullptr, nullptr, GetCaster()->GetGUID()); (L1019)
- spell_putricide_gaseous_bloat_aura / HandleProc: EXPUNGED_GAS 70701 (Expunged Gas) (L1081)
- spell_putricide_ooze_eruption_searcher / HandleDummy: OOZE_ERUPTION 70492 (Ooze Eruption) (L1173)
- spell_putricide_mutated_plague_aura / HandleTriggerSpell: GetTarget()->CastCustomSpell(triggerSpell, SPELLVALUE_BASE_POINT0, damage, GetTarget(), true, nullptr, aurEff, GetCasterGUID()); (L1201)
- spell_putricide_mutated_plague_aura / OnRemove: GetTarget()->CastCustomSpell(healSpell, SPELLVALUE_BASE_POINT0, healAmount, GetTarget(), TRIGGERED_FULL_MASK, nullptr, nullptr, GetCasterGUID()); (L1213)
- spell_putricide_unbound_plague / HandleScript: PLAGUE_SICKNESS 70953 (Plague Sickness) (L1270)
- spell_putricide_unbound_plague / HandleScript: UNBOUND_PLAGUE_PROTECTION 70955 (Unbound Plague Bounce Protection) (L1271)
- spell_putricide_unbound_plague / HandleScript: UNBOUND_PLAGUE_SEARCHER 70917 (Unbound Plague Search Periodic) (L1272)
- spell_putricide_choking_gas_bomb / HandleScript: GetCaster()->CastSpell(GetCaster(), spellId, true, nullptr, nullptr, GetCaster()->GetGUID()); (L1318)
- spell_putricide_mutation_init_aura / OnRemove: GetTarget()->CastSpell(GetTarget(), spellId, true); (L1410)
- spell_putricide_mutated_transformation / HandleSummon: ABOMINATION_VEHICLE_POWER_DRAIN 70385 (Abomination Vehicle Power Drain) (L1467)
- spell_putricide_mutated_transformation / HandleSummon: MUTATED_TRANSFORMATION_DAMAGE 70405 (Mutated Transformation) (L1468)
- spell_putricide_mutated_transformation / HandleSummon: MUTATED_TRANSFORMATION_NAME 72401 (Mutated Transformation Mirror Name) (L1469)
- spell_putricide_mutated_transformation / HandleSummon: caster->CastCustomSpell(VEHICLE_SPELL_RIDE_HARDCODED, SPELLVALUE_BASE_POINT0, 1, summon, TRIGGERED_FULL_MASK); (L1472)
- spell_putricide_ooze_tank_protection / HandleProc: actionTarget->CastSpell(nullptr, GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell, true, nullptr, aurEff); (L1599)

### Room and boundary

- boss_professor_putricide / CanAIAttack: return me->IsVisible() && target->GetPositionZ() > 388.0f && target->GetPositionZ() < 410.0f && target->GetPositionY() > 3157.1f && target->GetExac... (L285)

### Unit states set in the script (aura states, immunities, flags)

- boss_professor_putricide / Reset: me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE); (L259)
- boss_professor_putricide / JustSummoned / NPC_GAS_CLOUD: summon->ModifyAuraState(AURA_STATE_UNKNOWN22, true); (L372)
- boss_professor_putricide / JustSummoned / NPC_VOLATILE_OOZE: summon->ModifyAuraState(AURA_STATE_UNKNOWN19, true); (L378)

### Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values: the real grab runs wider by both units' object size. Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. `core` lines are every mention of the id under src/server/game (corrections, special cases).

#### ABOMINATION_VEHICLE_POWER_DRAIN 70385 Abomination Vehicle Power Drain
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 4:ALLOW_CAST_WHILE_CASTING
  - e1 APPLY_AURA, MOD_POWER_REGEN_PERCENT, value -100, tgt UNIT_CASTER, misc 3

#### BERSERK2 47008 Berserk
- school physical, cast 0 ms, duration 1800 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 900, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 150, tgt UNIT_CASTER
  - e3 APPLY_AURA, MOD_SCALE, value 25, tgt UNIT_CASTER

#### CHOKING_GAS_BOMB 71255 Choking Gas Bomb
- school physical, cast 0 ms
  - e1 SCRIPT_EFFECT, value 71273, tgt UNIT_CASTER
- script spell_putricide_choking_gas_bomb

#### CHOKING_GAS_BOMB_PERIODIC 71259 Choking Gas Bomb Periodic Trigger
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1 s, triggers 71278

#### CHOKING_GAS_EXPLOSION_TRIGGER 71280 Choking Gas Bomb Periodic Explosion Trigger
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 10 s, triggers 71279

#### CREATE_CONCOCTION 71621 Create Concoction
Ids: 10N 71621, 25N 72850, 10H 72851, 25H 72852
- school physical, cast 10N 4 s / 25N 4 s / 10H 30 s / 25H 30 s, range 50000 yd
- attributes 0:NO_IMMUNITIES, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 6:CAN_TARGET_UNTARGETABLE
  - e1 FORCE_CAST, tgt UNIT_NEARBY_ENTRY, triggers 71826
  - e2 FORCE_CAST, tgt UNIT_NEARBY_ENTRY, triggers 71827
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 38309 0 (Putricide - Green Bottle)
- conditions implicit target effect mask 2, else group 0: OBJECT_ENTRY_GUID 3 38308 0 (Putricide - Orange Bottle)
- core src/server/game/Spells/SpellInfoCorrections.cpp:2964 SpellMgr::LoadSpellInfoCorrections: `71621, // Create Concoction (Professor Putricide)`
- core src/server/game/Spells/SpellInfoCorrections.cpp:2965 SpellMgr::LoadSpellInfoCorrections: `72850,`
- core src/server/game/Spells/SpellInfoCorrections.cpp:2966 SpellMgr::LoadSpellInfoCorrections: `72851,`
- core src/server/game/Spells/SpellInfoCorrections.cpp:2967 SpellMgr::LoadSpellInfoCorrections: `72852,`

#### EXPUNGED_GAS 70701 Expunged Gas
- school nature/shadow, cast 0 ms, range 50000 yd
- attributes 3:ONLY_ON_PLAYER, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED
  - e1 SCHOOL_DAMAGE, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd
- core src/server/game/Spells/SpellInfoCorrections.cpp:2949 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx3 |= SPELL_ATTR3_ALWAYS_HIT;`

#### GASEOUS_BLIGHT_LARGE 69157 Gaseous Blight
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 4:ALLOW_CAST_WHILE_CASTING
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 2 s, triggers 69159
  - e2 FORCE_CAST, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd, triggers 69126
- conditions implicit target effect mask 2, else group 0: OBJECT_ENTRY_GUID 3 36659 0 (Festergut - Gaseous Blight)

#### GASEOUS_BLIGHT_MEDIUM 69162 Gaseous Blight
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 2 s, triggers 69161
  - e3 FORCE_CAST, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd, triggers 69152
- conditions implicit target effect mask 4, else group 0: OBJECT_ENTRY_GUID 3 36659 0 (Festergut - Gaseous Blight)

#### GASEOUS_BLIGHT_SMALL 69164 Gaseous Blight
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 2 s, triggers 69163
  - e3 FORCE_CAST, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd, triggers 69154
- conditions implicit target effect mask 4, else group 0: OBJECT_ENTRY_GUID 3 36659 0 (Festergut - Gaseous Blight)

#### GASEOUS_BLOAT 70672 Gaseous Bloat
Ids: 10N 70672, 25N 72455, 10H 72832, 25H 72833
- school nature/shadow, cast 3 s, duration until removed, range 50000 yd, stacks 10, proc mask 0x8 chance 100 charges 0
- attributes 1:IS_CHANNELED, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 5:ALLOW_ACTION_DURING_CHANNEL
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 10N 1219..1281 / 25N 1463..1537 / 10H 1463..1537 / 25H 1950..2050, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd, every 2 s
  - e2 APPLY_AURA, MOD_SCALE, value 10, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd
  - e3 FORCE_CAST, value 5000000, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd, triggers 70812
- spell_proc: SpellTypeMask 0, ProcFlags 0, Chance 0, Cooldown 0
- script spell_putricide_gaseous_bloat_aura, spell_putricide_ooze_channel
- core src/server/game/Spells/SpellInfoCorrections.cpp:2941 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Attributes |= SPELL_ATTR0_NO_IMMUNITIES; spellInfo->AttributesEx3 |= SPELL_ATTR3_ALWAYS_HIT;`

#### GASEOUS_BLOAT_PROC 70215 Gaseous Bloat
Ids: 10N 70215, 25N 72858, 10H 72859, 25H 72860
- school physical, cast 0 ms, duration until removed
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### GASEOUS_BLOAT_PROTECTION 70812 Gaseous Bloat Protection
- school physical, cast 0 ms, duration 15 s
- attributes 0:DO_NOT_LOG, 0:ALLOW_WHILE_SITTING, 1:NO_AURA_ICON, 3:ALWAYS_HIT, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### GAS_VARIABLE 74119 Gas Variable
Ids: 10N 70353, 25N 74119, 10H 70353, 25H 74119
- school physical, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING
  - e1 APPLY_AURA, MOD_DAMAGE_DONE_VERSUS_AURASTATE, value 10N 0 / 25N -100 / 10H 0 / 25H -100, tgt UNIT_CASTER, misc 19

#### GROW 70347 Grow
- school physical, cast 0 ms, duration until removed, stacks 50
- attributes 0:DO_NOT_LOG, 3:NOT_A_PROC
  - e1 APPLY_AURA, MOD_SCALE, value 20, tgt UNIT_CASTER

#### GROW_STACKER 70345 Grow Stacker
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 3:ALWAYS_HIT, 4:ALLOW_CAST_WHILE_CASTING
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, value 70347, tgt UNIT_CASTER, every 1.5 s, triggers 70347
- script spell_putricide_grow_stacker_aura

#### GUZZLE_POTIONS 71893 Guzzle Potions
Ids: 10N 71893, 25N 73120, 10H 73121, 25H 73122
- school physical, cast 10N 4 s / 25N 4 s / 10H 30 s / 25H 20 s, duration 8 s, range 50000 yd
- attributes 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 8 s, triggers 71704
  - e2 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 8 s, triggers 71603
- core src/server/game/Spells/SpellInfoCorrections.cpp:2968 SpellMgr::LoadSpellInfoCorrections: `71893, // Guzzle Potions (Professor Putricide)`
- core src/server/game/Spells/SpellInfoCorrections.cpp:2969 SpellMgr::LoadSpellInfoCorrections: `73120,`
- core src/server/game/Spells/SpellInfoCorrections.cpp:2970 SpellMgr::LoadSpellInfoCorrections: `73121,`
- core src/server/game/Spells/SpellInfoCorrections.cpp:2971 SpellMgr::LoadSpellInfoCorrections: `73122`

#### MALLEABLE_GOO 70852 Malleable Goo
- school nature/shadow, cast 0 ms, range 50000 yd, speed 6 yd/s
- attributes 0:DO_NOT_LOG, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 TRIGGER_MISSILE, tgt DEST_TARGET_ENEMY, triggers 70853

#### MALLEABLE_GOO_BALCONY 72296 Malleable Goo
- school nature/shadow, cast 0 ms, range 50000 yd, speed 12 yd/s
- attributes 0:DO_NOT_LOG, 2:IGNORE_LINE_OF_SIGHT
  - e1 TRIGGER_MISSILE, tgt DEST_TARGET_ANY, triggers 72297

#### MUTATED_PLAGUE 72451 Mutated Plague
Ids: 10N 72451, 25N 72463, 10H 72671, 25H 72672
- school nature/shadow, cast 0 ms, duration 180 s, range 50000 yd, stacks 50
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 1:ALLOW_WHILE_STEALTHED, 2:IGNORE_LINE_OF_SIGHT, 2:ALLOW_WHILE_INVISIBLE, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_ON_CHARMED_TARGETS, 6:ALLOW_WHILE_RIDING_VEHICLE, 6:CAN_TARGET_UNTARGETABLE, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, value 72745, tgt UNIT_TARGET_ENEMY, every 3 s, triggers 72454
- script spell_putricide_mutated_plague_aura

#### MUTATED_PLAGUE_CLEAR 72618 Mutated Plague Clear
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 4:ALLOW_CAST_WHILE_CASTING, 6:CAN_TARGET_UNTARGETABLE
  - e1 SCRIPT_EFFECT, value 72451, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd
- script spell_putricide_clear_aura_effect_value
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Mutated Plague Clear - target players)

#### MUTATED_TRANSFORMATION 70311 Mutated Transformation
- school nature/shadow, cast 0 ms, duration until removed, range 50000 yd, dispel DISEASE
- attributes 0:AURA_IS_DEBUFF, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 1:ALLOW_WHILE_STEALTHED, 1:EXCLUDE_CASTER, 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 SUMMON, value 1, tgt DEST_CASTER/DEST_DEST, summons 37672
  - e2 SEND_EVENT, value 1, tgt UNIT_CASTER, misc 22911
- script spell_putricide_mutated_transformation

#### MUTATED_TRANSFORMATION_DAMAGE 70405 Mutated Transformation
Ids: 10N 70405, 25N 72508, 10H 72509, 25H 72510
- school physical, cast 0 ms, duration until removed, range 50000 yd, dispel DISEASE
- attributes 0:AURA_IS_DEBUFF
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 2 s, triggers 70402
- script spell_putricide_mutated_transformation_dismiss_aura
- core src/server/game/Spells/Auras/SpellAuras.cpp:1786 Aura::HandleAuraSpecificMods: `triggeredSpellId = (!target->HasAura(70405) ? 63655 : 0);`

#### MUTATED_TRANSFORMATION_NAME 72401 Mutated Transformation Mirror Name
- school physical, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 1:ALLOW_WHILE_STEALTHED, 1:NO_AURA_ICON, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 6:ALLOW_WHILE_RIDING_VEHICLE, 6:CAN_TARGET_UNTARGETABLE
  - e1 APPLY_AURA, INITIALIZE_IMAGES, tgt UNIT_NEARBY_ENTRY
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 37672 0 (Putricide - Mutated Abomination)
- conditions implicit target effect mask 1, else group 1: OBJECT_ENTRY_GUID 3 38285 0 (Putricide - Mutated Abomination)

#### OOZE_ERUPTION 70492 Ooze Eruption
Ids: 10N 70492, 25N 72505, 10H 72624, 25H 72625
- school nature/shadow, cast 0 ms, range 50000 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT, 4:ALLOW_CAST_WHILE_CASTING
  - e1 SCHOOL_DAMAGE, value 10N 68250..71750 / 25N 165750..174250 / 10H 97500..102500 / 25H 243750..256250, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd
  - e2 KNOCK_BACK, value 175, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd, misc 150
- spell_custom_attr SHARE_DAMAGE

#### OOZE_ERUPTION_SEARCH_PERIODIC 70457 Ooze Eruption Search Periodic
Ids: 10N 70457, 25N 72861, 10H 72862, 25H 72863
- school physical, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 4:ALLOW_CAST_WHILE_CASTING
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1 s, triggers 70459

#### OOZE_TANK_PROTECTION 71770 Ooze Spell Tank Protection
- school physical, cast 0 ms, duration until removed, proc mask 0x4 chance 100 charges 0
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_CASTER, triggers 70530
  - e2 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_CASTER, triggers 70812
- spell_proc: SpellTypeMask 0, ProcFlags 0, Chance 0, Cooldown 3000
- script spell_putricide_ooze_tank_protection

#### OOZE_VARIABLE 74118 Ooze Variable
Ids: 10N 70352, 25N 74118, 10H 70352, 25H 74118
- school physical, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING
  - e1 APPLY_AURA, MOD_DAMAGE_DONE_VERSUS_AURASTATE, value 10N 0 / 25N -100 / 10H 0 / 25H -100, tgt UNIT_CASTER, misc 22

#### PLAGUE_SICKNESS 70953 Plague Sickness
Ids: 10N 70953, 25N 73117, 10H 70953, 25H 73117
- school physical, cast 0 ms, duration 60 s, range 50000 yd, stacks 20
- attributes 0:AURA_IS_DEBUFF, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 1:ALLOW_WHILE_STEALTHED, 2:IGNORE_LINE_OF_SIGHT, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 APPLY_AURA, MOD_MECHANIC_DAMAGE_TAKEN_PERCENT, value 250, tgt UNIT_CASTER, misc 22

#### RELEASE_GAS_VISUAL 69125 Gaseous Blight
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 6:CAN_TARGET_UNTARGETABLE
  - e1 FORCE_CAST, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd, triggers 71379
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 37013 0 (Festergut - Gaseous Blight Initial cast)

#### SHADOWS_FATE 71169 Shadow's Fate
- school physical, cast 0 ms, duration until removed, range 50000 yd, proc mask 0x1000000 chance 100 charges 0
- attributes 0:DO_NOT_LOG, 2:DO_NOT_REPORT_SPELL_FAILURE, 3:NOT_A_PROC, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALLOW_AURA_WHILE_DEAD, 4:ALLOW_CAST_WHILE_CASTING, 4:SUPPRESS_WEAPON_PROCS, 5:NOT_ON_PLAYER, 5:NOT_ON_PLAYER_CONTROLLED_NPC
  - e1 APPLY_AURA, DUMMY, tgt UNIT_TARGET_ENEMY
- script spell_item_shadows_fate
- core src/server/game/Spells/SpellInfoCorrections.cpp:2842 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx3 |= SPELL_ATTR3_DOT_STACKING_RULE;`

#### SLIME_PUDDLE_AURA 70343 Slime Puddle
- school physical, cast 0 ms, duration until removed
- attributes 1:NO_AURA_ICON, 5:ALWAYS_SHOW_GROUND_TEXTURE
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1 s, triggers 70346

#### SLIME_PUDDLE_TRIGGER 70341 Slime Puddle
- school physical, cast 0 ms, range 50000 yd, speed 12 yd/s
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 TRIGGER_MISSILE, tgt DEST_TARGET_ANY, triggers 70342

#### TEAR_GAS 71617 Tear Gas
- school physical, cast 2.5 s, range 50000 yd, speed 15 yd/s
- attributes 2:IGNORE_LINE_OF_SIGHT
  - e1 TRIGGER_MISSILE, tgt DEST_NEARBY_ENTRY, triggers 71615
  - e2 TRIGGER_SPELL, tgt UNIT_CASTER, triggers 71618
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 38317 0 (Putricide - Tear Gas)

#### TEAR_GAS_CANCEL 71620 Tear Gas Cancel
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 1:ALLOW_WHILE_STEALTHED, 1:NO_THREAT, 2:ALLOW_WHILE_INVISIBLE, 2:ALLOW_WHILE_NOT_SHAPESHIFTED, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 SCRIPT_EFFECT, value 71618, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 200 yd
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Putricide - Tear Gas Cancel)
- conditions implicit target effect mask 1, else group 1: OBJECT_ENTRY_GUID 3 37690 0 (Putricide - Tear Gas Cancel)
- conditions implicit target effect mask 1, else group 2: OBJECT_ENTRY_GUID 3 37562 0 (Putricide - Tear Gas Cancel)
- conditions implicit target effect mask 1, else group 3: OBJECT_ENTRY_GUID 3 37697 0 (Putricide - Tear Gas Cancel)
- conditions implicit target effect mask 1, else group 4: OBJECT_ENTRY_GUID 3 38159 0 (Putricide - Tear Gas Cancel)
- conditions implicit target effect mask 1, else group 5: OBJECT_ENTRY_GUID 3 37672 0 (Putricide - Tear Gas Cancel)
- conditions implicit target effect mask 1, else group 6: OBJECT_ENTRY_GUID 3 38285 0 (Putricide - Tear Gas Cancel)

#### TEAR_GAS_CREATURE 71618 Tear Gas
- school physical, cast 0 ms, duration 20 s
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 5:DO_NOT_DISPLAY_DURATION
  - e1 APPLY_AURA, MOD_STUN, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd
  - e2 APPLY_AURA, MOD_STUN, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd
  - e3 APPLY_AURA, MOD_STUN, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 37562 0 (Putricide - Tear Gas on Gas Cloud)
- conditions implicit target effect mask 2, else group 0: OBJECT_ENTRY_GUID 3 37697 0 (Putricide - Tear Gas on Volatile Ooze)
- conditions implicit target effect mask 4, else group 0: OBJECT_ENTRY_GUID 3 37690 0 (Putricide - Tear Gas on Slime Puddle)

#### TEAR_GAS_PERIODIC_TRIGGER 73170 Tear Gas Periodic Trigger
- school physical, cast 0 ms, duration 20 s, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 1:ALLOW_WHILE_STEALTHED, 1:NO_AURA_ICON, 2:ALLOW_WHILE_INVISIBLE, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 2 s, triggers 71618

#### UNBOUND_PLAGUE 70911 Unbound Plague
Ids: 10N 70911, 25N 72854, 10H 72855, 25H 72856
- school shadow, cast 0 ms, duration 60 s, range 45 yd
- attributes 0:NO_ACTIVE_DEFENSE, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:ALWAYS_HIT
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 10N 200 / 25N 200 / 10H 200 / 25H 800, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, every 1 s, mechanic INFECTED
- script spell_putricide_unbound_plague_dmg_aura
- core src/server/game/Spells/SpellInfoCorrections.cpp:2985 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);`

#### UNBOUND_PLAGUE_PROTECTION 70955 Unbound Plague Bounce Protection
- school physical, cast 0 ms, duration 5 s, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:AURA_IS_DEBUFF, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:ALLOW_WHILE_STEALTHED, 1:NO_REFLECTION, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### UNBOUND_PLAGUE_SEARCHER 70917 Unbound Plague Search Periodic
- school physical, cast 0 ms, duration 60 s, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:WEARER_CASTS_PROC_TRIGGER, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_AURA_ICON, 3:ONLY_ON_PLAYER, 4:ALLOW_CAST_WHILE_CASTING
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_TARGET_ENEMY, every 500 ms, triggers 70920

#### UNHOLY_INFUSION 71516 Shadow Infusion
- school nature/shadow, cast 4 s, duration 360 s, range 50 yd
- attributes 0:NO_IMMUNITIES, 0:NO_AURA_CANCEL, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:AURA_IS_BUFF
  - e1 APPLY_AURA, DUMMY, tgt UNIT_MASTER

#### UNHOLY_INFUSION_CREDIT 71518 Unholy Infusion Credit
- school physical, cast 0 ms
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 1:ALLOW_WHILE_STEALTHED, 2:IGNORE_LINE_OF_SIGHT, 2:ALLOW_WHILE_INVISIBLE, 2:ALLOW_WHILE_NOT_SHAPESHIFTED, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 4:ALLOW_CAST_WHILE_CASTING, 4:SUPPRESS_WEAPON_PROCS, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 QUEST_COMPLETE, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, misc 24749
- core src/server/game/Spells/SpellInfoCorrections.cpp:3003 SpellMgr::LoadSpellInfoCorrections: `71518, // Unholy Infusion Quest Credit (Professor Putricide)`

#### UNSTABLE_EXPERIMENT 70351 Unstable Experiment
Ids: 10N 70351, 25N 71966, 10H 71967, 25H 71968
- school shadow, cast 2.5 s
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCRIPT_EFFECT, value 71412, tgt UNIT_CASTER
- script spell_putricide_unstable_experiment

#### VOLATILE_OOZE_ADHESIVE 70447 Volatile Ooze Adhesive
Ids: 10N 70447, 25N 72836, 10H 72837, 25H 72838
- school nature/shadow, cast 3 s, duration until removed, range 50000 yd
- attributes 0:NO_IMMUNITIES, 1:IS_CHANNELED, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:ALWAYS_HIT, 5:ALLOW_ACTION_DURING_CHANNEL
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 10N 4388..4612 / 25N 6338..6662 / 10H 6338..6662 / 25H 7313..7687, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd, every 1 s
  - e2 FORCE_CAST, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, triggers 70530
  - e3 APPLY_AURA, MOD_ROOT, value 5000000, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd
- script spell_putricide_ooze_channel

#### VOLATILE_OOZE_PROTECTION 70530 Volatile Ooze Beam Protection
- school physical, cast 0 ms, duration 25 s
- attributes 0:DO_NOT_LOG, 0:ALLOW_WHILE_SITTING, 1:NO_AURA_ICON, 3:ALWAYS_HIT, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 APPLY_AREA_AURA_RAID, DUMMY, tgt UNIT_CASTER, r 6 yd
- core src/server/game/Spells/SpellInfoCorrections.cpp:2935 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].Effect = SPELL_EFFECT_APPLY_AURA; // blizzard typo, 65 instead of 6, aura itself is defined (dummy)`

#### 70360 Eat Ooze
From creature 37672 template spell.
Ids: 10N 70360, 25N 72527, 10H 70360, 25H 72527
- school physical, cast 0 ms, range 40 yd, max targets 2
- attributes 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT, 6:CAN_TARGET_UNTARGETABLE
  - e1 SCRIPT_EFFECT, value 70347, tgt DEST_CASTER/UNIT_DEST_AREA_ENTRY, r 15 yd
  - e2 ENERGIZE, value 4, tgt UNIT_CASTER, misc 3
- script spell_putricide_eat_ooze
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 37690 0 (Mutated Abomination - Eat Ooze target)

#### 70539 Regurgitated Ooze
From creature 37672 template spell.
Ids: 10N 70539, 25N 72457, 10H 72875, 25H 72876
- school nature/shadow, cast 0 ms, duration 20 s, range 50 yd, speed 20 yd/s
- attributes 0:NO_IMMUNITIES, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT
  - e1 APPLY_AURA, MOD_DECREASE_SPEED, value -50, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, PERIODIC_DAMAGE, value 10N 6338..6662 / 25N 8288..8712 / 10H 8288..8712 / 25H 9263..9737, tgt UNIT_TARGET_ENEMY, every 2 s
- script spell_putricide_regurgitated_ooze

#### 70542 Mutated Slash
From creature 37672 template spell.
- school physical, cast 0 ms, duration 20 s, range 5 yd, stacks 5
- attributes 1:INITIATE_COMBAT, 2:IGNORE_LINE_OF_SIGHT
  - e1 WEAPON_PERCENT_DAMAGE, value 100, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, MOD_RESISTANCE_PCT, value -4, tgt UNIT_TARGET_ENEMY, misc 1

#### 71278 Choking Gas
From 71259 effect 1 trigger.
Ids: 10N 71278, 25N 72460, 10H 72619, 25H 72620
- school shadow, cast 0 ms, duration 10N 15 s / 25N 15 s / 10H 20 s / 25H 20 s, range 50000 yd
- attributes 0:AURA_IS_DEBUFF, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 4:DO_NOT_LOG_CASTER, 6:CAN_ASSIST_IMMUNE_PC
  - e1 SCHOOL_DAMAGE, value 10N 5363..5637 / 25N 6338..6662 / 10H 6338..6662 / 25H 6825..7175, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 3 yd
  - e2 APPLY_AURA, MOD_HIT_CHANCE, value 10N -75 / 25N -75 / 10H -100 / 25H -100, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 3 yd
- conditions implicit target effect mask 3, else group 0: NOT AURA 46598 1 0 (Choking Gas Bomb)
- conditions implicit target effect mask 3, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Choking Gas Bomb)
- conditions implicit target effect mask 3, else group 1: OBJECT_ENTRY_GUID 3 37672 0 (Choking Gas Bomb)
- conditions implicit target effect mask 3, else group 2: OBJECT_ENTRY_GUID 3 38285 0 (Choking Gas Bomb)

#### 71279 Choking Gas Explosion
From 71280 effect 1 trigger.
Ids: 10N 71279, 25N 72459, 10H 72621, 25H 72622
- school shadow, cast 0 ms, duration 20 s, range 50000 yd
- attributes 0:AURA_IS_DEBUFF, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 4:DO_NOT_LOG_CASTER, 6:CAN_ASSIST_IMMUNE_PC
  - e1 SCHOOL_DAMAGE, value 10N 15600..16400 / 25N 19500..20500 / 10H 19500..20500 / 25H 29250..30750, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 10 yd
  - e2 APPLY_AURA, MOD_HIT_CHANCE, value 10N -75 / 25N -75 / 10H -100 / 25H -100, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 10 yd
  - e3 KNOCK_BACK, value 150, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 10 yd, misc 100
- conditions implicit target effect mask 7, else group 0: NOT AURA 46598 1 0 (Choking Gas Bomb)
- conditions implicit target effect mask 7, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Choking Gas Bomb)
- conditions implicit target effect mask 7, else group 1: OBJECT_ENTRY_GUID 3 37672 0 (Choking Gas Bomb)
- conditions implicit target effect mask 7, else group 2: OBJECT_ENTRY_GUID 3 38285 0 (Choking Gas Bomb)

#### 71826 Green Bottle
From 71621 effect 1 trigger.
- school physical, cast 0 ms, duration 5 s
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 5 s, triggers 70158, misc 37530

#### 71827 Orange Bottle
From 71621 effect 2 trigger.
- school physical, cast 0 ms, duration 4 s
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 4 s, triggers 70160, misc 37535

#### 69159 Gaseous Blight
From 69157 effect 1 trigger.
Ids: 10N 69159, 25N 70135, 10H 70136, 25H 70137
- school shadow, cast 0 ms, range 50000 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER, 7:DONT_CAUSE_SPELL_PUSHBACK
  - e1 SCHOOL_DAMAGE, value 10N 3900..4100 / 25N 4388..4612 / 10H 5363..5637 / 25H 6338..6662, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd
- script spell_festergut_gaseous_blight

#### 69126 Gaseous Blight
From 69157 effect 2 trigger.
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### 69161 Gaseous Blight
From 69162 effect 1 trigger.
Ids: 10N 69161, 25N 70138, 10H 70139, 25H 70140
- school shadow, cast 0 ms, range 50000 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER, 7:DONT_CAUSE_SPELL_PUSHBACK
  - e1 SCHOOL_DAMAGE, value 10N 1950..2050 / 25N 2925..3075 / 10H 3413..3587 / 25H 4388..4612, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd
- script spell_festergut_gaseous_blight

#### 69152 Gaseous Blight
From 69162 effect 3 trigger.
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### 69163 Gaseous Blight
From 69164 effect 1 trigger.
Ids: 10N 69163, 25N 70468, 10H 70469, 25H 70470
- school shadow, cast 0 ms, range 50000 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER, 7:DONT_CAUSE_SPELL_PUSHBACK
  - e1 SCHOOL_DAMAGE, value 10N 975..1025 / 25N 1463..1537 / 10H 1463..1537 / 25H 2438..2562, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd
- script spell_festergut_gaseous_blight

#### 69154 Gaseous Blight
From 69164 effect 3 trigger.
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### 71704 Create Concoction
From 71893 effect 1 trigger.
- school physical, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 6:CAN_TARGET_UNTARGETABLE
  - e1 FORCE_CAST, tgt UNIT_NEARBY_ENTRY, triggers 71702
  - e2 FORCE_CAST, tgt UNIT_NEARBY_ENTRY, triggers 71703
  - e3 APPLY_AURA, TRANSFORM, tgt UNIT_CASTER, misc 38216
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 38309 0 (Putricide - Green Bottle)
- conditions implicit target effect mask 2, else group 0: OBJECT_ENTRY_GUID 3 38308 0 (Putricide - Orange Bottle)

#### 71603 Mutated Strength
From 71893 effect 2 trigger.
Ids: 10N 71603, 25N 72461, 10H 71603, 25H 72461
- school physical, cast 0 ms, duration until removed
- attributes 2:IGNORE_LINE_OF_SIGHT, 3:ALLOW_AURA_WHILE_DEAD, 4:ALLOW_CAST_WHILE_CASTING
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 50, tgt UNIT_CASTER, misc 1
  - e2 APPLY_AURA, MOD_ATTACKSPEED, value 50, tgt UNIT_CASTER
  - e3 APPLY_AURA, LINKED, tgt UNIT_CASTER, triggers 71604

#### 70853 Malleable Goo
From 70852 effect 1 trigger.
Ids: 10N 70853, 25N 72458, 10H 72873, 25H 72874
- school nature/shadow, cast 0 ms, duration 10N 15 s / 25N 15 s / 10H 20 s / 25H 20 s, range 50000 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 14625..15375 / 25N 19500..20500 / 10H 19500..20500 / 25H 23400..24600, tgt DEST_DEST/UNIT_DEST_AREA_ENEMY, r 5 yd
  - e2 APPLY_AURA, MOD_SPEED_SLOW_ALL, value 10N -200 / 25N -200 / 10H -250 / 25H -250, tgt DEST_DEST/UNIT_DEST_AREA_ENEMY, r 5 yd

#### 72297 Malleable Goo
From 72296 effect 1 trigger.
Ids: 10N 72297, 25N 72548, 10H 72549, 25H 72550
- school nature/shadow, cast 0 ms, duration 20 s, range 50000 yd
- attributes 0:AURA_IS_DEBUFF, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 6:CAN_ASSIST_IMMUNE_PC
  - e1 SCHOOL_DAMAGE, value 10N 9750..10250 / 25N 14625..15375 / 10H 14625..15375 / 25H 14625..15375, tgt DEST_DEST/UNIT_DEST_AREA_ENTRY, r 5 yd
  - e2 APPLY_AURA, MOD_SPEED_SLOW_ALL, value -250, tgt DEST_DEST/UNIT_DEST_AREA_ENTRY, r 5 yd

#### 72454 Mutated Plague
From 72451 effect 1 trigger.
Ids: 10N 72454, 25N 72464, 10H 72506, 25H 72507
- school shadow, cast 0 ms, range 50000 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:EXCLUDE_CASTER, 2:IGNORE_LINE_OF_SIGHT, 2:CANT_CRIT, 3:ONLY_ON_PLAYER, 3:IGNORE_CASTER_MODIFIERS, 6:IGNORE_CASTER_DAMAGE_MODIFIERS, 7:DONT_CAUSE_SPELL_PUSHBACK, 7:TREAT_AS_NPC_AOE
  - e1 SCHOOL_DAMAGE, value 10N 75 / 25N 120 / 10H 75 / 25H 250, tgt SRC_CASTER/UNIT_SRC_AREA_ALLY
- core src/server/game/Spells/SpellInfoCorrections.cpp:2978 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx4 |= SPELL_ATTR4_NO_CAST_LOG; spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd`

#### 70402 Mutated Transformation
From 70405 effect 1 trigger.
Ids: 10N 70402, 25N 72511, 10H 72512, 25H 72513
- school nature/shadow, cast 0 ms, range 50000 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:EXCLUDE_CASTER, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:IGNORE_CASTER_MODIFIERS, 6:IGNORE_CASTER_DAMAGE_MODIFIERS, 7:DONT_CAUSE_SPELL_PUSHBACK, 7:TREAT_AS_NPC_AOE
  - e1 SCHOOL_DAMAGE, value 10N 1950..2050 / 25N 2925..3075 / 10H 2925..3075 / 25H 4388..4612, tgt SRC_CASTER/UNIT_SRC_AREA_ALLY, r 50000 yd
- script spell_putricide_mutated_transformation_dmg
- core src/server/game/Spells/SpellInfoCorrections.cpp:2991 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;`

#### 70459 Ooze Eruption Search Effect
From 70457 effect 1 trigger.
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 4:ALLOW_CAST_WHILE_CASTING
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 5 yd
- script spell_putricide_ooze_eruption_searcher

#### 71379 Gaseous Blight Spigot Visual
From 69125 effect 1 trigger.
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG
  - e1 DUMMY, tgt UNIT_CASTER

#### 70346 Slime Puddle
From 70343 effect 1 trigger.
Ids: 10N 70346, 25N 72456, 10H 72868, 25H 72869
- school nature/shadow, cast 0 ms, duration 2 s, range 50000 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 6:NO_AURA_LOG
  - e1 SCHOOL_DAMAGE, value 10N 4388..4612 / 25N 5363..5637 / 10H 5363..5637 / 25H 6825..7175, tgt DEST_CASTER/UNIT_DEST_AREA_ENEMY, r 100 yd
  - e2 APPLY_AURA, DUMMY, tgt DEST_CASTER/UNIT_DEST_AREA_ENTRY, r 100 yd
- script spell_putricide_slime_puddle
- conditions implicit target effect mask 2, else group 0: OBJECT_ENTRY_GUID 3 37672 0 (Slime Puddle - target Mutated Abomination)
- conditions implicit target effect mask 2, else group 0: OBJECT_ENTRY_GUID 3 38285 0 (Slime Puddle - target Mutated Abomination)

#### 70342 Slime Puddle
From 70341 effect 1 trigger.
- school nature/shadow, cast 0 ms, duration until removed, range 50000 yd
- attributes 2:IGNORE_LINE_OF_SIGHT
  - e1 SUMMON, tgt DEST_DEST, summons 37690
- script spell_putricide_slime_puddle_spawn

#### 71615 Tear Gas
From 71617 effect 1 trigger.
- school physical, cast 0 ms, duration 20 s
- attributes 0:NO_IMMUNITIES, 0:NO_AURA_CANCEL, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT, 5:DO_NOT_DISPLAY_DURATION, 6:CAN_TARGET_UNTARGETABLE
  - e1 APPLY_AURA, MOD_STUN, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd
  - e2 APPLY_AURA, MOD_DAMAGE_PERCENT_TAKEN, value -99, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd, misc 127
  - e3 APPLY_AURA, MOD_STUN, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY
- script spell_putricide_tear_gas_effect
- conditions implicit target effect mask 4, else group 0: OBJECT_ENTRY_GUID 3 37690 0 (Putricide - Tear Gas on Slime Puddle)

#### 70920 Unbound Plague Search Effect
From 70917 effect 1 trigger.
- school physical, cast 0 ms, range 50000 yd, max targets 1
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:EXCLUDE_CASTER, 3:ONLY_ON_PLAYER, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 4:ALLOW_CAST_WHILE_CASTING
  - e1 SCRIPT_EFFECT, tgt SRC_CASTER/UNIT_SRC_AREA_ALLY, r 3 yd
- script spell_putricide_unbound_plague

#### 70158 Green Bottle
From 71826 effect 1 trigger.
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, TRANSFORM, tgt UNIT_CASTER, misc 37530

#### 70160 Orange Bottle
From 71827 effect 1 trigger.
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, TRANSFORM, tgt UNIT_CASTER, misc 37535

#### 71702 Green Bottle
From 71704 effect 1 trigger.
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, MOD_SCALE, value 50, tgt UNIT_CASTER, misc 37530

#### 71703 Orange Bottle
From 71704 effect 2 trigger.
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, MOD_SCALE, value 50, tgt UNIT_CASTER, misc 37535

#### 71604 Mutated Strength
From 71603 effect 3 trigger.
Ids: 10N 71604, 25N 72673, 10H 72674, 25H 72675
- school physical, cast 0 ms, duration until removed, proc mask 0x4 chance 100 charges 0
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:ALLOW_AURA_WHILE_DEAD, 4:ALLOW_CAST_WHILE_CASTING
  - e1 APPLY_AURA, TRANSFORM, tgt UNIT_CASTER, misc 38216
  - e2 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_CASTER, triggers 72451
- spell_proc: SpellTypeMask 0, ProcFlags 0, Chance 100, Cooldown 10000

### Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 37562 | Gas Cloud | 10N | 395,290 | 2.50 | 8.05 | 2 s | 1 | - | - | npc_gas_cloud |
| 38602 | Gas Cloud | 25N | 1,581,160 | 2.50 | 8.05 | 2 s | 1 | - | - | - |
| 38760 | Gas Cloud | 10H | 451,760 | 2.50 | 8.05 | 2 s | 1 | - | - | - |
| 38761 | Gas Cloud | 25H | 1,976,450 | 2.50 | 8.05 | 2 s | 1 | - | - | - |
| 37672 | Mutated Abomination | 10N | 630,000 | 5.00 | 15.96 | 2 s | 17 | - | - | npc_putricide_mutated_abomination |
| 38605 | Mutated Abomination | 25N | 945,000 | 5.00 | 15.96 | 2 s | 7.5 | - | - | - |
| 38786 | Mutated Abomination | 10H | 441,000 | 5.00 | 15.96 | 2 s | 23 | - | - | - |
| 38787 | Mutated Abomination | 25H | 441,000 | 5.00 | 15.96 | 2 s | 7.5 | - | - | - |
| 37690 | Growing Ooze Puddle | 10N | 27,890 | 2.50 | 8.00 | 2 s | 1 | NOT_SELECTABLE | - | - |
| 37697 | Volatile Ooze | 10N | 395,290 | 5.00 | 9.00 | 2 s | 1 | - | - | npc_volatile_ooze |
| 38604 | Volatile Ooze | 25N | 1,581,160 | 5.00 | 9.00 | 2 s | 1 | - | - | - |
| 38758 | Volatile Ooze | 10H | 451,760 | 5.00 | 9.00 | 2 s | 1 | - | - | - |
| 38759 | Volatile Ooze | 25H | 1,976,450 | 5.00 | 9.00 | 2 s | 1 | - | - | - |
| 37824 | Abomination Wing Mad Scientist Stalker | 10N | 27,890 | 2.50 | 8.00 | 2 s | 1 | NOT_SELECTABLE | Flight 1 | - |
| 38159 | Choking Gas Bomb | 10N | 27,890 | 2.50 | 8.00 | 2 s | 1 | NOT_SELECTABLE | Flight 1 | - |
| 38285 | Mutated Abomination | 10N | 630,000 | 5.00 | 15.96 | 2 s | 7.5 | - | - | npc_putricide_mutated_abomination |
| 38788 | Mutated Abomination | 25N | 945,000 | 5.00 | 15.96 | 2 s | 30 | - | - | - |
| 38789 | Mutated Abomination | 10H | 441,000 | 5.00 | 15.96 | 2 s | 7.5 | - | - | - |
| 38790 | Mutated Abomination | 25H | 441,000 | 5.00 | 15.96 | 2 s | 42 | - | - | - |
| 38317 | Tear Gas Target Stalker | 10N | 27,890 | 2.50 | 8.00 | 2 s | 1 | NOT_SELECTABLE | Flight 1 | - |

Immunities (`creature_immunities`):

- Gas Cloud 37562, Gas Cloud 38602, Gas Cloud 38760, Gas Cloud 38761, Volatile Ooze 37697, Volatile Ooze 38604, Volatile Ooze 38758, Volatile Ooze 38759: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,INTERRUPT,DAZE,SAPPED; effects KNOCK_BACK,ATTACK_ME,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST; auras MOD_TAUNT

## Measured: professor-putricide

A trace cannot show creature auras, add deaths, or the target of an untargeted triggered instant (docs/systems/observability.md, What a trace cannot tell you). Hit radii are centre to centre from the snapshot before the hit, so they run up to a snapshot's movement wide.

### 25N: 10 pulls, length p50 7:41 (max 9:59)

#### Hostile hits on the raid

Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when half the hits land within 2 yd of its edge: distance past the recorded radius.

| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |
|---|---|---|---|---|---|---|---|---|
| Mutated Transformation 72511 | Mutated Abomination 38285 | 4497.3 | 0:22 | 2.0 s/2.0 s/2.1 s | 23/24 | 2,859/2,963 | 24.5/47.9 / 0.0 | - |
| Mutated Slime 72456 | Growing Ooze Puddle 37690 | 287.9 | 0:11 | 0.5 s/1.0 s/12.2 s | 1/13 | 5,223/5,436 | 7.6/24.5 / 10.9 | - |
| Ooze Eruption 72505 | Volatile Ooze 37697 | 202.2 | 0:44 | 4.1 s/8.0 s/77.0 s | 14/24 | 6,265/12,082 | 4.2/8.2 / 10.9 | - |
| Gaseous Bloat 72455 | Gas Cloud 37562 | 56.0 | 1:23 | 2.0 s/2.0 s/6.4 s | 1/2 | 8,347/12,841 | - | - |
| Volatile Ooze Adhesive 72836 | Volatile Ooze 37697 | 55.0 | 0:49 | 1.0 s/1.0 s/9.9 s | 1/1 | 6,215/6,429 | - | - |
| Choking Gas 72460 | Choking Gas Bomb 38159 | 13.5 | 3:12 | 0.9 s/4.1 s/76.9 s | 1/12 | 6,179/6,406 | 3.0/3.0 / 3.0 | - |
| Choking Gas Explosion 72459 | Choking Gas Bomb 38159 | 8.7 | 3:57 | 34.9 s/73.4 s/229.1 s | 1/13 | 18,477/19,757 | 7.8/9.5 / 7.8 | - |
| Malleable Goo 72458 | Professor Putricide 36678 | 4.2 | 4:18 | 24.1 s/63.8 s/190.1 s | 1/13 | 18,572/19,712 | 33.4/44.5 / 4.6 | - |
| Expunged Gas 70701 | Gas Cloud 37562 | 3.8 | 6:45 | -/-/- | 14/18 | 51,646/79,438 | 14.6/61.5 / 38.6 | - |

#### Hostile casts

| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |
|---|---|---|---|---|
| Ooze Eruption Search Effect 70459 | Volatile Ooze 37697 | 157.7 | 0:40 | 0.9 s/1.0 s/1.1 s |
| Slime Puddle 70341 | Professor Putricide 36678 | 24.8 | 0:10 | 0.0 s/0.0 s/36.4 s |
| Slime Puddle 70342 | Professor Putricide 36678 | 24.7 | 0:10 | 0.1 s/3.8 s/36.5 s |
| Volatile Ooze Adhesive 72836 | Volatile Ooze 37697 | 23.0 | 0:40 | 4.0 s/7.9 s/57.2 s |
| Malleable Goo 70852 | Professor Putricide 36678 | 22.7 | 2:11 | 0.0 s/0.0 s/29.3 s |
| Malleable Goo 72458 | Professor Putricide 36678 | 22.7 | 2:15 | 0.1 s/7.8 s/29.2 s |
| Ooze Eruption 72505 | Volatile Ooze 37697 | 14.6 | 0:44 | 4.1 s/8.0 s/77.0 s |
| Tear Gas 71618 | Professor Putricide 36678 | 12.9 | 1:47 | 2.0 s/2.0 s/2.1 s |
| Gaseous Bloat 72455 | Gas Cloud 37562 | 12.5 | 1:18 | 6.1 s/22.0 s/75.3 s |
| Unstable Experiment 71966 | Professor Putricide 36678 | 10.8 | 0:32 | 35.7 s/37.9 s/59.0 s |
| Choking Gas Bomb 71255 | Professor Putricide 36678 | 9.4 | 2:20 | 35.6 s/37.7 s/39.8 s |
| Choking Gas Bomb Summon (West) 71276 | Professor Putricide 36678 | 6.6 | 2:20 | 35.9 s/37.8 s/77.1 s |
| Choking Gas Bomb Summon (Dest) 71273 | Professor Putricide 36678 | 6.3 | 2:24 | 36.0 s/39.1 s/99.3 s |
| Choking Gas Bomb Summon (East) 71275 | Professor Putricide 36678 | 5.9 | 2:59 | 35.6 s/38.9 s/113.2 s |
| Green Ooze Summon 71412 | Professor Putricide 36678 | 5.7 | 0:34 | 73.2 s/76.2 s/100.9 s |
| Ooze Eruption Search Periodic 72861 | Volatile Ooze 37697 | 5.7 | 0:39 | 73.1 s/76.2 s/100.9 s |
| Orange Ooze Summon 71415 | Professor Putricide 36678 | 5.1 | 1:12 | 73.8 s/75.6 s/99.8 s |
| Gaseous Bloat 72858 | Gas Cloud 37562 | 5.1 | 1:17 | 73.8 s/75.6 s/99.9 s |

#### Units that appear

Waves: first sightings within 3 s. Distance from the boss at first sight.

| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |
|---|---|---|---|---|---|---|
| Growing Ooze Puddle 37690 | 24.7 | 0:10 | 35.3 s | 2 | 23.5/45.7 | 36,257 |
| Volatile Ooze 37697 | 5.7 | 0:40 | 76.3 s | 1 | 29.3/50.7 | 2,114,112 |
| Gas Cloud 37562 | 5.1 | 1:17 | 75.7 s | 1 | 30.5/50.3 | 2,114,112 |
| Choking Gas Bomb 38159 | 18.7 | 2:20 | 37.8 s | 2 | 26.3/49.5 | 36,257 |

#### Speeds while moving (yd/s)

| Unit | Samples | p50 | p90 | max |
|---|---|---|---|---|
| Mutated Abomination 38285 | 4125 | 15.98 | 16.22 | 21.30 |
| Professor Putricide 36678 | 3212 | 11.97 | 12.34 | 15.69 |
| Volatile Ooze 37697 | 2174 | 4.51 | 8.94 | 10.41 |
| Gas Cloud 37562 | 4635 | 4.03 | 7.91 | 8.52 |

#### Melee on the raid

| Unit | Swings/pull | Swing p50/p90 | Interval p50 |
|---|---|---|---|
| Professor Putricide 36678 (boss) | 148.1 | 17,989/23,422 | 1.88 s |
| Volatile Ooze 37697 | 7.7 | 111/160 | - |
| Gas Cloud 37562 | 0.3 | 113/117 | - |

Traces: 631_22_professor-putricide_1797198794.ndjson, 631_17_professor-putricide_1797198784.ndjson, 631_6_professor-putricide_1797198763.ndjson, 631_4_professor-putricide_1797198804.ndjson, 631_16_professor-putricide_1797198784.ndjson, 631_23_professor-putricide_1797198793.ndjson, 631_21_professor-putricide_1797198794.ndjson, 631_7_professor-putricide_1797198797.ndjson, 631_28_professor-putricide_1797198827.ndjson, 631_8_professor-putricide_1797198771.ndjson

### 25H: 10 pulls, length p50 7:28 (max 9:46)

#### Hostile hits on the raid

Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when half the hits land within 2 yd of its edge: distance past the recorded radius.

| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |
|---|---|---|---|---|---|---|---|---|
| Mutated Transformation 72513 | Mutated Abomination 38285 | 4468.1 | 0:22 | 2.0 s/2.0 s/2.1 s | 23/24 | 4,300/4,447 | 23.7/44.7 / 0.0 | - |
| Ooze Eruption 72625 | Volatile Ooze 37697 | 230.6 | 0:45 | 4.1 s/8.0 s/65.0 s | 13/23 | 10,676/18,138 | 4.0/7.9 / 11.3 | - |
| Slime Puddle 72869 | Growing Ooze Puddle 37690 | 226.8 | 0:12 | 0.5 s/1.0 s/15.0 s | 1/13 | 6,657/6,915 | 9.7/24.4 / 12.5 | - |
| Unbound Plague 72856 | Professor Putricide 36678 | 205.2 | 0:21 | 1.0 s/1.0 s/1.5 s | 1/1 | 2,367/7,226 | - | - |
| Gaseous Bloat 72833 | Gas Cloud 37562 | 68.9 | 1:22 | 2.0 s/2.0 s/6.9 s | 1/1 | 11,436/17,121 | - | - |
| Volatile Ooze Adhesive 72838 | Volatile Ooze 37697 | 67.2 | 0:48 | 1.0 s/1.0 s/6.2 s | 1/1 | 7,167/7,416 | - | - |
| Choking Gas 72620 | Choking Gas Bomb 38159 | 9.1 | 2:48 | 0.9 s/33.3 s/108.5 s | 1/10 | 6,687/6,908 | 1.9/4.1 / 1.7 | - |
| Choking Gas Explosion 72622 | Choking Gas Bomb 38159 | 8.7 | 4:05 | 0.5 s/76.5 s/194.3 s | 4/12 | 27,758/29,553 | 7.0/9.9 / 7.0 | - |
| Malleable Goo 72874 | Professor Putricide 36678 | 6.4 | 4:18 | 25.4 s/82.9 s/159.8 s | 1/10 | 22,775/23,796 | 21.0/38.0 / 4.7 | - |
| Expunged Gas 70701 | Gas Cloud 37562 | 2.9 | 7:59 | 15.1 s/15.1 s/15.1 s | 1/12 | 45,687/76,408 | 19.5/53.2 / 24.3 | - |

#### Hostile casts

| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |
|---|---|---|---|---|
| Ooze Eruption Search Effect 70459 | Volatile Ooze 37697 | 182.1 | 0:39 | 0.9 s/1.0 s/1.1 s |
| Malleable Goo 70852 | Professor Putricide 36678 | 33.4 | 2:30 | 0.0 s/0.0 s/28.7 s |
| Malleable Goo 72874 | Professor Putricide 36678 | 33.3 | 2:34 | 0.1 s/1.3 s/27.1 s |
| Volatile Ooze Adhesive 72838 | Volatile Ooze 37697 | 27.5 | 0:39 | 4.7 s/8.0 s/50.4 s |
| Unbound Plague Search Periodic 70917 | Professor Putricide 36678 | 27.1 | 0:20 | 1.0 s/9.5 s/38.5 s |
| Slime Puddle 70341 | Professor Putricide 36678 | 24.1 | 0:09 | 0.0 s/0.0 s/35.6 s |
| Slime Puddle 70342 | Professor Putricide 36678 | 24.1 | 0:10 | 0.1 s/3.9 s/36.1 s |
| Ooze Eruption 72625 | Volatile Ooze 37697 | 18.4 | 0:45 | 4.1 s/8.0 s/65.0 s |
| Gaseous Bloat 72833 | Gas Cloud 37562 | 14.4 | 1:17 | 6.5 s/23.5 s/72.8 s |
| Unstable Experiment 71968 | Professor Putricide 36678 | 13.3 | 0:31 | 17.2 s/37.4 s/39.8 s |
| Choking Gas Bomb 71255 | Professor Putricide 36678 | 9.1 | 2:40 | 35.7 s/37.7 s/39.4 s |
| Choking Gas Bomb Summon (Dest) 71273 | Professor Putricide 36678 | 6.8 | 2:41 | 35.6 s/38.4 s/110.5 s |
| Green Ooze Summon 71412 | Professor Putricide 36678 | 6.7 | 0:33 | 59.1 s/72.9 s/76.8 s |
| Ooze Eruption Search Periodic 72863 | Volatile Ooze 37697 | 6.7 | 0:38 | 59.0 s/73.0 s/76.8 s |
| Orange Ooze Summon 71415 | Professor Putricide 36678 | 6.6 | 1:11 | 26.7 s/74.9 s/96.0 s |
| Gaseous Bloat 72860 | Gas Cloud 37562 | 6.5 | 1:16 | 26.7 s/74.9 s/96.0 s |
| Choking Gas Bomb Summon (East) 71275 | Professor Putricide 36678 | 6.3 | 2:40 | 35.8 s/38.9 s/77.9 s |
| Choking Gas Bomb Summon (West) 71276 | Professor Putricide 36678 | 5.1 | 3:14 | 36.2 s/38.9 s/78.0 s |

#### Units that appear

Waves: first sightings within 3 s. Distance from the boss at first sight.

| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |
|---|---|---|---|---|---|---|
| Growing Ooze Puddle 37690 | 24.1 | 0:11 | 35.1 s | 2 | 20.5/44.4 | 36,257 |
| Volatile Ooze 37697 | 6.7 | 0:39 | 73.0 s | 1 | 26.9/48.5 | 2,642,640 |
| Gas Cloud 37562 | 6.5 | 1:16 | 74.9 s | 1 | 29.6/49.8 | 2,642,640 |
| Choking Gas Bomb 38159 | 18.2 | 2:41 | 37.8 s | 2 | 14.3/40.1 | 36,257 |

#### Speeds while moving (yd/s)

| Unit | Samples | p50 | p90 | max |
|---|---|---|---|---|
| Mutated Abomination 38285 | 3859 | 15.98 | 16.24 | 21.09 |
| Professor Putricide 36678 | 3022 | 11.96 | 12.34 | 15.55 |
| Volatile Ooze 37697 | 2656 | 4.52 | 9.00 | 9.41 |
| Gas Cloud 37562 | 5768 | 4.03 | 7.97 | 9.08 |

#### Melee on the raid

| Unit | Swings/pull | Swing p50/p90 | Interval p50 |
|---|---|---|---|
| Professor Putricide 36678 (boss) | 142.7 | 23,540/28,735 | 1.88 s |
| Volatile Ooze 37697 | 8.9 | 111/158 | - |
| Gas Cloud 37562 | 0.6 | 72/184 | - |

Traces: 631_59_professor-putricide_1797198855.ndjson, 631_51_professor-putricide_1797198846.ndjson, 631_32_professor-putricide_1797198815.ndjson, 631_55_professor-putricide_1797198854.ndjson, 631_42_professor-putricide_1797198825.ndjson, 631_58_professor-putricide_1797198856.ndjson, 631_38_professor-putricide_1797198828.ndjson, 631_45_professor-putricide_1797198860.ndjson, 631_33_professor-putricide_1797198815.ndjson, 631_35_professor-putricide_1797198815.ndjson
