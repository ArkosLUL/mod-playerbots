/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSBALTHARUSSTATE_H
#define PLAYERBOTS_RSBALTHARUSSTATE_H

#include <unordered_map>
#include <vector>

#include "ObjectGuid.h"
#include "RSMiniboss.h"
#include "RaidObs.h"

class Player;
class PlayerbotAI;

namespace RsBaltharus
{
struct BaltharusState
{
    uint32 refreshedMs = 0;
    uint32 scanMs = 0;
    uint32 runMs = 0;
    std::vector<ObjectGuid> clones;
    ObjectGuid stray;
    ObjectGuid waitingTank;
    RsMiniboss::TankSeat bossSeat;
    std::unordered_map<ObjectGuid, RsMiniboss::TankSeat> cloneSeats;
    std::unordered_map<ObjectGuid, RsMiniboss::Stand> stands;
    RaidObs::ObsValue<uint32> phase{"bal.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"bal.holder"};
    RaidObs::ObsValue<uint32> siphon{"bal.siphon"};
    RaidObs::ObsGuidMap<uint32> duty{"bal.duty"};
    RaidObs::ObsGuidMap<uint32> place{"bal.place"};
    RaidObs::ObsGuidMap<uint32> run{"bal.run"};
    RaidObs::ObsGuidSet yields{"bal.yield"};
};

BaltharusState const* StateOf(Player* bot);

void TickBaltharus(PlayerbotAI* botAI);
void ResetBaltharus(PlayerbotAI* botAI);
}

#endif
