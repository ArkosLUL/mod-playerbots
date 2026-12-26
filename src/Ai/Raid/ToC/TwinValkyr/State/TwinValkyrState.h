/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCTWINVALKYRSTATE_H
#define PLAYERBOTS_TOCTWINVALKYRSTATE_H

#include <unordered_map>

#include "RaidObs.h"
#include "TwinValkyrCommon.h"

namespace ToCTwinValkyr
{
struct TwinWaitBudget
{
    uint32 sinceMs = 0;
    uint32 lastMs = 0;
};

struct TwinTankWalk
{
    Position home;
    bool homing = false;
    bool homeward = false;

    bool leading = false;
    uint32 leadReachedMs = 0;

    Position stepSpot;
    bool stepping = false;
    bool stepUnjudged = false;
    uint32 outMs = 0;
    uint32 stepMs = 0;
    uint32 stepReachedMs = 0;
    uint32 stepDoneMs = 0;
    uint32 stepMisses = 0;
};

struct TwinValkyrMine
{
    bool standParked = false;
    bool nextPortalParked = false;
    TwinWaitBudget vortexWait;
    TwinWaitBudget essenceWait;
    TwinWaitBudget nextPortalWait;
    TwinWaitBudget standWait;
    Position dodgeSpot;
    uint32 dodgeMs = 0;
    ByColour<TwinTankWalk> tankWalks;
};

struct TwinValkyrState
{
    TwinFight fight;
    std::unordered_map<ObjectGuid, TwinValkyrMine> mine;
    RaidObs::ObsValue<TwinColour> shield{"tv.shield"};
    RaidObs::ObsValue<TwinColour> raid{"tv.raid"};
    RaidObs::ObsValue<TwinCamp> camp{"tv.camp"};
    RaidObs::ObsValue<TwinColour> cover{"tv.cover"};
    RaidObs::ObsGuidMap<ObjectGuid> soak{"tv.soak"};
};

TwinValkyrState const* StateOf(Player* bot);
TwinValkyrMine& MineOf(Player* bot);
void TickTwinValkyr(PlayerbotAI* botAI);
}

#endif
