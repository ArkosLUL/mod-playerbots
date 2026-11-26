/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDOGSSTATE_H
#define PLAYERBOTS_ICCDOGSSTATE_H

#include "DogsCommon.h"
#include "RaidObs.h"

namespace IccDogs
{
struct DogsState
{
    uint32 humanCallMs = 0;
    bool humanCallRan = false;
    uint32 guardMs = 0;
    bool guardRan = false;
    RaidObs::ObsGuidSet brake{"dogs.brake"};
    RaidObs::ObsGuidSet guard{"dogs.guard"};
};

DogsState const* LiveState(PlayerbotAI* botAI, Creature** dog = nullptr);
void TickDogsEncounter(PlayerbotAI* botAI);
}

#endif
