/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDESTATE_H
#define PLAYERBOTS_ICCPUTRICIDESTATE_H

#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "ObjectGuid.h"
#include "Position.h"
#include "PutricideCommon.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"

namespace IccPutricide
{
struct Puddle
{
    ObjectGuid guid;
    Position at;
    float radius = 0.0f;
};

struct Bomb
{
    Position at;
    uint32 ageMs = 0;
};

struct Goo
{
    Position at;
    uint32 landsMs = 0;
};

struct GooOrigin
{
    uint32 castMs = 0;
    Position at;
    Position from;
};

struct Add
{
    ObjectGuid guid;
    ObjectGuid victim;
    uint8 stacks = 0;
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

struct PpState
{
    uint32 scanMs = 0;
    bool scanned = false;
    uint8 phase = 1;
    bool passive = false;
    std::vector<Add> oozes;
    std::vector<Add> clouds;
    std::vector<Puddle> puddles;
    std::vector<Bomb> bombs;
    std::vector<Goo> goo;
    std::vector<GooOrigin> gooOrigins;
    ObjectGuid abomination;
    std::vector<ObjectGuid> carriers;
    std::unordered_set<ObjectGuid> sick;
    std::unordered_map<ObjectGuid, uint8> mutated;
    int32 sinceAppMs = -1;

    uint32 dutyMs = 0;
    bool dutiesRan = false;
    RaidObs::ObsValue<uint8> spot{"pp.spot"};
    Position spotPos;
    Position tankStand;
    RaidObs::ObsGuidMap<uint8> slot{"pp.slot"};
    bool arrived = false;
    RaidObs::ObsValue<bool> rings{"pp.rings"};
    RaidObs::ObsValue<ObjectGuid> driver{"pp.driver"};
    ObjectGuid eating;
    RaidObs::ObsGuidMap<ObjectGuid> receiver{"pp.receiver"};
    RaidObs::ObsGuidSet brake{"pp.brake"};
    ObjectGuid holder;
    uint8 holderStart = 0;
    uint32 holderSinceMs = 0;
    uint32 phase3Ms = 0;

    uint32 humanCallMs = 0;
    bool humanCallRan = false;

    std::unordered_map<ObjectGuid, Stand> stands;
    std::unordered_map<ObjectGuid, Position> kiteDir;
    std::unordered_map<ObjectGuid, TargetMemo> targets;
    std::unordered_map<ObjectGuid, HazardMemo> hazards;
};

extern RaidInstanceState<PpState> ppStates;

PpState* LiveState(PlayerbotAI* botAI, Creature** boss = nullptr);
std::vector<Creature*> Resolve(Player* bot, std::vector<Add> const& adds);
Creature* KillPick(Player* bot, std::vector<Add> const& adds);
bool IsVictimOf(std::vector<Add> const& adds, ObjectGuid guid);
bool IsHolder(Player* bot, PpState const& st);
bool IsTankHolder(Player* bot, PpState const& st);
bool CloudRepicking(Add const& cloud);
Creature* KiteCloud(PpState const& st, Player* bot);
bool IsCarrier(PpState const& st, Player* bot);

void TickPpEncounter(PlayerbotAI* botAI);
}

#endif
