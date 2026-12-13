/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCFESTERGUTSTATE_H
#define PLAYERBOTS_ICCFESTERGUTSTATE_H

#include <unordered_map>
#include <vector>

#include "FestergutCommon.h"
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

struct Shift
{
    bool on = false;
    bool fixedIn = false;
    Position spot;
};

struct SporeStack
{
    bool carried = false;
    ObjectGuid on;
    Shift shift;
};

struct FgState
{
    uint32 rosterMs = 0;
    bool rosterBuilt = false;
    RaidObs::ObsGuidMap<uint8> slot{"fg.slot"};

    uint32 dealMs = 0;
    bool dealRan = false;
    bool split = false;
    std::vector<ObjectGuid> wave;
    uint32 burstMs = 0;
    bool burstDue = false;
    uint32 lastBurstMs = 0;
    bool burstSeen = false;
    RaidObs::ObsValue<uint8> gasDue{"fg.gasdue", 0};
    RaidObs::ObsGuidMap<uint8> carrier{"fg.carrier"};
    SporeStack stacks[FG_SPORE_GROUPS];
    RaidObs::ObsValue<uint8> leg{"fg.leg", 1};
    RaidObs::ObsValue<uint8> farAnchor{"fg.sporespot", 1};
    RaidObs::ObsValue<uint8> farAnchor2{"fg.sporespot2", 1};
    RaidObs::ObsValue<uint8> closeShifted{"fg.closeshift", 0};
    RaidObs::ObsValue<uint8> farShifted{"fg.farshift", 0};
    RaidObs::ObsValue<uint8> farShifted2{"fg.farshift2", 0};
    RaidObs::ObsValue<uint8> drag{"fg.drag", 0};
    Position dragSpot;
    RaidObs::ObsGuidSet brake{"fg.brake"};

    uint32 blightLast = 0;
    uint32 blightCycle = 0;
    std::unordered_map<ObjectGuid, uint32> minorSpent;
    ObjectGuid externalBy;

    uint32 humanCallMs = 0;
    bool humanCallRan = false;
    uint32 humanMinorCall = 0;

    uint32 openingMs = 0;
    bool openingRan = false;
    bool openingReady = false;
    RaidObs::ObsValue<uint8> openingWait{"fg.openwait", 0};
    uint32 openingReadyMs = 0;
    uint8 openingLastWait = 0;
    RaidObs::ObsValue<uint32> openingLead{"fg.openlead", 0};
    RaidObs::ObsValue<uint8> openingHeld{"fg.openheld", 0};
    uint32 ritualMs = 0;
    bool ritualRan = false;

    uint32 fightMs = 0;
    bool fightRan = false;
    uint32 tankSinceMs = 0;
    bool tankHeld = false;
    RaidObs::ObsValue<uint8> petsFree{"fg.petsfree", 0};

    std::unordered_map<ObjectGuid, Position> gasClouds;
    std::unordered_map<ObjectGuid, Position> gasSteps;
    bool gasStepsOpen = true;
    ObjectGuid gasPending;
    Position gasPendingAt;
    uint32 gasPendingMs = 0;

    std::unordered_map<ObjectGuid, Stand> stands;
};

FgState const* LiveState(PlayerbotAI* botAI);
FgState const* OpeningState(PlayerbotAI* botAI);
Position const* FarAnchors(FgState const& state, uint8 group);
Position const& SporeAnchor(FgState const& state, uint8 group);
uint8 SporeGroupOf(FgState const& state, Player* member);
uint8 StackGroup(FgState const& state, uint8 group);
bool SeatedOn(FgState const& state, Player* member, Position const& anchor);
void NoteFgTankDefensive(PlayerbotAI* botAI);
void NoteFgVileGasCast(uint32 instanceId, Unit* target);
void TickFgEncounter(PlayerbotAI* botAI);
void ResetFgEncounter(PlayerbotAI* botAI);
}

#endif
