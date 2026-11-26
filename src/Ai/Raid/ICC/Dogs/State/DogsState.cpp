/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DogsState.h"

#include "DogsStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace IccDogs
{
namespace
{
constexpr uint32 STATE_STALE_MS = 3000;

bool Fresh(DogsState const& state, uint32 now)
{
    return state.guardRan && getMSTimeDiff(state.guardMs, now) <= STATE_STALE_MS;
}
}

RaidInstanceState<DogsState> dogsStates;

DogsState const* LiveState(PlayerbotAI* botAI, Creature** dog)
{
    Creature* live = GetDogsBoss(botAI);
    if (dog)
        *dog = live;

    uint32 const instance = live ? botAI->GetBot()->GetInstanceId() : 0;
    DogsState const* state = instance ? dogsStates.Find(instance) : nullptr;
    return state && Fresh(*state, getMSTime()) ? state : nullptr;
}
}
