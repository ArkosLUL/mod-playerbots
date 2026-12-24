/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SavianaState.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "SavianaStateWrite.h"
#include "Timer.h"

namespace RsSaviana
{
RaidInstanceState<SavianaState> savianaStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
}

SavianaState const* StateOf(Player* bot)
{
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != MAP_THE_RUBY_SANCTUM || !bot->GetInstanceId())
        return nullptr;

    SavianaState const* state = savianaStates.Find(bot->GetInstanceId());
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? state : nullptr;
}

void ResetSaviana(PlayerbotAI* botAI) { savianaStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
