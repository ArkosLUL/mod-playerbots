/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_THADDIUSTARGETS_H
#define _PLAYERBOT_THADDIUSTARGETS_H

#include "ThaddiusFight.h"

namespace NaxxThaddius
{
Unit* ThaddiusTarget(Player* bot);
bool PicksTarget(Player* bot);
bool LeavesTaunts(Player* bot);

bool RedirectDue(Player* bot);
Player* RedirectTank(Player* bot);
Unit* RedirectDump(Player* bot);
}

#endif
