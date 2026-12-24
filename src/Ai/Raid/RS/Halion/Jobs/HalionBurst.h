/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONBURST_H
#define PLAYERBOTS_RSHALIONBURST_H

#include <string>
#include <vector>

#include "HalionState.h"
#include "RaidBurstWindow.h"

class Player;
class PlayerbotAI;

namespace RsHalion
{
void UpdatePace(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now);
void UpdateBurst(HalionState& state, Player* bot, uint32 now);

RaidBurstWindow HalionBurstWindow(PlayerbotAI* botAI);
bool IsHalionBurstHeld(Player* player);
bool HalionHoldCostsUse(PlayerbotAI* botAI, Player* held, std::string const& name);
}

#endif
