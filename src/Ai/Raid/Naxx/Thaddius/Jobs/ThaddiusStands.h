/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_THADDIUSSTANDS_H
#define _PLAYERBOT_THADDIUSSTANDS_H

#include "ThaddiusFight.h"

namespace NaxxThaddius
{
std::optional<Stand> StagePlace(Player* bot);
bool Staged(Player* bot);

std::optional<Stand> AddPlace(Player* bot);
bool HoldsAddPlace(Player* bot);
bool FightsAdd(Player* bot);

bool OnHisGround(Player* bot);
bool CrossesOver(Player* bot);
bool CrossOver(RaidWalkAction& walk, Player* bot);
}

#endif
