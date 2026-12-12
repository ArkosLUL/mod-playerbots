/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODQUEENSTANDS_H
#define PLAYERBOTS_ICCBLOODQUEENSTANDS_H

#include <vector>

#include "BloodQueenState.h"

namespace IccBloodQueen
{
void UpdateHer(BqlState& st, Creature* queen, uint32 now);
void UpdateGroupSpots(BqlState& st, Creature* queen, uint8 count);
void AssignSlots(BqlState& st, Player* bot, std::vector<Player*> const& members, Creature* queen);
uint8 AssignGroups(BqlState& st, std::vector<Player*> const& members);
void AssignTremor(BqlState& st, std::vector<Player*> const& members, uint32 now);
void AssignAirSlots(BqlState& st, std::vector<Player*> const& members);
void UpdateStand(BqlState& st, Player* bot, Creature* queen);
bool IsBqlHoldingStand(PlayerbotAI* botAI);
bool IsBqlHoldingTankStand(PlayerbotAI* botAI);
bool GetBqlStandWalk(PlayerbotAI* botAI, Position& spot);
bool IsBqlStandPaused(PlayerbotAI* botAI);
bool IsBqlMirrorRush(PlayerbotAI* botAI);
bool IsBqlMovementOwned(PlayerbotAI* botAI);
}

#endif
