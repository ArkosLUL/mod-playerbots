/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODQUEENFEAR_H
#define PLAYERBOTS_ICCBLOODQUEENFEAR_H

#include <vector>

#include "BloodQueenState.h"

namespace IccBloodQueen
{
bool FearLeadOpen(BqlState const& st, uint32 now);
bool HasFreshTremor(Player* bot);
void AssignWardKeeper(BqlState& st, std::vector<Player*> const& members);
void UpdateMassDispel(BqlState& st, PlayerbotAI* botAI);
bool IsBqlFearWindow(PlayerbotAI* botAI);
bool IsBqlWardKeeper(PlayerbotAI* botAI);
bool IsBqlSelfWardDue(PlayerbotAI* botAI);
uint32 GetBqlCarrierFearGuard(PlayerbotAI* botAI);
Player* GetBqlKeeperWardTarget(PlayerbotAI* botAI);
bool IsBqlKeeperRush(PlayerbotAI* botAI, float walkYards);
Player* GetBqlMassDispelTarget(PlayerbotAI* botAI);
bool IsBqlTremorPending(PlayerbotAI* botAI);
bool IsBqlTremorDue(PlayerbotAI* botAI);
bool IsBqlTremorHeld(PlayerbotAI* botAI);
}

#endif
