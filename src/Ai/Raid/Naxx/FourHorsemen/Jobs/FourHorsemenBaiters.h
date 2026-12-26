/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_FOURHORSEMENBAITERS_H
#define _PLAYERBOT_FOURHORSEMENBAITERS_H

#include "FourHorsemenFight.h"
#include <optional>

namespace NaxxFourHorsemen
{
std::optional<std::size_t> SeatOf(HorsemenState const& state, Player const* player);
Creature* BaitOf(Player* bot);
std::optional<Stand> BaitPlace(Player* bot);
bool IsHeldByAnother(HorsemenState const& state, Player* member, Creature* boss);

bool Staged(Player* bot);
std::optional<Stand> StagePlace(Player* bot);

void UpdateBaiters(HorsemenState& state, Player* bot);
}

#endif
