# Blood-Queen Lana'thel: fight-model facts

Generated 2026-12-15 by `tools/botobs/fightmodel.py`: `static` on
`boss_blood_queen_lana_thel.cpp` with that day's world DB and server DBCs;
`measure` on the 10 newest 25N and 25H traces of window 156 (build `50b75b0cb`).
Regenerate: `fightmodel.py static <script> --out <file>`, `fightmodel.py measure
--boss blood-queen-lana-thel --diff 1 --diff 3`.

## Gaps

Checked against the State in [the polish
log](../polish/blood-queen-lana-thel.md) and [the raid
doc](../../../raids/icecrown-citadel/blood-queen-lana-thel.md); a fact either
already holds is left out. Contradictions were settled from the core source.
Scratch-scan figures come from the same 20 traces.

**Contradicts**

1. Her bite can take the Blood Mirror player (polish log L45-46: "The bite
   takes her top threat but her victim, the mirror and vampires"; decision 89:
   "other than her tank, the Blood Mirror tank and a vampire").
   `VampiricBiteTargetSelector` (`boss_blood_queen_lana_thel.cpp` 130-153)
   skips the carrier of Blood Mirror 70821, and the mirror casts 70821 on her
   victim (398), so that carrier is her victim; the mirror carries 70838 and
   stays eligible (Spells: BLOOD_MIRROR_DAMAGE 70821, BLOOD_MIRROR_DUMMY
   70838). The raid doc's Vampiric Bite row ("the linked off-tank included")
   has it right, and its hold on the mirror until the first vampire exists
   covers it: all 20 first bites here went to a melee damage dealer.
2. **Aura Mastery does nothing for the Whirl's bolts.** The Whirl's 71899,
   its Twilight Bloodbolt 71446 (25N 71478, 25H 71480) and Bloodbolt Splash
   71447 are shadow and arcane (Spells: 71899, TWILIGHT_BLOODBOLT_FROM_WHIRL
   71446, 71447), and a two-school hit resists on the lower of its schools
   (`Unit::GetResistance(SpellSchoolMask)`); no paladin aura raises arcane.
   Shroud of Sorrow 70985 and the Pact's 71341 are shadow alone. Scratch scan,
   share resisted without / under Aura Mastery: Whirl bolts 13.4% / 12.1% at
   25N (248 / 184 hits), 13.8% / 12.5% at 25H (243 / 176); Shroud 20.4% /
   33.9% and 20.5% / 34.0%. In all 20 pulls a bot cast Aura Mastery at the
   second Whirl (4:00.9-4:01.5), the pull's other cast going to a Pact (0:20,
   0:50, once 1:20). The raid doc sends raid cooldowns to the Whirls first
   and gives a Pact Aura Mastery only where the Whirls spare it (Decisions;
   Duties, Pact cover, `KeepsWhirlCover`; Bloodbolt Whirl row), and polish log
   L31-33 counts it among the Whirl's cooldowns; decision 81 asks for it on
   each Pact. At the Whirl it only trims Shroud's ticks, which it trims at a
   Pact too. Moving it off the Whirl cover changes a raid cooldown. Interview
   question.
3. The Whirl's predicted hit runs its bolts through Presence and shadow
   resistance (raid doc Duties, Defensives: "heroic Presence counted";
   Presence row: "Counted in the Whirl's predicted hit"). Presence 70995 and
   Berserk 26662 raise damage done, which the bolts skip: 71818, 71446, 71899
   and 71447 carry IGNORE_CASTER_MODIFIERS (Spells), on which
   `Unit::SpellDamageBonusDone` and `SpellPctDamageModsDone` return early;
   Shroud 70985 does not carry it. `GetBqlWhirlHit`
   (`BloodQueenDefensives.cpp` 329-358) multiplies bolt and Shroud alike by
   Presence and marks the hit shadow, so `ExpectedDamage` resists the bolt at
   the shadow rate and the cover check counts Aura Mastery (`ResistAuraOf`).
   Scratch scan, 25H gross per hit by fight minute: Shroud 4.4k, 4.6k, 4.8k,
   5.7k, 6.1k; regular bolts 11.7-11.9k and splash 11.7-12.0k throughout.
   Estimated from those figures, the bolt term runs about a quarter high at
   the 25H second Whirl and about 1k low per bolt at 25N.

**Missing**

4. **Berserk multiplies Shroud of Sorrow by six.** Berserk 26662 at 330 s
   gives +500% damage done to all schools and +150% melee haste (Spells:
   BERSERK 26662, e1 MOD_DAMAGE_PERCENT_DONE misc 127, e2 MOD_MELEE_HASTE).
   Shroud takes it, her bolts don't (item 3). The raid doc gives Berserk only
   its time (Blood-Queen row), the polish log the Shroud deaths after it
   (L83-84, L211-212). In the one pull here that reached it (25N `631_531`, a
   wipe), Berserk at 5:29.9 took the median Shroud hit from 3,317 to 20,114
   (x6.06); 16 of the 25 were dead 4 s later, 12 of them on the tick at
   5:33.9, and all 25 by 5:52.3. No cover or heal carries a kill past it.
5. **Frenzy's pacify and silence is a magic debuff, and bots dispel it.**
   Frenzied Bloodthirst 70877 (25-man 71474) links 72649 (25-man 72650):
   MOD_PACIFY_SILENCE, dispel MAGIC (Spells: 72649), harmful by
   `SpellInfo::_IsPositiveEffect`, so friendly dispels take it (raid doc
   Essence row: "with pacify and silence"). Scratch scan: 151 of 272 Cleanse,
   Dispel Magic and Mass Dispel casts at 25N and 125 of 256 at 25H went on a
   frenzied player, 90 and 79 of them by healers; 146 and 122 removed 72650
   within 1.5 s. The freed bots cast little but their bite (about 40 and 8
   damage casts over the 10 pulls), so the dispels cost about 8 healer casts a
   pull for nothing the strategy uses.
6. **The first volley after each landing doubles the melee splash.** At
   POINT_GROUND only the Pact (5 s) and Swarming Shadows (20 s) are
   rescheduled (`boss_blood_queen_lana_thel.cpp` 314-322); the bolt event
   retries every 5 s while she is passive (478-497), so the first regular
   volley is cast 4.3-4.9 s after touchdown at 25N and 4.4-5.1 s at 25H (20
   landings each, median 4.6 s), just before the Pact, and lands 4.8-5.6 s and
   4.9-6.3 s after it. The raid doc gives the volleys only "every 10-15 s"
   (Twilight Bloodbolt row). Scratch scan with the reader's splash match:
   those volleys hit 3.0 players each at both sizes, against 1.34 (25N) and
   1.43 (25H) for every other volley she stood still for; a melee bolt
   splashed 1.93 and 1.71 others against 0.90 and 0.84. She stood still for
   all 40, and no splash death followed. Why the melee bunch then is
   unchecked.

