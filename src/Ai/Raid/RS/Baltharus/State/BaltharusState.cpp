/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BaltharusState.h"

#include "BaltharusStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace RsBaltharus
{
RaidInstanceState<BaltharusState> baltharusStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
}

BaltharusState const* StateOf(Player* bot)
{
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != MAP_THE_RUBY_SANCTUM || !bot->GetInstanceId())
        return nullptr;

    BaltharusState const* state = baltharusStates.Find(bot->GetInstanceId());
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? state : nullptr;
}

void ResetBaltharus(PlayerbotAI* botAI) { baltharusStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
