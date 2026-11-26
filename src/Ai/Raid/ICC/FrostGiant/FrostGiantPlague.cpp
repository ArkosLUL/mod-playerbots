/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FrostGiantPlague.h"

#include <cmath>

#include "FrostGiantState.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Timer.h"

namespace IccFrostGiant
{
namespace
{
constexpr float RFG_DODGE_SWEEP = 25.0f;

struct CarrierMemo
{
    ObjectGuid bot;
    uint32 ms = 0;
    std::vector<EncounterHelpers::HazardCircle> hazards;
};

std::vector<EncounterHelpers::HazardCircle> BuildCarrierHazards(PlayerbotAI* botAI)
{
    std::vector<EncounterHelpers::HazardCircle> hazards;
    Player* bot = botAI->GetBot();
    if (!RfgGiant(botAI) || Carries(bot) || Cured(bot) || IsTankPlayer(bot))
        return hazards;

    RfgState* state = sRfgState.Find(bot->GetInstanceId());
    for (Player* member : MembersOnMap(bot))
    {
        if (member == bot || !Carries(member))
            continue;

        Position at = member->GetPosition();
        if (state)
        {
            auto const pair = state->partners.find(member->GetGUID());
            if (pair != state->partners.end() && pair->second == bot->GetGUID())
                continue;

            auto const spot = state->spots.find(member->GetGUID());
            if (spot != state->spots.end())
                at = spot->second;
        }

        hazards.push_back({at, RFG_PLAGUE_CLEAR});
    }

    return hazards;
}
}

RfgWalk RfgPairWalk(PlayerbotAI* botAI)
{
    RfgWalk walk;
    Player* bot = botAI->GetBot();
    if (!RfgGiant(botAI))
        return walk;

    RfgState* state = sRfgState.Find(bot->GetInstanceId());
    if (!state)
        return walk;

    ObjectGuid carrierGuid;
    ObjectGuid other;
    if (Carries(bot))
    {
        auto const pair = state->partners.find(bot->GetGUID());
        if (pair == state->partners.end() || IsTankPlayer(bot))
            return walk;

        carrierGuid = bot->GetGUID();
        other = pair->second;
    }
    else
    {
        for (auto const& [carrier, partner] : state->partners)
        {
            if (partner == bot->GetGUID())
            {
                carrierGuid = carrier;
                other = carrier;
            }
        }
    }

    Player* mate = other.IsEmpty() ? nullptr : ObjectAccessor::GetPlayer(*bot, other);
    if (!mate || !mate->IsAlive() || !mate->IsInMap(bot))
        return walk;

    auto const spot = state->spots.find(carrierGuid);
    if (spot != state->spots.end())
    {
        walk.spot = spot->second;
        walk.toSpot = true;
        return walk;
    }

    if (Carries(bot) || IsTankPlayer(mate) || !IsDutyBot(mate))
        walk.mate = mate;

    return walk;
}

std::vector<EncounterHelpers::HazardCircle> RfgCarrierHazards(PlayerbotAI* botAI)
{
    thread_local CarrierMemo memo;
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (memo.bot != bot->GetGUID() || memo.ms != now)
    {
        memo.bot = bot->GetGUID();
        memo.ms = now;
        memo.hazards = BuildCarrierHazards(botAI);
    }

    return memo.hazards;
}

bool RfgPlagueDuty(PlayerbotAI* botAI)
{
    if (RfgPairWalk(botAI))
        return true;

    Player* bot = botAI->GetBot();
    for (EncounterHelpers::HazardCircle const& carrier : RfgCarrierHazards(botAI))
        if (bot->GetExactDist2d(carrier.first) < RFG_PLAGUE_REACH)
            return true;

    return false;
}

bool RfgNearCarrier(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    for (EncounterHelpers::HazardCircle const& carrier : RfgCarrierHazards(botAI))
        if (bot->GetExactDist2d(carrier.first) < carrier.second)
            return true;

    return false;
}

Position RfgDodgeSpot(Player* bot, std::vector<EncounterHelpers::HazardCircle> const& carriers, Unit* target)
{
    Position const prefer = target ? target->GetPosition() : bot->GetPosition();
    return EncounterHelpers::FindNearestPositionClearOfHazards(
        bot, carriers, RFG_DODGE_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f, &prefer);
}
}