## Fact sheet: boss_blood_queen_lana_thel

Script `src/server/scripts/Northrend/IcecrownCitadel/boss_blood_queen_lana_thel.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-15T11:55:16).

### Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

#### boss_blood_queen_lana_thel

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| BERSERK | 330s (JustEngagedWith) | - | BERSERK 26662 (Berserk) | - | 215-347 |
| VAMPIRIC_BITE | 15s (JustEngagedWith) | - | VAMPIRIC_BITE 71726 (Vampiric Bite), VAMPIRIC_BITE_DUMMY 71837 (Vampiric Bite), PRESENCE_OF_THE_DARKFALLEN_DUMMY 70994 (Presence of the Darkfallen), PRESENCE_OF_THE_DARKFALLEN_SE 71952 (Presence of the Darkfallen) | MaxThreat, VampiricBiteTargetSelector | 216-358 |
| BLOOD_MIRROR | 2500ms (JustEngagedWith) | 2500ms | BLOOD_MIRROR_DAMAGE 70821 (Blood Mirror), BLOOD_MIRROR_DUMMY 70838 (Blood Mirror), BLOOD_MIRROR_VISUAL 71510 (Blood Mirror), GUSHING_WOUND 72132 (Gushing Wound) | - | 217-408 |
| DELIRIOUS_SLASH | 10s .. 12s (JustEngagedWith) | 5s; 20s .. 24s | DELIRIOUS_SLASH 71623 (Delirious Slash) | - | 218-430 |
| PACT_OF_THE_DARKFALLEN | 20s (JustEngagedWith); 5s (MovementInform / POINT_GROUND) | 30s; 5s | PACT_OF_THE_DARKFALLEN 71340 (Pact of the Darkfallen) | - | 219-453 |
| SWARMING_SHADOWS | 30s (JustEngagedWith); 20s (MovementInform / POINT_GROUND) | 30s; 5s | SWARMING_SHADOWS 71264 (Swarming Shadows) | - | 220-477 |
| TWILIGHT_BLOODBOLT | 15s .. 25s (JustEngagedWith) | 10s .. 15s; 5s | TWILIGHT_BLOODBOLT 71818 (Twilight Bloodbolt), TWILIGHT_BLOODBOLT_TARGET 71445 (Twilight Bloodbolt) | - | 221-496 |
| AIR_PHASE | Is25ManRaid() ? 127s : 124s (JustEngagedWith); Is25ManRaid() ? 100s : 120s (MovementInform / POINT_CENTER) | - | - | - | 222-305 |
| AIR_START_FLYING | 2500ms (MovementInform / POINT_CENTER) | - | - | - | 306 |
| AIR_FLY_DOWN | 7s (MovementInform / POINT_AIR) | - | - | - | 312 |

### Casts outside the timers

- boss_blood_queen_lana_thel / JustEngagedWith: instance->DoCastSpellOnPlayers(LIGHT_S_HAMMER_TELEPORT); (L207)
- boss_blood_queen_lana_thel / JustEngagedWith: SHROUD_OF_SORROW 70986 (Shroud of Sorrow) (L212)
- boss_blood_queen_lana_thel / JustEngagedWith: FRENZIED_BLOODTHIRST_VISUAL 71949 (Frenzied Bloodthirst Visual) (L213)
- boss_blood_queen_lana_thel / JustEngagedWith: CLEAR_ALL_STATUS_AILMENTS 70939 (Blood Queen Lana'thel - Clear all Status Ailments) (L232)
- boss_blood_queen_lana_thel / JustDied: BLOOD_INFUSION_CREDIT 72934 (Quest Credit) [if (Is25ManRaid() && me->HasAura(SPELL_SHADOWS_FATE))] (L242)
- boss_blood_queen_lana_thel / MovementInform / POINT_CENTER: INCITE_TERROR 73070 (Incite Terror) (L304)
- boss_blood_queen_lana_thel / MovementInform / POINT_AIR: BLOODBOLT_WHIRL 71772 (Bloodbolt Whirl) (L310)
- boss_blood_queen_lana_thel / MovementInform / POINT_MINCHAR: ANNIHILATE 71322 (Annihilate) (L324)
- spell_blood_queen_pact_of_the_darkfallen_dmg_aura / PeriodicTick: PACT_OF_THE_DARKFALLEN_DAMAGE 71341 (Pact of the Darkfallen) (L615)
- spell_blood_queen_bloodbolt / HandleScript: TWILIGHT_BLOODBOLT_FROM_WHIRL 71446 (Twilight Bloodbolt) (L715)
- spell_blood_queen_frenzied_bloodthirst_aura / OnRemove: UNCONTROLLABLE_FRENZY 70923 (Uncontrollable Frenzy) (L754)
- spell_blood_queen_essence_of_the_blood_queen_aura / OnProc: ESSENCE_OF_THE_BLOOD_QUEEN_HEAL 70872 (Essence of the Blood Queen) (L786)
- spell_blood_queen_vampiric_bite / OnCast: ESSENCE_OF_THE_BLOOD_QUEEN_PLR 70879 (Essence of the Blood Queen) (L840)
- spell_blood_queen_vampiric_bite / OnCast: THIRST_QUENCHED 72154 (Thirst Quenched) (L846)
- spell_blood_queen_vampiric_bite / OnCast: GUSHING_WOUND 72132 (Gushing Wound) (L850)
- spell_blood_queen_vampiric_bite / HandlePresence: PRESENCE_OF_THE_DARKFALLEN_DUMMY 70994 (Presence of the Darkfallen) (L860)
- spell_blood_queen_vampiric_bite / HandlePresence: PRESENCE_OF_THE_DARKFALLEN_SE 71952 (Presence of the Darkfallen) (L861)
- spell_blood_queen_presence_of_the_darkfallen / HandleScript: GetHitUnit()->CastSpell((Unit*)nullptr, GetSpellInfo()->Effects[effIndex].TriggerSpell, true, nullptr, nullptr, instance->GetGuidData(DATA_BLOOD_QU... (L898)

### Unit states set in the script (aura states, immunities, flags)

- boss_blood_queen_lana_thel / Reset: me->SetCanFly(false); (L188)
- boss_blood_queen_lana_thel / Reset: me->SetDisableGravity(false); (L189)
- boss_blood_queen_lana_thel / JustDied: minchar->SetCanFly(false); (L256)
- boss_blood_queen_lana_thel / JustDied: minchar->SetDisableGravity(false); (L257)
- boss_blood_queen_lana_thel / GoToMinchar: me->SetCanFly(true); (L273)
- boss_blood_queen_lana_thel / GoToMinchar: me->SetDisableGravity(true); (L274)
- boss_blood_queen_lana_thel / MovementInform / POINT_GROUND: me->SetCanFly(false); (L315)
- boss_blood_queen_lana_thel / MovementInform / POINT_GROUND: me->SetDisableGravity(false); (L316)
- boss_blood_queen_lana_thel / UpdateAI / EVENT_AIR_START_FLYING: me->SetCanFly(true); (L507)
- boss_blood_queen_lana_thel / UpdateAI / EVENT_AIR_START_FLYING: me->SetDisableGravity(true); (L508)

### Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values: the real grab runs wider by both units' object size. Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. `core` lines are every mention of the id under src/server/game (corrections, special cases).

#### ANNIHILATE 71322 Annihilate
- school physical, cast 0 ms, range 20 yd
- attributes 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT
  - e1 INSTAKILL, tgt UNIT_NEARBY_ENTRY
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 38558 0 (Blood-Queen Lana'thel - Annihilate Minchar)

#### BERSERK 26662 Berserk
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 500, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 150, tgt UNIT_CASTER
  - e3 APPLY_AURA, LINKED, tgt UNIT_CASTER, triggers 64112

#### BLOODBOLT_WHIRL 71772 Bloodbolt Whirl
- school physical, cast 0 ms, duration 6 s, range 50000 yd
- attributes 0:DO_NOT_SHEATH, 1:NO_REDIRECTION, 1:IS_SELF_CHANNELED, 1:NO_REFLECTION, 1:NO_AURA_ICON, 3:ONLY_ON_PLAYER, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 2 s, triggers 71899

#### BLOOD_INFUSION_CREDIT 72934 Quest Credit
- school physical, cast 0 ms
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 1:ALLOW_WHILE_STEALTHED, 1:NO_THREAT, 1:NO_AURA_ICON, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 2:ALLOW_WHILE_INVISIBLE, 2:ALLOW_WHILE_NOT_SHAPESHIFTED, 2:NO_INITIAL_THREAD, 2:NOT_AN_ACTION, 3:ONLY_ON_PLAYER, 3:NOT_A_PROC, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALLOW_AURA_WHILE_DEAD, 4:ALLOW_CAST_WHILE_CASTING, 4:SUPPRESS_WEAPON_PROCS, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_ON_CHARMED_TARGETS, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 QUEST_COMPLETE, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, misc 24756
- core src/server/game/Spells/SpellInfoCorrections.cpp:3004 SpellMgr::LoadSpellInfoCorrections: `72934, // Blood Infusion Quest Credit (Blood-Queen Lana'thel)`

