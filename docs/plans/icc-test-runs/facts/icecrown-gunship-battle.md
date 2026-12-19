# Icecrown Gunship Battle: fight-model facts

Generated 2026-12-19 by `tools/botobs/fightmodel.py`: `static` on
`boss_icecrown_gunship_battle.cpp` with the 2026-12-15 world DB and server
DBCs; `measure` on window 162's 30 25N and 30 25H traces (build
`8a026e2a0`, DC `446c72a`). Regenerate: `fightmodel.py static <script> --out
<file>`, `fightmodel.py measure <botobs dir> --boss icecrown-gunship-battle
--diff 1 --diff 3 --limit 30`.

## Gaps

Against [the raid doc](../../../raids/icecrown-citadel/icecrown-gunship-battle.md)
("doc"), settled from the core and window 162 (the Alliance raid: the
enemy ship is Orgrim's Hammer, its captain High Overlord Saurfang).

1. **Cleave 15284 reaches 10 yd past his target** (doc: no reach). A melee
   chain of 3: his target, then the nearest players within 10 yd of that
   target and in his front half, in its line of sight (core
   `Spell::SearchChainTargets`: melee jump radius 10 yd, `HasInArc(π)` for
   non-bouncing chains; no `spell_jump_distance` row). Window 162's extra
   victims (`cleave_geo.py` in the session scratchpad `gunship/`): 25N 52 of
   70 were board healers on the landing point, 6.0 yd from the board tank,
   9.7 yd ahead of the captain and 22° off his facing; 16 melee boarders
   near him going in or walking from the mage back to the landing point.
   25H: 59 of 102 board healers on the landing point, 42 melee boarders.
   Deaths: 25N 138 (27 of 27 pulls, first at 0:51 median), 25H 42.
2. **25N hits harder than 25H** on the Alliance raid's side: Saurfang's
   damage modifier is 90 on 25N, 72.6 on 25H (Muradin 90 and 114.7; §
   Creatures). Measured Cleave p50 25.7k against 23.2k, swing 16.5k
   against 12.6k: the same layout kills on 25N what 25H's healers survive.
3. **His swing runs 1.9 s, not 1.5 s** (doc, Defensives): the DB says
   1.5 s, but a Battle Fury stack lands every 1.9 s p50 and auto attacks
   2.2 s apart (Cleave takes a swing). The windows open about 9.5 s and
   19 s into a hold, the retreat at 38 s (32 s on heroic).
4. **The guides hold him at the edge between the ships.** Warcraft Tavern
   25: "Bring the commander close to the edge between ships, being careful
   not to fall off." Wowhead: "drag the Commander all the way to the side
   of the ship to be within range of the raid healers still standing on
   your ship." The strategy's tank spot is 6 yd in from the landing point
   toward the mage (`GunshipStands.cpp` `TankSpot`), which leaves the
   landing point in his front half and within 10 yd of his target.
5. **The near rail has deck along it** (window 162, 4 25N traces, frame
   Orgrim's Hammer at (-384.9, 1989.8) heading 17.6°): the axethrowers'
   slots run along it at transport-local y 22-28 from x -17 to 12, other
   units stood at y 24-26 up to x 26; the landing point is (12, 31), the
   tank spot (12, 25), the mage's area (15, -1). The Skybreaker (the Horde
   raid's enemy) is unmeasured: the pools are all Alliance.

## Tactic table

Guide is Warcraft Tavern 25 (WT), Wowhead (WH) or instant-carry (IC);
strategy is the doc.

| # | Tactic | Guide | Strategy | Server fact | Outcome |
|---|---|---|---|---|---|
| 1 | Where the board tank holds the captain | the edge between the ships (WT), the ship's side in range of the home healers (WH) | 6 yd in from the landing point toward the mage | gap 1 | differs: question 1 |
| 2 | Board healers | 1-2 board (WH); all but the 2 home healers (WT) | all but the 2 home healers, on the landing point | gap 1 | count same; stand follows question 1 |
| 3 | Home deck crew | 1 tank, 2 healers (WT, WH) | same | - | same |
| 4 | Boarding order | the tank first, the rest once he holds the captain (WT, WH) | the board tank at the freeze, the rest once a tank holds him or 15 s on | - | same |
| 5 | Who boards | the non-ranged (WT), all DPS (WH) | melee DPS; ranged only with no melee DPS | - | same as WT |
| 6 | Leaving | once the mage dies, the tank after everyone (WH) | same, the tank after the others or 10 s | he turns on whoever is left | same |
| 7 | Battle Fury | leave briefly or use defensives (IC) | defensives at +50% and +100%, retreat at +200% | 16 s per stack | same |
| 8 | Cannons | any DPS or healer (WT), ranged and spare healers (WH); Blast, Incinerate near full | ranged DPS, then melee; Incinerate from 90 heat | Overheat at 100 | same |
| 9 | Cannon targets | the rocketeers (WT) | mortars, then gunners, then the rest | - | same |
| 10 | Home ranged | axethrowers first (WT) | home-deck boarders first, then axethrowers, then mortars, in range | Hurl Axe killed 1 in 60 pulls | assumption 1 |
| 11 | Rocket artillery | move out (WT, WH) | dodge spots | Explosion 4 yd | same |
| 12 | Home tank | gathers the boarders (WH) | portal exit, taunts loose boarders | - | same |
| 13 | Heroism | - | at the first boarding (a tank held the captain 3 s) | - | assumption 2 |
| 14 | Personal burst | - | held all fight: the gate saves it for boss-flagged targets and the mage is not one | - | assumption 3 |

Assumptions (agreed rows the user may veto): 1. home ranged kill boarders
on our deck before the axethrowers; 2. Heroism at the first boarding; 3.
personal cooldowns stay held on the freeze mage (releasing them needs a
shared-gate change). The user vetoed 3: personal burst is used, not held
(decision 295).

Question 1, where the board tank holds the captain: answered as decision
286 (along the near rail about 15 yd from the landing point, facing the
rail). Not taken: the healers behind him about 12 yd from the tank; the
board healers staying home to heal across.

## Fact sheet: boss_icecrown_gunship_battle

Script `src/server/scripts/Northrend/IcecrownCitadel/boss_icecrown_gunship_battle.cpp`; data %TEMP%/botobs/gamedata/dbc + world DB cache %TEMP%/botobs/gamedata/worlddb (refreshed 2026-12-15T11:55:16).

### Timers

First: where it is first scheduled and when. Repeat: re-scheduled from its own case. Times are verbatim from the script.

#### npc_high_overlord_saurfang_igb

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| INTRO_H_1 | 5s (sGossipSelect) | - | - | - | 798 |
| INTRO_H_2 | 16s (sGossipSelect) | - | - | - | 799 |
| INTRO_SUMMON_SKYBREAKER | 24s + 600ms (sGossipSelect) | - | - | - | 800 |
| INTRO_H_3 | 29s + 600ms (sGossipSelect) | - | - | - | 801 |
| INTRO_H_4 | 39s + 200ms (sGossipSelect) | - | - | - | 802 |
| CLEAVE | 3s .. 6s (JustEngagedWith) | 4s .. 8s | CLEAVE 15284 (Cleave) | - | 812-1047 |
| INTRO_H_5 | 4s (DoAction) | - | - | - | 836 |
| INTRO_H_6 | 11s (DoAction) | - | - | - | 837 |
| KEEP_PLAYER_IN_COMBAT | 1ms (DoAction) | 4s | - | - | 838-985 |
| SUMMON_MAGE | Seconds(_firstMageCooldown - now) (DoAction); 1ms (DoAction); 30s .. 33s + 500ms (SetData) | - | - | - | 852-895 |
| ADDS | 12s (DoAction) | 1min | - | - | 858-1016 |
| CHECK_RIFLEMAN | 13s (DoAction) | 1500ms | - | - | 859-1031 |
| CHECK_MORTAR | 13s (DoAction) | 1500ms | - | - | 860-1042 |
| ADDS_BOARD_YELL | 6s (UpdateAI / EVENT_ADDS) | - | - | - | 1015 |

#### npc_muradin_bronzebeard_igb

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| INTRO_A_1 | 5s (sGossipSelect) | - | - | - | 1133 |
| INTRO_A_2 | 10s (sGossipSelect) | - | - | - | 1134 |
| INTRO_SUMMON_ORGRIMS_HAMMER | 28s (sGossipSelect) | - | - | - | 1135 |
| INTRO_A_3 | 33s (sGossipSelect) | - | - | - | 1136 |
| INTRO_A_4 | 39s (sGossipSelect) | - | - | - | 1137 |
| INTRO_A_5 | 45s (sGossipSelect) | - | - | - | 1138 |
| CLEAVE | 3s .. 6s (JustEngagedWith) | 4s .. 8s | CLEAVE 15284 (Cleave) | - | 1148-1386 |
| INTRO_A_6 | 5s (DoAction) | - | - | - | 1172 |
| INTRO_A_7 | 11s (DoAction) | - | - | - | 1173 |
| KEEP_PLAYER_IN_COMBAT | 1ms (DoAction) | 4s | - | - | 1174-1324 |
| SUMMON_MAGE | Seconds(_firstMageCooldown - now) (DoAction); 1ms (DoAction); 30s .. 33s + 500ms (SetData) | - | - | - | 1188-1231 |
| ADDS | 12s (DoAction) | 1min | - | - | 1194-1355 |
| CHECK_RIFLEMAN | 13s (DoAction) | 1500ms | - | - | 1195-1370 |
| CHECK_MORTAR | 13s (DoAction) | 1500ms | - | - | 1196-1381 |
| ADDS_BOARD_YELL | 6s (UpdateAI / EVENT_ADDS) | - | - | - | 1354 |

#### npc_gunship_boarding_leader

| Event | First | Repeat | Casts | Target | Lines |
|---|---|---|---|---|---|
| BLADESTORM | 13s .. 18s (JustEngagedWith) | 25s .. 30s | BLADESTORM 69652 (Bladestorm) | - | 1696-1724 |
| WOUNDING_STRIKE | 5s .. 10s (JustEngagedWith) | 7s .. 13s | WOUNDING_STRIKE 69651 (Wounding Strike) | - | 1697-1728 |

### Health checks

- npc_gunship / DamageTaken: HealthBelowPctDamaged 90 (L576)
- npc_high_overlord_saurfang_igb / DamageTaken: HealthBelowPctDamaged 65 (L901)
- npc_muradin_bronzebeard_igb / DamageTaken: HealthBelowPctDamaged 65 (L1237)
- npc_gunship_boarding_addAI / DamageTaken: HealthBelowPctDamaged 25 (L1602)

### Summons in the script

- PassengerController / SummonCreatures: if (Creature* passenger = summoner->SummonCreature(_slotInfo[i].Entry, spawnPos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 15000)) (L450)
- npc_high_overlord_saurfang_igb / UpdateAI / EVENT_ADDS: me->SummonCreature(NPC_TELEPORT_PORTAL, x, y, z, o, TEMPSUMMON_TIMED_DESPAWN, 21000); (L1003)
- npc_high_overlord_saurfang_igb / UpdateAI / EVENT_ADDS: me->SummonCreature(NPC_TELEPORT_EXIT, x, y, z, o, TEMPSUMMON_TIMED_DESPAWN, 23000); (L1012)
- npc_muradin_bronzebeard_igb / UpdateAI / EVENT_ADDS: me->SummonCreature(NPC_TELEPORT_PORTAL, x, y, z, o, TEMPSUMMON_TIMED_DESPAWN, 21000); (L1342)
- npc_muradin_bronzebeard_igb / UpdateAI / EVENT_ADDS: me->SummonCreature(NPC_TELEPORT_EXIT, x, y, z, o, TEMPSUMMON_TIMED_DESPAWN, 23000); (L1351)

### Casts outside the timers

- BattleExperienceEvent / Execute: _creature->CastSpell(_creature, ExperiencedSpells[_level], true); (L389)
- ResetEncounterEvent / Execute: _caster->CastSpell(_caster, _spellId, true); (L524)
- npc_gunship / JustDied: (*itr)->ToCreature()->CastSpell((*itr)->ToCreature(), explosionSpell, true); (L612)
- npc_gunship / JustDied: EJECT_ALL_PASSENGERS 68576 (Eject All Passengers) (L626)
- npc_gunship / JustDied: TELEPORT_PLAYERS_ON_VICTORY 72340 (Teleport Players on Victory) (L657)
- npc_gunship / JustDied: ACHIEVEMENT 72959 (Achievement) (L658)
- npc_gunship / JustDied: AWARD_REPUTATION_BOSS_KILL 73843 (Award Reputation - Boss Kill) (L659)
- npc_high_overlord_saurfang_igb / JustEngagedWith: FRIENDLY_BOSS_DAMAGE_MOD 70339 (Friendly Boss Damage Mod) (L808)
- npc_high_overlord_saurfang_igb / JustEngagedWith: BATTLE_FURY 69637 (Battle Fury) (L810)
- npc_high_overlord_saurfang_igb / DoAction: CHECK_FOR_PLAYERS 70332 (Check for Players) (L845)
- npc_high_overlord_saurfang_igb / DamageTaken: TASTE_OF_BLOOD 69634 (Taste of Blood) (L902)
- npc_high_overlord_saurfang_igb / UpdateAI: RENDING_THROW 70309 (Rending Throw) (L1062)
- npc_muradin_bronzebeard_igb / JustEngagedWith: FRIENDLY_BOSS_DAMAGE_MOD 70339 (Friendly Boss Damage Mod) (L1144)
- npc_muradin_bronzebeard_igb / JustEngagedWith: BATTLE_FURY 69637 (Battle Fury) (L1146)
- npc_muradin_bronzebeard_igb / DoAction: CHECK_FOR_PLAYERS 70332 (Check for Players) (L1181)
- npc_muradin_bronzebeard_igb / DamageTaken: TASTE_OF_BLOOD 69634 (Taste of Blood) (L1238)
- npc_muradin_bronzebeard_igb / UpdateAI: RENDING_THROW 70309 (Rending Throw) (L1401)
- npc_zafod_boombox / sGossipSelect: CREATE_ROCKET_PACK 70055 (Create Rocket Pack) (L1460)
- (file) / TriggerBurningPitch: c->CastSpell((Unit*)nullptr, spellId, false); (L1500)
- gunship_npc_AI / MovementInform: BATTLE_EXPERIENCE 71201 (Battle Experience) (L1550)
- npc_gunship_boarding_addAI / DamageTaken: DESPERATE_RESOLVE 69647 (Desperate Resolve) (L1605)
- npc_gunship_boarding_addAI / MovementInform: BATTLE_EXPERIENCE 71201 (Battle Experience) (L1614)
- npc_gunship_boarding_addAI / MovementInform: TELEPORT_TO_ENEMY_SHIP 70104 (Teleport to Enemy Ship) (L1637)
- npc_gunship_mage / MovementInform / SLOT_FREEZE_MAGE: BELOW_ZERO 69705 (Below Zero) (L1818)
- npc_gunship_mage / MovementInform / SLOT_MAGE_1/SLOT_MAGE_2: SHADOW_CHANNELING 43897 (Shadow Channeling) (L1822)
- npc_gunship_rocketeer / UpdateAI: me->CastSpell((Unit*)nullptr, spellId, true); (L1966)
- spell_igb_rocket_pack_aura / HandleRemove: ROCKET_PACK_DAMAGE 69193 (Rocket Pack) (L2004)
- spell_igb_rocket_pack_aura / HandleRemove: ROCKET_BURST 69192 (Rocket Burst) (L2005)
- spell_igb_check_for_players / TeleportPlayer: GUNSHIP_FALL_TELEPORT 67335 (Gunship Fall Teleport) (L2105)
- spell_igb_periodic_trigger_with_power_cost_aura / HandlePeriodicTick: GetTarget()->CastSpell(GetTarget(), GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, TriggerCastFlags(TRIGGERED_FULL_MASK & ~TRIGGERED_IGNORE_POWER_... (L2245)
- spell_igb_cannon_blast / CalculatePower: OVERHEAT 69487 (Overheat) (L2334)
- spell_igb_incinerating_blast / CalculateDamage: GetCaster()->CastSpell(targets, si, &values, TRIGGERED_FULL_MASK); (L2383)
- spell_igb_burning_pitch_selector / HandleDummy: GetCaster()->CastSpell(GetHitUnit(), uint32(GetEffectValue()), TRIGGERED_NONE); (L2436)
- spell_igb_burning_pitch / HandleDummy: 8000 (Area Burn) (L2458)
- spell_igb_burning_pitch / HandleDummy: BURNING_PITCH 69660 (Burning Pitch) (L2459)
- spell_igb_rocket_artillery / HandleScript: GetCaster()->CastSpell(x, y, z, uint32(GetEffectValue()), TRIGGERED_NONE); (L2511)
- spell_igb_rocket_artillery_explosion / DamageGunship: BURNING_PITCH_DAMAGE_A 70383 (Burning Pitch), BURNING_PITCH_DAMAGE_H 70374 (Burning Pitch), 5000 ([PH] Teleport to Undercity) (L2533)
- spell_igb_below_zero / RemovePassengers: EJECT_ALL_PASSENGERS 68576 (Eject All Passengers) (L2559)

### Room and boundary

- npc_high_overlord_saurfang_igb / CanAIAttack: return target->GetTransport() == me->GetTransport() && target->GetPositionY() < (_instance->GetData(DATA_TEAMID_IN_INSTANCE) == TEAM_HORDE ? 2431.0... (L1088)
- npc_muradin_bronzebeard_igb / CanAIAttack: return target->GetTransport() == me->GetTransport() && target->GetPositionY() > (_instance->GetData(DATA_TEAMID_IN_INSTANCE) == TEAM_ALLIANCE ? 204... (L1427)
- npc_igb_ship_crew / CanAIAttack: return _instance->GetBossState(DATA_ICECROWN_GUNSHIP_BATTLE) == IN_PROGRESS && target->GetTransport() == me->GetTransport() && target->GetPositionZ... (L1482)
- npc_gunship_boarding_addAI / CanAIAttack: return Instance->GetBossState(DATA_ICECROWN_GUNSHIP_BATTLE) == IN_PROGRESS && target->GetTransport() && target->GetTransport() != me->GetTransport(... (L1664)

### Unit states set in the script (aura states, immunities, flags)

- PassengerController / SummonCreatures: passenger->ApplySpellImmune(0, IMMUNITY_ID, 49576, true); // death grip (L454)
- npc_gunship_mage / MovementInform: me->SetControlled(true, UNIT_STATE_ROOT); (L1828)
- npc_gunship_gunner / MovementInform: me->SetControlled(true, UNIT_STATE_ROOT); (L1876)
- npc_gunship_rocketeer / MovementInform: me->SetControlled(true, UNIT_STATE_ROOT); (L1947)

### Delayed events (no cast to observe)

- BattleExperienceEvent / Execute: _creature->m_Events.AddEventAtOffset(this, nextExperienceEventTime); [if (_level < (_creature->GetMap()->IsHeroic() ? 4 : 3))] (L393)
- npc_gunship / JustDied: me->m_Events.AddEventAtOffset(new ResetEncounterEvent(me, teleportSpellId, _instance->GetGuidData(DATA_ENEMY_GUNSHIP)), 8s); (L680)
- gunship_npc_AI / MovementInform: me->m_Events.AddEventAtOffset(new BattleExperienceEvent(me), BattleExperienceEvent::ExperiencedTimes[0]); (L1549)
- npc_gunship_boarding_addAI / SetData: me->m_Events.AddEventAtOffset(new DelayedMovementEvent(me, Slot->TargetPosition), Milliseconds(3000 * (Index - SLOT_MARINE_1))); (L1584)
- npc_gunship_boarding_addAI / MovementInform: me->m_Events.AddEventAtOffset(new BattleExperienceEvent(me), BattleExperienceEvent::ExperiencedTimes[0]); (L1613)

### Spells

Script spells first, then the spells they trigger, link or force. Radii are DBC values: the real grab runs wider by both units' object size. Cones are the full arc, centred on the caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, and a front cone also hits anyone inside the caster's boundary radius. `core` lines are every mention of the id under src/server/game (corrections, special cases).

#### ACHIEVEMENT 72959 Achievement
- school physical, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:ALLOW_WHILE_STEALTHED, 1:NO_REFLECTION, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 2:ALLOW_WHILE_INVISIBLE, 2:ALLOW_WHILE_NOT_SHAPESHIFTED, 3:ONLY_ON_PLAYER, 5:ALLOW_WHILE_STUNNED, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 5:AI_DOESNT_FACE_TARGET, 5:IGNORE_TARGET_REQUIREMENTS, 6:ALLOW_WHILE_RIDING_VEHICLE, 6:CAN_TARGET_UNTARGETABLE
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Achievement - target players)

#### ADDS_BERSERK 72525 Berserk
- school physical, cast 0 ms, duration until removed
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 240, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MELEE_SLOW, value 160, tgt UNIT_CASTER
  - e3 APPLY_AURA, MOD_SCALE, value 150, tgt UNIT_CASTER

#### AWARD_REPUTATION_BOSS_KILL 73843 Award Reputation - Boss Kill
Ids: 10N 73843, 25N 73844, 10H 73845, 25H 73846
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_AURA_ICON, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 REPUTATION, value 10N 250 / 25N 250 / 10H 500 / 25H 500, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, misc 1156
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Valithria Dreamwalker - Award Reputation)
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Award Reputation - Boss Kill - target players)
- core src/server/game/Spells/SpellInfoCorrections.cpp:2854 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].RadiusEntry = sSpellRadiusStore.LookupEntry(EFFECT_RADIUS_50000_YARDS);`

#### BATTLE_EXPERIENCE 71201 Battle Experience
- school physical, cast 0 ms, duration until removed, proc mask 0x11154 chance 100 charges 0
- attributes 0:DO_NOT_LOG, 3:CAN_PROC_FROM_PROCS
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_CASTER, misc 127
- script spell_igb_battle_experience_check

#### BATTLE_FURY 69637 Battle Fury
- school physical, cast 0 ms, proc mask 0x14 chance 100 charges 0
- attributes 0:PASSIVE, 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PROC_TRIGGER_SPELL, tgt UNIT_CASTER, triggers 69638, misc 127

#### BELOW_ZERO 69705 Below Zero
- school shadow, cast 500 ms, duration 900 s, range 50000 yd
- attributes 1:IS_CHANNELED, 1:TRACK_TARGET_IN_CHANNEL, 2:IGNORE_LINE_OF_SIGHT, 6:CAN_TARGET_UNTARGETABLE
  - e1 APPLY_AURA, MOD_STUN, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd
- script spell_igb_below_zero
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 36839 0 (Below Zero - target Horde Gunship Cannon)
- conditions implicit target effect mask 1, else group 1: OBJECT_ENTRY_GUID 3 36838 0 (Below Zero - target Alliance Gunship Cannon)
- core src/server/game/Spells/SpellInfoCorrections.cpp:2866 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx3 |= SPELL_ATTR3_ALWAYS_HIT;`

#### BLADESTORM 69652 Bladestorm
- school physical, cast 0 ms, duration 6 s
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH, 1:NO_SKILL_INCREASE, 3:REQUIRES_MAIN_HAND_WEAPON, 5:EXTRA_INITIAL_PERIOD
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1 s, triggers 69653
  - e2 APPLY_AURA, MECHANIC_IMMUNITY_MASK, tgt UNIT_CASTER, misc 1733
  - e3 APPLY_AURA, ALLOW_ONLY_ABILITY, tgt UNIT_CASTER

#### BURNING_PITCH 69660 Burning Pitch
- school fire, cast 0 ms, duration 3 s
- attributes 2:IGNORE_LINE_OF_SIGHT, 4:NO_CAST_LOG, 4:DO_NOT_LOG_CASTER
  - e1 PERSISTENT_AREA_AURA, PERIODIC_DAMAGE, value 2500, tgt DEST_CASTER_RANDOM/UNIT_DEST_AREA_ENEMY, r 5 yd, every 1 s
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 37547 0 (Burning Pitch - target Gunship Hull)

#### BURNING_PITCH_A 70403 Burning Pitch
- school fire, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, value 71335, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd
- script spell_igb_burning_pitch_selector
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 37547 0 (Burning Pitch - target Gunship Hull)

#### BURNING_PITCH_DAMAGE_A 70383 Burning Pitch
- school fire, cast 0 ms, range 50000 yd
- attributes 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 2:CANT_CRIT, 3:NO_AVOIDANCE, 3:ALWAYS_HIT, 3:IGNORE_CASTER_MODIFIERS, 4:NO_CAST_LOG, 4:IGNORE_DAMAGE_TAKEN_MODIFIERS, 5:NO_PARTIAL_RESISTS, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 SCHOOL_DAMAGE, value 17250, tgt UNIT_NEARBY_ENTRY
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 37215 0 (Burning Pitch - target Orgrim's Hammer)

#### BURNING_PITCH_DAMAGE_H 70374 Burning Pitch
- school fire, cast 0 ms, range 50000 yd
- attributes 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 2:CANT_CRIT, 3:NO_AVOIDANCE, 3:ALWAYS_HIT, 3:IGNORE_CASTER_MODIFIERS, 4:NO_CAST_LOG, 4:IGNORE_DAMAGE_TAKEN_MODIFIERS, 5:NO_PARTIAL_RESISTS, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 SCHOOL_DAMAGE, value 17250, tgt UNIT_NEARBY_ENTRY
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 37540 0 (Burning Pitch - target The Skybreaker)

#### BURNING_PITCH_H 70397 Burning Pitch
- school fire, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT
  - e1 DUMMY, value 71339, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd
- script spell_igb_burning_pitch_selector
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 37547 0 (Burning Pitch - target Gunship Hull)

#### CHECK_FOR_PLAYERS 70332 Check for Players
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 5 s, triggers 70331

#### CLEAVE 15284 Cleave
- school physical, cast 0 ms, range 5 yd
- attributes 0:ON_NEXT_SWING_NO_DAMAGE, 0:IS_ABILITY, 0:DO_NOT_SHEATH, 5:MELEE_CHAIN_TARGETING, 5:TREAT_AS_AREA_EFFECT
  - e1 WEAPON_PERCENT_DAMAGE, value 110, tgt UNIT_TARGET_ENEMY, chain 3

#### CREATE_ROCKET_PACK 70055 Create Rocket Pack
- school physical, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 2:IGNORE_LINE_OF_SIGHT
- spell_dbc row replaces the DBC
- core src/server/game/Spells/SpellInfoCorrections.cpp:3956 SpellMgr::LoadSpellInfoCorrections: `spellInfo->ProcChance = 101; spellInfo->Effects[EFFECT_1].Effect = 24; spellInfo->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(25); spellInfo->Effects[EFFECT_1].ItemType = 49278;`

#### DESPERATE_RESOLVE 69647 Desperate Resolve
Ids: 10N 69647, 25N 72536, 10H 72537, 25H 72538
- school physical, cast 0 ms, duration 30 s
  - e1 APPLY_AURA, MOD_RESISTANCE_PCT, value 10N 60 / 25N 60 / 10H 120 / 25H 120, tgt UNIT_CASTER, misc 1
  - e2 APPLY_AURA, MOD_MELEE_HASTE, value 60, tgt UNIT_CASTER

#### EJECT_ALL_PASSENGERS 68576 Eject All Passengers
- school physical, cast 0 ms
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 5:ALLOW_WHILE_STUNNED
  - e1 DUMMY, tgt UNIT_CASTER
- script spell_gen_eject_all_passengers

#### ELITE 71195 Elite
- school physical, cast 0 ms, duration until removed
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 120, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MELEE_SLOW, value 80, tgt UNIT_CASTER
  - e3 APPLY_AURA, MOD_SCALE, value 75, tgt UNIT_CASTER

#### EXPERIENCED 71188 Experienced
- school physical, cast 0 ms, duration until removed
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 30, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MELEE_SLOW, value 20, tgt UNIT_CASTER
  - e3 APPLY_AURA, MOD_SCALE, value 25, tgt UNIT_CASTER

#### EXPLOSION_VICTORY 72137 Explosion
- school fire, cast 0 ms, duration 18 s
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 250 ms, triggers 70444
- script spell_igb_explosion_main_aura

#### EXPLOSION_WIPE 72134 Explosion
- school fire, cast 0 ms, duration 8 s
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 250 ms, triggers 70443
- script spell_igb_explosion_main_aura

#### FRIENDLY_BOSS_DAMAGE_MOD 70339 Friendly Boss Damage Mod
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value -95, tgt UNIT_CASTER, misc 127

#### GUNSHIP_FALL_TELEPORT 67335 Gunship Fall Teleport
- school physical, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 6:CAN_ASSIST_IMMUNE_PC, 6:CAN_TARGET_UNTARGETABLE
  - e1 TELEPORT_UNITS, tgt UNIT_CASTER/DEST_NEARBY_ENTRY
- script spell_igb_gunship_fall_teleport
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 37540 0 (Gunship Fall Teleport - target The Skybreaker)
- conditions implicit target effect mask 1, else group 1: OBJECT_ENTRY_GUID 3 37215 0 (Gunship Fall Teleport - target Orgrim's Hammer)

#### HURL_AXE 70161 Hurl Axe
Ids: 10N 70161, 25N 72539, 10H 72540, 25H 72541
- school physical, cast 2 s, range 50000 yd, speed 24 yd/s
- attributes 0:DO_NOT_SHEATH, 2:IGNORE_LINE_OF_SIGHT
  - e1 SCHOOL_DAMAGE, value 10N 3800..4200 / 25N 3800..4200 / 10H 5700..6300 / 25H 5700..6300, tgt UNIT_TARGET_ENEMY

#### LOCK_PLAYERS_AND_TAP_CHEST 72347 Lock Players and Tap Chest
- school physical, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:NO_ACTIVE_DEFENSE, 0:ALLOW_CAST_WHILE_DEAD, 0:ALLOW_WHILE_MOUNTED, 0:ALLOW_WHILE_SITTING, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:ALLOW_WHILE_STEALTHED, 1:NO_REFLECTION, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 2:ALLOW_WHILE_INVISIBLE, 3:SUPPRESS_TARGET_PROCS, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 5:IGNORE_AREA_EFFECT_PVP_CHECK, 5:ALLOW_WHILE_FLEEING, 5:ALLOW_WHILE_CONFUSED, 6:CAN_ASSIST_IMMUNE_PC, 6:ALLOW_ON_CHARMED_TARGETS, 6:ALLOW_WHILE_RIDING_VEHICLE, 6:IGNORE_PHASE_SHIFT, 6:TAPS_IMMEDIATELY, 6:CAN_TARGET_UNTARGETABLE, 6:IGNORE_CASTER_DAMAGE_MODIFIERS, 7:NO_ATTACK_MISS
  - e1 SCHOOL_DAMAGE, value 10, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd
- spell_custom_attr NEGATIVE_EFF0
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 38569 0 (Lock Players and Tap Chest - target Martyr Stalker (IGB/Saurfang))
- core src/server/game/Spells/SpellInfoCorrections.cpp:2848 SpellMgr::LoadSpellInfoCorrections: `spellInfo->AttributesEx3 &= ~SPELL_ATTR3_SUPPRESS_TARGET_PROCS;`

#### ON_ORGRIMS_HAMMER_DECK 70121 On Orgrim's Hammer Deck
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_THREAT, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:SUPPRESS_TARGET_PROCS, 3:ALLOW_AURA_WHILE_DEAD, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AREA_AURA_FRIEND, DUMMY, tgt UNIT_CASTER, r 50 yd
- script spell_igb_on_gunship_deck_aura

#### ON_SKYBREAKER_DECK 70120 On Skybreaker Deck
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_THREAT, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:SUPPRESS_TARGET_PROCS, 3:ALLOW_AURA_WHILE_DEAD, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 APPLY_AREA_AURA_FRIEND, DUMMY, tgt UNIT_CASTER, r 50 yd
- script spell_igb_on_gunship_deck_aura

#### OVERHEAT 69487 Overheat
- school physical, cast 0 ms, duration 2.5 s
- attributes 0:DO_NOT_LOG
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 250 ms, triggers 69488
- script spell_igb_overheat_aura, spell_igb_periodic_trigger_with_power_cost_aura

#### RENDING_THROW 70309 Rending Throw
- school physical, cast 0 ms, duration 18 s, range 50000 yd, speed 50 yd/s, stacks 99
- attributes 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH, 0:NO_ACTIVE_DEFENSE, 1:INITIATE_COMBAT, 2:IGNORE_LINE_OF_SIGHT, 3:REQUIRES_MAIN_HAND_WEAPON, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 SCHOOL_DAMAGE, value 3010..3990, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, PERIODIC_DAMAGE, value 2000, tgt UNIT_TARGET_ENEMY, every 3 s

#### ROCKET_ARTILLERY_A 70609 Rocket Artillery
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCRIPT_EFFECT, value 69679, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd
- script spell_igb_rocket_artillery

#### ROCKET_ARTILLERY_H 69678 Rocket Artillery
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCRIPT_EFFECT, value 69679, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 50000 yd
- script spell_igb_rocket_artillery

#### ROCKET_BURST 69192 Rocket Burst
- school physical, cast 0 ms, duration 12 s
- attributes 3:IGNORE_CASTER_MODIFIERS, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 APPLY_AURA, MELEE_SLOW, value -20, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 8 yd

#### ROCKET_PACK_DAMAGE 69193 Rocket Pack
- school fire, cast 0 ms
- attributes 3:IGNORE_CASTER_MODIFIERS, 6:IGNORE_CASTER_DAMAGE_MODIFIERS
  - e1 SCHOOL_DAMAGE, value 1000, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY, r 8 yd

#### ROCKET_PACK_USEABLE 70348 Rocket Pack Useable
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_THREAT, 1:NO_AURA_ICON, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:SUPPRESS_TARGET_PROCS, 3:ALLOW_AURA_WHILE_DEAD, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS, 5:IGNORE_TARGET_REQUIREMENTS, 6:CAN_ASSIST_IMMUNE_PC, 6:ALLOW_WHILE_RIDING_VEHICLE, 6:CAN_TARGET_UNTARGETABLE
  - e1 APPLY_AREA_AURA_FRIEND, DUMMY, tgt UNIT_CASTER, r 200 yd
- script spell_igb_rocket_pack_useable_aura

#### SHADOW_CHANNELING 43897 Shadow Channeling
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:ALLOW_WHILE_SITTING, 0:NOT_IN_COMBAT_ONLY_PEACEFUL, 1:IS_CHANNELED, 1:IS_SELF_CHANNELED, 1:NO_AURA_ICON, 3:DO_NOT_DISPLAY_RANGE, 4:DO_NOT_LOG_CASTER, 5:DO_NOT_DISPLAY_DURATION
  - e1 APPLY_AURA, DUMMY, tgt UNIT_CASTER

#### SHOOT 70162 Shoot
Ids: 10N 70162, 25N 72566, 10H 72567, 25H 72568
- school physical, cast 2 s, range 50000 yd, speed 40 yd/s
- attributes 0:USES_RANGED_SLOT, 0:DO_NOT_SHEATH, 0:TRACK_TARGET_IN_CAST_PLAYER_ONLY, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER
  - e1 SCHOOL_DAMAGE, value 10N 3800..4200 / 25N 3800..4200 / 10H 5700..6300 / 25H 5700..6300, tgt UNIT_TARGET_ENEMY

#### TASTE_OF_BLOOD 69634 Taste of Blood
- school physical, cast 0 ms, duration 10 s, range 5 yd
- attributes 0:IS_ABILITY
  - e1 APPLY_AURA, OBS_MOD_HEALTH, value 5, tgt UNIT_CASTER, every 2 s
  - e2 APPLY_AURA, MOD_DAMAGE_PERCENT_TAKEN, value -50, tgt UNIT_CASTER, misc 127

#### TELEPORT_PLAYERS_ON_RESET_A 70446 Teleport Players on Reset
- school arcane, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 DUMMY, tgt DEST_CASTER
  - e2 TELEPORT_UNITS, value 1, tgt UNIT_DEST_AREA_ENTRY/DEST_DB, r 50000 yd
- conditions implicit target effect mask 2, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Teleport Players on Reset - target players)

#### TELEPORT_PLAYERS_ON_RESET_H 71284 Teleport Players on Reset
- school arcane, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 DUMMY, tgt DEST_CASTER
  - e2 TELEPORT_UNITS, value 1, tgt UNIT_DEST_AREA_ENTRY/DEST_DB, r 50000 yd
- conditions implicit target effect mask 2, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Teleport Players on Reset - target players)

#### TELEPORT_PLAYERS_ON_VICTORY 72340 Teleport Players on Victory
- school arcane, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:ALLOW_DEAD_TARGET, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 DUMMY, tgt DEST_CASTER
  - e2 TELEPORT_UNITS, value 1, tgt UNIT_DEST_AREA_ENTRY/DEST_DB, r 50000 yd
- script spell_igb_teleport_players_on_victory
- conditions implicit target effect mask 2, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Teleport Players on Reset - target players)

#### TELEPORT_TO_ENEMY_SHIP 70104 Teleport to Enemy Ship
- school arcane, cast 0 ms, range 50000 yd
- attributes 0:DO_NOT_DISPLAY, 0:DO_NOT_LOG, 0:ALLOW_CAST_WHILE_DEAD, 0:NO_IMMUNITIES, 1:NO_REDIRECTION, 1:NO_REFLECTION, 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT, 3:IGNORE_CASTER_AND_TARGET_RESTRICTIONS
  - e1 TELEPORT_UNITS, value 1, tgt UNIT_CASTER/DEST_NEARBY_ENTRY
- script spell_igb_teleport_to_enemy_ship
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 37488 0 (Teleport to Enemy Ship - target Teleport Exit)

#### VETERAN 71193 Veteran
- school physical, cast 0 ms, duration until removed
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 60, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MELEE_SLOW, value 40, tgt UNIT_CASTER
  - e3 APPLY_AURA, MOD_SCALE, value 50, tgt UNIT_CASTER

#### WOUNDING_STRIKE 69651 Wounding Strike
Ids: 10N 69651, 25N 72569, 10H 72570, 25H 72571
- school physical, cast 0 ms, duration 10 s, range 5 yd
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH
  - e1 WEAPON_PERCENT_DAMAGE, value 200, tgt UNIT_TARGET_ENEMY
  - e2 APPLY_AURA, MOD_HEALING_PCT, value 10N -25 / 25N -25 / 10H -40 / 25H -40, tgt UNIT_TARGET_ENEMY, misc 127

#### 8000 Area Burn
- school fire, cast 3 s, duration 10 s, range 30 yd
- attributes 0:NOT_SHAPESHIFTED, 1:NO_REDIRECTION, 1:NO_REFLECTION, 1:NO_AURA_ICON
  - e1 SCHOOL_DAMAGE, value 19..21, tgt UNIT_DEST_AREA_ENEMY, r 5 yd
  - e2 PERSISTENT_AREA_AURA, PERIODIC_DAMAGE, value 35, tgt UNIT_DEST_AREA_ENEMY, r 5 yd, every 3 s
- core src/server/game/AI/CreatureAI.cpp:486 CreatureAI::VisualizeBoundary: `static constexpr uint32 BOUNDARY_MAX_SPAWNS = 8000;`
- core src/server/game/Entities/Pet/Pet.cpp:1495 Pet::GetCurrentFoodBenefitLevel: `return 8000;`
- core src/server/game/Handlers/MailHandler.cpp:780 WorldSession::SendMailList: `data << body; // message? max 8000`
- core src/server/game/Movement/MovementGenerators/RandomMovementGenerator.cpp:241 _setRandomLocation: `_nextMoveTime.Reset(urand(4000, 8000));`
- core src/server/game/Spells/SpellInfoCorrections.cpp:2567 SpellMgr::LoadSpellInfoCorrections: `spellInfo->Effects[EFFECT_0].Amplitude = 8000;`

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

#### 69399 Cannon Blast
From creature 36838 template spell.
- school physical, cast 0 ms, speed 10 yd/s
- attributes 0:DO_NOT_LOG, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT
  - e1 TRIGGER_MISSILE, tgt DEST_TRAJ, r 5 yd, triggers 69400
  - e2 ENERGIZE, value 6..10, tgt UNIT_CASTER, misc 3
- script spell_igb_cannon_blast

#### 70174 Incinerating Blast
From creature 36838 template spell.
- school fire, cast 0 ms, speed 10 yd/s
- attributes 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT
  - e1 TRIGGER_MISSILE, tgt DEST_TRAJ, r 5 yd, triggers 70175
- script spell_igb_incinerating_blast

#### 69470 Heat Drain
From creature 36838 permanent aura (creature_template_addon).
- school physical, cast 0 ms, duration until removed
- attributes 0:DO_NOT_LOG, 1:NO_AURA_ICON
  - e1 APPLY_AURA, PERIODIC_TRIGGER_SPELL, tgt UNIT_CASTER, every 1 s, triggers 69471
  - e2 APPLY_AURA, MOD_POWER_REGEN_PERCENT, value -100, tgt UNIT_CASTER, misc 3
- script spell_igb_periodic_trigger_with_power_cost_aura

#### 70172 Cannon Blast
From creature 36839 template spell.
- school physical, cast 0 ms, speed 10 yd/s
- attributes 0:DO_NOT_LOG, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT
  - e1 TRIGGER_MISSILE, tgt DEST_TRAJ, r 5 yd, triggers 70173
  - e2 ENERGIZE, value 6..10, tgt UNIT_CASTER, misc 3
- script spell_igb_cannon_blast

#### 69401 Incinerating Blast
From creature 36839 template spell.
- school fire, cast 0 ms, speed 10 yd/s
- attributes 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT
  - e1 TRIGGER_MISSILE, tgt DEST_TRAJ, r 5 yd, triggers 69402
- script spell_igb_incinerating_blast

#### 69638 Battle Fury
From 69637 effect 1 trigger.
Ids: 10N 69638, 25N 72306, 10H 72307, 25H 72308
- school physical, cast 0 ms, duration 16 s, stacks 99
  - e1 APPLY_AURA, MOD_DAMAGE_PERCENT_DONE, value 10N 10 / 25N 10 / 10H 12 / 25H 12, tgt UNIT_CASTER, misc 127
  - e2 APPLY_AURA, MOD_SCALE, value 1, tgt UNIT_CASTER

#### 69653 Bladestorm
From 69652 effect 1 trigger.
- school physical, cast 0 ms
- attributes 0:IS_ABILITY, 0:NOT_SHAPESHIFTED, 0:DO_NOT_SHEATH, 1:NO_SKILL_INCREASE, 3:NOT_A_PROC, 3:REQUIRES_MAIN_HAND_WEAPON, 3:SUPPRESS_CASTER_PROCS, 4:ALLOW_CAST_WHILE_CASTING, 5:TREAT_AS_AREA_EFFECT
  - e1 WEAPON_PERCENT_DAMAGE, value 50, tgt SRC_CASTER/UNIT_SRC_AREA_ENEMY

#### 70331 Check for Players
From 70332 effect 1 trigger.
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG, 0:NO_IMMUNITIES, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:SUPPRESS_TARGET_PROCS, 3:ALWAYS_HIT, 4:ALLOW_CAST_WHILE_CASTING, 5:ALLOW_WHILE_STUNNED, 6:CAN_TARGET_UNTARGETABLE
  - e1 DUMMY, tgt SRC_CASTER/UNIT_SRC_AREA_ENTRY, r 50000 yd
- script spell_igb_check_for_players

#### 70444 Explosion
From 72137 effect 1 trigger.
- school fire, cast 0 ms, range 50000 yd
- attributes 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ALWAYS_HIT, 4:NO_CAST_LOG, 4:DO_NOT_LOG_CASTER
  - e1 SCHOOL_DAMAGE, value 2625..4375, tgt DEST_CASTER/UNIT_DEST_AREA_ENTRY, r 12 yd
- script spell_igb_explosion
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 37116 0 (Explosion - target Skybreaker Sorcerer)
- conditions implicit target effect mask 1, else group 1: OBJECT_ENTRY_GUID 3 36969 0 (Explosion - target Skybreaker Rifleman)
- conditions implicit target effect mask 1, else group 2: OBJECT_ENTRY_GUID 3 36978 0 (Explosion - target Skybreaker Mortar Soldier)
- conditions implicit target effect mask 1, else group 3: OBJECT_ENTRY_GUID 3 37117 0 (Explosion - target Kor'kron Battle-Mage)
- conditions implicit target effect mask 1, else group 4: OBJECT_ENTRY_GUID 3 36968 0 (Explosion - target Kor'kron Axethrower)
- conditions implicit target effect mask 1, else group 5: OBJECT_ENTRY_GUID 3 36982 0 (Explosion - target Kor'kron Rocketeer)

#### 70443 Explosion
From 72134 effect 1 trigger.
- school fire, cast 0 ms, range 50000 yd
- attributes 0:NO_IMMUNITIES, 1:NO_THREAT, 2:IGNORE_LINE_OF_SIGHT, 3:ONLY_ON_PLAYER, 3:ALWAYS_HIT, 4:DO_NOT_LOG_CASTER
  - e1 SCHOOL_DAMAGE, value 7500..12500, tgt DEST_CASTER/UNIT_DEST_AREA_ENTRY, r 50000 yd
- script spell_igb_explosion
- conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 4 0 0 (Explosion - target players)

#### 69488 Overheat
From 69487 effect 1 trigger.
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG
  - e1 DUMMY, tgt UNIT_CASTER

#### 69400 Cannon Blast
From 69399 effect 1 trigger.
- school physical, cast 0 ms, range 150 yd
- attributes 2:IGNORE_LINE_OF_SIGHT, 2:CANT_CRIT, 3:ALWAYS_HIT, 5:NOT_ON_PLAYER, 5:NOT_ON_PLAYER_CONTROLLED_NPC
  - e1 SCHOOL_DAMAGE, value 1500, tgt DEST_DEST/UNIT_DEST_AREA_ENEMY, r 8 yd
  - e2 SCHOOL_DAMAGE, value 1500, tgt DEST_DEST/UNIT_DEST_AREA_ENTRY, r 200 yd
- conditions implicit target effect mask 2, else group 0: OBJECT_ENTRY_GUID 3 37215 0 (Cannon Blast - target Orgrim's Hammer)

#### 70175 Incinerating Blast
From 70174 effect 1 trigger.
- school fire, cast 0 ms, range 150 yd
- attributes 2:IGNORE_LINE_OF_SIGHT, 2:CANT_CRIT, 3:ALWAYS_HIT, 5:NOT_ON_PLAYER, 5:NOT_ON_PLAYER_CONTROLLED_NPC
  - e1 SCHOOL_DAMAGE, value 1000, tgt DEST_DEST/UNIT_DEST_AREA_ENEMY, r 8 yd
  - e2 SCHOOL_DAMAGE, value 1000, tgt DEST_DEST/UNIT_DEST_AREA_ENTRY, r 200 yd
  - e3 SCRIPT_EFFECT, tgt UNIT_CASTER
- conditions implicit target effect mask 2, else group 0: OBJECT_ENTRY_GUID 3 37215 0 (Incinerating Blast - target Orgrim's Hammer)

#### 69471 Heat Drain
From 69470 effect 1 trigger.
- school physical, cast 0 ms
- attributes 0:DO_NOT_LOG
  - e1 DUMMY, tgt UNIT_CASTER

#### 70173 Cannon Blast
From 70172 effect 1 trigger.
- school physical, cast 0 ms, range 150 yd
- attributes 2:IGNORE_LINE_OF_SIGHT, 2:CANT_CRIT, 3:ALWAYS_HIT, 5:NOT_ON_PLAYER, 5:NOT_ON_PLAYER_CONTROLLED_NPC
  - e1 SCHOOL_DAMAGE, value 1500, tgt DEST_DEST/UNIT_DEST_AREA_ENEMY, r 8 yd
  - e2 SCHOOL_DAMAGE, value 1500, tgt DEST_DEST/UNIT_DEST_AREA_ENTRY, r 200 yd
- conditions implicit target effect mask 2, else group 0: OBJECT_ENTRY_GUID 3 37540 0 (Cannon Blast - target The Skybreaker)

#### 69402 Incinerating Blast
From 69401 effect 1 trigger.
- school fire, cast 0 ms, range 150 yd
- attributes 2:IGNORE_LINE_OF_SIGHT, 2:CANT_CRIT, 3:ALWAYS_HIT, 5:NOT_ON_PLAYER, 5:NOT_ON_PLAYER_CONTROLLED_NPC
  - e1 SCHOOL_DAMAGE, value 1000, tgt DEST_DEST/UNIT_DEST_AREA_ENEMY, r 8 yd
  - e2 SCHOOL_DAMAGE, value 1000, tgt DEST_DEST/UNIT_DEST_AREA_ENTRY, r 200 yd
  - e3 SCRIPT_EFFECT, tgt UNIT_CASTER
- conditions implicit target effect mask 2, else group 0: OBJECT_ENTRY_GUID 3 37540 0 (Incinerating Blast - target The Skybreaker)

### Creatures

Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the `Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).

| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |
|---|---|---|---|---|---|---|---|---|---|---|
| 36838 | Alliance Gunship Cannon | 10N | 350,000 | 2.50 | 7.00 | 2 s | 1 | DISABLE_MOVE | Ground 1, Swim 1 | - |
| 36839 | Horde Gunship Cannon | 10N | 350,000 | 2.50 | 7.00 | 2 s | 1 | DISABLE_MOVE | Ground 1, Swim 1 | - |
| 36939 | High Overlord Saurfang | 10N | 2,440,375 | 2.50 | 12.00 | 1.5 s | 47 | - | Ground 1, Swim 1 | npc_high_overlord_saurfang_igb |
| 38156 | High Overlord Saurfang | 25N | 4,880,750 | 2.50 | 12.00 | 1.5 s | 90 | - | Ground 1, Swim 1 | - |
| 38637 | High Overlord Saurfang | 10H | 4,880,750 | 2.50 | 12.00 | 1.5 s | 114.7 | - | Ground 1, Swim 1 | - |
| 38638 | High Overlord Saurfang | 25H | 6,972,500 | 2.50 | 12.00 | 1.5 s | 72.6 | - | Ground 1, Swim 1 | - |
| 36948 | Muradin Bronzebeard | 10N | 2,440,375 | 2.50 | 12.00 | 1.5 s | 47 | - | Ground 1, Swim 1 | npc_muradin_bronzebeard_igb |
| 38157 | Muradin Bronzebeard | 25N | 4,880,750 | 2.50 | 12.00 | 1.5 s | 90 | - | Ground 1, Swim 1 | - |
| 38639 | Muradin Bronzebeard | 10H | 4,880,750 | 2.50 | 12.00 | 1.5 s | 72.6 | - | Ground 1, Swim 1 | - |
| 38640 | Muradin Bronzebeard | 25H | 6,972,500 | 2.50 | 12.00 | 1.5 s | 114.7 | - | Ground 1, Swim 1 | - |
| 36950 | Skybreaker Marine | 10N | 107,848 | 2.50 | 10.00 | 2 s | 20 | - | Ground 1, Swim 1 | npc_gunship_boarding_add |
| 38406 | Skybreaker Marine | 25N | 215,696 | 2.50 | 10.00 | 2 s | 20 | - | Ground 1, Swim 1 | - |
| 38685 | Skybreaker Marine | 10H | 150,988 | 2.50 | 10.00 | 2 s | 20 | - | Ground 1, Swim 1 | - |
| 38686 | Skybreaker Marine | 25H | 301,975 | 2.50 | 10.00 | 2 s | 20 | - | Ground 1, Swim 1 | - |
| 36957 | Kor'kron Reaver | 10N | 107,848 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | npc_gunship_boarding_add |
| 38404 | Kor'kron Reaver | 25N | 215,696 | 2.50 | 10.00 | 2 s | 13 | - | Ground 1, Swim 1 | - |
| 38679 | Kor'kron Reaver | 10H | 150,988 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 38680 | Kor'kron Reaver | 25H | 301,975 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 36960 | Kor'kron Sergeant | 10N | 269,620 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | npc_gunship_boarding_leader |
| 38262 | Kor'kron Sergeant | 25N | 539,240 | 2.50 | 10.00 | 2 s | 13 | - | Ground 1, Swim 1 | - |
| 38683 | Kor'kron Sergeant | 10H | 377,468 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 38684 | Kor'kron Sergeant | 25H | 754,936 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 36961 | Skybreaker Sergeant | 10N | 269,620 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | npc_gunship_boarding_leader |
| 38261 | Skybreaker Sergeant | 25N | 539,240 | 2.50 | 10.00 | 2 s | 13 | - | Ground 1, Swim 1 | - |
| 38691 | Skybreaker Sergeant | 10H | 377,468 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 38692 | Skybreaker Sergeant | 25H | 754,936 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 36968 | Kor'kron Axethrower | 10N | 107,848 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | npc_gunship_gunner |
| 38403 | Kor'kron Axethrower | 25N | 215,696 | 2.50 | 10.00 | 2 s | 13 | - | Ground 1, Swim 1 | - |
| 38675 | Kor'kron Axethrower | 10H | 150,988 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 38676 | Kor'kron Axethrower | 25H | 301,975 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 36969 | Skybreaker Rifleman | 10N | 107,848 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | npc_gunship_gunner |
| 38408 | Skybreaker Rifleman | 25N | 215,696 | 2.50 | 10.00 | 2 s | 13 | - | Ground 1, Swim 1 | - |
| 38689 | Skybreaker Rifleman | 10H | 150,988 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 38690 | Skybreaker Rifleman | 25H | 301,975 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 36970 | Skybreaker Deckhand | 10N | 5,342 | 2.50 | 8.00 | 2 s | 1 | IMMUNE_TO_PC, IMMUNE_TO_NPC | Ground 1, Swim 1 | npc_igb_ship_crew |
| 36978 | Skybreaker Mortar Soldier | 10N | 47,184 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | npc_gunship_rocketeer |
| 38407 | Skybreaker Mortar Soldier | 25N | 94,367 | 2.50 | 10.00 | 2 s | 13 | - | Ground 1, Swim 1 | - |
| 38687 | Skybreaker Mortar Soldier | 10H | 66,057 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 38688 | Skybreaker Mortar Soldier | 25H | 132,114 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 36982 | Kor'kron Rocketeer | 10N | 47,184 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | npc_gunship_rocketeer |
| 38405 | Kor'kron Rocketeer | 25N | 94,367 | 2.50 | 10.00 | 2 s | 13 | - | Ground 1, Swim 1 | - |
| 38681 | Kor'kron Rocketeer | 10H | 66,057 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 38682 | Kor'kron Rocketeer | 25H | 132,114 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 37116 | Skybreaker Sorcerer | 10N | 202,215 | 2.50 | 12.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | npc_gunship_mage |
| 38256 | Skybreaker Sorcerer | 25N | 808,860 | 2.50 | 12.00 | 2 s | 13 | - | Ground 1, Swim 1 | - |
| 38693 | Skybreaker Sorcerer | 10H | 283,101 | 2.50 | 12.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 38694 | Skybreaker Sorcerer | 25H | 1,132,404 | 2.50 | 12.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 37117 | Kor'kron Battle-Mage | 10N | 202,215 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | npc_gunship_mage |
| 38257 | Kor'kron Battle-Mage | 25N | 808,860 | 2.50 | 10.00 | 2 s | 13 | - | Ground 1, Swim 1 | - |
| 38677 | Kor'kron Battle-Mage | 10H | 283,101 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 38678 | Kor'kron Battle-Mage | 25H | 1,132,404 | 2.50 | 10.00 | 2 s | 7.5 | - | Ground 1, Swim 1 | - |
| 37215 | Orgrim's Hammer | 10N | 690,000 | 2.50 | 10.00 | 2 s | 35 | - | Flight 1 | npc_gunship |
| 38129 | Orgrim's Hammer | 25N | 1,380,000 | 2.50 | 10.00 | 2 s | 1 | - | Flight 1 | - |
| 38701 | Orgrim's Hammer | 10H | 793,500 | 2.50 | 10.00 | 2 s | 1 | - | Flight 1 | - |
| 38702 | Orgrim's Hammer | 25H | 1,586,997 | 2.50 | 10.00 | 2 s | 1 | - | Flight 1 | - |
| 37227 | Teleport Portal | 10N | 5,492 | 2.50 | 7.00 | 2 s | 1 | - | Ground 1 | - |
| 37488 | Teleport Exit | 10N | 5,492 | 2.50 | 7.00 | 2 s | 1 | NOT_SELECTABLE | Ground 1 | - |
| 37540 | The Skybreaker | 10N | 690,000 | 2.50 | 10.00 | 2 s | 35 | - | Flight 1 | npc_gunship |
| 38128 | The Skybreaker | 25N | 1,380,000 | 2.50 | 10.00 | 2 s | 70 | - | Flight 1 | - |
| 38699 | The Skybreaker | 10H | 793,500 | 2.50 | 10.00 | 2 s | 35 | - | Flight 1 | - |
| 38700 | The Skybreaker | 25H | 1,586,997 | 2.50 | 10.00 | 2 s | 35 | - | Flight 1 | - |
| 37547 | Gunship Hull | 10N | 42 | 2.50 | 8.00 | 2 s | 1 | NOT_SELECTABLE | Flight 1 | - |

Immunities (`creature_immunities`):

- Alliance Gunship Cannon 36838, Horde Gunship Cannon 36839, High Overlord Saurfang 36939, High Overlord Saurfang 38156, High Overlord Saurfang 38637, High Overlord Saurfang 38638, Muradin Bronzebeard 36948, Muradin Bronzebeard 38157, Muradin Bronzebeard 38639, Muradin Bronzebeard 38640, Skybreaker Marine 36950, Skybreaker Marine 38406, Skybreaker Marine 38685, Skybreaker Marine 38686, Kor'kron Reaver 36957, Kor'kron Reaver 38404, Kor'kron Reaver 38679, Kor'kron Reaver 38680, Kor'kron Sergeant 36960, Kor'kron Sergeant 38262, Kor'kron Sergeant 38683, Kor'kron Sergeant 38684, Skybreaker Sergeant 36961, Skybreaker Sergeant 38261, Skybreaker Sergeant 38691, Skybreaker Sergeant 38692, Kor'kron Axethrower 36968, Kor'kron Axethrower 38403, Kor'kron Axethrower 38675, Kor'kron Axethrower 38676, Skybreaker Rifleman 36969, Skybreaker Rifleman 38408, Skybreaker Rifleman 38689, Skybreaker Rifleman 38690, Skybreaker Deckhand 36970, Skybreaker Mortar Soldier 36978, Skybreaker Mortar Soldier 38407, Skybreaker Mortar Soldier 38687, Skybreaker Mortar Soldier 38688, Kor'kron Rocketeer 36982, Kor'kron Rocketeer 38405, Kor'kron Rocketeer 38681, Kor'kron Rocketeer 38682, Skybreaker Sorcerer 37116, Skybreaker Sorcerer 38256, Skybreaker Sorcerer 38693, Skybreaker Sorcerer 38694, Kor'kron Battle-Mage 37117, Kor'kron Battle-Mage 38257, Kor'kron Battle-Mage 38677, Kor'kron Battle-Mage 38678, Orgrim's Hammer 37215, Orgrim's Hammer 38129, Orgrim's Hammer 38701, Orgrim's Hammer 38702, The Skybreaker 37540, The Skybreaker 38128, The Skybreaker 38699, The Skybreaker 38700: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,INTERRUPT,DAZE,SAPPED; effects KNOCK_BACK,PULL_TOWARDS,KNOCK_BACK_DEST,PULL_TOWARDS_DEST
- Teleport Portal 37227, Teleport Exit 37488: mechanics CHARM,DISORIENTED,DISARM,DISTRACT,FEAR,GRIP,ROOT,SILENCE,SLEEP,SNARE,STUN,FREEZE,KNOCKOUT,POLYMORPH,BANISH,SHACKLE,TURN,HORROR,INTERRUPT,DAZE,SAPPED

## Measured: icecrown-gunship-battle

A trace cannot show creature auras, add deaths, or the target of an untargeted triggered instant (docs/systems/observability.md, What a trace cannot tell you). Hit radii are centre to centre from the snapshot before the hit, so they run up to a snapshot's movement wide.

### 25N: 30 pulls, length p50 1:40 (max 5:26)

#### Hostile hits on the raid

Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when half the hits land within 2 yd of its edge: distance past the recorded radius.

| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |
|---|---|---|---|---|---|---|---|---|
| Hurl Axe 72539 | Kor'kron Axethrower 36968 | 181.0 | 0:09 | 0.4 s/0.8 s/1.9 s | 1/4 | 1,811/2,811 | - | - |
| Rending Throw 70309 | High Overlord Saurfang 36939 | 14.2 | 0:42 | 1.1 s/3.0 s/3.0 s | 1/2 | 1,069/1,842 | 5.1/20.5 / 11.0 | - |
| Cleave 15284 | High Overlord Saurfang 36939 | 12.0 | 0:47 | 4.2 s/6.6 s/42.8 s | 2/3 | 25,699/44,338 | 8.2/9.7 / 7.5 | - |
| Explosion 69687 | Kor'kron Rocketeer 36982 | 7.0 | 0:28 | 3.1 s/10.8 s/45.0 s | 1/8 | 7,434/8,410 | 96.9/107.3 / 69.7 | - |
| Wounding Strike 72569 | Kor'kron Sergeant 36960 | 4.3 | 0:33 | 1.8 s/8.1 s/58.0 s | 1/2 | 3,844/4,741 | - | - |

#### Hostile casts

| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |
|---|---|---|---|---|
| Hurl Axe 72539 | Kor'kron Axethrower 36968 | 196.0 | 0:04 | 0.0 s/0.5 s/1.3 s |
| Rocket Artillery 69679 | Kor'kron Rocketeer 36982 | 31.3 | 0:07 | 0.3 s/2.3 s/7.1 s |
| Rocket Artillery 69678 | Kor'kron Rocketeer 36982 | 31.3 | 0:07 | 0.3 s/2.3 s/7.1 s |
| Rocket Artillery 71371 | Kor'kron Rocketeer 36982 | 27.9 | 0:09 | 0.4 s/2.3 s/7.4 s |
| Battle Fury 72306 | High Overlord Saurfang 36939 | 26.9 | 0:41 | 0.0 s/1.9 s/4.4 s |
| Burning Pitch 70374 | Kor'kron Rocketeer 36982 | 23.6 | 0:15 | 0.4 s/2.8 s/8.7 s |
| Explosion 69687 | Kor'kron Rocketeer 36982 | 23.6 | 0:15 | 0.4 s/2.8 s/8.7 s |
| Battle Experience 71201 | Kor'kron Reaver 36957, Kor'kron Sergeant 36960, Kor'kron Axe | 8.7 | 0:07 | 0.3 s/3.8 s/38.9 s |
| Teleport to Enemy Ship 70104 | Kor'kron Reaver 36957, Kor'kron Sergeant 36960 | 8.2 | 0:13 | 2.8 s/3.0 s/45.1 s |
| Cleave 15284 | High Overlord Saurfang 36939 | 7.8 | 0:45 | 4.6 s/6.5 s/11.7 s |
| Desperate Resolve 72536 | Kor'kron Reaver 36957, Kor'kron Sergeant 36960 | 7.7 | 0:19 | 3.0 s/5.2 s/31.7 s |
| Rending Throw 70309 | High Overlord Saurfang 36939 | 4.1 | 0:40 | 1.6 s/1.6 s/62.9 s |
| Wounding Strike 72569 | Kor'kron Sergeant 36960 | 2.9 | 0:33 | 1.0 s/6.1 s/57.1 s |
| Experienced 71188 | Kor'kron Axethrower 36968, Kor'kron Rocketeer 36982 | 2.7 | 1:47 | 0.2 s/0.5 s/7.3 s |
| Below Zero 69705 | Kor'kron Battle-Mage 37117 | 1.6 | 0:25 | 64.0 s/73.1 s/81.5 s |
| Bladestorm 69652 | Kor'kron Sergeant 36960 | 1.3 | 0:42 | 2.5 s/5.8 s/61.6 s |
| Dazed 1604 | High Overlord Saurfang 36939, Kor'kron Reaver 36957, Kor'kro | 0.2 | 0:27 | 1.0 s/1.0 s/1.0 s |
| Veteran 71193 | Kor'kron Axethrower 36968 | 0.0 | 4:46 | -/-/- |

#### Units that appear

Waves: first sightings within 3 s. Distance from the boss at first sight.

| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |
|---|---|---|---|---|---|---|
| Kor'kron Axethrower 36968 | 11.3 | 0:00 | 17.3 s | 1 | 24.1/27.9 | 290,056 |
| Kor'kron Rocketeer 36982 | 6.1 | 0:00 | 7.7 s | 1 | 50.1/52.3 | 126,899 |
| Kor'kron Reaver 36957 | 10.3 | 0:11 | 60.1 s | 4 | 26.3/54.2 | 290,056 |
| Kor'kron Sergeant 36960 | 5.1 | 0:11 | 60.1 s | 2 | 26.3/54.2 | 725,140 |
| Kor'kron Battle-Mage 37117 | 2.0 | 0:20 | 73.0 s | 1 | 25.1/26.1 | 1,087,710 |
| Spire Minion 37545 | 0.0 | 1:07 | - | 1 | 84.9/84.9 | 1,213,290 |
| Kor'kron Defender 37032 | 0.1 | 1:52 | - | 1 | 94.6/95.5 | 1,213,290 |

#### Speeds while moving (yd/s)

| Unit | Samples | p50 | p90 | max |
|---|---|---|---|---|
| High Overlord Saurfang 36939 | 1316 | 11.96 | 12.20 | 13.15 |
| Kor'kron Reaver 36957 | 3500 | 9.95 | 10.20 | 461.83 |
| Kor'kron Rocketeer 36982 | 4268 | 9.98 | 10.18 | 11.35 |
| Kor'kron Sergeant 36960 | 2022 | 9.92 | 10.17 | 440.18 |
| Kor'kron Battle-Mage 37117 | 989 | 9.97 | 10.17 | 11.27 |
| Kor'kron Axethrower 36968 | 7801 | 9.97 | 10.15 | 11.40 |
| Spire Minion 37545 | 12 | 7.77 | 8.04 | 8.07 |

#### Hostile hazards (recorded radius)

| Spell | Instances/pull | Radius p10/p50/max |
|---|---|---|
| Rocket Artillery 71371 | 24.9 | 5.0/5.0/5.0 |

#### Melee on the raid

| Unit | Swings/pull | Swing p50/p90 | Interval p50 |
|---|---|---|---|
| High Overlord Saurfang 36939 (boss) | 9.4 | 16,482/27,361 | 2.23 s |
| Kor'kron Reaver 36957 | 26.4 | 2,065/3,332 | 2.40 s |
| Kor'kron Sergeant 36960 | 18.4 | 1,975/2,816 | 2.42 s |

Traces: 631_132_icecrown-gunship-battle_1797634044.ndjson, 631_133_icecrown-gunship-battle_1797634055.ndjson, 631_156_icecrown-gunship-battle_1797634085.ndjson, 631_148_icecrown-gunship-battle_1797634075.ndjson, 631_141_icecrown-gunship-battle_1797634065.ndjson, 631_149_icecrown-gunship-battle_1797634074.ndjson, 631_131_icecrown-gunship-battle_1797634044.ndjson, 631_137_icecrown-gunship-battle_1797634054.ndjson, 631_146_icecrown-gunship-battle_1797634075.ndjson, 631_135_icecrown-gunship-battle_1797634055.ndjson, 631_136_icecrown-gunship-battle_1797634053.ndjson, 631_138_icecrown-gunship-battle_1797634054.ndjson, 631_139_icecrown-gunship-battle_1797634063.ndjson, 631_129_icecrown-gunship-battle_1797634044.ndjson, 631_155_icecrown-gunship-battle_1797634084.ndjson, 631_128_icecrown-gunship-battle_1797634044.ndjson, 631_150_icecrown-gunship-battle_1797634074.ndjson, 631_147_icecrown-gunship-battle_1797634075.ndjson, 631_154_icecrown-gunship-battle_1797634084.ndjson, 631_142_icecrown-gunship-battle_1797634065.ndjson, 631_140_icecrown-gunship-battle_1797634065.ndjson, 631_143_icecrown-gunship-battle_1797634064.ndjson, 631_144_icecrown-gunship-battle_1797634064.ndjson, 631_145_icecrown-gunship-battle_1797634073.ndjson, 631_134_icecrown-gunship-battle_1797634055.ndjson, 631_127_icecrown-gunship-battle_1797634042.ndjson, 631_130_icecrown-gunship-battle_1797634044.ndjson, 631_125_icecrown-gunship-battle_1797633462.ndjson, 631_124_icecrown-gunship-battle_1797633443.ndjson, 631_121_icecrown-gunship-battle_1797633361.ndjson

### 25H: 30 pulls, length p50 2:36 (max 4:23)

#### Hostile hits on the raid

Hit groups: hits within 0.4 s. Radius from each hit's own caster: farthest hit p50/p90, nearest living miss p50 (only a caster's 2+ victims in a group). From the nearest hostile hazard, shown when half the hits land within 2 yd of its edge: distance past the recorded radius.

| Spell | Caster | Hits/pull | First | Group interval p10/p50/p90 | Victims p50/max | Damage p50/p90 | Caster radius hit/miss | Hazard edge hit p90/max / miss p50 |
|---|---|---|---|---|---|---|---|---|
| Hurl Axe 72541 | Kor'kron Axethrower 36968 | 244.8 | 0:09 | 0.4 s/0.8 s/1.8 s | 1/5 | 3,131/4,714 | - | - |
| Rending Throw 70309 | High Overlord Saurfang 36939 | 19.7 | 0:41 | 1.1 s/3.0 s/3.0 s | 1/2 | 1,008/1,801 | 16.7/58.9 / 10.4 | - |
| Cleave 15284 | High Overlord Saurfang 36939 | 18.6 | 0:47 | 4.3 s/6.5 s/50.9 s | 2/3 | 23,239/38,665 | 8.2/9.7 / 4.7 | - |
| Explosion 69689 | Kor'kron Rocketeer 36982 | 12.5 | 0:27 | 2.6 s/9.8 s/39.4 s | 1/7 | 9,469/11,836 | 94.8/104.4 / 79.0 | - |
| Wounding Strike 72571 | Kor'kron Sergeant 36960 | 5.6 | 0:33 | 2.0 s/8.9 s/57.8 s | 1/1 | 2,080/4,072 | - | - |

#### Hostile casts

| Spell | Caster | Casts/pull | First p50 | Interval p10/p50/p90 |
|---|---|---|---|---|
| Hurl Axe 72541 | Kor'kron Axethrower 36968 | 264.4 | 0:04 | 0.1 s/0.5 s/1.4 s |
| Rocket Artillery 69679 | Kor'kron Rocketeer 36982 | 49.9 | 0:07 | 0.5 s/2.2 s/6.9 s |
| Rocket Artillery 69678 | Kor'kron Rocketeer 36982 | 49.9 | 0:07 | 0.5 s/2.2 s/6.9 s |
| Rocket Artillery 71371 | Kor'kron Rocketeer 36982 | 46.7 | 0:09 | 0.5 s/2.2 s/7.0 s |
| Burning Pitch 70374 | Kor'kron Rocketeer 36982 | 42.3 | 0:14 | 0.5 s/2.5 s/7.4 s |
| Explosion 69689 | Kor'kron Rocketeer 36982 | 42.3 | 0:14 | 0.5 s/2.5 s/7.4 s |
| Battle Fury 72308 | High Overlord Saurfang 36939 | 39.5 | 0:38 | 0.0 s/1.9 s/4.4 s |
| Cleave 15284 | High Overlord Saurfang 36939 | 11.2 | 0:43 | 4.4 s/6.2 s/32.8 s |
| Battle Experience 71201 | Kor'kron Reaver 36957, Kor'kron Axethrower 36968, Kor'kron R | 10.8 | 0:07 | 0.3 s/4.1 s/44.4 s |
| Teleport to Enemy Ship 70104 | Kor'kron Reaver 36957, Kor'kron Sergeant 36960 | 8.5 | 0:13 | 2.8 s/3.0 s/48.1 s |
| Desperate Resolve 72538 | Kor'kron Reaver 36957, Kor'kron Sergeant 36960 | 8.0 | 0:18 | 3.2 s/6.1 s/36.9 s |
| Experienced 71188 | Kor'kron Axethrower 36968, Kor'kron Rocketeer 36982 | 5.8 | 1:44 | 0.2 s/0.5 s/2.1 s |
| Rending Throw 70309 | High Overlord Saurfang 36939 | 5.6 | 0:37 | 1.5 s/1.8 s/69.4 s |
| Wounding Strike 72571 | Kor'kron Sergeant 36960 | 3.4 | 0:34 | 0.4 s/7.2 s/49.6 s |
| Below Zero 69705 | Kor'kron Battle-Mage 37117 | 2.0 | 0:25 | 66.4 s/74.1 s/124.7 s |
| Bladestorm 69652 | Kor'kron Sergeant 36960 | 1.8 | 0:42 | 0.6 s/5.3 s/61.1 s |
| Dazed 1604 | High Overlord Saurfang 36939, Kor'kron Reaver 36957, Kor'kro | 0.6 | 0:27 | 3.2 s/72.6 s/143.9 s |

#### Units that appear

Waves: first sightings within 3 s. Distance from the boss at first sight.

| Unit | Per pull | First | Wave interval p50 | Wave size p50 | Distance from boss p50/p90 | Health |
|---|---|---|---|---|---|---|
| Kor'kron Axethrower 36968 | 13.2 | 0:00 | 15.7 s | 1 | 24.3/31.2 | 406,078 |
| Kor'kron Rocketeer 36982 | 7.4 | 0:00 | 9.6 s | 1 | 49.6/52.0 | 177,659 |
| Kor'kron Reaver 36957 | 12.8 | 0:11 | 60.1 s | 4 | 46.9/53.6 | 406,078 |
| Kor'kron Sergeant 36960 | 6.4 | 0:11 | 60.1 s | 2 | 46.7/53.7 | 1,015,196 |
| Kor'kron Battle-Mage 37117 | 2.0 | 0:20 | 74.0 s | 1 | 24.9/26.2 | 1,522,794 |
| Spire Minion 37545 | 0.1 | 0:55 | - | 1 | 85.5/99.9 | 1,213,290 |
| Kor'kron Defender 37032 | 0.2 | 1:51 | - | 1 | 94.8/99.0 | 1,213,290 |
| Spire Gargoyle 37544 | 0.1 | 2:31 | - | 1 | 73.8/88.0 | 1,213,290 |
| Kor'kron Primalist 37030 | 0.1 | 2:40 | - | 1 | 94.5/94.5 | 808,800 |

#### Speeds while moving (yd/s)

| Unit | Samples | p50 | p90 | max |
|---|---|---|---|---|
| High Overlord Saurfang 36939 | 1887 | 11.96 | 12.18 | 14.38 |
| Kor'kron Reaver 36957 | 4713 | 9.95 | 10.16 | 439.06 |
| Kor'kron Sergeant 36960 | 3005 | 9.94 | 10.16 | 472.67 |
| Kor'kron Rocketeer 36982 | 5081 | 9.98 | 10.13 | 11.23 |
| Kor'kron Battle-Mage 37117 | 1127 | 9.96 | 10.13 | 10.94 |
| Kor'kron Axethrower 36968 | 8964 | 9.98 | 10.11 | 11.62 |
| Spire Gargoyle 37544 | 15 | 7.92 | 8.24 | 8.52 |
| Kor'kron Defender 37032 | 12 | 7.99 | 8.18 | 8.40 |
| Spire Minion 37545 | 40 | 7.75 | 7.97 | 8.24 |

#### Hostile hazards (recorded radius)

| Spell | Instances/pull | Radius p10/p50/max |
|---|---|---|
| Rocket Artillery 71371 | 40.4 | 5.0/5.0/5.0 |

#### Melee on the raid

| Unit | Swings/pull | Swing p50/p90 | Interval p50 |
|---|---|---|---|
| High Overlord Saurfang 36939 (boss) | 13.7 | 12,578/24,076 | 2.23 s |
| Kor'kron Reaver 36957 | 36.6 | 1,141/1,977 | 2.40 s |
| Kor'kron Sergeant 36960 | 25.0 | 1,113/2,017 | 2.42 s |

Traces: 631_173_icecrown-gunship-battle_1797634115.ndjson, 631_172_icecrown-gunship-battle_1797634115.ndjson, 631_180_icecrown-gunship-battle_1797634125.ndjson, 631_177_icecrown-gunship-battle_1797634126.ndjson, 631_160_icecrown-gunship-battle_1797634094.ndjson, 631_178_icecrown-gunship-battle_1797634126.ndjson, 631_163_icecrown-gunship-battle_1797634106.ndjson, 631_171_icecrown-gunship-battle_1797634116.ndjson, 631_179_icecrown-gunship-battle_1797634125.ndjson, 631_170_icecrown-gunship-battle_1797634116.ndjson, 631_175_icecrown-gunship-battle_1797634124.ndjson, 631_161_icecrown-gunship-battle_1797634095.ndjson, 631_167_icecrown-gunship-battle_1797634104.ndjson, 631_164_icecrown-gunship-battle_1797634105.ndjson, 631_169_icecrown-gunship-battle_1797634114.ndjson, 631_165_icecrown-gunship-battle_1797634105.ndjson, 631_168_icecrown-gunship-battle_1797634104.ndjson, 631_166_icecrown-gunship-battle_1797634105.ndjson, 631_174_icecrown-gunship-battle_1797634116.ndjson, 631_159_icecrown-gunship-battle_1797634095.ndjson, 631_151_icecrown-gunship-battle_1797634083.ndjson, 631_153_icecrown-gunship-battle_1797634085.ndjson, 631_157_icecrown-gunship-battle_1797634093.ndjson, 631_162_icecrown-gunship-battle_1797634094.ndjson, 631_176_icecrown-gunship-battle_1797634126.ndjson, 631_152_icecrown-gunship-battle_1797634085.ndjson, 631_158_icecrown-gunship-battle_1797634095.ndjson, 631_126_icecrown-gunship-battle_1797633479.ndjson, 631_122_icecrown-gunship-battle_1797633443.ndjson, 631_123_icecrown-gunship-battle_1797633443.ndjson
