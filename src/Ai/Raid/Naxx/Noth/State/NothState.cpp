/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NothState.h"
#include "NothStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"
#include <limits>

namespace NaxxNoth
{
RaidInstanceState<NothEncounterState> nothStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
}

NothEncounterState const& NothStateOf(Player* bot)
{
    static NothEncounterState const none{};
    NothEncounterState const* state = bot->GetInstanceId() ? nothStates.Find(bot->GetInstanceId()) : nullptr;
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? *state : none;
}

uint32 FightMs(Player* bot)
{
    uint32 const start = NothStateOf(bot).fightStartMs;
    return start ? getMSTimeDiff(start, getMSTime()) : 0;
}

uint32 BlinkAgeMs(Player* bot)
{
    uint32 const blink = NothStateOf(bot).blinkMs;
    return blink ? getMSTimeDiff(blink, getMSTime()) : std::numeric_limits<uint32>::max();
}

void ResetNoth(PlayerbotAI* botAI) { nothStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
