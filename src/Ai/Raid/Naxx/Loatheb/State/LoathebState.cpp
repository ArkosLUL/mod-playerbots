/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LoathebState.h"
#include "LoathebStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxLoatheb
{
RaidInstanceState<LoathebEncounterState> loathebStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
}

LoathebEncounterState const& LoathebStateOf(Player* bot)
{
    static LoathebEncounterState const none{};
    LoathebEncounterState const* state = bot->GetInstanceId() ? loathebStates.Find(bot->GetInstanceId()) : nullptr;
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? *state : none;
}

uint32 FightMs(Player* bot)
{
    uint32 const start = LoathebStateOf(bot).fightStartMs;
    return start ? getMSTimeDiff(start, getMSTime()) : 0;
}

SeatGroup SeatOf(Player* bot, Player* member)
{
    auto const& seats = LoathebStateOf(bot).seats;
    auto const seat = seats.find(member->GetGUID());
    return seat == seats.end() ? SeatGroup::None : seat->second;
}

void ResetLoatheb(PlayerbotAI* botAI) { loathebStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
