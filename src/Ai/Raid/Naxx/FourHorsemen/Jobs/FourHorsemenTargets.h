/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_FOURHORSEMENTARGETS_H
#define _PLAYERBOT_FOURHORSEMENTARGETS_H

#include "FourHorsemenFight.h"

class Action;
class RaidSplashCache;

namespace NaxxFourHorsemen
{
Unit* HorsemenTarget(Player* bot);
bool PicksTarget(Player* bot);

bool RedirectDue(Player* bot);
Player* RedirectTank(Player* bot);
Unit* RedirectDump(Player* bot);

bool VetoEarlyBurst(Player* bot, Action* action, RaidSplashCache& splash);
bool ReleaseThreat(Player* bot, Action* action, RaidSplashCache& splash);
}

#endif
