/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GrobbulusState.h"
#include "GrobbulusStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxGrobbulus
{
RaidInstanceState<GrobbulusEncounterState> grobbulusStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
}

GrobbulusEncounterState const& GrobbulusStateOf(Player* bot)
{
    static GrobbulusEncounterState const none{};
    GrobbulusEncounterState const* state =
        bot->GetInstanceId() ? grobbulusStates.Find(bot->GetInstanceId()) : nullptr;
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? *state : none;
}

uint32 FightMs(Player* bot)
{
    uint32 const start = GrobbulusStateOf(bot).fightStartMs;
    return start ? getMSTimeDiff(start, getMSTime()) : 0;
}

void ResetGrobbulus(PlayerbotAI* botAI) { grobbulusStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
