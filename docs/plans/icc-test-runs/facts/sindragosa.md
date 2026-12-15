# Sindragosa: fight-model facts

Generated 2026-12-15 by `tools/botobs/fightmodel.py`: `static` on
`boss_sindragosa.cpp` with that day's world DB and server DBCs; `measure` on the
10 newest 25N and 25H traces of window 156 (build `50b75b0cb`). Regenerate:
`fightmodel.py static <script> --out <file>`, `fightmodel.py measure --boss
sindragosa --diff 1 --diff 3`.

## Gaps

Checked against the State in [the polish log](../polish/sindragosa.md) and [the
raid doc](../../../raids/icecrown-citadel/sindragosa.md); a fact either already
holds is left out. No contradiction found.

**Missing**

1. **Tail Smash hits heroic raids.** 25H: 82 hits in 10 pulls (8.2 a pull) on
   10.1 casts a pull; 25N: 10 hits on 14.1 casts. Scratch scan of all 82 25H
   hits: 16 before her first takeoff (0:20-0:21 and 0:43-0:47), 32 on the first
   smash after each landing (1:48-1:51, 3:38-3:41, 5:28-5:31), the rest on later
   smashes (2:11-2:17, 4:04-4:06, 4:29-4:30, 5:54-5:55, 6:18); the victims stand
   a median 149° off her facing (118-180°), so inside the rear circle the raid
   doc's stands keep 23 yd from. Which bots, and why they stand there, is
   unchecked. Decision 196 (melee break air tombs in her back half) can explain
   the hits after a landing, not the 16 before her first takeoff.
