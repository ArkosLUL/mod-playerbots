/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCFESTERGUTSTATE_H
#define PLAYERBOTS_ICCFESTERGUTSTATE_H

#include <unordered_map>
#include <vector>

#include "ICCFestergutCommon.h"
#include "ObjectGuid.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"

namespace IccFestergut
{
struct Stand
{
    uint8 id = 0;
    Position spot;
    bool held = false;
    bool parked = false;
};

struct TargetMemo
{
    uint32 ms = 0;
    bool set = false;
    Unit* pick = nullptr;
};

struct Shift
{
    bool on = false;
    bool fixedIn = false;
    Position spot;
};

struct FgState
{
    uint32 rosterMs = 0;
    bool rosterBuilt = false;
    RaidObs::ObsGuidMap<uint8> slot{"fg.slot"};

    uint32 dealMs = 0;
    bool dealRan = false;
    std::vector<ObjectGuid> wave;
    RaidObs::ObsGuidMap<uint8> carrier{"fg.carrier"};
    bool closeCarried = false;
    bool farCarried = false;
    ObjectGuid closeOn;
    ObjectGuid farOn;
    RaidObs::ObsValue<uint8> leg{"fg.leg", 1};
    RaidObs::ObsValue<uint8> farAnchor{"fg.sporespot", 1};
    Shift closeShift;
    Shift farShift;
    RaidObs::ObsValue<uint8> closeShifted{"fg.closeshift", 0};
    RaidObs::ObsValue<uint8> farShifted{"fg.farshift", 0};
    RaidObs::ObsValue<uint8> drag{"fg.drag", 0};
    RaidObs::ObsGuidSet brake{"fg.brake"};

    uint32 blightLast = 0;
    uint32 blightCycle = 0;
    std::unordered_map<ObjectGuid, uint32> minorSpent;

    uint32 humanCallMs = 0;
    bool humanCallRan = false;
    uint32 humanMinorCall = 0;

    std::unordered_map<ObjectGuid, Stand> stands;
    std::unordered_map<ObjectGuid, TargetMemo> targets;
};

extern RaidInstanceState<FgState> fgStates;

FgState* LiveState(PlayerbotAI* botAI);
Position const& ActiveFarAnchor(FgState const& state);
void TickFgEncounter(PlayerbotAI* botAI);
}

#endif
