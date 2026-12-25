/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCMARROWGARSTANDS_H
#define PLAYERBOTS_ICCMARROWGARSTANDS_H

#include "MarrowgarState.h"

namespace IccMarrowgar
{
void ReleaseStand(Player* bot, Stand& stand);
void UpdateStand(LmState& state, PlayerbotAI* botAI, Creature* boss, IccLmPhase phase, uint32 now);
bool IccLmHoldsStand(PlayerbotAI* botAI);
bool IccLmHoldsTankStand(PlayerbotAI* botAI);
bool IccLmTankWaits(PlayerbotAI* botAI);
bool IccLmHoldsRaidStand(PlayerbotAI* botAI);
bool IccLmHoldsStormStand(PlayerbotAI* botAI);
bool IsLmInside(PlayerbotAI* botAI);
bool GetLmStandSpot(PlayerbotAI* botAI, Position& spot);
bool GetLmStandWalk(PlayerbotAI* botAI, Position& spot);
}

#endif
