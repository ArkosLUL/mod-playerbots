/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesVortex.h"

#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

#include "BloodPrincesStands.h"
#include "Creature.h"
#include "EncounterHelpers.h"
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

bool NearVortex(BpcState const& st, Player* bot, Unit* target)
{
    return InVortex(st, target->GetPosition(), VORTEX_TRIGGER + MeleeReach(bot, target));
}

bool PathClear(BpcState const& st, Position const& from, Position const& to)
{
    float const dx = to.GetPositionX() - from.GetPositionX();
    float const dy = to.GetPositionY() - from.GetPositionY();
    float const lengthSq = dx * dx + dy * dy;
    for (Position const& vortex : st.vortices)
    {
        float along = 0.0f;
        if (lengthSq > 0.0f)
            along = std::clamp(((vortex.GetPositionX() - from.GetPositionX()) * dx +
                                (vortex.GetPositionY() - from.GetPositionY()) * dy) /
                                   lengthSq,
                               0.0f, 1.0f);

        if (vortex.GetExactDist2d(from.GetPositionX() + along * dx, from.GetPositionY() + along * dy) <
            VORTEX_TRIGGER)
            return false;
    }

    return true;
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
        if (!InVortex(st, candidate, VORTEX_CLEAR) && PathClear(st, bot->GetPosition(), candidate))
            candidates.emplace_back(bot->GetExactDist2d(candidate), candidate);
    }

    std::sort(candidates.begin(), candidates.end(),
              [](auto const& a, auto const& b) { return a.first < b.first; });
    for (auto const& [walk, candidate] : candidates)
    {
        float const z = bot->GetMapHeight(candidate.GetPositionX(), candidate.GetPositionY(),
                                          target->GetPositionZ() + REJOIN_RISE);
        if (z <= INVALID_HEIGHT || std::fabs(z - target->GetPositionZ()) > REJOIN_RISE)
            continue;

        spot.Relocate(candidate.GetPositionX(), candidate.GetPositionY(), z);
        return true;
    }

    return false;
}
}

bool InVortexWithoutNode(BpcState const& st, Player* bot)
{
    auto const stand = st.stands.find(bot->GetGUID());
    if (stand != st.stands.end() && stand->second.kind == StandKind::Node)
        return false;

    return InVortex(st, bot->GetPosition(), VORTEX_TRIGGER);
}

BpcDodge GetBpcDodge(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st)
        return BpcDodge::None;

    if (InVortexWithoutNode(*st, bot))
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
}
