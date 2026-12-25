/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AuriayaPositions.h"

#include <algorithm>
#include <limits>
#include <tuple>

#include "Map.h"
#include "RaidCombatHelpers.h"

namespace UldAuriaya
{
namespace
{
constexpr float ULDUAR_AURIAYA_NEAR_RADIUS = 263.0f;
constexpr float SOAK_TARGET_DISTANCES[] = {12.0f, 16.0f, 20.0f, 24.0f};
constexpr int SOAK_STEPS_PER_SIDE = 4;
constexpr int ESCAPE_DIRECTIONS = 8;
constexpr float ESCAPE_STEP = 3.0f;
constexpr float FLOOR_CLIP = 1.0f;

using Pools = std::vector<Creature*>;

struct Spot
{
    Point at;
    float walk = 0.0f;
    int inPool = 0;
    int touching = 0;
};

struct SoakPick
{
    Position at;
    bool boxed = false;
};

float PoolRoom(Pools const& pools, Point at)
{
    float room = std::numeric_limits<float>::max();
    for (Creature* pool : pools)
        room = std::min(room, Distance(At(pool), at));

    return room;
}

Spot SpotAt(WorldObject const* walker, Pools const& pools, Point at)
{
    Spot spot{at, Distance(At(walker), at)};
    for (Creature* pool : pools)
    {
        float const distance = Distance(At(pool), at);
        spot.inPool += distance < ULDUAR_AURIAYA_SEEPING_ESSENCE_RADIUS;
        spot.touching += distance < ULDUAR_AURIAYA_ESSENCE_CLEARANCE;
    }
    return spot;
}

std::optional<Position> FloorAt(WorldObject const* walker, Point at, float z)
{
    Point end = at;
    if (!walker->GetMap()->CheckCollisionAndGetValidCoords(walker, walker->GetPositionX(), walker->GetPositionY(),
                                                           walker->GetPositionZ(), end.x, end.y, z) ||
        Distance(end, at) > FLOOR_CLIP)
        return std::nullopt;

    return Position(end.x, end.y, z);
}

int StationIndex(Pools const& pools)
{
    auto const room = [&](Position const& spot)
    {
        return std::min(PoolRoom(pools, {spot.GetPositionX(), spot.GetPositionY()}),
                        ULDUAR_AURIAYA_STATION_FOUL_RADIUS);
    };
    return std::ranges::max_element(ULDUAR_AURIAYA_MAINTANK_SPOTS, {}, room) - ULDUAR_AURIAYA_MAINTANK_SPOTS;
}

float SoakAxis(Creature* boss)
{
    Unit* victim = boss->GetVictim();
    return victim && victim != boss ? Bearing(At(boss), At(victim)) : boss->GetOrientation();
}

bool InSoakBand(Creature* boss, Point at)
{
    float const distance = Distance(At(boss), at);
    return distance >= ULDUAR_AURIAYA_SOAK_STAY_MIN && distance <= ULDUAR_AURIAYA_SOAK_STAY_MAX &&
           InArc({At(boss), SoakAxis(boss)}, at, ULDUAR_AURIAYA_SOAK_STAY_ARC_DEG);
}

std::optional<SoakPick> PickSoakSpot(WorldObject const* walker, AuriayaView const& view)
{
    std::vector<Spot> spots;
    for (int step = -SOAK_STEPS_PER_SIDE; step <= SOAK_STEPS_PER_SIDE; ++step)
        for (float distance : SOAK_TARGET_DISTANCES)
            spots.push_back(SpotAt(
                walker, view.pools,
                Ahead(At(view.boss),
                      SoakAxis(view.boss) + step * ULDUAR_AURIAYA_SOAK_TARGET_HALF_ANGLE / SOAK_STEPS_PER_SIDE,
                      distance)));

    std::ranges::sort(spots, {}, [](Spot const& spot)
                      { return std::make_tuple(spot.touching > 0, spot.inPool, spot.walk); });
    for (Spot const& spot : spots)
        if (std::optional<Position> const floor = FloorAt(walker, spot.at, view.boss->GetPositionZ()))
            return SoakPick{*floor, spot.touching > 0};

    return std::nullopt;
}

std::optional<Position> FindSoakSpot(Player* bot)
{
    AuriayaView const& view = ViewOf(bot);
    if (!InPool(bot) && (view.boss->isMoving() || InSoakBand(view.boss, At(bot))))
    {
        NoteDerived(bot, "auriaya.soak", "hold");
        return bot->GetPosition();
    }

    std::optional<SoakPick> const pick = PickSoakSpot(bot, view);
    NoteDerived(bot, "auriaya.soak", !pick ? "none" : pick->boxed ? "boxed" : "move");
    return pick ? std::optional<Position>(pick->at) : std::nullopt;
}

Stand StandOn(Position const& at, float tolerance, bool forced = false)
{
    return {{at.GetPositionX(), at.GetPositionY()}, tolerance, forced, at.GetPositionZ()};
}

std::optional<Stand> AnchorOf(Player* bot)
{
    if (PlayerbotAI::IsMainTank(bot))
    {
        int const station = StationIndex(ViewOf(bot).pools);
        NoteDerived(bot, "auriaya.station", std::to_string(station));
        return StandOn(ULDUAR_AURIAYA_MAINTANK_SPOTS[station], ULDUAR_AURIAYA_MAINTANK_SPOT_TOLERANCE);
    }

    if (!PlayerbotAI::IsRanged(bot))
        return std::nullopt;

    std::optional<Position> const soak = Once(ViewOf(bot).soak, [bot] { return FindSoakSpot(bot); });
    return soak ? std::optional<Stand>(StandOn(*soak, ULDUAR_AURIAYA_SOAK_SPOT_TOLERANCE)) : std::nullopt;
}

std::optional<Position> NearestGroundOff(Player* bot, Pools const& pools, Point center)
{
    std::vector<Point> points{At(bot), center};
    for (int i = 0; i < ESCAPE_DIRECTIONS; ++i)
        for (float distance = ESCAPE_STEP; distance <= ULDUAR_AURIAYA_ESSENCE_LEASH; distance += ESCAPE_STEP)
            points.push_back(Ahead(At(bot), i * 2.0f * RAID_PI / ESCAPE_DIRECTIONS, distance));

    std::vector<Spot> spots;
    for (Point const& at : points)
        if (Distance(center, at) <= ULDUAR_AURIAYA_ESSENCE_LEASH)
            spots.push_back(SpotAt(bot, pools, at));

    std::ranges::sort(spots, {}, [](Spot const& spot)
                      { return std::make_tuple(spot.inPool, spot.touching, spot.walk); });
    for (Spot const& spot : spots)
    {
        if (spot.walk < 0.5f)
            return bot->GetPosition();

        if (std::optional<Position> const floor = FloorAt(bot, spot.at, bot->GetPositionZ()))
            return floor;
    }
    return std::nullopt;
}
}

bool NearHerRoom(Player* bot)
{
    return bot->GetExactDist(ULDUAR_AURIAYA_MAINTANK_SPOTS[0]) <= ULDUAR_AURIAYA_NEAR_RADIUS;
}

bool BelowFloor(Player* bot)
{
    return bot->GetPositionZ() < ULDUAR_AURIAYA_AXIS_Z_PATHING_ISSUE_DETECT && ViewOf(bot).boss;
}

bool ReturnToFloor(Player* bot)
{
    if (!BelowFloor(bot))
        return false;

    AuriayaView const& view = ViewOf(bot);
    std::optional<Position> spot;
    if (PlayerbotAI::IsMainTank(bot))
        spot = ULDUAR_AURIAYA_MAINTANK_SPOTS[StationIndex(view.pools)];
    else if (PlayerbotAI::IsRanged(bot))
        if (std::optional<SoakPick> const pick = PickSoakSpot(view.boss, view))
            spot = pick->at;

    if (spot)
        spot->SetOrientation(bot->GetOrientation());
    else if (Player* leader = GetRaidLeaderOnInstance(AiOf(bot)); leader && leader != bot)
        spot = leader->GetPosition();
    else
        return false;

    bot->NearTeleportTo(*spot);
    return true;
}

bool VetoReachBelowFloor(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    Unit* target = action->GetTarget();
    if (!target)
        return false;

    float z = target->GetPositionZ();
    bot->UpdateAllowedPositionZ(target->GetPositionX(), target->GetPositionY(), z);
    return z < ULDUAR_AURIAYA_AXIS_Z_PATHING_ISSUE_DETECT;
}

bool InPool(Player* bot) { return PoolRoom(ViewOf(bot).pools, At(bot)) < ULDUAR_AURIAYA_SEEPING_ESSENCE_RADIUS; }

std::optional<Stand> PoolEscape(Player* bot)
{
    if (!InPool(bot))
        return std::nullopt;

    AuriayaView const& view = ViewOf(bot);
    std::optional<Stand> const anchor = AnchorOf(bot);
    if (anchor && PoolRoom(view.pools, anchor->at) >= ULDUAR_AURIAYA_ESSENCE_CLEARANCE)
        return Stand{anchor->at, 1.0f, true, anchor->z};

    std::optional<Position> const ground = NearestGroundOff(bot, view.pools, anchor ? anchor->at : At(view.boss));
    return ground ? std::optional<Stand>(StandOn(*ground, 1.0f, true)) : std::nullopt;
}

std::optional<Stand> AnchorWalk(Player* bot)
{
    bool const anchored = PlayerbotAI::IsMainTank(bot) || PlayerbotAI::IsRanged(bot);
    if (!anchored || !Engaged(bot) || InPool(bot))
        return std::nullopt;

    std::optional<Stand> const anchor = AnchorOf(bot);
    bool const due = anchor &&
                     PoolRoom(ViewOf(bot).pools, anchor->at) >= ULDUAR_AURIAYA_SEEPING_ESSENCE_RADIUS &&
                     Distance(At(bot), anchor->at) > anchor->tolerance;
    return due ? anchor : std::nullopt;
}
}
