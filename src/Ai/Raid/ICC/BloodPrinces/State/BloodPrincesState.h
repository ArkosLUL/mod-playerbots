/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODPRINCESSTATE_H
#define PLAYERBOTS_ICCBLOODPRINCESSTATE_H

#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "BloodPrincesCommon.h"
#include "ObjectGuid.h"
#include "RaidObs.h"

namespace IccBloodPrinces
{
enum class StandKind : uint8
{
    None,
    Node,
    Tank
};

struct Stand
{
    StandKind kind = StandKind::None;
    Position spot;
    bool parked = false;
    bool settled = false;
    uint8 arrived = 0;
    uint32 holdingMs = 0;
    bool walkedIn = false;
    bool walkingIn = false;
    uint32 lostMs = 0;
    bool regained = false;
};

enum class PlaceWalk : uint8
{
    None,
    Vortex,
    Bomb,
    Reach,
    Scatter
};

struct Place
{
    PlaceWalk walk = PlaceWalk::None;
    Position goal;
    uint32 walkMs = 0;
    uint32 outMs = 0;
    bool stuck = false;
    bool partway = false;
};

struct BombSeen
{
    float rise = 0.0f;
    uint32 firstMs = 0;
};

struct BombShot
{
    ObjectGuid bomb;
    uint32 castEndMs = 0;
    uint32 landMs = 0;
};

struct BpcState
{
    uint32 pullMs = 0;
    uint32 scanMs = 0;
    bool scanned = false;
    std::vector<ObjectGuid> bombs;
    std::vector<Position> bombTargets;
    std::unordered_set<ObjectGuid> landedBombs;
    std::unordered_map<ObjectGuid, BombSeen> bombSeen;
    uint32 landedMs = 0;
    std::vector<ObjectGuid> nuclei;
    std::vector<ObjectGuid> balls;
    std::vector<Position> vortices;

    uint32 dutyMs = 0;
    bool dutiesRan = false;
    RaidObs::ObsGuidMap<uint8> tank{"bpc.tank"};
    RaidObs::ObsGuidMap<ObjectGuid> misdirect{"bpc.misdirect"};
    bool misdirected = false;
    RaidObs::ObsGuidMap<uint8> slot{"bpc.slot"};
    RaidObs::ObsGuidMap<ObjectGuid> bomb{"bpc.bomb"};
    std::unordered_map<ObjectGuid, BombShot> bombShots;
    RaidObs::ObsGuidMap<ObjectGuid> petBomb{"bpc.petbomb"};
    RaidObs::ObsGuidSet soak{"bpc.soak"};
    ObjectGuid soakBall;
    ObjectGuid soakVictim;
    RaidObs::ObsGuidSet hymn{"bpc.hymn"};
    RaidObs::ObsGuidMap<ObjectGuid> dispel{"bpc.dispel"};
    RaidObs::ObsGuidMap<ObjectGuid> massDispel{"bpc.massdispel"};
    RaidObs::ObsGuidSet brake{"bpc.brake"};
    std::unordered_map<ObjectGuid, Place> places;
    std::unordered_map<ObjectGuid, uint8> scatterHits;
    uint32 scatterUntilMs = 0;
    bool kelesethParked = false;

    uint32 humanCallMs = 0;
    bool humanCallRan = false;
    bool openingReady = false;

    std::unordered_map<ObjectGuid, Stand> stands;
    std::unordered_map<ObjectGuid, std::vector<uint32>> petSplash;
};

bool InVortex(BpcState const& st, Position const& pos, float reach);
BpcState const* LiveState(PlayerbotAI* botAI);
BpcState const* OpeningState(PlayerbotAI* botAI);
BpcState const* StandState(PlayerbotAI* botAI);
uint8 OwnedBy(BpcState const& st, Player* bot);
void TickBpcEncounter(PlayerbotAI* botAI);
void ResetBpcEncounter(PlayerbotAI* botAI);
}

#endif
