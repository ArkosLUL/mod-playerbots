/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsState.h"

#include "FactionChampionsChain.h"
#include "FactionChampionsStateWrite.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "Timer.h"
#include "ToCData.h"
#include "ToCEncounterGate.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr uint32 CHAMPIONS_STALE_MS = 1000;
constexpr uint32 CHAIN_STALE_MS = 1000;

bool InTrial(Player* bot)
{
    Map* map = bot ? bot->FindMap() : nullptr;
    return map && map->GetId() == TRIAL_OF_THE_CRUSADER_MAP_ID && bot->GetInstanceId();
}

bool AtChampionsStage(Player* bot)
{
    InstanceScript* instance = InTrial(bot) ? bot->GetInstanceScript() : nullptr;
    return instance &&
           ToCEncounterOfStage(instance->GetData(TOC_DATA_INSTANCE_PROGRESS)) == ToCEncounter::FactionChampions;
}
}

RaidInstanceState<FactionChampionsState> championStates;

RaidInstanceState<GripChainState> chainStates;

FactionChampionsState* StateFor(Player* bot)
{
    return InTrial(bot) ? &championStates.For(bot->GetInstanceId()) : nullptr;
}

GripChainState* ChainFor(Player* bot)
{
    return AtChampionsStage(bot) ? &chainStates.For(bot->GetInstanceId()) : nullptr;
}

bool IsLive(Player* bot) { return ToCEncounterIsLive(AiOf(bot), ToCEncounter::FactionChampions); }

FactionChampionsState const* ChampionsOf(Player* bot)
{
    FactionChampionsState const* state = InTrial(bot) ? championStates.Find(bot->GetInstanceId()) : nullptr;
    bool const fresh = state && state->memoValid && getMSTimeDiff(state->memoMs, getMSTime()) <= CHAMPIONS_STALE_MS;
    return fresh && state->live ? state : nullptr;
}

FactionChampionsState const* LiveChampions(Player* bot) { return IsLive(bot) ? ChampionsOf(bot) : nullptr; }

GripChainState const* ChainOf(Player* bot)
{
    GripChainState const* chain = AtChampionsStage(bot) ? chainStates.Find(bot->GetInstanceId()) : nullptr;
    return chain && chain->ticked && getMSTimeDiff(chain->tickMs, getMSTime()) <= CHAIN_STALE_MS ? chain : nullptr;
}

bool RequestChain(Player* bot, Player* requester)
{
    Unit* target = requester ? requester->GetSelectedUnit() : nullptr;
    if (bot->getClass() != CLASS_DEATH_KNIGHT || !bot->HasSpell(SPELL_DEATH_GRIP) || !IsChampion(target) ||
        !target->IsAlive())
        return false;

    GripChainState* chain = ChainFor(bot);
    if (!chain || chain->target.Get() == target->GetGUID())
        return false;

    StartChain(bot, *chain, target);
    return true;
}

void TrackChainGrip(Player* bot, Unit* target)
{
    // not OpenChain: its advance would read the cooldown this grip just started and skip the link
    GripChainState* chain = ChainFor(bot);
    if (!target->IsAlive() || !chain || chain->target.Get() != target->GetGUID())
        return;

    uint64 const self = bot->GetGUID().GetRawValue();
    if (!FactionChampionsGripChain::Pending(chain->turns, self))
        return;

    uint32 const now = getMSTime();
    chain->lastTarget = target->GetGUID();
    chain->lastLinkMs = now;
    FactionChampionsGripChain::TrackGrip(chain->turns, self, now);
    if (FactionChampionsGripChain::Closed(chain->turns))
        CloseChain(*chain);
}
}
