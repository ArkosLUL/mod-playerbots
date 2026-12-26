/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrSoak.h"

#include <algorithm>

#include "TwinValkyrCamp.h"
#include "TwinValkyrState.h"
#include "TwinValkyrWalks.h"

namespace ToCTwinValkyr
{
namespace
{
constexpr float SOAK_ARRIVED = 0.8f;

TwinValkyrSoakPlanner::Field FieldOf(TwinValkyrState const& state)
{
    TwinFight const& fight = state.fight;
    TwinColour const colour = SoakColourOf(fight.pull);

    TwinValkyrSoakPlanner::Field field;
    field.stack = Flat(CampStackSpot(fight.pull.camp));
    TwinValkyrSoakPlanner::Path const wall = TwinValkyrSoakPlanner::LineOf(Flat(ARENA_CENTER), field.stack);
    field.wall = {wall.dx, wall.dy};

    for (TwinOrb const& orb : fight.orbs)
        if (orb.colour == colour && orb.speed > 0.0f)
            field.orbs.push_back(orb);

    for (TwinAlly const& ally : fight.allies)
        if (ally.essence != colour)
            field.blockers.push_back(ally.at);

    if (fight.vortex == TwinColour::None || fight.vortex == colour)
        for (ObjectGuid const& guid : fight.soakers)
        {
            auto const ally = std::ranges::find(fight.allies, guid, &TwinAlly::guid);
            if (ally != fight.allies.end() && ally->essence == colour)
                field.soakers.push_back({guid.GetRawValue(), ally->at, ally->speed});
        }

    for (auto const& [soaker, orb] : state.soak)
        if (auto const spot = fight.soakSpots.find(soaker); spot != fight.soakSpots.end())
            field.held.push_back({soaker.GetRawValue(), orb.GetRawValue(), Flat(spot->second)});

    return field;
}
}

void PlanSoaks(TwinValkyrState& state)
{
    TwinFight& fight = state.fight;
    std::vector<TwinValkyrSoakPlanner::Job> jobs;
    if (fight.pull.engaged && !fight.soakers.empty())
        jobs = TwinValkyrSoakPlanner::Plan(FieldOf(state));

    float const z = CampStackSpot(fight.pull.camp).GetPositionZ();
    std::unordered_map<ObjectGuid, Position> spots;
    for (TwinValkyrSoakPlanner::Job const& job : jobs)
    {
        ObjectGuid const soaker(job.soaker);
        state.soak.Set(soaker, ObjectGuid(job.orb));
        spots[soaker] = Position(job.spot.x, job.spot.y, z);
    }

    GuidVector dropped;
    for (auto const& [soaker, orb] : state.soak)
        if (!spots.contains(soaker))
            dropped.push_back(soaker);

    for (ObjectGuid const& soaker : dropped)
        state.soak.erase(soaker);

    fight.soakSpots = std::move(spots);
}

Position const* SoakWalk(Player* bot)
{
    TwinFight const& fight = FightOf(bot);
    auto const spot = fight.soakSpots.find(bot->GetGUID());
    if (spot == fight.soakSpots.end() || !bot->IsAlive() || bot->GetExactDist2d(spot->second) <= SOAK_ARRIVED)
        return nullptr;

    return &spot->second;
}

bool SoakOrb(RaidWalkAction& walk, Player* bot)
{
    Position const* spot = SoakWalk(bot);
    if (!spot)
        return false;

    StopPinningCast(bot, true);
    return GoTo(walk, bot, CampFloor(bot, *spot), {.exact = true, .dropOther = true});
}
}
