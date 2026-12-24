# The Lich King: fight-model facts

Generated 2026-12-15 by `tools/botobs/fightmodel.py`: `static` on
`boss_the_lich_king.cpp` with that day's world DB and server DBCs; `measure` on
the 10 newest 25N and 25H traces of window 156 (build `50b75b0cb`). Regenerate:
`fightmodel.py static <script> --out <file>`, `fightmodel.py measure --boss
the-lich-king --diff 1 --diff 3`.

## Gaps

Checked against the State in [the polish log](../polish/the-lich-king.md) and
[the raid doc](../../../raids/icecrown-citadel/the-lich-king.md); a fact either
already holds is left out. Contradictions were settled from the core source.

**Contradicts**

1. A Shambling Horror cannot be slowed (polish log L46: "One stunned or slowed
   on its walk in"): it is immune to snare, root, interrupt and knockback, not
   stun (Creatures, Immunities). The raid doc's Shambling row has it right; no
   decision rests on a slow.

**Missing**

2. **Plague Siphon builds his melee all pull.** Every Necrotic Plague removal,
   dispel, expiry or death, of the first plague or a jump, casts Plague Siphon
   74074 on him (`boss_the_lich_king.cpp` 1905, 2011, 2030): +2% physical damage
   a stack, up to 500 stacks, 30 s, each new stack refreshing it (Spells:
   74074). The raid doc gives the +2% per jump, not that it stacks and holds;
   the State names neither. Measured on these 20 traces (scratch scan, swings on
   the two players he hit most):

   | | Siphons a pull | Peak stacks | Median swing at 0-9 / 10-19 / 20-29 / 30-39 / 40-49 / 50-59 stacks |
   |---|---|---|---|
   | 25N | 24-44, 6.8 plagues | 13-40 | 26.7k / 34.9k / 39.1k / 44.1k / - / - |
   | 25H | 9-82, 9.8 plagues | 7-81 | 45.3k / 56.8k / 62.5k / 73.2k / 83.9k / 95.3k |

   The rise matches +2% a stack. Each plague ends in about five removals: the
   curers dispel a carrier once its nearest unit is an add (raid doc, Necrotic
   Plague row), so the plague hops along the adds. 25H never leaves phase one
   (decisions 11, 206), so the stacks never expire; its first tank death comes
   at a median 2:59 (polish log L39). Interview question.
3. Heroic Shambling Frenzy 28747 has no dispel type and lasts 10 min (Spells:
   FRENZY 28747; Enrage 72143 is dispel ENRAGE): Tranquilizing Shot can't remove
   it. 25H: 4.2 a pull, the first at 0:56.

## Fact sheet: boss_the_lich_king

Script `src/server/scripts/Northrend/IcecrownCitadel/boss_the_lich_king.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-15T11:55:16).

### Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

#### boss_the_lich_king

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| BERSERK | 15min (JustEngagedWith) | - | BERSERK2 47008 (Berserk) | - | 706-1001 |
| SUMMON_SHAMBLING_HORROR | 15s (JustEngagedWith) | 60s | SUMMON_SHAMBLING_HORROR 70372 (Summon Shambling Horror) | - | 707-1053 |
| SUMMON_DRUDGE_GHOUL | 10s (JustEngagedWith) | 30s | SUMMON_DRUDGE_GHOULS 70358 (Summon Drudge Ghouls) | - | 708-1057 |
| INFEST | 5s (JustEngagedWith); 14s (UpdateAI / EVENT_QUAKE) | 22s + 500ms | INFEST 70541 (Infest) | - | 709-1061 |
| NECROTIC_PLAGUE | 30s .. 31s (JustEngagedWith) | 30s .. 31s; 5s | NECROTIC_PLAGUE 70337 (Necrotic Plague) | Random | 710-1071 |
| SHADOW_TRAP | 15s + 500ms [if (IsHeroic())] (JustEngagedWith) | 15s + 500ms | SHADOW_TRAP 73539 (Summon Shadow Trap) | Random, ShadowTrapLKTargetSelector | 712-1076 |
| START_ATTACK | 5250ms (DoAction / ACTION_START_ATTACK); 1s (DoAction / ACTION_TELEPORT_BACK); 55s (UpdateAI / EVENT_HARVEST_SOULS) | - | - | - | 740-1176 |
| QUAKE | 62s + 500ms (MovementInform / POINT_CENTER_1) | - | QUAKE 72262 (Quake) | - | 945-1029 |
| PAIN_AND_SUFFERING | 3500ms (MovementInform / POINT_CENTER_1); 3500ms (MovementInform / POINT_CENTER_2) | (IsHeroic() ? randtime(1250ms, 1750ms) : randtime(1750ms, 2250ms)) | PAIN_AND_SUFFERING 72133 (Pain and Suffering) | Random | 946-1085 |
| SUMMON_ICE_SPHERE | 8s (MovementInform / POINT_CENTER_1); 8s (MovementInform / POINT_CENTER_2) | 7500ms | SUMMON_ICE_SPHERE 69104 (Summon Ice Sphere) | - | 947-1089 |
| SUMMON_RAGING_SPIRIT | 4s (MovementInform / POINT_CENTER_1); 4s (MovementInform / POINT_CENTER_2) | (!HealthAbovePct(40) ? 15s : 20s) | RAGING_SPIRIT 69200 (Raging Spirit) | Random | 948-1094 |
| QUAKE_2 | 62s + 500ms (MovementInform / POINT_CENTER_2) | - | QUAKE 72262 (Quake) | - | 957-1044 |
| DEFILE | 0ms (UpdateAI / EVENT_START_ATTACK); 38s (UpdateAI / EVENT_QUAKE); 38s (UpdateAI / EVENT_QUAKE_2); minTime (UpdateAI / EVENT_SUMMON_VALKYR) | t + (Is25ManRaid() ? 5s : 4s); 32s + 500ms; 1s | DEFILE 72762 (Defile) | Random, DefileTargetSelector | 1009-1152 |
| SOUL_REAPER | 7s .. 12s (UpdateAI / EVENT_START_ATTACK); 40s (UpdateAI / EVENT_QUAKE); 40s (UpdateAI / EVENT_QUAKE_2) | 30s + 500ms; 1s | SOUL_REAPER 69409 (Soul Reaper) | - | 1010-1139 |
| SUMMON_VALKYR | 20s (UpdateAI / EVENT_QUAKE); 5s (UpdateAI / EVENT_DEFILE) | 45s | SUMMON_VALKYR_PERIODIC 74361 (Summon Val'kyr Periodic), SUMMON_VALKYR 69037 (Summon Val'kyr) | - | 1022-1146 |
| VILE_SPIRITS | 20s (UpdateAI / EVENT_QUAKE_2) | 30s | VILE_SPIRITS 70498 (Vile Spirits) | - | 1038-1158 |
| IsHeroic() ? EVENT_HARVEST_SOULS : EVENT_HARVEST_SOUL | 14s (UpdateAI / EVENT_QUAKE_2) | - | - | - | 1039 |
| HARVEST_SOUL | - | 75s; 10s | HARVEST_SOUL 68980 (Harvest Soul) | Random, NonTankLKTargetSelector | 1161-1168 |
| FROSTMOURNE_HEROIC | 6s (UpdateAI / EVENT_HARVEST_SOULS) | - | SUMMON_SPIRIT_BOMB_1 73581 (Summon Spirit Bomb), SUMMON_SPIRIT_BOMB_2 74299 (Summon Spirit Bomb) | - | 1180-1212 |
| HARVEST_SOULS | - | 100s .. 110s | HARVEST_SOULS 73654 (Harvest Souls) | - | 1172-1181 |

#### npc_tirion_fordring_tft

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| INTRO_LK_MOVE | 3s (MovementInform / POINT_TIRION_INTRO) | - | - | - | 1317 |
| OUTRO_FORDRING_JUMP | 1ms (MovementInform / POINT_TIRION_OUTRO) | - | JUMP 71809 (Jump) | - | 1321-1640 |
| OUTRO_LK_TALK_1 | 2600ms (DoAction / ACTION_OUTRO) | - | FURY_OF_FROSTMOURNE_NO_REZ 72351 (Fury of Frostmourne) | - | 1331-1478 |
| OUTRO_LK_EMOTE_TALK | 6600ms (DoAction / ACTION_OUTRO); 17s + 600ms (DoAction / ACTION_OUTRO); 54s (DoAction / ACTION_OUTRO) | - | - | - | 1332-1337 |
| OUTRO_LK_TALK_2 | 30s (DoAction / ACTION_OUTRO) | - | EMOTE_QUESTION_NO_SHEATH 73330 (Emote - Question (No Sheath)) | - | 1334-1490 |
| OUTRO_LK_TALK_3 | 39s (DoAction / ACTION_OUTRO) | - | - | - | 1335 |
| OUTRO_LK_EMOTE_CAST_SHOUT | 50s (DoAction / ACTION_OUTRO) | - | - | - | 1336 |
| OUTRO_LK_MOVE_CENTER | 65s (DoAction / ACTION_OUTRO) | - | - | - | 1338 |
| OUTRO_LK_TALK_6 | 2500ms (DoAction / ACTION_BREAK_FROSTMOURNE) | - | SUMMON_BROKEN_FROSTMOURNE_3 73017 (Summon Broken Frostmourne) | - | 1341-1547 |
| OUTRO_SOUL_BARRAGE | 6500ms (DoAction / ACTION_BREAK_FROSTMOURNE) | - | SOUL_BARRAGE 72305 (Soul Barrage) | - | 1342-1567 |
| INTRO_FORDRING_TALK_1 | 11s (UpdateAI / EVENT_INTRO_LK_MOVE) | - | - | - | 1409 |
| INTRO_LK_EMOTE_CAST_SHOUT | 7s (UpdateAI / EVENT_INTRO_LK_TALK_1); 18s (UpdateAI / EVENT_INTRO_LK_TALK_1) | - | EMOTE_SHOUT_NO_SHEATH 73213 (Emote - Shout (No Sheath)) | - | 1417-1425 |
| INTRO_LK_EMOTE_1 | 13s (UpdateAI / EVENT_INTRO_LK_TALK_1) | - | - | - | 1418 |
| INTRO_LK_CAST_FREEZE | 31s (UpdateAI / EVENT_INTRO_LK_TALK_1) | - | ICE_LOCK 71614 (Ice Lock) | - | 1420-1437 |
| INTRO_FINISH | 1s (UpdateAI / EVENT_INTRO_LK_CAST_FREEZE) | - | - | - | 1438 |
| INTRO_LK_TALK_1 | 9s (UpdateAI / EVENT_INTRO_FORDRING_TALK_1) | - | - | - | 1444 |
| INTRO_FORDRING_TALK_2 | 34s (UpdateAI / EVENT_INTRO_FORDRING_TALK_1) | - | - | - | 1445 |
| INTRO_FORDRING_EMOTE_1 | 2s (UpdateAI / EVENT_INTRO_FORDRING_TALK_2) | - | - | - | 1451 |
| INTRO_FORDRING_CHARGE | 5s (UpdateAI / EVENT_INTRO_FORDRING_TALK_2) | - | - | - | 1452 |
| OUTRO_LK_TALK_4 | Milliseconds(1 + travelTime) (UpdateAI / EVENT_OUTRO_LK_MOVE_CENTER) | - | - | - | 1511 |
| OUTRO_LK_RAISE_DEAD | Milliseconds(1000 + travelTime) (UpdateAI / EVENT_OUTRO_LK_MOVE_CENTER) | - | RAISE_DEAD 71769 (Raise Dead) | - | 1512-1526 |
| OUTRO_LK_TALK_5 | Milliseconds(29000 + travelTime) (UpdateAI / EVENT_OUTRO_LK_MOVE_CENTER) | - | - | - | 1513 |
| OUTRO_FORDRING_TALK_1 | 7s (UpdateAI / EVENT_OUTRO_LK_TALK_5) | - | - | - | 1535 |
| OUTRO_FORDRING_BLESS | 18s (UpdateAI / EVENT_OUTRO_LK_TALK_5) | - | LIGHTS_BLESSING 71797 (Light's Blessing) | - | 1536-1625 |
| OUTRO_FORDRING_REMOVE_ICE | 23s (UpdateAI / EVENT_OUTRO_LK_TALK_5) | - | - | - | 1537 |
| OUTRO_FORDRING_MOVE_1 | 25s (UpdateAI / EVENT_OUTRO_LK_TALK_5) | - | - | - | 1538 |
| OUTRO_AFTER_SUMMON_BROKEN_FROSTMOURNE | 1s (UpdateAI / EVENT_OUTRO_LK_TALK_6) | - | BROKEN_FROSTMOURNE 72398 (Broken Frostmourne) | - | 1551-1558 |
| OUTRO_KNOCK_BACK | 3s (UpdateAI / EVENT_OUTRO_LK_TALK_6) | - | BROKEN_FROSTMOURNE_KNOCK 72405 (Broken Frostmourne) | - | 1552-1562 |
| OUTRO_AFTER_SOUL_BARRAGE | 3s (UpdateAI / EVENT_OUTRO_SOUL_BARRAGE) | - | - | - | 1572 |
| OUTRO_SUMMON_TERENAS | 6s (UpdateAI / EVENT_OUTRO_AFTER_SOUL_BARRAGE) | - | SUMMON_TERENAS 72420 (Summon Terenas) | - | 1577-1582 |
| OUTRO_TERENAS_TALK_1 | 2s (UpdateAI / EVENT_OUTRO_SUMMON_TERENAS) | - | - | - | 1586 |
| OUTRO_TERENAS_TALK_2 | 14s (UpdateAI / EVENT_OUTRO_SUMMON_TERENAS) | - | MASS_RESURRECTION 72429 (Mass Resurrection) | - | 1587-1597 |
| OUTRO_LK_TALK_7 | 7s (UpdateAI / EVENT_OUTRO_TERENAS_TALK_2) | - | - | - | 1607 |
| OUTRO_LK_TALK_8 | 17s (UpdateAI / EVENT_OUTRO_TERENAS_TALK_2) | - | - | - | 1608 |

#### npc_shambling_horror_icc

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| SHOCKWAVE | 20s .. 25s (Reset) | 20s .. 25s | SHOCKWAVE 72149 (Shockwave) | - | 1795-1822 |
| ENRAGE | 11s .. 14s (Reset) | 20s .. 25s | ENRAGE 72143 (Enrage) | - | 1796-1826 |

#### npc_raging_spirit

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| RAGING_SPIRIT_UNROOT | 3s (Reset) | - | - | - | 2229-2308 |
| SOUL_SHRIEK | 12s .. 15s (Reset) | 12s .. 15s | SOUL_SHRIEK 69242 (Soul Shriek) | - | 2230-2317 |

#### npc_valkyr_shadowguard

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| GRAB_PLAYER | 2500ms (npc_valkyr_shadowguardAI); 500ms (MovementInform / EVENT_CHARGE) | 2s | VALKYR_TARGET_SEARCH 69030 (Val'kyr Target Search) | - | 2419-2568 |
| MOVE_TO_SIPHON_POS | 0ms (GoSiphon); 0ms (MovementInform / POINT_START_SIPHON) | - | 1557 (Full Speed) | - | 2443-2583 |
| MOVE_TO_DROP_POS | 1s (MovementInform / EVENT_CHARGE); 0ms (MovementInform / POINT_DROP_PLAYER); 0ms (HandleSpeedChangeIfNeeded) | - | - | - | 2499-2630 |
| LIFE_SIPHON | 2s (MovementInform / POINT_START_SIPHON) | 2500ms | LIFE_SIPHON 73488 (Life Siphon) | Random, NonTankLKTargetSelector | 2543-2607 |

#### npc_strangulate_vehicle

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| MOVE_TO_LICH_KING | 1s (IsSummonedBy) | - | - | - | 2967 |
| TELEPORT | 6250ms (IsSummonedBy) | - | HARVEST_SOUL_VISUAL 71372 (Harvest Soul), HARVEST_SOUL_TELEPORT 72546 (Harvest Soul) [if (!IsHeroic())], HARVEST_SOULS_TELEPORT 73655 (Harvest Soul) | - | 2968-3039 |
| DESPAWN_SELF | 76s (IsSummonedBy); 0ms (UpdateAI / EVENT_TELEPORT) | - | - | - | 2969-3044 |

#### npc_terenas_menethil

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| FROSTMOURNE_TALK_1 | 2s (DoAction / ACTION_FROSTMOURNE_INTRO) | - | RESTORE_SOULS 73650 (Restore Soul) [if (IsHeroic())] | - | 3099-3157 |
| FROSTMOURNE_TALK_2 | 11s (DoAction / ACTION_FROSTMOURNE_INTRO) | - | - | - | 3100 |
| DESTROY_SOUL | 1min [if (!IsHeroic())] (DoAction / ACTION_FROSTMOURNE_INTRO) | - | DESTROY_SOUL 74086 (Destroy Soul), TERENAS_LOSES_INSIDE 72572 (Terenas Loses Inside) | - | 3104-3168 |
| FROSTMOURNE_TALK_3 | 25s [if (!IsHeroic())] (DoAction / ACTION_FROSTMOURNE_INTRO) | - | - | - | 3105 |
| TELEPORT_BACK | 1s (DamageTaken); 1s (UpdateAI / EVENT_DESTROY_SOUL) | - | - | - | 3129-3174 |

#### npc_spirit_warden

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| SOUL_RIP | 12s .. 15s (Reset); 23s .. 27s (UpdateAI) | - | - | - | 3299-3318 |

### Health checks

- boss_the_lich_king / DamageTaken: HealthAbovePct 70 (L772)
- boss_the_lich_king / DamageTaken: HealthAbovePct 40 (L783)
- boss_the_lich_king / DamageTaken: HealthBelowPct 10 (L794)
- boss_the_lich_king / UpdateAI / EVENT_SUMMON_RAGING_SPIRIT: HealthAbovePct 40 (L1094)
- npc_shambling_horror_icc / DamageTaken: HealthBelowPctDamaged 20 [if (!_frenzied && IsHeroic() && me->HealthBelowPctDamaged(20, damage))] (L1801)
- spell_the_lich_king_infest_aura / OnPeriodic: HealthAbovePct 90 (L1853)
- npc_valkyr_shadowguard / DamageTaken: HealthBelowPctDamaged 50 [if (IsHeroic() && !didbelow50pct && !dropped && me->HealthBelowPctDamaged(50, damage))] (L2466)

### Summons in the script

- boss_the_lich_king / Reset: me->SummonCreature(NPC_HIGHLORD_TIRION_FORDRING_LK, TirionSpawn, TEMPSUMMON_MANUAL_DESPAWN); (L681)
- boss_the_lich_king / UpdateAI / EVENT_FROSTMOURNE_HEROIC: if (TempSummon* terenas = me->GetMap()->SummonCreature(NPC_TERENAS_MENETHIL_FROSTMOURNE_H, TerenasSpawnHeroic, nullptr, 55000)) (L1206)

### Casts outside the timers

- VileSpiritActivateEvent / Execute: VILE_SPIRIT_MOVE_SEARCH 70501 (Vile Spirit Move Target Search) (L529)
- VileSpiritActivateEvent / Execute: VILE_SPIRIT_DAMAGE_SEARCH 70502 (Vile Spirit Damage Target Search) (L530)
- TriggerWickedSpirit / Execute: TRIGGER_VILE_SPIRIT_HEROIC 73582 (Trigger Vile Spirit (Inside, Heroic)) (L548)
- LichKingMovieEvent / Execute: PLAY_MOVIE 73159 (Play Movie) (L587)
- boss_the_lich_king / JustEngagedWith: instance->DoCastSpellOnPlayers(LIGHT_S_HAMMER_TELEPORT); (L696)
- boss_the_lich_king / DoAction / ACTION_BREAK_FROSTMOURNE: SUMMON_BROKEN_FROSTMOURNE 74081 (Summon Broken Frostmourne) (L743)
- boss_the_lich_king / DoAction / ACTION_BREAK_FROSTMOURNE: SUMMON_BROKEN_FROSTMOURNE_2 72406 (Summon Broken Frostmourne) (L744)
- boss_the_lich_king / DamageTaken: FURY_OF_FROSTMOURNE 72350 (Fury of Frostmourne) (L808)
- boss_the_lich_king / JustSummoned / NPC_SHAMBLING_HORROR/NPC_DRUDGE_GHOUL: RISEN_WITCH_DOCTOR_SPAWN 69639 (Risen Witch Doctor Spawn) (L859)
- boss_the_lich_king / MovementInform / POINT_CENTER_1: REMORSELESS_WINTER_1 68981 (Remorseless Winter) (L943)
- boss_the_lich_king / MovementInform / POINT_CENTER_2: REMORSELESS_WINTER_2 72259 (Remorseless Winter) (L954)
- boss_the_lich_king / EnterEvadeMode: KILL_FROSTMOURNE_PLAYERS 75127 (Kill Frostmourne Players) (L1267)
- spell_the_lich_king_jump / HandleScript: JUMP_2 72431 (Jump) (L1724)
- npc_shambling_horror_icc / DamageTaken: FRENZY 28747 (Frenzy) [if (!_frenzied && IsHeroic() && me->HealthBelowPctDamaged(20, damage))] (L1804)
- spell_the_lich_king_necrotic_plague_aura / OnRemove: NECROTIC_PLAGUE_JUMP 70338 (Necrotic Plague) (L1902)
- spell_the_lich_king_necrotic_plague_aura / OnRemove: PLAGUE_SIPHON 74074 (Plague Siphon) (L1905)
- spell_the_lich_king_necrotic_plague_jump_aura / OnRemove: NECROTIC_PLAGUE_JUMP 70338 (Necrotic Plague) (L2009)
- spell_the_lich_king_necrotic_plague_jump_aura / OnRemove: PLAGUE_SIPHON 74074 (Plague Siphon) (L2011)
- spell_the_lich_king_necrotic_plague_jump_aura / AfterDispel: NECROTIC_PLAGUE_JUMP 70338 (Necrotic Plague) (L2028)
- spell_the_lich_king_necrotic_plague_jump_aura / AfterDispel: PLAGUE_SIPHON 74074 (Plague Siphon) (L2030)
- spell_the_lich_king_shadow_trap_visual_aura / OnRemove: SHADOW_TRAP_AURA 73525 (Shadow Trap) (L2059)
- spell_the_lich_king_shadow_trap_periodic / CheckTargetCount: SHADOW_TRAP_KNOCKBACK 73529 (Shadow Trap) (L2082)
- npc_icc_ice_sphere / DoAction: ICE_BURST 69108 (Ice Burst) (L2141)
- npc_icc_ice_sphere / SelectNewTarget: ICE_SPHERE 69090 (Ice Sphere) (L2155)
- npc_icc_ice_sphere / SelectNewTarget: ICE_PULSE 69091 (Ice Pulse) (L2164)
- spell_the_lich_king_raging_spirit / HandleScript: target->CastSpell(target, uint32(GetEffectValue()), true, 0, 0, target->GetGUID()); (L2205)
- npc_raging_spirit / Reset: RAGING_SPIRIT_VISUAL 69197 (Raging Spirit Visual) (L2233)
- npc_raging_spirit / Reset: RAGING_SPIRIT_VISUAL_CLONE 69198 (Raging Spirit Visual) (L2239, L2244)
- spell_the_lich_king_defile / ChangeDamageAndGrow: DEFILE_GROW 72756 (Defile) (L2374)
- spell_the_lich_king_soul_reaper_aura / OnPeriodic: SOUL_REAPER_BUFF 69410 (Soul Reaper) (L2397)
- npc_valkyr_shadowguard / GoSiphon: EJECT_ALL_PASSENGERS 68576 (Eject All Passengers) (L2437)
- npc_valkyr_shadowguard / MovementInform / EVENT_CHARGE: VALKYR_CARRY 74445 (Val'kyr Carry) (L2496)
- npc_valkyr_shadowguard / MovementInform / POINT_DROP_PLAYER: EJECT_ALL_PASSENGERS 68576 (Eject All Passengers) (L2526)
- spell_the_lich_king_cast_back_to_caster / HandleScript: GetHitUnit()->CastSpell(GetCaster(), uint32(GetEffectValue()), true); (L2763)
- spell_the_lich_king_life_siphon / TriggerHeal: LIFE_SIPHON_HEAL 73489 (Life Siphon) (L2783)
- spell_the_lich_king_vile_spirits_aura / OnPeriodic: GetTarget()->CastSpell((Unit*)nullptr, GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell, true, nullptr, aurEff, GetCasterGUID()); (L2805)
- spell_the_lich_king_vile_spirit_damage_target_search / CheckTargetCount: SPIRIT_BURST 70503 (Spirit Burst) (L2895)
- spell_the_lich_king_harvest_soul_aura / OnRemove: HARVESTED_SOUL_LK_BUFF 72679 (Harvested Soul) (L2925)
- npc_strangulate_vehicle / IsSummonedBy: HARVEST_SOUL_VEHICLE 68984 (Harvest Soul) (L2962)
- npc_strangulate_vehicle / DoAction: HARVESTED_SOUL_LK_BUFF 72679 (Harvested Soul) (L2997, L3002, L3007)
- npc_strangulate_vehicle / DoAction: HARVEST_SOUL_TELEPORT_BACK 72597 (Harvest Soul) (L2999)
- npc_terenas_menethil / DoAction / ACTION_TELEPORT_BACK: RESTORE_SOUL 72595 (Restore Soul) (L3112)
- npc_terenas_menethil / DamageTaken: DESTROY_SOUL 74086 (Destroy Soul) (L3132)
- npc_terenas_menethil / DamageTaken: TERENAS_LOSES_INSIDE 72572 (Terenas Loses Inside) (L3135)
- npc_spirit_warden / UpdateAI: SOUL_RIP 69397 (Soul Rip) (L3317)
- spell_the_lich_king_dark_hunger_aura / HandleProc: DARK_HUNGER_HEAL 69384 (Dark Hunger) (L3352)
- spell_the_lich_king_soul_rip_aura / OnPeriodic: SOUL_RIP_DAMAGE 69398 (Soul Rip), 5000 ([PH] Teleport to Undercity) (L3375)
- spell_the_lich_king_summon_spirit_bomb / HandleScript: GetHitUnit()->CastSpell((Unit*)nullptr, uint32(GetEffectValue()), true); (L3412)
- npc_lk_spirit_bomb / UpdateAI: EXPLOSION 73576 (Explosion) (L3463)

### Target picks outside the timers

- StartMovementEvent / Execute: if (Unit* target = _summoner->AI()->SelectTarget(SelectTargetMethod::Random, 0, NonTankLKTargetSelector(_summoner))) (L510)
- npc_icc_ice_sphere / SelectNewTarget: if (Player* p = ScriptedAI::SelectTargetFromPlayerList(120.0f, SPELL_ICE_PULSE, false)) (L2161)
- npc_raging_spirit / Reset: if (Player* plr = ScriptedAI::SelectTargetFromPlayerList(100.0f, 0, true)) (L2243)

### Room and boundary

- npc_lk_wicked_spirit / CanAIAttack: return me->GetReactState() == REACT_AGGRESSIVE && target->IsPlayer() && target->GetExactDistSq(495.708f, -2523.76f, 1049.95f) < 40.0f * 40.0f; (L3527)

### Unit states set in the script (aura states, immunities, flags)

- boss_the_lich_king / boss_the_lich_kingAI: me->SetImmuneToPC(true); (L638)
- boss_the_lich_king / Reset: me->SetImmuneToPC(true); (L676)
- boss_the_lich_king / DamageTaken: me->SetDisableGravity(false); (L823)
- boss_the_lich_king / UpdateAI / EVENT_FROSTMOURNE_HEROIC: terenas->SetImmuneToAll(true); // to avoid being healed by player trinket procs. terenas' health doesn't matter on heroic (L1214)
- npc_tirion_fordring_tft / UpdateAI / EVENT_INTRO_FINISH: theLichKing->SetImmuneToPC(false); (L1466)
- npc_tirion_fordring_tft / UpdateAI / EVENT_OUTRO_SOUL_BARRAGE: theLichKing->SetDisableGravity(true); (L1569)
- npc_tirion_fordring_tft / UpdateAI / EVENT_OUTRO_TERENAS_TALK_2: lichKing->SetImmuneToNPC(false); (L1600)
- npc_raging_spirit / npc_raging_spiritAI: me->SetControlled(true, UNIT_STATE_ROOT); (L2223)
- npc_raging_spirit / UpdateAI / EVENT_RAGING_SPIRIT_UNROOT: me->SetControlled(false, UNIT_STATE_ROOT); (L2292)
- npc_valkyr_shadowguard / npc_valkyr_shadowguardAI: me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true); (L2416)
- npc_valkyr_shadowguard / npc_valkyr_shadowguardAI: me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true); (L2417)
- npc_valkyr_shadowguard / MovementInform / POINT_START_SIPHON: me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, false); (L2541)
- npc_valkyr_shadowguard / MovementInform / POINT_START_SIPHON: me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, false); (L2542)
- npc_valkyr_shadowguard / UpdateAI / EVENT_MOVE_TO_DROP_POS: me->SetCanFly(false); (L2575)
- npc_valkyr_shadowguard / UpdateAI / EVENT_MOVE_TO_DROP_POS: me->SetDisableGravity(false); (L2576)
- npc_valkyr_shadowguard / UpdateAI / EVENT_MOVE_TO_DROP_POS: me->SetDisableGravity(true); (L2578)
- npc_valkyr_shadowguard / UpdateAI / EVENT_MOVE_TO_DROP_POS: me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE); (L2579)
- npc_valkyr_shadowguard / UpdateAI / EVENT_MOVE_TO_SIPHON_POS: me->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE); // just in case if passenger disappears so quickly that EVENT_MOVE_TO_DROP_POS is never executed (L2582)
- npc_valkyr_shadowguard / UpdateAI / EVENT_MOVE_TO_SIPHON_POS: me->SetCanFly(true); (L2584)
- npc_valkyr_shadowguard / UpdateAI / EVENT_MOVE_TO_SIPHON_POS: me->SetDisableGravity(true); (L2585)
- spell_the_lich_king_valkyr_target_search / HandleScript: GetCaster()->SetDisableGravity(true); (L2745)
- spell_the_lich_king_vile_spirit_damage_target_search / CheckTargetCount: c->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE); (L2897)
- npc_terenas_menethil / DoAction / ACTION_FROSTMOURNE_INTRO: me->SetControlled(true, UNIT_STATE_ROOT); (L3096)
- npc_terenas_menethil / DamageTaken: me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE); (L3139)
- npc_terenas_menethil / UpdateAI / EVENT_FROSTMOURNE_TALK_1: me->SetControlled(false, UNIT_STATE_ROOT); (L3154)
- npc_terenas_menethil / UpdateAI / EVENT_DESTROY_SOUL: me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE); (L3172)
- spell_the_lich_king_trigger_vile_spirit / ActivateSpirit: target->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_ATTACKABLE_1); (L3488)
- spell_the_lich_king_trigger_vile_spirit / ActivateSpirit: target->SetImmuneToAll(false); (L3489)

### Delayed events (no cast to observe)

- TriggerWickedSpirit / Execute: _owner->m_Events.AddEventAtOffset(this, 3s); (L552)
- boss_the_lich_king / DamageTaken: me->m_Events.AddEventAtOffset(new LichKingDeathEvent(*me), 2500ms); // die after spinning anim is over, so death anim is visible (L830)
- boss_the_lich_king / DamageTaken: me->m_Events.AddEventAtOffset(new LichKingMovieEvent(*me), 11500ms); (L831)
- boss_the_lich_king / JustSummoned / NPC_SHAMBLING_HORROR/NPC_DRUDGE_GHOUL: summon->m_Events.AddEventAtOffset(new StartMovementEvent(me, summon), 5s); (L862)
- boss_the_lich_king / JustSummoned / NPC_VILE_SPIRIT: summon->m_Events.AddEventAtOffset(new VileSpiritActivateEvent(summon), 15s); (L872)
- boss_the_lich_king / UpdateAI / EVENT_HARVEST_SOULS: summon->m_Events.AddEventAtOffset(new VileSpiritActivateEvent(summon), 55s); (L1189)
- boss_the_lich_king / UpdateAI / EVENT_FROSTMOURNE_HEROIC: spawner->m_Events.AddEventAtOffset(new TriggerWickedSpirit(spawner), 3s); (L1213)

### Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values: the real grab runs wider by both units' object size. Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in `spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every mention of the id under src/server/game (corrections, special cases).

#### BERSERK2 47008 Berserk
- school physical, cast 0 ms, duration 1800 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 900, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 150, tgt UNIT_CASTER
  - e3 APPLY_AURA, MOD_SCALE, value 25, tgt UNIT_CASTER

#### BOSS_HITTIN_YA 73878 Boss Hittin' Ya
- school physical, cast 0 ms, proc mask 0x4 chance 100 charges 0
- attributes 0:PASSIVE, 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, value 1, tgt UNIT_CASTER, triggers 73879

#### BOSS_HITTIN_YA_AURA 73879 Boss Hittin' Ya
- school physical, cast 0 ms, duration 60 s, range 50000 yd
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, DUMMY, value 1, tgt UNIT_TARGET_ENEMY

#### BROKEN_FROSTMOURNE 72398 Broken Frostmourne
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER
  - e2 SEND_EVENT, tgt UNIT_CASTER, misc 23686

#### BROKEN_FROSTMOURNE_KNOCK 72405 Broken Frostmourne
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER, triggers 72399
  - e2 KNOCK_BACK, value 75, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, misc 200
  - e3 KNOCK_BACK, value 75, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, misc 200
- conditions implicit target effect mask 2, else group 0: OBJECT_ENTRY_GUID 3 38995 0 (Broken Frostmourne - target Highlord Tirion Fordring)
- core src/server/game/Spells/SpellInfoCorrections.cpp:3155 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd`

#### CHARGE 74399 Charge
- school physical, cast 0 ms, range 50000 yd
- attributes 0:IS_ABILITY, 0:DO_NOT_LOG, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 5:ALLOW_WHILE_STUNNED
  - e1 CHARGE_DEST, tgt DEST_TARGET_ANY

#### DARK_HUNGER 69383 Dark Hunger
- school shadow, cast 0 ms, duration until removed, proc mask 0x11004 chance 100 charges 0
- attributes 3:CAN_PROC_FROM_PROCS
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER
- script spell_the_lich_king_dark_hunger_aura

#### DARK_HUNGER_HEAL 69384 Dark Hunger
- school shadow, cast 0 ms
  - e1 HEAL, tgt UNIT_CASTER

#### DEFILE 72762 Defile
- school shadow, cast 2 s, duration until removed, range 80 yd
- attributes 0:DO_NOT_SHEATH, 3:ONLY_ON_PLAYER
  - e1 SUMMON, value 1, tgt DEST_TARGET_ENEMY, summons 38757
- core src/server/game/Spells/SpellInfoCorrections.cpp:3193 SpellMgr::LoadSpellInfoCorrections: `spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(559); // 53 seconds spellInfo->ExcludeCasterAuraSpell = 0; spellInfo->Attributes |= SPELL_ATTR0_NO_IMMUNITIES; spellInfo->AttributesEx6 |=...`

#### DEFILE_AURA 72743 Defile
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 6:NO_AURA_LOG
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1 s, triggers 72754
- core src/server/game/Spells/SpellInfoCorrections.cpp:3202 SpellMgr::LoadSpellInfoCorrections: `spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(22); // 45 seconds`

#### DEFILE_GROW 72756 Defile
Ids: 10N 72756, 25N 74162, 10H 74163, 25H 74164
- school shadow, cast 0 ms, duration until removed, range 50000 yd, stacks 50
- attributes 0:DO_NOT_LOG, 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 5:ALLOW_WHILE_STUNNED
  - e1 APPLY_AURA, MOD_SCALE, value 10N 10 / 25N 5 / 10H 10 / 25H 5, tgt UNIT_TARGET_ANY

#### DESTROY_SOUL 74086 Destroy Soul
- school holy, cast 0 ms
- attributes 1:NO_AURA_ICON, 2:ALLOW_DEAD_TARGET, 3:ONLY_ON_PLAYER
  - e1 INSTAKILL, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Destroy Soul - target player)
