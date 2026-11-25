/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCMARROWGARDEFENSIVES_H
#define PLAYERBOTS_ICCMARROWGARDEFENSIVES_H

#include "Define.h"
#include "RaidDefensive.h"

class PlayerbotAI;

namespace IccMarrowgar
{
uint32 GetLmTankDefensive(PlayerbotAI* botAI, char const* noteKind);
bool IsLmTankDefensiveHeld(PlayerbotAI* botAI);
void LatchLmTankDefensive(PlayerbotAI* botAI);
bool GetLmStormHit(PlayerbotAI* botAI, RaidPredictedHit& hit);
RaidCover GetLmStormCover(PlayerbotAI* botAI);
bool IsLmStormCoverHeld(PlayerbotAI* botAI);
}

#endif
