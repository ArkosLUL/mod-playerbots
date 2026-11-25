/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSBALLSTATE_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSBALLSTATE_H

#include <unordered_map>
#include <vector>

#include "ObjectGuid.h"
#include "Position.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"
#include "ToCSharedHelpers.h"

class PlayerbotAI;

namespace ToCFactionChampionsFight
{
using TrialOfTheCrusaderHelpers::ToCGroupMemo;

struct Run
{
    uint32 sinceMs = 0;
    Position spot;
};

struct CycloneStand
{
    ObjectGuid kill;
    ObjectGuid healer;
    Position spot;
};

struct BallState
{
    RaidObs::ObsGuidMap<uint32> opener{"fc.opener"};
    RaidObs::ObsGuidMap<ObjectGuid> cyclone{"fc.cyclone"};

    uint32 memoMs = 0;
    bool memoValid = false;
    std::unordered_map<ObjectGuid, Run> runs;
    std::unordered_map<ObjectGuid, Run> steps;
    std::unordered_map<ObjectGuid, Run> kites;
    std::unordered_map<ObjectGuid, uint32> stepEndMs;
    std::unordered_map<ObjectGuid, CycloneStand> cycloneStands;
    std::unordered_map<ObjectGuid, uint32> castBreaks;
    ToCGroupMemo<std::vector<ObjectGuid>> healers;
};

extern RaidInstanceState<BallState> ballStates;

BallState* RefreshBall(PlayerbotAI* botAI);
}

#endif