#### BLOOD_MIRROR_DAMAGE 70821 Blood Mirror
- school shadow, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:AURA_IS_DEBUFF, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:AURA_UNIQUE, 1:EXCLUDE_CASTER, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:ALWAYS_HIT, 3:IGNORE_CASTER_MODIFIERS, 4:NO_CAST_LOG, 4:AURA_EXPIRES_OFFLINE, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 5:LIMIT_N, 6:NO_AURA_LOG, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 APPLY_AURA, SHARE_DAMAGE_PCT, value 100, tgt UNIT_TARGET_ANY, misc 127

#### BLOOD_MIRROR_DUMMY 70838 Blood Mirror
- school shadow, cast 0 ms, duration until removed, range 40 yd
- attributes 0:AURA_IS_DEBUFF, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:AURA_UNIQUE, 2:IGNORE_LINE_OF_SIGHT, 4:AURA_EXPIRES_OFFLINE, 5:LIMIT_N
  - e1 APPLY_AURA, DUMMY, tgt UNIT_TARGET_ANY

#### BLOOD_MIRROR_VISUAL 71510 Blood Mirror
- school shadow, cast 0 ms, duration until removed, range 40 yd
- attributes 0:AURA_IS_DEBUFF, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:AURA_UNIQUE, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 4:AURA_EXPIRES_OFFLINE, 5:LIMIT_N, 6:NO_AURA_LOG
  - e1 APPLY_AURA, DUMMY, tgt UNIT_TARGET_ANY

#### CLEAR_ALL_STATUS_AILMENTS 70939 Blood Queen Lana'thel - Clear all Status Ailments
- school physical, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 0:NO_IMMUNITIES, 1:NO_THREAT, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 SCRIPT_EFFECT, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd
- script spell_generic_remove_empowered_blood

#### DELIRIOUS_SLASH 71623 Delirious Slash
Ids: 10N 71623, 25N 71624, 10H 71625, 25H 71626
- school physical, cast 0 ms, duration 15 s, range 10 yd, stacks 1
- attributes 0:DO_NOT_SHEATH, 0:NO_ACTIVE_DEFENSE, 3:ALWAYS_HIT
  - e1 WEAPON_PERCENT_DAMAGE, value 10N 50 / 25N 50 / 10H 75 / 25H 75, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, PERIODIC_DAMAGE, value 10N 4500..5500 / 25N 5250..6750 / 10H 6125..7875 / 25H 7000..9000, tgt UNIT_TARGET_ENEMY, every 3 s

#### ESSENCE_OF_BLOOD_QUEEN 70867 Essence of the Blood Queen
Ids: 10N 70867, 25N 71473, 10H 71532, 25H 71533
- school shadow, cast 0 ms, duration 10N 75 s / 25N 60 s / 10H 75 s / 25H 60 s, range 100 yd
- attributes 0:IS_ABILITY, 0:WEARER_CASTS_PROC_TRIGGER, 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:AURA_UNIQUE, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 5:AI_DOESNT_FACE_TARGET
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_TARGET_ANY, every 75 s, triggers 70877
  - e2 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 100, tgt UNIT_TARGET_ANY, misc 127

