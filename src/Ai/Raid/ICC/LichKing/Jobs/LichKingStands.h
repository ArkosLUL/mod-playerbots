/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGSTANDS_H
#define PLAYERBOTS_ICCLICHKINGSTANDS_H

#include <string>
#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
bool InShockwave(Position const& add, Position const& victim, Position const& spot);
bool TauntTurnsOnCamp(LkState const& st, Player* bot, AddInfo const& add, Position const& from);
float WinterSideFrom(Player* bot, Position const& from, float const* kept);
void PickWinterSide(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, bool first);
void PickFirstSide(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members);
Position WinterSlotSpot(LkState const& st, WinterSlot const& slot);
std::string WinterSlotNote(WinterSlot const& slot);
void AssignWinterSlots(LkState& st, std::vector<Player*> const& members);
bool IsSphereGuard(LkState const& st, Player* bot);
void UpdateStand(LkState const& st, LkBotState& bs, Player* bot, Creature* boss, uint32 now);
}

#endif
