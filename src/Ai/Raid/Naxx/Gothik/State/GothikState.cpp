/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GothikState.h"
#include "GothikStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxGothik
{
RaidInstanceState<GothikState> gothikStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
}

GothikState const& GothikStateOf(Player* bot)
{
    static GothikState const none{};
    GothikState const* state = bot->GetInstanceId() ? gothikStates.Find(bot->GetInstanceId()) : nullptr;
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? *state : none;
}

void ResetGothik(PlayerbotAI* botAI) { gothikStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
