/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesVortex.h"

#include <algorithm>
#include <cmath>
#include <tuple>
#include <utility>
#include <vector>

#include "BloodPrincesStands.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "Map.h"
#include "ModelIgnoreFlags.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"

using namespace EncounterHelpers;

namespace IccBloodPrinces
{
namespace
{
constexpr float DODGE_SWEEP = 20.0f;
constexpr float MELEE_MARGIN = 0.5f;
constexpr float REJOIN_INSIDE = 0.5f;
constexpr float REJOIN_RISE = 2.5f;
constexpr uint8 REJOIN_ANGLES = 16;
constexpr float DETOUR_RINGS[] = {VORTEX_CLEAR + 1.5f, VORTEX_CLEAR + 5.0f};
constexpr uint8 DETOUR_ANGLES = 16;
constexpr float DETOUR_SLACK = 0.25f;
constexpr float DETOUR_RISE = 2.5f;
constexpr float DETOUR_EYE = 2.0f;
constexpr float DETOUR_HOP_GAIN = 0.5f;

float MeleeReach(Player* bot, Unit* target)
{
    return bot->GetCombatReach() + target->GetCombatReach() + sPlayerbotAIConfig.MeleeDistance - MELEE_MARGIN;
}

Unit* MeleeTarget(BpcState const& st, PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (PlayerbotAI::IsRanged(bot) || PlayerbotAI::IsTank(bot) || OwnedBy(st, bot))
        return nullptr;

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    return target && target->IsAlive() && PrinceBit(target) ? target : nullptr;
}

float SegmentGap(Position const& point, Position const& from, Position const& to)
{
    float const dx = to.GetPositionX() - from.GetPositionX();
    float const dy = to.GetPositionY() - from.GetPositionY();
    float const lengthSq = dx * dx + dy * dy;
    float along = 0.0f;
    if (lengthSq > 0.0f)
        along = std::clamp(((point.GetPositionX() - from.GetPositionX()) * dx +
                            (point.GetPositionY() - from.GetPositionY()) * dy) /
                               lengthSq,
                           0.0f, 1.0f);

    return point.GetExactDist2d(from.GetPositionX() + along * dx, from.GetPositionY() + along * dy);
}

bool PathClear(BpcState const& st, Position const& from, Position const& to)
{
    return std::none_of(st.vortices.begin(), st.vortices.end(),
                        [&](Position const& vortex) { return SegmentGap(vortex, from, to) < VORTEX_TRIGGER; });
}

bool LegDeepens(Position const& vortex, Position const& from, Position const& to)
{
    float const keep = std::min({VORTEX_CLEAR, vortex.GetExactDist2d(from), vortex.GetExactDist2d(to)});
    return SegmentGap(vortex, from, to) < keep - DETOUR_SLACK;
}

bool LegClear(BpcState const& st, Position const& from, Position const& to, Position const* skip = nullptr)
{
    return std::none_of(st.vortices.begin(), st.vortices.end(), [&](Position const& vortex)
                        { return &vortex != skip && LegDeepens(vortex, from, to); });
}

bool NearVortex(BpcState const& st, Player* bot, Unit* target)
{
    return InVortex(st, target->GetPosition(), VORTEX_TRIGGER + MeleeReach(bot, target)) ||
           !LegClear(st, bot->GetPosition(), target->GetPosition());
}

bool DetourFloor(Player* bot, Position const& from, Position const& dest, Position& waypoint)
{
    float const low = std::min(from.GetPositionZ(), dest.GetPositionZ()) - DETOUR_RISE;
    float const high = std::max(from.GetPositionZ(), dest.GetPositionZ()) + DETOUR_RISE;
    float const z = bot->GetMapHeight(waypoint.GetPositionX(), waypoint.GetPositionY(), high);
    if (z <= INVALID_HEIGHT || z < low || z > high)
        return false;

    waypoint.Relocate(waypoint.GetPositionX(), waypoint.GetPositionY(), z);
    return bot->IsWithinLOS(waypoint.GetPositionX(), waypoint.GetPositionY(), z) &&
           bot->GetMap()->isInLineOfSight(waypoint.GetPositionX(), waypoint.GetPositionY(), z + DETOUR_EYE,
                                          dest.GetPositionX(), dest.GetPositionY(),
                                          dest.GetPositionZ() + DETOUR_EYE, bot->GetPhaseMask(),
                                          LINEOFSIGHT_ALL_CHECKS, VMAP::ModelIgnoreFlags::Nothing);
}

bool PickDetour(BpcState const& st, Player* bot, Position const& block, Position const& dest, bool hop,
                Position& waypoint)
{
    Position const from = bot->GetPosition();
    float const openNow = SegmentGap(block, from, dest);
    for (float const ring : DETOUR_RINGS)
    {
        std::vector<std::tuple<float, float, Position>> candidates;
        for (uint8 i = 0; i < DETOUR_ANGLES; ++i)
        {
            float const angle = 2.0f * static_cast<float>(M_PI) * i / DETOUR_ANGLES;
            Position const candidate(block.GetPositionX() + ring * std::cos(angle),
                                     block.GetPositionY() + ring * std::sin(angle), dest.GetPositionZ());
            if (InVortex(st, candidate, VORTEX_CLEAR) || !LegClear(st, from, candidate))
                continue;

            float const cost = from.GetExactDist2d(candidate) + candidate.GetExactDist2d(dest);
            float const opens = SegmentGap(block, candidate, dest);
            if (!hop && LegClear(st, candidate, dest))
                candidates.emplace_back(cost, 0.0f, candidate);
            else if (hop && LegClear(st, candidate, dest, &block) && opens > openNow + DETOUR_HOP_GAIN)
                candidates.emplace_back(-opens, cost, candidate);
        }

        std::sort(candidates.begin(), candidates.end(), [](auto const& a, auto const& b)
                  { return std::tie(std::get<0>(a), std::get<1>(a)) < std::tie(std::get<0>(b), std::get<1>(b)); });
        for (auto& [rank, cost, candidate] : candidates)
        {
            if (!DetourFloor(bot, from, dest, candidate))
                continue;

            waypoint = candidate;
            return true;
        }
    }

    return false;
}

enum class Route : uint8
{
    Clear,
    Via,
    Blocked
};

Route PlanDetour(BpcState const& st, Player* bot, Position const& dest, Position& waypoint, bool& hopped)
{
    Position const from = bot->GetPosition();
    Position const* block = nullptr;
    for (Position const& vortex : st.vortices)
        if (LegDeepens(vortex, from, dest) &&
            (!block || from.GetExactDist2d(vortex) < from.GetExactDist2d(*block)))
            block = &vortex;

    if (!block)
        return Route::Clear;

    for (bool const hop : {false, true})
    {
        if (PickDetour(st, bot, *block, dest, hop, waypoint))
        {
            hopped = hop;
            return Route::Via;
        }
    }

    return Route::Blocked;
}

Unit* RejoinTarget(BpcState const& st, PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Unit* target = MeleeTarget(st, botAI);
    if (!target || !NearVortex(st, bot, target) ||
        bot->IsWithinCombatRange(target, sPlayerbotAIConfig.MeleeDistance) || IsBpcMovementOwned(botAI))
        return nullptr;

    return target;
}

bool RejoinSpot(BpcState const& st, Player* bot, Unit* target, Position& spot)
{
    float const ring = MeleeReach(bot, target) - REJOIN_INSIDE;
    std::vector<std::pair<float, Position>> candidates;
    for (uint8 i = 0; i < REJOIN_ANGLES; ++i)
    {
        float const angle = 2.0f * static_cast<float>(M_PI) * i / REJOIN_ANGLES;
        Position const candidate(target->GetPositionX() + ring * std::cos(angle),
                                 target->GetPositionY() + ring * std::sin(angle), target->GetPositionZ());
        if (!InVortex(st, candidate, VORTEX_CLEAR))
            candidates.emplace_back(bot->GetExactDist2d(candidate), candidate);
    }

    std::sort(candidates.begin(), candidates.end(),
              [](auto const& a, auto const& b) { return a.first < b.first; });
    Position nearest;
    bool found = false;
    for (auto& [walk, candidate] : candidates)
    {
        float const z = bot->GetMapHeight(candidate.GetPositionX(), candidate.GetPositionY(),
                                          target->GetPositionZ() + REJOIN_RISE);
        if (z <= INVALID_HEIGHT || std::fabs(z - target->GetPositionZ()) > REJOIN_RISE)
            continue;

        candidate.Relocate(candidate.GetPositionX(), candidate.GetPositionY(), z);
        if (PathClear(st, bot->GetPosition(), candidate))
        {
            spot = candidate;
            return true;
        }

        if (!found)
        {
            nearest = candidate;
            found = true;
        }
    }

    if (!found)
        return false;

    Position waypoint;
    bool hopped = false;
    switch (PlanDetour(st, bot, nearest, waypoint, hopped))
    {
        case Route::Clear:
            spot = nearest;
            return true;
        case Route::Via:
            spot = waypoint;
            return true;
        default:
            return false;
    }
}
}

bool InVortexWithoutPlace(BpcState const& st, Player* bot)
{
    auto const stand = st.stands.find(bot->GetGUID());
    auto const place = st.places.find(bot->GetGUID());
    if (stand != st.stands.end() && stand->second.kind == StandKind::Node &&
        (place == st.places.end() || !place->second.stuck))
        return false;

    return InVortex(st, bot->GetPosition(), VORTEX_TRIGGER);
}

BpcDodge GetBpcDodge(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st)
        return BpcDodge::None;

