/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_ANUBREKHANTARGETS_H
#define _PLAYERBOT_ANUBREKHANTARGETS_H

#include "AnubrekhanFight.h"

namespace NaxxAnubrekhan
{
Unit* RekhanTarget(Player* bot);
bool PicksTarget(Player* bot);
Unit* LooseGuard(Player* bot);

bool RedirectDue(Player* bot);
Player* RedirectTank(Player* bot);
Unit* RedirectDump(Player* bot);

Unit* ScarabToNova(Player* bot);
}

#endif
