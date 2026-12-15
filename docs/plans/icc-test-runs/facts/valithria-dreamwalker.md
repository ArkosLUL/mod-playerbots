# Valithria Dreamwalker: fight-model facts

Generated 2026-12-15 by `tools/botobs/fightmodel.py`: `static` on
`boss_valithria_dreamwalker.cpp` with that day's world DB and server DBCs;
`measure` on the 10 newest 25N and 25H traces of window 156 (build
`50b75b0cb`). Regenerate: `fightmodel.py static <script> --out <file>`,
`fightmodel.py measure --boss valithria-dreamwalker --diff 1 --diff 3`.

## Gaps

Checked against the State in [the polish
log](../polish/valithria-dreamwalker.md) and [the raid
doc](../../../raids/icecrown-citadel/valithria-dreamwalker.md); a fact either
already holds is left out. Contradictions were settled from the core source.

**Contradicts**

1. **Suppressers first come at 1:10, and zombies never speed up** (raid doc,
   Adds row: "on decaying timers (floor 5 s), first at ... Suppresser 37863
   10 s"; polish log L21-22: "adds spawn from the doors on decaying timers").
   Settled from the source: the suppresser timer has only its 60 s periodic
   effect, no immediate summon like the other four (Spells: TIMER_SUPPRESSER
   70912 e1), and no `SPELL_ATTR5_EXTRA_INITIAL_PERIOD`, so its first tick
   lands a full period after the 10 s apply (`SpellAuraEffects.cpp` 663-686);
   the zombie timer has no decay script (Spells: TIMER_BLISTERING_ZOMBIE
   70914, no `script` line). The decay script cuts each interval from the
   third by 5, 3, 2 or 1 s (skeleton, abomination, suppressers, archmage),
   floor 5 s (`boss_valithria_dreamwalker.cpp` 1195-1222). Scratch scan of the
   20 traces, first sightings, the same in every pull within 0.3 s:

   | Add | First | Intervals after it (s) |
   |---|---|---|
   | Abomination | 0:05 | 60, 60, 57, 54, 51, 48, 45, 42, 39 |
   | 6 suppressers | 1:10 | 60, 58, 56, 54, 52, 50, 48 |
   | Zombie | 0:15 | 30 throughout (11-16 a pull) |
   | Archmage | 0:20 | 30, 30, 29, 28, 27, 26, 25 ... (4 more at the pull) |
   | Skeleton | 0:30 | 60, 60, 55, 50, 45, 40, 35, 30, 25, 20, 15 |

   Each wave can be read ahead off its timer aura on the controller
   (`AuraEffect::GetPeriodicTimer()`), so the door stand (decision 201) and
   the trap walk (221) could meet a wave on the clock; its doors show only at
   the spawn.
2. **A Mana Void burns for 30 s, not 36 s** (raid doc, Mana Void row:
   "burning mana within 6 yd every 0.5 s ... for 36 s"). Settled from the
   source: a correction sets the void's aura to 30 s (Spells: 71085 Mana Void,
   `core` SpellInfoCorrections.cpp:3033), while the void itself despawns at
   36 s (`boss_valithria_dreamwalker.cpp` 714). Scratch scan: a void's last
   burn came at most 29.0 s (25N, 21 voids) and 30.0 s (25H, 23 voids) after
   its first sighting. Bots treat a void as live while the creature lives
   (`ValithriaTick.cpp` 92-95), so each one blocks spots and moves mana users
   for 6 s past its burn.
