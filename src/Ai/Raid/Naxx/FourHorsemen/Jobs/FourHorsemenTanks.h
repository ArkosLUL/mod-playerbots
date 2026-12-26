/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_FOURHORSEMENTANKS_H
#define _PLAYERBOT_FOURHORSEMENTANKS_H

#include "FourHorsemenFight.h"
#include <optional>

namespace NaxxFourHorsemen
{
Creature* OwnBoss(Player* bot);
std::optional<Stand> TankPlace(Player* bot);
bool LeavesTaunts(Player* bot);
Unit* BaronToTaunt(Player* bot);
uint32 TankButton(Player* bot, char const* note);

void UpdateTanks(HorsemenState& state, Player* bot, uint32 now);
void UpdateRests(HorsemenState& state, Player* bot);
}

#endif