2. Cleave chains to up to 10 targets (Spells: CLEAVE 19983; raid doc: "her
   victim and its neighbours").

## Fact sheet: boss_sindragosa

Script `src/server/scripts/Northrend/IcecrownCitadel/boss_sindragosa.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-15T11:55:16).

### Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

#### boss_sindragosa

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| BERSERK | 10min (JustEngagedWith) | - | BERSERK 26662 (Berserk) | - | 327-513 |
| AIR_PHASE | 50s (JustEngagedWith) | 110s | - | - | 328-586 |
| CLEAVE | 10s (JustEngagedWith); 13s .. 15s (UpdateAI / EVENT_LAND_GROUND) | 10s .. 15s | CLEAVE 19983 (Cleave) | - | 329-629 |
| TAIL_SMASH | 20s (JustEngagedWith); 19s .. 23s (UpdateAI / EVENT_LAND_GROUND) | 22s .. 27s | TAIL_SMASH 71077 (Tail Smash) | - | 330-630 |
| FROST_BREATH | 8s .. 12s (JustEngagedWith); 7s .. 10s (UpdateAI / EVENT_LAND_GROUND) | 20s .. 25s | FROST_BREATH_P2 73061 (Frost Breath), FROST_BREATH_P1 69649 (Frost Breath) | - | 331-631 |
| UNCHAINED_MAGIC | 9s .. 14s (JustEngagedWith); 12s .. 17s (UpdateAI / EVENT_LAND_GROUND) | 30s .. 35s | UNCHAINED_MAGIC 69762 (Unchained Magic) | - | 332-632 |
| ICY_GRIP | 33s + 500ms (JustEngagedWith); 65s .. 70s (UpdateAI / EVENT_BLISTERING_COLD); 35s .. 40s (UpdateAI / EVENT_LAND_GROUND); 35s .. 40s (UpdateAI / EVENT_THIRD_PHASE_CHECK); 8s (UpdateAI / EVENT_ICE_TOMB) | - | ICY_GRIP 70117 (Icy Grip) | - | 333-654 |
| AIR_MOVEMENT | 0ms (MovementInform / POINT_TAKEOFF) | - | - | - | 420 |
| AIR_MOVEMENT_FAR | 0ms (MovementInform / POINT_AIR_PHASE) | - | - | - | 425 |
| FROST_BOMB | 7s (MovementInform / POINT_AIR_PHASE) | 6s | FROST_BOMB_TRIGGER 69846 (Frost Bomb) | - | 426-622 |
| LAND_GROUND | 0ms (MovementInform / POINT_LAND) | - | - | - | 433 |
| THIRD_PHASE_CHECK | 1s (DamageTaken) | 5s | MYSTIC_BUFFET 70128 (Mystic Buffet) | - | 461-645 |
| UNROOT | 0ms (UpdateAI / EVENT_TAIL_SMASH); 0ms (UpdateAI / EVENT_FROST_BREATH) | - | - | - | 525-534 |
| BLISTERING_COLD | 1s (UpdateAI / EVENT_ICY_GRIP) | - | BLISTERING_COLD 70123 (Blistering Cold) | - | 549-555 |
| ICE_TOMB | 7s (UpdateAI / EVENT_ICY_GRIP); 7s .. 10s (UpdateAI / EVENT_THIRD_PHASE_CHECK) | 18s .. 22s | ICE_TOMB_DUMMY 69675 (Ice Tomb), FROST_BEACON 70126 (Frost Beacon) | Random, LastPhaseIceTombTargetSelector | 551-656 |
| BLISTERING_COLD_YELL | 5s (UpdateAI / EVENT_BLISTERING_COLD) | - | - | - | 556 |
| LAND | 5500ms (UpdateAI / EVENT_FROST_BOMB) | - | - | - | 620 |

#### npc_spinestalker

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| BELLOWING_ROAR | 20s .. 25s (Reset) | 25s .. 30s | BELLOWING_ROAR 36922 (Bellowing Roar) | - | 1202-1283 |
| CLEAVE_SPINESTALKER | 10s .. 15s (Reset) | 10s .. 15s | CLEAVE_SPINESTALKER 40505 (Cleave) | - | 1203-1287 |
| TAIL_SWEEP | 8s .. 12s (Reset) | 22s .. 25s | TAIL_SWEEP 71370 (Tail Sweep) | - | 1204-1291 |

#### npc_rimefang

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| FROST_BREATH_RIMEFANG | 12s .. 15s (Reset) | 20s .. 25s; 5s | FROST_BREATH 71386 (Frost Breath) | - | 1335-1436 |
| ICY_BLAST | 30s .. 35s (Reset) | Milliseconds(uint32(moveTime) + urand(60000, 70000)) | - | - | 1336-1456 |
| ICY_BLAST_CAST | Milliseconds(uint32(moveTime) + 250) (UpdateAI / EVENT_ICY_BLAST) | 3s | ICY_BLAST 71376 (Icy Blast) | Random | 1457-1468 |

#### npc_sindragosa_trash

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| FROSTWARDEN_ORDER_WHELP | 3s (Reset) | 3s | ORDER_WHELP 71357 (Order Whelp) | - | 1582-1646 |
| CONCUSSIVE_SHOCK | 8s .. 10s (Reset) | 10s .. 13s | CONCUSSIVE_SHOCK 71337 (Concussive Shock) | - | 1583-1650 |
| WHELP_FROST_BLAST | 3s .. 6s (Reset) | 5s .. 8s | 71361 (Frost Blast) | - | 1586-1654 |

### Health checks

- boss_sindragosa / DamageTaken: HealthAbovePct 35 (L457)
- boss_sindragosa / DamageTaken: HealthAbovePct 20 (L466)

### Summons in the script

- IceTombSummonEvent / Execute: if (TempSummon* summon = sindragosa->SummonCreature(NPC_ICE_TOMB, pos)) (L217)
- IceTombSummonEvent / Execute: if (GameObject* go = summon->SummonGameObject(GO_ICE_BLOCK, pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), pos.GetOrientation(), 0.0f,... (L221)
- spell_rimefang_icy_blast / HandleTriggerMissile: if (TempSummon* summon = GetCaster()->SummonCreature(NPC_ICY_BLAST, *pos, TEMPSUMMON_TIMED_DESPAWN, 40000)) (L1513)

### Casts outside the timers

- FrostBombExplosion / Execute: FROST_BOMB 69845 (Frost Bomb) (L190)
- IceTombSummonEvent / Execute: ICE_TOMB_UNTARGETABLE 69700 (Ice Tomb) (L220)
- boss_sindragosa / Reset: TANK_MARKER 71039 (Tank Marker) (L286)
- boss_sindragosa / JustDied: FROST_INFUSION_CREDIT 72289 (Frost Infusion Quest Credit) [if (Is25ManRaid() && me->HasAura(SPELL_SHADOWS_FATE))] (L301)
- boss_sindragosa / JustEngagedWith: instance->DoCastSpellOnPlayers(LIGHT_S_HAMMER_TELEPORT); (L316)
- boss_sindragosa / JustEngagedWith: FROST_AURA 70084 (Frost Aura) (L339)
- boss_sindragosa / JustEngagedWith: PERMAEATING_CHILL 70109 (Permeating Chill) (L340)
- boss_sindragosa / DoAction: SINDRAGOSA_S_FURY 70608 (Sindragosa's Fury) (L390)
- boss_sindragosa / MovementInform / POINT_AIR_PHASE: ICE_TOMB_TARGET 69712 (Ice Tomb) (L423)
- npc_ice_tomb / UpdateAI: ASPHYXIATION 71665 (Asphyxiation) (L754)
- spell_sindragosa_instability_aura / OnRemove: BACKLASH 69770 (Backlash) (L914)
- spell_sindragosa_icy_grip / HandleScript: ICY_GRIP_JUMP 70122 (Icy Grip) (L938)
- spell_sindragosa_frost_beacon_aura / PeriodicTick: ICE_TOMB_DAMAGE 70157 (Ice Tomb) (L990)
- spell_sindragosa_soul_preservation_aura / PeriodicTick: 72466 (Soul Preservation) [if (GetStackAmount() >= (s->GetMap()->Is25ManRaid() ? 75 : 30))] (L1153)
- npc_rimefang / JustEngagedWith: FROST_AURA_RIMEFANG 71387 (Frost Aura) (L1414)
- spell_rimefang_icy_blast / HandleTriggerMissile: ICY_BLAST_AREA 71380 (Icy Blast) (L1514)
- spell_frostwarden_handler_order_whelp / HandleForcedCast: Acore::Containers::SelectRandomContainerElement(unitList)->CastSpell(GetHitUnit(), uint32(GetEffectValue()), true); (L1723)
- spell_sindragosa_frost_breath / HandleInfusion: FROST_IMBUED_BLADE 72290 (Frost-Imbued Blade) (L1797)
- spell_sindragosa_frost_breath / HandleInfusion: FROST_INFUSION 72292 (Frost Infusion) (L1800)

### Target picks outside the timers

- spell_sindragosa_unchained_magic / FilterTargets: healList.remove_if(UnchainedMagicTargetSelector(false)); (L871)
- spell_sindragosa_unchained_magic / FilterTargets: dpsList.remove_if(UnchainedMagicTargetSelector(true)); (L874)
- spell_frostwarden_handler_order_whelp / HandleForcedCast: unitList.remove_if(OrderWhelpTargetSelector(creature)); (L1718)

### Unit states set in the script (aura states, immunities, flags)

- boss_sindragosa / boss_sindragosaAI: me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_HASTE_SPELLS, true); (L273)
- boss_sindragosa / DoAction: me->SetDisableGravity(true); (L380)
- boss_sindragosa / DoAction: me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE); (L382)
- boss_sindragosa / MovementInform / POINT_FROSTWYRM_LAND: me->SetDisableGravity(false); (L411)
- boss_sindragosa / MovementInform / POINT_FROSTWYRM_LAND: me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE); (L414)
- boss_sindragosa / MovementInform / POINT_LAND_GROUND: me->SetDisableGravity(false); (L438)
- boss_sindragosa / UpdateAI / EVENT_TAIL_SMASH: me->SetControlled(true, UNIT_STATE_ROOT); (L521)
- boss_sindragosa / UpdateAI / EVENT_FROST_BREATH: me->SetControlled(true, UNIT_STATE_ROOT); (L530)
- boss_sindragosa / UpdateAI / EVENT_UNROOT: me->SetControlled(false, UNIT_STATE_ROOT); (L539)
- boss_sindragosa / UpdateAI / EVENT_AIR_PHASE: me->SetControlled(false, UNIT_STATE_ROOT); (L571)
- boss_sindragosa / UpdateAI / EVENT_AIR_PHASE: me->SetDisableGravity(true); (L582)
- npc_spinestalker / Reset: me->SetDisableGravity(true); (L1209)
- npc_spinestalker / JustReachedHome: me->SetDisableGravity(false); (L1219)
- npc_spinestalker / DoAction: me->SetImmuneToPC(true); (L1247)
- npc_spinestalker / MovementInform: me->SetDisableGravity(false); (L1263)
- npc_spinestalker / MovementInform: me->SetImmuneToPC(false); (L1266)
- npc_rimefang / Reset: me->SetDisableGravity(true); (L1342)
- npc_rimefang / JustReachedHome: me->SetDisableGravity(false); (L1352)
- npc_rimefang / DoAction: me->SetImmuneToPC(true); (L1380)
- npc_rimefang / MovementInform: me->SetDisableGravity(false); (L1398, L1405)
- npc_rimefang / MovementInform: me->SetImmuneToPC(false); (L1401)
- npc_rimefang / UpdateAI / EVENT_ICY_BLAST: me->SetDisableGravity(true); (L1448)

### Delayed events (no cast to observe)

- boss_sindragosa / DoAction: me->m_Events.AddEventAtOffset(new FrostwyrmLandEvent(*me, SindragosaLandPos), Milliseconds(uint32(moveTime) + 250)); (L385)
- boss_sindragosa / JustSummoned: summon->m_Events.AddEventAtOffset(new FrostBombExplosion(summon, me->GetGUID()), 5500ms); (L479)
- spell_sindragosa_ice_tomb_trap_aura / AfterApply: GetTarget()->m_Events.AddEventAtOffset(new IceTombSummonEvent(GetTarget(), c->GetGUID()), 500ms); (L1081)
- npc_spinestalker / DoAction: me->m_Events.AddEventAtOffset(new FrostwyrmLandEvent(*me, SpinestalkerLandPos), Milliseconds(uint32(moveTime) + 250)); (L1249)
- npc_rimefang / DoAction: me->m_Events.AddEventAtOffset(new FrostwyrmLandEvent(*me, RimefangLandPos), Milliseconds(uint32(moveTime) + 250)); (L1382)

### Raid-mode constants

- boss_sindragosa / MovementInform / POINT_AIR_PHASE: me->CastCustomSpell(SPELL_ICE_TOMB_TARGET, SPELLVALUE_MAX_TARGETS, RAID_MODE<int32>(2, 5, 2, 6), nullptr); (L423)
- npc_rimefang / UpdateAI / EVENT_ICY_BLAST: _icyBlastCounter = RAID_MODE<uint8>(5, 7, 6, 8); (L1440)

### Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values: the real grab runs wider by both units' object size. Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. `core` lines are every mention of the id under src/server/game (corrections, special cases).

#### ASPHYXIATION 71665 Asphyxiation
- school physical, cast 0 ms, duration until removed
- attributes 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 3:IGNORE_CASTER_MODIFIERS, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 APPLY_AURA, PERIODIC_DAMAGE_PERCENT, value 8, tgt UNIT_CASTER, every 1 s

#### BACKLASH 69770 Backlash
Ids: 10N 69770, 25N 71044, 10H 71045, 25H 71046
- school arcane, cast 0 ms
- attributes 2:CANT_CRIT, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 SCHOOL_DAMAGE, value 1, tgt UNIT_CASTER, r 20 yd in 10H/25H

#### BELLOWING_ROAR 36922 Bellowing Roar
- school physical, cast 2.5 s, duration 4 s, mechanic FEAR
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 APPLY_AURA, MOD_FEAR, value 1, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 35 yd

#### BERSERK 26662 Berserk
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 500, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 150, tgt UNIT_CASTER
  - e3 APPLY_AURA, LINKED, tgt UNIT_CASTER, triggers 64112

#### BIRTH_NO_VISUAL 40031 Birth - No Visual (Instant Spawn)
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG
  - e1 SPAWN, tgt UNIT_CASTER

#### BLISTERING_COLD 70123 Blistering Cold
Ids: 10N 70123, 25N 71047, 10H 71048, 25H 71049
- school frost, cast 5 s
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 10N 30000 / 25N 35000 / 10H 45000 / 25H 60000, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 25 yd

#### CLEAVE 19983 Cleave
- school physical, cast 0 ms, range 5 yd
- attributes 0:ON_NEXT_SWING_NO_DAMAGE, 0:IS_ABILITY, 0:DO_NOT_SHEATH, 1:NO_REDIRECTION, 1:NO_REFLECTION, 5:MELEE_CHAIN_TARGETING, 5:TREAT_AS_AREA_EFFECT
  - e1 WEAPON_DAMAGE, value 50, tgt UNIT_TARGET_ENEMY, chain 10

#### CLEAVE_SPINESTALKER 40505 Cleave
- school physical, cast 0 ms, range 5 yd
- attributes 0:ON_NEXT_SWING_NO_DAMAGE, 0:IS_ABILITY, 0:DO_NOT_SHEATH, 5:MELEE_CHAIN_TARGETING, 5:TREAT_AS_AREA_EFFECT
  - e1 WEAPON_PERCENT_DAMAGE, value 110, tgt UNIT_TARGET_ENEMY, chain 2

#### CONCUSSIVE_SHOCK 71337 Concussive Shock
Ids: 10N 71337, 25N 71338, 10H 71337, 25H 71338
- school physical, cast 1.8 s
- attributes 0:DO_NOT_SHEATH
  - e1 SCHOOL_DAMAGE, value 10N 5700..6300 / 25N 8550..9450 / 10H 5700..6300 / 25H 8550..9450, tgt DEST_CASTER/UNIT_DEST_AREA_ENEMY
  - e2 KNOCK_BACK, value 10N 100 / 25N 25 / 10H 100 / 25H 25, tgt UNIT_DEST_AREA_ENEMY, r 10 yd, misc 100

#### FOCUS_FIRE 71350 Focus Fire
- school physical, cast 1 s, duration 12 s, range 50000 yd
- attributes 0:ALLOW_WHILE_MOUNTED, 0:AURA_IS_DEBUFF, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 0:NO_AURA_CANCEL, 1:ALLOW_WHILE_STEALTHED, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 2:ALLOW_WHILE_INVISIBLE, 2:NOT_AN_ACTION, 3:ONLY_ON_PLAYER, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 4:SUPPRESS_WEAPON_PROCS, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 5:AURA_UNIQUE_PER_CASTER, 6:NOT_AN_ATTACK, 6:NO_AURA_LOG, 6:ALLOW_WHILE_RIDING_VEHICLE, 6:IGNORE_PHASE_SHIFT
  - e1 APPLY_AURA, PERIODIC_DUMMY, value 2, tgt UNIT_TARGET_ENEMY, every 12 s
  - e2 SCRIPT_EFFECT, value 5000000, tgt UNIT_TARGET_ENEMY
- script spell_frostwarden_handler_focus_fire

#### FROST_AURA 70084 Frost Aura
Ids: 10N 70084, 25N 71050, 10H 71051, 25H 71052
- school frost, cast 0 ms, duration until removed
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 5:TREAT_AS_AREA_EFFECT
  - e1 APPLY_AREA_AURA_ENEMY, PERIODIC_DAMAGE, value 10N 3000 / 25N 4500 / 10H 4500 / 25H 6000, tgt UNIT_CASTER, r 80 yd, every 3 s
- core src/server/game/Spells/SpellInfoCorrections.cpp:3088 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Attributes &= ~SPELL_ATTR0_NO_IMMUNITIES;`

#### FROST_AURA_RIMEFANG 71387 Frost Aura
- school frost, cast 0 ms, duration until removed
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AREA_AURA_ENEMY, PERIODIC_DAMAGE, value 1200, tgt UNIT_CASTER, r 100 yd, every 2 s

#### FROST_BEACON 70126 Frost Beacon
- school physical, cast 0 ms, duration 7 s, range 200 yd
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_TARGET_ENEMY, every 7 s, triggers 70159
- script spell_sindragosa_frost_beacon_aura

#### FROST_BOMB 69845 Frost Bomb
Ids: 10N 69845, 25N 71053, 10H 71054, 25H 71055
- school frost, cast 0 ms, range 50000 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER, 4:NO_CAST_LOG, 5:ALWAYS_AOE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 10N 23563..26437 / 25N 23563..26437 / 10H 188500..211500 / 25H 188500..211500, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 500 yd

#### FROST_BOMB_TRIGGER 69846 Frost Bomb
- school frost, cast 1 s, duration 20 s, range 50000 yd, speed 8 yd/s
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt DEST_DEST, r 0 yd
  - e2 SUMMON, tgt DEST_DEST, summons 37186
- core src/server/game/Spells/SpellInfoCorrections.cpp:3076 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Speed = 0.0f; // This spell's summon happens instantly`

#### FROST_BOMB_VISUAL 70022 Frost Bomb Targeting Visual
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 5:ALWAYS_SHOW_GROUND_TEXTURE
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### FROST_BREATH 71386 Frost Breath
- school frost, cast 1 s, duration 4 s, range 30 yd, mechanic STUN, dispel MAGIC
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 SCHOOL_DAMAGE, value 17000..23000, tgt UNIT_CONE_ENEMY_24, r 100 yd, cone 60° (spell_cone)
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value -75, tgt UNIT_CONE_ENEMY_24, r 30 yd, cone 60° (spell_cone)

#### FROST_BREATH_P1 69649 Frost Breath
Ids: 10N 69649, 25N 71056, 10H 71057, 25H 71058
- school frost, cast 1.5 s, duration 90 s, range 5 yd, stacks 6
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 SCHOOL_DAMAGE, value 10N 27750..32250 / 25N 37000..43000 / 10H 37000..43000 / 25H 55500..64500, tgt UNIT_CONE_ENEMY_24, r 60 yd, cone 75° (spell_cone) in 10N, cone 24° in 25N/10H/25H
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value -50, tgt UNIT_CONE_ENEMY_24, r 60 yd, cone 75° (spell_cone) in 10N, cone 24° in 25N/10H/25H
  - e3 APPLY_AURA, MOD_DECREASE_SPEED, value -15, tgt UNIT_CONE_ENEMY_24, r 60 yd, cone 75° (spell_cone) in 10N, cone 24° in 25N/10H/25H, mechanic SNARE
- script spell_sindragosa_frost_breath
- spell_custom_attr IGNORE_BINARY

#### FROST_BREATH_P2 73061 Frost Breath
Ids: 10N 73061, 25N 73062, 10H 73063, 25H 73064
- school frost, cast 1.5 s, duration 10 s, range 5 yd, stacks 6
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 1:NO_REDIRECTION, 1:NO_REFLECTION
  - e1 SCHOOL_DAMAGE, value 10N 27750..32250 / 25N 37000..43000 / 10H 37000..43000 / 25H 46250..53750, tgt UNIT_CONE_ENEMY_24, r 60 yd, cone 75° (spell_cone) in 10N, cone 24° in 25N/10H/25H
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value -50, tgt UNIT_CONE_ENEMY_24, r 60 yd, cone 75° (spell_cone) in 10N, cone 24° in 25N/10H/25H
- script spell_sindragosa_frost_breath
- spell_custom_attr IGNORE_BINARY

#### FROST_IMBUED_BLADE 72290 Frost-Imbued Blade
- school physical, cast 0 ms, duration 360 s
- attributes 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 0:NO_AURA_CANCEL, 1:ALLOW_WHILE_STEALTHED, 2:ALLOW_WHILE_INVISIBLE, 2:ALLOW_WHILE_NOT_SHAPESHIFTED, 4:ALLOW_CAST_WHILE_CASTING, 4:AURA_IS_BUFF, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### FROST_INFUSION 72292 Frost Infusion
- school frost, cast 0 ms, duration 600 s, stacks 4
- attributes 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 5:DO_NOT_DISPLAY_DURATION
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 463..537, tgt UNIT_CASTER, every 1 s

#### FROST_INFUSION_CREDIT 72289 Frost Infusion Quest Credit
- school physical, cast 0 ms
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 0:NO_IMMUNITIES, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 4:ALLOW_CAST_WHILE_CASTING
  - e1 QUEST_COMPLETE, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, misc 24757
- core src/server/game/Spells/SpellInfoCorrections.cpp:3005 SpellMgr::LoadSpellInfoCorrections: `72289 // Frost Infusion Quest Credit (Sindragosa)`

#### ICE_TOMB_DAMAGE 70157 Ice Tomb
- school frost, cast 0 ms, duration until removed, range 200 yd
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 5:AI_DOESNT_FACE_TARGET
  - e1 SCHOOL_DAMAGE, value 15600..16400, tgt DEST_TARGET_ENEMY/UNIT_DEST_AREA_ENEMY, r 10 yd
  - e2 APPLY_AURA, MOD_STUN, tgt DEST_TARGET_ENEMY/UNIT_DEST_AREA_ENEMY, r 10 yd
  - e3 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt DEST_TARGET_ENEMY/UNIT_DEST_AREA_ENEMY, r 10 yd, every 1 s
- script spell_sindragosa_ice_tomb_trap

#### ICE_TOMB_DUMMY 69675 Ice Tomb
- school frost, cast 1 s, range 200 yd, speed 15 yd/s
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt UNIT_TARGET_ENEMY

#### ICE_TOMB_TARGET 69712 Ice Tomb
- school frost, cast 1 s
- attributes 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd
- script spell_sindragosa_ice_tomb, spell_sindragosa_ice_tomb_dummy, spell_sindragosa_ice_tomb_filter

#### ICE_TOMB_UNTARGETABLE 69700 Ice Tomb
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 1:ALLOW_WHILE_STEALTHED, 1:NO_AURA_ICON, 2:ALLOW_WHILE_INVISIBLE, 2:ALLOW_WHILE_NOT_SHAPESHIFTED, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_TAKEN, value -99, tgt UNIT_CASTER, misc 16
  - e2 APPLY_AURA, MOD_UNATTACKABLE, tgt UNIT_CASTER

#### ICY_BLAST 71376 Icy Blast
- school frost, cast 1.5 s, range 200 yd, speed 15 yd/s
  - e1 TRIGGER_MISSILE, tgt DEST_TARGET_ENEMY, r 15 yd, triggers 71377
  - e2 TRIGGER_MISSILE, tgt DEST_TARGET_ENEMY, r 15 yd, triggers 71382
- script spell_rimefang_icy_blast

#### ICY_BLAST_AREA 71380 Icy Blast
Ids: 10N 71380, 25N 71381, 10H 71380, 25H 71381
- school frost, cast 0 ms, duration 60 s, range 50000 yd
- attributes 0:AURA_IS_DEBUFF, 5:ALWAYS_SHOW_GROUND_TEXTURE
  - e1 PERSISTENT_AREA_AURA, MOD_DECREASE_SPEED, value -75, tgt DEST_CASTER/DEST_DYNOBJ_ENEMY, r 7 yd
  - e2 PERSISTENT_AREA_AURA, PERIODIC_DAMAGE, value 10N 5550..6450 / 25N 7400..8600 / 10H 5550..6450 / 25H 7400..8600, tgt DEST_CASTER/DEST_DYNOBJ_ENEMY, r 7 yd, every 2 s

#### ICY_GRIP 70117 Icy Grip
- school physical, cast 0 ms, range 30 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER, 3:ALWAYS_HIT, 7:NO_ATTACK_MISS
  - e1 SCRIPT_EFFECT, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 100 yd
- script spell_sindragosa_icy_grip

#### ICY_GRIP_JUMP 70122 Icy Grip
- school physical, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 1:ALLOW_WHILE_STEALTHED, 2:ALLOW_WHILE_INVISIBLE, 2:ALLOW_WHILE_NOT_SHAPESHIFTED, 3:ALLOW_AURA_WHILE_DEAD, 4:NO_CAST_LOG, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 JUMP, tgt UNIT_TARGET_ANY, multiple 3
- script spell_sindragosa_icy_grip_jump

#### INSTABILITY 69766 Instability
- school arcane, cast 0 ms, duration 5 s, stacks 99
- attributes 0:AURA_IS_DEBUFF, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:CANT_CRIT, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:IGNORE_CASTER_MODIFIERS, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 APPLY_AURA, DUMMY, value 2000, tgt UNIT_CASTER
- script spell_sindragosa_instability_aura

#### MYSTIC_BUFFET 70128 Mystic Buffet
- school arcane, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 6:NO_AURA_LOG
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 6 s, triggers 70127

#### ORDER_WHELP 71357 Order Whelp
- school physical, cast 0 ms
  - e1 FORCE_CAST, value 71350, tgt DEST_CASTER/UNIT_DEST_AREA_ENEMY, triggers 71356
- script spell_frostwarden_handler_order_whelp
- core src/server/game/Spells/SpellInfoCorrections.cpp:3053 SpellMgr::LoadSpellInfoCorrections: `71357 // Order Whelp`

#### PERMAEATING_CHILL 70109 Permeating Chill
- school physical, cast 0 ms, duration until removed
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 5 s, triggers 70107

#### SHADOWS_FATE 71169 Shadow's Fate
- school physical, cast 0 ms, duration until removed, range 50000 yd, proc mask 0x1000000 chance 100 charges 0
- attributes 0:DO_NOT_LOG, 2:DO_NOT_REPORT_SPELL_FAILURE, 3:NOT_A_PROC, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALLOW_AURA_WHILE_DEAD, 4:ALLOW_CAST_WHILE_CASTING, 4:SUPPRESS_WEAPON_PROCS, 5:NOT_ON_PLAYER, 5:NOT_ON_PLAYER_CONTROLLED_NPC
  - e1 APPLY_AURA, DUMMY, tgt UNIT_TARGET_ENEMY
- script spell_item_shadows_fate
- core src/server/game/Spells/SpellInfoCorrections.cpp:2842 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx3 |= SPELL_ATTR3_DOT_STACKING_RULE;`

#### SINDRAGOSA_S_FURY 70608 Sindragosa's Fury
- school frost, cast 0 ms, duration 10 s, range 50000 yd, speed 120 yd/s
- attributes 0:DO_NOT_LOG, 0:WEARER_CASTS_PROC_TRIGGER, 0:ALLOW_CAST_WHILE_DEAD, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 0:NO_AURA_CANCEL, 1:ALLOW_WHILE_STEALTHED, 1:NO_THREAT, 1:NO_AURA_ICON, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 2:ALLOW_WHILE_INVISIBLE, 2:ALLOW_WHILE_NOT_SHAPESHIFTED, 2:NOT_AN_ACTION, 3:ONLY_ON_PLAYER, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALLOW_AURA_WHILE_DEAD, 4:ALLOW_CAST_WHILE_CASTING, 4:SUPPRESS_WEAPON_PROCS, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:NOT_AN_ATTACK, 6:ALLOW_WHILE_RIDING_VEHICLE, 6:IGNORE_PHASE_SHIFT
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 2 s, triggers 70598

#### TAIL_SMASH 71077 Tail Smash
- school physical, cast 1 s, range 45 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 11250..18750, tgt DEST_DEST_BACK/UNIT_DEST_AREA_ENEMY, r 20 yd
  - e2 KNOCK_BACK, value 150, tgt DEST_DEST_BACK/UNIT_DEST_AREA_ENEMY, r 20 yd, misc 300
- core src/server/game/Spells/SpellInfoCorrections.cpp:3066 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx2 |= SPELL_ATTR2_IGNORE_LINE_OF_SIGHT; spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_CASTER_BACK); spellInfo->Effects[EFFECT_0].TargetB = SpellIm...`

#### TAIL_SWEEP 71370 Tail Sweep
Ids: 10N 71369, 25N 71370, 10H 71369, 25H 71370
- school physical, cast 0 ms, range 30 yd, mechanic STUN
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 3750..6250 / 25N 5250..8750 / 10H 3750..6250 / 25H 5250..8750, tgt UNIT_CONE_ENEMY_24, r 30 yd, rear cone 278° (spell_cone) in 10N/10H, rear cone 24° in 25N/25H
  - e2 KNOCK_BACK, value 75, tgt UNIT_CONE_ENEMY_24, r 30 yd, rear cone 278° (spell_cone) in 10N/10H, rear cone 24° in 25N/25H, misc 150

#### TANK_MARKER 71039 Tank Marker
- school physical, cast 0 ms, proc mask 0x4 chance 100 charges 0
- attributes 0:PASSIVE, 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, value 1, tgt UNIT_CASTER, triggers 71038

#### TANK_MARKER_AURA 71038 Tank Marker
- school physical, cast 0 ms, duration 30 s, range 50000 yd
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, DUMMY, value 1, tgt UNIT_TARGET_ENEMY

#### UNCHAINED_MAGIC 69762 Unchained Magic
- school arcane, cast 0 ms, duration 30 s, range 50000 yd, proc mask 0x14000 chance 101 charges 0
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd, triggers 69766
- spell_proc: SpellTypeMask 0, ProcFlags 87040, Chance 0, Cooldown 100
- script spell_gen_allow_proc_from_spells_with_cost, spell_sindragosa_unchained_magic

#### UNSATED_CRAVING 71168 Unsated Craving
- school physical, cast 0 ms, proc mask 0x11154 chance 100 charges 0
- attributes 0:PASSIVE, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 0:NO_AURA_CANCEL, 1:AURA_STAYS_AFTER_COMBAT, 2:ALLOW_WHILE_INVISIBLE, 3:ALLOW_AURA_WHILE_DEAD, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_CASTER, triggers 71169
- script spell_item_unsated_craving

#### 72466 Soul Preservation
- school nature, cast 0 ms, duration until removed, range 50000 yd, stacks 99
- attributes 0:NO_IMMUNITIES, 1:NO_THREAT, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 3:DO_NOT_DISPLAY_RANGE, 4:ALLOW_CAST_WHILE_CASTING, 4:AURA_IS_BUFF
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### 71361 Frost Blast
Ids: 10N 71361, 25N 71362, 10H 71361, 25H 71362
- school frost, cast 2 s, duration 4 s, range 20 yd, speed 24 yd/s, dispel MAGIC
- attributes 0:NOT_SHAPESHIFTED
  - e1 SCHOOL_DAMAGE, value 10N 3060..4140 / 25N 4760..6440 / 10H 3060..4140 / 25H 4760..6440, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, MOD_DECREASE_SPEED, value -50, tgt UNIT_TARGET_ENEMY, mechanic SNARE

#### 64112 Berserk
From 26662 effect 3 trigger.
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_INCREASE_SPEED, value 150, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MECHANIC_IMMUNITY_MASK, tgt UNIT_CASTER, misc 1630
  - e3 APPLY_AURA, MOD_SCALE, value 25, tgt UNIT_CASTER
- core src/server/game/Spells/SpellInfo.cpp:2383 SpellInfo::_LoadImmunityInfo: `if (Id == 64112)`

#### 70159 Ice Tomb
From 70126 effect 1 trigger.
- school shadow, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 1:ALLOW_WHILE_STEALTHED, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 2:ALLOW_WHILE_INVISIBLE, 2:ALLOW_WHILE_NOT_SHAPESHIFTED, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 SCRIPT_EFFECT, value 70157, tgt UNIT_NEARBY_ENTRY
- spell_dbc row replaces the DBC

#### 71377 Icy Blast
From 71376 effect 1 trigger.
Ids: 10N 71377, 25N 71378, 10H 71377, 25H 71378
- school frost, cast 0 ms, range 50000 yd
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:CANT_CRIT
  - e1 SCHOOL_DAMAGE, value 10N 4813..6187 / 25N 7875..10125 / 10H 4813..6187 / 25H 7875..10125, tgt UNIT_DEST_AREA_ENEMY, r 7 yd

#### 71382 Summon Icy Blast
From 71376 effect 2 trigger.
- school frost, cast 0 ms, duration 60 s, range 50000 yd
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT
- spell_dbc row replaces the DBC

#### 70127 Mystic Buffet
From 70128 effect 1 trigger.
Ids: 10N 70127, 25N 72528, 10H 72529, 25H 72530
- school arcane, cast 0 ms, duration 8 s, stacks 99
- attributes 0:NO_IMMUNITIES
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_TAKEN, value 10N 10 / 25N 15 / 10H 20 / 25H 20, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd, misc 126
  - e2 APPLY_AURA, PERIODIC_DUMMY, every 4 s
- script spell_sindragosa_mystic_buffet
- core src/server/game/Spells/SpellInfoCorrections.cpp:3082 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_1].Effect = 0; // remove obsolete spell effect with no targets`

