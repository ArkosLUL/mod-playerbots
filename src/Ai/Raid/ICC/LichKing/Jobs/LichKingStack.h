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
void PlanCrossVia(LateState& st, Player* bot);
bool CrossesAside(LateState const& st, LateBot& bs, Player* bot, uint32 now, Position& via);
bool StackOnEdge(LateState const& st);
bool CampOnEdge(LateState const& st);
size_t CampOf(LateState const& st);
Position FirstCamp();
Position WalkInSpot(LkState const& st, Player* bot, Creature* boss);
}

#endif
