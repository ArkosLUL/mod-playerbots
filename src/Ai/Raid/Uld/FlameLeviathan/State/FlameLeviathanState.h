/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDFLAMELEVIATHANSTATE_H
#define PLAYERBOTS_ULDFLAMELEVIATHANSTATE_H

#include <unordered_map>
#include <vector>

#include "FlameLeviathanCommon.h"
#include "ObjectGuid.h"
#include "RaidObs.h"
#include "Timer.h"

namespace UldFlameLeviathan
{
struct FlameLeviathanFlight
{
    uint32 castMs = 0;
    uint32 flightMs = 0;

    bool Flying() const { return getMSTimeDiff(castMs, getMSTime()) < flightMs; }
};

struct FlameLeviathanBarrels
{
    std::vector<uint32> inFlight;
    uint32 leadMs = ULDUAR_FL_PYRITE_FLIGHT_MS;
    uint8 lastStacks = 0;
    int32 lastDurationMs = 0;
};

struct FlameLeviathanMine
{
    FlameLeviathanBarrels barrels;
};

struct FlameLeviathanState
{
    bool pullTraced = false;

    RaidObs::ObsValue<ObjectGuid> ventClaimedBy{"fl.interrupter"};

    RaidObs::ObsValue<ObjectGuid> pursuedVehicle{"fl.pursued"};

    RaidObs::ObsValue<ObjectGuid> ramTarget{"fl.ramtarget"};

    uint32 ventStartMs = 0;
    bool ventChanneling = false;

    RaidObs::ObsGuidMap<bool> frozen{"fl.frozen"};

    RaidObs::ObsValue<ObjectGuid> ventReserve{"fl.reserve"};

    std::vector<ObjectGuid> siegeOrder;

    std::vector<ObjectGuid> furyReticles;
    std::unordered_map<ObjectGuid, uint32> furyStunnedMs;
    RaidObs::ObsGuidSet furyArmed{"fl.fury"};

    RaidObs::ObsGuidMap<uint32> seats{"fl.seat"};
    RaidObs::ObsGuidMap<ObjectGuid> origin{"fl.origin"};
    RaidObs::ObsGuidMap<ObjectGuid> gunSeats{"fl.gunseat"};
    RaidObs::ObsGuidSet seatClaims{"fl.claim"};
    std::unordered_map<ObjectGuid, uint32> claimMs;
    std::unordered_map<ObjectGuid, uint32> catapultSends;
    std::unordered_map<ObjectGuid, uint32> catapultLastSend;
    uint32 catapultSendSeq = 0;
    RaidObs::ObsGuidMap<ObjectGuid> pickup{"fl.pickup"};
    std::unordered_map<ObjectGuid, uint32> pickupMs;
    RaidObs::ObsGuidMap<ObjectGuid> ferry{"fl.ferry"};
    RaidObs::ObsGuidSet drop{"fl.drop"};
    RaidObs::ObsGuidSet yielded{"fl.yield"};
    RaidObs::ObsGuidSet cratesTaken{"fl.crate"};
    std::unordered_map<ObjectGuid, FlameLeviathanFlight> crateFlights;
    RaidObs::ObsValue<uint32> turrets{"fl.turrets"};
    RaidObs::ObsValue<bool> shutdown{"fl.shutdown"};
    bool shutdownSoon = false;
    uint32 riders = 0;
    RaidObs::ObsValue<uint32> catapultSlots{"fl.slots"};
    uint32 catapultOpenMs = 0;

    std::unordered_map<ObjectGuid, FlameLeviathanSeat> plan;
    uint32 planMs = 0;

    std::unordered_map<ObjectGuid, FlameLeviathanMine> mine;

    uint32 scanMs = 0;
};

FlameLeviathanState const* FlameLeviathanStateOf(Player* bot);
FlameLeviathanMine& Mine(Player* self);
void FlameLeviathanTick(PlayerbotAI* botAI);
void FlameLeviathanClaimVentChannel(Player* bot);
void FlameLeviathanClaimSeat(Player* bot, Unit* demolisher);
void FlameLeviathanTakeCrate(Player* bot, Unit* demolisher, Unit* crate, uint32 flightMs);
}

#endif
