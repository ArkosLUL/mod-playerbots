/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_MAEXXNASTANDS_H
#define _PLAYERBOT_MAEXXNASTANDS_H

#include "MaexxnaFight.h"
#include "Position.h"

namespace NaxxMaexxna
{
std::optional<Stand> Place(Player* bot);
bool HoldsPlace(Player* bot);
std::optional<Position> MaexxnaWaitingSpot(PlayerbotAI* botAI, Creature* boss);

void NoteDuty(Player* bot);
}

#endif
