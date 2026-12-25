/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCGORMOKTANKS_H
#define PLAYERBOTS_TOCGORMOKTANKS_H

#include "GormokCommon.h"
#include "NorthrendBeastsWalk.h"

namespace ToCNorthrendBeasts
{
struct ImpaleResetState;

bool HoldGormok(BeastsTankAction& tank, Player* bot);
Unit* GormokToSwapOnto(Player* bot);
Creature* GormokToTaunt(Player* bot);
bool TauntForSwap(BeastsTankAction& tank, Player* bot);
bool NeedsImpaleDefensive(Player* bot);

void RefreshImpaleReset(Player* bot, ImpaleResetState& state);
Player* ImpaleResetTarget(Player* bot);
bool ResetImpale(Player* bot);
bool ProtectionToCancel(Player* bot);
bool CancelProtection(Player* bot);
}

#endif
