/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJORMUNGARSMOVES_H
#define PLAYERBOTS_TOCJORMUNGARSMOVES_H

#include "JormungarsState.h"

namespace ToCNorthrendBeasts
{
WormRole RoleOf(Player* player);
bool UrgentAt(JormungarsState const& state, WormMember const& who, Position const& at, bool dodgesSpray, float halfArc,
              uint32 castRemainingMs);
void PlanWormMove(Player* bot, JormungarsState& state);

bool IsWormMisplaced(Player* bot);
bool RepositionForWorms(RaidWalkAction& walk, Player* bot);

bool IsWormSpotHeld(Player* bot);
bool IsWormWalkInFlight(Player* bot);
bool WormReachCrossesPool(Player* bot);
bool WormReachIntoSpew(Player* bot);
bool IsBileCarrierHeldOut(Player* bot);
}

#endif