#### 71356 Spelldifficulty_dbc id:2108 spellid0 serverside spell
From 71357 effect 1 trigger.
Ids: 10N 71356, 25N 71803, 10H 71356, 25H 71803
- school -, cast 0 ms
- spell_dbc row replaces the DBC

#### 70107 Permeating Chill
From 70109 effect 1 trigger.
- school physical, cast 0 ms, duration 8 s, proc mask 0x54 chance 20 charges 0
- attributes 0:DO_NOT_LOG, 0:WEARER_CASTS_PROC_TRIGGER, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 5:DO_NOT_DISPLAY_DURATION, 6:NO_AURA_LOG
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 200 yd, triggers 70106
- script spell_sindragosa_permeating_chill_aura

#### 70598 Sindragosa's Fury
From 70608 effect 1 trigger.
- school frost, cast 0 ms, range 50000 yd, speed 120 yd/s
- attributes 0:ALLOW_CAST_WHILE_DEAD, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 0:NO_AURA_CANCEL, 1:ALLOW_WHILE_STEALTHED, 1:NO_THREAT, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 2:ALLOW_WHILE_INVISIBLE, 2:ALLOW_WHILE_NOT_SHAPESHIFTED, 2:NOT_AN_ACTION, 3:ONLY_ON_PLAYER, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALLOW_AURA_WHILE_DEAD, 4:ALLOW_CAST_WHILE_CASTING, 4:SUPPRESS_WEAPON_PROCS, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:NOT_AN_ATTACK, 6:ALLOW_WHILE_RIDING_VEHICLE, 6:IGNORE_PHASE_SHIFT
  - e1 DUMMY, tgt DEST_CHANNEL_CASTER, r 50000 yd
  - e2 DUMMY, value 100000, tgt DEST_DEST/UNIT_DEST_AREA_ENTRY, r 500 yd
