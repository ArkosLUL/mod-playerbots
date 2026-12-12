/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCROTFACECOMMON_H
#define PLAYERBOTS_ICCROTFACECOMMON_H

#include <cmath>
#include <string>
#include <vector>

#include "Define.h"
#include "ICCSharedHelpers.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidEncounter.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace IccRotface
{
struct RfState;

constexpr uint32 NPC_RF_ROTFACE = 36627;
constexpr uint32 NPC_RF_LITTLE_OOZE = 36897;
constexpr uint32 NPC_RF_BIG_OOZE = 36899;
constexpr uint32 NPC_RF_STICKY_OOZE = 37006;
constexpr uint32 NPC_RF_PUDDLE_STALKER = 37013;
constexpr uint32 NPC_RF_SPRAY_STALKER = 37986;
constexpr uint32 NPC_RF_EXPLOSION_STALKER = 38107;

constexpr uint32 SPELL_RF_SLIME_SPRAY = 69508;
constexpr uint32 SPELL_RF_UNSTABLE_OOZE = 69558;
constexpr uint32 SPELL_RF_UNSTABLE_OOZE_EXPLOSION = 69839;
constexpr uint32 SPELL_RF_UNSTABLE_OOZE_SUICIDE = 71441;
constexpr uint32 SPELL_RF_OOZE_FLOOD_WARNINGS[] = {69783, 69797, 69799, 69802};
constexpr uint32 SPELL_RF_OOZE_FLOOD_ACTIVE = 69788;
constexpr uint32 SPELL_RF_MUTATED_INFECTION = 69674;
constexpr uint32 SPELL_RF_VILE_GAS = 69240;
constexpr uint32 SPELL_RF_DIVINE_SHIELD = 642;
constexpr uint32 SPELL_RF_ICE_BLOCK = 45438;
constexpr uint32 SPELL_RF_DETERRENCE = 19263;
constexpr uint32 SPELL_RF_FORBEARANCE = 25771;
constexpr uint32 SPELL_RF_HYPOTHERMIA = 41425;

inline Position const ICC_RF_CENTER(4445.87f, 3137.31f, 360.385f);
constexpr float RF_ROOM_RADIUS = 41.0f;

constexpr float RF_TANK_SPOT_DISTANCE = 5.0f;
constexpr float RF_BOSS_DRIFT = 4.5f;
constexpr float RF_BOSS_SETTLED = 2.5f;
constexpr float RF_DRAG_DISTANCE = 9.0f;

constexpr float RF_INNER_RADIUS = 12.0f;
constexpr uint8 RF_INNER_SLOTS = 6;
constexpr float RF_INNER_OFFSET_DEG = 30.0f;
constexpr float RF_OUTER_RADIUS = 21.5f;
constexpr uint8 RF_OUTER_SLOTS = 13;
constexpr float RF_OUTER_OFFSET_DEG = 180.0f / RF_OUTER_SLOTS;
constexpr uint8 RF_SLOT_COUNT = RF_INNER_SLOTS + RF_OUTER_SLOTS;
constexpr float RF_STACK_DISTANCE = 8.0f;

constexpr float RF_KITE_RADIUS = 36.0f;
constexpr uint8 RF_KITE_POINTS = 36;

constexpr float RF_STAND_PARK = 0.75f;
constexpr float RF_STAND_UNPARK = 2.5f;
static_assert(RF_STAND_PARK < RF_STAND_UNPARK, "a walk has to end inside its own trigger");

constexpr float RF_FLOOD_RADIUS = 25.0f;
constexpr float RF_STICKY_RADIUS = 6.0f;
constexpr float RF_MARK_RADIUS = 6.0f;
constexpr float RF_VILE_GAS_RADIUS = 8.0f;
constexpr float RF_VILE_GAS_PICK = 5.0f;
constexpr float RF_VILE_GAS_PICK_MARGIN = 2.0f;
constexpr float RF_VILE_GAS_KEEP_IN_MARGIN = 1.0f;
constexpr float RF_RADIATING_RADIUS = 10.0f;
constexpr float RF_MERGE_RADIUS = 8.0f;
constexpr float RF_SPRAY_ARC_DEG = 25.0f;
constexpr float RF_SPRAY_BOUNDARY = 2.0f;
constexpr float RF_MARK_SPEED = 5.0f;

constexpr float RF_STRAY_CLEAR = RF_RADIATING_RADIUS;
static_assert(RF_STRAY_CLEAR > RF_MERGE_RADIUS, "a cure clear of a stray Little Ooze spawns out of its merge reach");

constexpr float RF_MERGE_TOUCH = 6.0f;
constexpr float RF_FIRST_CURE_CLEAR = RF_STRAY_CLEAR + 1.0f;
constexpr float RF_FIRST_CURE_OUT = RF_KITE_RADIUS - 6.0f;
constexpr float RF_DISPEL_RANGE = 30.0f;
constexpr float RF_DISPEL_EMERGENCY_PCT = 35.0f;

constexpr uint8 RF_OOZE_DEFENSIVE_STACKS = 4;
constexpr float RF_TANK_DEFENSIVE_PCT = 40.0f;
constexpr float RF_TANK_LAST_RESORT_PCT = 25.0f;

constexpr float PI_F = static_cast<float>(M_PI);
constexpr float DODGE_TRIGGER = 0.5f;
constexpr float DODGE_MARGIN = 2.5f;
constexpr float SPRAY_MARGIN = 2.0f;

using IcecrownHelpers::IsTankPlayer;
using IcecrownHelpers::IsDutyBot;
using IcecrownHelpers::NoteDerived;
using IcecrownHelpers::MembersOnMap;
Position RingPoint(float radius, float bearingDeg);
float BearingDeg(Position const& pos);
Position OozeSpotOf(uint8 quadrant);
uint8 WantedOozeQuadrant(RfState const& st);
uint8 OozeQuadrant(RfState const& st);
Position OozeSpot(RfState const& st);
bool WetAt(RfState const& st, Position const& pos, float clearance);
bool StickyAt(RfState const& st, Position const& pos, float clearance);
std::vector<Creature*> Resolve(Player* bot, std::vector<ObjectGuid> const& guids);
bool Bursting(Creature* ooze);
uint8 Stacks(Creature* ooze);
std::vector<Creature*> MergeableOozes(Player* bot, RfState const& st);
std::vector<Creature*> StrayLittleOozes(Player* bot, RfState const& st);
Creature* Nearest(Position const& from, std::vector<Creature*> const& units);
Player* LittleOozeVictim(Creature* ooze);
bool Infected(Player* member, Creature* boss);
Creature* RotfaceUnit(Player* bot);
Creature* BossInCombat(Player* bot);
bool IsKiterBot(Player* bot, RfState const& st);
bool IsCarrierBot(Player* bot, RfState const& st);
Player* KiterOf(Player* bot, RfState const& st);
bool IsRfLive(PlayerbotAI* botAI);
Creature* GetRfBoss(PlayerbotAI* botAI);

bool RfGateLive(PlayerbotAI* botAI, uint32 encounterId);
inline constexpr EncounterGate RfGate{&RfGateLive, &RfGateLive, &BossStateGateBetweenPulls};
}

#endif
