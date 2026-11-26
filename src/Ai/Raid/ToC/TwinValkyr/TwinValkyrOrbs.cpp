/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrOrbs.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Group.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "Timer.h"
#include "ToCSharedHelpers.h"
#include "TwinValkyrEssence.h"
#include "TwinValkyrState.h"
#include "TwinValkyrVortex.h"

using namespace EncounterHelpers;
using namespace TrialOfTheCrusaderHelpers;

namespace ToCTwinValkyr
{
namespace
{
constexpr float TWIN_ORB_SAFE_PASS = TWIN_ORB_BLAST_RADIUS + 0.5f;
constexpr uint32 TWIN_ORB_PASS_HORIZON_MS = 1500;
constexpr uint32 TWIN_ORB_PASS_STEP_MS = 100;
constexpr uint32 TWIN_ORB_WAIT_MS = 3000;
constexpr uint32 TWIN_ORB_WAIT_GAP_MS = 2000;
constexpr float TWIN_HEAL_STOP_RANGE = 40.0f;
constexpr float TWIN_HEAL_STOP_PCT = 35.0f;

enum class OrbRule : uint8
{
    Wrong,
    Splash
};

struct OrbHazard
{
    Position point;
    OrbRule rule;
};

struct TwinAlly
{
    ObjectGuid guid;
    Position position;
    TwinColour essence = TwinColour::None;
};

bool OtherColourAllyNear(Player* bot, TwinColour colour, float radius)
{
    thread_local ToCGroupMemo<std::vector<TwinAlly>> memo;
    std::vector<TwinAlly> const& allies = memo.Get(bot, [bot](std::vector<TwinAlly>& out)
    {
        Group* group = bot->GetGroup();
        if (!group)
            return;

        for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
        {
            Player* member = ref->GetSource();
            if (member && member->IsAlive() && member->IsInMap(bot))
                out.push_back({member->GetGUID(), member->GetPosition(), EssenceOf(member)});
        }
    });

    for (TwinAlly const& ally : allies)
        if (ally.guid != bot->GetGUID() && ally.essence != colour && bot->GetExactDist2d(ally.position) <= radius)
            return true;

    return false;
}

void AppendOrbPath(TwinOrb const& orb, OrbRule rule, std::vector<OrbHazard>& hazards)
{
    float const dx = orb.destination.GetPositionX() - orb.position.GetPositionX();
    float const dy = orb.destination.GetPositionY() - orb.position.GetPositionY();
    float const length = std::sqrt(dx * dx + dy * dy);
    float const reach = std::min(length, TWIN_ORB_HORIZON);

    auto const pointAt = [&](float along)
    {
        float const scale = length > 0.0f ? along / length : 0.0f;
        return Position(orb.position.GetPositionX() + dx * scale, orb.position.GetPositionY() + dy * scale,
                        orb.position.GetPositionZ());
    };

    for (float along = 0.0f; along < reach; along += 1.0f)
        hazards.push_back({pointAt(along), rule});

    hazards.push_back({pointAt(reach), rule});
}

std::vector<OrbHazard> OrbHazards(PlayerbotAI* botAI)
{
    std::vector<OrbHazard> hazards;
    TwinValkyrState const* state = StateOf(botAI);
    if (!state || state->orbs.empty())
        return hazards;

    Player* bot = botAI->GetBot();
    TwinColour const held = EssenceOf(bot);
    bool splashChecked = false;
    bool splash = false;
    for (TwinOrb const& orb : state->orbs)
    {
        if (held == TwinColour::None || orb.colour != held)
        {
            AppendOrbPath(orb, OrbRule::Wrong, hazards);
            continue;
        }

        if (!splashChecked)
        {
            splash = OtherColourAllyNear(bot, held, TWIN_ORB_SPLASH_ALLY_RADIUS);
            splashChecked = true;
        }

        if (splash)
            AppendOrbPath(orb, OrbRule::Splash, hazards);
    }

    return hazards;
}

float ClosestOrbPass(Player* bot, TwinValkyrState const& state, Position const& to, TwinColour held)
{
    float const fromX = bot->GetPositionX();
    float const fromY = bot->GetPositionY();
    float const walk = bot->GetExactDist2d(to);
    float const walkX = walk > 0.0f ? (to.GetPositionX() - fromX) / walk : 0.0f;
    float const walkY = walk > 0.0f ? (to.GetPositionY() - fromY) / walk : 0.0f;
    float const speed = bot->GetSpeed(MOVE_RUN);

    float closest = std::numeric_limits<float>::max();
    bool splashChecked = false;
    bool splash = false;
    for (TwinOrb const& orb : state.orbs)
    {
        if (held != TwinColour::None && orb.colour == held)
        {
            if (!splashChecked)
            {
                splash = OtherColourAllyNear(bot, held, TWIN_ORB_SPLASH_ALLY_RADIUS);
                splashChecked = true;
            }

            if (!splash)
                continue;
        }

        float const flight = orb.position.GetExactDist2d(orb.destination);
        float const flyX =
            flight > 0.0f ? (orb.destination.GetPositionX() - orb.position.GetPositionX()) / flight : 0.0f;
        float const flyY =
            flight > 0.0f ? (orb.destination.GetPositionY() - orb.position.GetPositionY()) / flight : 0.0f;
        for (uint32 ms = 0; ms <= TWIN_ORB_PASS_HORIZON_MS; ms += TWIN_ORB_PASS_STEP_MS)
        {
            float const seconds = ms / static_cast<float>(IN_MILLISECONDS);
            float const walked = std::min(speed * seconds, walk);
            float const flown = std::min(orb.speed * seconds, flight);
            float const dx = fromX + walkX * walked - (orb.position.GetPositionX() + flyX * flown);
            float const dy = fromY + walkY * walked - (orb.position.GetPositionY() + flyY * flown);
            closest = std::min(closest, std::hypot(dx, dy));
        }
    }

    return closest;
}

bool CriticalAllyNear(Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsAlive() && member->IsInMap(bot) && member->GetHealthPct() < TWIN_HEAL_STOP_PCT &&
            bot->GetExactDist2d(member) <= TWIN_HEAL_STOP_RANGE)
            return true;
    }

