# Blood Prince Council: fight-model facts

Generated 2026-12-15 by `tools/botobs/fightmodel.py`: `static` on
`boss_blood_prince_council.cpp` with that day's world DB and server DBCs;
`measure` on the 10 newest 25N and 25H traces of window 156 (build `50b75b0cb`).
Regenerate: `fightmodel.py static <script> --out <file>`, `fightmodel.py measure
--boss blood-prince-council --diff 1 --diff 3`.

## Gaps

Checked against the State in [the polish log](../polish/blood-prince-council.md)
and [the raid doc](../../../raids/icecrown-citadel/blood-prince-council.md); a
fact either already holds is left out. Contradictions were settled from the core
source. Paired figures `a / b` are 25N / 25H.

**Contradicts**

1. Glittering Sparks does not mostly hit Taldaram's tank (raid doc, Duties,
   Glittering Sparks: "no Mass Dispel: the cone mostly hits Taldaram's tank").
   Taldaram casts 71807 on himself (`boss_blood_prince_council.cpp` 697-699,
   1513-1516; Spells: GLITTERING_SPARKS 71806 e1), and its DoT and slow land on
   every enemy within 90 yd in a 104° cone ahead of him, 60° at 10N
   (71807/72796-72798 e2-e3, resolved with `--spell 71807`). Measured: victims
   p50 2, max 16 / 19 a hit group, farthest hit p90 36.2 / 43.6 yd (Hostile
   hits, Glittering Sparks). Scratch scan, carriers within 2.5 s of each 71806
   cast: 109 / 137 casts, carriers p50 4, p90 10 / 14, max 18 / 22; the tank
   alone on 22 / 24, 3 or more on 70 / 77; carriers by role tank 100 / 134,
   melee 184 / 203, ranged 194 / 332, healer 70 / 166; 21.3 / 25.9 yd from
   Taldaram at p50, 60 / 93 at most. One dispel a carrier keeps up so far: no
   Sparks death, `sparks dispels` passes every pull (polish log L85-86), and the
   slow sat on at most 1 / 3 members at an Empowered Shock Vortex cast and on 1
   ball victim of 146 / 264 at its chase. No decision rests on it. Interview
   question.
2. A heroic Kinetic Bomb throws 42 yd, not 34-36 (polish log L41-42: "throws the
   tanks within 50 yd 34-36 yd"). Its knockback is value 100, heroic 116, misc
   350 (Spells: KINETIC_BOMB_EXPLOSION 72052 e2), which `Spell::EffectKnockBack`
   (`SpellEffects.cpp` 5258-5260) reads as 35 yd/s out and 10 or 11.6 yd/s up:
   36.3 yd over level floor at normal, 42.1 at heroic (gravity 19.29). Scratch
   scan, farthest move within 2.5 s of a bomb hit: 25N n 463, p50 36.2, p90 38.9
   yd; 25H n 561, p50 41.7, p90 42.1. The raid doc's 34-36 yd (Decisions,
   healers walking to a thrown tank) and decision 23 are normal-only and hold; a
   heroic tank walking back alone (Known gaps) starts 6 yd farther out.

**Missing**

3. **A held nucleus follows its holder.** It chases whoever it attacks
   (`ScriptedAI::AttackStart` to `MoveChase`; Casts outside the timers:
   npc_dark_nucleus / AttackStart, L1220) at 10 yd/s (Creatures: Dark Nucleus
   38369, walk and run 10.00; Speeds: p50 9.95), and beams it again each 1 s
   check within 15 yd (npc_dark_nucleus / UpdateAI, L1255). The State (polish
   log L35-38) and the raid doc (Shadow Resonance row) say where it spawns and
   who takes it, not that it trails him. Scratch scan, 3D gap to the holder once
   held 3 s: p50 4.2 / 4.0, p90 5.9 / 5.6 yd, 98% within 15 yd; beam ticks p50
   4.1 / 3.8 yd. A bomb landing drops a thrown holder's beams (61 of 63 at 25N,
   64 of 71 at 25H), back after p50 1.5 / 2.0 s, p90 2.9 / 5.5 s; 5 / 15 never
   came back, causes not split. So keeping beams needs no walk, and a landing
   "throwing it out of its nuclei's 15 yd" (raid doc, Open 1) costs the stand-in
   its stacks for seconds.
4. Vortex throws. A Shock Vortex tick throws as far as a bomb, 36 yd at normal
   and 42 at heroic (Spells: 71944 e2, the same value and misc as 72052). An
   Empowered Shock Vortex throws each member within 12 yd of another 18 yd at
   normal and 27 at heroic: misc 175, heroic 225 (72815 and 72817 e2). Both docs
   say only "a knockback within 12 yd". Scratch scan, farthest move within 2.5 s
   of the first hit: Shock Vortex n 8 / 6, p50 35.0 / 41.6 yd; Empowered Shock
   Vortex n 236 / 313, p50 18.1 / 27.1, p90 18.9 / 27.5 yd, 8 to 9 members a
   cast (`vortex spread` fails every pull on capacity, polish log L71-72). On
   heroic each lands 27 yd off its node, and every step back stacks Shadow
   Prison (raid doc, Decisions).
5. **Idle princes sit at 1 hp, so execute spells and wands go on them.** The
   prince losing the Invocation is set to 1 hp (`boss_blood_prince_council.cpp`
   386, 660, 1031); the raid doc's Invocation row has damage on him turning into
   threat, not his health. Scratch scan, casts on a prince without the
   Invocation by bots that don't own him, over the 10 pulls each: Hammer of
   Wrath 35 / 45, Kill Shot 22 / 41, Shadow Word: Death 23 / 25, Execute 17 /
   19, Drain Soul 8 / 11; wand Shoot 1,439 / 1,420, 1,418 / 1,249 of them by
   healers. Each deals nothing and puts threat on a prince the threat brake
   (raid doc, Threat brake) watches only once he is empowered. Decision 265:
   fixed as botched in r21 (raid doc, Hands off; reader `--idle`, `--guide`
   `idle princes`).

## Fact sheet: boss_blood_prince_council

