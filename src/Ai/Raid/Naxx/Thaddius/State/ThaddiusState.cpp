/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThaddiusState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "ThaddiusStateWrite.h"
#include "Timer.h"

namespace NaxxThaddius
{
RaidInstanceState<ThaddiusEncounterState> thaddiusStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
}

ThaddiusEncounterState const& ThaddiusStateOf(Player* bot)
{
    static ThaddiusEncounterState const none{};
    ThaddiusEncounterState const* state =
        bot->GetInstanceId() ? thaddiusStates.Find(bot->GetInstanceId()) : nullptr;
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? *state : none;
}

void ResetThaddius(PlayerbotAI* botAI) { thaddiusStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
