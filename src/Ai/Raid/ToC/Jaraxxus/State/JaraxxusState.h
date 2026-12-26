/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJARAXXUSSTATE_H
#define PLAYERBOTS_TOCJARAXXUSSTATE_H

#include <unordered_map>

#include "JaraxxusCommon.h"
#include "RaidObs.h"

namespace ToCJaraxxus
{
struct WalkLeg
{
    Position spot;
    uint32 issuedMs = 0;
};

struct JaraxxusMine
{
    bool threatCapped = false;
    uint32 flameTickMs = 0;
    std::optional<float> flameHeading;
    std::optional<WalkLeg> flameLeg;
    Position flameLegStart;
    Position flameLegIssued;
    std::optional<WalkLeg> portalLeg;
};

struct JaraxxusState
{
    JaraxxusScan scan;
    std::unordered_map<ObjectGuid, JaraxxusMine> mine;
    RaidObs::ObsValue<uint32> netherPower{"jaraxxus.netherpower"};
    RaidObs::ObsValue<ObjectGuid> focus{"jaraxxus.focus"};
    RaidObs::ObsGuidMap<ObjectGuid> addTank{"jaraxxus.addtank"};
    RaidObs::ObsValue<uint32> absorb{"jaraxxus.absorb"};
    RaidObs::ObsValue<bool> finish{"jaraxxus.finish"};
};

JaraxxusState const* StateOf(Player* bot);
JaraxxusMine& MineOf(Player* bot);
bool Finishing(Player* bot);
void TickJaraxxus(PlayerbotAI* botAI);
}

#endif
