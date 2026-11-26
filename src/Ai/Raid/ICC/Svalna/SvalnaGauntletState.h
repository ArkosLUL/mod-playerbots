/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSVALNAGAUNTLETSTATE_H
#define PLAYERBOTS_ICCSVALNAGAUNTLETSTATE_H

#include <unordered_map>
#include <utility>
#include <vector>

#include "ObjectGuid.h"
#include "Position.h"
#include "RaidInstanceState.h"
#include "SvalnaCommon.h"

namespace IccSvalna
{
struct OrbMark
{
    Position spot;
    ObjectGuid caster;
    int32 leftMs = 0;
};

struct OrbBlast
{
    Position spot;
    uint32 launchMs = 0;
    uint32 lifeMs = 0;
};

struct GauntletState
{
    uint32 scanMs = 0;
    bool scanned = false;
    std::vector<ObjectGuid> adds;
    std::unordered_map<ObjectGuid, ObjectGuid> kicks;
    std::unordered_map<ObjectGuid, OrbMark> orbs;
    std::vector<OrbBlast> blasts;
    std::unordered_map<ObjectGuid, TargetMemo> targets;
    std::unordered_map<ObjectGuid, std::pair<uint32, bool>> reachHeld;
    uint32 humanCallMs = 0;
    bool humanCallRan = false;
};

extern RaidInstanceState<GauntletState> gauntletStates;

Creature* GauntletLiveUnit(PlayerbotAI* botAI);
GauntletState* LiveGauntlet(PlayerbotAI* botAI);
bool IsSsGauntletLive(PlayerbotAI* botAI);
void TickSsGauntletEncounter(PlayerbotAI* botAI);
}

#endif
