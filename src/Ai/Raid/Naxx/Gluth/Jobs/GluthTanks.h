/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GLUTHTANKS_H
#define _PLAYERBOT_GLUTHTANKS_H

#include "GluthFight.h"

namespace NaxxGluth
{
struct GluthEncounterState;

bool IsBossTank(Player* bot);
Player* HolderTank(Player* bot);

std::optional<Stand> TankPlace(Player* bot);
bool HoldsTankPlace(Player* bot);

bool SwapDue(Player* bot);
bool TakeBoss(Player* bot);
bool LeavesTaunts(Player* bot);

Unit* EnragedBoss(Player* bot);
uint32 EnrageButton(Player* bot, char const* note);

bool RedirectDue(Player* bot);
Player* RedirectTank(Player* bot);
Unit* RedirectDump(Player* bot);

void UpdateHolder(GluthEncounterState& state, Player* bot);
}

#endif
