/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_HEIGANSTATE_H
#define _PLAYERBOT_HEIGANSTATE_H

#include "NaxxLead.h"
#include "ObjectGuid.h"
#include "RaidObs.h"

class Player;
class PlayerbotAI;

namespace NaxxHeigan
{
enum class Phase : uint8
{
    None = 0,
    SlowDance = 1,
    FastDance = 2
};

struct HeiganEncounterState
{
    uint32 fightStartMs = 0;
    uint32 refreshedMs = 0;
    uint32 sharedTick = 0;

    RaidObs::ObsValue<Phase> phase{"heigan.phase"};
    uint32 phaseMs = 0;
    RaidObs::ObsValue<bool> synced{"heigan.clock"};
    RaidObs::ObsValue<uint32> place{"heigan.place"};

    RaidObs::ObsValue<ObjectGuid> holder{"heigan.holder"};
    uint32 tankHeldMs = 0;
    Naxxramas::TankLead lead{"heigan.opened", "heigan.braked"};

    RaidObs::ObsValue<uint32> fevered{"heigan.fevered"};
    RaidObs::ObsValue<ObjectGuid> packHunter{"heigan.pack"};
    RaidObs::ObsValue<bool> meleeBurstHeld{"heigan.burst.held.melee"};
    RaidObs::ObsValue<bool> rangedBurstHeld{"heigan.burst.held.ranged"};
};

HeiganEncounterState const& HeiganStateOf(Player* bot);
uint32 FightMs(Player* bot);

void TickHeigan(PlayerbotAI* botAI);
void ResetHeigan(PlayerbotAI* botAI);
}

#endif
