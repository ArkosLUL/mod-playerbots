/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenOpening.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidWaitingPlaces.h"
#include <cmath>

namespace IccBloodQueen
{
namespace
{
constexpr float WAITING_FIRST_ROW = 30.0f;

std::optional<uint8> WaitingRank(Player* member)
{
    if (PlayerbotAI::IsTank(member) || RaidWaitsWithArmy(member))
        return std::nullopt;

    return PlayerbotAI::IsHeal(member) ? 1 : PlayerbotAI::IsRanged(member) ? 2 : 0;
}
}

std::optional<Position> BqlWaitingSpot(PlayerbotAI* botAI, Creature* queen)
{
    return RaidWaitingRowPlace(botAI->GetBot(), queen, static_cast<float>(M_PI), WAITING_FIRST_ROW, &WaitingRank);
}
}
