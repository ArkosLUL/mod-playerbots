/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCFESTERGUTTANKS_H
#define PLAYERBOTS_ICCFESTERGUTTANKS_H

#include "FestergutState.h"

namespace IccFestergut
{
void UpdateBrake(Player* bot, Creature* boss, FgState& state);
void CallHumanTank(FgState& state, Player* sender, Creature* boss, uint32 now);
bool IsFgSwapTaunter(PlayerbotAI* botAI);
bool IsFgRedirecter(PlayerbotAI* botAI);
Player* GetFgRedirectTank(PlayerbotAI* botAI);
bool IsFgRedirectDue(PlayerbotAI* botAI);
bool IsFgBraked(PlayerbotAI* botAI);
bool IsFgHealHeld(PlayerbotAI* botAI);
bool IsFgBloatClear(PlayerbotAI* botAI);
char const* GetFgTankStance(PlayerbotAI* botAI);
}

#endif