- core src/server/game/Spells/SpellInfoCorrections.cpp:3248 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd`

#### EJECT_ALL_PASSENGERS 68576 Eject All Passengers
- school physical, cast 0 ms
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 5:ALLOW_WHILE_STUNNED
  - e1 DUMMY, tgt UNIT_CASTER
- script spell_gen_eject_all_passengers

#### EMOTE_QUESTION_NO_SHEATH 73330 Emote - Question (No Sheath)
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG
  - e1 DUMMY, tgt UNIT_CASTER

#### EMOTE_SHOUT_NO_SHEATH 73213 Emote - Shout (No Sheath)
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG
  - e1 DUMMY, tgt UNIT_CASTER

#### EMOTE_SIT_NO_SHEATH 73220 Emote - Sit (No Sheath)
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 1:NO_AURA_ICON
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### ENRAGE 72143 Enrage
Ids: 10N 72143, 25N 72146, 10H 72147, 25H 72148
- school physical, cast 1 s, duration 10N 6 s / 25N 5 s / 10H 5 s / 25H 5 s, dispel ENRAGE
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 200, tgt UNIT_CASTER, misc 1

#### EXPLOSION 73576 Explosion
Ids: 10N 73576, 25N 73803, 10H 73804, 25H 73805
- school shadow, cast 0 ms
  - e1 SCHOOL_DAMAGE, value 10N 14138..15862 / 25N 14138..15862 / 10H 18850..21150 / 25H 23563..26437, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd

#### FRENZY 28747 Frenzy
- school physical, cast 0 ms, duration 600 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 100, tgt UNIT_CASTER, misc 1
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 50, tgt UNIT_CASTER
  - e3 APPLY_AURA, MOD_SCALE, value 15, tgt UNIT_CASTER

#### FURY_OF_FROSTMOURNE 72350 Fury of Frostmourne
- school shadow, cast 2.6 s, duration 2 s
- attributes 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:SUPPRESS_TARGET_PROCS, 6:CAN_TARGET_UNTARGETABLE
  - e1 APPLY_AURA, DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY
  - e2 SCHOOL_DAMAGE, value 1000000, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY
  - e3 APPLY_AURA, DUMMY, tgt UNIT_CASTER
- core src/server/game/Spells/SpellInfoCorrections.cpp:3123 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIU...`

