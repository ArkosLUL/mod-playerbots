/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ZarithrianState.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"
#include "ZarithrianStateWrite.h"

namespace RsZarithrian
{
RaidInstanceState<ZarithrianState> zarithrianStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
constexpr uint32 APPROACH_FRESH_MS = 2000;

ZarithrianState const* Find(Player* bot)
{
    return bot && bot->IsInWorld() && bot->GetMapId() == MAP_THE_RUBY_SANCTUM && bot->GetInstanceId()
               ? zarithrianStates.Find(bot->GetInstanceId())
               : nullptr;
}
}

ZarithrianState const* StateOf(Player* bot)
{
    ZarithrianState const* state = Find(bot);
    return state && state->refreshedMs && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? state
                                                                                                           : nullptr;
}

Approach const* ApproachOf(Player* bot)
{
    ZarithrianState const* state = Find(bot);
    if (!state)
        return nullptr;

    auto const approach = state->approaches.find(bot->GetGUID());
    return approach != state->approaches.end() && approach->second.checkedMs &&
                   getMSTimeDiff(approach->second.checkedMs, getMSTime()) <= APPROACH_FRESH_MS
               ? &approach->second
               : nullptr;
}

void ResetZarithrian(PlayerbotAI* botAI)
{
    uint32 const instanceId = botAI->GetBot()->GetInstanceId();
    ZarithrianState const* state = zarithrianStates.Find(instanceId);
    bool const told = state && state->told;
    zarithrianStates.Reset(instanceId);
    if (told)
        zarithrianStates.For(instanceId).told = true;
}
}
