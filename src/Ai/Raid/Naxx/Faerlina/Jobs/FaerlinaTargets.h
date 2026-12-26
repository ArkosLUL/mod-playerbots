/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_FAERLINATARGETS_H
#define _PLAYERBOT_FAERLINATARGETS_H

#include "FaerlinaFight.h"

class Action;
class RaidSplashCache;

namespace NaxxFaerlina
{
Unit* FaerlinaTarget(Player* bot);
bool PicksTarget(Player* bot);
Unit* LooseAdd(Player* bot);

bool RedirectDue(Player* bot);
Player* RedirectTank(Player* bot);
Unit* RedirectDump(Player* bot);

bool VetoWorshipperSplash(Player* bot, Action* action, RaidSplashCache& splash);
bool VetoWorshipperDot(Player* bot, Action* action, RaidSplashCache& splash);
}

#endif
