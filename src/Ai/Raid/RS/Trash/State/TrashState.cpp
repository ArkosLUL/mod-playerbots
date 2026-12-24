/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TrashState.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"
#include "TrashStateWrite.h"

namespace RsTrash
{
RaidInstanceState<TrashState> trashStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
}

TrashState const* StateOf(Player* bot)
{
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != MAP_THE_RUBY_SANCTUM || !bot->GetInstanceId())
        return nullptr;

    TrashState const* state = trashStates.Find(bot->GetInstanceId());
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? state : nullptr;
}

void ResetTrash(PlayerbotAI* botAI) { trashStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
