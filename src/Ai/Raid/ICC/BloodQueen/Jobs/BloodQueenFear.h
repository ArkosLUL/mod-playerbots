/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODQUEENFEAR_H
#define PLAYERBOTS_ICCBLOODQUEENFEAR_H

#include "BloodQueenState.h"

namespace IccBloodQueen
{
void UpdateMassDispel(BqlState& st, PlayerbotAI* botAI);
bool IsBqlFearWindow(PlayerbotAI* botAI);
bool IsBqlSelfWardDue(PlayerbotAI* botAI);
uint32 GetBqlCarrierFearGuard(PlayerbotAI* botAI);
Player* GetBqlMassDispelTarget(PlayerbotAI* botAI);
}

#endif
