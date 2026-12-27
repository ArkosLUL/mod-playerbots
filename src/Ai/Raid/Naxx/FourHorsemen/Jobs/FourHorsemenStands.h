/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_FOURHORSEMENSTANDS_H
#define _PLAYERBOT_FOURHORSEMENSTANDS_H

#include "FourHorsemenFight.h"
#include "Position.h"
#include <optional>

namespace NaxxFourHorsemen
{
std::optional<Stand> HomeOf(Player* bot);
std::optional<Stand> BaitStand(Player* bot);
std::optional<Stand> Place(Player* bot);
bool HoldsPlace(Player* bot);
std::optional<Position> HorsemenWaitingSpot(PlayerbotAI* botAI, Creature* thane);
void NoteDuty(Player* bot);
}

#endif
