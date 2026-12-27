/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionBurn.h"
#include "Timer.h"
#include <algorithm>

namespace RsHalion
{
namespace
{
constexpr float BURN_PCT = 4.0f;
constexpr uint32 BURN_FROM_MS = 440000;
}

void UpdateBurn(HalionState& state, uint32 now)
{
    bool const nearlyDead = state.stage == HalionStage::Both &&
                            std::min(state.physical.healthPct, state.twilight.healthPct) < BURN_PCT;
    state.burn = nearlyDead || getMSTimeDiff(state.startedMs, now) >= BURN_FROM_MS;
}
}
