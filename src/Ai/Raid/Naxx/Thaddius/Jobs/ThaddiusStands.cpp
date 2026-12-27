/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThaddiusStands.h"
#include "Creature.h"
#include "NaxxLead.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "ThaddiusSplit.h"
#include "ThaddiusState.h"
#include "Timer.h"

namespace NaxxThaddius
{
namespace
{
struct Platform
{
    Point stage;
    float stageZ;
    Point tank;
    Point ranged;
    Point edge;
    Point landing;
};

constexpr Platform STALAGG_PLATFORM = {{3422.97f, -2959.07f}, 307.4f,        {3436.14f, -2919.98f},
                                       {3441.01f, -2942.04f}, {3462.99f, -2918.90f}, {3471.36f, -2910.65f}};
constexpr Platform FEUGEN_PLATFORM = {{3480.12f, -3017.49f}, 306.9f,        {3522.94f, -3002.60f},
                                      {3500.45f, -2997.92f}, {3520.65f, -2976.51f}, {3528.80f, -2967.04f}};
constexpr float PLATFORM_Z = 312.0f;
constexpr float LANDING_Z = 304.0f;

constexpr float STAGE_TOLERANCE = 3.0f;
constexpr float PICKUP_YARDS = 12.0f;
constexpr float RANGED_REACH = 34.0f;

constexpr Point HIS_PLACE = {3512.19f, -2928.58f};
constexpr float HIS_GROUND_YARDS = 60.0f;
constexpr float HIS_GROUND_MIN_Z = 299.0f;
constexpr float HIS_GROUND_MAX_Z = 308.0f;
constexpr float JUMP_YARDS = 1.5f;
constexpr uint32 TANK_FIRST_MS = 4000;

Platform const& PlatformOf(Side side) { return side == Side::Feugen ? FEUGEN_PLATFORM : STALAGG_PLATFORM; }

bool WaitsForTank(Player* bot)
{
    Player* tank = BossTank(bot);
    return InPhase(bot, Phase::Crossing) && tank && tank != bot && !OnHisGround(tank) &&
           getMSTimeDiff(ThaddiusStateOf(bot).crossingMs, getMSTime()) < TANK_FIRST_MS;
}
}

bool Staged(Player* bot)
{
    FightView const& view = ViewOf(bot);
    return view.stalagg && view.feugen && !Fighting(bot) && !bot->IsInCombat() && SideOf(bot) != Side::None &&
           InRoom(GetRaidLeaderOnInstance(AiOf(bot)));
}

std::optional<Stand> StagePlace(Player* bot)
{
    if (!Staged(bot))
        return std::nullopt;

    Platform const& platform = PlatformOf(SideOf(bot));
    return Stand{platform.stage, STAGE_TOLERANCE, false, platform.stageZ};
}

std::optional<Stand> AddPlace(Player* bot)
{
    Creature* add = InPhase(bot, Phase::Adds) ? AddOf(bot, SideOf(bot)) : nullptr;
    if (!add)
        return std::nullopt;

    Platform const& platform = PlatformOf(SideOf(bot));
    if (TankSide(bot) != Side::None)
        return (HeldBy(add) == bot && HasGrip(bot, add)) || Distance(At(add), platform.tank) <= PICKUP_YARDS
                   ? std::optional<Stand>({platform.tank, STAND_TOLERANCE, false, PLATFORM_Z})
                   : std::nullopt;

    return StandsOff(bot) && Distance(At(add), platform.ranged) <= RANGED_REACH
               ? std::optional<Stand>({platform.ranged, STAND_TOLERANCE, false, PLATFORM_Z})
               : std::nullopt;
}

bool HoldsAddPlace(Player* bot) { return AddPlace(bot).has_value(); }

bool FightsAdd(Player* bot) { return InPhase(bot, Phase::Adds) && SideOf(bot) != Side::None; }

bool OnHisGround(Player* bot)
{
    return Distance(At(bot), HIS_PLACE) <= HIS_GROUND_YARDS && bot->GetPositionZ() > HIS_GROUND_MIN_Z &&
           bot->GetPositionZ() < HIS_GROUND_MAX_Z;
}

bool CrossesOver(Player* bot) { return ViewOf(bot).phase >= Phase::Crossing && !OnHisGround(bot); }

bool CrossOver(RaidWalkAction& walk, Player* bot)
{
    bool const fromStalagg = Distance(At(bot), STALAGG_PLATFORM.edge) < Distance(At(bot), FEUGEN_PLATFORM.edge);
    Platform const& platform = fromStalagg ? STALAGG_PLATFORM : FEUGEN_PLATFORM;
    if (Distance(At(bot), platform.edge) > JUMP_YARDS)
        return walk.WalkTo(Position(platform.edge.x, platform.edge.y, PLATFORM_Z), MovementPriority::MOVEMENT_COMBAT,
                           true);

    return !WaitsForTank(bot) && walk.JumpTo(bot->GetMapId(), platform.landing.x, platform.landing.y, LANDING_Z,
                                             MovementPriority::MOVEMENT_FORCED);
}
}
