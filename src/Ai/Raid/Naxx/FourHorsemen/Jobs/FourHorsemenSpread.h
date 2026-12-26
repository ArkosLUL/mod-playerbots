/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_FOURHORSEMENSPREAD_H
#define _PLAYERBOT_FOURHORSEMENSPREAD_H

#include "FourHorsemenFight.h"
#include <optional>

namespace NaxxFourHorsemen
{
Point HolderPlace(std::size_t seat);
Stand NearestToHim(Player* bot, Creature* boss);
std::optional<Stand> SpreadPlace(Player* bot);
bool WaitsInLine(Player* bot);

void UpdateSlots(HorsemenState& state, Player* bot);
void UpdateHeap(HorsemenState& state, Player* bot);
}

#endif
