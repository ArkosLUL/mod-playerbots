/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODQUEENSHADOWS_H
#define PLAYERBOTS_ICCBLOODQUEENSHADOWS_H

#include <vector>

#include "BloodQueenState.h"

namespace IccBloodQueen
{
void UpdateLane(BqlState& st, PlayerbotAI* botAI, Creature* queen);
void BreakCarrierCasts(std::vector<Player*> const& members);
bool IsBqlShadowCarrier(PlayerbotAI* botAI);
bool GetBqlShadowsWalk(PlayerbotAI* botAI, Position& spot);
bool IsBqlInShadow(PlayerbotAI* botAI);
bool FindBqlDodgeSpot(PlayerbotAI* botAI, Position& spot);
Position GetBqlWalkVia(PlayerbotAI* botAI, Position const& goal, Position const* held, bool* blocked = nullptr);
}

#endif
