/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJORMUNGARSTHREAT_H
#define PLAYERBOTS_TOCJORMUNGARSTHREAT_H

#include "JormungarsState.h"

namespace ToCNorthrendBeasts
{
Player* RedirectTank(Player* bot);
Unit* RedirectDump(Player* bot);
void UpdateWormBrake(Player* bot, JormungarsState& state);
bool BrakesWormThreat(Player* bot, Action* action, RaidSplashCache& splash);
}

#endif
