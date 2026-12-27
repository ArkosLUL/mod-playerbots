/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCGUNSHIPJUMPS_H
#define PLAYERBOTS_ICCGUNSHIPJUMPS_H

#include "GunshipCommon.h"

namespace IccGunship
{
enum class GsbJump : uint8
{
    None,
    Walk,
    Fire,
    Glide,
    InFlight
};

GsbJump GsbJumpPlan(PlayerbotAI* botAI, Position& spot);
bool GsbInFlight(PlayerbotAI* botAI);
bool GsbHasRocketPack(Player* bot);
bool GsbNeedsRocketPack(Player* bot);
}

#endif
