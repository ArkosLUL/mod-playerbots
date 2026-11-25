/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakState.h"

#include "AnubarakCommon.h"
#include "Player.h"
#include "Playerbots.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCAnubarak
{
RaidInstanceState<AnubarakState> anubarakStates;

AnubarakState* AnubarakStateOf(Player* bot)
{
    return InToCInstance(bot) ? &anubarakStates.For(bot->GetInstanceId()) : nullptr;
}

AnubarakState const* LatchesFor(Player* player)
{
    if (!InToCInstance(player))
        return nullptr;

    if (PlayerbotAI* botAI = GET_PLAYERBOT_AI(player))
        return ReadPhase(botAI);

    return anubarakStates.Find(player->GetInstanceId());
}
}
