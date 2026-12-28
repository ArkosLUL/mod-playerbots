/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGSWORD_H
#define PLAYERBOTS_ICCLICHKINGSWORD_H

#include "LichKingState.h"
#include <vector>

namespace IccLichKing
{
void AssignRaises(LkState& st, Player* bot, std::vector<Player*> const& members, uint32 now);
bool StandsToChannel(LateState const& st, PlayerbotAI* botAI, uint32 now);

Player* GetLkRaise(PlayerbotAI* botAI);
bool IsLkRebirthHeld(PlayerbotAI* botAI);
Player* GetLkSwordHeal(PlayerbotAI* botAI, uint32& spellId);
bool IsLkSwordChannelHeld(PlayerbotAI* botAI);
}

#endif
