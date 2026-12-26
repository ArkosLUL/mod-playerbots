/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HeiganState.h"
#include "HeiganStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxHeigan
{
RaidInstanceState<HeiganEncounterState> heiganStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
}

HeiganEncounterState const& HeiganStateOf(Player* bot)
{
    static HeiganEncounterState const none{};
    HeiganEncounterState const* state = bot->GetInstanceId() ? heiganStates.Find(bot->GetInstanceId()) : nullptr;
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? *state : none;
}

uint32 FightMs(Player* bot)
{
    uint32 const start = HeiganStateOf(bot).fightStartMs;
    return start ? getMSTimeDiff(start, getMSTime()) : 0;
}

void ResetHeigan(PlayerbotAI* botAI) { heiganStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
