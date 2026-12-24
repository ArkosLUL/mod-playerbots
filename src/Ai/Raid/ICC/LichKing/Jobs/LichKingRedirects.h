/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGREDIRECTS_H
#define PLAYERBOTS_ICCLICHKINGREDIRECTS_H

#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
void AssignRedirects(LkState& st, Player* bot, std::vector<Player*> const& members, uint32 now);
ObjectGuid OpenRedirectOn(LkState const& st, Player* bot);
Unit* RedirectPick(LkState const& st, Player* bot);
Player* GetLkSpiritRedirectTank(PlayerbotAI* botAI);
bool IsLkSpiritRedirectDue(PlayerbotAI* botAI);
}

#endif
