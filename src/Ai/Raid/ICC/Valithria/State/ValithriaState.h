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
#include "RaidObs.h"
#include "ValithriaCommon.h"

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

struct AbominationWatch
{
    uint32 sprayMs = 0;
    bool engaged = false;
};

struct TrapDuty
{
    ObjectGuid lead;
    int8 side = 0;
    uint8 door = 0;
};

struct VdState
{
    uint32 scanMs = 0;
    bool scanned = false;
    RaidObs::ObsValue<uint8> health{"vd.health"};
    std::vector<ObjectGuid> adds;
    std::vector<ObjectGuid> zombies;
    std::vector<ObjectGuid> abominations;
    std::vector<ObjectGuid> suppressers;
    std::unordered_map<ObjectGuid, int8> addSide;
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
    RaidObs::ObsValue<uint8> portalSkip{"vd.portalskip"};
    bool portalsOpen = false;
    RaidObs::ObsGuidMap<ObjectGuid> tank{"vd.tank"};
    std::unordered_map<ObjectGuid, AbominationWatch> watch;
    std::unordered_set<ObjectGuid> atPillar;
    std::unordered_map<ObjectGuid, uint32> wormBites;
    std::unordered_set<ObjectGuid> burstCovered;
    RaidObs::ObsGuidMap<uint8> side{"vd.side"};
    std::unordered_map<ObjectGuid, ObjectGuid> distract;
    std::unordered_map<ObjectGuid, uint32> distractedMs;
    std::unordered_map<ObjectGuid, ObjectGuid> snarer;
    std::unordered_map<ObjectGuid, uint32> snaredMs;
    std::unordered_map<ObjectGuid, uint32> snareFailMs;
    std::unordered_map<ObjectGuid, int8> kiteDir;
    std::unordered_set<ObjectGuid> escaping;
    std::unordered_map<ObjectGuid, Stand> stands;
    std::unordered_map<ObjectGuid, ObjectGuid> kicks;
    std::unordered_map<ObjectGuid, ObjectGuid> burstKicks;
    std::unordered_map<ObjectGuid, ObjectGuid> freers;
    std::unordered_map<ObjectGuid, ObjectGuid> novas;
    std::unordered_map<ObjectGuid, TrapDuty> traps;
    std::unordered_set<ObjectGuid> trapped;
    ObjectGuid petHunter;
    uint32 humanCallMs = 0;
    bool humanCallRan = false;

    ObjectGuid dreamLeader;
    ObjectGuid dreamCloud;
    ObjectGuid nextCloud;
    uint32 cloudArrivedMs = 0;
    std::unordered_map<ObjectGuid, uint32> popped;
    std::unordered_map<ObjectGuid, ObjectGuid> carryCloud;
    std::unordered_map<ObjectGuid, int32> vigorSeen;
    bool landingSet = false;
    std::unordered_map<ObjectGuid, Position> landings;
    std::unordered_set<ObjectGuid> inDream;
    std::unordered_map<ObjectGuid, uint32> dreamLeftMs;
};

VdState const* LiveState(PlayerbotAI* botAI, Creature** valithria = nullptr);
VdState const* VdStateOf(Player* bot);
void MarkVdSnareCast(Player* bot, ObjectGuid const& unit, bool cast);
void MarkVdDistractCast(Player* bot, ObjectGuid const& zombie);
bool IsVdRtiUnchecked(PlayerbotAI* botAI);
void TickVdEncounter(PlayerbotAI* botAI);
void ResetVdEncounter(PlayerbotAI* botAI);
}

#endif
