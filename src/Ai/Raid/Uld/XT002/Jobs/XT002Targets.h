/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDXT002TARGETS_H
#define PLAYERBOTS_ULDXT002TARGETS_H

#include "XT002Common.h"

namespace UldXT002
{
inline bool Engaged(Player* bot) { return ViewOf(bot).engaged; }
bool TargetsXT002(Player* bot);
bool AttackKillOrder(RaidTankAction& fighter, Player* bot);
}

#endif
