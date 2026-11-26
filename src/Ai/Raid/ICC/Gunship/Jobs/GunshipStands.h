/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCGUNSHIPSTANDS_H
#define PLAYERBOTS_ICCGUNSHIPSTANDS_H

#include "GunshipState.h"

namespace IccGunship
{
void UpdateStand(PlayerbotAI* botAI, GsbState& state, GsbSide const& side);

bool GsbHoldsStand(PlayerbotAI* botAI);
GsbStandKind GsbStandOf(PlayerbotAI* botAI, Position& spot);
bool GsbStandWalk(PlayerbotAI* botAI, Position& spot);
}

#endif
