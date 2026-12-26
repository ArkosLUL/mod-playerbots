/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_PATCHWERKTHREAT_H
#define _PLAYERBOT_PATCHWERKTHREAT_H

#include "PatchwerkFight.h"

class Action;
class RaidSplashCache;

namespace NaxxPatchwerk
{
struct PatchwerkEncounterState;

Unit* PatchwerkTarget(Player* bot);
bool PicksTarget(Player* bot);
bool LeavesTaunts(Player* bot);

bool RedirectDue(Player* bot);
Player* RedirectTank(Player* bot);
Unit* RedirectDump(Player* bot);

void KeepBrake(Player* bot);
bool VetoThreat(Player* bot, Action* action, RaidSplashCache& splash);
bool VetoEarlyBurst(Player* bot, Action* action, RaidSplashCache& splash);

void UpdateThreat(PatchwerkEncounterState& state, Player* bot);
}

#endif
