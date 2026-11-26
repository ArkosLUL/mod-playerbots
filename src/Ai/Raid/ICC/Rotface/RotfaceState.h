/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCROTFACESTATE_H
#define PLAYERBOTS_ICCROTFACESTATE_H

#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "ObjectGuid.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"
#include "RotfaceCommon.h"

namespace IccRotface
{
struct Mark
{
    Position at;
    uint32 landsMs = 0;
};

struct Wet
{
    Position at;
    bool flooding = false;
    int32 warningLeftMs = 0;
};

struct Hazard
{
    Position at;
    float radius = 0.0f;
    char const* kind = "";
    bool urgent = false;
};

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

struct HazardMemo
{
    uint32 ms = 0;
    bool set = false;
    std::vector<Hazard> hazards;
};

struct RfState
{
    uint32 scanMs = 0;
    bool scanned = false;
    std::vector<ObjectGuid> bigOozes;
    std::vector<ObjectGuid> littleOozes;
    std::vector<Position> sticky;
    std::vector<Mark> marks;
    std::vector<Wet> wet;
    std::vector<ObjectGuid> gasCarriers;
    std::unordered_map<ObjectGuid, Position> burstFrom;
    bool spray = false;
    float sprayAxis = 0.0f;
    RaidObs::ObsValue<uint8> flood{"rf.flood"};
    int8 lastWetQuadrant = -1;

    uint32 dutyMs = 0;
    bool dutiesRan = false;
    RaidObs::ObsValue<ObjectGuid> kiter{"rf.kiter"};
    ObjectGuid holder;
    RaidObs::ObsGuidMap<uint8> slot{"rf.slot"};
    RaidObs::ObsValue<uint8> oozeSpot{"rf.oozespot"};
    RaidObs::ObsGuidMap<ObjectGuid> dispel{"rf.dispel"};
    std::unordered_map<ObjectGuid, ObjectGuid> cureWalk;
    RaidObs::ObsValue<ObjectGuid> freer{"rf.freedom"};
    std::unordered_set<ObjectGuid> carriers;
    bool dragging = false;
    int8 kiteDir = 1;
    bool kiteWading = false;

    uint32 humanCallMs = 0;
    bool humanCallRan = false;

    std::unordered_map<ObjectGuid, Stand> stands;
    std::unordered_map<ObjectGuid, TargetMemo> targets;
    std::unordered_map<ObjectGuid, HazardMemo> hazards;
};

extern RaidInstanceState<RfState> rfStates;

RfState* LiveState(PlayerbotAI* botAI, Creature** boss = nullptr);
void TickRfEncounter(PlayerbotAI* botAI);
}

#endif