Script `src/server/scripts/Northrend/IcecrownCitadel/boss_blood_prince_council.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-15T11:55:16).

### Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

#### boss_prince_keleseth_icc

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| BERSERK | 10min (JustEngagedWith) | - | BERSERK 26662 (Berserk) | - | 281-417 |
| SHADOW_RESONANCE | 10s .. 15s (JustEngagedWith) | 10s .. 15s | SHADOW_RESONANCE 71943 (Shadow Resonance) | - | 282-423 |

#### boss_prince_taldaram_icc

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| BERSERK | 10min (JustEngagedWith) | - | BERSERK 26662 (Berserk) | - | 544-694 |
| GLITTERING_SPARKS | 12s .. 15s (JustEngagedWith) | 15s .. 25s | GLITTERING_SPARKS 71806 (Glittering Sparks) | - | 545-699 |
| CONJURE_FLAME | 20s (JustEngagedWith) | 15s; 20s .. 25s | CONJURE_EMPOWERED_FLAME 72040 (Conjure Empowered Flame), CONJURE_FLAME 71718 (Conjure Flame) | - | 546-710 |

#### boss_prince_valanar_icc

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| BERSERK | 10min (JustEngagedWith) | - | BERSERK 26662 (Berserk) | - | 839-1038 |
| KINETIC_BOMB | 18s .. 24s (JustEngagedWith) | me->GetMap()->Is25ManRaid() ? 20s + 500ms : 30s + 500ms | KINETIC_BOMB_TARGET 72053 (Kinetic Bomb) | Random | 840-1047 |
| SHOCK_VORTEX | 15s .. 20s (JustEngagedWith) | 30s; 18s .. 23s | EMPOWERED_SHOCK_VORTEX 72039 (Empowered Shock Vortex), SHOCK_VORTEX 72037 (Shock Vortex) | Random | 841-1060 |
| INVOCATION_OF_BLOOD | 45s (JustEngagedWith) | 46s | - | - | 842-1035 |

#### npc_blood_queen_lana_thel

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| INTRO_1 | 14s (MoveInLineOfSight) | - | - | - | 1135 |

#### npc_kinetic_bomb

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| BOMB_DESPAWN | 1min (Reset); 1s (DoAction) | - | - | - | 1409-1426 |
| CONTINUE_FALLING | 3s (DoAction) | - | - | - | 1436 |

### Phase changes

- npc_blood_queen_lana_thel / MoveInLineOfSight: _events.SetPhase(1); (L1134)

### Summons in the script

- boss_prince_keleseth_icc / InitializeAI: if (Creature* c = me->SummonCreature(WORLD_TRIGGER, me->GetHomePosition())) (L211)
- boss_prince_taldaram_icc / InitializeAI: if (Creature* c = me->SummonCreature(WORLD_TRIGGER, me->GetHomePosition())) (L477)
- boss_prince_valanar_icc / InitializeAI: if (Creature* c = me->SummonCreature(WORLD_TRIGGER, me->GetHomePosition())) (L766)
- npc_blood_queen_lana_thel / MoveInLineOfSight: if (Creature* summon = DoSummon(NPC_FLOATING_TRIGGER, triggerPos, 15000, TEMPSUMMON_TIMED_DESPAWN)) (L1137)

### Casts outside the timers

- ShockVortexExplodeEvent / Execute: SHOCK_VORTEX_PERIODIC 71945 (Shock Vortex) (L177)
- boss_prince_keleseth_icc / InitializeAI: FEIGN_DEATH 71598 (Feign Death) (L214)
- boss_prince_keleseth_icc / Reset: REMOVE_EMPOWERED_BLOOD 72131 (Remove Empowered Blood) (L238)
- boss_prince_keleseth_icc / JustEngagedWith: CLEAR_ALL_STATUS_AILMENTS 70939 (Blood Queen Lana'thel - Clear all Status Ailments) (L267)
- boss_prince_keleseth_icc / DoAction / ACTION_CAST_INVOCATION: INVOCATION_OF_BLOOD_KELESETH 70981 (Invocation of Blood) (L390)
- boss_prince_keleseth_icc / DoAction / ACTION_CAST_INVOCATION: INVOCATION_VISUAL_ACTIVE 71596 (Invocation of Blood) (L391)
- boss_prince_taldaram_icc / InitializeAI: FEIGN_DEATH 71598 (Feign Death) (L480)
- boss_prince_taldaram_icc / DoAction / ACTION_CAST_INVOCATION: INVOCATION_OF_BLOOD_TALDARAM 70982 (Invocation of Blood) (L664)
- boss_prince_taldaram_icc / DoAction / ACTION_CAST_INVOCATION: INVOCATION_VISUAL_ACTIVE 71596 (Invocation of Blood) (L665)
- boss_prince_valanar_icc / InitializeAI: FEIGN_DEATH 71598 (Feign Death) (L769)
- boss_prince_valanar_icc / JustEngagedWith: SHADOW_PRISON_DUMMY 73001 (Shadow Prison) [if (IsHeroic())] (L846)
- boss_prince_valanar_icc / JustSummoned / NPC_KINETIC_BOMB_TARGET: KINETIC_BOMB 72080 (Kinetic Bomb) (L908)
- boss_prince_valanar_icc / DoAction / ACTION_CAST_INVOCATION: INVOCATION_OF_BLOOD_VALANAR 70952 (Invocation of Blood) (L968)
- boss_prince_valanar_icc / DoAction / ACTION_CAST_INVOCATION: INVOCATION_VISUAL_ACTIVE 71596 (Invocation of Blood) (L969)
- npc_blood_queen_lana_thel / MoveInLineOfSight: OOC_INVOCATION_VISUAL 70934 (Invocation of Blood) (L1140)
- npc_dark_nucleus / Reset: SHADOW_RESONANCE_AURA 72980 (Shadow Resonance) (L1212)
- npc_dark_nucleus / AttackStart: SHADOW_RESONANCE_RESIST 71822 (Shadow Resonance) (L1220)
- npc_dark_nucleus / UpdateAI: SHADOW_RESONANCE_RESIST 71822 (Shadow Resonance) (L1255)
- npc_ball_of_flame / npc_ball_of_flameAI: BALL_OF_FLAMES_PROC 71756 (Ball of Flames Proc) (L1285)
- npc_ball_of_flame / MovementInform: FLAMES 71393 (Flames) (L1310)
- npc_ball_of_flame / MovementInform: FLAME_SPHERE_DEATH_EFFECT 55947 (Flame Sphere Death Effect) (L1312)
- npc_ball_of_flame / DoAction: BALL_OF_FLAMES_PERIODIC 71709 (Ball of Flames Periodic) (L1344)
- spell_blood_council_shadow_prison_aura / HandleDummyTick: SHADOW_PRISON_DAMAGE 72999 (Shadow Prison) (L1478)
- spell_taldaram_glittering_sparks / HandleScript: GetCaster()->CastSpell(GetCaster(), uint32(GetEffectValue()), true); (L1516)
- spell_taldaram_summon_flame_ball / Load: GetCaster()->CastSpell(GetCaster(), uint32(GetSpellInfo()->Effects[0].CalcValue()), true); (L1535)
- spell_valanar_kinetic_bomb_aura / HandleDummyTick: KINETIC_BOMB_EXPLOSION 72052 (Kinetic Bomb) (L1618)

### Target picks outside the timers

- boss_prince_taldaram_icc / JustSummoned: Unit* target = SelectTarget(SelectTargetMethod::Random, 0, -10.0f, true); (L599)
- boss_prince_taldaram_icc / JustSummoned: target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true); (L601)
- npc_ball_of_flame / DoAction: target = ScriptedAI::SelectTargetFromPlayerList(150.0f, 0, true); (L1337)

### Unit states set in the script (aura states, immunities, flags)

- boss_prince_keleseth_icc / InitializeAI: me->SetUnitFlag2(UNIT_FLAG2_FEIGN_DEATH); (L218)
- boss_prince_keleseth_icc / InitializeAI: me->SetImmuneToAll(true); (L219)
- boss_prince_keleseth_icc / DoAction / ACTION_STAND_UP: me->RemoveUnitFlag(UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT | UNIT_FLAG_NOT_SELECTABLE); (L378)
- boss_prince_keleseth_icc / DoAction / ACTION_STAND_UP: me->SetImmuneToAll(false); (L379)
- boss_prince_keleseth_icc / DoAction / ACTION_STAND_UP: me->RemoveUnitFlag2(UNIT_FLAG2_FEIGN_DEATH); (L381)
- boss_prince_taldaram_icc / InitializeAI: me->SetUnitFlag2(UNIT_FLAG2_FEIGN_DEATH); (L484)
- boss_prince_taldaram_icc / InitializeAI: me->SetImmuneToAll(true); (L485)
- boss_prince_taldaram_icc / DoAction / ACTION_STAND_UP: me->RemoveUnitFlag(UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT | UNIT_FLAG_NOT_SELECTABLE); (L652)
- boss_prince_taldaram_icc / DoAction / ACTION_STAND_UP: me->SetImmuneToAll(false); (L653)
- boss_prince_taldaram_icc / DoAction / ACTION_STAND_UP: me->RemoveUnitFlag2(UNIT_FLAG2_FEIGN_DEATH); (L655)
- boss_prince_valanar_icc / InitializeAI: me->SetUnitFlag2(UNIT_FLAG2_FEIGN_DEATH); (L773)
- boss_prince_valanar_icc / InitializeAI: me->SetImmuneToAll(true); (L774)
- boss_prince_valanar_icc / DoAction / ACTION_STAND_UP: me->RemoveUnitFlag(UNIT_FLAG_PREVENT_EMOTES_FROM_CHAT_TEXT | UNIT_FLAG_NOT_SELECTABLE); (L955)
- boss_prince_valanar_icc / DoAction / ACTION_STAND_UP: me->SetImmuneToAll(false); (L956)
- boss_prince_valanar_icc / DoAction / ACTION_STAND_UP: me->RemoveUnitFlag2(UNIT_FLAG2_FEIGN_DEATH); (L958)
- npc_blood_queen_lana_thel / Reset: me->SetDisableGravity(true); (L1110)
- npc_dark_nucleus / Reset: me->SetHover(true); (L1211)
- npc_ball_of_flame / MovementInform: me->SetControlled(true, UNIT_STATE_ROOT); (L1308)
- npc_ball_of_flame / DoAction: me->SetCanFly(true); (L1347)
- npc_ball_of_flame / DoAction: me->SetDisableGravity(true); (L1348)
- npc_ball_of_flame / DoAction: me->SetHover(true); (L1349)
- npc_kinetic_bomb / UpdateAI / EVENT_BOMB_DESPAWN: me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE); (L1447)

### Delayed events (no cast to observe)

- boss_prince_keleseth_icc / DoAction / ACTION_STAND_UP: me->m_Events.AddEventAtOffset(new StandUpEvent(*me), 1s); (L384)
- boss_prince_taldaram_icc / DoAction / ACTION_STAND_UP: me->m_Events.AddEventAtOffset(new StandUpEvent(*me), 1s); (L658)
- boss_prince_valanar_icc / JustSummoned / NPC_SHOCK_VORTEX: summon->m_Events.AddEventAtOffset(new ShockVortexExplodeEvent(*summon), 4500ms); (L911)
- boss_prince_valanar_icc / DoAction / ACTION_STAND_UP: me->m_Events.AddEventAtOffset(new StandUpEvent(*me), 1s); (L961)

### Raid-mode constants

- boss_prince_keleseth_icc / DamageDealt: if (damage > RAID_MODE<uint32>(23000, 25000, 23000, 25000)) (L356)
- boss_prince_taldaram_icc / DamageDealt: if (damage > RAID_MODE<uint32>(23000, 25000, 23000, 25000)) (L630)
- boss_prince_valanar_icc / DamageDealt: if (damage > RAID_MODE<uint32>(23000, 25000, 23000, 25000)) (L933)
- npc_ball_of_flame / DamageDealt: if (damage > RAID_MODE<uint32>(23000, 25000, 23000, 25000)) (L1365)

### Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values: the real grab runs wider by both units' object size. Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. `core` lines are every mention of the id under src/server/game (corrections, special cases).

#### BALL_OF_FLAMES 71714 Ball of Flames
- school physical, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_THREAT, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:SUPPRESS_TARGET_PROCS, 5:ALLOW_WHILE_STUNNED, 5:AI_DOESNT_FACE_TARGET
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd

#### BALL_OF_FLAMES_PERIODIC 71709 Ball of Flames Periodic
- school fire, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 5:ALLOW_WHILE_STUNNED
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 200 ms, triggers 71708

#### BALL_OF_FLAMES_PROC 71756 Ball of Flames Proc
Ids: 10N 71756, 25N 72782, 10H 72783, 25H 72784
- school fire, cast 0 ms, duration until removed, stacks 20, proc mask 0x10000 chance 100 charges 0
- attributes 0:DO_NOT_LOG, 3:CAN_PROC_FROM_PROCS, 5:ALLOW_WHILE_STUNNED
  - e1 APPLY_AURA, MOD_SCALE, value 5, tgt UNIT_CASTER
  - e2 APPLY_AURA, MOD_DAMAGE_DONE, value 10N 3520 / 25N 3200 / 10H 5280 / 25H 4800, tgt UNIT_CASTER, misc 4
- spell_proc: SpellTypeMask 1, ProcFlags 0, Chance 0, Cooldown 0
- script spell_taldaram_ball_of_inferno_flame

#### BALL_OF_FLAMES_VISUAL 71706 Ball of Flames Visual
- school fire, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 5:ALLOW_WHILE_STUNNED
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 500 ms
- core src/server/game/Spells/Auras/SpellAuraEffects.cpp:6174 AuraEffect::HandlePeriodicTriggerSpellAuraTick: `case 71706:`

#### BERSERK 26662 Berserk
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 500, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 150, tgt UNIT_CASTER
  - e3 APPLY_AURA, LINKED, tgt UNIT_CASTER, triggers 64112

#### CLEAR_ALL_STATUS_AILMENTS 70939 Blood Queen Lana'thel - Clear all Status Ailments
- school physical, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 0:NO_IMMUNITIES, 1:NO_THREAT, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 SCRIPT_EFFECT, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd
- script spell_generic_remove_empowered_blood

#### CONJURE_EMPOWERED_FLAME 72040 Conjure Empowered Flame
- school fire, cast 3 s, range 50 yd
- attributes 3:NOT_ON_AOE_IMMUNE
  - e1 DUMMY, value 72041, tgt UNIT_CASTER
- script spell_taldaram_summon_flame_ball

#### CONJURE_FLAME 71718 Conjure Flame
- school fire, cast 3 s, range 50 yd
- attributes 3:NOT_ON_AOE_IMMUNE
  - e1 DUMMY, value 71719, tgt UNIT_CASTER
- script spell_taldaram_summon_flame_ball

#### EMPOWERED_SHADOW_LANCE 71815 Empowered Shadow Lance
Ids: 10N 71815, 25N 72809, 10H 72810, 25H 72811
- school shadow, cast 1.5 s, range 30 yd, speed 24 yd/s
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 7:NO_ATTACK_MISS
  - e1 SCHOOL_DAMAGE, value 10N 78000..82000 / 25N 85313..89687 / 10H 90188..94812 / 25H 95063..99937, tgt UNIT_TARGET_ANY

#### EMPOWERED_SHOCK_VORTEX 72039 Empowered Shock Vortex
Ids: 10N 72039, 25N 73037, 10H 73038, 25H 73039
- school physical, cast 10N 4.5 s / 25N 4.5 s / 10H 4 s / 25H 4 s, range 50000 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 5000, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 30 yd
  - e2 FORCE_CAST, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 30 yd, triggers 72038

#### FEIGN_DEATH 71598 Feign Death
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 1:NO_THREAT, 1:NO_AUTOCAST_AI, 1:PREVENTS_ANIM, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER
  - e2 APPLY_AURA, MOD_ROOT, tgt UNIT_CASTER

#### FLAMES 71393 Flames
Ids: 10N 71393, 25N 72789, 10H 72790, 25H 72791
- school fire, cast 0 ms
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:SUPPRESS_CASTER_PROCS, 3:ALWAYS_HIT
  - e1 SCHOOL_DAMAGE, value 10N 7500 / 25N 10000 / 10H 10000 / 25H 12000, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 15 yd

#### FLAME_SPHERE_DEATH_EFFECT 55947 Flame Sphere Death Effect
- school fire, cast 0 ms, duration 1 s
- attributes 0:DO_NOT_LOG, 1:PREVENTS_ANIM, 1:NO_AURA_ICON
  - e1 APPLY_AURA, MOD_STUN, tgt UNIT_CASTER

#### FLAME_SPHERE_SPAWN_EFFECT 55891 Flame Sphere Spawn Effect
- school fire, cast 0 ms, duration 1 s
- attributes 0:DO_NOT_LOG, 1:PREVENTS_ANIM, 1:NO_AURA_ICON
  - e1 APPLY_AURA, MOD_STUN, tgt UNIT_CASTER
  - e2 APPLY_AURA, MOD_SCALE, value -99, tgt UNIT_CASTER

#### GLITTERING_SPARKS 71806 Glittering Sparks
- school fire, cast 0 ms, range 90 yd
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_THREAT, 3:ONLY_ON_PLAYER, 3:SUPPRESS_TARGET_PROCS
  - e1 SCRIPT_EFFECT, value 71807, tgt UNIT_TARGET_ENEMY
- script spell_taldaram_glittering_sparks

#### INVOCATION_OF_BLOOD_KELESETH 70981 Invocation of Blood
- school physical, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 2:IGNORE_LINE_OF_SIGHT, 4:NO_CAST_LOG, 4:AURA_IS_BUFF
  - e1 APPLY_AURA, SHARE_DAMAGE_PCT, value 100, tgt UNIT_NEARBY_ENTRY, misc 127
  - e2 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_NEARBY_ENTRY, every 1 s, triggers 70983
  - e3 APPLY_AURA, MOD_SCALE, value 20, tgt UNIT_NEARBY_ENTRY
- conditions implicit target effect mask 7, else group 0: OBJECT_ENTRY_GUID 3 37972 0 (Keleseth - Invocation of Blood)
- core src/server/game/Spells/SpellInfoCorrections.cpp:2917 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].Effect = 0; // clear share health aura`

