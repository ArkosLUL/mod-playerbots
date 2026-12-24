/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODQUEENPACT_H
#define PLAYERBOTS_ICCBLOODQUEENPACT_H

#include <vector>

#include "BloodQueenState.h"

namespace IccBloodQueen
{
void UpdatePactPlace(BqlState& st, std::vector<Player*> const& members, Creature* queen, uint32 now);
Position PactMeeting(BqlState const& st, Player* bot);
void BreakPactCasts(BqlState const& st, std::vector<Player*> const& members);
void NotePact(BqlState const& st, Player* bot);
bool IsBqlPactMember(PlayerbotAI* botAI);
bool GetBqlPactWalk(PlayerbotAI* botAI, Position& spot);
}

#endif
