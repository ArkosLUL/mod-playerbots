/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_FOURHORSEMENZONES_H
#define _PLAYERBOT_FOURHORSEMENZONES_H

#include "FourHorsemenFight.h"
#include <optional>

namespace NaxxFourHorsemen
{
std::optional<Stand> ZoneStep(Player* bot);
bool ZoneAtTarget(Player* bot);

void UpdateStep(HorsemenState& state, Player* bot);
}

#endif
