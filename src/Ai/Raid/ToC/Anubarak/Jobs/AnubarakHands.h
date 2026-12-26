/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCANUBARAKHANDS_H
#define PLAYERBOTS_TOCANUBARAKHANDS_H

#include "AnubarakWalks.h"

namespace ToCAnubarak
{
void RefreshProtection(Player* bot, AnubarakState& state);
void RefreshPaladinDuties(Player* bot, AnubarakState& state);
std::vector<Player*> ProtectorOrder(Player* bot);

bool AnubarakKiterNeedsImmunity(Player* bot);
Player* GetAnubarakKiterToProtect(Player* bot);
Player* GetAnubarakKiterToFree(Player* bot);
bool AnubarakHandReserved(Player* bot);
bool AnubarakSwarmFreedomHeld(Player* bot);

bool IsAnubarakEscort(Player* bot);
bool AnubarakHopEscortDue(Player* bot);
bool WalkAnubarakEscort(RaidWalkAction& legs, Player* bot);
}

#endif
