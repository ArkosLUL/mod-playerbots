/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDESTANDS_H
#define PLAYERBOTS_ICCPUTRICIDESTANDS_H

#include <vector>

#include "PutricideState.h"

namespace IccPutricide
{
void UpdateSpot(PpState& st, Creature* boss, uint32 now);
void AssignSlots(PpState& st, std::vector<Player*> const& members, uint32 now);
void UpdateSpacers(PpState& st, std::vector<Player*> const& members);
void UpdateRings(PpState& st, Creature* boss);
void UpdateStand(PpState& st, Player* bot, Creature* boss);
Stand const* HeldStand(PlayerbotAI* botAI);

void UpdateOpeningPlaces(PpOpening& op, Creature* boss, std::vector<Player*> const& members);
void UpdateOpeningStand(PpOpening& op, PlayerbotAI* botAI, Creature* boss);
bool IsPpOpeningHeld(PlayerbotAI* botAI);
bool IsPpOpeningReady(PlayerbotAI* botAI);
bool PpLeaderInLab(PlayerbotAI* botAI);
bool GetPpOpeningWalk(PlayerbotAI* botAI, Position& spot);

bool IsPpHoldingStand(PlayerbotAI* botAI);
bool IsPpReachingTank(PlayerbotAI* botAI);
bool GetPpStandWalk(PlayerbotAI* botAI, Position& spot);
bool IsPpDragBackwards(PlayerbotAI* botAI, Position const& spot);
bool IsPpMovementOwned(PlayerbotAI* botAI);

bool HasPpCircle(Player* bot);
bool InPpLab(PlayerbotAI* botAI);
bool GetPpCirclePrepull(PlayerbotAI* botAI, Position& spot);
bool IsPpCircleDue(PlayerbotAI* botAI);
}

#endif
