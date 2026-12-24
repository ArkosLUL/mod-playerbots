/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONSTATE_H
#define PLAYERBOTS_RSHALIONSTATE_H

#include <unordered_map>
#include <unordered_set>

#include "ObjectGuid.h"
#include "RaidObs.h"

class Creature;
class Player;
class PlayerbotAI;

namespace RsHalion
{
enum class HalionRealm : uint32
{
    Physical = 1,
    Twilight = 2
};

enum class MeteorTarget : uint8
{
    Raid,
    TankHome,
    TankEscape
};

enum class MeteorSide : uint8
{
    None,
    A,
    B
};

struct MeteorPingPong
{
    uint32 count = 0;
    uint32 tankMeteorTime = 0;
    uint32 tankReturnTime = 0;
    std::unordered_set<ObjectGuid> seenMarks;
};

struct CutterTiming
{
    uint32 lastShootTime = 0;
    bool active = false;
    uint32 encounterStart = 0;
    ObjectGuid bossGuid;
    float spinSign = 0.0f;
    float lastOrbAngle = 0.0f;
    bool hasOrbAngle = false;
};

struct PortalAddGate
{
    uint32 armTime = 0;
    uint32 lastAddAliveTime = 0;
    uint32 searchedMs = 0;
};

struct HalionCorporeality
{
    uint8 physicalIndex = 0;
    uint32 physicalStamp = 0;
    uint8 twilightIndex = 0;
    uint32 twilightStamp = 0;
    ObjectGuid physicalGuid;
};

struct BossHealth
{
    uint8 pct = 0;
    uint32 stamp = 0;
};

struct HalionMine
{
    bool meteorCommitted = false;
    bool rallyCommitted = false;
    bool combustionReturning = false;
    bool consumptionRunning = false;
    MeteorSide meteorSide = MeteorSide::None;
    bool beamDanger = false;
    uint32 beamReadMs = 0;
    ObjectGuid portalTarget;
    uint32 portalSeenMs = 0;
};

struct HalionState
{
    uint32 refreshedMs = 0;
    HalionCorporeality corporeality;
    BossHealth bossHealth;
    CutterTiming cutterTiming;
    MeteorPingPong meteors;
    PortalAddGate portalAddGate;
    uint32 portalCountdownShown = 0;
    std::unordered_map<ObjectGuid, HalionMine> mine;
    RaidObs::ObsGuidMap<HalionRealm> side{"hal.side"};
    RaidObs::ObsValue<uint32> phase{"hal.phase"};
    RaidObs::ObsValue<uint32> physicalStep{"hal.corpphys"};
    RaidObs::ObsValue<uint32> twilightStep{"hal.corptwi"};
    RaidObs::ObsValue<ObjectGuid> physicalHolder{"hal.tank"};
    RaidObs::ObsValue<ObjectGuid> twilightHolder{"hal.twitank"};
    RaidObs::ObsValue<bool> cutterFiring{"hal.cutter"};
};

HalionState const* StateOf(Player* bot);
HalionMine* Mine(Player* self);
bool ShowPortalCountdown(Player* self, uint32 shown);

void OnMeteorMark(Creature* mark, MeteorTarget target);
void OnAddAlive(Creature* add);

void TickHalion(PlayerbotAI* botAI);
void ResetHalion(PlayerbotAI* botAI);
}

#endif
