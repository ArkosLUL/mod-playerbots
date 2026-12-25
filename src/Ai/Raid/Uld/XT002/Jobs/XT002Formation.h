/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDXT002FORMATION_H
#define PLAYERBOTS_ULDXT002FORMATION_H

#include "XT002Walk.h"

namespace UldXT002
{
std::vector<Point> OtherSlots(Player* bot);
bool HomeWalkDue(Player* bot);
bool StandWalkDue(Player* bot);
bool WalkToStand(XT002WalkAction& walker, Player* bot);
}

#endif
