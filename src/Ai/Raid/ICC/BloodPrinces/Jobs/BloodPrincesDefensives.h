/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODPRINCESDEFENSIVES_H
#define PLAYERBOTS_ICCBLOODPRINCESDEFENSIVES_H

#include <vector>

#include "BloodPrincesState.h"
#include "RaidDefensive.h"

namespace IccBloodPrinces
{
uint32 GetBpcTankDefensive(PlayerbotAI* botAI, char const* noteKind);
bool IsBpcTankDefensiveHeld(PlayerbotAI* botAI);
bool IsBpcProtectOnOwner(PlayerbotAI* botAI);
bool GetBpcLanceHit(PlayerbotAI* botAI, RaidPredictedHit& hit);
Player* GetBpcLanceExternal(PlayerbotAI* botAI, char const*& spell);
RaidCover GetBpcRaidCover(PlayerbotAI* botAI);
void AssignHymn(BpcState& st, std::vector<Player*> const& members);
Player* GetBpcKelesethHeal(PlayerbotAI* botAI);
Player* GetBpcHolderBuff(PlayerbotAI* botAI, char const*& spell);
bool IsBpcHolderBuffer(PlayerbotAI* botAI);
bool GetBpcPrisonHit(PlayerbotAI* botAI, RaidPredictedHit& hit);
RaidPersonalPick GetBpcPrisonDefensive(PlayerbotAI* botAI);
RaidPersonalPick GetBpcFlameDefensive(PlayerbotAI* botAI);
void CallHumanTank(BpcState& st, Player* sender, uint32 now);
}

#endif
