/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSZARITHRIANSTATE_H
#define PLAYERBOTS_RSZARITHRIANSTATE_H

#include <unordered_map>
#include <vector>

#include "ObjectGuid.h"
#include "Position.h"
#include "RSMiniboss.h"
#include "RaidObs.h"

class Player;
class PlayerbotAI;

namespace RsZarithrian
{
struct Approach
{
    uint32 checkedMs = 0;
    bool barred = false;
    bool walking = false;
    Position spot;
};

struct ZarithrianState
{
    uint32 refreshedMs = 0;
    uint32 scanMs = 0;
    uint32 nextRoarMs = 0;
    uint32 roarSeenMs = 0;
    uint32 wornMs = 0;
    bool roaring = false;
    bool told = false;
    std::vector<ObjectGuid> adds;
    std::unordered_map<ObjectGuid, uint32> addSeenMs;
    RsMiniboss::TankSeat seat;
    std::unordered_map<ObjectGuid, RsMiniboss::Stand> stands;
    std::unordered_map<ObjectGuid, Approach> approaches;
    RaidObs::ObsValue<uint32> phase{"zar.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"zar.holder"};
    RaidObs::ObsValue<uint32> armor{"zar.armor"};
    RaidObs::ObsValue<uint32> roar{"zar.roar"};
    RaidObs::ObsValue<uint32> landed{"zar.adds"};
    RaidObs::ObsValue<ObjectGuid> focus{"zar.focus"};
    RaidObs::ObsValue<ObjectGuid> warder{"zar.warder"};
    RaidObs::ObsValue<ObjectGuid> totem{"zar.totem"};
    RaidObs::ObsGuidMap<uint32> duty{"zar.duty"};
    RaidObs::ObsGuidMap<uint32> place{"zar.place"};
    RaidObs::ObsGuidSet yields{"zar.yield"};
};

ZarithrianState const* StateOf(Player* bot);
Approach const* ApproachOf(Player* bot);

void TickZarithrian(PlayerbotAI* botAI);
void ResetZarithrian(PlayerbotAI* botAI);
}

#endif
