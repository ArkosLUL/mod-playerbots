/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDIRONASSEMBLYSTATE_H
#define PLAYERBOTS_ULDIRONASSEMBLYSTATE_H

#include "IronAssemblyCommon.h"
#include "ObjectGuid.h"
#include "RaidObs.h"
#include "RaidPredictiveHealing.h"

#include <ctime>
#include <unordered_map>

namespace UldIronAssembly
{
struct IronAssemblyLastRune
{
    bool taken = false;
    bool arrived = false;
    Position rune;
    time_t laidAt = 0;
    float heading = 0.0f;
    Position pull;
    Position tank;
    Position meltdown;
    uint32 electedAtMs = 0;
};

struct IronAssemblyEncounterState
{
    RaidObs::ObsGuidMap<uint8> spreadSlots{"ironassembly.slot"};

    RaidObs::ObsValue<uint8> membersAlive{"ironassembly.alive"};

    uint32 hazardNoteMs = 0;

    int8 stackShiftHeading = -1;

    uint32 engagedAtMs = 0;

    RaidObs::ObsGuidSet meltdownRunners{"ironassembly.meltdownrun"};

    RaidObs::ObsValue<ObjectGuid> rezDruid{"ironassembly.rezdruid"};
    RaidObs::ObsValue<ObjectGuid> rezTank{"ironassembly.reztank"};

    std::unordered_map<ObjectGuid, uint32> tankUpAtMs;

    RaidObs::ObsValue<ObjectGuid> natureTotemShaman{"ironassembly.totem"};
    uint32 natureTotemElectMs = 0;

    IronAssemblyLastRune lastRune;
    uint32 steelbreakerAloneAtMs = 0;

    PredictiveHealing::Prediction prediction{"ironassembly.ahead", "ironassembly.spike"};

    uint32 refreshMs = 0;
};

IronAssemblyEncounterState const* IronAssemblyStateOf(Player const* bot);
void TickIronAssembly(PlayerbotAI* botAI);
void ResetIronAssemblyEncounter(PlayerbotAI* botAI);

bool IronAssemblyOpenerBurstWindowOpen(PlayerbotAI* botAI);

void IronAssemblyNoteSpikeHeal(Player* healer, PredictiveHealing::SpikeAnswer const& answer);

void ResetIronAssemblyEncounterState(Player* bot, bool clearInstance);
bool IronAssemblyEncounterStateIsStale(PlayerbotAI* botAI);
bool IronAssemblyBotHasEncounterState(Player* bot);
}

#endif
