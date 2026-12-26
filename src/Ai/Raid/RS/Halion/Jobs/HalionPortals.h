/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONPORTALS_H
#define PLAYERBOTS_RSHALIONPORTALS_H

#include <vector>

#include "HalionState.h"

class GameObject;
class Player;
class PlayerbotAI;

namespace RsHalion
{
void UpdateEntry(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now);

bool GetPortalWalk(HalionState const& state, Player* bot, uint32 now, Point& spot, bool& waits);
GameObject* GetHalionPortal(PlayerbotAI* botAI);
float SecondsAway(HalionState const& state, Player* bot, uint32 now);
}

#endif
