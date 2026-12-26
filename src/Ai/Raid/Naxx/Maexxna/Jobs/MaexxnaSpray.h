/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_MAEXXNASPRAY_H
#define _PLAYERBOT_MAEXXNASPRAY_H

#include "MaexxnaFight.h"

namespace NaxxMaexxna
{
bool SprayWithin(Player* bot, uint32 ms);

uint32 TankButton(Player* bot, char const* note);
bool SavesTankButtons(Player* bot);
void CallHumanTank(Player* bot);

uint32 TankSaveDue(Player* bot);
bool SaveTank(Player* bot);

bool TankHealDue(Player* bot);
bool HealTank(Player* bot);
}

#endif
