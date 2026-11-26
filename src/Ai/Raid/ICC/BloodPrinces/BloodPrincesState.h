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
#include "RaidInstanceState.h"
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
};

struct TargetMemo
{
    uint32 ms = 0;
    bool set = false;
    Unit* pick = nullptr;
};

struct BpcState
{
    uint32 scanMs = 0;
    bool scanned = false;
    std::vector<ObjectGuid> bombs;
    std::vector<ObjectGuid> nuclei;
    std::vector<ObjectGuid> balls;
    std::vector<Position> vortices;

    uint32 dutyMs = 0;
    bool dutiesRan = false;
    RaidObs::ObsGuidMap<uint8> tank{"bpc.tank"};
    RaidObs::ObsGuidMap<uint8> slot{"bpc.slot"};
    RaidObs::ObsGuidMap<ObjectGuid> bomb{"bpc.bomb"};
    RaidObs::ObsGuidMap<ObjectGuid> petBomb{"bpc.petbomb"};
    RaidObs::ObsGuidSet soak{"bpc.soak"};
    ObjectGuid soakBall;
    RaidObs::ObsGuidMap<ObjectGuid> dispel{"bpc.dispel"};
    RaidObs::ObsGuidSet brake{"bpc.brake"};
    std::unordered_set<ObjectGuid> scatter;
    std::unordered_set<ObjectGuid> scatterShared;
    std::unordered_map<ObjectGuid, uint8> scatterHits;
    uint32 scatterUntilMs = 0;
    bool kelesethParked = false;

    uint32 humanCallMs = 0;
    bool humanCallRan = false;

    std::unordered_map<ObjectGuid, Stand> stands;
    std::unordered_map<ObjectGuid, TargetMemo> targets;
};

extern RaidInstanceState<BpcState> bpcStates;

bool InVortex(BpcState const& st, Position const& pos, float reach);
BpcState* LiveState(PlayerbotAI* botAI, Creature** valanar = nullptr);
uint8 OwnedBy(BpcState const& st, Player* bot);
void TickBpcEncounter(PlayerbotAI* botAI);
}

#endif
