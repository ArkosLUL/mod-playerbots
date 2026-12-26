/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDMIMIRONSTATE_H
#define PLAYERBOTS_ULDMIMIRONSTATE_H

#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "MimironCommon.h"
#include "RaidObs.h"

namespace UldMimiron
{
enum class MimironHandoverStep : uint8
{
    None = 0,
    Hold = 1,
    Late = 2,
    WalkIn = 3,
    Pocket = 4,
    Opening = 5,
};

enum class MimironPocketHandover : uint8
{
    None = 0,
    ToAerialUnit = 2,
    ToPhase4 = 3,
};

struct MimironObsState
{
    RaidObs::ObsValue<uint32> phase{"mimiron.phase"};

    RaidObs::ObsValue<bool> acuGrounded{"mimiron.core"};

    RaidObs::ObsValue<ObjectGuid> coreCarrier{"mimiron.carrier"};

    RaidObs::ObsValue<ObjectGuid> unreachable{"mimiron.unreach"};

    uint32 scanMs = 0;
};

struct MimironFightState
{
    bool tankDragReady = false;
    uint32 tankHoldStartedMs = 0;

    uint32 stackAnchor = 0;
    uint32 stackPickedMs = 0;
    uint32 stackScanMs = 0;

    float campTurn = 0.0f;
    uint32 campTurnScanMs = 0;
    uint32 campTurnRaisedMs = 0;

    ObjectGuid plasmaClaimedBy;
    uint32 plasmaWindowMs = 0;

    std::unordered_set<ObjectGuid> coreCorpses;

    uint32 coreSpentMs = 0;
    uint32 acuUpMs = 0;
    bool acuLanded = false;
    ObjectGuid firstAssaultBot;
    ObjectGuid playerCoreCarrier;

    std::vector<ObjectGuid> keptFireBots;
    std::vector<ObjectGuid> culledFireBots;
    uint32 fireBotScanMs = 0;

    float wedgeBearing = 0.0f;
    uint32 wedgeAimedMs = 0;
    uint32 wedgeSettledAimMs = 0;

    uint32 shiftFocusEntry = 0;
    Point shift;

    Position tankSpot;
    uint32 tankSpotPickedMs = 0;
    uint32 tankSpotScanMs = 0;

    uint32 barrageEndsMs = 0;
    uint8 sacrificesSpent = 0;
};

struct MimironHandoverState
{
    RaidObs::ObsValue<MimironHandoverStep> step{"mimiron.handover"};
    uint32 scanMs = 0;

    bool picked = false;
    float bearing = 0.0f;

    MimironPocketHandover pocketHandover = MimironPocketHandover::None;
    bool pocketPicked = false;
    bool pocketWalkIn = false;
    Position pocket;

    ObjectGuid::LowType seedCounter = 0;
    uint32 seedSeenMs = 0;
    bool seedsUp = false;
};

struct MimironMine
{
    uint32 fireDodgeMs = 0;
    uint32 flamesBookingMs = 0;
    uint32 escapeBookingMs = 0;
    Position escapeTo;
    bool coreChain = false;
};

struct MimironState
{
    MimironObsState obs;
    MimironFightState fight;
    MimironHandoverState handover;
    std::unordered_map<ObjectGuid, MimironMine> mine;
    std::unordered_map<ObjectGuid, uint32> sprayedMs;
};

MimironState const* MimironStateOf(Player* bot);
MimironMine const* MineOf(Player* self);
bool SprayRests(Player* bot, Creature* fireBot);

bool ClaimMimironPlasmaWindow(Player* bot);
void NoteMimironCoreCorpse(Player* bot, ObjectGuid corpse);
void NoteMimironCoreSpent(Player* bot);
void EndMimironCoreChain(Player* bot);
void NoteMimironSacrifice(Player* bot, uint8 slot);
void NoteMimironSpray(Unit* fireBot);
void NoteMimironFireDodge(Player* bot);
void NoteMimironFlamesBooking(Player* bot, uint32 bookedMs);
void NoteMimironEscape(Player* bot, Position const& to, uint32 bookedMs);

void TickMimironEncounter(PlayerbotAI* botAI);
}

#endif
