/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrOrbs.h"

#include <algorithm>
#include <limits>

#include "EncounterHelpers.h"
#include "TwinValkyrEssence.h"
#include "TwinValkyrState.h"
#include "TwinValkyrVortex.h"
#include "TwinValkyrWalks.h"

namespace ToCTwinValkyr
{
namespace
{
using TwinValkyrSoakPlanner::LineOf;
using TwinValkyrSoakPlanner::Path;
using TwinValkyrSoakPlanner::SegmentGap;

constexpr float TWIN_ORB_TRIGGER_RADIUS = 3.0f;
constexpr float ORB_CAST_CLIP_MARGIN = 0.5f;
constexpr float ORB_CATCH_PATH = 2.5f;
constexpr float ORB_PULSE_STRIDE = 3.5f;
constexpr float ORB_HORIZON = 7.0f;
constexpr float SPLASH_ALLY_RADIUS = 7.0f;
constexpr float DODGE_SEARCH_CLEARANCE = 5.0f;
constexpr float DODGE_SEARCH_RADIUS = 12.0f;
constexpr uint32 DODGE_SPOT_LATCH_MS = 1000;
constexpr uint32 PASS_HORIZON_MS = 1500;
constexpr uint32 STEP_HORIZON_MS = 2500;
constexpr uint32 PASS_STEP_MS = 100;

std::optional<float> Enters(Path const& path, Point centre, float radius)
{
    return Distance(path.from, centre) <= radius ? 0.0f : TwinValkyrSoakPlanner::Entry(path, centre, radius);
}

bool CaughtFirst(Player* bot, TwinOrb const& orb)
{
    if (orb.speed <= 0.0f)
        return false;

    Path const path = LineOf(orb.at, orb.to);
    std::optional<float> const reach = Enters(path, At(bot), TWIN_ORB_DODGE_CLEARANCE);
    auto const catches = [&](TwinAlly const& ally)
    {
        if (ally.guid == bot->GetGUID() || ally.essence != orb.colour ||
            SegmentGap(ally.at, orb.at, orb.to) > ORB_CATCH_PATH)
            return false;

        std::optional<float> const caught = Enters(path, ally.at, TWIN_ORB_TRIGGER_RADIUS);
        if (!caught || (reach && *caught + ORB_PULSE_STRIDE >= *reach))
            return false;

        return SegmentGap(At(bot), path.At(*caught), path.At(std::min(*caught + ORB_PULSE_STRIDE, path.length))) >=
               TWIN_ORB_SAFE_PASS;
    };
    return std::ranges::any_of(FightOf(bot).allies, catches);
}

bool SplashesAlly(Player* bot, TwinColour held)
{
    return std::ranges::any_of(FightOf(bot).allies,
                               [&](TwinAlly const& ally)
                               {
                                   return ally.guid != bot->GetGUID() && ally.essence != held &&
                                          Distance(At(bot), ally.at) <= SPLASH_ALLY_RADIUS;
                               });
}

std::vector<OrbHazard> const& HazardsOf(Player* bot)
{
    TwinView& view = ViewOf(bot);
    return Once(view.hazards,
                [&]
                {
                    std::vector<OrbHazard> hazards;
                    for (TwinOrb const* orb : Threats(bot, view.held))
                    {
                        Path const path = LineOf(orb->at, orb->to);
                        float const reach = std::min(path.length, ORB_HORIZON);
                        auto const add = [&](float along)
                        {
                            Point const at = path.At(along);
                            hazards.push_back({Position(at.x, at.y), orb->colour == view.held});
                        };
                        for (float along = 0.0f; along < reach; along += 1.0f)
                            add(along);

                        add(reach);
                    }
                    return hazards;
                });
}

bool SpotClear(Player* bot, Position const& spot, float clearance)
{
    return std::ranges::none_of(HazardsOf(bot), [&](OrbHazard const& hazard)
                                { return hazard.at.GetExactDist2d(spot) < clearance; });
}

float OrbPass(Player* bot, TwinOrb const& orb, Position const& to, uint32 horizonMs)
{
    Path const walk = LineOf(At(bot), Flat(to));
    Path const flight = LineOf(orb.at, orb.to);
    float const speed = bot->GetSpeed(MOVE_RUN);
    float closest = std::numeric_limits<float>::max();
    for (uint32 ms = 0; ms <= horizonMs; ms += PASS_STEP_MS)
    {
        float const seconds = ms / static_cast<float>(IN_MILLISECONDS);
        closest = std::min(closest, Distance(walk.At(std::min(speed * seconds, walk.length)),
                                             flight.At(std::min(orb.speed * seconds, flight.length))));
    }

    return closest;
}

std::optional<Position> DodgeSpot(Player* bot)
{
    std::vector<OrbHazard> const& hazards = HazardsOf(bot);
    std::vector<Position> points;
    for (OrbHazard const& hazard : hazards)
        points.push_back(hazard.at);

    Position const spot = EncounterHelpers::FindNearestPositionClearOfHazards(bot, points, DODGE_SEARCH_CLEARANCE,
                                                                              DODGE_SEARCH_RADIUS);
    if (spot == Position())
    {
        NoteDerived(bot, "tv.orb", "none");
        return std::nullopt;
    }

    auto const nearest = std::ranges::min_element(
        hazards, {}, [bot](OrbHazard const& hazard) { return bot->GetExactDist2d(hazard.at); });
    NoteDerived(bot, "tv.orb", nearest->splash ? "splash" : "wrong");
    return spot;
}

bool DodgeYields(Player* bot)
{
    TwinEssenceWant const want = NotedWant(bot);
    if (want.reason != TwinEssenceReason::Vortex || !ClickDue(bot, want))
        return false;

    Creature* portal = EssencePortalOf(bot, want.colour, true);
    return !portal || !VortexWalkFits(bot, bot->GetExactDist2d(portal));
}
}

TwinOrbs Threats(Player* bot, TwinColour held)
{
    TwinOrbs threats;
    std::optional<bool> splashes;
    for (TwinOrb const& orb : FightOf(bot).orbs)
        if (orb.colour == held ? Once(splashes, [&] { return SplashesAlly(bot, held); }) : !CaughtFirst(bot, orb))
            threats.push_back(&orb);

    return threats;
}

float ClosestPass(Player* bot, TwinOrbs const& orbs, Position const& to)
{
    float closest = std::numeric_limits<float>::max();
    for (TwinOrb const* orb : orbs)
        closest = std::min(closest, OrbPass(bot, *orb, to, PASS_HORIZON_MS));

    return closest;
}

bool OrbStepClear(Player* bot, Position const& to)
{
    TwinView const& view = ViewOf(bot);
    return std::ranges::none_of(view.fight->orbs,
                                [&](TwinOrb const& orb)
                                {
                                    return OrbPass(bot, orb, to, STEP_HORIZON_MS) <
                                           (orb.colour == view.held ? TWIN_ORB_DODGE_CLEARANCE : TWIN_ORB_SAFE_PASS);
                                });
}

bool OrbThreatens(Player* bot, float clearance) { return !SpotClear(bot, bot->GetPosition(), clearance); }

bool OrbIncoming(Player* bot) { return !DodgeYields(bot) && OrbThreatens(bot); }

bool DodgeOrb(RaidWalkAction& walk, Player* bot)
{
    if (bot->IsMovementPreventedByCasting() && OrbThreatens(bot, TWIN_ORB_TRIGGER_RADIUS + ORB_CAST_CLIP_MARGIN))
        bot->InterruptNonMeleeSpells(true);

    uint32 const now = getMSTime();
    TwinValkyrMine& mine = MineOf(bot);
    bool const kept = mine.dodgeMs && getMSTimeDiff(mine.dodgeMs, now) < DODGE_SPOT_LATCH_MS &&
                      SpotClear(bot, mine.dodgeSpot, TWIN_ORB_DODGE_CLEARANCE);
    if (!kept)
    {
        std::optional<Position> const spot = DodgeSpot(bot);
        mine.dodgeMs = 0;
        if (!spot)
            return false;

        mine.dodgeSpot = *spot;
    }

    mine.dodgeMs = now;
    return bot->GetExactDist2d(mine.dodgeSpot) > CONTACT_DISTANCE &&
           GoTo(walk, bot, mine.dodgeSpot, {.exact = true, .dropOther = true});
}
}
