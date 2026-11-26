/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCGUNSHIPBOARDING_H
#define PLAYERBOTS_ICCGUNSHIPBOARDING_H

#include "GunshipState.h"

namespace IccGunship
{
enum class GsbBoard : uint8
{
    Home,
    Wait,
    Go,
    Back,
    Retreat
};

GsbBoard DeriveBoard(GsbState const& state, GsbSide const& side, Player* bot);
void UpdateFreeze(PlayerbotAI* botAI, GsbState& state, uint32 now);

bool GsbCannonsFrozen(PlayerbotAI* botAI);

GsbBoard GsbBoardOf(PlayerbotAI* botAI);
}

#endif