- script spell_sindragosa_s_fury
- core src/server/game/Spells/SpellInfoCorrections.cpp:3060 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_DEST_DEST);`

#### 70106 Chilled to the Bone
From 70107 effect 1 trigger.
- school frost, cast 0 ms, duration 8 s, stacks 99
- attributes 0:AURA_IS_DEBUFF
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 1000, tgt UNIT_CASTER, every 2 s

### Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 36853 | Sindragosa | 10N | 11,156,000 | 8.75 | 16.00 | 1.5 s | 81.6 | - | Ground 1, Swim 1, Flight 2 | boss_sindragosa |
| 38265 | Sindragosa | 25N | 38,348,750 | 8.75 | 16.00 | 1.5 s | 158.7 | - | Ground 1, Swim 1, Flight 2 | - |
| 38266 | Sindragosa | 10H | 13,945,000 | 8.75 | 16.00 | 1.5 s | 121.5 | - | Ground 1, Swim 1, Flight 2 | - |
| 38267 | Sindragosa | 25H | 46,018,500 | 8.75 | 16.00 | 1.5 s | 342.7 | - | Ground 1, Swim 1, Flight 2 | - |
| 36980 | Ice Tomb | 10N | 113,400 | 2.50 | 7.00 | 2 s | 1 | - | - | npc_ice_tomb |
| 38320 | Ice Tomb | 25N | 453,600 | 2.50 | 7.00 | 2 s | 1 | - | - | - |
| 38321 | Ice Tomb | 10H | 113,400 | 2.50 | 7.00 | 2 s | 1 | - | - | - |
| 38322 | Ice Tomb | 25H | 453,600 | 2.50 | 7.00 | 2 s | 1 | - | - | - |
| 37129 | Crok Scourgebane | 10N | 278,900 | 2.50 | 8.00 | 2 s | 33.7 | - | - | npc_crok_scourgebane |
| 38000 | Crok Scourgebane | 25N | 1,045,875 | 2.50 | 8.00 | 2 s | 67.4 | - | - | - |
| 37129 | Crok Scourgebane | 10H | 278,900 | 2.50 | 8.00 | 2 s | 33.7 | - | - | npc_crok_scourgebane |
| 38000 | Crok Scourgebane | 25H | 1,045,875 | 2.50 | 8.00 | 2 s | 67.4 | - | - | - |
| 37186 | Frost Bomb | 10N | 4,274 | 2.50 | 8.00 | 2 s | 1 | IMMUNE_TO_NPC, NOT_SELECTABLE | Flight 1 | - |
| 37531 | Frostwarden Handler | 10N | 1,134,000 | 2.50 | 10.00 | 2 s | 25 | - | - | npc_sindragosa_trash |
| 38139 | Frostwarden Handler | 25N | 3,780,000 | 2.50 | 10.00 | 2 s | 157.9 | - | - | - |
| 37531 | Frostwarden Handler | 10H | 1,134,000 | 2.50 | 10.00 | 2 s | 25 | - | - | npc_sindragosa_trash |
| 38139 | Frostwarden Handler | 25H | 3,780,000 | 2.50 | 10.00 | 2 s | 157.9 | - | - | - |
| 37532 | Frostwing Whelp | 10N | 126,000 | 2.50 | 8.00 | 2 s | 10 | - | - | npc_sindragosa_trash |
| 38151 | Frostwing Whelp | 25N | 252,000 | 2.50 | 8.00 | 2 s | 14 | - | - | - |
| 37532 | Frostwing Whelp | 10H | 126,000 | 2.50 | 8.00 | 2 s | 10 | - | - | npc_sindragosa_trash |
| 38151 | Frostwing Whelp | 25H | 252,000 | 2.50 | 8.00 | 2 s | 14 | - | - | - |
| 38223 | Icy Blast | 10N | 7,624 | 2.50 | 8.00 | 2 s | 1 | NOT_SELECTABLE | Flight 1 | - |

Immunities (`creature_immunities`):

- Sindragosa 36853, Sindragosa 38265, Sindragosa 38266, Sindragosa 38267, Frostwarden Handler 37531, Frostwarden Handler 38139: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,INTERRUPT,DAZE,SAPPED; effects KNOCK_BACK,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST
- Ice Tomb 36980, Ice Tomb 38320, Ice Tomb 38321, Ice Tomb 38322: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,BLEED,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,INTERRUPT,DAZE,SAPPED; effects KNOCK_BACK,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST
- Frostwing Whelp 37532, Frostwing Whelp 38151: mechanics FEAR,HORROR

## Measured: sindragosa

A trace cannot show creature auras, add deaths, or the target of an untargeted triggered instant (docs/systems/observability.md, What a trace cannot tell you). Hit radii are centre to centre from the snapshot before the hit, so they run up to a snapshot's movement wide.

### 25N: 10 pulls, length p50 8:03 (max 10:39)

#### Hostile hits on the raid

Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when half the hits land within 2 yd of its edge: distance past the recorded radius.

| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |
|---|---|---|---|---|---|---|---|---|
| Frost Aura 71050 | Sindragosa 36853 | 2718.0 | 0:03 | 2.9 s/3.0 s/3.1 s | 22/25 | 4,365/4,495 | 27.3/30.0 / 29.8 | - |
| Ice Tomb 70157 | Sindragosa 36853 | 22.3 | 1:01 | 19.4 s/108.5 s/110.4 s | 5/5 | 15,167/17,373 | 87.7/100.5 / 72.6 | - |
| Cleave 19983 | Sindragosa 36853 | 16.1 | 0:13 | 11.3 s/18.6 s/82.0 s | 1/9 | 15,759/21,430 | 14.1/17.5 / 11.7 | - |
| Frost Breath 71056 | Sindragosa 36853 | 13.2 | 0:11 | 20.7 s/24.0 s/65.6 s | 1/3 | 31,907/34,141 | 12.9/18.0 / 4.3 | - |
| Frost Breath 73062 | Sindragosa 36853 | 5.3 | 7:08 | 20.3 s/22.9 s/26.1 s | 1/8 | 45,615/307,036 | 18.0/29.5 / 12.9 | - |
| Tail Smash 71077 | Sindragosa 36853 | 1.0 | 6:47 | 49.3 s/49.3 s/49.7 s | 1/5 | 6,405/9,314 | 16.6/16.7 / 14.9 | - |
| Blistering Cold 71047 | Sindragosa 36853 | 0.3 | 7:35 | -/-/- | 1/1 | 32,252/33,950 | - | - |

#### Hostile casts

| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |
|---|---|---|---|---|
| Permeating Chill 70107 | Sindragosa 36853 | 103.8 | 0:05 | 4.9 s/5.0 s/5.1 s |
| Tank Marker 71038 | Sindragosa 36853 | 76.0 | 0:00 | 1.8 s/3.7 s/12.7 s |
| Cleave 19983 | Sindragosa 36853 | 26.1 | 0:09 | 10.8 s/13.2 s/55.3 s |
| Ice Tomb 69675 | Sindragosa 36853 | 22.8 | 0:54 | 0.0 s/0.0 s/109.9 s |
| Frost Beacon 70126 | Sindragosa 36853 | 22.8 | 0:54 | 0.0 s/0.0 s/109.9 s |
| Ice Tomb 70157 | Sindragosa 36853 | 22.3 | 1:01 | 0.0 s/0.0 s/109.9 s |
| Frost Bomb 69846 | Sindragosa 36853 | 15.6 | 1:00 | 6.0 s/6.1 s/91.9 s |
| Tail Smash 71077 | Sindragosa 36853 | 14.1 | 0:19 | 23.2 s/25.7 s/64.7 s |
| Frost Breath 71056 | Sindragosa 36853 | 12.6 | 0:10 | 20.6 s/23.9 s/65.5 s |
| Mystic Buffet 72528 | Sindragosa 36853 | 11.8 | 7:12 | 5.9 s/6.0 s/6.1 s |
| Unchained Magic 69762 | Sindragosa 36853 | 11.2 | 0:12 | 31.0 s/33.7 s/78.1 s |
| Icy Grip 70117 | Sindragosa 36853 | 5.7 | 0:33 | 66.2 s/108.6 s/113.1 s |
| Blistering Cold 71047 | Sindragosa 36853 | 5.6 | 0:34 | 66.2 s/108.0 s/112.7 s |
| Ice Tomb 69712 | Sindragosa 36853 | 3.9 | 0:53 | 109.9 s/110.0 s/110.7 s |
| Frost Breath 73062 | Sindragosa 36853 | 3.3 | 7:07 | 20.2 s/22.3 s/25.0 s |
| Tank Marker 71039 | Sindragosa 36853 | 1.0 | 8:03 | -/-/- |
| Mystic Buffet 70128 | Sindragosa 36853 | 0.9 | 7:06 | -/-/- |
| Berserk 64112 | Sindragosa 36853 | 0.2 | 9:59 | -/-/- |

#### Units that appear

Waves: first sightings within 3 s. Distance from the boss at first sight.

| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |
|---|---|---|---|---|---|---|
| Ice Tomb 36980 | 16.7 | 1:02 | 109.9 s | 4 | 87.5/99.6 | 652,626 |

#### Speeds while moving (yd/s)

| Unit | Samples | p50 | p90 | max |
|---|---|---|---|---|
| Sindragosa 36853 | 1957 | 16.72 | 35.80 | 40.23 |

#### Hostile hazards (recorded radius)

| Spell | Instances/pull | Radius p10/p50/max |
|---|---|---|
| Spirit Stream 69929 | 3.5 | 6.0/6.0/6.0 |

#### Melee on the raid

| Unit | Swings/pull | Swing p50/p90 | Interval p50 |
|---|---|---|---|
| Sindragosa 36853 (boss) | 78.7 | 15,145/19,656 | 1.89 s |

Traces: 631_289_sindragosa_1797200691.ndjson, 631_276_sindragosa_1797200607.ndjson, 631_231_sindragosa_1797200219.ndjson, 631_242_sindragosa_1797200353.ndjson, 631_245_sindragosa_1797200357.ndjson, 631_239_sindragosa_1797200295.ndjson, 631_235_sindragosa_1797200227.ndjson, 631_225_sindragosa_1797200142.ndjson, 631_237_sindragosa_1797200293.ndjson, 631_229_sindragosa_1797200190.ndjson

### 25H: 10 pulls, length p50 6:24 (max 7:57)

#### Hostile hits on the raid

Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when half the hits land within 2 yd of its edge: distance past the recorded radius.

| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |
|---|---|---|---|---|---|---|---|---|
| Frost Aura 71052 | Sindragosa 36853 | 2072.0 | 0:03 | 2.9 s/3.0 s/3.1 s | 22/25 | 5,820/5,820 | 24.8/42.9 / 31.0 | - |
| Ice Tomb 70157 | Sindragosa 36853 | 21.8 | 1:01 | 87.4 s/110.0 s/110.2 s | 6/6 | 14,660/15,783 | 87.7/100.5 / 72.6 | - |
| Frost Breath 71058 | Sindragosa 36853 | 12.6 | 0:10 | 21.0 s/24.1 s/65.3 s | 1/8 | 48,119/55,930 | 17.0/18.0 / 5.0 | - |
| Cleave 19983 | Sindragosa 36853 | 11.3 | 0:22 | 10.8 s/24.4 s/81.5 s | 1/3 | 33,914/62,841 | 17.4/19.3 / 11.7 | - |
| Tail Smash 71077 | Sindragosa 36853 | 8.2 | 0:44 | 24.2 s/65.4 s/111.3 s | 1/6 | 8,524/13,082 | 22.7/31.6 / 14.7 | - |
| Frost Breath 73064 | Sindragosa 36853 | 1.2 | 6:02 | 22.4 s/22.4 s/22.5 s | 1/6 | 53,215/62,437 | 15.9/54.5 / 11.9 | - |
| Frost Bomb 71055 | Sindragosa 36853 | 0.4 | 1:07 | -/-/- | 1/1 | 191,227/202,865 | - | - |

#### Hostile casts

| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |
|---|---|---|---|---|
| Permeating Chill 70107 | Sindragosa 36853 | 79.7 | 0:05 | 4.9 s/5.0 s/5.1 s |
| Tank Marker 71038 | Sindragosa 36853 | 53.8 | 0:00 | 1.8 s/3.8 s/13.3 s |
| Ice Tomb 69675 | Sindragosa 36853 | 20.8 | 0:54 | 0.0 s/0.0 s/109.9 s |
| Frost Beacon 70126 | Sindragosa 36853 | 20.8 | 0:54 | 0.0 s/0.0 s/109.9 s |
| Ice Tomb 70157 | Sindragosa 36853 | 20.2 | 1:01 | 0.0 s/0.0 s/109.9 s |
| Cleave 19983 | Sindragosa 36853 | 18.8 | 0:09 | 10.7 s/13.2 s/59.4 s |
| Frost Bomb 69846 | Sindragosa 36853 | 13.2 | 1:00 | 6.0 s/6.1 s/91.8 s |
| Frost Breath 71058 | Sindragosa 36853 | 10.9 | 0:09 | 21.0 s/24.1 s/65.3 s |
| Tail Smash 71077 | Sindragosa 36853 | 10.1 | 0:19 | 23.1 s/25.8 s/65.4 s |
| Unchained Magic 69762 | Sindragosa 36853 | 8.5 | 0:10 | 31.0 s/34.8 s/78.0 s |
| Icy Grip 70117 | Sindragosa 36853 | 4.1 | 0:33 | 90.9 s/108.1 s/113.2 s |
| Blistering Cold 71049 | Sindragosa 36853 | 4.1 | 0:34 | 90.9 s/108.2 s/113.3 s |
| Ice Tomb 69712 | Sindragosa 36853 | 3.3 | 0:53 | 109.8 s/110.0 s/110.2 s |
| Mystic Buffet 72530 | Sindragosa 36853 | 2.5 | 5:59 | 5.9 s/6.0 s/6.1 s |
| Tank Marker 71039 | Sindragosa 36853 | 1.0 | 6:24 | -/-/- |
| Frost Breath 73064 | Sindragosa 36853 | 0.8 | 6:02 | 22.4 s/22.5 s/24.2 s |
| Mystic Buffet 70128 | Sindragosa 36853 | 0.6 | 5:53 | -/-/- |

#### Units that appear

Waves: first sightings within 3 s. Distance from the boss at first sight.

| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |
|---|---|---|---|---|---|---|
| Ice Tomb 36980 | 13.9 | 1:02 | 110.0 s | 4 | 87.5/99.6 | 652,626 |

#### Speeds while moving (yd/s)

| Unit | Samples | p50 | p90 | max |
|---|---|---|---|---|
| Sindragosa 36853 | 1686 | 16.40 | 35.61 | 40.22 |

#### Hostile hazards (recorded radius)

| Spell | Instances/pull | Radius p10/p50/max |
|---|---|---|
| Spirit Stream 69929 | 3.5 | 6.0/6.0/6.0 |

#### Melee on the raid

| Unit | Swings/pull | Swing p50/p90 | Interval p50 |
|---|---|---|---|
| Sindragosa 36853 (boss) | 59.8 | 32,160/41,743 | 1.89 s |

Traces: 631_249_sindragosa_1797200428.ndjson, 631_251_sindragosa_1797200425.ndjson, 631_232_sindragosa_1797200217.ndjson, 631_218_sindragosa_1797200120.ndjson, 631_228_sindragosa_1797200186.ndjson, 631_224_sindragosa_1797200149.ndjson, 631_223_sindragosa_1797200131.ndjson, 631_215_sindragosa_1797200102.ndjson, 631_219_sindragosa_1797200116.ndjson, 631_207_sindragosa_1797200060.ndjson
