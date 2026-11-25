/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSADRAKESSTATE_H
#define PLAYERBOTS_ICCSINDRAGOSADRAKESSTATE_H

#include <unordered_map>
#include <vector>

#include "ICCSindragosaAddsCommon.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"

namespace IccSindragosa
{
enum class StandRole : uint8
{
    None,
    Tank,
    Melee,
    Ranged
};

struct Stand
{
    uint8 drake = 0;
    StandRole role = StandRole::None;
    Position spot;
    bool parked = false;
    bool alt = false;
    uint32 altTriedMs = 0;
};

struct Impact
{
    Position spot;
    uint32 untilMs = 0;
};

struct DrakeState
{
    uint32 scanMs = 0;
    bool scanned = false;
    std::vector<Position> puddles;
    bool blastCasting = false;
    ObjectGuid blastTarget;
    Position blastSpot;
    std::vector<Impact> impacts;

    uint32 dutyMs = 0;
    bool dutiesRan = false;
    RaidObs::ObsGuidMap<uint8> tank{"sg.drake.tank"};
    std::unordered_map<ObjectGuid, uint8> healerDrake;
    RaidObs::ObsGuidSet brake{"sg.drake.brake"};
    RaidObs::ObsValue<uint8> air{"sg.drake.air"};

    bool roarClock = false;
    bool roarCasting = false;
    uint32 roarDueMs = 0;

    uint32 humanCallMs = 0;
    bool humanCallRan = false;

    std::unordered_map<ObjectGuid, Stand> stands;
    std::unordered_map<ObjectGuid, TargetMemo> targets;
};

extern RaidInstanceState<DrakeState> drakeStates;

DrakeState* LiveDrakes(PlayerbotAI* botAI);
uint8 OwnedIndex(DrakeState const& st, Player* bot);

void TickSgDrakesEncounter(PlayerbotAI* botAI);
}

#endif
