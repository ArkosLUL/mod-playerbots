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
    int32 floodLeftMs = 0;
};

enum class StandKind : uint8
{
    None,
    Inner,
    Outer,
    Tank,
    OozeSpot
};

struct Stand
{
    StandKind kind = StandKind::None;
    Position spot;
    bool held = false;
    bool parked = false;
};

struct Birth
{
    ObjectGuid partner;
    uint32 sinceMs = 0;
    bool waiting = false;
};

struct RfState
{
    uint32 engagedMs = 0;
    bool engaged = false;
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
    uint32 tankHeldMs = 0;
    RaidObs::ObsValue<ObjectGuid> taker{"rf.taker"};
    std::unordered_map<ObjectGuid, Position> places;
    bool healersOut = false;
    RaidObs::ObsValue<uint8> oozeSpot{"rf.oozespot"};
    RaidObs::ObsGuidMap<ObjectGuid> dispel{"rf.dispel"};
    std::unordered_map<ObjectGuid, ObjectGuid> cureWalk;
    std::unordered_map<ObjectGuid, Birth> births;
    RaidObs::ObsGuidMap<ObjectGuid> shield{"rf.shield"};
    RaidObs::ObsValue<ObjectGuid> freer{"rf.freedom"};
    RaidObs::ObsGuidMap<ObjectGuid> carrierFreer{"rf.carrierfreedom"};
    RaidObs::ObsValue<ObjectGuid> sacrificer{"rf.sacrifice"};
    uint32 coverMs = 0;
    bool coverSeen = false;
    std::unordered_set<ObjectGuid> carriers;
    std::unordered_map<ObjectGuid, Position> firstSpots;
    bool dragging = false;
    int8 kiteDir = 1;
    bool kiteWading = false;

    uint32 humanCallMs = 0;
    bool humanCallRan = false;

    std::unordered_map<ObjectGuid, Stand> stands;
};

RfState const* LiveState(PlayerbotAI* botAI, Creature** boss = nullptr);
void SetPlace(RfState& st, Player* member, Position const& at, char const* why);
void CommitRfKiteLeg(PlayerbotAI* botAI, int8 dir, bool wade);
void CommitRfDodgePlace(PlayerbotAI* botAI, Position const& at);
void TickRfEncounter(PlayerbotAI* botAI);
void ResetRfEncounter(PlayerbotAI* botAI);
}

#endif