    if (InVortexWithoutPlace(*st, bot))
        return BpcDodge::Inside;

    Position spot;
    if (Unit* target = RejoinTarget(*st, botAI))
        if (RejoinSpot(*st, bot, target, spot))
            return BpcDodge::Rejoin;

    NoteDerived(bot, "bpc.dodge", "none");
    return BpcDodge::None;
}

bool FindBpcDodgeSpot(PlayerbotAI* botAI, BpcDodge dodge, Position& spot)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || dodge == BpcDodge::None)
        return false;

    if (dodge == BpcDodge::Rejoin)
    {
        Unit* target = RejoinTarget(*st, botAI);
        if (!target || !RejoinSpot(*st, bot, target, spot))
            return false;

        NoteDerived(bot, "bpc.dodge", "rejoin");
        return true;
    }

    std::vector<HazardCircle> hazards;
    for (Position const& vortex : st->vortices)
        hazards.emplace_back(vortex, VORTEX_CLEAR);

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    bool melee = target && !PlayerbotAI::IsRanged(bot);
    Position found;
    if (melee)
    {
        float const reach = MeleeReach(bot, target);
        found = FindNearestPositionClearOfHazards(bot, hazards, DODGE_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f,
                                                  nullptr, [target, reach](float x, float y)
                                                  { return target->GetExactDist2d(x, y) <= reach; });
    }

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
    {
        melee = false;
        found = FindNearestPositionClearOfHazards(bot, hazards, DODGE_SWEEP, nullptr);
    }

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
    {
        NoteDerived(bot, "bpc.dodge", "blocked");
        return false;
    }

    NoteDerived(bot, "bpc.dodge", melee ? "melee" : "clear");
    spot = found;
    return true;
}

bool IsBpcMeleeNearVortex(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Unit* target = st ? MeleeTarget(*st, botAI) : nullptr;
    return target && NearVortex(*st, botAI->GetBot(), target);
}

BpcDetour FindBpcVortexDetour(PlayerbotAI* botAI, Position const& dest, Position& waypoint, bool canWait)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st)
        return BpcDetour::Straight;

    bool hopped = false;
    switch (PlanDetour(*st, bot, dest, waypoint, hopped))
    {
        case Route::Clear:
            NoteDerived(bot, "bpc.detour", "none");
            return BpcDetour::Straight;
        case Route::Via:
            NoteDerived(bot, "bpc.detour", hopped ? "hop" : "around");
            return BpcDetour::Via;
        default:
            break;
    }

    if (canWait && !InVortex(*st, bot->GetPosition(), VORTEX_TRIGGER))
    {
        NoteDerived(bot, "bpc.detour", "wait");
        return BpcDetour::Wait;
    }

    NoteDerived(bot, "bpc.detour", "blocked");
    return BpcDetour::Straight;
}
}
