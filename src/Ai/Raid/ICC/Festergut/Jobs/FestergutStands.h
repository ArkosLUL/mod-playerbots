/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCFESTERGUTSTANDS_H
#define PLAYERBOTS_ICCFESTERGUTSTANDS_H

#include <vector>

#include "FestergutState.h"

namespace IccFestergut
{
void UpdateDrag(FgState& state, Creature* boss);
void UpdateGasClouds(FgState& state, Creature* boss, std::vector<Player*> const& members);
void UpdateStand(FgState& state, Player* bot, Creature* boss);
void UpdateOpeningStand(FgState& state, PlayerbotAI* botAI, Creature* boss);
Stand const* HeldStand(PlayerbotAI* botAI);
bool IsFgHoldingStand(PlayerbotAI* botAI);
bool IsFgInSporeStack(PlayerbotAI* botAI);
bool IsFgVictimHalt(PlayerbotAI* botAI);
bool GetFgStandWalk(PlayerbotAI* botAI, Position& spot);
bool IsFgOpeningReady(PlayerbotAI* botAI);
bool IsFgOpeningPlaced(PlayerbotAI* botAI);
bool IsFgOpeningStill(PlayerbotAI* botAI);
bool IsFgNitroWalk(PlayerbotAI* botAI, Position const& spot);
}

#endif
