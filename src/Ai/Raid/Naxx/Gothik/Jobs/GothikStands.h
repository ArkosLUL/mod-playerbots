/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GOTHIKSTANDS_H
#define _PLAYERBOT_GOTHIKSTANDS_H

#include "GothikFight.h"

namespace NaxxGothik
{
std::optional<Stand> WayBack(Player* bot);
std::optional<Stand> KnightStep(Player* bot);
std::optional<Stand> Place(Player* bot);
bool HoldsPlace(Player* bot);

void UpdateGatePlace(GothikState& state, Player* bot);
void NoteDuty(Player* bot);
}

#endif
