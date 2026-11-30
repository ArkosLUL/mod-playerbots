/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SARTHARIONTANKS_H
#define _PLAYERBOT_SARTHARIONTANKS_H

#include "SartharionCommon.h"

namespace OsSartharion
{
struct SartharionEncounterState;

bool MainTankDragDone(Player* bot);
uint32 MainTankDragArrivedMs(Player* bot);
uint32 MainTankDragStartedMs(Player* bot);

Unit* DemoralizeTargetFor(PlayerbotAI* botAI);

void WarnWithoutOffTank(SartharionEncounterState& state, Player* bot);
}

#endif