3. **On 10N, Gut Spray is a 15° cone** (raid doc, Gut Spray row: "instant
   104° cone"). Settled from the source: the `spell_cone` row (70633, 15)
   covers the 10N id only (Spells: GUT_SPRAY 70633, "cone 15° (spell_cone) in
   10N"); `SpellMgr::GetSpellCone` keys on the first rank, and difficulty ids
   are no ranks, so 25N, 10H and 25H keep `UNIT_CONE_ENEMY_104`'s 104°. The
   spray dodge works off 104° widened to 120° at every size (raid doc, Spray
   dodge), so on the pending 10N check bots dodge far more than they need.

**Missing**

4. **Heroic Nightmare Clouds wear her down.** Each of the 9 Nightmare Clouds
   38421 carries Nightmare Cloud 71970, which every 3 s casts Nightmares on
   her: 5,500 nature on 10H, 8,000 on 25H (Spells: NIGHTMARE_CLOUD 71970,
   71946 Nightmares with its condition on 36789; `creature_template_addon`
   38421 `71939 71970`). They share phase 4 with her (spawn phase masks 20
   and 5, core `data/sql/base/db_world/creature.sql`); normal Dream Clouds
   37985 carry only the dummy 70876. A burst cloud stops until it respawns
   25 s later. All nine up is 24k a second, 4% of her 36M template pool a
   minute. The State has her pace set only by the clouds dreams collect
   (polish log L22-24), and the heroic stack cap leaves clouds unburst
   (polish log L151-153; decisions 194, 202, 208, 223), each costing her
   8,000 every 3 s. No trace measures it (a friendly boss is never sampled,
   and the clouds' casts aren't recorded); a scratch scan of `vd.health` fits
   it: her note read under 50% 4-7 s into 6 of 10 25H pulls, in three at
   4.1-4.3 s, before any add or Frostbolt Volley could hit her, and in none of
   10 25N pulls. Interview question.
5. **Acid Burst can be kicked.** Its 750 ms cast carries interrupt flag 0x8
   and prevention type silence on all four ids (Spells: ACID_BURST 70744; DBC
   InterruptFlags 0x9, PreventionType 1), and zombies are immune to silence
   but not to interrupt (Creatures, Immunities), so a kick ends it
   (`Spell::EffectInterruptCast`). The script never recasts it and still
   makes the zombie unselectable and despawns it
   (`boss_valithria_dreamwalker.cpp` 988-1019). The raid doc's Acid Burst row
   has only the dodge. Scratch scan of the 20 traces: of 121 and 123 bursts
   (25N, 25H), 55 and 74 hit someone for 14-20k, 31 and 41 two players or
   more, 16 and 8 five or more; one 25N death. Melee never go near a zombie,
   so only a ranged kick (Counterspell, Wind Shear) reaches one, inside the
   750 ms. Interview question.

## Fact sheet: boss_valithria_dreamwalker

Script `src/server/scripts/Northrend/IcecrownCitadel/boss_valithria_dreamwalker.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-15T11:55:16).

### Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

#### boss_valithria_dreamwalker

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| INTRO_TALK | 15s (DoAction) | - | - | - | 319 |
| DREAM_PORTAL | 45s .. 48s (DoAction) | 45s .. 48s | PRE_SUMMON_DREAM_PORTAL 72224 (Summon Dream Portal) | - | 320-446 |
| BERSERK | 7min [if (IsHeroic())] (DoAction) | - | - | - | 322 |
| DREAM_SLIP | 3500ms (HealReceived) | - | DREAM_SLIP 71196 (Dream Slip) | - | 340-449 |

#### npc_the_lich_king_controller

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| GLUTTONOUS_ABOMINATION_SUMMONER | 5s (DoAction) | - | TIMER_GLUTTONOUS_ABOMINATION 70915 (Summon Timer: Gluttonous Abomination) | - | 594-627 |
| SUPPRESSER_SUMMONER | 10s (DoAction) | - | TIMER_SUPPRESSER 70912 (Summon Timer: Suppresser) | - | 595-630 |
| BLISTERING_ZOMBIE_SUMMONER | 15s (DoAction) | - | TIMER_BLISTERING_ZOMBIE 70914 (Summon Timer: Blistering Zombie) | - | 596-633 |
| RISEN_ARCHMAGE_SUMMONER | 20s (DoAction) | - | TIMER_RISEN_ARCHMAGE 70916 (Summon Timer: Risen Archmage) | - | 597-636 |
| BLAZING_SKELETON_SUMMONER | 30s (DoAction) | - | TIMER_BLAZING_SKELETON 70913 (Summon Timer: Blazing Skeleton) | - | 598-639 |

#### npc_risen_archmage

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| FROSTBOLT_VOLLEY | 5s .. 15s (Reset) | 8s .. 15s | FROSTBOLT_VOLLEY 70759 (Frostbolt Volley) | - | 677-736 |
| MANA_VOID | 20s .. 25s (Reset) | 20s .. 25s | MANA_VOID 71179 (Mana Void) | Random, ManaVoidSelector | 678-741 |
| COLUMN_OF_FROST | 10s .. 20s (Reset) | 15s .. 25s | COLUMN_OF_FROST 70704 (Column of Frost) | Random | 679-746 |

#### npc_valithria_cloud

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| CHECK_PLAYER | 750ms (Reset) | 750ms | - | - | 816-839 |
| EXPLODE | 500ms (UpdateAI / EVENT_CHECK_PLAYER) | - | EMERALD_VIGOR 70873 (Emerald Vigor) | - | 837-846 |

#### npc_blazing_skeleton

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| FIREBALL | 2s .. 4s (Reset) | 2s .. 4s | FIREBALL 70754 (Fireball) | - | 879-898 |
| LEY_WASTE | 15s .. 20s (Reset) | 15s .. 20s | LEY_WASTE 69325 (Lay Waste) | - | 880-902 |

#### npc_gluttonous_abomination

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| GUT_SPRAY | 10s .. 13s (Reset) | 10s .. 13s | GUT_SPRAY 70633 (Gut Spray) | - | 1051-1081 |

### Health checks

- boss_valithria_dreamwalker / HealReceived: HealthAbovePctHealed 100 (L332)
- boss_valithria_dreamwalker / HealReceived: HealthAbovePctHealed 75 (L344)
- boss_valithria_dreamwalker / DamageTaken: HealthBelowPctDamaged 25 (L358)

### Summons in the script

- npc_green_dragon_combat_trigger / Reset: me->SummonCreatureGroup(SUMMON_GROUP_ALL); (L498)
- npc_green_dragon_combat_trigger / Reset: me->SummonCreatureGroup(SUMMON_GROUP_25); [if (Is25ManRaid())] (L500)
- npc_green_dragon_combat_trigger / Reset: me->SummonCreatureGroup(SUMMON_GROUP_10); (L502)

### Casts outside the timers

- DelayedCastEvent / Execute: _trigger->CastSpell(_trigger, _spellId, false, nullptr, nullptr, _originalCaster); (L180)
- boss_valithria_dreamwalker / HealReceived: ACHIEVEMENT_CHECK 72706 (Achievement Check) (L338)
- boss_valithria_dreamwalker / HealReceived: DREAMWALKERS_RAGE 71189 (Dreamwalker's Rage) (L339)
- boss_valithria_dreamwalker / SpellHit: CLEAR_ALL 71721 (ClearAll) (L385)
- boss_valithria_dreamwalker / SpellHit: AWARD_REPUTATION_BOSS_KILL 73843 (Award Reputation - Boss Kill) (L386)
- boss_valithria_dreamwalker / SpellHit: SPAWN_CHEST 71207 (Spawn Chest) (L395)
- npc_green_dragon_combat_trigger / JustEnteredCombat: instance->DoCastSpellOnPlayers(LIGHT_S_HAMMER_TELEPORT); (L516)
- npc_risen_archmage / UpdateAI: CORRUPTION 70602 (Corruption) (L720)
- npc_suppresser / UpdateAI: SUPPRESSION 70588 (Suppression) (L962)
- npc_blistering_zombie / DamageTaken: ACID_BURST 70744 (Acid Burst) (L1000)
- npc_gluttonous_abomination / JustDied: ROT_WORM_SPAWNER 70675 (Rot Worm Spawner) (L1064)
- spell_dreamwalker_summon_portal / HandleScript: target->CastSpell(target->GetPositionX() + cos(angle)*dist, target->GetPositionY() + std::sin(angle)*dist, target->GetPositionZ(), spellId, true); (L1118)
- spell_dreamwalker_twisted_nightmares / HandleScript: GetHitUnit()->CastSpell((Unit*)nullptr, GetSpellInfo()->Effects[effIndex].TriggerSpell, true, nullptr, nullptr, instance->GetGuidData(DATA_VALITHRI... (L1138)
- spell_dreamwalker_summoner / HandleForceCast: GetHitUnit()->CastSpell(GetCaster(), GetSpellInfo()->Effects[effIndex].TriggerSpell, true, nullptr, nullptr, GetCaster()->GetInstanceScript()->GetG... (L1267)
- spell_dreamwalker_summon_suppresser_aura / PeriodicTick: SUMMON_SUPPRESSER 70936 (Summon Suppresser) (L1306, L1308)
- spell_dreamwalker_summon_suppresser_effect / HandleForceCast: GetHitUnit()->CastSpell(GetCaster(), GetSpellInfo()->Effects[effIndex].TriggerSpell, true, nullptr, nullptr, GetCaster()->GetInstanceScript()->GetG... (L1334)

### Target picks outside the timers

- npc_the_lich_king_controller / JustSummoned: if (Unit* target = SelectTargetFromPlayerList(200.0f)) (L609)
- npc_gluttonous_abomination / JustSummoned: else if (Unit* target = SelectTargetFromPlayerList(200.0f)) (L1058)

### Unit states set in the script (aura states, immunities, flags)

- boss_valithria_dreamwalker / Reset: me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_OBS_MOD_HEALTH, true); (L297)
- boss_valithria_dreamwalker / Reset: me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_HEAL_PCT, true); (L298)
- boss_valithria_dreamwalker / Reset: me->ApplySpellImmune(0, IMMUNITY_ID, 56131, true); (L300)
- boss_valithria_dreamwalker / SpellHit: me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE); (L389)
- npc_blistering_zombie / DamageTaken: me->SetControlled(true, UNIT_STATE_ROOT); (L999)
- npc_blistering_zombie / UpdateAI: me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE); (L1014)

### Delayed events (no cast to observe)

- boss_valithria_dreamwalker / JustSummoned: summon->m_Events.AddEventAtOffset(new DelayedCastEvent(summon, SPELL_SUMMON_DREAM_PORTAL, me->GetGUID(), 6s), 15s); (L405)
- boss_valithria_dreamwalker / JustSummoned: summon->m_Events.AddEventAtOffset(new AuraRemoveEvent(summon, SPELL_DREAM_PORTAL_VISUAL_PRE), 15s); (L406)
- boss_valithria_dreamwalker / JustSummoned: summon->m_Events.AddEventAtOffset(new DelayedCastEvent(summon, SPELL_SUMMON_NIGHTMARE_PORTAL, me->GetGUID(), 6s), 15s); (L410)
- boss_valithria_dreamwalker / JustSummoned: summon->m_Events.AddEventAtOffset(new AuraRemoveEvent(summon, SPELL_NIGHTMARE_PORTAL_VISUAL_PRE), 15s); (L411)
- npc_green_dragon_combat_trigger / DoAction: me->m_Events.AddEventAtOffset(new ValithriaDespawner(me), 5s); (L555)
- npc_risen_archmage / JustSummoned: summon->m_Events.AddEventAtOffset(new DelayedCastEvent(summon, SPELL_COLUMN_OF_FROST_DAMAGE, ObjectGuid::Empty, 8s), 2s); (L712)

### Raid-mode constants

- boss_valithria_dreamwalker / -: _instance(creature->GetInstanceScript()), _portalCount(RAID_MODE<uint32>(3, 8, 3, 8)) (L286)

### Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values: the real grab runs wider by both units' object size. Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. `core` lines are every mention of the id under src/server/game (corrections, special cases).

#### ACHIEVEMENT_CHECK 72706 Achievement Check
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:SUPPRESS_WEAPON_PROCS, 6:IGNORE_PHASE_SHIFT
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Valithria Dreamwalker - Achievement Check)
- core src/server/game/Spells/SpellInfoCorrections.cpp:3052 SpellMgr::LoadSpellInfoCorrections: `72706, // Achievement Check (Valithria Dreamwalker)`

#### ACID_BURST 70744 Acid Burst
Ids: 10N 70744, 25N 71733, 10H 72017, 25H 72018
- school nature, cast 750 ms, duration 20 s
  - e1 SCHOOL_DAMAGE, value 10N 9425..10575 / 25N 14138..15862 / 10H 11782..13218 / 25H 17672..19828, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 15 yd
  - e2 APPLY_AURA, PERIODIC_DAMAGE, value 10N 750 / 25N 1000 / 10H 900 / 25H 1250, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 15 yd, every 1 s

#### AWARD_REPUTATION_BOSS_KILL 73843 Award Reputation - Boss Kill
Ids: 10N 73843, 25N 73844, 10H 73845, 25H 73846
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 REPUTATION, value 10N 250 / 25N 250 / 10H 500 / 25H 500, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, misc 1156
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Valithria Dreamwalker - Award Reputation)
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Award Reputation - Boss Kill - target players)
- core src/server/game/Spells/SpellInfoCorrections.cpp:2854 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS);`

#### CLEAR_ALL 71721 ClearAll
- school physical, cast 0 ms, duration 100 ms, range 100 yd
- attributes 0:DO_NOT_LOG, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:ALLOW_WHILE_STEALTHED, 1:NO_REFLECTION, 1:IMMUNITY_PURGES_EFFECT, 1:NO_AURA_ICON, 1:CAST_WHEN_LEARNED, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 5:ALLOW_WHILE_STUNNED
  - e1 SCRIPT_EFFECT, tgt UNIT_CASTER
  - e2 APPLY_AURA, MECHANIC_IMMUNITY, tgt UNIT_CASTER, misc 12

#### COLUMN_OF_FROST 70704 Column of Frost
Ids: 10N 70704, 25N 71747, 10H 70704, 25H 71747
- school physical, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG
  - e1 SUMMON, value 1, tgt DEST_TARGET_ENEMY, summons 37918

#### COLUMN_OF_FROST_DAMAGE 70702 Column of Frost
Ids: 10N 70702, 25N 71746, 10H 72019, 25H 72020
- school frost, cast 0 ms
- attributes 4:NO_CAST_LOG, 4:DO_NOT_LOG_CASTER
  - e1 SCHOOL_DAMAGE, value 10N 11310..12690 / 25N 14138..15862 / 10H 14138..15862 / 25H 17672..19828, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 3 yd
  - e2 KNOCK_BACK, value 300, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 3 yd, misc 50

#### COPY_DAMAGE 71948 Copy Damage
- school physical, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 6:IGNORE_PHASE_SHIFT
  - e1 APPLY_AURA, SHARE_DAMAGE_PCT, value 100, tgt UNIT_NEARBY_ENTRY, misc 127
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 37950 0 (Valithria Dreamwalker - Copy Damage on Valithria)

#### CORRUPTION 70602 Corruption
- school shadow, cast 0 ms, duration until removed, range 50000 yd, proc mask 0xaaa20 chance 100 charges 0
- attributes 0:ALLOW_WHILE_SITTING, 1:IS_CHANNELED, 1:NO_THREAT, 1:PREVENTS_ANIM, 1:NO_AURA_ICON, 2:NOT_AN_ACTION, 3:CAN_PROC_FROM_PROCS, 4:ALLOW_CAST_WHILE_CASTING, 6:NOT_AN_ATTACK
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_NEARBY_ENTRY, triggers 36294, misc 127
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 36789 0 (Risen Archmage - Corruption target Valithria)
- core src/server/game/Spells/SpellInfoCorrections.cpp:3046 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx3 |= SPELL_ATTR3_DOT_STACKING_RULE;`