#### ESSENCE_OF_THE_BLOOD_QUEEN_HEAL 70872 Essence of the Blood Queen
- school shadow, cast 0 ms, range 5 yd
- attributes 0:IS_ABILITY, 0:DO_NOT_SHEATH, 1:CAST_WHEN_LEARNED, 2:CANT_CRIT, 3:TREAT_AS_PERIODIC
  - e1 HEAL, value 10, tgt UNIT_CASTER

#### ESSENCE_OF_THE_BLOOD_QUEEN_PLR 70879 Essence of the Blood Queen
Ids: 10N 70879, 25N 71525, 10H 71530, 25H 71531
- school shadow, cast 0 ms, duration 10N 75 s / 25N 60 s / 10H 75 s / 25H 60 s, range 100 yd
- attributes 0:IS_ABILITY, 0:WEARER_CASTS_PROC_TRIGGER, 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:AURA_UNIQUE, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING, 5:AI_DOESNT_FACE_TARGET
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 75 s, triggers 70877
  - e2 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 100, tgt UNIT_CASTER, misc 127

#### FRENZIED_BLOODTHIRST 70877 Frenzied Bloodthirst
Ids: 10N 70877, 25N 71474, 10H 70877, 25H 71474
- school holy, cast 0 ms, duration 10N 15 s / 25N 10 s / 10H 15 s / 25H 10 s, range 50000 yd
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 4:ALLOW_CAST_WHILE_CASTING
  - e1 APPLY_AURA, OVERRIDE_SPELLS, tgt UNIT_CASTER, misc 241
  - e2 APPLY_AURA, SET_VEHICLE_ID, tgt UNIT_CASTER, misc 614
  - e3 APPLY_AURA, SCREEN_EFFECT, tgt UNIT_CASTER, misc 43
- script spell_blood_queen_frenzied_bloodthirst_aura

#### FRENZIED_BLOODTHIRST_VISUAL 71949 Frenzied Bloodthirst Visual
- school physical, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALWAYS_HIT, 3:ALLOW_AURA_WHILE_DEAD, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, DUMMY, value 10, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, misc 32
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Blood Queen Lana'thel - Frenzied Bloodthirst Visual)

#### GUSHING_WOUND 72132 Gushing Wound
- school physical, cast 0 ms, duration until removed, stacks 3
- attributes 0:AURA_IS_DEBUFF
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 1388..1612, tgt UNIT_CASTER, every 1 s
  - e2 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value -10, tgt UNIT_CASTER, misc 127

#### INCITE_TERROR 73070 Incite Terror
- school shadow, cast 0 ms, duration 4 s, mechanic FEAR, dispel MAGIC
- attributes 0:NOT_SHAPESHIFTED, 0:HEARTBEAT_RESIST, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 APPLY_AURA, MOD_FEAR, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 99 yd

#### PACT_OF_THE_DARKFALLEN 71340 Pact of the Darkfallen
- school shadow, cast 0 ms, duration 28 s, range 100 yd
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 5:DO_NOT_DISPLAY_DURATION
  - e1 DUMMY, value 5000, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, PERIODIC_TRIGGER_SPELL, value 3500, tgt UNIT_TARGET_ENEMY, every 500 ms, triggers 71390
- script spell_blood_queen_pact_of_the_darkfallen_dmg_aura

#### PACT_OF_THE_DARKFALLEN_DAMAGE 71341 Pact of the Darkfallen
- school shadow, cast 0 ms
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 2:CANT_CRIT, 3:ONLY_ON_PLAYER, 3:NOT_A_PROC, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALWAYS_HIT, 3:TREAT_AS_PERIODIC, 3:IGNORE_CASTER_MODIFIERS, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 5:IGNORE_AREA_EFFECT_PVP_CHECK, 5:TREAT_AS_AREA_EFFECT
  - e1 SCHOOL_DAMAGE, value 5000, tgt SRC_CASTER/UNIT_SRC_AREA_ALLY, r 10 yd
  - e2 DUMMY, value 5000, tgt SRC_CASTER/UNIT_SRC_AREA_ALLY, r 100 yd
- script spell_blood_queen_pact_of_the_darkfallen_dmg_target

#### PACT_OF_THE_DARKFALLEN_TARGET 71336 Pact of the Darkfallen
- school arcane, cast 0 ms, range 100 yd
- attributes 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALWAYS_HIT, 6:CAN_ASSIST_IMMUNE_PC
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd

#### PRESENCE_OF_THE_DARKFALLEN_DUMMY 70994 Presence of the Darkfallen
Ids: 10N 70994, 25N 71962, 10H 71963, 25H 71964
- school physical, cast 0 ms, duration 10N none / 25N none / 10H until removed / 25H until removed
- attributes 0:DO_NOT_LOG, 1:AURA_UNIQUE, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:SUPPRESS_CASTER_PROCS, 3:ALWAYS_HIT, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED
  - e1 DUMMY
- script spell_blood_queen_presence_of_the_darkfallen

