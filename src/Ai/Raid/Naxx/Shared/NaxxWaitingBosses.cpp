/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxWaitingBosses.h"
#include <cmath>

namespace
{
constexpr uint32 NPC_PATCHWERK = 16028;
}

RaidWaitingBosses const& NaxxWaitingBosses()
{
    static RaidWaitingBosses const bosses = {
        {.entry = NPC_PATCHWERK,
         .leaderRange = 80.0f,
         .facing = static_cast<float>(M_PI),
         .stop = Position(3102.75f, -3145.54f, 294.063f)},
    };
    return bosses;
}
