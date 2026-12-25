/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCMARROWGARCOMMON_H
#define PLAYERBOTS_ICCMARROWGARCOMMON_H

#include <array>
#include <cmath>
#include <vector>

#include "Define.h"
#include "Group.h"
#include "GroupReference.h"
#include "ICCData.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "Position.h"

class Creature;
class PlayerbotAI;
class Unit;

namespace IccMarrowgar
{
constexpr uint32 NPC_LORD_MARROWGAR = 36612;
constexpr uint32 SPELL_LM_COLDFLAME_PATCH = 69146;
constexpr uint32 SPELL_LM_COLDFLAME_STORM = 72705;
constexpr uint32 SPELL_LM_BONE_STORM_HIT = 69075;

constexpr float LM_COMBAT_REACH = 20.25f;
constexpr float LM_COLDFLAME_REACH = 4.5f;
constexpr float LM_COLDFLAME_STEP = 5.0f;
constexpr float LM_COLDFLAME_FIRST = LM_COMBAT_REACH / 2.0f;
constexpr float LM_INNER_RADIUS = 2.0f;
constexpr float LM_INNER_ARC_DEG = 160.0f;
constexpr float LM_BAIT_RADIUS = 31.0f;
constexpr float LM_BAIT_FARTHEST = 37.0f;
constexpr uint32 LM_BAITS = 2;
constexpr std::array<float, 8> LM_BAIT_BEARINGS_DEG = {70.0f, 290.0f, 50.0f, 310.0f, 30.0f, 330.0f, 10.0f, 350.0f};
static_assert(LM_INNER_RADIUS + 1.0f < LM_COLDFLAME_FIRST - LM_COLDFLAME_REACH,
              "a parked inner bot stays clear of every line");
static_assert(LM_BAIT_RADIUS - 1.0f > LM_COMBAT_REACH + 1.5f + 4.0f / 3.0f + 5.0f, "a parked hunter bait can shoot");

constexpr float LM_TANK_STACK_OFFSET = 2.0f;
constexpr float LM_SLICE_KEEPOUT = 8.0f;

constexpr float LM_MELEE_SPIKE_REACH = 10.0f;
constexpr float LM_RANGED_SPIKE_REACH = 28.0f;

constexpr uint32 LM_SLICE_DELAY_MS = 10000;
constexpr uint32 LM_DEFENSIVE_LEAD_MS = 1000;
constexpr uint32 LM_DEFENSIVE_SPAN_MS = 6000;
constexpr float LM_TANK_DEFENSIVE_PCT = 40.0f;
constexpr float LM_TANK_LAST_RESORT_PCT = 25.0f;

constexpr uint32 LM_STORM_MS_25 = 30000;
constexpr uint32 LM_STORM_MS_10 = 20000;
constexpr uint32 LM_STORM_TICK_MS = 2000;
constexpr uint32 LM_STORM_WINDOW_TICKS = 3;
constexpr uint32 LM_STORM_WINDOW_MS = LM_STORM_TICK_MS * LM_STORM_WINDOW_TICKS;
constexpr float LM_STORM_FULL_TICK = 10.0f;
constexpr uint32 SPELL_LM_DETERRENCE = 19263;

constexpr uint32 LM_LUST_EARLIEST_MS = 5000;
constexpr uint32 LM_LUST_LATEST_MS = 15000;
constexpr float LM_LUST_TANK_PARKED = 3.0f;

constexpr float LM_STORM_INSIDE = 11.0f;
constexpr float LM_STORM_KEEP = 5.0f;
constexpr float LM_SOAK_NEAREST = 18.5f;
constexpr float LM_SOAK_FARTHEST = 22.5f;

constexpr float LM_STAND_PARK = 1.0f;
constexpr float LM_STAND_UNPARK = 2.5f;
static_assert(LM_STAND_PARK < LM_STAND_UNPARK, "a walk has to end inside its own trigger");

constexpr float LM_CHASE_LEASH = 22.25f;
constexpr float LM_CHASE_HOLD = LM_CHASE_LEASH - LM_STAND_PARK;

constexpr float LM_DODGE_TRIGGER = LM_COLDFLAME_REACH + 0.5f;
constexpr float LM_DODGE_CLEARANCE = LM_COLDFLAME_REACH + LM_STAND_PARK + 1.5f;
constexpr float LM_DODGE_TIGHT_CLEARANCE = LM_DODGE_TRIGGER + 0.5f;
static_assert(LM_DODGE_TRIGGER < LM_DODGE_TIGHT_CLEARANCE && LM_DODGE_TIGHT_CLEARANCE < LM_DODGE_CLEARANCE);

inline Position const ICC_LM_BOSS_SPOT(-401.37f, 2211.14f, 41.99f);
inline Position const ICC_LM_TANK_SPOT(-415.37f, 2211.14f, 41.99f);
inline Position const ICC_LM_STORM_ANCHOR_180(-421.37f, 2211.14f, 41.99f);
inline Position const ICC_LM_STORM_ANCHOR_70(-394.53f, 2229.93f, 41.99f);
inline Position const ICC_LM_STORM_ANCHOR_290(-394.53f, 2192.35f, 41.99f);
constexpr float LM_FLOOR_WEST_X = -427.0f;
constexpr float LM_GATE_X_LIMIT = -340.0f;

enum class IccLmPhase : uint8
{
    Normal,
    StormCast,
    Storm
};

enum class IccLmDuty : uint8
{
    None = 0,
    MainTank = 1,
    OffTank = 2,
    Inner = 3,
    Bait = 4
};

constexpr float DEG = static_cast<float>(M_PI) / 180.0f;

template <class Fn>
void ForEachMember(Player* bot, Fn&& fn)
{
    Group* group = bot->GetGroup();
    if (!group)
    {
        fn(bot);
        return;
    }

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsInWorld() && member->GetMapId() == bot->GetMapId() &&
            member->GetInstanceId() == bot->GetInstanceId())
            fn(member);
    }
}

Player* GetMainTank(Player* bot);
Position Offset(Position const& origin, float angle, float distance);
Position BaitSlot(Position const& him, size_t index);
int32 IndexOf(std::vector<ObjectGuid> const& guids, ObjectGuid guid);
bool ClearOf(Position const& spot, std::vector<Position> const& circles, float radius);
IccLmPhase ReadPhase(Creature* boss);
bool IsLmLive(PlayerbotAI* botAI);
IccLmPhase GetLmPhase(Player* bot, Creature* boss);
}

#endif
