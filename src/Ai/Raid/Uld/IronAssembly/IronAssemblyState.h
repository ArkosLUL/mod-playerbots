/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDIRONASSEMBLYSTATE_H
#define PLAYERBOTS_ULDIRONASSEMBLYSTATE_H

#include "IronAssemblyCommon.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"

#include <array>
#include <unordered_map>

namespace UldIronAssembly
{
struct IronAssemblyEncounterState
{
    RaidObs::ObsGuidMap<uint8> spreadSlots{"ironassembly.slot"};

    RaidObs::ObsValue<uint8> membersAlive{"ironassembly.alive"};

    uint32 hazardNoteMs = 0;

    int8 stackShiftHeading = -1;

    uint32 engagedAtMs = 0;

    RaidObs::ObsGuidSet meltdownRunners{"ironassembly.meltdownrun"};

    uint32 blowingCarrierAtMs = 0;
    ObjectGuid blowingCarrier;

    RaidObs::ObsValue<ObjectGuid> rezDruid{"ironassembly.rezdruid"};
    RaidObs::ObsValue<ObjectGuid> rezTank{"ironassembly.reztank"};

    std::unordered_map<ObjectGuid, uint32> tankUpAtMs;

    RaidObs::ObsValue<ObjectGuid> natureTotemShaman{"ironassembly.totem"};
    uint32 natureTotemElectMs = 0;

    Position ringFloorCentre;
    float ringFloorRadius = 0.0f;
    std::array<bool, ULDUAR_IRON_ASSEMBLY_SPREAD_RING_SAMPLES> ringOnFloor{};
};

extern RaidInstanceState<IronAssemblyEncounterState> ironAssemblyStates;

IronAssemblyEncounterState& IronAssemblyStateFor(Player* bot);
void UpdateIronAssemblyEngage(Player* bot, IronAssemblyTargets const& targets);
void TickIronAssemblyObs(Player* bot, IronAssemblyTargets const& targets);

bool IronAssemblyOpenerBurstWindowOpen(PlayerbotAI* botAI);

void ResetIronAssemblyEncounterState(Player* bot, bool clearInstance);
bool IronAssemblyEncounterStateIsStale(PlayerbotAI* botAI);
bool IronAssemblyBotHasEncounterState(Player* bot);
}

#endif
