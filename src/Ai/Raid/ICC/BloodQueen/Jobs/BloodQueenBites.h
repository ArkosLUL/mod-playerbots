/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODQUEENBITES_H
#define PLAYERBOTS_ICCBLOODQUEENBITES_H

#include <vector>

#include "BloodQueenState.h"

namespace IccBloodQueen
{
void AssignBites(BqlState& st, Player* bot, std::vector<Player*> const& members, Creature* queen);
bool IsBiteTargetWaiting(BqlState const& st, Player* target, bool waiting);
bool IsBiteCalled(BqlState const& st, Player* target);
bool IsBqlBiteCalled(PlayerbotAI* botAI);
bool GetBqlBiteMeet(PlayerbotAI* botAI, Position& spot);
bool IsBqlBiting(PlayerbotAI* botAI);
Player* GetBqlBiteTarget(PlayerbotAI* botAI);
bool IsBqlBiteRush(Player* biter, Player* target);
Position GetBqlBiteAim(PlayerbotAI* botAI, Player* target);
}

#endif
