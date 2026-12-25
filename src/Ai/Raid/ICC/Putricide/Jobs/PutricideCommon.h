/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDECOMMON_H
#define PLAYERBOTS_ICCPUTRICIDECOMMON_H

#include <cmath>
#include <string>
#include <vector>

#include "Define.h"
#include "ICCSharedHelpers.h"
#include "ObjectGuid.h"
#include "Position.h"

class Creature;
class Player;
class PlayerbotAI;
class SpellInfo;
class Unit;

namespace IccPutricide
{
constexpr uint32 NPC_PP_PUTRICIDE = 36678;
constexpr uint32 NPC_PP_VOLATILE_OOZE = 37697;
constexpr uint32 NPC_PP_GAS_CLOUD = 37562;
constexpr uint32 NPC_PP_PUDDLE = 37690;
constexpr uint32 NPC_PP_GAS_BOMB = 38159;
constexpr uint32 NPC_PP_ABOMINATION_10 = 37672;
constexpr uint32 NPC_PP_ABOMINATION_25 = 38285;
constexpr uint32 GO_PP_DRINK_ME = 201584;

constexpr uint32 SPELL_PP_ADHESIVE = 70447;
constexpr uint32 SPELL_PP_GASEOUS_BLOAT = 70672;
constexpr uint32 SPELL_PP_MUTATED_PLAGUE = 72451;
constexpr uint32 SPELL_PP_UNBOUND_PLAGUE = 70911;
constexpr uint32 SPELL_PP_PLAGUE_SICKNESS = 70953;
constexpr uint32 SPELL_PP_OOZE_VARIABLE = 70352;
constexpr uint32 SPELL_PP_GAS_VARIABLE = 70353;
constexpr uint32 SPELL_PP_REGURGITATED_OOZE = 70539;
constexpr uint32 SPELL_PP_TEAR_GAS_CREATURE = 71618;
constexpr uint32 SPELL_PP_GUZZLE_POTIONS = 71893;
constexpr uint32 SPELL_PP_SLIME_PUDDLE = 70346;
constexpr uint32 SPELL_PP_MUTATION_INIT = 70308;
constexpr uint32 SPELL_PP_UNBOUND_SEARCHER = 70917;
constexpr uint32 SPELL_PP_BOUNCE_PROTECTION = 70955;
constexpr uint32 SPELL_PP_UNSTABLE_EXPERIMENT = 70351;
constexpr uint32 SPELL_PP_FORBEARANCE = 25771;
constexpr uint32 SPELL_PP_AVENGING_WRATH_MARKER = 61987;
constexpr uint32 SPELL_PP_AURA_MASTERY = 31821;
constexpr uint32 SPELL_PP_DIVINE_GUARDIAN = 70940;
constexpr uint32 SPELL_PP_PAIN_SUPPRESSION = 33206;
constexpr uint32 SPELL_PP_DEMONIC_CIRCLE = 48018;

inline Position const ICC_PP_CENTER(4356.64f, 3211.78f, 389.40f);
inline Position const ICC_PP_DRINK_STAND(4356.60f, 3265.74f, 389.40f);
inline Position const ICC_PP_TABLE(4356.19f, 3262.90f, 389.48f);
inline Position const ICC_PP_CIRCLE_SPOT(4356.64f, 3232.90f, 389.40f);
inline Position const ICC_PP_WALL_STACK(4399.00f, 3231.50f, 389.46f);
inline Position const ICC_PP_HOME(4364.60f, 3225.60f, 389.40f);
inline Position const ICC_PP_OOZE_SPAWN(4388.00f, 3213.00f, 389.40f);

constexpr uint8 PP_WALL_FIRST = 18;
constexpr uint8 PP_WALL_SPOTS = 16;
constexpr uint8 PP_SPOT_COUNT = PP_WALL_FIRST + PP_WALL_SPOTS - 1;
constexpr uint8 PP_SPOT_TABLE = PP_SPOT_COUNT + 1;
constexpr uint8 PP_SPOT_HOLD = PP_SPOT_TABLE + 1;
constexpr uint8 PP_SPOT_WALL = PP_SPOT_HOLD + 1;
constexpr float PP_SPOT_RING_NEAR = 8.0f;
constexpr float PP_SPOT_RING_FAR = 16.0f;
constexpr float PP_WALL_RADIUS = 31.0f;

constexpr float PP_STAND_PARK = 0.75f;
constexpr float PP_STAND_UNPARK = 2.5f;
static_assert(PP_STAND_PARK < PP_STAND_UNPARK, "a walk has to end inside its own trigger");

constexpr float PP_PUDDLE_SCALE_RADIUS = 2.5f;
constexpr float PP_GAS_RADIUS = 3.0f;
constexpr float PP_BLAST_RADIUS = 10.0f;
constexpr float PP_GOO_RADIUS = 5.0f;
constexpr float PP_CARRIER_CLEAR = 4.5f;
constexpr float PP_RANGED_REACH = 30.0f;
constexpr float PP_HUNTER_REACH = 35.0f;

constexpr float PP_TANK_DEFENSIVE_PCT = 40.0f;
constexpr float PP_TANK_LAST_RESORT_PCT = 25.0f;

constexpr float PI_F = static_cast<float>(M_PI);
constexpr float ROOM_RADIUS = 42.0f;
constexpr float PUDDLE_GROWTH = 1.0f;
constexpr uint32 BLAST_ARMED_MS = 8000;
constexpr float DODGE_TRIGGER = 0.5f;
constexpr float DODGE_MARGIN = 2.5f;
constexpr float DODGE_TIGHT = 0.75f;
constexpr float DODGE_SWEEP_RADIUS = 30.0f;

bool OnPpFloor(Position const& at, float margin = 0.0f);

using IcecrownHelpers::IsTankPlayer;
using IcecrownHelpers::IsDutyBot;
using IcecrownHelpers::NoteDerived;
uint8 PhaseOf(Unit* boss);
using IcecrownHelpers::MembersOnMap;
Player* MemberOf(Player* bot, ObjectGuid guid);
float MeleeRange(Creature* boss);
float PpRangedReach(Player* bot);
Creature* PutricideUnit(Player* bot);
Creature* IdlePutricide(PlayerbotAI* botAI);
Creature* RiddenAbomination(Player* bot);
bool IsTauntDps(Player* member);
bool WakeFromCast(Player* member, int32 dueMs);
uint32 PpSpitFlightMs(Unit* abo, Unit* target, SpellInfo const* spit);

Creature* GetPpBoss(PlayerbotAI* botAI);
bool IsPpLive(PlayerbotAI* botAI);
}

#endif