#### FURY_OF_FROSTMOURNE_NO_REZ 72351 Fury of Frostmourne
- school shadow, cast 0 ms, duration 300 s
- attributes 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:ALLOW_AURA_WHILE_DEAD, 5:DO_NOT_DISPLAY_DURATION, 6:CAN_TARGET_UNTARGETABLE
  - e1 APPLY_AURA, PREVENT_RESURRECTION, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, misc 78
- core src/server/game/Spells/SpellInfoCorrections.cpp:3130 SpellMgr::LoadSpellInfoCorrections: `72351, // Fury of Frostmourne`

#### HARVESTED_SOUL_LK_BUFF 72679 Harvested Soul
Ids: 10N 72679, 25N 74318, 10H 74319, 25H 74320
- school shadow, cast 0 ms, duration 15 s, range 50000 yd, stacks 99
- attributes 0:ALLOW_CAST_WHILE_DEAD, 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:ALLOW_WHILE_STEALTHED, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:NO_CAST_LOG, 4:DO_NOT_LOG_CASTER, 5:ALLOW_WHILE_STUNNED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 10N 100 / 25N 200 / 10H 100 / 25H 500, tgt UNIT_NEARBY_ENTRY, misc 127
  - e2 APPLY_AURA, MOD_SCALE, value 50, tgt UNIT_NEARBY_ENTRY
