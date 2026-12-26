/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_NOTHSUPPORT_H
#define _PLAYERBOT_NOTHSUPPORT_H

#include "NothFight.h"
#include "NothState.h"

namespace NaxxNoth
{
Player* CursePatient(Player* bot);
void UpdateCurses(NothEncounterState& state, Player* bot);

Creature* GuardianToKick(Player* bot);
bool KickGuardian(Player* bot);
void UpdateKicks(NothEncounterState& state, Player* bot, uint32 now);

uint32 TankButton(Player* bot, char const* note);
}

#endif
