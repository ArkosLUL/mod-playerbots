/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCGORMOKBOMBS_H
#define PLAYERBOTS_TOCGORMOKBOMBS_H

#include "GormokCommon.h"
#include "NorthrendBeastsWalk.h"

namespace ToCNorthrendBeasts
{
struct FireBombState;

void ScanFireBombs(Player* bot, FireBombState& state);
bool BombDodgeDue(Player* bot);
bool DodgeFireBomb(BeastsWalkAction& walk, Player* bot);
Creature* StompThreat(Player* bot);
bool LeaveStompRange(BeastsWalkAction& walk, Player* bot);
}

#endif
