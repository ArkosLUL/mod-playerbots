/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_RAZUVIOUSTARGETS_H
#define _PLAYERBOT_RAZUVIOUSTARGETS_H

#include "RazuviousFight.h"

class Action;
class RaidSplashCache;

namespace NaxxRazuvious
{
bool PicksTarget(Player* bot);
Unit* RazuviousTarget(Player* bot);
Unit* StudyToTaunt(Player* bot);
bool HoldsSpares(Player* bot);

void StopDamage(Player* bot);
bool VetoEarlyDamage(Player* bot, Action* action, RaidSplashCache& splash);
bool VetoSplash(Player* bot, Action* action, RaidSplashCache& splash);
bool VetoEarlyBurst(Player* bot, Action* action, RaidSplashCache& splash);
bool ReleaseThreat(Player* bot, Action* action, RaidSplashCache& splash);
}

#endif
