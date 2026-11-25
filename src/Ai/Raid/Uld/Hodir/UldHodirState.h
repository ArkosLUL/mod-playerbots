/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDHODIRSTATE_H
#define PLAYERBOTS_ULDHODIRSTATE_H

#include <ctime>
#include <unordered_map>

#include "Define.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidInstanceState.h"

class Player;

namespace UldHodir
{
struct HodirStarlightLatch
{
    Position zone;
    Position stand;
    uint32 rejectedSince = 0;
};

struct HodirFireLatch
{
    ObjectGuid fire;
    Position stand;
    uint32 rejectedSince = 0;
};

struct HodirStormRally
{
    time_t applied = 0;
    Position rally;
};

struct HodirStormReceiver
{
    ObjectGuid carrier;
    time_t applied = 0;
};

struct HodirHoldLatch
{
    bool set = false;
    ObjectGuid fire;
    Position point;
    float bearing = 0.0f;
    uint32 offSince = 0;
};

struct HodirShedHopLatch
{
    Position home;
    float axis = 0.0f;
    Position to;
};

struct HodirTankDefensiveLatch
{
    uint32 victimSince = 0;
    time_t spentWindow = 0;
};

struct HodirBotLatches
{
    std::unordered_map<ObjectGuid, HodirTankDefensiveLatch> tankDefensive;
    std::unordered_map<ObjectGuid, ObjectGuid> shelter;
    std::unordered_map<ObjectGuid, HodirStarlightLatch> starlight;
    std::unordered_map<ObjectGuid, HodirFireLatch> fireStand;
    std::unordered_map<ObjectGuid, HodirStormRally> stormRally;
    std::unordered_map<ObjectGuid, time_t> stormLanding;
    std::unordered_map<ObjectGuid, HodirStormReceiver> stormReceiver;
    std::unordered_map<ObjectGuid, HodirShedHopLatch> shedHop;

    std::unordered_map<ObjectGuid, Position> blockRank;

    HodirHoldLatch hold;
};

extern RaidInstanceState<HodirBotLatches> hodirLatches;

HodirBotLatches& HodirLatchesFor(Player* bot);
}

#endif
