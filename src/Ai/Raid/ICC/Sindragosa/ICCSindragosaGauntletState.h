/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSAGAUNTLETSTATE_H
#define PLAYERBOTS_ICCSINDRAGOSAGAUNTLETSTATE_H

#include <unordered_map>
#include <vector>

#include "ICCSindragosaAddsCommon.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidInstanceState.h"

class Creature;
class Player;
class PlayerbotAI;

namespace IccSindragosa
{
constexpr float GAUNTLET_RANGE = 100.0f;
constexpr uint8 GAUNTLET_TIERS = 5;

struct GauntletState
{
    uint32 scanMs = 0;
    bool scanned = false;
    std::vector<ObjectGuid> adds[GAUNTLET_TIERS];
    std::vector<Position> blades;
    std::unordered_map<ObjectGuid, TargetMemo> targets;
};

extern RaidInstanceState<GauntletState> gauntletStates;

bool GauntletInProgress(Player* bot);
Creature* GauntletController(Player* bot);
GauntletState* LiveGauntlet(PlayerbotAI* botAI);

bool IsSgGauntletLive(PlayerbotAI* botAI);

void TickSgGauntletEncounter(PlayerbotAI* botAI);
}

#endif
