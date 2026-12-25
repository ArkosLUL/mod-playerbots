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
    OS_DATA_TENEBRON, NpcId::Tenebron, 0, nullptr, "tenebron.target", nullptr, "tenebron.defensive"};
inline constexpr SoloDrake SHADRON = {OS_DATA_SHADRON,
                                      NpcId::Shadron,
                                      NpcId::DiscipleOfShadron,
                                      &DrakesEncounterState::shadronSquad,
                                      "shadron.target",
                                      "shadron.realm",
                                      "shadron.defensive"};
inline constexpr SoloDrake VESPERON = {OS_DATA_VESPERON,
                                       NpcId::Vesperon,
                                       NpcId::DiscipleOfVesperon,
                                       &DrakesEncounterState::vesperonSquad,
                                       "vesperon.target",
                                       "vesperon.realm",
                                       "vesperon.defensive"};

bool InDrakeSquad(Player* bot, SoloDrake const& drake);
void TickSoloDrake(PlayerbotAI* botAI, SoloDrake const& drake);
void ResetDrakesEncounter(PlayerbotAI* botAI);
}

#endif
