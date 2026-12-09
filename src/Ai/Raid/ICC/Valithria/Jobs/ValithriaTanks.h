/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCVALITHRIATANKS_H
#define PLAYERBOTS_ICCVALITHRIATANKS_H

#include <vector>

#include "ValithriaState.h"

class Unit;

namespace IccValithria
{
Creature* OwnedAbomination(VdState const& st, Player* bot);
bool HoldsAbomination(VdState const& st, Player* bot);
void AssignAbominations(VdState& st, Player* bot, std::vector<Player*> const& members);
void CallHumanTank(VdState& st, Player* sender, std::vector<Player*> const& members, uint32 now);
Unit* GetVdTankTaunt(PlayerbotAI* botAI);
bool GetVdTankStand(PlayerbotAI* botAI, Position& spot);
uint32 GetVdTankDefensive(PlayerbotAI* botAI, char const* noteKind);
bool IsVdTankDefensiveHeld(PlayerbotAI* botAI);
}

#endif
