/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCMARROWGARDEFENSIVES_H
#define PLAYERBOTS_ICCMARROWGARDEFENSIVES_H

#include "Define.h"
#include "MarrowgarCommon.h"
#include "RaidDefensive.h"

class Player;
class PlayerbotAI;

namespace IccMarrowgar
{
struct LmState;

enum class LmDeterrence : uint8
{
    None,
    Cast,
    Face
};

bool IsLmTankStanceDue(PlayerbotAI* botAI);
uint32 GetLmTankDefensive(PlayerbotAI* botAI, char const* noteKind);
bool IsLmTankDefensiveHeld(PlayerbotAI* botAI);
bool GetLmStormHit(PlayerbotAI* botAI, RaidPredictedHit& hit);
RaidPersonalPick GetLmStormPersonal(PlayerbotAI* botAI);
void DealLmStormCover(LmState& state, Player* bot, IccLmPhase phase, uint32 now);
RaidCover GetLmStormCover(PlayerbotAI* botAI);
bool IsLmStormCoverHeld(PlayerbotAI* botAI);
bool IsLmStormWrathDue(PlayerbotAI* botAI);
LmDeterrence GetLmDeterrence(PlayerbotAI* botAI);
}

#endif
