/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERSTATE_H
#define PLAYERBOTS_ICCDEATHWHISPERSTATE_H

#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "DeathwhisperCommon.h"
#include "ObjectGuid.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"

namespace IccDeathwhisper
{
struct LdwState
{
    RaidObs::ObsGuidMap<ObjectGuid> ccDuty{"ldw.cc"};
    std::unordered_map<ObjectGuid, uint32> ccSince;
    std::unordered_set<ObjectGuid> ccSeen;
    uint32 ccUpdatedMs = 0;

    RaidObs::ObsGuidSet braked{"ldw.brake"};
    uint32 humanCallMs = 0;

    uint32 scanMs = 0;
    std::vector<ObjectGuid> adds;
    std::vector<ObjectGuid> shades;
    std::vector<Position> deathAndDecay;
};

extern RaidInstanceState<LdwState> sLdwState;

LdwState& Scan(Player* bot, Creature* boss);
void LdwTick(PlayerbotAI* botAI);
}

#endif
