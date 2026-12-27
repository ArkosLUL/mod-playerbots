/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FourHorsemenZones.h"
#include "Creature.h"
#include "FourHorsemenBaiters.h"
#include "FourHorsemenStands.h"
#include "FourHorsemenTargets.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidDifficulty.h"
#include <algorithm>

namespace NaxxFourHorsemen
{
namespace
{
struct Margin
{
    float inside;
    float outside;
};

struct Rings
{
    float first;
    float step;
    int count;
};

constexpr Margin REAR_MARGIN = {3.5f, 4.5f};
constexpr Margin MELEE_MARGIN = {2.75f, 3.3f};
constexpr Rings REAR_RINGS = {4.6f, 2.0f, 4};
constexpr Rings TANK_RINGS = {1.5f, 0.7f, 4};
constexpr Rings MELEE_RINGS = {2.9f, 0.7f, 2};
constexpr int RING_TURNS = 16;
constexpr float STEP_TOLERANCE = 0.5f;
constexpr float NO_CIRCLING_YARDS = 5.0f;

constexpr float SHOOTER_YARDS = 31.0f;
constexpr float HEALER_SPREAD = 11.0f;
constexpr float TANK_COST = 3.0f;
constexpr float EYE_HEIGHT = 2.0f;

Margin MarginOf(Player* bot) { return StandsOff(bot) ? REAR_MARGIN : MELEE_MARGIN; }

bool InZone(FightView const& view, Point at, float yards)
{
    return std::any_of(view.zones.begin(), view.zones.end(),
                       [=](Creature* zone) { return Distance(At(zone), at) < yards; });
}

bool Sees(Player* bot, Point from, Point to, float toZ)
{
    return bot->GetMap()->isInLineOfSight(from.x, from.y, bot->GetPositionZ() + bot->GetCollisionHeight(), to.x, to.y,
                                          toZ + EYE_HEIGHT, bot->GetPhaseMask(), LINEOFSIGHT_ALL_CHECKS,
                                          VMAP::ModelIgnoreFlags::Nothing);
}

bool KeepsJob(Player* bot, Point home, Point spot)
{
    if (Creature* bait = BaitOf(bot))
        return Distance(At(bait), spot) <= SHOOTER_YARDS && Sees(bot, spot, At(bait), bait->GetPositionZ()) &&
               (!IsRaid25Man(bot) || Sees(bot, spot, MIDDLE, MIDDLE_Z));

    if (PlayerbotAI::IsHeal(bot))
        return Distance(home, spot) <= HEALER_SPREAD;

    Unit* target = HorsemenTarget(bot);
    if (!target)
        return true;

    if (!StandsOff(bot))
        return Distance(At(target), spot) <= bot->GetMeleeRange(target) - STEP_TOLERANCE;

    return Distance(At(target), spot) <= SHOOTER_YARDS && Sees(bot, spot, At(target), target->GetPositionZ());
}

std::vector<Point> SpotsAround(Point centre, Rings const& rings)
{
    std::vector<Point> spots;
    for (int ring = 0; ring < rings.count; ++ring)
        for (int turn = 0; turn < RING_TURNS; ++turn)
            spots.push_back(Ahead(centre, turn * 2.0f * RAID_PI / RING_TURNS, rings.first + ring * rings.step));

    return spots;
}

std::optional<Point> StepSpot(Player* bot, Point home)
{
    FightView const& view = ViewOf(bot);
    bool const tanks = PlayerbotAI::IsTank(bot);
    Unit* target = StandsOff(bot) ? nullptr : HorsemenTarget(bot);
    float const outside = MarginOf(bot).outside;
    auto const cost = [&](Point spot)
    { return Distance(At(bot), spot) + (tanks && target ? TANK_COST * Distance(At(target), spot) : 0.0f); };
    auto const clear = [&](Point spot) { return !InZone(view, spot, outside); };

    std::vector<Point> around = SpotsAround(home, REAR_RINGS);
    around.push_back(home);
    std::vector<Point> const spots =
        target ? SpotsAround(At(target), tanks ? TANK_RINGS : MELEE_RINGS) : around;
    std::optional<Point> const best =
        CheapestStand(spots, cost, [&](Point spot) { return clear(spot) && KeepsJob(bot, home, spot); });
    return best ? best : CheapestStand(around, cost, clear);
}
}

std::optional<Stand> ZoneStep(Player* bot)
{
    auto const& steps = HorsemenStateOf(bot).steps;
    auto const step = Fighting(bot) ? steps.find(bot->GetGUID()) : steps.end();
    return step == steps.end() ? std::nullopt : std::optional<Stand>(step->second);
}

bool ZoneAtTarget(Player* bot)
{
    Unit* target = Fighting(bot) ? HorsemenTarget(bot) : nullptr;
    return target && InZone(ViewOf(bot), At(target), NO_CIRCLING_YARDS);
}

void UpdateStep(HorsemenState& state, Player* bot)
{
    FightView const& view = ViewOf(bot);
    Margin const margin = MarginOf(bot);
    std::optional<Stand> const home = HomeOf(bot);
    Point const base = home ? home->at : At(bot);
    bool const standsThere = !home || Distance(At(bot), base) <= home->tolerance;
    bool const due = InZone(view, base, margin.inside) || (standsThere && InZone(view, At(bot), margin.inside));

    auto const known = state.steps.find(bot->GetGUID());
    bool const stays = known != state.steps.end() && !home && InZone(view, At(bot), margin.outside);
    if (!due && !stays)
    {
        state.steps.erase(bot->GetGUID());
        return;
    }

    if (known != state.steps.end() && !InZone(view, known->second.at, margin.inside) &&
        KeepsJob(bot, base, known->second.at))
        return;

    std::optional<Point> const spot = StepSpot(bot, base);
    if (spot)
        state.steps[bot->GetGUID()] = Stand{*spot, STEP_TOLERANCE, true, std::nullopt};
    else
        state.steps.erase(bot->GetGUID());
}
}
