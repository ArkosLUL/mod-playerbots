/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCGORMOKSNOBOLDS_H
#define PLAYERBOTS_TOCGORMOKSNOBOLDS_H

#include "GormokCommon.h"
#include "NorthrendBeastsWalk.h"

namespace ToCNorthrendBeasts
{
bool BringsSnoboldToMelee(Player* bot, Unit* gormok);
Unit* SnoboldPick(Player* bot);
Creature* GormokForCarrier(Player* bot);
Creature* GormokForStompCaster(Player* bot);
bool BringSnoboldToMelee(BeastsWalkAction& walk, Player* bot);
}

#endif
