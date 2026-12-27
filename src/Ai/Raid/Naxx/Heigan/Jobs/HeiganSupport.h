/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_HEIGANSUPPORT_H
#define _PLAYERBOT_HEIGANSUPPORT_H

#include "HeiganFight.h"
#include "HeiganState.h"

class Action;
class RaidSplashCache;

namespace NaxxHeigan
{
Player* FeverPatient(Player* bot);
void UpdateFever(HeiganEncounterState& state, Player* bot);
uint32 TankButton(Player* bot, char const* note);

uint32 TauntDue(Player* bot);
bool TauntBack(Player* bot);
bool LeavesTaunts(Player* bot);
bool VetoThreat(Player* bot, Action* action, RaidSplashCache& splash);
bool HoldsRedirect(Player* bot);

void UpdateBurst(HeiganEncounterState& state, Player* bot, uint32 now);
bool VetoBurst(Player* bot, Action* action, RaidSplashCache& splash);
}

#endif