#### INVOCATION_OF_BLOOD_TALDARAM 70982 Invocation of Blood
- school physical, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 2:IGNORE_LINE_OF_SIGHT, 4:NO_CAST_LOG, 4:AURA_IS_BUFF
  - e1 APPLY_AURA, SHARE_DAMAGE_PCT, value 100, tgt UNIT_NEARBY_ENTRY, misc 127
  - e2 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_NEARBY_ENTRY, every 1 s, triggers 70983
  - e3 APPLY_AURA, MOD_SCALE, value 20, tgt UNIT_NEARBY_ENTRY
- conditions implicit target effect mask 7, else group 0: OBJECT_ENTRY_GUID 3 37973 0 (Taldaram - Invocation of Blood)
- core src/server/game/Spells/SpellInfoCorrections.cpp:2917 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].Effect = 0; // clear share health aura`

#### INVOCATION_OF_BLOOD_VALANAR 70952 Invocation of Blood
- school physical, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 2:IGNORE_LINE_OF_SIGHT, 4:NO_CAST_LOG, 4:AURA_IS_BUFF
  - e1 APPLY_AURA, SHARE_DAMAGE_PCT, value 100, tgt UNIT_NEARBY_ENTRY, misc 127
  - e2 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_NEARBY_ENTRY, every 1 s, triggers 70983
  - e3 APPLY_AURA, MOD_SCALE, value 20, tgt UNIT_NEARBY_ENTRY
