/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FourHorsemenState.h"
#include "FourHorsemenStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxFourHorsemen
{
RaidInstanceState<HorsemenState> horsemenStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
}

HorsemenState const& HorsemenStateOf(Player* bot)
{
    static HorsemenState const none{};
    HorsemenState const* state = bot->GetInstanceId() ? horsemenStates.Find(bot->GetInstanceId()) : nullptr;
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? *state : none;
}

void ResetHorsemen(PlayerbotAI* botAI) { horsemenStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
