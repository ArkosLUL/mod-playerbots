/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_DRAKESSTATE_H
#define _PLAYERBOT_DRAKESSTATE_H

#include "OSShared.h"
#include "RaidObs.h"

class PlayerbotAI;

namespace OsDrakes
{
using namespace ObsidianSanctum;

struct DrakeSquad
{
    RaidObs::ObsGuidSet members;
    bool elected = false;
};

struct DrakesEncounterState
{
    uint32 refreshedMs = 0;
    DrakeSquad shadronSquad{RaidObs::ObsGuidSet{"shadron.squad"}};
    DrakeSquad vesperonSquad{RaidObs::ObsGuidSet{"vesperon.squad"}};
    bool offTankWarned = false;
};

struct SoloDrake
{
    uint32 dataId;
    uint32 entry;
    uint32 disciple;
    DrakeSquad DrakesEncounterState::*squad;
    char const* targetKey;
    char const* realmKey;
    char const* defensiveKey;
};

inline constexpr SoloDrake TENEBRON = {
    .dataId = OS_DATA_TENEBRON,
    .entry = NpcId::Tenebron,
    .disciple = 0,
    .squad = nullptr,
    .targetKey = "tenebron.target",
    .realmKey = nullptr,
    .defensiveKey = "tenebron.defensive",
};

inline constexpr SoloDrake SHADRON = {
    .dataId = OS_DATA_SHADRON,
    .entry = NpcId::Shadron,
    .disciple = NpcId::DiscipleOfShadron,
    .squad = &DrakesEncounterState::shadronSquad,
    .targetKey = "shadron.target",
    .realmKey = "shadron.realm",
    .defensiveKey = "shadron.defensive",
};

inline constexpr SoloDrake VESPERON = {
    .dataId = OS_DATA_VESPERON,
    .entry = NpcId::Vesperon,
    .disciple = NpcId::DiscipleOfVesperon,
    .squad = &DrakesEncounterState::vesperonSquad,
    .targetKey = "vesperon.target",
    .realmKey = "vesperon.realm",
    .defensiveKey = "vesperon.defensive",
};

bool InDrakeSquad(Player* bot, SoloDrake const& drake);
void TickSoloDrake(PlayerbotAI* botAI, SoloDrake const& drake);
void ResetDrakesEncounter(PlayerbotAI* botAI);
}

#endif
