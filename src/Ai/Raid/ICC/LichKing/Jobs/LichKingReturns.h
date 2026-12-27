/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGRETURNS_H
#define PLAYERBOTS_ICCLICHKINGRETURNS_H

#include "LichKingState.h"
#include <unordered_set>
#include <vector>

namespace IccLichKing
{
uint32 ReturnSpellOf(Player* member);
char const* ReturnName(uint32 spellId);
bool CastReturn(Player* member, uint32 spellId, char const*& why);
std::unordered_set<ObjectGuid> LeftAlone(LateState const& st, std::vector<Player*> const& members,
                                         IccLichKingPhaseId phase);
bool CircleWanted(LateState const& st, Player* bot, Position& spot);
bool CircleDue(LateState const& st, LateBot const& bs, Player* bot, Position const& seat, uint32 now, Position& spot);
}

#endif
