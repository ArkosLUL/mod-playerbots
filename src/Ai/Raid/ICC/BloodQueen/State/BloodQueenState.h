/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODQUEENSTATE_H
#define PLAYERBOTS_ICCBLOODQUEENSTATE_H

#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "BloodQueenCommon.h"
#include "ObjectGuid.h"
#include "RaidDefensive.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"

namespace IccBloodQueen
{
constexpr uint8 GROUP_MAX = 5;

enum class TankRole : uint8
{
    None = 0,
    Main = 1,
    Mirror = 2,
    Spare = 3
};

enum class StandKind : uint8
{
    None,
    Tank,
    Mirror,
    Group,
    Node,
    Air,
    Tremor
};

struct Stand
{
    StandKind kind = StandKind::None;
    Position spot;
    bool parked = false;
    bool waits = false;
};

struct LanePlan
{
    uint8 lane = 0;
    int8 dir = 1;
    int16 next = 0;
};

struct BqlState
{
    uint32 pullMs = 0;
    bool vampireSeen = false;
    uint32 vampires = 0;

    uint32 scanMs = 0;
    bool scanned = false;
    std::vector<Position> shadows;
    std::vector<ObjectGuid> shadowOwners;

    uint32 dutyMs = 0;
    bool dutiesRan = false;
    ObjectGuid mainTank;
    bool mirrorLinked = false;
    RaidObs::ObsGuidMap<uint8> tank{"bql.tank"};
    RaidObs::ObsGuidMap<uint8> slot{"bql.slot"};
    RaidObs::ObsGuidMap<uint8> airslot{"bql.airslot"};
    RaidObs::ObsGuidMap<uint8> group{"bql.group"};
    RaidObs::ObsGuidMap<ObjectGuid> bite{"bql.bite"};
    RaidObs::ObsGuidMap<uint8> biteHold{"bql.bitehold"};
    RaidObs::ObsGuidSet biteCall{"bql.bitecall"};
    std::unordered_map<ObjectGuid, uint64> damage;
    RaidObs::ObsGuidMap<ObjectGuid> cc{"bql.cc"};
    std::unordered_map<ObjectGuid, uint32> looseSince;
    RaidObs::ObsGuidSet kill{"bql.kill"};
    RaidObs::ObsGuidMap<ObjectGuid> massDispel{"bql.massdispel"};
    RaidObs::ObsGuidSet wardKeeper{"bql.wardkeeper"};
    RaidObs::ObsGuidSet mirrorHealer{"bql.mirrorhealer"};
    RaidObs::ObsGuidMap<uint8> tremor{"bql.tremor"};
    RaidObs::ObsGuidMap<ObjectGuid> tremorParty{"bql.tremorparty"};
    RaidObs::ObsGuidMap<uint8> curve{"bql.curve"};
    RaidObs::ObsGuidSet brake{"bql.brake"};
    std::unordered_set<ObjectGuid> holderBrake;
    std::unordered_set<ObjectGuid> vampireBrake;

    Position herLatch;
    bool herLatched = false;
    Position herLast;
    uint32 herStillMs = 0;
    Position groupSpots[GROUP_MAX];
    bool groupValid[GROUP_MAX] = {};
    float groupOffset[GROUP_MAX] = {};
    bool groupOffsetHeld[GROUP_MAX] = {};
    Position vampireSpot;
    bool vampireSpotValid = false;
    ObjectGuid vampireSpotFor;

    IccBqlPhase phase = IccBqlPhase::Ground;
    uint32 nextCenterMs = 0;
    uint32 centerSinceMs = 0;
    bool centerArrived = false;
    uint32 centerArrivedMs = 0;
    bool whirlSeen = false;
    uint32 whirlLastMs = 0;
    bool whirlDone = false;
    uint32 nextWhirlMs = 0;

    Position pactPlace;
    bool pactPlaced = false;
    uint32 pactSinceMs = 0;
    ObjectGuid pactHuman;
    RaidObs::ObsGuidMap<RaidCover> pactCover{"bql.pactcover"};
    uint32 pactCoverFor = 0;
    bool pactCovered = false;

    ObjectGuid firstVampireHunter;
    ObjectGuid firstVampireTransferBy;
    RaidObs::ObsGuidSet firstVampire{"bql.firstvampire"};

    uint32 humanCallMs = 0;
    bool humanCallRan = false;

    std::unordered_map<ObjectGuid, LanePlan> lanes;
    std::unordered_map<ObjectGuid, Stand> stands;
};

bool InShadow(BqlState const& st, Position const& pos, float reach);
bool IsWalkOpen(BqlState const& st, Position const& from, Position const& to);
bool IsAirSpread(BqlState const& st);
bool IsWhirlAhead(BqlState const& st);
bool IsBiteHeld(Player* member);
TankRole RoleOf(BqlState const& st, Player* bot);
BqlState const* LiveState(PlayerbotAI* botAI, Creature** queen = nullptr);
Player* MainTank(BqlState const& st, Player* bot);
Player* MirrorTank(BqlState const& st, Player* bot);
void AddBqlDamage(uint32 instanceId, ObjectGuid player, uint32 damage);
void TickBqlEncounter(PlayerbotAI* botAI);
void ResetBqlEncounter(PlayerbotAI* botAI);
}

#endif