- conditions implicit target effect mask 7, else group 0: OBJECT_ENTRY_GUID 3 37970 0 (Valanar - Invocation of Blood)
- core src/server/game/Spells/SpellInfoCorrections.cpp:2917 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].Effect = 0; // clear share health aura`

#### INVOCATION_VISUAL_ACTIVE 71596 Invocation of Blood
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 200 ms, triggers 71582

#### KINETIC_BOMB 72080 Kinetic Bomb
- school physical, cast 0 ms, duration 70 s, range 50000 yd
- attributes 0:DO_NOT_LOG
  - e1 SUMMON, value 1, tgt DEST_CASTER, summons 38454
  - e2 APPLY_AURA, PERIODIC_DUMMY, tgt UNIT_CASTER, every 1.5 s
- script spell_valanar_kinetic_bomb

#### KINETIC_BOMB_EXPLOSION 72052 Kinetic Bomb
Ids: 10N 72052, 25N 72800, 10H 72801, 25H 72802
- school physical, cast 0 ms, speed 40 yd/s
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 10800..13200 / 25N 12600..15400 / 10H 16200..19800 / 25H 18000..22000, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50 yd
  - e2 KNOCK_BACK, value 10N 100 / 25N 100 / 10H 116 / 25H 116, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50 yd, misc 350

