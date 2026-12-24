/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONGRIPS_H
#define PLAYERBOTS_RSHALIONGRIPS_H

#include <vector>

#include "HalionState.h"

class Creature;
class Player;
class PlayerbotAI;

namespace RsHalion
{
void UpdateGrips(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now);

Creature* GetHalionGripTarget(PlayerbotAI* botAI);
Creature* GrippedEmber(HalionState const& state, Player* tank);
}

#endif
