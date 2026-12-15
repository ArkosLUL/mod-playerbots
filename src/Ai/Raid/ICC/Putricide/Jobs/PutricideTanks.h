/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDETANKS_H
#define PLAYERBOTS_ICCPUTRICIDETANKS_H

#include "PutricideState.h"

namespace IccPutricide
{
void UpdateHolder(PpState& st, Creature* boss, uint32 now);
void UpdateWaiter(PpState& st, std::vector<Player*> const& members);
void CallHumanTank(PpState& st, Player* sender, Creature* boss, uint32 now);

bool IsPpSwapTaunter(PlayerbotAI* botAI, uint32& defensive, bool& taunt);
Player* GetPpHandTarget(PlayerbotAI* botAI);
Player* GetPpPainTarget(PlayerbotAI* botAI);

uint32 GetPpTankDefensive(PlayerbotAI* botAI, char const* noteKind);
bool IsPpTankDefensiveHeld(PlayerbotAI* botAI);
}

#endif
