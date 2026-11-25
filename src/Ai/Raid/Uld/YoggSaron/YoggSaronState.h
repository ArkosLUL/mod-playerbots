/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_YOGGSARONSTATE_H
#define PLAYERBOTS_YOGGSARONSTATE_H

#include <array>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "ObjectGuid.h"
#include "Position.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"
#include "YoggSaronCommon.h"

class Player;
class PlayerbotAI;

namespace UldYoggSaron
{
struct YoggSaronEncounterState
{
    RaidObs::ObsValue<uint32> phase{"yogg.phase"};
    RaidObs::ObsValue<uint32> wave{"yogg.wave"};
    RaidObs::ObsGuidSet brainTeam{"yogg.brainteam"};
    RaidObs::ObsGuidMap<uint8> portalSlot{"yogg.portalslot"};
    RaidObs::ObsGuidSet reprisalHold{"yogg.reprisal"};

    uint32 phase2StartMs = 0;
    uint32 lastWaveMs = 0;
    uint32 nextWaveMs = 0;
    uint32 waveOrdinal = 0;
    uint32 slotWave = 0;
    bool slotPortalsUp = false;

    RaidObs::ObsGuidSet benched{"yogg.benched"};
    uint32 returnPlanWave = 0;

    std::unordered_map<ObjectGuid, uint32> leavingUntilMs;
    std::unordered_map<ObjectGuid, uint32> exitLeadMs;

    std::unordered_map<ObjectGuid, YoggSaronRoom> lastIllusionRoom;

    uint32 shareWave = 0;
    std::unordered_map<ObjectGuid, uint8> icecrownCluster;
    enum StormwindRole : uint8
    {
        STORMWIND_FIRST,
        STORMWIND_HELPER,
        STORMWIND_DONE,
    };
    struct StormwindShare
    {
        ObjectGuid held;
        bool heldNear = false;
        StormwindRole role = STORMWIND_FIRST;
    };
    std::unordered_map<ObjectGuid, StormwindShare> stormwindShare;
    struct IllusionShare
    {
        std::vector<ObjectGuid> allowed;
        bool staged = false;
    };
    std::unordered_map<ObjectGuid, IllusionShare> illusionShare;
    std::array<int8, 3> brainSpotSight{-1, -1, -1};

    uint32 handoverStartMs = 0;
    uint32 handoverRingMs = 0;

    std::unordered_map<ObjectGuid, uint32> squeezeClaims;

    std::unordered_map<ObjectGuid, uint32> novaClaims;
    std::unordered_map<ObjectGuid, std::pair<ObjectGuid, uint32>> novaCovers;
    std::unordered_map<ObjectGuid, uint32> novaGates;

    ObjectGuid phase1Focus;

    uint32 lastGuardianDeathMs = 0;

    struct BeaconDrag
    {
        ObjectGuid dragger;
        uint32 markEndedMs = 0;
        uint8 lane = 0;
        uint32 tauntMs = 0;
        uint32 hiddenMs = 0;
    };
    std::unordered_map<ObjectGuid, BeaconDrag> beaconDrags;
    uint32 beaconClockMs = 0;
    uint32 lastMarkMs = 0;
    uint32 stageDueMs = 0;
    uint32 beaconScanMs = 0;
    bool markWindow = false;
    uint32 healCutScanMs = 0;
    std::string healCutNote;
    std::unordered_map<ObjectGuid, uint8> beaconStages;
    std::vector<ObjectGuid> markKickers;
    struct BeaconReturn
    {
        ObjectGuid dragger;
        uint32 releasedMs = 0;
    };
    std::unordered_map<ObjectGuid, BeaconReturn> beaconReturns;
    std::unordered_map<ObjectGuid, uint32> beaconExternalClaims;
    uint32 humanCallScanMs = 0;
    uint32 castCutScanMs = 0;

    struct PowerBreak
    {
        ObjectGuid crusher;
        Position spot;
        Position exit;
        bool out = false;
        uint32 outMs = 0;
    };
    std::unordered_map<ObjectGuid, PowerBreak> powerBreaks;

    bool roarExpected = false;
    uint32 lastRoarMs = 0;
    uint32 roarClaimKey = 0;
    ObjectGuid roarClaimOwner;

    enum BrainHoldMode : uint8
    {
        BRAIN_HOLD_NONE,
        BRAIN_HOLD_DOTS,
        BRAIN_HOLD_FULL,
        BRAIN_HOLD_FINISH,
    };
    struct BrainHold
    {
        BrainHoldMode mode = BRAIN_HOLD_NONE;
        uint32 seenMs = 0;
        uint32 finishCastEndMs = 0;
    };
    std::unordered_map<ObjectGuid, BrainHold> brainHold;

    std::unordered_map<ObjectGuid, std::pair<ObjectGuid, uint32>> interruptClaims;
    std::unordered_map<ObjectGuid, uint32> kickNudges;
    uint32 kickScanMs = 0;

    struct TankSwap
    {
        ObjectGuid from;
        ObjectGuid to;
        uint32 startMs = 0;
    };
    TankSwap tankSwap;
    std::unordered_map<ObjectGuid, std::pair<ObjectGuid, uint32>> tankLohClaims;

    uint32 phase3StartMs = 0;

    uint32 hazardNoteMs = 0;
    std::unordered_map<ObjectGuid, uint32> obsScanMs;
};

extern RaidInstanceState<YoggSaronEncounterState> yoggSaronStates;

YoggSaronEncounterState& YoggSaronStateFor(Player* bot);

void YoggSaronTick(PlayerbotAI* botAI);
}

#endif