- conditions implicit target effect mask 3, else group 0: OBJECT_ENTRY_GUID 3 36597 0 (Harvested Soul - target The Lich King)

#### HARVEST_SOUL 68980 Harvest Soul
Ids: 10N 68980, 25N 74325, 10H 74326, 25H 74327
- school shadow, cast 0 ms, duration 6 s, range 60 yd
- attributes 0:NO_IMMUNITIES, 1:IS_CHANNELED, 1:TRACK_TARGET_IN_CHANNEL, 3:ONLY_ON_PLAYER, 5:ALLOW_WHILE_STUNNED
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 10N 7500 / 25N 15000 / 10H 10000 / 25H 20000, tgt UNIT_TARGET_ENEMY, every 1 s
  - e2 APPLY_AURA, MOD_STUN, tgt UNIT_TARGET_ENEMY
  - e3 FORCE_CAST, tgt UNIT_TARGET_ENEMY, triggers 68986
- script spell_the_lich_king_harvest_soul_aura

#### HARVEST_SOULS 73654 Harvest Souls
Ids: 10N 73654, 25N 74295, 10H 74296, 25H 74297
- school shadow, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 0:NO_IMMUNITIES, 1:IS_CHANNELED, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 10N 2000 / 25N 2000 / 10H 2500 / 25H 4000, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, every 1 s
  - e2 APPLY_AURA, MOD_STUN, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY
  - e3 FORCE_CAST, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, triggers 68986
- script spell_the_lich_king_harvest_soul_aura
- core src/server/game/Spells/SpellInfoCorrections.cpp:3222 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIU...`

#### HARVEST_SOULS_TELEPORT 73655 Harvest Soul
- school shadow, cast 0 ms, duration until removed, range 100 yd
- attributes 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:NO_CAST_LOG, 4:DO_NOT_LOG_CASTER, 5:ALLOW_WHILE_STUNNED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 2000, tgt UNIT_CASTER, every 1 s
  - e2 TELEPORT_UNITS, tgt UNIT_CASTER/DEST_DB
  - e3 DUMMY, tgt DEST_DEST_RANDOM, r 20 yd
- script spell_the_lich_king_teleport_to_frostmourne_hc
- core src/server/game/Spells/SpellInfoCorrections.cpp:3242 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;`

#### HARVEST_SOUL_TELEPORT 72546 Harvest Soul
- school shadow, cast 0 ms, duration 60 s, range 100 yd
- attributes 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ALLOW_AURA_WHILE_DEAD, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:NO_CAST_LOG, 4:DO_NOT_LOG_CASTER, 5:ALLOW_WHILE_STUNNED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER
  - e2 TELEPORT_UNITS, tgt UNIT_CASTER/DEST_DB
  - e3 SEND_EVENT, misc 23617

#### HARVEST_SOUL_TELEPORT_BACK 72597 Harvest Soul
- school physical, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 5:ALLOW_WHILE_STUNNED, 6:CAN_TARGET_UNTARGETABLE
  - e1 TELEPORT_UNITS, tgt UNIT_TARGET_ANY/DEST_CASTER
  - e2 SCRIPT_EFFECT, tgt UNIT_TARGET_ANY

#### HARVEST_SOUL_VALKYR 68985 Harvest Soul
- school shadow, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 5:ALLOW_WHILE_STUNNED, 5:IGNORE_CASTER_REQUIREMENETS, 6:NO_AURA_LOG
  - e1 APPLY_AURA, CONTROL_VEHICLE, tgt UNIT_TARGET_ANY
  - e2 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### HARVEST_SOUL_VEHICLE 68984 Harvest Soul
- school shadow, cast 0 ms, range 60 yd
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 SCRIPT_EFFECT, value 68985, tgt UNIT_TARGET_ANY
- script spell_the_lich_king_cast_back_to_caster

#### HARVEST_SOUL_VISUAL 71372 Harvest Soul
Ids: 10N 71372, 25N 76706, 10H 71372, 25H 76706
- school shadow, cast 0 ms, duration until removed, range 100 yd
- attributes 0:DO_NOT_LOG, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 5:ALLOW_WHILE_STUNNED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 APPLY_AURA, CLONE_CASTER, tgt UNIT_VEHICLE
  - e2 FORCE_CAST, tgt UNIT_VEHICLE, triggers 71440
  - e3 SCRIPT_EFFECT, tgt UNIT_CASTER

#### ICE_BURST 69108 Ice Burst
Ids: 10N 69108, 25N 73773, 10H 73774, 25H 73775
- school frost, cast 0 ms
- attributes 4:ALLOW_CAST_WHILE_CASTING
  - e1 KNOCK_BACK, value 200, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd, misc 350
  - e2 SCHOOL_DAMAGE, value 10N 9425..10575 / 25N 14138..15862 / 10H 14138..15862 / 25H 28275..31725, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd

#### ICE_BURST_TARGET_SEARCH 69109 Ice Burst Target Search
- school frost, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1 s, triggers 69110

#### ICE_LOCK 71614 Ice Lock
- school frost, cast 0 ms, duration until removed, range 50000 yd, speed 30 yd/s
- attributes 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES
  - e1 APPLY_AURA, MOD_STUN, value 1, tgt UNIT_NEARBY_ENTRY
  - e2 APPLY_AURA, SCHOOL_IMMUNITY, tgt UNIT_NEARBY_ENTRY, misc 127
  - e3 APPLY_AURA, MOD_UNATTACKABLE, tgt UNIT_NEARBY_ENTRY
- conditions implicit target effect mask 7, else group 0: OBJECT_ENTRY_GUID 3 38995 0 (Ice Lock - target Highlord Tirion Fordring)
- core src/server/game/Spells/SpellInfoCorrections.cpp:3094 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Mechanic = MECHANIC_STUN;`

#### ICE_PULSE 69091 Ice Pulse
- school physical, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG, 1:IS_CHANNELED, 1:NO_AURA_ICON, 4:ALLOW_CAST_WHILE_CASTING
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_TARGET_ENEMY, every 3 s, triggers 69092

#### ICE_SPHERE 69090 Ice Sphere
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### INFEST 70541 Infest
Ids: 10N 70541, 25N 73779, 10H 73780, 25H 73781
- school shadow, cast 2 s, duration until removed, range 60 yd
- attributes 0:DO_NOT_SHEATH, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 10N 1000 / 25N 1000 / 10H 1500 / 25H 2000, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd, every 1 s
  - e2 SCHOOL_DAMAGE, value 10N 6598..7402 / 25N 9425..10575 / 10H 11782..13218 / 25H 17672..19828, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd
- script spell_the_lich_king_infest_aura
- core src/server/game/Spells/SpellInfoCorrections.cpp:3100 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx2 |= SPELL_ATTR2_IGNORE_LINE_OF_SIGHT;`

#### JUMP 71809 Jump
- school physical, cast 0 ms, duration 800 ms
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 6:NO_JUMP_PATHING
  - e1 JUMP_DEST, value 200, tgt DEST_NEARBY_ENTRY/DEST_DEST_FRONT, misc 30, multiple 0.6
  - e2 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 800 ms, triggers 71811
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 36597 0 (Jump - target The Lich King)
- core src/server/game/Spells/SpellInfoCorrections.cpp:3147 SpellMgr::LoadSpellInfoCorrections: `spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(5); // 40yd spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS); // 10yd spellInfo->Effects[EFFECT_...`

#### JUMP_2 72431 Jump
- school physical, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCRIPT_EFFECT, value 72351, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY
- script spell_the_lich_king_jump_remove_aura
- core src/server/game/Spells/SpellInfoCorrections.cpp:3131 SpellMgr::LoadSpellInfoCorrections: `72431, // Jump (removes Fury of Frostmourne debuff)`

#### JUMP_TRIGGERED 71811 Jump
- school physical, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCRIPT_EFFECT, tgt UNIT_NEARBY_ENTRY
- script spell_the_lich_king_jump
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 36597 0 (Jump - target The Lich King)

#### KILL_FROSTMOURNE_PLAYERS 75127 Kill Frostmourne Players
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 6:CAN_TARGET_UNTARGETABLE
  - e1 INSTAKILL, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY
- core src/server/game/Spells/SpellInfoCorrections.cpp:3236 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd`

#### LIFE_SIPHON 73488 Life Siphon
Ids: 10N 73488, 25N 73782, 10H 73783, 25H 73784
- school shadow, cast 2 s, range 60 yd
- attributes 6:AI_PRIMARY_RANGED_ATTACK
  - e1 SCHOOL_DAMAGE, value 10N 1850..2150 / 25N 1850..2150 / 10H 1850..2150 / 25H 4625..5375, tgt UNIT_TARGET_ENEMY
- script spell_the_lich_king_life_siphon

#### LIFE_SIPHON_HEAL 73489 Life Siphon
- school shadow, cast 0 ms, range 50000 yd, speed 15 yd/s
- attributes 0:DO_NOT_LOG, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 1:ALLOW_WHILE_STEALTHED, 2:IGNORE_LINE_OF_SIGHT, 2:ALLOW_WHILE_INVISIBLE, 2:ALLOW_WHILE_NOT_SHAPESHIFTED, 2:CANT_CRIT, 3:IGNORE_CASTER_MODIFIERS, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_WHILE_RIDING_VEHICLE, 6:IGNORE_HEALTH_MODIFIERS
  - e1 HEAL, value 1, tgt UNIT_TARGET_ANY

#### LIGHTS_BLESSING 71797 Light's Blessing
- school holy, cast 0 ms, duration 5 s
- attributes 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 1:NO_AURA_ICON, 5:ALLOW_WHILE_STUNNED
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 5 s, triggers 71773

#### LIGHTS_FAVOR 69382 Light's Favor
- school holy, cast 0 ms, duration until removed
  - e1 APPLY_AURA, PERIODIC_HEAL, value 5000, tgt UNIT_CASTER, every 1 s
  - e2 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, tgt UNIT_CASTER, misc 127
  - e3 APPLY_AURA, MOD_DODGE_PERCENT, value -100, tgt UNIT_CASTER
- script spell_the_lich_king_lights_favor_aura

#### MASS_RESURRECTION 72429 Mass Resurrection
- school holy, cast 3 s, range 50000 yd
- attributes 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCRIPT_EFFECT, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY
- script spell_the_lich_king_mass_resurrection
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Mass Resurrection - target players)
- core src/server/game/Spells/SpellInfoCorrections.cpp:3132 SpellMgr::LoadSpellInfoCorrections: `72429, // Mass Resurrection`

#### MASS_RESURRECTION_REAL 72423 Mass Resurrection
- school holy, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 RESURRECT, value 100, tgt UNIT_TARGET_ANY

#### NECROTIC_PLAGUE 70337 Necrotic Plague
Ids: 10N 70337, 25N 73912, 10H 73913, 25H 73914
- school shadow, cast 0 ms, duration 15 s, range 50000 yd, dispel DISEASE
- attributes 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 6:NO_AURA_LOG, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 10N 50000 / 25N 100000 / 10H 75000 / 25H 150000, tgt UNIT_TARGET_ENEMY, every 5 s
- script spell_the_lich_king_necrotic_plague_aura
- core src/server/game/Spells/SpellInfoCorrections.cpp:3106 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx3 |= SPELL_ATTR3_ALWAYS_HIT;`

#### NECROTIC_PLAGUE_JUMP 70338 Necrotic Plague
Ids: 10N 70338, 25N 73785, 10H 73786, 25H 73787
- school shadow, cast 0 ms, duration 15 s, range 50000 yd, dispel DISEASE, max targets 1, stacks 100
- attributes 0:AURA_IS_DEBUFF, 1:NO_THREAT, 1:EXCLUDE_CASTER, 2:IGNORE_LINE_OF_SIGHT, 2:ALLOW_LOW_LEVEL_BUFF, 3:IGNORE_CASTER_MODIFIERS, 4:NO_CAST_LOG, 4:DO_NOT_LOG_CASTER, 5:NOT_ON_PLAYER_CONTROLLED_NPC, 6:NO_AURA_LOG
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 10N 50000 / 25N 100000 / 10H 75000 / 25H 150000, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 10 yd, every 5 s
- script spell_the_lich_king_necrotic_plague_jump
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Necrotic Plague - target player)
- conditions implicit target effect mask 1, else group 1: OBJECT_ENTRY_GUID 3 37695 0 (Necrotic Plague - target Drudge Ghoul)
- conditions implicit target effect mask 1, else group 2: OBJECT_ENTRY_GUID 3 37698 0 (Necrotic Plague - target Shambling Horror)
- core src/server/game/Spells/SpellInfoCorrections.cpp:3106 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx3 |= SPELL_ATTR3_ALWAYS_HIT;`

