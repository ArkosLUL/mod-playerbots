/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGHEALERS_H
#define PLAYERBOTS_ICCLICHKINGHEALERS_H

#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
enum class LkHealerRole : uint8
{
    None = 0,
    Tanks = 1,
    Free = 2,
    Raid = 3
};

void AssignHealers(LkState& st, std::vector<Player*> const& members);
bool InHealReach(Player* bot, Player* member);
std::vector<Player*> LkHealerOrder(std::vector<Player*> const& members);
bool HoldsLkBeacon(Player* healer, Player* member);
Player* LkBeaconFeed(LkState const& st, Player* bot);

Player* GetLkSplitHealTarget(PlayerbotAI* botAI);
bool IsLkTankHealDue(PlayerbotAI* botAI);
Player* GetLkBeaconTarget(PlayerbotAI* botAI);
bool IsLkBeaconHeld(PlayerbotAI* botAI);
Player* GetLkSoulstoneTarget(PlayerbotAI* botAI);
bool IsLkSoulstoneHeld(PlayerbotAI* botAI);
}

#endif
