/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGHOTS_H
#define PLAYERBOTS_ICCLICHKINGHOTS_H

#include "LichKingState.h"
#include <vector>

namespace IccLichKing
{
void AssignInfestHots(LkState& st, std::vector<Player*> const& members, uint32 now);

Player* GetLkInfestHotTarget(PlayerbotAI* botAI, uint32& spellId);
bool IsLkGroupHealHeld(PlayerbotAI* botAI);
bool IsLkChainHealHeld(PlayerbotAI* botAI);
}

#endif
