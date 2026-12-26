/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_RAZUVIOUSSUPPORT_H
#define _PLAYERBOT_RAZUVIOUSSUPPORT_H

#include "RazuviousFight.h"

namespace NaxxRazuvious
{
Unit* DutyPatient(Player* bot);
bool HealPatient(Player* bot);
uint32 DefensiveButton(Player* bot, char const* note);

void UpdateHealers(RazuviousState& state, Player* bot);
}

#endif
