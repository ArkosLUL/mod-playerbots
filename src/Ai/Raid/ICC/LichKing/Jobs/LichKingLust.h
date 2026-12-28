/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGLUST_H
#define PLAYERBOTS_ICCLICHKINGLUST_H

#include "LichKingState.h"

namespace IccLichKing
{
void UpdateLust(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now);
bool IsLkLustAtThePull(LkState const& st);
char const* GetLkLateLust(PlayerbotAI* botAI);
}

#endif
