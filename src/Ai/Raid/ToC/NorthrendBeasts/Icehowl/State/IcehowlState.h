/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCICEHOWLSTATE_H
#define PLAYERBOTS_TOCICEHOWLSTATE_H

#include <unordered_map>

#include "NorthrendBeastsCommon.h"

namespace ToCNorthrendBeasts
{
enum IcehowlChargePhase : uint8
{
    CHARGE_NONE,
    CHARGE_CRASH,
    CHARGE_GAZE,
    CHARGE_RUN,
    CHARGE_DAZE,
    CHARGE_RAGE
};

struct ChargeLane
{
    Position start;
    Position end;
};

struct ChargeCycle
{
    uint32 startMs = 0;
    uint32 passiveMs = 0;
    ObjectGuid gaze;
    bool running = false;
    bool expired = false;
    std::optional<uint32> latchMs;
    ChargeLane lane;
};

struct IcehowlChargeState : RefreshStamp
{
    RaidObs::ObsValue<uint8> phase{"nb.charge"};
    RaidObs::ObsValue<ObjectGuid> gaze{"nb.gaze"};
    std::optional<ChargeCycle> cycle;
};

// order is the deal order: melee before ranged, or ranged take the few bearings near his back
enum BreathRole : uint8
{
    BREATH_HEALER,
    BREATH_MELEE,
    BREATH_RANGED
};

struct BreathMember
{
    ObjectGuid guid;
    BreathRole role;
};

struct BreathBearing
{
    int32 step;
    float room;
    bool meleeOnly;
    uint32 occupants = 0;
    uint32 healers = 0;
};

enum BreathSpread : uint8
{
    BREATH_OFF,
    BREATH_UP,
    BREATH_GRACE,
    BREATH_MOVING,
    BREATH_DAZE
};

struct BreathLatch
{
    Position spot;
    float anchor = 0.0f;
    float stepDeg = 0.0f;
    std::vector<BreathBearing> bearings;
};

struct IcehowlBreathState : RefreshStamp
{
    RaidObs::ObsValue<uint32> arc{"nb.arc"};
    RaidObs::ObsValue<uint8> breath{"nb.breath"};
    std::optional<uint32> victimOutMs;
    std::optional<uint32> movingMs;
    std::optional<BreathLatch> latch;
    Circles pools;
    std::optional<uint32> rosterMs;
    std::vector<BreathMember> roster;
    std::unordered_map<ObjectGuid, int32> slots;
    bool dealDirty = false;
};
}

#endif
