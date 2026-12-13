/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSAURFANGSTATE_H
#define PLAYERBOTS_ICCSAURFANGSTATE_H

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "ObjectGuid.h"
#include "RaidDefensive.h"
#include "RaidObs.h"
#include "SaurfangCommon.h"

namespace IccSaurfang
{
enum class StandKind : uint8
{
    Own,
    Kite,
    Trap
};

struct Stand
{
    uint8 id = 0;
    StandKind kind = StandKind::Own;
    Position spot;
    bool held = false;
    bool parked = false;
};

struct Opening
{
    char const* stand = nullptr;
    std::string army;
    char const* circle = nullptr;
};

struct DbsState
{
    bool introSeen = false;
    bool introRunning = false;
    bool horde = false;
    uint32 introMs = 0;
    uint32 introTickMs = 0;
    bool stepSeen = false;
    uint32 stepMs = 0;
    std::unordered_map<ObjectGuid, uint32> armyMs;
    bool pulled = false;
    uint32 pullMs = 0;
    std::unordered_map<ObjectGuid, Opening> opening;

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
    RaidObs::ObsGuidSet heldBeasts{"dbs.held"};
    RaidObs::ObsGuidMap<ObjectGuid> shadowfury{"dbs.shadowfury"};
    uint32 shadowfuryWave = 0;
    RaidObs::ObsGuidMap<ObjectGuid> stun{"dbs.stun"};
    ObjectGuid stunRogue;
    RaidObs::ObsGuidMap<ObjectGuid> tricks{"dbs.tricks"};
    uint32 tricksWave = 0;

    bool novaCasting = false;
    bool novaLanded = false;
    uint32 novaMs = 0;

    RaidObs::ObsGuidMap<uint8> kite{"dbs.kite"};
    std::unordered_map<ObjectGuid, ObjectGuid> kiteBeast;
    RaidObs::ObsGuidMap<ObjectGuid> typhoon{"dbs.typhoon"};
    std::unordered_map<ObjectGuid, uint32> typhoonSince;
    RaidObs::ObsGuidMap<uint8> trap{"dbs.trap"};
    uint8 trapVariant = 0;
    uint32 trapWave[DBS_TRAP_SIDES] = {};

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
DbsState const* IntroState(PlayerbotAI* botAI);
DbsState const* StandState(PlayerbotAI* botAI);
std::vector<Creature*> LiveBeasts(Player* bot, DbsState const& state);
void NoteDbsTankDefensive(PlayerbotAI* botAI);
void NoteDbsArmyCast(PlayerbotAI* botAI);
void TickDbsEncounter(PlayerbotAI* botAI);
void ResetDbsEncounter(PlayerbotAI* botAI);
}

#endif
