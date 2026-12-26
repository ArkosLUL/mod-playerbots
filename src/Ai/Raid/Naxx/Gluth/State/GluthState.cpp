/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GluthState.h"
#include "GluthStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxGluth
{
RaidInstanceState<GluthEncounterState> gluthStates;

namespace
{
constexpr uint32 STATE_FRESH_MS = 1000;
constexpr uint32 ENRAGE_EVERY_MS = 22000;
}

GluthEncounterState const& GluthStateOf(Player* bot)
{
    static GluthEncounterState const none{};
    GluthEncounterState const* state = bot->GetInstanceId() ? gluthStates.Find(bot->GetInstanceId()) : nullptr;
    return state && getMSTimeDiff(state->refreshedMs, getMSTime()) <= STATE_FRESH_MS ? *state : none;
}

uint32 FightMs(Player* bot)
{
    uint32 const start = GluthStateOf(bot).fightStartMs;
    return start ? getMSTimeDiff(start, getMSTime()) : 0;
}

uint32 MsToDecimate(Player* bot)
{
    uint32 const due = GluthStateOf(bot).decimateDueMs;
    uint32 const fightMs = FightMs(bot);
    return due > fightMs ? due - fightMs : 0;
}

uint32 MsToEnrage(Player* bot) { return ENRAGE_EVERY_MS - FightMs(bot) % ENRAGE_EVERY_MS; }

bool DecimatedWithin(Player* bot, uint32 fromMs, uint32 toMs)
{
    uint32 const decimated = GluthStateOf(bot).decimatedMs;
    uint32 const since = decimated ? getMSTimeDiff(decimated, getMSTime()) : 0;
    return decimated && since >= fromMs && since < toMs;
}

void ResetGluth(PlayerbotAI* botAI) { gluthStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
