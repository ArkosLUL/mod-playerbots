/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KelthuzadState.h"
#include "KelthuzadStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxKelthuzad
{
RaidInstanceState<KelthuzadEncounterState> kelthuzadStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
}

KelthuzadEncounterState const& KelthuzadStateOf(Player* bot)
{
    static KelthuzadEncounterState const none{};
    KelthuzadEncounterState const* state = bot->GetInstanceId() ? kelthuzadStates.Find(bot->GetInstanceId()) : nullptr;
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? *state : none;
}

void ResetKelthuzad(PlayerbotAI* botAI) { kelthuzadStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
