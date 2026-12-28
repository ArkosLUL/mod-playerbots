/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGSTACK_H
#define PLAYERBOTS_ICCLICHKINGSTACK_H

#include <string>
#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
void UpdateStack(LateState& st, Player* bot, Creature* boss, std::vector<Player*> const& members,
                 IccLichKingPhaseId phase);
bool StackSpotOf(LateState const& st, Player* bot, IccLichKingPhaseId phase, Position& want,
                 std::string& note);
bool StackOnEdge(LateState const& st);
bool CampOnEdge(LateState const& st);
bool StandsApart(LateState const& st, Player* member);
size_t ApartOf(LateState const& st);
Position FirstCamp();
Position WalkInSpot(LkState const& st, Player* bot, Creature* boss);
}

#endif
