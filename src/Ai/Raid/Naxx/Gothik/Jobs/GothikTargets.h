/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GOTHIKTARGETS_H
#define _PLAYERBOT_GOTHIKTARGETS_H

#include "GothikFight.h"

namespace NaxxGothik
{
bool PicksTarget(Player* bot);
Unit* GothikTarget(Player* bot);
Unit* UnitToTaunt(Player* bot);
bool IsOnOther(Creature const* add, Player const* tank);

void UpdatePick(GothikState& state, Player* bot);
void LetGo(Player* bot);
}

#endif
