/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCGUNSHIPDEFENSIVES_H
#define PLAYERBOTS_ICCGUNSHIPDEFENSIVES_H

#include "GunshipState.h"

namespace IccGunship
{
void UpdateDefensive(PlayerbotAI* botAI, GsbState& state, GsbSide const& side);
void CallHumanTank(PlayerbotAI* botAI, GsbState& state, uint32 now);

uint32 GsbTankDefensive(PlayerbotAI* botAI);
void GsbSpentTankDefensive(PlayerbotAI* botAI);
bool GsbTankDefensiveHeld(PlayerbotAI* botAI);
}

#endif
