/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GOTHIKSUPPORT_H
#define _PLAYERBOT_GOTHIKSUPPORT_H

#include "GothikFight.h"

class Action;
class RaidSplashCache;

namespace NaxxGothik
{
Player* PlaguedPatient(Player* bot);
uint32 KickDue(Player* bot);
bool Kick(Player* bot);
uint32 TankButton(Player* bot, char const* note);

bool VetoEarlyBurst(Player* bot, Action* action, RaidSplashCache& splash);
bool ReleaseThreat(Player* bot, Action* action, RaidSplashCache& splash);

void UpdateKicker(GothikState& state, Player* bot, uint32 now);
}

#endif
