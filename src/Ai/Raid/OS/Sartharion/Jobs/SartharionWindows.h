/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SARTHARIONWINDOWS_H
#define _PLAYERBOT_SARTHARIONWINDOWS_H

#include "RaidBurstWindow.h"
#include "SartharionCommon.h"

#include <vector>

namespace OsSartharion
{
struct SartharionEncounterState;

bool SartharionDamageImmune(Player* bot);
bool SartharionBurstWindowOpen(Player* bot);
bool MainTankCooldownWindowOpen(Player* bot);

RaidBurstWindow SartharionBurstWindow(PlayerbotAI* botAI);
std::vector<uint32> const& SartharionOpenerBosses(PlayerbotAI* botAI);

void UpdateSartharionWindows(SartharionEncounterState& state, Player* bot);
}

#endif
