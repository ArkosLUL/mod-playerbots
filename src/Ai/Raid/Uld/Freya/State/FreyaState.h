/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDFREYASTATE_H
#define PLAYERBOTS_ULDFREYASTATE_H

#include "Define.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidObs.h"

#include <unordered_map>

class PlayerbotAI;

namespace UldFreya
{
struct FreyaArmyState
{
    uint32 ghoulMark = 0;
    uint32 scanMs = 0;
};

struct FreyaTankHealState
{
    std::unordered_map<ObjectGuid, uint32> lasherMs;
    RaidObs::ObsGuidMap<ObjectGuid> healers{"freya.healreach"};
    uint32 scanMs = 0;
};

struct FreyaBurnState
{
    RaidObs::ObsValue<uint32> stacks{"freya.stacks"};
    RaidObs::ObsValue<bool> burning{"freya.burn"};
    RaidObs::ObsValue<Position> spore{"freya.burnspore"};
    RaidObs::ObsValue<bool> apart{"freya.burnapart"};
    uint32 sporeMs = 0;
    uint32 scanMs = 0;
};

FreyaArmyState const* FreyaArmyStateOf(PlayerbotAI* botAI);

FreyaTankHealState const* FreyaTankHealStateOf(PlayerbotAI* botAI);

FreyaBurnState const* FreyaBurnStateOf(PlayerbotAI* botAI);

void TickFreya(PlayerbotAI* botAI);
}

#endif
