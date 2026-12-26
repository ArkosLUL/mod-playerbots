/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_NOTHTARGETS_H
#define _PLAYERBOT_NOTHTARGETS_H

#include "NothFight.h"
#include "NothState.h"

class Action;
class RaidSplashCache;

namespace NaxxNoth
{
Unit* NothTarget(Player* bot);
bool PicksTarget(Player* bot);
bool LeavesTaunts(Player* bot);

bool VetoBurst(Player* bot, Action* action, RaidSplashCache& splash);
void UpdateBurst(NothEncounterState& state, FightView const& view, uint32 now);
}

#endif
