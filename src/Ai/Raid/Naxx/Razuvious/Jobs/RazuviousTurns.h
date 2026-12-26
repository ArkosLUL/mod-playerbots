/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_RAZUVIOUSTURNS_H
#define _PLAYERBOT_RAZUVIOUSTURNS_H

#include "RazuviousFight.h"

namespace NaxxRazuvious
{
bool Commands(Player* bot);
bool CommandStudy(Player* bot);

void UpdateTurn(RazuviousState& state, Player* bot);
}

#endif