#### PAIN_AND_SUFFERING 72133 Pain and Suffering
Ids: 10N 72133, 25N 73788, 10H 73789, 25H 73790
- school shadow, cast 500 ms, duration 3 s, range 100 yd, stacks 5
- attributes 0:DO_NOT_SHEATH, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 5:NOT_ON_PLAYER_CONTROLLED_NPC, 6:AI_PRIMARY_RANGED_ATTACK
  - e1 DUMMY, tgt UNIT_TARGET_ENEMY
  - e2 SCHOOL_DAMAGE, value 10N 2828..3172 / 25N 4713..5287 / 10H 4713..5287 / 25H 7540..8460, tgt UNIT_CONE_ENEMY_104, r 100 yd, strip, the caster's plus the target's combat reach each side
  - e3 APPLY_AURA, PERIODIC_DAMAGE, value 10N 500 / 25N 800 / 10H 800 / 25H 1200, tgt UNIT_CONE_ENEMY_104, r 100 yd, strip, the caster's plus the target's combat reach each side, every 1 s
- spell_custom_attr CONE_LINE

#### PLAGUE_AVOIDANCE 72846 Plague Avoidance
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### PLAGUE_SIPHON 74074 Plague Siphon
- school shadow, cast 0 ms, duration 30 s, range 50000 yd, stacks 500
- attributes 0:DO_NOT_LOG, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 1:ALLOW_WHILE_STEALTHED, 2:IGNORE_LINE_OF_SIGHT, 2:ALLOW_WHILE_INVISIBLE, 2:ALLOW_WHILE_NOT_SHAPESHIFTED, 4:AURA_IS_BUFF, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_WHILE_RIDING_VEHICLE, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 2, tgt UNIT_NEARBY_ENTRY, misc 1
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 36597 0 (Plague Siphon may only target The Lich King)

#### PLAY_MOVIE 73159 Play Movie
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCRIPT_EFFECT, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY
- script spell_the_lich_king_play_movie
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Mass Resurrection - target players)
- core src/server/game/Spells/SpellInfoCorrections.cpp:3133 SpellMgr::LoadSpellInfoCorrections: `73159 // Play Movie`

#### QUAKE 72262 Quake
- school physical, cast 1.5 s, duration 5 s, range 50000 yd
- attributes 0:DO_NOT_SHEATH, 1:IS_CHANNELED, 1:NO_AURA_ICON, 6:NO_AURA_LOG
  - e1 APPLY_AURA, DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd
  - e2 SEND_EVENT, misc 23437
- script spell_the_lich_king_quake
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 22515 0 (Quake - target World Trigger)

#### RAGING_SPIRIT 69200 Raging Spirit
- school physical, cast 0 ms, range 100 yd
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 0:DO_NOT_SHEATH, 2:ALLOW_DEAD_TARGET, 3:ONLY_ON_PLAYER
  - e1 SCRIPT_EFFECT, value 69201, tgt UNIT_TARGET_ENEMY
- script spell_the_lich_king_raging_spirit

#### RAGING_SPIRIT_VISUAL 69197 Raging Spirit Visual
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 2:ALLOW_DEAD_TARGET
  - e1 SCRIPT_EFFECT, tgt UNIT_CASTER

#### RAGING_SPIRIT_VISUAL_CLONE 69198 Raging Spirit Visual
- school shadow, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 1:NO_AURA_ICON, 3:ALLOW_AURA_WHILE_DEAD, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 5:ALLOW_WHILE_STUNNED
  - e1 APPLY_AURA, CLONE_CASTER, tgt UNIT_TARGET_ANY
  - e2 APPLY_AURA, MOD_SCALE, value 100, tgt UNIT_TARGET_ANY
- core src/server/game/Spells/SpellInfoCorrections.cpp:3185 SpellMgr::LoadSpellInfoCorrections: `spellInfo->RangeEntry = sSpellRangeStore.LookupEntry(13); // 50000yd spellInfo->AttributesEx2 |= SPELL_ATTR2_IGNORE_LINE_OF_SIGHT; spellInfo->AttributesEx3 |= SPELL_ATTR3_ALWAYS_HIT;`

#### RAISE_DEAD 71769 Raise Dead
- school shadow, cast 0 ms, duration until removed
- attributes 0:DO_NOT_SHEATH, 1:NO_REDIRECTION, 1:IS_SELF_CHANNELED, 1:NO_REFLECTION, 1:NO_AURA_ICON, 5:AI_DOESNT_FACE_TARGET
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 500 ms, triggers 72376

#### REMORSELESS_WINTER_1 68981 Remorseless Winter
Ids: 10N 68981, 25N 74270, 10H 74271, 25H 74272
- school frost, cast 2.5 s, duration 60 s
- attributes 0:DO_NOT_SHEATH, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1 s, triggers 68983
  - e2 APPLY_AURA, MOD_ROOT, value -50, tgt UNIT_CASTER
  - e3 ACTIVATE_OBJECT, tgt SRC_CASTER/GAMEOBJECT_SRC_AREA, r 50000 yd, misc 8
- conditions implicit target effect mask 4, else group 0: OBJECT_ENTRY_GUID 5 202141 0 (Remorseless Winter - target Doodad_IceShard_standing02)
- conditions implicit target effect mask 4, else group 1: OBJECT_ENTRY_GUID 5 202142 0 (Remorseless Winter - target Doodad_IceShard_standing01)
- conditions implicit target effect mask 4, else group 2: OBJECT_ENTRY_GUID 5 202143 0 (Remorseless Winter - target Doodad_IceShard_standing03)
- conditions implicit target effect mask 4, else group 3: OBJECT_ENTRY_GUID 5 202144 0 (Remorseless Winter - target Doodad_IceShard_standing04)

#### REMORSELESS_WINTER_2 72259 Remorseless Winter
Ids: 10N 72259, 25N 74273, 10H 74274, 25H 74275
- school physical, cast 2.5 s, duration 60 s
- attributes 0:DO_NOT_SHEATH, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1 s, triggers 68983
  - e2 APPLY_AURA, MOD_ROOT, value -50, tgt UNIT_CASTER
  - e3 SEND_EVENT, tgt UNIT_CASTER, misc 23507

#### RESTORE_SOUL 72595 Restore Soul
- school holy, cast 2 s, duration 5 s
- attributes 1:NO_AURA_ICON, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY
- script spell_the_lich_king_restore_soul
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Restore Soul - target player)
- core src/server/game/Spells/SpellInfoCorrections.cpp:3230 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd`

#### RESTORE_SOULS 73650 Restore Soul
- school holy, cast 40 s, duration 5 s
- attributes 1:NO_AURA_ICON, 3:ONLY_ON_PLAYER, 6:CAN_TARGET_UNTARGETABLE
  - e1 APPLY_AURA, DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY
- script spell_the_lich_king_restore_soul
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Restore Souls - target players)
- core src/server/game/Spells/SpellInfoCorrections.cpp:3230 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd`

#### RISEN_WITCH_DOCTOR_SPAWN 69639 Risen Witch Doctor Spawn
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG
  - e1 DUMMY, tgt DEST_CASTER

#### SHADOW_TRAP 73539 Summon Shadow Trap
- school shadow, cast 500 ms, range 60 yd, speed 10 yd/s
- attributes 0:DO_NOT_SHEATH, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 TRIGGER_MISSILE, value 1, tgt DEST_TARGET_ENEMY, triggers 73540

#### SHADOW_TRAP_AURA 73525 Shadow Trap
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 500 ms, triggers 74282

#### SHADOW_TRAP_KNOCKBACK 73529 Shadow Trap
- school shadow, cast 0 ms
  - e1 SCHOOL_DAMAGE, value 23563..26437, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd
  - e2 KNOCK_BACK, value 300, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, misc 400
- core src/server/game/Spells/SpellInfoCorrections.cpp:3173 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_10_YARDS); // 10yd`

#### SHOCKWAVE 72149 Shockwave
Ids: 10N 72149, 25N 73794, 10H 73795, 25H 73796
- school physical, cast 1.25 s, range 5 yd
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH
  - e1 WEAPON_PERCENT_DAMAGE, value 150, tgt UNIT_CONE_ENEMY_104, r 20 yd, cone 90° (spell_cone) in 10N, cone 104° in 25N/10H/25H

#### SOUL_BARRAGE 72305 Soul Barrage
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### SOUL_REAPER 69409 Soul Reaper
Ids: 10N 69409, 25N 73797, 10H 73798, 25H 73799
- school physical/shadow, cast 0 ms, duration 5 s, range 5 yd
- attributes 0:NO_IMMUNITIES, 5:NO_PARTIAL_RESISTS
  - e1 WEAPON_PERCENT_DAMAGE, value 50, tgt UNIT_TARGET_ENEMY, triggers -1
  - e2 APPLY_AURA, PERIODIC_DAMAGE, value 10N 50000 / 25N 60000 / 10H 60000 / 25H 70000, tgt UNIT_TARGET_ENEMY, every 5 s, triggers -1
- script spell_the_lich_king_soul_reaper_aura

#### SOUL_REAPER_BUFF 69410 Soul Reaper
- school shadow, cast 0 ms, duration 5 s, range 50000 yd, speed 20 yd/s
- attributes 0:DO_NOT_LOG, 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_MELEE_HASTE, value 100, tgt UNIT_TARGET_ANY, misc 1

#### SOUL_RIP 69397 Soul Rip
- school shadow, cast 0 ms, duration 8 s, range 30 yd, mechanic SNARE, dispel MAGIC
- attributes 1:IS_CHANNELED, 1:TRACK_TARGET_IN_CHANNEL, 5:EXTRA_INITIAL_PERIOD
  - e1 APPLY_AURA, PERIODIC_DUMMY, tgt UNIT_TARGET_ENEMY, every 1 s
- script spell_the_lich_king_soul_rip_aura

#### SOUL_RIP_DAMAGE 69398 Soul Rip
- school shadow, cast 0 ms, range 50000 yd, mechanic SNARE
  - e1 SCHOOL_DAMAGE, tgt UNIT_TARGET_ENEMY

#### SOUL_SHRIEK 69242 Soul Shriek
Ids: 10N 69242, 25N 73800, 10H 73801, 25H 73802
- school shadow, cast 500 ms, duration 5 s, dispel MAGIC
  - e1 SCHOOL_DAMAGE, value 10N 18850..21150 / 25N 28275..31725 / 10H 28275..31725 / 25H 42413..47587, tgt UNIT_CONE_ENEMY_104, r 15 yd, cone 60° (spell_cone) in 10N, cone 104° in 25N/10H/25H
  - e2 APPLY_AURA, MOD_SILENCE, tgt UNIT_CONE_ENEMY_104, r 15 yd, cone 60° (spell_cone) in 10N, cone 104° in 25N/10H/25H

#### SPIRIT_BURST 70503 Spirit Burst
Ids: 10N 70503, 25N 73806, 10H 73807, 25H 73808
- school shadow, cast 0 ms, duration until removed
  - e1 SCHOOL_DAMAGE, value 10N 18850..21150 / 25N 23563..26437 / 10H 28275..31725 / 25H 35100..36900, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 5 yd
  - e2 APPLY_AURA, TRANSFORM, tgt UNIT_CASTER, misc 15214
  - e3 APPLY_AURA, BLOCK_SPELL_FAMILY, tgt UNIT_CASTER

#### SUMMON_BROKEN_FROSTMOURNE 74081 Summon Broken Frostmourne
- school physical, cast 0 ms, duration 2.5 s
- attributes 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 1:NO_AURA_ICON, 1:NAME_IN_CHANNEL_BAR, 3:NO_CASTING_BAR_TEXT, 3:HIDE_CHANNEL_BAR
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, value 1, tgt UNIT_CASTER, every 2.5 s

#### SUMMON_BROKEN_FROSTMOURNE_2 72406 Summon Broken Frostmourne
- school physical, cast 3.5 s
- attributes 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 1:NAME_IN_CHANNEL_BAR, 3:NO_CASTING_BAR_TEXT, 3:HIDE_CHANNEL_BAR
  - e1 TRIGGER_SPELL, tgt UNIT_CASTER, triggers 73021

#### SUMMON_BROKEN_FROSTMOURNE_3 73017 Summon Broken Frostmourne
- school physical, cast 0 ms, speed 5 yd/s
- attributes 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 1:NAME_IN_CHANNEL_BAR, 3:NO_CASTING_BAR_TEXT, 3:HIDE_CHANNEL_BAR
  - e1 TRIGGER_MISSILE, value 1, tgt DEST_CASTER_FRONT, r 5 yd, triggers 72407

