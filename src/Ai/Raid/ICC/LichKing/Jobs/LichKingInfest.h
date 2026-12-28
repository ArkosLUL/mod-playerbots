/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGINFEST_H
#define PLAYERBOTS_ICCLICHKINGINFEST_H

#include <vector>

#include "LichKingState.h"
#include "RaidDefensive.h"

namespace IccLichKing
{
constexpr uint32 HARVEST_TOP_UP_MS = 8000;

void UpdateInfest(LkState& st, Creature* boss, std::vector<Player*> const& members, uint32 now);
void AssignInfestCover(LkState& st, std::vector<Player*> const& members, uint32 now);

uint32 LkHarvestAtMs(LkState const& st);
bool IsLkHarvestDue(LkState const& st, uint32 now, uint32 leadMs);
bool IsLkInfested(Unit* unit);
Unit* GetLkInfestShieldTarget(PlayerbotAI* botAI, uint32& spellId);
uint32 GetLkInfestWard(PlayerbotAI* botAI);
RaidCover GetLkInfestCover(PlayerbotAI* botAI);
bool IsLkCoverHeld(PlayerbotAI* botAI);
bool IsLkHymnHeld(PlayerbotAI* botAI);
}

#endif
