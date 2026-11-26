/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCVALITHRIASTATE_H
#define PLAYERBOTS_ICCVALITHRIASTATE_H

#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "ObjectGuid.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"
#include "ValithriaCommon.h"

class Unit;

namespace IccValithria
{
struct Stand
{
    bool set = false;
    Position spot;
    bool parked = false;
};

struct Column
{
    Position pos;
    uint32 seenMs = 0;
};

struct TargetMemo
{
    uint32 ms = 0;
    bool set = false;
    Unit* pick = nullptr;
};

struct OwnedMemo
{
    uint32 ms = 0;
    bool set = false;
    bool owned = false;
    bool kiting = false;
};

struct VdState
{
    uint32 scanMs = 0;
    bool scanned = false;
    std::vector<ObjectGuid> adds;
    std::vector<ObjectGuid> zombies;
    std::vector<ObjectGuid> abominations;
    std::vector<ObjectGuid> preEffects;
    std::vector<ObjectGuid> portals;
    std::vector<Position> voids;
    std::unordered_map<ObjectGuid, Column> columns;
    std::vector<ObjectGuid> clouds;

    uint32 dutyMs = 0;
    bool dutiesRan = false;
    RaidObs::ObsGuidMap<uint8> healer{"vd.healer"};
    RaidObs::ObsGuidMap<ObjectGuid> portalClaim{"vd.portalclaim"};
    std::unordered_map<ObjectGuid, Position> claimSpot;
    RaidObs::ObsGuidMap<ObjectGuid> tank{"vd.tank"};
    std::unordered_map<ObjectGuid, ObjectGuid> snarer;
    std::unordered_map<ObjectGuid, int8> kiteDir;
    std::unordered_map<ObjectGuid, Stand> stands;
    std::unordered_map<ObjectGuid, ObjectGuid> kicks;
    std::unordered_map<ObjectGuid, ObjectGuid> freers;
    uint32 humanCallMs = 0;
    bool humanCallRan = false;

    ObjectGuid dreamLeader;
    ObjectGuid dreamCloud;
    uint32 cloudArrivedMs = 0;
    std::unordered_map<ObjectGuid, uint32> popped;

    std::unordered_map<ObjectGuid, TargetMemo> targets;
    std::unordered_map<ObjectGuid, OwnedMemo> owned;
};

extern RaidInstanceState<VdState> vdStates;
extern RaidInstanceState<std::unordered_set<ObjectGuid>> vdRtiChecked;

VdState* LiveState(PlayerbotAI* botAI, Creature** valithria = nullptr);
void TickVdEncounter(PlayerbotAI* botAI);
}

#endif
