/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDOGSTANKS_H
#define PLAYERBOTS_ICCDOGSTANKS_H

#include "DogsState.h"

namespace IccDogs
{
bool Yields(DogsState const* state, Player* bot, Creature* dog);
void UpdateBrake(DogsState& state, Player* bot, Creature* dog);
Player* SwapTaunter(Player* bot, Creature* dog);
void CallHumanTank(DogsState& state, Player* sender, Creature* dog, uint32 now);
bool IsDogsSwapTaunter(PlayerbotAI* botAI);
bool IsDogsYielding(PlayerbotAI* botAI);
}

#endif