#### KINETIC_BOMB_KNOCKBACK 72087 Kinetic Bomb Knockback
- school physical, cast 0 ms, duration 3 s, stacks 2
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER
- script spell_valanar_kinetic_bomb_knockback

#### KINETIC_BOMB_TARGET 72053 Kinetic Bomb
- school physical, cast 1.5 s, duration 70 s, range 50000 yd
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 SUMMON, value 1, tgt DEST_CASTER_RANDOM, r 50 yd, summons 38458
- script spell_valanar_kinetic_bomb_summon

#### KINETIC_BOMB_VISUAL 72054 Kinetic Bomb Visual
- school fire, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 5:ALLOW_WHILE_STUNNED, 6:ABSORB_CANNOT_BE_IGNORED
  - e1 APPLY_AURA, SCHOOL_ABSORB, value 100, tgt UNIT_CASTER, misc 127
- script spell_valanar_kinetic_bomb_absorb_aura

#### OOC_INVOCATION_VISUAL 70934 Invocation of Blood
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 500 ms, triggers 71582

#### REMOVE_EMPOWERED_BLOOD 72131 Remove Empowered Blood
- school physical, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 1:NO_THREAT, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALWAYS_HIT
  - e1 SCRIPT_EFFECT, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd
- script spell_generic_remove_empowered_blood

#### SHADOW_LANCE 71405 Shadow Lance
Ids: 10N 71405, 25N 72804, 10H 72805, 25H 72806
- school shadow, cast 1.5 s, range 30 yd, speed 24 yd/s
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 SCHOOL_DAMAGE, value 10N 15600..16400 / 25N 17063..17937 / 10H 18038..18962 / 25H 19013..19987, tgt UNIT_TARGET_ANY

#### SHADOW_PRISON 72998 Shadow Prison
- school shadow, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER
- spell_custom_attr NEGATIVE_EFF0

#### SHADOW_PRISON_DAMAGE 72999 Shadow Prison
- school shadow, cast 0 ms, duration 10 s, stacks 99
- attributes 0:AURA_IS_DEBUFF, 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:IGNORE_CASTER_MODIFIERS
  - e1 SCHOOL_DAMAGE, value 350, tgt UNIT_CASTER
  - e2 APPLY_AURA, DUMMY, value 500, tgt UNIT_CASTER
- script spell_blood_council_shadow_prison_damage

#### SHADOW_PRISON_DUMMY 73001 Shadow Prison
- school physical, cast 2.5 s, duration until removed
- attributes 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 4:NO_CAST_LOG
  - e1 APPLY_AREA_AURA_ENEMY, PERIODIC_DUMMY, tgt UNIT_CASTER, r 50000 yd, every 1 s
- script spell_blood_council_shadow_prison_aura

#### SHADOW_RESONANCE 71943 Shadow Resonance
- school shadow/arcane, cast 0 ms, duration 75 s
  - e1 SUMMON, value 1, tgt DEST_CASTER_RANDOM, r 60 yd, summons 38369
- script spell_blood_council_summon_shadow_resonance

#### SHADOW_RESONANCE_AURA 72980 Shadow Resonance
- school shadow/arcane, cast 0 ms, duration until removed, proc mask 0x100000 chance 100 charges 0
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 3:CAN_PROC_FROM_PROCS, 4:IGNORE_DAMAGE_TAKEN_MODIFIERS, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 4000, tgt UNIT_CASTER, every 3 s

#### SHADOW_RESONANCE_RESIST 71822 Shadow Resonance
- school shadow/arcane, cast 0 ms, duration until removed, range 15 yd
- attributes 1:IS_CHANNELED, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:TREAT_AS_PERIODIC, 5:ALLOW_WHILE_STUNNED, 5:AI_DOESNT_FACE_TARGET
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 1000, tgt UNIT_TARGET_ENEMY, every 3 s
  - e2 APPLY_AURA, MOD_DAMAGE_PERCENT_TAKEN, value -35, tgt UNIT_TARGET_ENEMY, misc 32

#### SHOCK_VORTEX 72037 Shock Vortex
- school physical, cast 1.5 s, duration 30 s, range 50000 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER
  - e1 SUMMON, value 1, tgt DEST_TARGET_ENEMY/DEST_TARGET_RADIUS, r 13 yd, summons 38422

#### SHOCK_VORTEX_DUMMY 72633 Shock Vortex
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### SHOCK_VORTEX_PERIODIC 71945 Shock Vortex
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1.5 s, triggers 71944

#### UNSTABLE 72059 Unstable
- school physical, cast 0 ms, duration 60 s, proc mask 0x222a8 chance 100 charges 0
- attributes 0:DO_NOT_LOG
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_CASTER, triggers 72087
- spell_proc: SpellTypeMask 1, ProcFlags 0, Chance 0, Cooldown 0

