/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONROLES_H
#define PLAYERBOTS_RSHALIONROLES_H

#include <vector>

#include "HalionState.h"

class Player;

namespace RsHalion
{
constexpr float LEAVERS_KNOWN_PCT = 57.0f;

void UpdateRoles(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now);
void ForecastLeavers(HalionState& state, Player* bot, std::vector<Player*> const& members);
Player* HalionOutsideTank(Player* bot);
bool ChangesRealm(HalionState const& state, Player const* player);
bool PassTwilightJob(HalionState& state, Player* bot, std::vector<Player*> const& members);
}

#endif
