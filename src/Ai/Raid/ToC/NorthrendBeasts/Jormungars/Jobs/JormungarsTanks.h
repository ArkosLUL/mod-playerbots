/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJORMUNGARSTANKS_H
#define PLAYERBOTS_TOCJORMUNGARSTANKS_H

#include "NorthrendBeastsWalk.h"

namespace ToCNorthrendBeasts
{
bool IsWormSpewingAtOtherTank(Player* bot, Unit* worm);
bool HoldMobileWorm(BeastsTankAction& tank, Player* bot);
bool HoldStationaryWorm(BeastsTankAction& tank, Player* bot);
}

#endif
