/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODQUEENDEFENSIVES_H
#define PLAYERBOTS_ICCBLOODQUEENDEFENSIVES_H

#include "BloodQueenState.h"
#include "RaidDefensive.h"

namespace IccBloodQueen
{
void CallHumanTank(BqlState& st, Player* sender, Creature* queen, uint32 now);
bool GetBqlWhirlHit(PlayerbotAI* botAI, RaidPredictedHit& hit);
RaidCover GetBqlWhirlCover(PlayerbotAI* botAI);
bool IsBqlClassCoverHeld(PlayerbotAI* botAI);
uint32 GetBqlTankDefensive(PlayerbotAI* botAI, char const* noteKind);
bool IsBqlTankDefensiveHeld(PlayerbotAI* botAI);
}

#endif
