/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GROBBULUSSTATE_H
#define _PLAYERBOT_GROBBULUSSTATE_H

#include "ObjectGuid.h"
#include "Position.h"
#include "RaidObs.h"
#include <unordered_set>
#include <vector>

class Player;
class PlayerbotAI;

namespace NaxxGrobbulus
{
struct GrobbulusEncounterState
{
    uint32 fightStartMs = 0;
    uint32 refreshedMs = 0;
    uint32 sharedTick = 0;

    RaidObs::ObsValue<ObjectGuid> holder{"grobbulus.holder"};
    bool onCircle = false;
    RaidObs::ObsValue<uint32> stop{"grobbulus.stop"};
    std::unordered_set<ObjectGuid> countedClouds;
    RaidObs::ObsValue<bool> burst{"grobbulus.burst"};
    RaidObs::ObsGuidSet braked{"grobbulus.brake"};

    RaidObs::ObsGuidMap<Position> spots{"grobbulus.spot"};
    std::vector<ObjectGuid> injected;
    uint32 raidBlastMs = 0;
};

GrobbulusEncounterState const& GrobbulusStateOf(Player* bot);
uint32 FightMs(Player* bot);

void TickGrobbulus(PlayerbotAI* botAI);
void ResetGrobbulus(PlayerbotAI* botAI);
}

#endif
