/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGDISPELS_H
#define PLAYERBOTS_ICCLICHKINGDISPELS_H

#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
void AssignCures(LkState& st, std::vector<Player*> const& members);
void AssignSilence(LkState& st, std::vector<Player*> const& members);
char const* TotemSwapFor(LkState const& st, Player* bot);

Unit* GetLkCureTarget(PlayerbotAI* botAI, uint32& spellId);
Unit* GetLkSilenceDispelTarget(PlayerbotAI* botAI, uint32& spellId);
bool IsLkCureHeld(PlayerbotAI* botAI);
char const* GetLkTotemSwap(PlayerbotAI* botAI);
bool IsLkPlagueCarrier(Unit* unit);
}

#endif
