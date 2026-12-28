/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONWALKS_H
#define PLAYERBOTS_RSHALIONWALKS_H

#include <vector>

#include "HalionState.h"
#include "Position.h"

class Player;
class PlayerbotAI;

namespace RsHalion
{
void DealCrossing(HalionState& state, std::vector<Player*> const& members, uint32 now);
void PlanWalk(HalionState& state, Player* bot, uint32 now);
void HurryCasters(HalionState& state, std::vector<Player*> const& members, uint32 now);

bool IsHalionMovementOwned(PlayerbotAI* botAI);
bool GetHalionStep(PlayerbotAI* botAI, HalionStep step, Position& spot);

template <HalionStep STEP>
bool GetHalionWalk(PlayerbotAI* botAI, Position& spot)
{
    return GetHalionStep(botAI, STEP, spot);
}
}

#endif
