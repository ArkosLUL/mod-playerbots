/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDXT002STATE_H
#define PLAYERBOTS_ULDXT002STATE_H

#include <unordered_map>

#include "Define.h"
#include "ObjectGuid.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"

namespace UldXT002
{
struct XT002BuffTankState
{
    RaidObs::ObsValue<ObjectGuid> tank{"xt002.buffs"};
    ObjectGuid candidate;
    uint32 candidateSinceMs = 0;
    uint32 lastAskedMs = 0;
};

struct XT002ThreatBrakeState
{
    RaidObs::ObsGuidSet braked{"xt002.brake"};
    std::unordered_map<ObjectGuid, uint32> readMs;
};

struct XT002BombHealState
{
    RaidObs::ObsGuidMap<ObjectGuid> healers{"xt002.bombheal"};
    RaidObs::ObsGuidSet inReach{"xt002.bombnear"};
};

extern RaidInstanceState<XT002BuffTankState> xt002BuffTankStates;
extern RaidInstanceState<XT002ThreatBrakeState> xt002ThreatBrakeStates;
extern RaidInstanceState<XT002BombHealState> xt002BombHealStates;
}

#endif
