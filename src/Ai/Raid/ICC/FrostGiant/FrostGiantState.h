/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCFROSTGIANTSTATE_H
#define PLAYERBOTS_ICCFROSTGIANTSTATE_H

#include <unordered_map>

#include "FrostGiantCommon.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"

namespace IccFrostGiant
{
struct RfgState
{
    RaidObs::ObsGuidMap<ObjectGuid> partners{"rfg.partner"};
    RaidObs::ObsGuidSet apart{"rfg.apart"};
    std::unordered_map<ObjectGuid, Position> spots;
    std::unordered_map<ObjectGuid, uint32> spotSince;
    uint32 updatedMs = 0;
};

extern RaidInstanceState<RfgState> sRfgState;

void RfgTick(PlayerbotAI* botAI);
}

#endif
