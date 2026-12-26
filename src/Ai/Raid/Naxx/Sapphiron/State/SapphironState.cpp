/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SapphironState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SapphironStateWrite.h"
#include "Timer.h"

namespace NaxxSapphiron
{
RaidInstanceState<SapphironEncounterState> sapphironStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
}

SapphironEncounterState const& SapphironStateOf(Player* bot)
{
    static SapphironEncounterState const none{};
    SapphironEncounterState const* state = bot->GetInstanceId() ? sapphironStates.Find(bot->GetInstanceId()) : nullptr;
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? *state : none;
}

void ResetSapphiron(PlayerbotAI* botAI) { sapphironStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
