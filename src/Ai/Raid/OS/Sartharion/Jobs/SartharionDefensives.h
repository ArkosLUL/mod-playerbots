/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SARTHARIONDEFENSIVES_H
#define _PLAYERBOT_SARTHARIONDEFENSIVES_H

#include "SartharionCommon.h"

namespace OsSartharion
{
inline constexpr float OFF_TANK_COOLDOWN_PCT = 40.0f;

bool OffTankCooldownWindowOpen(Player* bot);

void CallHumanTanks(Player* sender);
}

#endif
