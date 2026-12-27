/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GLUTHSTATE_H
#define _PLAYERBOT_GLUTHSTATE_H

#include "NaxxLead.h"
#include "ObjectGuid.h"
#include "RaidObs.h"
#include <unordered_map>
#include <vector>

class Player;
class PlayerbotAI;

namespace NaxxGluth
{
enum class Phase : uint8
{
    None = 0,
    Fight = 1,
    Decimate = 2
};

struct GluthEncounterState
{
    uint32 fightStartMs = 0;
    uint32 refreshedMs = 0;
    uint32 sharedTick = 0;

    RaidObs::ObsValue<Phase> phase{"gluth.phase"};
    uint32 decimatedMs = 0;
    uint32 decimateDueMs = 0;
    uint32 enragedMs = 0;

    RaidObs::ObsValue<ObjectGuid> holder{"gluth.holder"};
    RaidObs::ObsValue<uint32> wounds{"gluth.wounds"};
    Naxxramas::TankLead lead{"gluth.opened", "gluth.braked"};

    std::vector<ObjectGuid> kiters;
    RaidObs::ObsValue<ObjectGuid> kiter{"gluth.kiter"};
    uint32 trapSeenMs = 0;

    std::unordered_map<ObjectGuid, ObjectGuid> marks;
    RaidObs::ObsValue<bool> burstHeld{"gluth.burst.held"};
};

GluthEncounterState const& GluthStateOf(Player* bot);
uint32 FightMs(Player* bot);
uint32 MsToDecimate(Player* bot);
uint32 MsToEnrage(Player* bot);
bool DecimatedWithin(Player* bot, uint32 fromMs, uint32 toMs);

void TickGluth(PlayerbotAI* botAI);
void ResetGluth(PlayerbotAI* botAI);
}

#endif
