/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSVALNASTATE_H
#define PLAYERBOTS_ICCSVALNASTATE_H

#include <unordered_map>
#include <vector>

#include "ObjectGuid.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"
#include "SvalnaCommon.h"

namespace IccSvalna
{
struct SsState
{
    uint32 scanMs = 0;
    bool scanned = false;
    std::vector<ObjectGuid> spears;
    RaidObs::ObsGuidMap<ObjectGuid> spear{"ss.spear"};
    RaidObs::ObsGuidMap<ObjectGuid> tank{"ss.tank"};
    std::unordered_map<ObjectGuid, ObjectGuid> kicks;
    std::unordered_map<ObjectGuid, TargetMemo> targets;
    uint32 humanCallMs = 0;
    bool humanCallRan = false;
};

extern RaidInstanceState<SsState> ssStates;

SsState* LiveState(PlayerbotAI* botAI);
void TickSsEncounter(PlayerbotAI* botAI);
}

#endif
