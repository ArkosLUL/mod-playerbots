/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_ANUBREKHANSTATE_H
#define _PLAYERBOT_ANUBREKHANSTATE_H

#include "ObjectGuid.h"
#include "RaidGeometry.h"
#include "RaidObs.h"

#include <unordered_map>

class Player;
class PlayerbotAI;

namespace NaxxAnubrekhan
{
enum class SwarmPhase : uint8
{
    Normal = 1,
    Swarm = 2,
    Cast = 3
};

struct RangedSlot
{
    float bearing = 0.0f;
    float yards = 0.0f;
    RaidRows::Point at;
};

struct AnubrekhanEncounterState
{
    uint32 fightStartMs = 0;
    uint32 refreshedMs = 0;

    RaidObs::ObsValue<SwarmPhase> phase{"rekhan.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"rekhan.holder"};

    RaidObs::ObsValue<uint32> swarms{"rekhan.swarms"};
    uint32 swarmCastMs = 0;
    float swarmBearing = 0.0f;
    float swarmTurn = 1.0f;
    RaidObs::ObsValue<ObjectGuid> packHunter{"rekhan.pack"};
    RaidObs::ObsValue<bool> burstHeld{"rekhan.bursthold"};
    bool tankButtonSpent = false;

    std::unordered_map<ObjectGuid, RangedSlot> slots;
};

AnubrekhanEncounterState const& AnubrekhanStateOf(Player* bot);

void TickAnubrekhan(PlayerbotAI* botAI);
void ResetAnubrekhan(PlayerbotAI* botAI);
}

#endif