#### SUMMON_DRUDGE_GHOULS 70358 Summon Drudge Ghouls
- school physical, cast 500 ms, duration 3 s
- attributes 0:DO_NOT_SHEATH, 1:IS_SELF_CHANNELED, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, value 1, tgt UNIT_CASTER, every 1 s, triggers 70359

#### SUMMON_ICE_SPHERE 69104 Summon Ice Sphere
- school physical, cast 0 ms, speed 5 yd/s
- attributes 0:DO_NOT_LOG
  - e1 TRIGGER_MISSILE, value 1, tgt DEST_CASTER_RADIUS, r 10 yd, triggers 69103

#### SUMMON_SHAMBLING_HORROR 70372 Summon Shambling Horror
- school shadow, cast 1 s, duration until removed
- attributes 0:DO_NOT_SHEATH
  - e1 SUMMON, value 1, tgt DEST_CASTER_FRONT/DEST_DEST_RANDOM, r 15 yd, summons 37698

#### SUMMON_SPIRIT_BOMB_1 73581 Summon Spirit Bomb
- school shadow, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1 s, triggers 73579

#### SUMMON_SPIRIT_BOMB_2 74299 Summon Spirit Bomb
- school shadow, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 2 s, triggers 74302

#### SUMMON_TERENAS 72420 Summon Terenas
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG
  - e1 SUMMON, value 1, tgt DEST_CASTER_FRONT, r 6 yd, summons 38579

#### SUMMON_VALKYR 69037 Summon Val'kyr
- school shadow, cast 0 ms, duration until removed
  - e1 SUMMON, value 1, tgt DEST_CASTER_RADIUS, r 10 yd, summons 36609
- script spell_the_lich_king_summon_into_air

#### SUMMON_VALKYR_PERIODIC 74361 Summon Val'kyr Periodic
- school shadow, cast 0 ms, duration 3 s
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1 s, triggers 69037

#### TERENAS_LOSES_INSIDE 72572 Terenas Loses Inside
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 0:AURA_IS_DEBUFF, 1:NO_AURA_ICON
  - e1 APPLY_AURA, TRANSFORM, value 1, tgt UNIT_CASTER, misc 24648

#### TRIGGER_VILE_SPIRIT_HEROIC 73582 Trigger Vile Spirit (Inside, Heroic)
- school shadow, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY
- script spell_the_lich_king_trigger_vile_spirit
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 39190 0 (Trigger Vile Spirit (Inside, Heroic) - target Wicked Spirit)
- core src/server/game/Spells/SpellInfoCorrections.cpp:3274 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd`

#### VALKYR_CARRY 74445 Val'kyr Carry
- school shadow, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCRIPT_EFFECT, value 68985, tgt UNIT_TARGET_ANY
- script spell_the_lich_king_cast_back_to_caster

#### VALKYR_TARGET_SEARCH 69030 Val'kyr Target Search
- school physical, cast 0 ms, duration 5 s
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 3:ONLY_ON_PLAYER
  - e1 SCRIPT_EFFECT, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 80 yd
  - e2 APPLY_AURA, DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY
- script spell_the_lich_king_valkyr_target_search
- core src/server/game/Spells/SpellInfoCorrections.cpp:3214 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_20...`

#### VILE_SPIRITS 70498 Vile Spirits
- school physical, cast 500 ms, duration 5 s
- attributes 0:DO_NOT_SHEATH, 1:IS_SELF_CHANNELED, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_DUMMY, value 1, tgt UNIT_CASTER, every 500 ms, triggers 70497
  - e2 APPLY_AURA, LINKED, value 1, tgt UNIT_CASTER, triggers 70500
- script spell_the_lich_king_vile_spirits_aura

#### VILE_SPIRIT_DAMAGE_SEARCH 70502 Vile Spirit Damage Target Search
- school shadow, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 500 ms, triggers 70534

#### VILE_SPIRIT_MOVE_SEARCH 70501 Vile Spirit Move Target Search
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCRIPT_EFFECT, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd
- script spell_the_lich_king_vile_spirit_move_target_search

#### WINGS_OF_THE_DAMNED 74352 Wings of the Damned
- school shadow, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG
  - e1 APPLY_AURA, MOD_MINIMUM_SPEED, value 50, tgt UNIT_CASTER

#### 1557 Full Speed
- school physical, cast 0 ms, duration until removed
- attributes 1:NO_AURA_ICON
  - e1 APPLY_AURA, MOD_SPEED_ALWAYS, value 300, tgt UNIT_CASTER
- core src/server/game/ArenaSpectator/ArenaSpectator.h:39: `#define SPECTATOR_SPELL_SPEED 1557`
- core src/server/game/Spells/SpellInfo.cpp:2349 SpellInfo::_LoadImmunityInfo: `case 1557:`

#### 5000 [PH] Teleport to Undercity
- school physical, cast 2 s, range 20 yd
- attributes 0:DO_NOT_LOG
  - e1 TELEPORT_UNITS, value 1..6, tgt UNIT_TARGET_ALLY/DEST_DB
- core src/server/game/AI/CoreAI/CombatAI.h:97: `#define VEHICLE_DISMISS_TIME 5000`
- core src/server/game/AI/CreatureAI.h:34: `#define TIME_INTERVAL_LOOK 5000`
- core src/server/game/AI/CreatureAIImpl.h:48 RAND: `#define AI_DEFAULT_COOLDOWN 5000`
- core src/server/game/AI/SmartScripts/SmartAI.cpp:106 SmartAI::UpdateDespawn: `mDespawnTime = 5000;`
- core src/server/game/AI/SmartScripts/SmartAI.cpp:1336 SmartAI::StopFollow: `SetDespawnTime(5000);`
- core src/server/game/AI/SmartScripts/SmartScript.cpp:663 SmartScript::ProcessAction: `caster = unit->SummonTrigger(unit->GetPositionX(), unit->GetPositionY(), unit->GetPositionZ(), unit->GetOrientation(), 5000);`
- core src/server/game/AI/SmartScripts/SmartScript.cpp:3513 SmartScript::ProcessTimedAction: `RecalcTimer(e, 5000, 5000);`
- core src/server/game/Battlegrounds/Battleground.cpp:509 Battleground::_ProcessJoin: `if (m_ResetStatTimer > 5000)`
- core src/server/game/Battlegrounds/BattlegroundMgr.cpp:801 BattlegroundMgr::GetMaxRatingDifference: `diff = 5000;`
- core src/server/game/Battlegrounds/Zones/BattlegroundDS.h:69: `BG_DS_PIPE_KNOCKBACK_FIRST_DELAY = 5000,`
- core src/server/game/Battlegrounds/Zones/BattlegroundSA.cpp:428 BattlegroundSA::PostUpdateImpl: `UpdateWaitTimer = 5000;`
- core src/server/game/DungeonFinding/LFGMgr.cpp:1113: `m_raidBrowserUpdateTimer[team] = 5000;`
- core src/server/game/Entities/Player/Player.cpp:1889 Player::RegenerateAll: `if (m_foodEmoteTimerCount >= 5000)`
- core src/server/game/Entities/Player/Player.cpp:1913 Player::RegenerateAll: `m_foodEmoteTimerCount -= 5000;`
- core src/server/game/Entities/Player/Player.h:2690: `static constexpr uint32 ROOT_LANDING_GRACE_MS = 5000;`
- core src/server/game/Entities/Unit/Unit.cpp:13520 Unit::IsUnderLastManaUseEffect: `return getMSTimeDiff(m_lastManaUse, GameTime::GetGameTimeMS().count()) < 5000;`
- core src/server/game/Entities/Unit/Unit.h:622: `#define REACTIVE_TIMER_START 5000`
- core src/server/game/Maps/Map.cpp:476 Map::Update: `_respawnCheckTimer = 5000; // Check every 5 seconds`
- core src/server/game/Miscellaneous/Language.h:1060: `// acore strings 5000-9999`
- core src/server/game/Miscellaneous/Language.h:1061: `LANG_COMMAND_FREEZE = 5000,`
- core src/server/game/Movement/MovementGenerators/RandomMovementGenerator.cpp:261 DoInitialize: `_nextMoveTime.Reset(creature->GetSpawnId() && creature->GetWanderDistance() == _wanderDistance ? urand(1, 5000) : 0);`
- core src/server/game/Movement/MovementGenerators/TargetedMovementGenerator.h:41: `: AbstractFollower(target), i_leashExtensionTimer(5000), i_path(nullptr), i_recheckDistance(0), i_recalculateTravel(true), _range(range), _angle(angle), _fallbackPositioning(false), m_currentMode(C...`
- core src/server/game/Server/WorldSession.cpp:1666 WorldSession::SendTimeSync: `_timeSyncTimer = _timeSyncNextCounter == 0 ? 5000 : 10000;`
- core src/server/game/Spells/SpellInfoCorrections.cpp:1466 SpellMgr::LoadSpellInfoCorrections: `spellInfo->RecoveryTime = 5000;`
- core src/server/game/Spells/SpellInfoCorrections.cpp:1467 SpellMgr::LoadSpellInfoCorrections: `spellInfo->CategoryRecoveryTime = 5000;`
- core src/server/game/Spells/SpellInfoCorrections.cpp:2053 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].Amplitude = 5000; // Duration 5 secs, amplitude 8 secs...`
- core src/server/game/Warden/WardenPayloadMgr.h:115: `static uint16 constexpr WardenPayloadOffsetMin = 5000;`

#### 73530 Shadow Trap
From creature 39137 permanent aura (creature_template_addon).
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER
- script spell_the_lich_king_shadow_trap_visual_aura
- core src/server/game/Spells/SpellInfoCorrections.cpp:3167 SpellMgr::LoadSpellInfoCorrections: `spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(28); // 5 seconds`

#### 73572 Spirit Bomb
From creature 39189 permanent aura (creature_template_addon).
- school shadow, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### 72372 Terenas Menethil
From creature 39217 permanent aura (creature_template_addon).
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### 72399 Broken Frostmourne
From 72405 effect 1 trigger.
- school physical, cast 0 ms, speed 3 yd/s
- attributes 0:DO_NOT_LOG
  - e1 DUMMY, tgt DEST_CASTER

#### 72754 Defile
From 72743 effect 1 trigger.
Ids: 10N 72754, 25N 73708, 10H 73709, 25H 73710
- school shadow, cast 0 ms, duration 1 s
- attributes 1:NO_AURA_ICON, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 3000 / 25N 5000 / 10H 6500 / 25H 10000, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY
  - e2 APPLY_AURA, DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY
- script spell_the_lich_king_defile
- core src/server/game/Spells/SpellInfoCorrections.cpp:3207 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd spellInfo->Effects[EFFECT_1].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_20...`

#### 68986 Harvest Soul
From 68980 effect 3 trigger.
- school shadow, cast 0 ms, duration until removed, range 60 yd
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES
  - e1 SUMMON, value 1, tgt DEST_CASTER_BACK, r 1 yd, summons 36598

#### 71440 Harvest Soul
From 71372 effect 2 trigger.
Ids: 10N 71440, 25N 76379, 10H 71440, 25H 76379
- school shadow, cast 0 ms, range 50000 yd, speed 10 yd/s
- attributes 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 5:ALLOW_WHILE_STUNNED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 DUMMY, tgt UNIT_NEARBY_ENTRY
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 36597 0 (Harvest Soul - target The Lich King)

#### 69110 Ice Burst Target Search
From 69109 effect 1 trigger.
- school frost, cast 0 ms
- attributes 0:DO_NOT_LOG, 3:ONLY_ON_PLAYER
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 4 yd
- script spell_the_lich_king_ice_burst_target_search

#### 69092 Ice Pulse
From 69091 effect 1 trigger.
- school frost, cast 0 ms, range 50000 yd, speed 60 yd/s
  - e1 FORCE_CAST, tgt UNIT_CHANNEL_TARGET, triggers 69099

#### 71773 Light's Blessing
From 71797 effect 1 trigger.
- school holy, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 1:NO_AURA_ICON, 5:ALLOW_WHILE_STUNNED
  - e1 APPLY_AURA, MOD_INCREASE_SPEED, value 100, tgt UNIT_CASTER
  - e2 SEND_EVENT, tgt UNIT_CASTER, misc 23498

#### 72376 Raise Dead
From 71769 effect 1 trigger.
- school shadow, cast 0 ms
- attributes 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_AURA_ICON, 2:ALLOW_DEAD_TARGET, 3:ONLY_ON_PLAYER
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY
- core src/server/game/Spells/SpellInfoCorrections.cpp:3140 SpellMgr::LoadSpellInfoCorrections: `spellInfo->MaxAffectedTargets = 4; spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS); // 50000yd`

#### 68983 Remorseless Winter
From 68981 effect 1 trigger.
Ids: 10N 68983, 25N 73791, 10H 73792, 25H 73793
- school frost, cast 0 ms
  - e1 SCHOOL_DAMAGE, value 10N 7069..7931 / 25N 9425..10575 / 10H 9425..10575 / 25H 14138..15862, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 45 yd