#### 71708 Empowered Flare
From 71709 effect 1 trigger.
Ids: 10N 71708, 25N 72785, 10H 72786, 25H 72787
- school fire, cast 0 ms, speed 20 yd/s
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 1000 / 25N 1000 / 10H 1500 / 25H 1500, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd
- core src/server/game/Spells/SpellInfoCorrections.cpp:2997 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;`

#### 64112 Berserk
From 26662 effect 3 trigger.
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_INCREASE_SPEED, value 150, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MECHANIC_IMMUNITY_MASK, tgt UNIT_CASTER, misc 1630
  - e3 APPLY_AURA, MOD_SCALE, value 25, tgt UNIT_CASTER
- core src/server/game/Spells/SpellInfo.cpp:2383 SpellInfo::_LoadImmunityInfo: `if (Id == 64112)`

#### 72038 Empowered Shock Vortex
From 72039 effect 2 trigger.
Ids: 10N 72038, 25N 72815, 10H 72816, 25H 72817
- school physical, cast 0 ms
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:EXCLUDE_CASTER, 2:IGNORE_LINE_OF_SIGHT, 2:CANT_CRIT, 3:ONLY_ON_PLAYER, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 SCHOOL_DAMAGE, value 10N 5000 / 25N 6000 / 10H 7000 / 25H 8000, tgt SRC_CASTER/UNIT_SRC_AREA_ALLY, r 12 yd
  - e2 KNOCK_BACK, value 10N 100 / 25N 100 / 10H 116 / 25H 116, tgt SRC_CASTER/UNIT_SRC_AREA_ALLY, r 12 yd, misc 10N 175 / 25N 175 / 10H 225 / 25H 225

#### 70983 Invocation of Blood
From 70981 effect 2 trigger.
- school physical, cast 0 ms
- attributes 1:EXCLUDE_CASTER, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 37970 0 (Valanar - Invocation of Blood beam)
- conditions implicit target effect mask 1, else group 1: OBJECT_ENTRY_GUID 3 37972 0 (Keleseth - Invocation of Blood beam)
- conditions implicit target effect mask 1, else group 2: OBJECT_ENTRY_GUID 3 37973 0 (Taldaram - Invocation of Blood beam)

#### 71582 Invocation of Blood
From 71596 effect 1 trigger.
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 DUMMY, tgt DEST_CASTER_RANDOM, r 12 yd

#### 71944 Shock Vortex
From 71945 effect 1 trigger.
Ids: 10N 71944, 25N 72812, 10H 72813, 25H 72814
- school physical, cast 0 ms
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 8000 / 25N 10000 / 10H 10000 / 25H 12000, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 12 yd
  - e2 KNOCK_BACK, value 10N 100 / 25N 100 / 10H 116 / 25H 116, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 12 yd, misc 350

### Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 30298 | Invisible Stalker (Float, Uninteractible, LargeAOI) | 10N | 42 | 2.50 | 8.00 | 2 s | 1 | NOT_SELECTABLE | Flight 1 | npc_arthas_teleport_visual |
| 38369 | Dark Nucleus | 10N | 100,001 | 10.00 | 10.00 | 2 s | 7.5 | - | - | npc_dark_nucleus |
| 38422 | Shock Vortex | 10N | 13,945 | 2.50 | 8.00 | 2 s | 7.5 | NOT_SELECTABLE | Flight 1 | - |
| 38451 | Ball of Inferno Flame | 10N | 13,481 | 11.00 | 11.00 | 2 s | 1 | PACIFIED, NOT_SELECTABLE | Flight 1 | npc_ball_of_flame |
| 38454 | Kinetic Bomb | 10N | 1,001 | 2.00 | 2.00 | 2 s | 7.5 | - | Flight 1 | npc_kinetic_bomb |
| 38775 | Kinetic Bomb | 25N | 1,001 | 2.00 | 2.00 | 2 s | 13 | - | Flight 1 | - |
| 38776 | Kinetic Bomb | 10H | 1,001 | 3.00 | 2.00 | 2 s | 7.5 | - | Flight 1 | - |
| 38777 | Kinetic Bomb | 25H | 1,001 | 3.00 | 2.00 | 2 s | 7.5 | - | Flight 1 | - |
| 38458 | Kinetic Bomb Target | 10N | 13,481 | 2.50 | 8.00 | 2 s | 1 | NOT_SELECTABLE | Flight 1 | - |

Immunities (`creature_immunities`):

- Dark Nucleus 38369: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,INTERRUPT,DAZE,SAPPED; effects KNOCK_BACK,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST; AoE
- Kinetic Bomb 38454, Kinetic Bomb 38775, Kinetic Bomb 38776, Kinetic Bomb 38777: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,INTERRUPT,DAZE,SAPPED; effects KNOCK_BACK,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST

## Measured: blood-prince-council

A trace cannot show creature auras, add deaths, or the target of an untargeted triggered instant (docs/systems/observability.md, What a trace cannot tell you). Hit radii are centre to centre from the snapshot before the hit, so they run up to a snapshot's movement wide.

### 25N: 10 pulls, length p50 3:39 (max 4:19)

#### Hostile hits on the raid

Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when half the hits land within 2 yd of its edge: distance past the recorded radius.

| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |
|---|---|---|---|---|---|---|---|---|
| Empowered Flare 72785 | Ball of Inferno Flame 38451 | 389.5 | 1:53 | 0.4 s/0.4 s/1.9 s | 9/17 | 970/970 | 6.1/11.8 / 13.7 | - |
| Shadow Resonance 71822 | Dark Nucleus 38369 | 260.2 | 0:21 | 0.5 s/0.9 s/2.3 s | 1/2 | 99/228 | - | - |
| Glittering Sparks 72796 | Prince Taldaram 37973 | 66.4 | 0:14 | 0.4 s/2.0 s/22.5 s | 2/16 | 3,658/3,926 | 23.3/36.2 / 2.5 | - |
| Shadow Lance 72804 | Prince Keleseth 37972 | 61.4 | 0:03 | 2.0 s/2.4 s/2.9 s | 1/1 | 2,667/14,800 | - | - |
| Flames 72789 | Ball of Flame 38332, Ball of Inferno Flame 38451 | 54.4 | 0:28 | 14.1 s/21.2 s/26.8 s | 2/24 | 9,700/9,700 | 7.7/14.0 / 17.0 | - |
| Empowered Shock Vortex 73037 | Prince Valanar 37970 | 52.5 | 0:22 | 30.0 s/129.8 s/137.0 s | 19/21 | 1,944/2,889 | 19.9/26.5 / 33.2 | - |
| Kinetic Bomb 72800 | Kinetic Bomb 38454 | 49.5 | 1:13 | 0.4 s/0.5 s/80.2 s | 8/25 | 6,493/9,421 | 33.2/46.5 / 26.7 | - |
| Empowered Shadow Lance 72809 | Prince Keleseth 37972 | 27.9 | 0:50 | 2.0 s/2.5 s/2.9 s | 1/1 | 8,790/20,884 | - | - |
| Shock Vortex 72812 | Shock Vortex 38422 | 4.4 | 1:46 | 6.1 s/39.4 s/84.6 s | 1/7 | 3,913/5,338 | 9.3/13.2 / 13.2 | - |

#### Hostile casts

| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |
|---|---|---|---|---|
| Invocation of Blood 71582 | Prince Valanar 37970, Prince Keleseth 37972, Prince Taldaram | 1092.1 | 0:00 | 0.1 s/0.2 s/0.2 s |
| Invocation of Blood 70983 | Prince Valanar 37970, Prince Keleseth 37972, Prince Taldaram | 216.6 | 0:00 | 0.9 s/1.0 s/1.1 s |
| Empowered Flare 72785 | Ball of Inferno Flame 38451 | 73.3 | 1:52 | 0.1 s/0.2 s/0.2 s |
| Shadow Lance 72804 | Prince Keleseth 37972 | 62.3 | 0:01 | 2.4 s/2.4 s/2.5 s |
| Empowered Shadow Lance 72809 | Prince Keleseth 37972 | 28.7 | 0:48 | 2.4 s/2.4 s/2.5 s |
| Shadow Resonance 71822 | Dark Nucleus 38369 | 28.4 | 0:18 | 0.0 s/7.1 s/16.6 s |
| Shadow Resonance 71943 | Prince Keleseth 37972 | 16.3 | 0:12 | 11.5 s/13.7 s/14.9 s |
| Glittering Sparks 72796 | Prince Taldaram 37973 | 10.9 | 0:13 | 16.6 s/20.2 s/23.9 s |
| Glittering Sparks 71806 | Prince Taldaram 37973 | 10.9 | 0:13 | 16.6 s/20.2 s/23.9 s |
| Kinetic Bomb 72053 | Prince Valanar 37970 | 10.2 | 0:21 | 20.5 s/20.6 s/20.6 s |
| Flames 72789 | Ball of Flame 38332, Ball of Inferno Flame 38451 | 10.1 | 0:28 | 14.1 s/21.3 s/26.8 s |
| Flame Sphere Death Effect 55947 | Ball of Flame 38332, Ball of Inferno Flame 38451 | 10.1 | 0:28 | 14.1 s/21.3 s/26.8 s |
| Ball of Flames Summon 71719 | Prince Taldaram 37973 | 7.6 | 0:19 | 20.8 s/22.9 s/53.6 s |
| Conjure Flame 71718 | Prince Taldaram 37973 | 7.6 | 0:19 | 20.8 s/22.9 s/53.6 s |
| Shock Vortex 72037 | Prince Valanar 37970 | 6.3 | 0:48 | 18.8 s/21.0 s/78.2 s |
| Invocation of Blood 71596 | Prince Valanar 37970, Prince Keleseth 37972, Prince Taldaram | 4.2 | 0:46 | 45.0 s/46.4 s/48.2 s |
| Empowered Shock Vortex 73037 | Prince Valanar 37970 | 2.8 | 0:18 | 30.0 s/129.8 s/137.0 s |
| Ball of Flames Summon 72041 | Prince Taldaram 37973 | 2.6 | 1:49 | 15.0 s/15.1 s/107.2 s |

#### Units that appear

Waves: first sightings within 3 s. Distance from the boss at first sight.

| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |
|---|---|---|---|---|---|---|
| Dark Nucleus 38369 | 16.3 | 0:13 | 13.7 s | 1 | 49.8/78.3 | 134,475 |
| Ball of Flame 38332 | 7.6 | 0:19 | 22.7 s | 1 | 2.1/2.9 | 18,129 |
| Kinetic Bomb 38454 | 10.1 | 0:23 | 20.5 s | 1 | 24.9/40.1 | 1,346 |
| Shock Vortex 38422 | 6.2 | 0:49 | 21.0 s | 1 | 24.2/40.5 | 18,129 |
| Ball of Inferno Flame 38451 | 2.6 | 1:49 | 15.0 s | 1 | 2.1/2.7 | 18,129 |

#### Speeds while moving (yd/s)

| Unit | Samples | p50 | p90 | max |
|---|---|---|---|---|
| Ball of Flame 38332 | 1096 | 7.41 | 12.59 | 14.01 |
| Ball of Inferno Flame 38451 | 545 | 6.84 | 12.58 | 14.08 |
| Dark Nucleus 38369 | 9985 | 9.95 | 10.19 | 14.49 |
| Prince Valanar 37970 | 661 | 9.90 | 10.17 | 12.71 |
| Prince Keleseth 37972 | 606 | 9.92 | 10.17 | 11.08 |
| Prince Taldaram 37973 | 700 | 9.89 | 10.16 | 13.22 |
| Kinetic Bomb 38454 | 17288 | 0.03 | 0.06 | 0.21 |

#### Melee on the raid

| Unit | Swings/pull | Swing p50/p90 | Interval p50 |
|---|---|---|---|
| Prince Valanar 37970 (boss) | 42.2 | 20,101/24,825 | 2.45 s |
| Prince Taldaram 37973 (boss) | 41.7 | 20,292/25,125 | 2.42 s |

Traces: 631_129_blood-prince-council_1797199480.ndjson, 631_117_blood-prince-council_1797199414.ndjson, 631_115_blood-prince-council_1797199406.ndjson, 631_112_blood-prince-council_1797199388.ndjson, 631_113_blood-prince-council_1797199397.ndjson, 631_108_blood-prince-council_1797199364.ndjson, 631_104_blood-prince-council_1797199340.ndjson, 631_99_blood-prince-council_1797199309.ndjson, 631_92_blood-prince-council_1797199287.ndjson, 631_82_blood-prince-council_1797199239.ndjson

### 25H: 10 pulls, length p50 4:23 (max 6:35)

#### Hostile hits on the raid

Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when half the hits land within 2 yd of its edge: distance past the recorded radius.

| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |
|---|---|---|---|---|---|---|---|---|
| Empowered Flare 72787 | Ball of Inferno Flame 38451 | 577.3 | 1:49 | 0.4 s/0.4 s/2.5 s | 7/23 | 1,455/1,455 | 6.4/11.3 / 12.6 | - |
| Shadow Resonance 71822 | Dark Nucleus 38369 | 267.1 | 0:21 | 0.5 s/1.1 s/2.5 s | 1/2 | 173/409 | - | - |
| Glittering Sparks 72798 | Prince Taldaram 37973 | 112.2 | 0:14 | 0.4 s/1.6 s/21.6 s | 2/19 | 4,158/4,403 | 29.3/43.6 / 2.5 | - |
| Shadow Lance 72806 | Prince Keleseth 37972 | 80.4 | 0:04 | 2.0 s/2.4 s/2.8 s | 1/1 | 5,214/18,540 | - | - |
| Flames 72791 | Ball of Flame 38332, Ball of Inferno Flame 38451 | 61.9 | 0:29 | 13.0 s/20.5 s/25.2 s | 2/20 | 11,640/11,640 | 6.9/14.0 / 16.5 | - |
| Empowered Shock Vortex 73039 | Prince Valanar 37970 | 59.1 | 0:21 | 30.0 s/109.6 s/133.6 s | 18/21 | 1,990/2,948 | 16.7/26.2 / 33.2 | - |
| Kinetic Bomb 72802 | Kinetic Bomb 38454 | 56.9 | 1:09 | 0.4 s/0.5 s/77.4 s | 8/24 | 8,920/13,257 | 28.2/43.2 / 30.4 | - |
| Empowered Shadow Lance 72811 | Prince Keleseth 37972 | 33.5 | 0:49 | 2.1 s/2.4 s/3.0 s | 1/1 | 17,026/43,516 | - | - |
| Shock Vortex 72814 | Shock Vortex 38422 | 7.3 | 2:20 | 1.5 s/5.2 s/81.2 s | 1/11 | 5,763/8,822 | 11.8/12.9 / 14.4 | - |

#### Hostile casts

| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |
|---|---|---|---|---|
| Invocation of Blood 71582 | Prince Valanar 37970, Prince Keleseth 37972, Prince Taldaram | 1368.0 | 0:00 | 0.1 s/0.2 s/0.2 s |
| Invocation of Blood 70983 | Prince Valanar 37970, Prince Keleseth 37972, Prince Taldaram | 271.4 | 0:00 | 0.9 s/1.0 s/1.1 s |
| Empowered Flare 72787 | Ball of Inferno Flame 38451 | 107.4 | 1:49 | 0.2 s/0.2 s/0.2 s |
| Shadow Lance 72806 | Prince Keleseth 37972 | 82.6 | 0:02 | 2.3 s/2.4 s/2.5 s |
| Shadow Resonance 71822 | Dark Nucleus 38369 | 47.5 | 0:18 | 0.0 s/1.5 s/17.3 s |
| Empowered Shadow Lance 72811 | Prince Keleseth 37972 | 34.3 | 0:47 | 2.3 s/2.4 s/2.5 s |
| Shadow Resonance 71943 | Prince Keleseth 37972 | 21.0 | 0:13 | 11.5 s/12.7 s/14.7 s |
| Glittering Sparks 72798 | Prince Taldaram 37973 | 13.7 | 0:13 | 16.1 s/20.5 s/24.2 s |
| Glittering Sparks 71806 | Prince Taldaram 37973 | 13.7 | 0:13 | 16.1 s/20.5 s/24.2 s |
| Kinetic Bomb 72053 | Prince Valanar 37970 | 13.0 | 0:22 | 20.5 s/20.5 s/20.6 s |
| Flames 72791 | Ball of Flame 38332, Ball of Inferno Flame 38451 | 13.0 | 0:29 | 13.0 s/20.5 s/25.2 s |
| Flame Sphere Death Effect 55947 | Ball of Flame 38332, Ball of Inferno Flame 38451 | 13.0 | 0:29 | 13.0 s/20.5 s/25.2 s |
| Ball of Flames Summon 71719 | Prince Taldaram 37973 | 8.7 | 0:19 | 20.7 s/23.7 s/54.0 s |
| Conjure Flame 71718 | Prince Taldaram 37973 | 8.7 | 0:19 | 20.7 s/23.7 s/54.0 s |
| Shock Vortex 72037 | Prince Valanar 37970 | 8.3 | 0:47 | 18.6 s/20.7 s/79.7 s |
| Invocation of Blood 71596 | Prince Valanar 37970, Prince Keleseth 37972, Prince Taldaram | 5.5 | 0:46 | 44.7 s/46.3 s/48.8 s |
| Ball of Flames Summon 72041 | Prince Taldaram 37973 | 4.8 | 1:46 | 15.0 s/15.1 s/123.1 s |
| Conjure Empowered Flame 72040 | Prince Taldaram 37973 | 4.8 | 1:46 | 15.0 s/15.1 s/123.1 s |

#### Units that appear

Waves: first sightings within 3 s. Distance from the boss at first sight.

| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |
|---|---|---|---|---|---|---|
| Dark Nucleus 38369 | 21.0 | 0:13 | 12.7 s | 1 | 50.3/81.0 | 134,475 |
| Ball of Flame 38332 | 8.7 | 0:19 | 23.8 s | 1 | 13.5/24.5 | 18,129 |
| Kinetic Bomb 38454 | 12.9 | 0:24 | 20.6 s | 1 | 22.7/42.1 | 1,346 |
| Shock Vortex 38422 | 8.3 | 0:49 | 20.7 s | 1 | 26.9/44.3 | 18,129 |
| Ball of Inferno Flame 38451 | 4.8 | 1:46 | 15.1 s | 1 | 14.2/20.3 | 18,129 |

#### Speeds while moving (yd/s)

| Unit | Samples | p50 | p90 | max |
|---|---|---|---|---|
| Ball of Flame 38332 | 2067 | 7.19 | 12.65 | 14.49 |
| Ball of Inferno Flame 38451 | 803 | 7.17 | 12.46 | 13.99 |
| Prince Keleseth 37972 | 691 | 9.95 | 10.21 | 15.84 |
| Dark Nucleus 38369 | 7221 | 9.95 | 10.20 | 14.95 |
| Prince Valanar 37970 | 1009 | 9.93 | 10.18 | 16.30 |
| Prince Taldaram 37973 | 851 | 9.93 | 10.18 | 16.41 |
| Kinetic Bomb 38454 | 22303 | 0.03 | 0.07 | 0.27 |

#### Melee on the raid

| Unit | Swings/pull | Swing p50/p90 | Interval p50 |
|---|---|---|---|
| Prince Taldaram 37973 (boss) | 52.3 | 31,283/37,124 | 2.45 s |
| Prince Valanar 37970 (boss) | 51.2 | 29,721/35,455 | 2.44 s |

Traces: 631_130_blood-prince-council_1797199510.ndjson, 631_127_blood-prince-council_1797199499.ndjson, 631_137_blood-prince-council_1797199545.ndjson, 631_100_blood-prince-council_1797199316.ndjson, 631_122_blood-prince-council_1797199443.ndjson, 631_120_blood-prince-council_1797199438.ndjson, 631_109_blood-prince-council_1797199358.ndjson, 631_96_blood-prince-council_1797199289.ndjson, 631_98_blood-prince-council_1797199322.ndjson, 631_105_blood-prince-council_1797199347.ndjson
