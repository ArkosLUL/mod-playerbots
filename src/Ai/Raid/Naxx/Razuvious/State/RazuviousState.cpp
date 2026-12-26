/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RazuviousState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RazuviousStateWrite.h"
#include "Timer.h"

namespace NaxxRazuvious
{
RaidInstanceState<RazuviousState> razuviousStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
}

RazuviousState const& RazuviousStateOf(Player* bot)
{
    static RazuviousState const none{};
    RazuviousState const* state = bot->GetInstanceId() ? razuviousStates.Find(bot->GetInstanceId()) : nullptr;
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? *state : none;
}

void ResetRazuvious(PlayerbotAI* botAI) { razuviousStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