#### CORRUPTION_VALITHRIA 70904 Corruption
- school shadow, cast 0 ms, duration until removed, range 50000 yd, proc mask 0x8000 chance 100 charges 0
- attributes 0:AURA_IS_DEBUFF, 0:ALLOW_WHILE_SITTING, 1:NO_THREAT, 1:PREVENTS_ANIM, 2:NOT_AN_ACTION, 3:CAN_PROC_FROM_PROCS, 6:NOT_AN_ATTACK
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_CASTER, triggers 72232, misc 127
- spell_proc: SpellTypeMask 4, ProcFlags 2048, Chance 0, Cooldown 1000
- script spell_gen_prevent_emotes

#### DREAMWALKERS_RAGE 71189 Dreamwalker's Rage
- school nature, cast 3 s
- attributes 1:EXCLUDE_CASTER, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 10000000, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 36791 0 (Dreamwalker's Rage - target Blazing Skeleton)
- conditions implicit target effect mask 1, else group 1: OBJECT_ENTRY_GUID 3 37863 0 (Dreamwalker's Rage - target Suppresser)
- conditions implicit target effect mask 1, else group 2: OBJECT_ENTRY_GUID 3 37868 0 (Dreamwalker's Rage - target Risen Archmage)
- conditions implicit target effect mask 1, else group 3: OBJECT_ENTRY_GUID 3 37886 0 (Dreamwalker's Rage - target Gluttonous Abomination)
- conditions implicit target effect mask 1, else group 4: OBJECT_ENTRY_GUID 3 37907 0 (Dreamwalker's Rage - target Rot Worm)
- conditions implicit target effect mask 1, else group 5: OBJECT_ENTRY_GUID 3 37934 0 (Dreamwalker's Rage - target Blistering Zombie)
- conditions implicit target effect mask 1, else group 6: OBJECT_ENTRY_GUID 3 37945 0 (Dreamwalker's Rage - target Dream Portal)
- conditions implicit target effect mask 1, else group 7: OBJECT_ENTRY_GUID 3 38186 0 (Dreamwalker's Rage - target Dream Portal (Pre-effect))
- conditions implicit target effect mask 1, else group 8: OBJECT_ENTRY_GUID 3 38429 0 (Dreamwalker's Rage - target Nightmare Portal (Pre-effect))
- conditions implicit target effect mask 1, else group 9: OBJECT_ENTRY_GUID 3 38430 0 (Dreamwalker's Rage - target Nightmare Portal)

#### DREAM_PORTAL_VISUAL_PRE 71304 Dream Portal Visual
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### DREAM_SLIP 71196 Dream Slip
- school nature, cast 3 s, duration until removed
  - e1 APPLY_AURA, TRANSFORM, tgt UNIT_CASTER, misc 24648

#### EMERALD_VIGOR 70873 Emerald Vigor
Ids: 10N 70873, 25N 70873, 10H 71941, 25H 71941
- school nature, cast 0 ms, duration 40 s, range 50000 yd, stacks 100
- attributes 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 4:NO_CAST_LOG
  - e1 APPLY_AURA, PERIODIC_ENERGIZE, value 200, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd, every 3 s
  - e2 APPLY_AURA, MOD_HEALING_DONE_PERCENT, value 10, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd, misc 127
  - e3 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 10N 10 / 25N 10 / 10H 0 / 25H 0, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd in 10N/25N, misc 10N 127 / 25N 127 / 10H 0 / 25H 0
- script spell_dreamwalker_twisted_nightmares

#### FIREBALL 70754 Fireball
Ids: 10N 70754, 25N 71748, 10H 72023, 25H 72024
- school fire, cast 500 ms, range 50000 yd, speed 24 yd/s
- attributes 0:NOT_SHAPESHIFTED, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 3299..3701 / 25N 4713..5287 / 10H 4242..4758 / 25H 5891..6609, tgt UNIT_TARGET_ENEMY

#### FROSTBOLT_VOLLEY 70759 Frostbolt Volley
Ids: 10N 70759, 25N 71889, 10H 72015, 25H 72016
- school frost, cast 2 s, duration 8 s, range 50000 yd, speed 28 yd/s, dispel MAGIC
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 10N 2828..3172 / 25N 3770..4230 / 10H 3535..3965 / 25H 4713..5287, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 40 yd
  - e2 APPLY_AURA, MOD_DECREASE_SPEED, value -50, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 40 yd, mechanic SNARE

#### GUT_SPRAY 70633 Gut Spray
Ids: 10N 70633, 25N 71283, 10H 72025, 25H 72026
- school nature, cast 0 ms, duration 12 s, dispel DISEASE
  - e1 SCHOOL_DAMAGE, value 10N 9425..10575 / 25N 14138..15862 / 10H 11782..13218 / 25H 17672..19828, tgt UNIT_CONE_ENEMY_104, r 8 yd, cone 15° (spell_cone) in 10N, cone 104° in 25N/10H/25H
  - e2 APPLY_AURA, PERIODIC_DAMAGE, value 10N 2000 / 25N 3000 / 10H 2500 / 25H 3750, tgt UNIT_CONE_ENEMY_104, r 8 yd, cone 15° (spell_cone) in 10N, cone 104° in 25N/10H/25H, every 1 s
  - e3 APPLY_AURA, MOD_DAMAGE_PERCENT_TAKEN, value 25, tgt UNIT_CONE_ENEMY_104, r 8 yd, cone 15° (spell_cone) in 10N, cone 104° in 25N/10H/25H, misc 1

#### LEY_WASTE 69325 Lay Waste
Ids: 10N 69325, 25N 71730, 10H 69325, 25H 71730
- school fire, cast 0 ms, duration 12 s
- attributes 1:IS_SELF_CHANNELED
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 2 s, triggers 69326

#### MANA_VOID 71179 Mana Void
Ids: 10N 71179, 25N 71741, 10H 71179, 25H 71741
- school shadow, cast 0 ms, duration until removed, range 60 yd
- attributes 3:ONLY_ON_PLAYER
  - e1 SUMMON, value 1, tgt DEST_TARGET_ENEMY, summons 38068

#### NIGHTMARE_CLOUD 71970 Nightmare Cloud
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 3 s, triggers 71946
- script spell_dreamwalker_nightmare_cloud_aura

#### NIGHTMARE_CLOUD_VISUAL 71939 Nightmare Cloud
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER, triggers 71946

#### NIGHTMARE_PORTAL_VISUAL_PRE 71986 Nightmare Portal Visual (Pre-effect)
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### PRE_SUMMON_DREAM_PORTAL 72224 Summon Dream Portal
Ids: 10N 72224, 25N 72224, 10H 72480, 25H 72480
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG
  - e1 SCRIPT_EFFECT, value 1, tgt UNIT_CASTER
- script spell_dreamwalker_summon_portal

#### RECENTLY_SPAWNED 72954 Recently Spawned
- school physical, cast 0 ms, duration 10 s
- attributes 0:DO_NOT_LOG, 6:NO_AURA_LOG
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### ROT_WORM_SPAWNER 70675 Rot Worm Spawner
- school physical, cast 0 ms, duration 4 s
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 1:NO_AURA_ICON, 2:ALLOW_DEAD_TARGET, 3:ALLOW_AURA_WHILE_DEAD
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 500 ms, triggers 70676

#### SPAWN_CHEST 71207 Spawn Chest
Ids: 10N 71207, 25N 72910, 10H 72911, 25H 72912
- school nature, cast 2 s, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 SUMMON_OBJECT_WILD, tgt DEST_CASTER, summons 10N 201959 / 25N 202339 / 10H 202338 / 25H 202340
  - e2 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### SUMMON_DREAM_PORTAL 71305 Summon Dream Portal
- school physical, cast 0 ms, duration 10 s
- attributes 0:DO_NOT_LOG
  - e1 SUMMON, value 1, tgt DEST_CASTER, summons 37945

#### SUMMON_NIGHTMARE_PORTAL 71987 Summon Nightmare Portal
- school physical, cast 0 ms, duration 10 s
- attributes 0:DO_NOT_LOG
  - e1 SUMMON, value 1, tgt DEST_CASTER, summons 38430

#### SUMMON_SUPPRESSER 70936 Summon Suppresser
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT
  - e1 FORCE_CAST, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd, triggers 70935
- script spell_dreamwalker_summon_suppresser_effect
- core src/server/game/Spells/SpellInfoCorrections.cpp:3039 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ANY); spellInfo->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();`

#### SUPPRESSION 70588 Suppression
- school shadow, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:ALLOW_WHILE_SITTING, 1:IS_CHANNELED, 1:NO_THREAT, 1:TRACK_TARGET_IN_CHANNEL, 1:PREVENTS_ANIM, 2:NOT_AN_ACTION, 6:NOT_AN_ATTACK
  - e1 APPLY_AURA, MOD_HEALING_PCT, value -10, tgt UNIT_NEARBY_ENTRY, misc 127
- script spell_valithria_suppression_aura
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 36789 0 (Suppresser - Suppression target Valithria)

#### TIMER_BLAZING_SKELETON 70913 Summon Timer: Blazing Skeleton
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 60 s, triggers 70933
  - e2 FORCE_CAST, tgt UNIT_CASTER, triggers 70933
- script spell_dreamwalker_decay_periodic_timer_aura

#### TIMER_BLISTERING_ZOMBIE 70914 Summon Timer: Blistering Zombie
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 30 s, triggers 71032
  - e2 FORCE_CAST, tgt UNIT_CASTER, triggers 71032

#### TIMER_GLUTTONOUS_ABOMINATION 70915 Summon Timer: Gluttonous Abomination
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 60 s, triggers 70921
  - e2 FORCE_CAST, tgt UNIT_CASTER, triggers 70921
- script spell_dreamwalker_decay_periodic_timer_aura

#### TIMER_RISEN_ARCHMAGE 70916 Summon Timer: Risen Archmage
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 30 s, triggers 71078
  - e2 FORCE_CAST, tgt UNIT_CASTER, triggers 71078
- script spell_dreamwalker_decay_periodic_timer_aura

#### TIMER_SUPPRESSER 70912 Summon Timer: Suppresser
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 60 s
- script spell_dreamwalker_decay_periodic_timer_aura, spell_dreamwalker_summon_suppresser_aura

#### 70715 Column of Frost
From creature 37918 permanent aura (creature_template_addon).
- school frost, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 4:NO_CAST_LOG, 4:DO_NOT_LOG_CASTER
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER
- core src/server/game/Spells/SpellInfoCorrections.cpp:3027 SpellMgr::LoadSpellInfoCorrections: `spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(32); // 6 seconds (missing)`

#### 70763 Dream Portal Visual
From creature 37945 permanent aura (creature_template_addon).
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### 71085 Mana Void
From creature 38068 permanent aura (creature_template_addon).
- school shadow, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 500 ms, triggers 71086
- script spell_dreamwalker_mana_void_aura
- core src/server/game/Spells/SpellInfoCorrections.cpp:3033 SpellMgr::LoadSpellInfoCorrections: `spellInfo->DurationEntry = sSpellDurationStore.LookupEntry(9); // 30 seconds (missing)`

#### 71994 Nightmare Portal Visual
From creature 38430 permanent aura (creature_template_addon).
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### 72962 Rot Worm
From creature 37907 permanent aura (creature_template_addon).
- school physical, cast 0 ms, duration until removed, proc mask 0x4 chance 100 charges 0
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_CASTER, triggers 72963

#### 72724 Valithria Immunities
From creature 36789 permanent aura (creature_template_addon).
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:IMMUNITY_TO_HOSTILE_AND_FRIENDLY_EFFECTS, 1:NO_AURA_ICON
  - e1 APPLY_AURA, MECHANIC_IMMUNITY_MASK, value 1, tgt UNIT_CASTER, misc 1800

#### 36294 Trigger 000
From 70602 effect 1 trigger.
- school physical, cast 0 ms, range 100 yd
- attributes 0:DO_NOT_LOG, 4:ALLOW_CAST_WHILE_CASTING
  - e1 DUMMY, tgt UNIT_CASTER
- spell_dbc row replaces the DBC

#### 72232 Weakened Spirit
From 70904 effect 1 trigger.
- school holy, cast 0 ms, duration 60 s, range 50000 yd, mechanic SHIELD
- attributes 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:IMMUNITY_TO_HOSTILE_AND_FRIENDLY_EFFECTS, 1:NO_AUTOCAST_AI, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER, misc 19

#### 71940 Twisted Nightmares
From 71941 effect 3 trigger.
- school nature, cast 0 ms, duration 40 s, range 50000 yd, stacks 100
- attributes 0:ALLOW_CAST_WHILE_DEAD, 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 3:SUPPRESS_TARGET_PROCS, 4:NO_CAST_LOG
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 200, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd, every 1 s
  - e2 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 10, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 10 yd, misc 127

#### 69326 Lay Waste
From 69325 effect 1 trigger.
Ids: 10N 69326, 25N 71731, 10H 72027, 25H 72028
- school fire, cast 0 ms
- attributes 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 3770..4230 / 25N 5655..6345 / 10H 4713..5287 / 25H 5891..6609, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd

#### 71946 Nightmares
From 71970 effect 1 trigger.
Ids: 10N 71946, 25N 72031, 10H 72032, 25H 72033
- school nature, cast 0 ms, range 50000 yd, speed 20 yd/s
- attributes 3:IGNORE_CASTER_MODIFIERS, 5:NO_PARTIAL_RESISTS
  - e1 SCHOOL_DAMAGE, value 10N 3000 / 25N 3000 / 10H 5500 / 25H 8000, tgt UNIT_NEARBY_ENTRY
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 36789 0 (Valithria Dreamwalker - Nightmare Cloud)

#### 70676 Rot Worm Spawner
From 70675 effect 1 trigger.
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 1:NO_AURA_ICON, 2:ALLOW_DEAD_TARGET, 3:ALLOW_AURA_WHILE_DEAD
  - e1 SUMMON, value 1, tgt DEST_CASTER, summons 37907

#### 70935 Summon Suppresser
From 70936 effect 1 trigger.
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 SUMMON, value 1, tgt DEST_CASTER_RANDOM, r 5 yd, summons 37863

#### 70933 Summon Blazing Skeleton
From 70913 effect 1 trigger.
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT
  - e1 FORCE_CAST, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd, triggers 70932
- script spell_dreamwalker_summoner
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 22515 0 (The Lich King - Summon Blazing Skeleton)

#### 71032 Summon Blistering Zombie
From 70914 effect 1 trigger.
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT
  - e1 FORCE_CAST, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd, triggers 71031
- script spell_dreamwalker_summoner
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 22515 0 (The Lich King - Summon Blistering Zombie)

#### 70921 Summon Gluttonous Abomination
From 70915 effect 1 trigger.
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT
  - e1 FORCE_CAST, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd, triggers 70922
- script spell_dreamwalker_summoner
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 22515 0 (The Lich King - Summon Gluttonous Abomination)

#### 71078 Summon Risen Archmage
From 70916 effect 1 trigger.
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT
  - e1 FORCE_CAST, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd, triggers 71076
- script spell_dreamwalker_summoner
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 22515 0 (The Lich King - Summon Risen Archmage)

#### 71086 Mana Void
From 71085 effect 1 trigger.
Ids: 10N 71086, 25N 71743, 10H 72029, 25H 72030
- school shadow, cast 0 ms
- attributes 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 3:IGNORE_CASTER_MODIFIERS, 5:IGNORE_CASTER_REQUIREMENETS, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 POWER_BURN, value 10N 800 / 25N 1000 / 10H 1000 / 25H 1250, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 6 yd

#### 72963 Flesh Rot
From 72962 effect 1 trigger.
Ids: 10N 72963, 25N 72964, 10H 72965, 25H 72966
- school nature, cast 0 ms, duration 8 s, range 50000 yd, stacks 500
- attributes 4:NO_CAST_LOG
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 10N 125 / 25N 200 / 10H 200 / 25H 250, tgt UNIT_TARGET_ENEMY, every 1 s
- spell_custom_attr SINGLE_AURA_STACK

#### 70932 Summon Blazing Skeleton
From 70933 effect 1 trigger.
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 SUMMON, value 1, tgt DEST_CASTER_RANDOM, r 5 yd, summons 36791
  - e2 TRIGGER_SPELL, tgt UNIT_CASTER, triggers 72954

#### 71031 Summon Blistering Zombie
From 71032 effect 1 trigger.
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 SUMMON, value 1, tgt DEST_CASTER_RANDOM, r 5 yd, summons 37934
  - e2 TRIGGER_SPELL, tgt UNIT_CASTER, triggers 72954

#### 70922 Summon Gluttonous Abomination
From 70921 effect 1 trigger.
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 SUMMON, value 1, tgt DEST_CASTER_RANDOM, r 5 yd, summons 37886
  - e2 TRIGGER_SPELL, tgt UNIT_CASTER, triggers 72954

#### 71076 Summon Risen Archmage
From 71078 effect 1 trigger.
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 SUMMON, value 1, tgt DEST_CASTER_RANDOM, r 5 yd, summons 37868
  - e2 TRIGGER_SPELL, value 1, tgt UNIT_CASTER, triggers 72954

### Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 22515 | World Trigger | 10N | 4,121 | 2.50 | 6.94 | 2 s | 7.5 | IMMUNE_TO_PC, IMMUNE_TO_NPC, NOT_SELECTABLE | Flight 1 | - |
| 36789 | Valithria Dreamwalker | 10N | 12,000,008 | 2.50 | 8.00 | 2 s | 35 | - | - | boss_valithria_dreamwalker |
| 38174 | Valithria Dreamwalker | 25N | 35,999,994 | 2.50 | 8.00 | 2 s | 70 | - | - | - |
| 36789 | Valithria Dreamwalker | 10H | 12,000,008 | 2.50 | 8.00 | 2 s | 35 | - | - | boss_valithria_dreamwalker |
| 38174 | Valithria Dreamwalker | 25H | 35,999,994 | 2.50 | 8.00 | 2 s | 70 | - | - | - |
| 36791 | Blazing Skeleton | 10N | 83,670 | 2.50 | 8.00 | 2 s | 8.9 | - | - | npc_blazing_skeleton |
| 38169 | Blazing Skeleton | 25N | 251,010 | 2.50 | 8.00 | 2 s | 16.1 | - | - | - |
| 38721 | Blazing Skeleton | 10H | 125,505 | 2.50 | 8.00 | 2 s | 20.6 | - | - | - |
| 38722 | Blazing Skeleton | 25H | 348,625 | 2.50 | 8.00 | 2 s | 26.6 | - | - | - |
| 37863 | Suppresser | 10N | 41,835 | 2.50 | 6.94 | 2 s | 7.5 | - | - | npc_suppresser |
| 38171 | Suppresser | 25N | 139,450 | 2.50 | 6.94 | 2 s | 13 | - | - | - |
| 38727 | Suppresser | 10H | 55,780 | 2.50 | 6.94 | 2 s | 7.5 | - | - | - |
| 38737 | Suppresser | 25H | 167,340 | 2.50 | 6.94 | 2 s | 7.5 | - | - | - |
| 37868 | Risen Archmage | 10N | 111,560 | 2.50 | 8.00 | 2 s | 7.5 | - | - | npc_risen_archmage |
| 38167 | Risen Archmage | 25N | 348,625 | 2.50 | 8.00 | 2 s | 13 | - | - | - |
| 38725 | Risen Archmage | 10H | 139,450 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 38735 | Risen Archmage | 25H | 418,350 | 2.50 | 8.00 | 2 s | 7.5 | - | - | - |
| 37886 | Gluttonous Abomination | 10N | 278,900 | 2.50 | 8.00 | 2 s | 25.8 | - | - | npc_gluttonous_abomination |
| 38166 | Gluttonous Abomination | 25N | 906,425 | 2.50 | 8.00 | 2 s | 61.1 | - | - | - |
| 38724 | Gluttonous Abomination | 10H | 376,515 | 2.50 | 8.00 | 2 s | 44.3 | - | - | - |
| 38734 | Gluttonous Abomination | 25H | 1,310,830 | 2.50 | 8.00 | 2 s | 99.3 | - | - | - |
| 37907 | Rot Worm | 10N | 27,890 | 2.50 | 8.00 | 2 s | 12.6 | - | - | - |
| 38168 | Rot Worm | 25N | 69,725 | 2.50 | 8.00 | 2 s | 22.6 | - | - | - |
| 38726 | Rot Worm | 10H | 41,835 | 2.50 | 8.00 | 2 s | 16.7 | - | - | - |
| 38736 | Rot Worm | 25H | 111,560 | 2.50 | 8.00 | 2 s | 28.3 | - | - | - |
| 37918 | Column of Frost | 10N | 7,624 | 2.50 | 8.00 | 2 s | 1 | NOT_SELECTABLE | - | - |
| 37934 | Blistering Zombie | 10N | 83,670 | 2.50 | 5.00 | 2 s | 36.9 | - | - | npc_blistering_zombie |
| 38170 | Blistering Zombie | 25N | 278,900 | 2.50 | 5.00 | 2 s | 81.8 | - | - | - |
| 38723 | Blistering Zombie | 10H | 111,560 | 2.50 | 8.00 | 2 s | 75 | - | - | - |
| 38733 | Blistering Zombie | 25H | 334,680 | 2.50 | 8.00 | 2 s | 137.9 | - | - | - |
| 37945 | Dream Portal | 10N | 63,000 | 2.50 | 8.00 | 2 s | 7.5 | - | - | npc_valithria_portal |
| 38068 | Mana Void | 10N | 5,647 | 2.50 | 8.00 | 2 s | 1 | NOT_SELECTABLE | - | - |
| 38153 | The Lich King | 10N | 13,945 | 2.50 | 8.00 | 2 s | 1 | IMMUNE_TO_PC, IMMUNE_TO_NPC, NOT_SELECTABLE | Flight 1 | npc_the_lich_king_controller |
| 38186 | Dream Portal (Pre-effect) | 10N | 12,600 | 2.50 | 8.00 | 2 s | 7.5 | NOT_SELECTABLE | - | - |
| 38429 | Nightmare Portal (Pre-effect) | 10N | 5,342 | 2.50 | 8.00 | 2 s | 1 | NOT_SELECTABLE | - | - |
| 38430 | Nightmare Portal | 10N | 63,000 | 2.50 | 8.00 | 2 s | 1 | - | - | npc_valithria_portal |

Immunities (`creature_immunities`):

- Valithria Dreamwalker 36789, Valithria Dreamwalker 38174: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,INTERRUPT,DAZE,SAPPED; effects KNOCK_BACK,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST
- Blazing Skeleton 36791, Blazing Skeleton 38169, Blazing Skeleton 38721, Blazing Skeleton 38722, Risen Archmage 37868, Risen Archmage 38167, Risen Archmage 38725, Risen Archmage 38735, Gluttonous Abomination 37886, Gluttonous Abomination 38166, Gluttonous Abomination 38724, Gluttonous Abomination 38734, Blistering Zombie 37934, Blistering Zombie 38170, Blistering Zombie 38723, Blistering Zombie 38733: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,SILENCE,SLEEP,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,SAPPED
- Suppresser 37863, Suppresser 38171, Suppresser 38727, Suppresser 38737: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,SILENCE,SLEEP,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,SAPPED
- Dream Portal 37945, Dream Portal (Pre-effect) 38186, Nightmare Portal (Pre-effect) 38429, Nightmare Portal 38430: mechanics FEAR,HORROR
- The Lich King 38153: effects KNOCK_BACK,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST

## Measured: valithria-dreamwalker

A trace cannot show creature auras, add deaths, or the target of an untargeted triggered instant (docs/systems/observability.md, What a trace cannot tell you). Hit radii are centre to centre from the snapshot before the hit, so they run up to a snapshot's movement wide.

### 25N: 10 pulls, length p50 6:14 (max 7:09)

#### Hostile hits on the raid

Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when half the hits land within 2 yd of its edge: distance past the recorded radius.

| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |
|---|---|---|---|---|---|---|---|---|
| Flesh Rot 72964 | Rot Worm 37907 | 383.0 | 0:36 | 0.4 s/0.6 s/1.0 s | 2/8 | 341/1,024 | 6.2/30.2 / 2.7 | - |
| Acid Burst 71733 | Blistering Zombie 37934 | 61.4 | 0:46 | 1.0 s/1.0 s/59.1 s | 2/18 | 970/14,619 | 14.7/18.7 / 13.9 | - |
| Gut Spray 71283 | Gluttonous Abomination 37886 | 35.3 | 0:17 | 1.0 s/11.3 s/34.9 s | 1/7 | 12,066/14,457 | 4.4/9.2 / 4.1 | - |
| Mana Void 71743 | Mana Void 38068 | 19.6 | 4:21 | 0.4 s/0.9 s/7.0 s | 1/5 | 1,000/1,000 | 3.7/6.0 / 4.1 | - |
| Frostbolt Volley 71889 | Risen Archmage 37868 | 16.2 | 2:25 | 0.4 s/0.5 s/91.7 s | 3/15 | 3,798/4,063 | 23.9/33.0 / 5.8 | - |
| Fireball 71748 | Blazing Skeleton 36791 | 10.3 | 0:36 | 1.5 s/35.7 s/59.9 s | 1/1 | 4,709/5,057 | - | - |
| Column of Frost 71746 | Column of Frost 37918 | 1.1 | 2:27 | 48.9 s/48.9 s/105.1 s | 1/2 | 14,479/14,881 | 3.4/3.7 / 4.3 | - |

#### Hostile casts

| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |
|---|---|---|---|---|
| Flesh Rot 72964 | Rot Worm 37907 | 113.1 | 0:35 | 0.0 s/0.5 s/2.1 s |
| Gut Spray 71283 | Gluttonous Abomination 37886 | 24.4 | 0:16 | 10.3 s/11.7 s/27.2 s |
| Rot Worm Spawner 70676 | Gluttonous Abomination 37886 | 19.7 | 0:35 | 0.4 s/0.5 s/66.9 s |
| Frostbolt Volley 71889 | Risen Archmage 37868 | 17.3 | 0:06 | 2.9 s/17.0 s/47.2 s |
| Fireball 71748 | Blazing Skeleton 36791 | 14.0 | 0:32 | 2.3 s/3.9 s/56.6 s |
| Acid Burst 71733 | Blistering Zombie 37934 | 12.1 | 0:42 | 6.0 s/27.9 s/52.8 s |
| Dazed 1604 | Risen Archmage 37868, Gluttonous Abomination 37886, Rot Worm | 9.0 | 0:39 | 0.2 s/12.5 s/89.2 s |
| Column of Frost 71747 | Risen Archmage 37868 | 8.3 | 0:15 | 3.2 s/36.1 s/83.3 s |
| Rot Worm Spawner 70675 | Gluttonous Abomination 37886 | 7.4 | 0:34 | 3.1 s/55.6 s/76.6 s |
| Mana Void 71741 | Risen Archmage 37868 | 2.1 | 4:20 | 22.9 s/82.1 s/109.5 s |

#### Units that appear

Waves: first sightings within 3 s. Distance from the boss at first sight.

| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |
|---|---|---|---|---|---|---|
| Risen Archmage 37868 | 15.8 | 0:00 | 25.2 s | 1 | -/- | 348,625 |
| Gluttonous Abomination 37886 | 7.0 | 0:04 | 54.2 s | 1 | -/- | 906,425 |
| Blistering Zombie 37934 | 8.7 | 0:14 | 30.0 s | 1 | -/- | 278,900 |
| Blazing Skeleton 36791 | 7.3 | 0:29 | 50.1 s | 1 | -/- | 251,010 |
| Rot Worm 37907 | 45.1 | 0:35 | 34.0 s | 4 | -/- | 69,725 |
| Column of Frost 37918 | 1.0 | 2:26 | 49.1 s | 1 | -/- | 7,841 |
| Mana Void 38068 | 2.1 | 4:20 | 82.2 s | 1 | -/- | 5,808 |

#### Speeds while moving (yd/s)

| Unit | Samples | p50 | p90 | max |
|---|---|---|---|---|
| Blazing Skeleton 36791 | 2007 | 7.96 | 8.17 | 9.44 |
| Risen Archmage 37868 | 6245 | 7.94 | 8.15 | 10.82 |
| Rot Worm 37907 | 7544 | 7.91 | 8.14 | 11.25 |
| Gluttonous Abomination 37886 | 3216 | 7.91 | 8.12 | 11.26 |
| Blistering Zombie 37934 | 9362 | 2.81 | 5.05 | 7.05 |

#### Hostile hazards (recorded radius)

| Spell | Instances/pull | Radius p10/p50/max |
|---|---|---|
| Spirit Stream 69929 | 3.0 | 6.0/6.0/6.0 |

#### Melee on the raid

| Unit | Swings/pull | Swing p50/p90 | Interval p50 |
|---|---|---|---|
| Rot Worm 37907 | 110.8 | 4,761/7,374 | 2.10 s |
| Gluttonous Abomination 37886 | 69.9 | 8,348/10,826 | 2.45 s |
| Risen Archmage 37868 | 45.9 | 3,414/5,556 | 2.31 s |
| Blazing Skeleton 36791 | 7.2 | 3,826/5,578 | 2.40 s |
| Blistering Zombie 37934 | 3.7 | 19,324/34,888 | 2.41 s |

Traces: 631_351_valithria-dreamwalker_1797201174.ndjson, 631_319_valithria-dreamwalker_1797200954.ndjson, 631_316_valithria-dreamwalker_1797200932.ndjson, 631_314_valithria-dreamwalker_1797200918.ndjson, 631_305_valithria-dreamwalker_1797200860.ndjson, 631_299_valithria-dreamwalker_1797200842.ndjson, 631_302_valithria-dreamwalker_1797200853.ndjson, 631_300_valithria-dreamwalker_1797200834.ndjson, 631_297_valithria-dreamwalker_1797200799.ndjson, 631_294_valithria-dreamwalker_1797200790.ndjson

### 25H: 10 pulls, length p50 5:48 (max 7:53)

#### Hostile hits on the raid

Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when half the hits land within 2 yd of its edge: distance past the recorded radius.

| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |
|---|---|---|---|---|---|---|---|---|
| Twisted Nightmares 71940 | Valithria Dreamwalker 36789 | 1163.2 | 1:05 | 0.4 s/0.7 s/1.0 s | 3/4 | 4,196/6,594 | - | - |
| Flesh Rot 72966 | Rot Worm 37907 | 416.5 | 0:42 | 0.4 s/0.6 s/1.0 s | 2/7 | 485/1,493 | 6.5/20.9 / 2.8 | - |
| Acid Burst 72018 | Blistering Zombie 37934 | 58.7 | 0:28 | 1.0 s/1.0 s/55.4 s | 2/11 | 1,212/18,360 | 13.4/18.4 / 14.5 | - |
| Gut Spray 72026 | Gluttonous Abomination 37886 | 28.2 | 0:16 | 1.0 s/11.4 s/46.2 s | 1/6 | 15,158/18,213 | 5.1/9.3 / 4.7 | - |
| Frostbolt Volley 72016 | Risen Archmage 37868 | 21.3 | 3:24 | 0.4 s/0.5 s/68.2 s | 4/12 | 4,712/5,048 | 21.5/32.3 / 7.2 | - |
| Mana Void 72030 | Mana Void 38068 | 21.3 | 3:31 | 0.4 s/0.5 s/18.5 s | 1/6 | 1,234/1,250 | 3.8/6.1 / 4.6 | - |
| Fireball 72024 | Blazing Skeleton 36791 | 9.9 | 0:36 | 1.5 s/34.1 s/71.8 s | 1/1 | 5,916/6,338 | - | - |
| Column of Frost 72020 | Column of Frost 37918 | 0.8 | 3:26 | 55.7 s/55.7 s/239.2 s | 1/2 | 18,608/19,272 | 1.2/3.4 / 4.4 | - |

#### Hostile casts

| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |
|---|---|---|---|---|
| Flesh Rot 72966 | Rot Worm 37907 | 140.8 | 0:41 | 0.1 s/0.5 s/1.8 s |
| Gut Spray 72026 | Gluttonous Abomination 37886 | 22.2 | 0:16 | 10.5 s/12.0 s/33.8 s |
| Rot Worm Spawner 70676 | Gluttonous Abomination 37886 | 21.2 | 0:43 | 0.4 s/0.5 s/60.9 s |
| Frostbolt Volley 72016 | Risen Archmage 37868 | 18.8 | 0:07 | 1.7 s/13.6 s/45.5 s |
| Fireball 72024 | Blazing Skeleton 36791 | 13.7 | 0:32 | 2.5 s/5.6 s/58.9 s |
| Acid Burst 72018 | Blistering Zombie 37934 | 12.3 | 0:27 | 22.4 s/29.6 s/39.8 s |
| Dazed 1604 | Risen Archmage 37868, Gluttonous Abomination 37886, Rot Worm | 11.9 | 0:44 | 0.3 s/5.1 s/71.5 s |
| Column of Frost 71747 | Risen Archmage 37868 | 8.4 | 0:15 | 3.3 s/38.2 s/79.8 s |
| Rot Worm Spawner 70675 | Gluttonous Abomination 37886 | 7.6 | 0:36 | 29.3 s/55.4 s/68.7 s |
| Mana Void 71741 | Risen Archmage 37868 | 2.4 | 3:31 | 13.7 s/53.4 s/167.2 s |

#### Units that appear

Waves: first sightings within 3 s. Distance from the boss at first sight.

| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |
|---|---|---|---|---|---|---|
| Risen Archmage 37868 | 18.1 | 0:00 | 24.0 s | 1 | -/- | 418,350 |
| Gluttonous Abomination 37886 | 7.2 | 0:04 | 54.0 s | 1 | -/- | 1,310,830 |
| Blistering Zombie 37934 | 9.7 | 0:14 | 30.0 s | 1 | -/- | 334,680 |
| Blazing Skeleton 36791 | 7.6 | 0:29 | 50.1 s | 1 | -/- | 348,625 |
| Rot Worm 37907 | 48.0 | 0:36 | 41.2 s | 5 | -/- | 111,560 |
| Column of Frost 37918 | 0.7 | 3:24 | 55.7 s | 1 | -/- | 7,841 |
| Mana Void 38068 | 2.3 | 3:31 | 53.5 s | 1 | -/- | 5,808 |

#### Speeds while moving (yd/s)

| Unit | Samples | p50 | p90 | max |
|---|---|---|---|---|
| Rot Worm 37907 | 8865 | 7.93 | 8.13 | 10.73 |
| Risen Archmage 37868 | 6908 | 7.95 | 8.13 | 10.08 |
| Blazing Skeleton 36791 | 2138 | 7.96 | 8.13 | 9.44 |
| Gluttonous Abomination 37886 | 3460 | 7.90 | 8.11 | 10.74 |
| Blistering Zombie 37934 | 5843 | 6.18 | 8.08 | 9.31 |

#### Hostile hazards (recorded radius)

| Spell | Instances/pull | Radius p10/p50/max |
|---|---|---|
| Spirit Stream 69929 | 2.7 | 6.0/6.0/6.0 |

#### Melee on the raid

| Unit | Swings/pull | Swing p50/p90 | Interval p50 |
|---|---|---|---|
| Rot Worm 37907 | 139.2 | 5,681/9,169 | 2.10 s |
| Gluttonous Abomination 37886 | 62.8 | 13,267/16,445 | 2.45 s |
| Risen Archmage 37868 | 50.2 | 1,846/3,147 | 2.41 s |
| Blazing Skeleton 36791 | 8.3 | 6,754/9,546 | 2.35 s |
| Blistering Zombie 37934 | 4.1 | 32,794/50,795 | 2.09 s |

Traces: 631_327_valithria-dreamwalker_1797201009.ndjson, 631_308_valithria-dreamwalker_1797200892.ndjson, 631_286_valithria-dreamwalker_1797200676.ndjson, 631_287_valithria-dreamwalker_1797200665.ndjson, 631_274_valithria-dreamwalker_1797200578.ndjson, 631_275_valithria-dreamwalker_1797200608.ndjson, 631_288_valithria-dreamwalker_1797200683.ndjson, 631_283_valithria-dreamwalker_1797200636.ndjson, 631_271_valithria-dreamwalker_1797200582.ndjson, 631_277_valithria-dreamwalker_1797200599.ndjson
