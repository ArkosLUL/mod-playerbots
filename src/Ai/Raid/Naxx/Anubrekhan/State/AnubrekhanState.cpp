/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubrekhanState.h"

#include "AnubrekhanStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxAnubrekhan
{
RaidInstanceState<AnubrekhanEncounterState> anubrekhanStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
}

AnubrekhanEncounterState const& AnubrekhanStateOf(Player* bot)
{
    static AnubrekhanEncounterState const none{};
    AnubrekhanEncounterState const* state =
        bot->GetInstanceId() ? anubrekhanStates.Find(bot->GetInstanceId()) : nullptr;
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? *state : none;
}

void ResetAnubrekhan(PlayerbotAI* botAI) { anubrekhanStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
