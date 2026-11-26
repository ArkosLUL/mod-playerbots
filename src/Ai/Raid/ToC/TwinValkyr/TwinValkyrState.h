/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCTWINVALKYRSTATE_H
#define PLAYERBOTS_TOCTWINVALKYRSTATE_H

#include <array>
#include <unordered_map>
#include <vector>

#include "ObjectGuid.h"
#include "Position.h"
#include "RaidObs.h"
#include "TwinValkyrCommon.h"

namespace ToCTwinValkyr
{
struct TwinOrb
{
    ObjectGuid guid;
    TwinColour colour = TwinColour::None;
    Position position;
    Position destination;
    float speed = 0.0f;
};

struct TwinPortal
{
    ObjectGuid guid;
    TwinColour colour = TwinColour::None;
    Position position;
};

struct TwinApproach
{
    bool valid = false;
    float mark = 0.0f;
    uint32 sinceMs = 0;
};

struct TwinPull
{
    bool engaged = false;
    uint32 startMs = 0;
    bool special = false;
    uint8 specials = 0;
    bool eydisPact = false;
    TwinColour lastVortex = TwinColour::None;
    bool lightVortexSeen = false;
    bool raidHold = false;
    bool lustOpen = false;
    uint32 lustOpenMs = 0;
    std::array<TwinApproach, 2> approach{};
};

struct TwinValkyrMine
{
    bool doorParked = false;
    bool nextPortalParked = false;
};

struct TwinValkyrState
{
    RaidObs::ObsValue<TwinColour> shield{"tv.shield"};

    uint32 memoMs = 0;
    bool memoValid = false;
    ObjectGuid fjola;
    ObjectGuid eydis;
    ObjectGuid pactTwin;
    ObjectGuid shieldedTwin;
    TwinColour vortex = TwinColour::None;
    std::vector<TwinOrb> orbs;
    std::vector<TwinPortal> portals;
    ObjectGuid tankGroup;
    std::vector<ObjectGuid> tanks;
    TwinPull pull;

    bool doorDealValid = false;
    uint32 doorDealMs = 0;
    ObjectGuid doorGroup;
    std::unordered_map<ObjectGuid, TwinDoorStand> doorStands;
    std::unordered_map<ObjectGuid, TwinValkyrMine> mine;
};

TwinValkyrState const* StateOf(PlayerbotAI* botAI);
TwinValkyrMine* Mine(Player* self);
void TickTwinValkyr(PlayerbotAI* botAI);
}

#endif
