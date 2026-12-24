/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONCOVERS_H
#define PLAYERBOTS_RSHALIONCOVERS_H

#include <vector>

#include "HalionState.h"
#include "RaidDefensive.h"

class Player;
class PlayerbotAI;

namespace RsHalion
{
void UpdateCovers(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now);

RaidCover GetHalionRaidCover(PlayerbotAI* botAI);
bool IsHalionCoverHeld(PlayerbotAI* botAI);
}

#endif
