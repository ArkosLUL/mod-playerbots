/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_THADDIUSSPLIT_H
#define _PLAYERBOT_THADDIUSSPLIT_H

#include "ThaddiusFight.h"

class Action;
class RaidSplashCache;

namespace NaxxThaddius
{
struct ThaddiusEncounterState;

Side SideOf(Player* member);
Side TankSide(Player* member);
Player* AddTank(Player* bot, Side side);

Unit* LooseAdd(Player* bot);
uint32 SurgeButton(Player* bot, char const* note);

Unit* HeldAdd(Player* bot);
bool AwaitsAddTank(Player* bot);
void KeepHold(Player* bot);
bool VetoHeldAdd(Player* bot, Action* action, RaidSplashCache& splash);

void UpdateSplit(ThaddiusEncounterState& state, Player* bot);
}

#endif
