/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCFESTERGUTDEFENSIVES_H
#define PLAYERBOTS_ICCFESTERGUTDEFENSIVES_H

#include "Define.h"
#include "ICCFestergutState.h"
#include "RaidDefensive.h"

namespace IccFestergut
{
void UpdateBlight(FgState& state, Creature* boss);
uint32 GetFgTankDefensive(PlayerbotAI* botAI, char const* noteKind);
bool IsFgTankDefensiveHeld(PlayerbotAI* botAI);
void LatchFgTankDefensive(PlayerbotAI* botAI);
bool GetFgPungentHit(PlayerbotAI* botAI, RaidPredictedHit& hit, bool own);
RaidCover GetFgPungentCover(PlayerbotAI* botAI);
bool IsFgPungentCoverHeld(PlayerbotAI* botAI);
}

#endif