#### 73540 Summon Shadow Trap
From 73539 effect 1 trigger.
- school shadow, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 SUMMON, value 1, tgt DEST_DEST, summons 39137
- core src/server/game/Spells/SpellInfoCorrections.cpp:3161 SpellMgr::LoadSpellInfoCorrections: `spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(3); // 60 seconds`

#### 74282 Shadow Trap
From 73525 effect 1 trigger.
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 3:ONLY_ON_PLAYER
  - e1 SCRIPT_EFFECT, value 73529, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY
- script spell_the_lich_king_shadow_trap_periodic
- core src/server/game/Spells/SpellInfoCorrections.cpp:3179 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_3_YARDS); // 3yd`

#### 73021 Summon Broken Frostmourne
From 72406 effect 1 trigger.
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 1:NO_AURA_ICON, 1:NAME_IN_CHANNEL_BAR, 3:NO_CASTING_BAR_TEXT, 3:HIDE_CHANNEL_BAR
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### 72407 Summon Broken Frostmourne
From 73017 effect 1 trigger.
- school physical, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG
  - e1 SUMMON, tgt DEST_DEST, summons 38584

#### 70359 Summon Drudge Ghouls Effect
From 70358 effect 1 trigger.
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG
  - e1 SUMMON, value 1, tgt DEST_CASTER_RANDOM, r 10 yd, summons 37695

#### 69103 Summon Ice Sphere
From 69104 effect 1 trigger.
- school physical, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG
  - e1 SUMMON, value 1, tgt DEST_DEST, summons 36633

#### 73579 Summon Spirit Bomb
From 73581 effect 1 trigger.
- school shadow, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 SUMMON, value 1, tgt DEST_CASTER_RANDOM, r 44 yd, summons 39189
- script spell_the_lich_king_summon_into_air
- core src/server/game/Spells/SpellInfoCorrections.cpp:3268 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_25_YARDS); // 25yd`

#### 74302 Summon Spirit Bomb
From 74299 effect 1 trigger.
Ids: 10N 74302, 25N 74341, 10H 74342, 25H 74343
- school shadow, cast 0 ms
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 3:ONLY_ON_PLAYER
  - e1 SCRIPT_EFFECT, value 74300, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY
- script spell_the_lich_king_summon_spirit_bomb
- core src/server/game/Spells/SpellInfoCorrections.cpp:3254 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd spellInfo->MaxAffectedTargets = 1;`
- core src/server/game/Spells/SpellInfoCorrections.cpp:3261 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_200_YARDS); // 200yd spellInfo->MaxAffectedTargets = 3;`

#### 70497 Summon Vile Spirits Effect
From 70498 effect 1 trigger.
- school physical, cast 0 ms, duration 120 s, speed 20 yd/s
- attributes 0:DO_NOT_LOG
  - e1 SUMMON, value 1, tgt DEST_CASTER_RANDOM, r 13 yd, summons 37799
- script spell_the_lich_king_summon_into_air

#### 70500 Summon Vile Spirits Visual Periodic
From 70498 effect 2 trigger.
- school physical, cast 0 ms, duration 10 s
- attributes 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 1:NO_AURA_ICON, 2:NOT_AN_ACTION
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, value 1, tgt UNIT_CASTER, every 150 ms, triggers 70499

#### 70534 Vile Spirit Damage Target Search
From 70502 effect 1 trigger.
- school shadow, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 5 yd
- script spell_the_lich_king_vile_spirit_damage_target_search

#### 69099 Ice Pulse
From 69092 effect 1 trigger.
Ids: 10N 69099, 25N 73776, 10H 73777, 25H 73778
- school frost, cast 0 ms, range 50000 yd
- attributes 3:IGNORE_CASTER_MODIFIERS, 4:NO_CAST_LOG, 4:DO_NOT_LOG_CASTER, 5:IGNORE_AREA_EFFECT_PVP_CHECK
  - e1 SCHOOL_DAMAGE, value 10N 2828..3172 / 25N 4713..5287 / 10H 4713..5287 / 25H 7540..8460, tgt DEST_CASTER/UNIT_DEST_AREA_ALLY, r 5 yd
- core src/server/game/Spells/SpellInfoCorrections.cpp:3112 SpellMgr::LoadSpellInfoCorrections: `69099, // Ice Pulse 10n`
- core src/server/game/Spells/SpellInfoCorrections.cpp:3113 SpellMgr::LoadSpellInfoCorrections: `73776, // Ice Pulse 25n`
- core src/server/game/Spells/SpellInfoCorrections.cpp:3114 SpellMgr::LoadSpellInfoCorrections: `73777, // Ice Pulse 10h`
- core src/server/game/Spells/SpellInfoCorrections.cpp:3115 SpellMgr::LoadSpellInfoCorrections: `73778 // Ice Pulse 25h`

#### 70499 Summon Vile Spirits Effect
From 70500 effect 1 trigger.
- school physical, cast 0 ms, speed 10 yd/s
- attributes 0:DO_NOT_LOG
  - e1 DUMMY, tgt DEST_CASTER_RANDOM
- script spell_the_lich_king_vile_spirits_visual

### Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 22515 | World Trigger | 10N | 4,121 | 2.50 | 6.94 | 2 s | 7.5 | IMMUNE_TO_PC, IMMUNE_TO_NPC, NOT_SELECTABLE | Flight 1 | - |
| 36171 | World Trigger (Infinite AOI) | 10N | 4,121 | 2.50 | 6.94 | 2 s | 1 | NOT_SELECTABLE | Flight 1 | - |
| 36597 | The Lich King | 10N | 17,431,250 | 5.00 | 12.00 | 1.5 s | 139 | IMMUNE_TO_NPC | - | boss_the_lich_king |
| 39166 | The Lich King | 25N | 61,009,375 | 5.00 | 12.00 | 1.5 s | 276.1 | IMMUNE_TO_NPC | - | - |
| 39167 | The Lich King | 10H | 29,458,813 | 5.00 | 12.00 | 1.5 s | 244.3 | IMMUNE_TO_NPC | - | - |
| 39168 | The Lich King | 25H | 103,151,165 | 5.00 | 12.00 | 1.5 s | 492.9 | IMMUNE_TO_NPC | - | - |
| 36598 | Strangulate Vehicle | 10N | 27,890,000 | 2.50 | 4.90 | 2 s | 1 | IMMUNE_TO_NPC, NOT_SELECTABLE | Ground 1, Flight 2 | npc_strangulate_vehicle |
| 36609 | Val'kyr Shadowguard | 10N | 450,001 | 2.50 | 4.90 | 2 s | 1 | NON_ATTACKABLE, IMMUNE_TO_NPC | Flight 1 | npc_valkyr_shadowguard |
| 39120 | Val'kyr Shadowguard | 25N | 693,000 | 2.50 | 4.90 | 2 s | 1 | NON_ATTACKABLE, IMMUNE_TO_NPC | Flight 1 | - |
| 39121 | Val'kyr Shadowguard | 10H | 1,417,500 | 2.50 | 5.60 | 2 s | 1 | NON_ATTACKABLE, IMMUNE_TO_NPC | Flight 1 | - |
| 39122 | Val'kyr Shadowguard | 25H | 2,992,500 | 2.50 | 5.60 | 2 s | 1 | NON_ATTACKABLE, IMMUNE_TO_NPC | Flight 1 | - |
| 36633 | Ice Sphere | 10N | 6,000 | 3.00 | 3.00 | 2 s | 1 | - | - | npc_icc_ice_sphere |
| 39305 | Ice Sphere | 25N | 18,000 | 3.00 | 3.00 | 2 s | 1 | - | - | - |
| 39306 | Ice Sphere | 10H | 15,001 | 3.00 | 3.00 | 2 s | 1 | - | - | - |
| 39307 | Ice Sphere | 25H | 54,000 | 3.00 | 3.00 | 2 s | 1 | - | - | - |
| 36701 | Raging Spirit | 10N | 752,584 | 5.00 | 10.00 | 2 s | 66.4 | - | - | npc_raging_spirit |
| 39302 | Raging Spirit | 25N | 2,656,202 | 5.00 | 10.00 | 2 s | 152.4 | - | - | - |
| 39303 | Raging Spirit | 10H | 1,227,160 | 5.00 | 10.00 | 2 s | 95.2 | - | - | - |
| 39304 | Raging Spirit | 25H | 4,150,033 | 5.00 | 10.00 | 2 s | 219.2 | - | - | - |
| 36824 | Spirit Warden | 10N | 252,000 | 2.50 | 7.00 | 2 s | 20 | - | - | npc_spirit_warden |
| 39296 | Spirit Warden | 25N | 252,000 | 2.50 | 7.00 | 2 s | 20 | - | - | - |
| 36824 | Spirit Warden | 10H | 252,000 | 2.50 | 7.00 | 2 s | 20 | - | - | npc_spirit_warden |
| 39296 | Spirit Warden | 25H | 252,000 | 2.50 | 7.00 | 2 s | 20 | - | - | - |
| 37695 | Drudge Ghoul | 10N | 252,000 | 2.00 | 7.00 | 2 s | 8.5 | - | - | npc_icc_lk_checktarget |
| 39309 | Drudge Ghoul | 25N | 504,000 | 2.00 | 7.00 | 2 s | 20.7 | - | - | - |
| 39310 | Drudge Ghoul | 10H | 378,000 | 2.00 | 7.00 | 2 s | 13.2 | - | - | - |
| 39311 | Drudge Ghoul | 25H | 756,000 | 2.00 | 7.00 | 2 s | 29.43 | - | - | - |
| 37698 | Shambling Horror | 10N | 2,000,006 | 3.50 | 8.00 | 2 s | 50 | - | - | npc_shambling_horror_icc |
| 39299 | Shambling Horror | 25N | 3,999,998 | 3.50 | 8.00 | 2 s | 131.9 | - | - | - |
| 39300 | Shambling Horror | 10H | 3,000,002 | 3.50 | 8.00 | 2 s | 90.5 | - | - | - |
| 39301 | Shambling Horror | 25H | 6,000,004 | 3.50 | 8.00 | 2 s | 214.8 | - | - | - |
| 37799 | Vile Spirit | 10N | 66,000 | 7.00 | 7.00 | 2 s | 1 | PACIFIED | Swim 1, Flight 1 | npc_icc_lk_checktarget |
| 39284 | Vile Spirit | 25N | 200,000 | 7.00 | 7.00 | 2 s | 1 | PACIFIED | Swim 1, Flight 1 | - |
| 39285 | Vile Spirit | 10H | 90,001 | 7.00 | 7.00 | 2 s | 1 | PACIFIED | Swim 1, Flight 1 | - |
| 39286 | Vile Spirit | 25H | 270,001 | 7.00 | 7.00 | 2 s | 1 | PACIFIED | Swim 1, Flight 1 | - |
| 38579 | Terenas Menethil | 10N | 315,000 | 2.50 | 7.00 | 2 s | 30 | - | - | - |
| 38584 | Frostmourne Trigger | 10N | 12,600 | 3.00 | 3.00 | 2 s | 1 | IMMUNE_TO_NPC, NOT_SELECTABLE | Flight 1 | - |
| 38757 | Defile | 10N | 13,945 | 3.00 | 3.00 | 2 s | 1 | IMMUNE_TO_NPC, NOT_SELECTABLE | - | - |
| 38995 | Highlord Tirion Fordring | 10N | 13,945,000 | 2.50 | 8.00 | 2 s | 15.5 | - | - | npc_tirion_fordring_tft |
| 39137 | Shadow Trap | 10N | 13,945 | 2.50 | 8.00 | 2 s | 1 | NOT_SELECTABLE | - | - |
| 39189 | Spirit Bomb | 10N | 13,481 | 3.50 | 3.50 | 2 s | 1 | NOT_SELECTABLE | Flight 1 | npc_lk_spirit_bomb |
| 39190 | Wicked Spirit | 10N | 2,000 | 3.88 | 3.85 | 2 s | 1 | PACIFIED | Swim 1, Flight 1 | npc_lk_wicked_spirit |
| 39287 | Wicked Spirit | 25N | 6,000 | 3.88 | 3.85 | 2 s | 1 | PACIFIED | Swim 1, Flight 1 | - |
| 39288 | Wicked Spirit | 10H | 4,000 | 3.88 | 3.85 | 2 s | 1 | PACIFIED | Swim 1, Flight 1 | - |
| 39289 | Wicked Spirit | 25H | 8,001 | 3.88 | 3.85 | 2 s | 1 | PACIFIED | Swim 1, Flight 1 | - |
| 39217 | Terenas Menethil | 10N | 315,000 | 2.50 | 7.00 | 2 s | 14.2 | DISABLE_MOVE | - | npc_terenas_menethil |

Immunities (`creature_immunities`):

