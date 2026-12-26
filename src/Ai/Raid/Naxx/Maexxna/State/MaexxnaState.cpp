/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MaexxnaState.h"

#include "MaexxnaStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxMaexxna
{
RaidInstanceState<MaexxnaEncounterState> maexxnaStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
constexpr uint32 ROUND_MS = 40000;
}

MaexxnaEncounterState const& MaexxnaStateOf(Player* bot)
{
    static MaexxnaEncounterState const none{};
    MaexxnaEncounterState const* state = bot->GetInstanceId() ? maexxnaStates.Find(bot->GetInstanceId()) : nullptr;
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? *state : none;
}

std::optional<uint32> SprayInMs(Player* bot)
{
    MaexxnaEncounterState const& state = MaexxnaStateOf(bot);
    if (!state.fightStartMs)
        return std::nullopt;

    uint32 const roundStartMs = state.sprays.Get() ? state.sprayMs : state.fightStartMs;
    return ROUND_MS - getMSTimeDiff(roundStartMs, getMSTime()) % ROUND_MS;
}

void ResetMaexxna(PlayerbotAI* botAI) { maexxnaStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
