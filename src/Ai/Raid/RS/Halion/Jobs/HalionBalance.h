/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONBALANCE_H
#define PLAYERBOTS_RSHALIONBALANCE_H

#include <vector>

#include "HalionState.h"

class Player;

namespace RsHalion
{
void UpdateBalance(HalionState& state, std::vector<Player*> const& members, uint32 now);

bool IsEased(HalionState const& state, Player const* player);
}

#endif
