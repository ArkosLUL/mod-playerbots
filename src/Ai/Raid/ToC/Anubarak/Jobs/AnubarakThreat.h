/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCANUBARAKTHREAT_H
#define PLAYERBOTS_TOCANUBARAKTHREAT_H

#include "AnubarakCommon.h"

namespace ToCAnubarak
{
bool LatchThreatCap(Player* bot, Unit* foe, Unit* victim, bool& capped, float cap, float release);
void UpdateThreatCap(Player* bot, AnubarakState* state);
bool AnubarakThreatCapped(Player* bot);
bool AnubarakBurrowerThreatCapped(Player* bot, Unit* burrower);
bool AnubarakBurrowerThreatCappedNear(Player* bot, Position const& at, float range);
bool AnubarakBurrowerAreaCappedNear(Player* bot, Position const& at, float range);

char const* GetAnubarakCleaveBuffToDrop(Player* bot);
bool DropAnubarakCleaveBuff(Player* bot);

bool AnubarakRedirectDue(Player* bot);
Player* AnubarakRedirectTank(Player* bot);
Unit* AnubarakRedirectDump(Player* bot);
}

#endif
