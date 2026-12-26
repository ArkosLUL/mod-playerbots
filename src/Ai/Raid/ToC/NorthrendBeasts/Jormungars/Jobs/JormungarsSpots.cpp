/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JormungarsSpots.h"

#include <initializer_list>
#include <limits>

namespace ToCNorthrendBeasts
{
namespace
{
constexpr std::array<char const*, 12> REASON_NAMES = {"none",  "cure",  "run",  "pool",   "spray", "bile",
                                                      "sweep", "clump", "spew", "spread", "melee", "reach"};
constexpr std::array<char const*, 11> TIER_NAMES = {"stand",  "full",    "pair",   "nospread", "partner", "direct",
                                                    "detour", "partial", "escape", "loose",    "cross"};
constexpr float REACH_SEARCH_SLACK = 0.05f;
constexpr uint32 CURE_BEARINGS = 16;
constexpr float CURE_BEARING_STEP = 2.0f * RAID_PI / CURE_BEARINGS;
constexpr float CURE_DIRECT_INSET = 1.0f;
constexpr float CURE_DETOUR_STEP = 6.0f;
constexpr float CURE_PARTIAL_STEP = 25.0f;
constexpr float CURE_PARTIAL_TURN = RAID_PI / 8.0f;

Circles CirclesFor(WormPlan const& plan, uint8 uses, uint8 without = 0)
{
    Circles circles = {{plan.ground.from, 0.0f}};
    for (WormCircle const& circle : plan.circles)
        if ((circle.uses & uses) && !(circle.uses & without))
            circles.emplace_back(circle.centre, circle.clearance);

    return circles;
}

std::vector<Position> CureStands(WormPlan const& plan)
{
    auto const& [partner, reach] = *plan.ground.partner;
    std::vector<Position> stands;
    for (uint32 bearing = 0; bearing < CURE_BEARINGS; ++bearing)
        stands.push_back(Offset(partner, CURE_BEARING_STEP * bearing, reach - CURE_DIRECT_INSET));

    return stands;
}

std::optional<Position> DirectCureSpot(WormPlan const& plan)
{
    std::vector<Position> stands = CureStands(plan);
    std::ranges::stable_sort(stands, {}, [&plan](Position const& stand)
                             { return plan.ground.from.GetExactDist2d(stand); });
    auto const stand = std::ranges::find_if(stands, [&plan](Position const& at)
                                            { return !UnsafeCause(plan, at, plan.urgent); });
    return stand != stands.end() ? std::optional(*stand) : std::nullopt;
}

std::optional<Position> DetourCureSpot(WormPlan const& plan, Circles const& hard, SpotTest const& flees)
{
    std::vector<Position> ends = CureStands(plan);
    Circles const urgent = CirclesFor(plan, USE_URGENT);
    std::erase_if(ends, [&urgent](Position const& end) { return !ClearOf(urgent, end); });

    std::optional<Position> spot;
    float shortest = std::numeric_limits<float>::max();
    for (uint32 bearing = 0; bearing < CURE_BEARINGS && !ends.empty(); ++bearing)
        for (float leg = CURE_DETOUR_STEP; leg <= WORM_SEARCH_RADIUS && leg < shortest; leg += CURE_DETOUR_STEP)
        {
            Position const via = Offset(plan.ground.from, CURE_BEARING_STEP * bearing, leg);
            if (!ClearOf(hard, via) || !flees(via.GetPositionX(), via.GetPositionY()))
                continue;

            for (Position const& end : ends)
                if (float const walk = leg + via.GetExactDist2d(end);
                    walk < shortest && !SpotFailure(plan.ground, via, end, false))
                {
                    spot = via;
                    shortest = walk;
                }
        }

    return spot;
}

std::optional<Position> PartialCureSpot(WormPlan const& plan, Circles const& hard, SpotTest const& flees)
{
    Position const& from = plan.ground.from;
    Position const& partner = plan.ground.partner->first;
    if (from.GetExactDist2d(partner) > WORM_SEARCH_RADIUS)
        for (float const turn : {0.0f, 1.0f, -1.0f, 2.0f, -2.0f})
        {
            Position const step = Offset(from, from.GetAngle(&partner) + turn * CURE_PARTIAL_TURN, CURE_PARTIAL_STEP);
            if (ClearOf(hard, step) && flees(step.GetPositionX(), step.GetPositionY()))
                return step;
        }

    return {};
}
}

char const* Name(WormReason reason) { return REASON_NAMES[static_cast<std::size_t>(reason)]; }

char const* Name(WormTier tier) { return TIER_NAMES[static_cast<std::size_t>(tier)]; }

char const* UnsafeCause(WormPlan const& plan, Position const& spot, bool fleeing, bool crossing)
{
    for (WormCircle const& circle : plan.circles)
        if ((circle.uses & USE_URGENT) && circle.centre.GetExactDist2d(spot) < circle.clearance)
            return Name(circle.reason);

    return SpotFailure(plan.ground, plan.ground.from, spot, fleeing, crossing);
}

std::optional<WormSpot> FindWormSpot(Player* bot, WormPlan const& plan)
{
    WormGround const& ground = plan.ground;
    SpotTest const holds = [&](float x, float y) { return !SpotFailure(ground, ground.from, {x, y}, false); };
    SpotTest const fits = [&](float x, float y)
    { return holds(x, y) && Reaches(plan.reach, {x, y}, REACH_SEARCH_SLACK); };
    SpotTest const flees = [&](float x, float y) { return !SpotFailure(ground, ground.from, {x, y}, true); };
    SpotTest const crosses = [&](float x, float y) { return !SpotFailure(ground, ground.from, {x, y}, true, true); };

    auto const found = [&plan](std::optional<Position> const& at, WormTier tier)
    { return at ? std::optional(WormSpot{*at, plan.reason, tier}) : std::nullopt; };
    constexpr uint8 all = USE_HARD | USE_SPREAD;
    if (plan.stand && ClearOf(CirclesFor(plan, all), *plan.stand) &&
        fits(plan.stand->GetPositionX(), plan.stand->GetPositionY()))
        return found(plan.stand, WormTier::Stand);

    struct Attempt
    {
        bool due;
        uint8 uses;
        uint8 without;
        SpotTest const& accept;
        WormTier tier;
    };
    HazardSweepCache sweep;
    auto const search = [&](std::initializer_list<Attempt> attempts) -> std::optional<WormSpot>
    {
        for (Attempt const& attempt : attempts)
            if (attempt.due)
                if (auto const spot = found(ClearSpot(bot, CirclesFor(plan, attempt.uses, attempt.without),
                                                      WORM_SEARCH_RADIUS, &plan.preferNear, attempt.accept, sweep),
                                            attempt.tier))
                    return spot;

        return {};
    };

    uint8 given = 0;
    for (WormCircle const& circle : plan.circles)
        given |= circle.uses;
    constexpr uint8 escape = USE_URGENT | USE_ESCAPE;
    bool const loosens = plan.urgent && (given & USE_CLEAN);
    bool const cures = plan.reason == WormReason::Cure || plan.reason == WormReason::Run;
    if (auto const spot = search({{plan.escapeFirst, escape, 0, flees, WormTier::Escape},
                                  {true, all, 0, fits, WormTier::Full},
                                  {(given & USE_PAIR) != 0, all, USE_PAIR, fits, WormTier::Pair},
                                  {!plan.spreadStrict && (given & USE_SPREAD), USE_HARD, 0, fits, WormTier::NoSpread},
                                  {cures, USE_HARD, 0, holds, WormTier::Partner},
                                  {plan.urgent && !plan.escapeFirst, escape, 0, flees, WormTier::Escape},
                                  {loosens, escape, USE_CLEAN, flees, WormTier::Loose}}))
        return spot;

    if (cures)
    {
        Circles const hard = CirclesFor(plan, USE_HARD);
        if (auto const spot = found(DirectCureSpot(plan), WormTier::Direct))
            return spot;
        if (auto const spot = found(DetourCureSpot(plan, hard, flees), WormTier::Detour))
            return spot;
        if (auto const spot = found(PartialCureSpot(plan, hard, flees), WormTier::Partial))
            return spot;
    }

    return search({{plan.urgent, escape, 0, crosses, WormTier::Cross},
                   {loosens, escape, USE_CLEAN, crosses, WormTier::Cross}});
}
}