- The Lich King 36597, The Lich King 39166, The Lich King 39167, The Lich King 39168, Raging Spirit 36701, Raging Spirit 39302, Raging Spirit 39303, Raging Spirit 39304: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,INTERRUPT,DAZE,SAPPED; effects KNOCK_BACK,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST
- Val'kyr Shadowguard 36609, Val'kyr Shadowguard 39120, Val'kyr Shadowguard 39121, Val'kyr Shadowguard 39122: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,INTERRUPT,SAPPED; effects KNOCK_BACK,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST
- Ice Sphere 36633, Ice Sphere 39305, Ice Sphere 39306, Ice Sphere 39307, Wicked Spirit 39190, Wicked Spirit 39287, Wicked Spirit 39288, Wicked Spirit 39289: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,INTERRUPT,DAZE,SAPPED; effects KNOCK_BACK,ATTACK_ME,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST; auras MOD_TAUNT
- Spirit Warden 36824, Spirit Warden 39296: mechanics FEAR,HORROR; effects ATTACK_ME; auras MOD_TAUNT
- Drudge Ghoul 37695, Drudge Ghoul 39309, Drudge Ghoul 39310, Drudge Ghoul 39311: mechanics CHARM,FEAR,HORROR
- Shambling Horror 37698, Shambling Horror 39299, Shambling Horror 39300, Shambling Horror 39301: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,ROOT,SILENCE,SLEEP,SNARE,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,INTERRUPT,DAZE,SAPPED; effects KNOCK_BACK,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST
- Vile Spirit 37799, Vile Spirit 39284, Vile Spirit 39285, Vile Spirit 39286: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,INTERRUPT,SAPPED

## Measured: the-lich-king

A trace cannot show creature auras, add deaths, or the target of an untargeted triggered instant (docs/systems/observability.md, What a trace cannot tell you). Hit radii are centre to centre from the snapshot before the hit, so they run up to a snapshot's movement wide.

### 25N: 10 pulls, length p50 6:56 (max 15:11)

#### Hostile hits on the raid

Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when half the hits land within 2 yd of its edge: distance past the recorded radius.

| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |
|---|---|---|---|---|---|---|---|---|
| Infest 73779 | The Lich King 36597 | 1041.6 | 0:07 | 1.0 s/1.0 s/18.1 s | 6/25 | 2,577/9,733 | 12.2/30.9 / 3.5 | - |
| Pain and Suffering 73788 | The Lich King 36597 | 565.9 | 3:37 | 0.9 s/1.0 s/1.2 s | 8/19 | 776/4,834 | 55.1/58.2 / 51.0 | - |
| Remorseless Winter 73791 | The Lich King 36597 | 29.0 | 3:36 | 0.9 s/1.0 s/1.1 s | 3/18 | 9,106/9,982 | 27.3/41.0 / 45.8 | - |
| Soul Shriek 73800 | Raging Spirit 36701 | 28.4 | 4:11 | 5.5 s/12.1 s/14.5 s | 1/15 | 27,474/30,193 | 9.9/14.6 / 5.7 | - |
| Soul Reaper 73797 | The Lich King 36597 | 11.2 | 5:16 | 5.0 s/5.1 s/27.6 s | 1/1 | 43,465/51,216 | - | - |
| Defile 73708 | Defile 38757 | 10.1 | 5:41 | 0.9 s/25.5 s/65.1 s | 1/7 | 5,000/10,492 | 9.2/17.6 / 10.0 | - |
| Shockwave 73794 | Shambling Horror 37698 | 4.7 | 1:02 | 22.8 s/37.3 s/123.7 s | 1/13 | 27,894/67,801 | 8.7/15.4 / 3.3 | - |
| Ice Burst 73773 | Ice Sphere 36633 | 2.7 | 5:10 | 0.6 s/0.6 s/0.6 s | 9/14 | 14,015/15,229 | 5.8/10.5 / 10.9 | - |
| Necrotic Plague 73912 | The Lich King 36597 | 0.1 | 2:06 | -/-/- | 1/1 | 97,000/97,000 | - | - |

#### Hostile casts

| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |
|---|---|---|---|---|
| Boss Hittin' Ya 73879 | The Lich King 36597, Raging Spirit 36701 | 151.5 | 0:03 | 0.9 s/1.9 s/6.6 s |
| Ice Burst Target Search 69110 | Ice Sphere 36633 | 91.2 | 3:44 | 0.4 s/0.5 s/1.0 s |
| Remorseless Winter 73791 | The Lich King 36597 | 62.5 | 3:36 | 0.9 s/1.0 s/1.1 s |
| Plague Siphon 74074 | The Lich King 36597 | 33.0 | 0:31 | 0.1 s/3.2 s/15.0 s |
| Pain and Suffering 73788 | The Lich King 36597 | 30.3 | 3:36 | 1.9 s/2.1 s/2.3 s |
| Summon Drudge Ghouls Effect 70359 | The Lich King 36597 | 21.9 | 0:11 | 0.9 s/1.0 s/28.1 s |
| Infest 73779 | The Lich King 36597 | 19.5 | 0:04 | 22.5 s/22.6 s/23.6 s |
| Summon Val'kyr 69037 | The Lich King 36597 | 14.7 | 4:56 | 0.9 s/1.0 s/43.1 s |
| Soul Shriek 73800 | Raging Spirit 36701 | 11.7 | 3:52 | 5.5 s/12.1 s/14.3 s |
| Ice Pulse 69091 | Ice Sphere 36633 | 8.6 | 3:43 | 7.4 s/7.6 s/7.7 s |
| Summon Ice Sphere 69104 | The Lich King 36597 | 8.3 | 3:41 | 7.5 s/7.6 s/7.6 s |
| Summon Ice Sphere 69103 | The Lich King 36597 | 8.3 | 3:43 | 7.5 s/7.6 s/7.6 s |
| Ice Sphere 69090 | Ice Sphere 36633 | 8.3 | 3:43 | 7.5 s/7.6 s/7.7 s |
| Summon Drudge Ghouls 70358 | The Lich King 36597 | 7.3 | 0:09 | 30.0 s/30.0 s/30.1 s |
| Necrotic Plague 73912 | The Lich King 36597 | 6.8 | 0:30 | 30.2 s/30.5 s/30.9 s |
| Soul Reaper 73797 | The Lich King 36597 | 6.1 | 5:16 | 30.5 s/31.4 s/33.7 s |
| Defile 72762 | The Lich King 36597 | 5.9 | 5:14 | 32.5 s/32.6 s/36.5 s |
| Shockwave 73794 | Shambling Horror 37698 | 5.6 | 0:39 | 21.2 s/34.6 s/60.9 s |

#### Units that appear

Waves: first sightings within 3 s. Distance from the boss at first sight.

| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |
|---|---|---|---|---|---|---|
| Drudge Ghoul 37695 | 21.9 | 0:11 | 30.0 s | 3 | 7.5/9.6 | 725,140 |
| Shambling Horror 37698 | 3.6 | 0:16 | 60.1 s | 1 | 15.3/23.4 | 5,199,997 |
| Raging Spirit 36701 | 3.0 | 3:38 | 20.0 s | 1 | 47.7/56.9 | 2,656,202 |
| Val'kyr Shadowguard 36609 | 14.7 | 4:56 | 45.0 s | 3 | 10.0/10.0 | 997,067 |

#### Speeds while moving (yd/s)

| Unit | Samples | p50 | p90 | max |
|---|---|---|---|---|
| The Lich King 36597 | 1302 | 11.96 | 12.26 | 14.28 |
| Raging Spirit 36701 | 1270 | 9.96 | 10.19 | 11.73 |
| Shambling Horror 37698 | 520 | 7.98 | 8.12 | 8.59 |
| Drudge Ghoul 37695 | 6315 | 6.84 | 7.09 | 8.20 |
| Val'kyr Shadowguard 36609 | 11173 | 2.59 | 4.84 | 50.88 |
| Ice Sphere 36633 | 3553 | 3.00 | 3.07 | 3.52 |

#### Melee on the raid

| Unit | Swings/pull | Swing p50/p90 | Interval p50 |
|---|---|---|---|
| The Lich King 36597 (boss) | 123.1 | 28,581/42,620 | 1.88 s |
| Drudge Ghoul 37695 | 134.2 | 4,973/8,020 | 2.41 s |
| Raging Spirit 36701 | 39.6 | 20,205/28,917 | 2.45 s |
| Shambling Horror 37698 | 28.0 | 16,292/21,041 | 2.46 s |

Traces: 631_140_the-lich-king_1797199595.ndjson, 631_166_the-lich-king_1797199722.ndjson, 631_170_the-lich-king_1797199722.ndjson, 631_145_the-lich-king_1797199613.ndjson, 631_175_the-lich-king_1797199786.ndjson, 631_177_the-lich-king_1797199817.ndjson, 631_125_the-lich-king_1797199488.ndjson, 631_164_the-lich-king_1797199701.ndjson, 631_172_the-lich-king_1797199752.ndjson, 631_152_the-lich-king_1797199647.ndjson

### 25H: 10 pulls, length p50 5:49 (max 6:36)

#### Hostile hits on the raid

Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when half the hits land within 2 yd of its edge: distance past the recorded radius.

| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |
|---|---|---|---|---|---|---|---|---|
| Infest 73781 | The Lich King 36597 | 628.4 | 0:07 | 1.0 s/1.0 s/18.5 s | 6/25 | 4,305/18,449 | 17.8/31.4 / 4.6 | - |
| Shockwave 73796 | Shambling Horror 37698 | 8.9 | 0:41 | 12.6 s/33.8 s/97.6 s | 1/5 | 51,311/121,745 | 7.8/17.3 / 4.0 | - |
| Necrotic Plague 73914 | The Lich King 36597 | 0.5 | 0:35 | 30.2 s/30.2 s/30.2 s | 1/1 | 145,500/149,865 | - | - |

#### Hostile casts

| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |
|---|---|---|---|---|
| Boss Hittin' Ya 73879 | The Lich King 36597 | 60.3 | 0:01 | 1.8 s/3.7 s/10.7 s |
| Plague Siphon 74074 | The Lich King 36597 | 56.1 | 0:31 | 0.2 s/3.6 s/13.5 s |
| Summon Drudge Ghouls Effect 70359 | The Lich King 36597 | 32.1 | 0:11 | 0.9 s/1.0 s/28.1 s |
| Dazed 1604 | Drudge Ghoul 37695, Shambling Horror 37698 | 27.8 | 1:30 | 0.7 s/4.1 s/21.2 s |
| Summon Shadow Trap 73539 | The Lich King 36597 | 19.2 | 0:16 | 15.5 s/15.6 s/16.6 s |
| Summon Shadow Trap 73540 | The Lich King 36597 | 19.2 | 0:18 | 13.7 s/16.0 s/18.0 s |
| Infest 73781 | The Lich King 36597 | 14.1 | 0:04 | 22.5 s/22.6 s/23.0 s |
| Summon Drudge Ghouls 70358 | The Lich King 36597 | 10.7 | 0:09 | 30.0 s/30.1 s/30.1 s |
| Enrage 72148 | Shambling Horror 37698 | 10.6 | 0:29 | 10.1 s/22.3 s/41.9 s |
| Necrotic Plague 73914 | The Lich King 36597 | 9.8 | 0:30 | 30.2 s/30.6 s/30.9 s |
| Shockwave 73796 | Shambling Horror 37698 | 9.0 | 0:39 | 11.8 s/24.2 s/59.9 s |
| Summon Shambling Horror 70372 | The Lich King 36597 | 5.4 | 0:14 | 60.0 s/60.1 s/60.8 s |
| Frenzy 28747 | Shambling Horror 37698 | 4.2 | 0:56 | 38.7 s/58.7 s/83.2 s |
| Kill Frostmourne Players 75127 | The Lich King 36597 | 0.7 | 5:49 | -/-/- |

#### Units that appear

Waves: first sightings within 3 s. Distance from the boss at first sight.

| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |
|---|---|---|---|---|---|---|
| Drudge Ghoul 37695 | 32.1 | 0:11 | 30.0 s | 3 | 7.6/9.4 | 1,087,710 |
| Shambling Horror 37698 | 5.4 | 0:16 | 60.2 s | 1 | 15.0/22.5 | 7,800,005 |

#### Speeds while moving (yd/s)

| Unit | Samples | p50 | p90 | max |
|---|---|---|---|---|
| The Lich King 36597 | 557 | 11.97 | 12.19 | 13.10 |
| Shambling Horror 37698 | 2037 | 7.98 | 8.15 | 9.30 |
| Drudge Ghoul 37695 | 14003 | 6.93 | 7.11 | 8.29 |

#### Melee on the raid

| Unit | Swings/pull | Swing p50/p90 | Interval p50 |
|---|---|---|---|
| The Lich King 36597 (boss) | 67.0 | 57,966/188,699 | 1.89 s |
| Drudge Ghoul 37695 | 451.5 | 6,509/10,776 | 2.27 s |
| Shambling Horror 37698 | 55.2 | 29,336/73,535 | 2.43 s |

Traces: 631_190_the-lich-king_1797199951.ndjson, 631_187_the-lich-king_1797199927.ndjson, 631_174_the-lich-king_1797199786.ndjson, 631_185_the-lich-king_1797199908.ndjson, 631_179_the-lich-king_1797199835.ndjson, 631_165_the-lich-king_1797199724.ndjson, 631_163_the-lich-king_1797199702.ndjson, 631_157_the-lich-king_1797199684.ndjson, 631_153_the-lich-king_1797199665.ndjson, 631_159_the-lich-king_1797199700.ndjson
