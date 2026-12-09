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
#include "RaidDefensive.h"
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

struct DbsState
{
    uint32 scanMs = 0;
    bool scanned = false;
    std::vector<ObjectGuid> beasts;
    std::unordered_set<ObjectGuid> beastsSeen;
    uint32 waveMs = 0;
    bool waveSeen = false;
    uint32 wave = 0;
    uint32 waveStartMs = 0;

    RaidObs::ObsGuidSet meleeBeast{"dbs.meleebeast"};
    uint32 meleeWave = 0;
    RaidObs::ObsGuidMap<ObjectGuid> shadowfury{"dbs.shadowfury"};
    uint32 shadowfuryWave = 0;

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
    std::vector<ObjectGuid> markOrder;
    RaidObs::ObsGuidMap<ObjectGuid> protect{"dbs.protect"};
    RaidObs::ObsGuidMap<RaidCover> cover{"dbs.cover"};
    std::unordered_map<ObjectGuid, uint32> coverSince;
    uint32 coverEndsMs = 0;
    bool coverRunning = false;
    RaidCover coverLast = RaidCover::None;

    uint32 powerLast = 0;
    uint32 powerCycle = 0;
    std::unordered_map<ObjectGuid, uint32> defensiveCycle;
    bool humanFrenzyCalled = false;
    uint32 humanPeakCall = 0;
    uint32 humanCallMs = 0;
    bool humanCallRan = false;

    std::unordered_map<ObjectGuid, Stand> stands;
};

DbsState const* LiveState(PlayerbotAI* botAI);
std::vector<Creature*> LiveBeasts(Player* bot, DbsState const& state);
void NoteDbsTankDefensive(PlayerbotAI* botAI);
void TickDbsEncounter(PlayerbotAI* botAI);
void ResetDbsEncounter(PlayerbotAI* botAI);
}

#endif
