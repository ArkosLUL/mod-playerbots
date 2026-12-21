/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGSTANDS_H
#define PLAYERBOTS_ICCLICHKINGSTANDS_H

#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
void UpdateDrag(LkState& st, Creature* boss, uint32 now);
void AssignSquares(LkState& st, Creature* boss, std::vector<Player*> const& members);
void AssignWinterSlots(LkState& st, std::vector<Player*> const& members);
void UpdateStand(LkState const& st, LkBotState& bs, Player* bot, Creature* boss, uint32 now);
}

#endif
