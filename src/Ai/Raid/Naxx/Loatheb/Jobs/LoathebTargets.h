/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_LOATHEBTARGETS_H
#define _PLAYERBOT_LOATHEBTARGETS_H

#include "LoathebFight.h"

class Action;
class RaidSplashCache;

namespace NaxxLoatheb
{
struct LoathebEncounterState;

Unit* LoathebTarget(Player* bot);
bool PicksTarget(Player* bot);
bool LeavesTaunts(Player* bot);

bool RedirectDue(Player* bot);
Unit* RedirectDump(Player* bot);

bool VetoBurst(Player* bot, Action* action, RaidSplashCache& splash);
void UpdateBurst(LoathebEncounterState& state, Player* bot);
}

#endif
