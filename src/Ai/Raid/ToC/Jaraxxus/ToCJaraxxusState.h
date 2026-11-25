/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJARAXXUSSTATE_H
#define PLAYERBOTS_TOCJARAXXUSSTATE_H

#include <unordered_map>
#include <vector>

#include "ObjectGuid.h"
#include "RaidDefensive.h"
#include "RaidObs.h"
#include "ToCHelpers_Shared.h"
#include "ToCJaraxxusCommon.h"

namespace ToCJaraxxus
{
using TrialOfTheCrusaderHelpers::ToCGroupMemo;

struct JaraxxusScan
{
    uint32 stampMs = 0;
    bool valid = false;
    std::vector<ObjectGuid> bosses;
    std::vector<ObjectGuid> portals;
    std::vector<ObjectGuid> volcanoes;
    std::vector<ObjectGuid> mistresses;
    std::vector<ObjectGuid> infernals;
    std::vector<Position> flames;
};

struct ThreatCapLatch
{
    bool capped = false;
    bool memoValid = false;
    uint32 memoMs = 0;
    bool value = false;
};

enum class InfernoPhase : uint8
{
    None,
    Coming,
    Running
};

struct InfernoMemo
{
    bool valid = false;
    uint32 ms = 0;
    InfernoPhase phase = InfernoPhase::None;
    RaidPredictedHit hit;
};

struct JaraxxusState
{
    JaraxxusScan scan;
    InfernoMemo inferno;
    ToCGroupMemo<std::vector<ObjectGuid>> pinnedCasters;
    ToCGroupMemo<ObjectGuid> incinerateTarget;
    ToCGroupMemo<bool> nonHealingRemover;
    ToCGroupMemo<ObjectGuid> fireballInterrupter;
    ToCGroupMemo<bool> assistTankOne;
    std::unordered_map<ObjectGuid, ThreatCapLatch> threatCaps;
    RaidObs::ObsValue<uint32> netherPower{"jaraxxus.netherpower"};
    RaidObs::ObsValue<ObjectGuid> focus{"jaraxxus.focus"};
    RaidObs::ObsGuidMap<ObjectGuid> addTank{"jaraxxus.addtank"};
    RaidObs::ObsValue<uint32> absorb{"jaraxxus.absorb"};
};

JaraxxusState* StateFor(Player* bot);
JaraxxusScan const& ScanOf(Player* bot, JaraxxusState& state);
JaraxxusScan const* ScanFor(Player* bot);
}

#endif
