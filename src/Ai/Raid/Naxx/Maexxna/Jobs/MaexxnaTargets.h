/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_MAEXXNATARGETS_H
#define _PLAYERBOT_MAEXXNATARGETS_H

#include "MaexxnaFight.h"

class Action;
class RaidSplashCache;

namespace NaxxMaexxna
{
inline constexpr uint32 SPELL_FROST_TRAP = 13809;

Unit* MaexxnaTarget(Player* bot);
bool PicksTarget(Player* bot);

bool SpiderlingsDue(Player* bot);
Unit* LooseSpiderling(Player* bot);
Unit* SpiderlingToNova(Player* bot);
bool FrostTrapDue(Player* bot);

bool VetoThreat(Player* bot, Action* action, RaidSplashCache& splash);
bool LeavesTaunts(Player* bot);
}

#endif
