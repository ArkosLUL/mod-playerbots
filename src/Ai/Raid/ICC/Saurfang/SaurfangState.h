/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSAURFANGSTATE_H
#define PLAYERBOTS_ICCSAURFANGSTATE_H

#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "ObjectGuid.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"
#include "SaurfangCommon.h"

namespace IccSaurfang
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

struct DbsState
{
    uint32 scanMs = 0;
    bool scanned = false;
    std::vector<ObjectGuid> beasts;
    std::unordered_set<ObjectGuid> beastsSeen;
    uint32 waveMs = 0;
    bool waveSeen = false;

    uint32 rosterMs = 0;
    bool rosterBuilt = false;
    std::vector<ObjectGuid> rangedDps;
    RaidObs::ObsGuidMap<uint8> slot{"dbs.slot"};

    uint32 dutyMs = 0;
    bool dutiesRan = false;
    RaidObs::ObsGuidMap<ObjectGuid> kill{"dbs.kill"};
    RaidObs::ObsGuidMap<ObjectGuid> control{"dbs.cc"};
    std::unordered_map<ObjectGuid, uint32> controlSince;
    RaidObs::ObsGuidMap<ObjectGuid> markHealer{"dbs.markheal"};
    RaidObs::ObsGuidMap<ObjectGuid> protect{"dbs.protect"};

    uint32 powerLast = 0;
    uint32 powerCycle = 0;
    std::unordered_map<ObjectGuid, uint32> defensiveCycle;
    bool humanFrenzyCalled = false;
    uint32 humanPeakCall = 0;
    uint32 humanCallMs = 0;
    bool humanCallRan = false;

    std::unordered_map<ObjectGuid, Stand> stands;
    std::unordered_map<ObjectGuid, TargetMemo> targets;
};

extern RaidInstanceState<DbsState> dbsStates;

DbsState* LiveState(PlayerbotAI* botAI);
std::vector<Creature*> LiveBeasts(Player* bot, DbsState const& state);
void TickDbsEncounter(PlayerbotAI* botAI);
}

#endif
