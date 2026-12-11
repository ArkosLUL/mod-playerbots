/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangState.h"

#include "Creature.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SaurfangStateWrite.h"
#include "Timer.h"

namespace IccSaurfang
{
namespace
{
constexpr uint32 STATE_STALE_MS = 1000;
}

RaidInstanceState<DbsState> dbsStates;

DbsState const* LiveState(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    DbsState const* state =
        bot && bot->GetInstanceId() && IsDbsLive(botAI) ? dbsStates.Find(bot->GetInstanceId()) : nullptr;
    return state && state->scanned && getMSTimeDiff(state->scanMs, getMSTime()) <= STATE_STALE_MS ? state : nullptr;
}

DbsState const* IntroState(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    DbsState const* state =
        bot && bot->GetInstanceId() && bot->GetMapId() == ICC_MAP_ID ? dbsStates.Find(bot->GetInstanceId()) : nullptr;
    return state && state->introRunning && getMSTimeDiff(state->introTickMs, getMSTime()) <= STATE_STALE_MS ? state
                                                                                                         : nullptr;
}

DbsState const* StandState(PlayerbotAI* botAI)
{
    DbsState const* live = LiveState(botAI);
    return live ? live : IntroState(botAI);
}

std::vector<Creature*> LiveBeasts(Player* bot, DbsState const& state)
{
    std::vector<Creature*> beasts;
    for (ObjectGuid const& guid : state.beasts)
    {
        Creature* beast = bot->GetMap()->GetCreature(guid);
        if (beast && beast->IsAlive() && beast->IsInCombat())
            beasts.push_back(beast);
    }

    return beasts;
}

void NoteDbsTankDefensive(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    DbsState* state = bot->GetInstanceId() && IsDbsLive(botAI) ? dbsStates.Find(bot->GetInstanceId()) : nullptr;
    if (state)
        state->defensiveCycle[bot->GetGUID()] = state->powerCycle;
}

void NoteDbsArmyCast(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    DbsState* state = bot->GetInstanceId() ? dbsStates.Find(bot->GetInstanceId()) : nullptr;
    if (state && state->introRunning)
        state->armyMs[bot->GetGUID()] = getMSTime();
}
}
