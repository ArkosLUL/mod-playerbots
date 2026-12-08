/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODQUEENHEALS_H
#define PLAYERBOTS_ICCBLOODQUEENHEALS_H

#include <vector>

#include "BloodQueenState.h"

class Player;
class PlayerbotAI;

namespace IccBloodQueen
{
Player* GetBqlHealSpreadTarget(PlayerbotAI* botAI);
bool CastBqlSpreadHeal(PlayerbotAI* botAI, Player* target);
void AssignMirrorHealer(BqlState& st, std::vector<Player*> const& members);
bool IsBqlMirrorHealer(PlayerbotAI* botAI);
Player* GetBqlMirrorHealWork(PlayerbotAI* botAI, bool urgent, bool& beacon);
bool CastBqlMirrorHeal(PlayerbotAI* botAI, Player* mirror, bool urgent);
}

#endif
