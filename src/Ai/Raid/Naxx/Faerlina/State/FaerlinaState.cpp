/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FaerlinaState.h"

#include "FaerlinaStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxFaerlina
{
RaidInstanceState<FaerlinaEncounterState> faerlinaStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
}

FaerlinaEncounterState const& FaerlinaStateOf(Player* bot)
{
    static FaerlinaEncounterState const none{};
    FaerlinaEncounterState const* state = bot->GetInstanceId() ? faerlinaStates.Find(bot->GetInstanceId()) : nullptr;
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? *state : none;
}

void ResetFaerlina(PlayerbotAI* botAI) { faerlinaStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