#### PRESENCE_OF_THE_DARKFALLEN_EFFECT 70995 Presence of the Darkfallen
- school physical, cast 0 ms, duration until removed, range 50000 yd, stacks 25
- attributes 1:EXCLUDE_CASTER, 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT, 4:ALLOW_CAST_WHILE_CASTING, 4:AURA_IS_BUFF, 5:ALLOW_WHILE_STUNNED, 5:DO_NOT_DISPLAY_DURATION
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 5, tgt UNIT_NEARBY_ENTRY, misc 32
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 37955 0 (Blood Queen Lana'thel - Presence of the Darkfallen)

#### PRESENCE_OF_THE_DARKFALLEN_SE 71952 Presence of the Darkfallen
- school physical, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT
  - e1 SCRIPT_EFFECT, value 70995, tgt UNIT_NEARBY_ENTRY
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 37955 0 (Blood Queen Lana'thel - Presence of the Darkfallen)

#### SHADOWS_FATE 71169 Shadow's Fate
- school physical, cast 0 ms, duration until removed, range 50000 yd, proc mask 0x1000000 chance 100 charges 0
- attributes 0:DO_NOT_LOG, 2:DO_NOT_REPORT_SPELL_FAILURE, 3:NOT_A_PROC, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALLOW_AURA_WHILE_DEAD, 4:ALLOW_CAST_WHILE_CASTING, 4:SUPPRESS_WEAPON_PROCS, 5:NOT_ON_PLAYER, 5:NOT_ON_PLAYER_CONTROLLED_NPC
  - e1 APPLY_AURA, DUMMY, tgt UNIT_TARGET_ENEMY
- script spell_item_shadows_fate
- core src/server/game/Spells/SpellInfoCorrections.cpp:2842 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx3 |= SPELL_ATTR3_DOT_STACKING_RULE;`

#### SHROUD_OF_SORROW 70986 Shroud of Sorrow
Ids: 10N 70986, 25N 72981, 10H 72982, 25H 72983
- school shadow, cast 0 ms, duration until removed
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, value 1, tgt UNIT_CASTER, every 2 s, triggers 70985

#### SWARMING_SHADOWS 71264 Swarming Shadows
- school shadow, cast 0 ms, duration 2 s, range 50000 yd, speed 20 yd/s
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:ALWAYS_HIT, 6:NO_AURA_LOG
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_TARGET_ENEMY, every 2 s, triggers 71265
  - e2 TRIGGER_SPELL, tgt UNIT_TARGET_ENEMY, triggers 72985

#### THIRST_QUENCHED 72154 Thirst Quenched
- school physical, cast 0 ms, duration 360 s
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 0:NO_AURA_CANCEL, 1:ALLOW_WHILE_STEALTHED, 1:NO_THREAT, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 2:ALLOW_WHILE_INVISIBLE, 2:ALLOW_WHILE_NOT_SHAPESHIFTED, 2:NO_INITIAL_THREAD, 2:NOT_AN_ACTION, 3:NOT_A_PROC, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 4:ALLOW_CAST_WHILE_CASTING, 4:AURA_IS_BUFF, 4:SUPPRESS_WEAPON_PROCS, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_ON_CHARMED_TARGETS, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 APPLY_AURA, DUMMY, value 1, tgt UNIT_CASTER

#### TWILIGHT_BLOODBOLT 71818 Twilight Bloodbolt
Ids: 10N 71818, 25N 71819, 10H 71820, 25H 71821
- school shadow/arcane, cast 0 ms, range 50000 yd, speed 15 yd/s
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:IGNORE_CASTER_MODIFIERS, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 SCHOOL_DAMAGE, value 10N 9250..10750 / 25N 9250..10750 / 10H 11250..13750 / 25H 11250..13750, tgt UNIT_TARGET_ENEMY
  - e2 SCRIPT_EFFECT, tgt UNIT_TARGET_ENEMY

#### TWILIGHT_BLOODBOLT_FROM_WHIRL 71446 Twilight Bloodbolt
Ids: 10N 71446, 25N 71478, 10H 71479, 25H 71480
- school shadow/arcane, cast 0 ms, range 50000 yd, speed 40 yd/s
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:IGNORE_CASTER_MODIFIERS, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 SCHOOL_DAMAGE, value 10N 9250..10750 / 25N 12025..13975 / 10H 14250..15750 / 25H 16150..17850, tgt UNIT_TARGET_ENEMY
  - e2 SCRIPT_EFFECT, tgt UNIT_TARGET_ENEMY

#### TWILIGHT_BLOODBOLT_TARGET 71445 Twilight Bloodbolt
- school physical, cast 0 ms
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:SUPPRESS_TARGET_PROCS
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 80 yd

#### UNCONTROLLABLE_FRENZY 70923 Uncontrollable Frenzy
- school shadow, cast 0 ms, duration until removed, range 50000 yd
- attributes 0:AURA_IS_DEBUFF, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING, 6:CAN_TARGET_UNTARGETABLE
  - e1 APPLY_AURA, AOE_CHARM, value 9999, tgt UNIT_TARGET_ENEMY
  - e3 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 100, tgt UNIT_TARGET_ENEMY, misc 127

#### UNSATED_CRAVING 71168 Unsated Craving
- school physical, cast 0 ms, proc mask 0x11154 chance 100 charges 0
- attributes 0:PASSIVE, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 0:NO_AURA_CANCEL, 1:AURA_STAYS_AFTER_COMBAT, 2:ALLOW_WHILE_INVISIBLE, 3:ALLOW_AURA_WHILE_DEAD, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:ALLOW_WHILE_RIDING_VEHICLE
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_CASTER, triggers 71169
- script spell_item_unsated_craving

#### VAMPIRIC_BITE 71726 Vampiric Bite
Ids: 10N 71726, 25N 71727, 10H 71728, 25H 71729
- school physical, cast 0 ms, range 100 yd
- attributes 2:CANT_CRIT, 3:ALWAYS_HIT, 3:IGNORE_CASTER_MODIFIERS, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 SCHOOL_DAMAGE, value 10N 8325..9675 / 25N 8325..9675 / 10H 10175..11825 / 25H 10175..11825, tgt UNIT_TARGET_ANY
  - e2 TRIGGER_SPELL, tgt UNIT_TARGET_ANY, triggers 70867
  - e3 CHARGE, value 10N 1 / 25N 0 / 10H 0 / 25H 0, tgt UNIT_TARGET_ANY

#### VAMPIRIC_BITE_DUMMY 71837 Vampiric Bite
- school arcane, cast 0 ms, range 100 yd
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALWAYS_HIT
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd

#### 64112 Berserk
From 26662 effect 3 trigger.
- school physical, cast 0 ms, duration 300 s
- attributes 0:IS_ABILITY, 0:DO_NOT_LOG, 0:DO_NOT_SHEATH, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_INCREASE_SPEED, value 150, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MECHANIC_IMMUNITY_MASK, tgt UNIT_CASTER, misc 1630
  - e3 APPLY_AURA, MOD_SCALE, value 25, tgt UNIT_CASTER
- core src/server/game/Spells/SpellInfo.cpp:2383 SpellInfo::_LoadImmunityInfo: `if (Id == 64112)`

#### 71899 Bloodbolt Whirl
From 71772 effect 1 trigger.
Ids: 10N 71899, 25N 71900, 10H 71901, 25H 71902
- school shadow/arcane, cast 0 ms, range 50000 yd, speed 30 yd/s
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:IGNORE_CASTER_MODIFIERS, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 DUMMY, value 10N 0 / 25N 7650..9350 / 10H 11250..13750 / 25H 11250..13750, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY
  - e2 SCRIPT_EFFECT, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd
- script spell_blood_queen_bloodbolt

#### 70871 Essence of the Blood Queen
From 70867 linked on aura.
- school shadow, cast 0 ms, duration until removed, dispel MAGIC, proc mask 0x11154 chance 101 charges 0
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:AURA_UNIQUE, 1:NO_AURA_ICON, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AURA, MOD_SCALE, value 30, tgt UNIT_CASTER
  - e2 APPLY_AURA, DUMMY, value 10, tgt UNIT_CASTER
  - e3 APPLY_AURA, MOD_THREAT, value -100, tgt UNIT_CASTER, misc 127
- script spell_blood_queen_essence_of_the_blood_queen_aura

#### 72151 Frenzied Bloodthirst
From 70877 linked on aura.
Ids: 10N 72151, 25N 72648, 10H 72151, 25H 72648
- school shadow, cast 0 ms, duration 10N 15 s / 25N 10 s / 10H 15 s / 25H 10 s, dispel MAGIC, proc mask 0x11154 chance 101 charges 0
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALWAYS_HIT, 4:ALLOW_CAST_WHILE_CASTING
  - e2 APPLY_AURA, DETECT_AMORE, tgt UNIT_CASTER, misc 3

#### 72649 Frenzied Bloodthirst
From 70877 linked on aura.
Ids: 10N 72649, 25N 72650, 10H 72649, 25H 72650
- school shadow, cast 0 ms, duration 10N 17 s / 25N 12 s / 10H 17 s / 25H 12 s, dispel MAGIC, proc mask 0x11154 chance 101 charges 0
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 4:ALLOW_CAST_WHILE_CASTING
  - e1 APPLY_AURA, MOD_PACIFY_SILENCE, value 1, tgt UNIT_CASTER, misc 5

#### 71390 Pact of the Darkfallen
From 71340 effect 2 trigger.
- school shadow, cast 0 ms
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_THREAT, 1:EXCLUDE_CASTER, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:ALWAYS_HIT, 3:IGNORE_CASTER_MODIFIERS, 5:ALLOW_WHILE_STUNNED, 5:IGNORE_AREA_EFFECT_PVP_CHECK
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ALLY, r 100 yd
- script spell_blood_queen_pact_of_the_darkfallen

#### 70985 Shroud of Sorrow
From 70986 effect 1 trigger.
Ids: 10N 70985, 25N 71698, 10H 71699, 25H 71700
- school shadow, cast 0 ms
- attributes 0:DO_NOT_SHEATH, 1:NO_REDIRECTION, 1:NO_REFLECTION, 3:SUPPRESS_TARGET_PROCS, 7:DONT_CAUSE_SPELL_PUSHBACK
  - e1 SCHOOL_DAMAGE, value 10N 4000 / 25N 4500 / 10H 4500 / 25H 4500, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 40 yd

#### 71265 Swarming Shadows
From 71264 effect 1 trigger.
- school shadow, cast 0 ms, duration 6 s, range 50000 yd
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 0:AURA_IS_DEBUFF, 2:IGNORE_LINE_OF_SIGHT, 4:DO_NOT_LOG_CASTER
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 500 ms, triggers 71266

#### 72985 Swarming Shadows
From 71264 effect 2 trigger.
- school shadow, cast 0 ms, duration 8 s, range 50000 yd, dispel MAGIC
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALWAYS_HIT, 4:ALLOW_CAST_WHILE_CASTING
  - e1 APPLY_AURA, SCREEN_EFFECT, value 1, tgt UNIT_TARGET_ANY, misc 744

#### 71447 Bloodbolt Splash
From 71818 linked on hit.
Ids: 10N 71447, 25N 71481, 10H 71482, 25H 71483
- school shadow/arcane, cast 0 ms
- attributes 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:EXCLUDE_CASTER, 2:IGNORE_LINE_OF_SIGHT, 2:CANT_CRIT, 3:ONLY_ON_PLAYER, 3:ALWAYS_HIT, 3:TREAT_AS_PERIODIC, 3:IGNORE_CASTER_MODIFIERS, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 5:TREAT_AS_AREA_EFFECT, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 SCHOOL_DAMAGE, value 10N 8075..8925 / 25N 8075..8925 / 10H 11875..13125 / 25H 11875..13125, tgt SRC_CASTER/UNIT_SRC_AREA_ALLY, r 6 yd

#### 70924 Uncontrollable Frenzy
From 70923 linked on hit.
Ids: 10N 70924, 25N 73015, 10H 70924, 25H 73015
- school shadow, cast 0 ms, duration 300 s
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_AURA_ICON, 3:SUPPRESS_CASTER_PROCS, 3:SUPPRESS_TARGET_PROCS, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING, 6:CAN_TARGET_UNTARGETABLE
  - e1 APPLY_AURA, MECHANIC_IMMUNITY_MASK, tgt UNIT_CASTER, misc 96
  - e2 APPLY_AURA, MOD_INCREASE_HEALTH_PERCENT, value 10N 300 / 25N 900 / 10H 300 / 25H 900, tgt UNIT_CASTER
  - e3 APPLY_AURA, MOD_HEALING_DONE_PERCENT, value 1000, tgt UNIT_CASTER, misc 127

#### 71266 Swarming Shadows
From 71265 effect 1 trigger.
Ids: 10N 71266, 25N 72890, 10H 71266, 25H 72890
- school shadow, cast 0 ms, duration 10N 90 s / 25N 80 s / 10H 90 s / 25H 80 s, range 50000 yd
- attributes 2:IGNORE_LINE_OF_SIGHT, 4:NO_CAST_LOG, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED
  - e1 SUMMON, tgt DEST_CASTER/DEST_DEST, summons 38163
- core src/server/game/Spells/SpellInfoCorrections.cpp:3012 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AreaGroupId = 0; // originally, these require area 4522, which is... outside of Icecrown Citadel`

#### 71277 Swarming Shadows
From 71265 linked on aura.
Ids: 10N 71277, 25N 72638, 10H 72639, 25H 72640
- school shadow, cast 0 ms, duration 6 s, range 50000 yd
- attributes 0:WEARER_CASTS_PROC_TRIGGER, 0:AURA_IS_DEBUFF, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT, 3:IGNORE_CASTER_MODIFIERS, 4:DO_NOT_LOG_CASTER, 6:NO_AURA_LOG, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 APPLY_AURA, PERIODIC_DAMAGE, value 10N 2313..2687 / 25N 2775..3225 / 10H 2775..3225 / 25H 3238..3762, tgt UNIT_CASTER, every 1 s

#### 71267 Swarming Shadows
From creature 38163 permanent aura (creature_template_addon).
- school shadow, cast 0 ms, duration until removed, range 45 yd
- attributes 0:DO_NOT_LOG, 2:IGNORE_LINE_OF_SIGHT, 4:DO_NOT_LOG_CASTER
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1 s, triggers 71268

### Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 37955 | Blood-Queen Lana'thel | 10N | 14,154,175 | 4.00 | 10.00 | 0 ms | 80 | - | Ground 1, Swim 1 | boss_blood_queen_lana_thel |
| 38434 | Blood-Queen Lana'thel | 25N | 59,419,645 | 4.00 | 10.00 | 0 ms | 158.7 | - | Ground 1, Swim 1 | - |
| 38435 | Blood-Queen Lana'thel | 10H | 18,899,659 | 4.00 | 10.00 | 0 ms | 105.5 | - | Ground 1, Swim 1 | - |
| 38436 | Blood-Queen Lana'thel | 25H | 71,300,785 | 4.00 | 10.00 | 0 ms | 211.6 | - | Ground 1, Swim 1 | - |
| 38163 | Swarming Shadows | 10N | 13,481 | 2.50 | 8.00 | 2 s | 1 | NOT_SELECTABLE | Flight 1 | - |
| 38558 | Infiltrator Minchar | 10N | 945,000 | 2.50 | 8.00 | 2 s | 7.5 | - | Ground 1, Swim 1, Flight 2 | - |
| 39123 | Blood Quickening Credit 25 | 10N | 945,000 | 2.50 | 8.00 | 2 s | 1 | - | - | - |

Immunities (`creature_immunities`):

- Blood-Queen Lana'thel 37955, Blood-Queen Lana'thel 38434, Blood-Queen Lana'thel 38435, Blood-Queen Lana'thel 38436: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,INTERRUPT,DAZE,SAPPED; effects KNOCK_BACK,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST

## Measured: blood-queen-lana-thel

A trace cannot show creature auras, add deaths, or the target of an untargeted triggered instant (docs/systems/observability.md, What a trace cannot tell you). Hit radii are centre to centre from the snapshot before the hit, so they run up to a snapshot's movement wide.

### 25N: 10 pulls, length p50 5:21 (max 5:52)

#### Hostile hits on the raid

Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when half the hits land within 2 yd of its edge: distance past the recorded radius.

| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |
|---|---|---|---|---|---|---|---|---|
| Shroud of Sorrow 71698 | Blood-Queen Lana'thel 37955 | 3849.7 | 0:01 | 1.9 s/2.0 s/2.1 s | 24/25 | 4,365/4,365 | 17.3/33.7 / 29.3 | - |
| Twilight Bloodbolt 71819 | Blood-Queen Lana'thel 37955 | 80.9 | 0:21 | 0.5 s/1.1 s/13.3 s | 1/4 | 9,450/10,228 | 16.7/29.4 / 7.5 | - |
| Delirious Slash 71624 | Blood-Queen Lana'thel 37955 | 78.7 | 0:10 | 3.0 s/3.0 s/7.0 s | 1/1 | 1,575/9,652 | - | - |
| Swarming Shadows 71277 | Blood-Queen Lana'thel 37955 | 54.0 | 0:33 | 1.0 s/1.0 s/25.0 s | 1/1 | 2,369/2,541 | - | - |
| Twilight Bloodbolt 71478 | Blood-Queen Lana'thel 37955 | 43.2 | 2:20 | 0.4 s/0.6 s/1.9 s | 3/7 | 10,537/12,977 | 17.4/33.1 / 2.5 | - |
| Swarming Shadows 72635 | Swarming Shadows 38163 | 19.9 | 2:09 | 0.4 s/0.5 s/54.4 s | 1/4 | 3,772/3,944 | 3.1/4.6 / 6.4 | - |
| Vampiric Bite 71727 | Blood-Queen Lana'thel 37955 | 1.0 | 0:15 | -/-/- | 1/1 | 3,804/4,255 | - | - |

#### Hostile casts

| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |
|---|---|---|---|---|
| Shroud of Sorrow 71698 | Blood-Queen Lana'thel 37955 | 161.5 | 0:01 | 1.9 s/2.0 s/2.1 s |
| Twilight Bloodbolt 71819 | Blood-Queen Lana'thel 37955 | 86.0 | 0:20 | 0.0 s/0.0 s/13.2 s |
| Twilight Bloodbolt 71478 | Blood-Queen Lana'thel 37955 | 46.3 | 2:19 | 0.0 s/0.1 s/1.3 s |
| Pact of the Darkfallen 71340 | Blood-Queen Lana'thel 37955 | 29.4 | 0:19 | 0.0 s/0.0 s/30.1 s |
| Twilight Bloodbolt 71445 | Blood-Queen Lana'thel 37955 | 21.5 | 0:20 | 10.7 s/12.7 s/15.0 s |
| Delirious Slash 71624 | Blood-Queen Lana'thel 37955 | 13.6 | 0:10 | 20.5 s/22.7 s/32.3 s |
| Swarming Shadows 72985 | Blood-Queen Lana'thel 37955 | 9.1 | 0:29 | 30.0 s/30.1 s/48.6 s |
| Swarming Shadows 71264 | Blood-Queen Lana'thel 37955 | 9.1 | 0:29 | 30.0 s/30.1 s/48.6 s |
| Bloodbolt Whirl 71900 | Blood-Queen Lana'thel 37955 | 6.3 | 2:19 | 1.9 s/2.0 s/98.7 s |
| Incite Terror 73070 | Blood-Queen Lana'thel 37955 | 2.1 | 2:09 | 102.5 s/102.6 s/102.8 s |
| Bloodbolt Whirl 71772 | Blood-Queen Lana'thel 37955 | 2.1 | 2:17 | 102.5 s/102.7 s/102.8 s |
| Blood Mirror 71510 | Blood-Queen Lana'thel 37955 | 1.0 | 0:02 | -/-/- |
| Vampiric Bite 71727 | Blood-Queen Lana'thel 37955 | 1.0 | 0:14 | -/-/- |
| Uncontrollable Frenzy 70923 | Blood-Queen Lana'thel 37955 | 0.4 | 5:34 | 0.1 s/3.2 s/4.3 s |

#### Units that appear

Waves: first sightings within 3 s. Distance from the boss at first sight.

| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |
|---|---|---|---|---|---|---|
| Swarming Shadows 38163 | 108.0 | 0:33 | 4.6 s | 6 | 38.1/57.2 | 18,129 |

#### Speeds while moving (yd/s)

| Unit | Samples | p50 | p90 | max |
|---|---|---|---|---|
| Blood-Queen Lana'thel 37955 | 1405 | 0.05 | 10.06 | 24.87 |

#### Melee on the raid

| Unit | Swings/pull | Swing p50/p90 | Interval p50 |
|---|---|---|---|
| Blood-Queen Lana'thel 37955 (boss) | 57.1 | 20,264/25,118 | 2.48 s |

Traces: 631_605_blood-queen-lana-thel_1797202658.ndjson, 631_556_blood-queen-lana-thel_1797202377.ndjson, 631_550_blood-queen-lana-thel_1797202359.ndjson, 631_544_blood-queen-lana-thel_1797202309.ndjson, 631_543_blood-queen-lana-thel_1797202309.ndjson, 631_538_blood-queen-lana-thel_1797202291.ndjson, 631_539_blood-queen-lana-thel_1797202291.ndjson, 631_537_blood-queen-lana-thel_1797202274.ndjson, 631_531_blood-queen-lana-thel_1797202241.ndjson, 631_529_blood-queen-lana-thel_1797202225.ndjson

### 25H: 10 pulls, length p50 4:49 (max 5:00)

#### Hostile hits on the raid

Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when half the hits land within 2 yd of its edge: distance past the recorded radius.

| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |
|---|---|---|---|---|---|---|---|---|
| Shroud of Sorrow 71700 | Blood-Queen Lana'thel 37955 | 3482.4 | 0:02 | 1.9 s/2.0 s/2.1 s | 24/25 | 4,801/6,111 | 17.4/33.0 / 21.9 | - |
| Twilight Bloodbolt 71821 | Blood-Queen Lana'thel 37955 | 70.6 | 0:21 | 0.5 s/1.2 s/13.3 s | 1/4 | 11,808/12,971 | 16.7/29.4 / 7.5 | - |
| Delirious Slash 71626 | Blood-Queen Lana'thel 37955 | 70.2 | 0:10 | 3.0 s/3.0 s/7.1 s | 1/1 | 2,010/18,911 | - | - |
| Swarming Shadows 71277 | Blood-Queen Lana'thel 37955 | 46.8 | 0:34 | 1.0 s/1.0 s/25.0 s | 1/1 | 2,357/2,564 | - | - |
| Twilight Bloodbolt 71480 | Blood-Queen Lana'thel 37955 | 41.9 | 2:20 | 0.4 s/0.6 s/1.8 s | 2/9 | 13,452/16,585 | 17.0/24.9 / 2.5 | - |
| Swarming Shadows 72637 | Swarming Shadows 38163 | 16.1 | 2:04 | 0.4 s/0.6 s/42.1 s | 1/4 | 5,698/5,923 | 2.4/3.8 / 8.9 | - |
| Vampiric Bite 71729 | Blood-Queen Lana'thel 37955 | 1.0 | 0:15 | -/-/- | 1/1 | 4,612/5,392 | - | - |

#### Hostile casts

| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |
|---|---|---|---|---|
| Shroud of Sorrow 71700 | Blood-Queen Lana'thel 37955 | 144.4 | 0:02 | 1.9 s/2.0 s/2.1 s |
| Twilight Bloodbolt 71821 | Blood-Queen Lana'thel 37955 | 74.8 | 0:21 | 0.0 s/0.0 s/13.5 s |
| Twilight Bloodbolt 71480 | Blood-Queen Lana'thel 37955 | 45.2 | 2:19 | 0.0 s/0.1 s/1.4 s |
| Pact of the Darkfallen 71340 | Blood-Queen Lana'thel 37955 | 26.1 | 0:19 | 0.0 s/0.0 s/30.1 s |
| Twilight Bloodbolt 71445 | Blood-Queen Lana'thel 37955 | 18.7 | 0:21 | 10.4 s/13.0 s/27.9 s |
| Delirious Slash 71626 | Blood-Queen Lana'thel 37955 | 12.0 | 0:10 | 20.7 s/22.5 s/33.5 s |
| Swarming Shadows 72985 | Blood-Queen Lana'thel 37955 | 8.0 | 0:30 | 30.0 s/30.1 s/48.6 s |
| Swarming Shadows 71264 | Blood-Queen Lana'thel 37955 | 8.0 | 0:30 | 30.0 s/30.1 s/48.6 s |
| Bloodbolt Whirl 71902 | Blood-Queen Lana'thel 37955 | 6.0 | 2:19 | 1.9 s/2.0 s/98.6 s |
| Incite Terror 73070 | Blood-Queen Lana'thel 37955 | 2.0 | 2:09 | 102.6 s/102.6 s/102.6 s |
| Bloodbolt Whirl 71772 | Blood-Queen Lana'thel 37955 | 2.0 | 2:17 | 102.4 s/102.6 s/102.7 s |
| Blood Mirror 71510 | Blood-Queen Lana'thel 37955 | 1.0 | 0:02 | -/-/- |
| Vampiric Bite 71729 | Blood-Queen Lana'thel 37955 | 1.0 | 0:14 | -/-/- |

#### Units that appear

Waves: first sightings within 3 s. Distance from the boss at first sight.

| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |
|---|---|---|---|---|---|---|
| Swarming Shadows 38163 | 93.1 | 0:33 | 7.2 s | 6 | 40.1/57.2 | 18,129 |

#### Speeds while moving (yd/s)

| Unit | Samples | p50 | p90 | max |
|---|---|---|---|---|
| Blood-Queen Lana'thel 37955 | 1370 | 0.06 | 10.09 | 20.03 |

#### Melee on the raid

| Unit | Swings/pull | Swing p50/p90 | Interval p50 |
|---|---|---|---|
| Blood-Queen Lana'thel 37955 (boss) | 49.6 | 25,902/31,552 | 2.49 s |

Traces: 631_591_blood-queen-lana-thel_1797202570.ndjson, 631_570_blood-queen-lana-thel_1797202479.ndjson, 631_562_blood-queen-lana-thel_1797202411.ndjson, 631_548_blood-queen-lana-thel_1797202343.ndjson, 631_552_blood-queen-lana-thel_1797202359.ndjson, 631_542_blood-queen-lana-thel_1797202310.ndjson, 631_540_blood-queen-lana-thel_1797202291.ndjson, 631_533_blood-queen-lana-thel_1797202258.ndjson, 631_530_blood-queen-lana-thel_1797202241.ndjson, 631_524_blood-queen-lana-thel_1797202207.ndjson