    return false;
}

char const* WaitName(TwinWalkWait wait)
{
    switch (wait)
    {
        case TwinWalkWait::Orb:
            return "orb";
        case TwinWalkWait::Swap:
            return "swap";
        case TwinWalkWait::Heal:
            return "heal";
        default:
            return "none";
    }
}

TwinWalkWait DecideWalkWait(PlayerbotAI* botAI, TwinValkyrState const& state, Position const& to,
                            TwinEssenceReason reason, TwinColour swap, TwinWaitBudget& budget)
{
    Player* bot = botAI->GetBot();
    if (reason == TwinEssenceReason::Vortex && !VortexWalkFits(botAI, state, bot->GetExactDist2d(to)))
        return TwinWalkWait::None;

    TwinColour const held = EssenceOf(bot);
    float const stand = ClosestOrbPass(bot, state, bot->GetPosition(), held);
    bool const homeward = swap == TwinColour::None &&
                          (reason == TwinEssenceReason::Base || reason == TwinEssenceReason::None);
    if (homeward && stand >= TWIN_ORB_SAFE_PASS && PlayerbotAI::IsHeal(bot) && CriticalAllyNear(bot))
        return TwinWalkWait::Heal;

    float const moved = swap != TwinColour::None ? ClosestOrbPass(bot, state, bot->GetPosition(), swap)
                                                  : ClosestOrbPass(bot, state, to, held);
    if (moved >= TWIN_ORB_SAFE_PASS || moved >= stand || !budget.Allow(getMSTime()))
        return TwinWalkWait::None;

    return swap != TwinColour::None ? TwinWalkWait::Swap : TwinWalkWait::Orb;
}
}

bool TwinWaitBudget::Allow(uint32 now)
{
    if (!lastMs || getMSTimeDiff(lastMs, now) > TWIN_ORB_WAIT_GAP_MS)
        sinceMs = now;

    lastMs = now;
    return getMSTimeDiff(sinceMs, now) <= TWIN_ORB_WAIT_MS;
}

bool TwinOrbSpotClear(PlayerbotAI* botAI, Position const& spot, float clearance)
{
    for (OrbHazard const& hazard : OrbHazards(botAI))
        if (hazard.point.GetExactDist2d(spot) < clearance)
            return false;

    return true;
}

bool TwinOrbThreatens(PlayerbotAI* botAI, float clearance)
{
    return botAI && !TwinOrbSpotClear(botAI, botAI->GetBot()->GetPosition(), clearance);
}

bool FindTwinOrbDodgeSpot(PlayerbotAI* botAI, Position& spot)
{
    if (!botAI)
        return false;

    Player* bot = botAI->GetBot();
    std::vector<OrbHazard> const hazards = OrbHazards(botAI);

    std::vector<Position> points;
    points.reserve(hazards.size());
    OrbRule nearestRule = OrbRule::Wrong;
    float nearest = 0.0f;
    for (OrbHazard const& hazard : hazards)
    {
        points.push_back(hazard.point);

        float const distance = bot->GetExactDist2d(hazard.point);
        if (points.size() == 1 || distance < nearest)
        {
            nearest = distance;
            nearestRule = hazard.rule;
        }
    }

    Position const candidate = FindNearestPositionClearOfHazards(bot, points, TWIN_ORB_DODGE_SEARCH_CLEARANCE,
                                                                 TWIN_ORB_DODGE_SEARCH_RADIUS);
    if (candidate == Position())
    {
        RaidObs::NoteDerived(bot, "tv.orb", "none");
        return false;
    }

    RaidObs::NoteDerived(bot, "tv.orb", nearestRule == OrbRule::Splash ? "splash" : "wrong");
    spot = candidate;
    return true;
}

TwinWalkWait TwinValkyrWalkWait(PlayerbotAI* botAI, Position const& to, TwinEssenceReason reason, TwinColour swap,
                                TwinWaitBudget& budget)
{
    TwinValkyrState const* state = botAI ? StateOf(botAI) : nullptr;
    if (!state)
        return TwinWalkWait::None;

    TwinWalkWait const wait = DecideWalkWait(botAI, *state, to, reason, swap, budget);
    RaidObs::NoteDerived(botAI->GetBot(), "tv.wait", WaitName(wait));
    return wait;
}

bool TwinValkyrDodgeYields(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    TwinValkyrState const* state = bot ? StateOf(botAI) : nullptr;
    if (!state)
        return false;

    TwinEssenceWant const want = GetWantedEssence(botAI);
    if (want.reason != TwinEssenceReason::Vortex || !TwinEssenceGossipDue(bot, want))
        return false;

    Creature* portal = GetEssencePortal(bot, want.colour);
    return !portal || !VortexWalkFits(botAI, *state, bot->GetExactDist2d(portal));
}
}
