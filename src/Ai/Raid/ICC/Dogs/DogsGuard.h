/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDOGSGUARD_H
#define PLAYERBOTS_ICCDOGSGUARD_H

#include "DogsState.h"

namespace IccDogs
{
bool IsGuard(DogsState const* state, Player* bot);
void UpdateGuard(DogsState& state, Player* bot, Creature* dog, uint32 now);
Unit* GetDogsZombieTaunt(PlayerbotAI* botAI);
}

#endif
