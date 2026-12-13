/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCFESTERGUTDEFENSIVES_H
#define PLAYERBOTS_ICCFESTERGUTDEFENSIVES_H

#include <string>
#include <vector>

#include "Define.h"
#include "FestergutState.h"
#include "RaidDefensive.h"

namespace IccFestergut
{
bool KeepsLastButton(Player* tank, uint32 stacks);
void UpdateBlight(FgState& state, Creature* boss);
void UpdateExternal(FgState& state, Creature* boss, std::vector<Player*> const& members);
uint32 GetFgTankDefensive(PlayerbotAI* botAI, char const* noteKind);
bool IsFgTankDefensiveHeld(PlayerbotAI* botAI);
Unit* GetFgTankExternal(PlayerbotAI* botAI, std::string& spell);
Unit* GetFgSacrificeHeal(PlayerbotAI* botAI, std::string& spell);
Player* GetFgHolderHeal(PlayerbotAI* botAI);
bool GetFgPungentHit(PlayerbotAI* botAI, RaidPredictedHit& hit, bool own);
RaidCover GetFgPungentCover(PlayerbotAI* botAI);
bool IsFgPungentCoverPending(PlayerbotAI* botAI);
}

#endif
