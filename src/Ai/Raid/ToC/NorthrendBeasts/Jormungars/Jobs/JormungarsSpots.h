/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJORMUNGARSSPOTS_H
#define PLAYERBOTS_TOCJORMUNGARSSPOTS_H

#include "JormungarsState.h"

namespace ToCNorthrendBeasts
{
enum WormCircleUse : uint8
{
    USE_HARD = 1,
    USE_SPREAD = 2,
    USE_URGENT = 4,
    USE_ESCAPE = 8,
    USE_CLEAN = 16,
    USE_PAIR = 32
};

char const* Name(WormReason reason);
char const* Name(WormTier tier);
char const* UnsafeCause(WormPlan const& plan, Position const& spot, bool fleeing, bool crossing = false);
std::optional<WormSpot> FindWormSpot(Player* bot, WormPlan const& plan);
}

#endif
