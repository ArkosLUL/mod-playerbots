/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingClock.h"

#include <algorithm>

#include "Timer.h"

namespace IccLichKing
{
namespace
{
constexpr uint32 FIRST_SHAMBLING_MS = 15000;
constexpr float WINTER_PCT = 70.0f;
constexpr float PACE_FROM_PCT = 1.0f;
constexpr uint32 NO_PACE_MS = 600000;
}

uint32 NextShamblingInMs(LkState const& st, uint32 now)
{
    uint32 const due = st.shamblingMs ? st.shamblingMs + SHAMBLING_PERIOD_MS : st.pullMs + FIRST_SHAMBLING_MS;
    return static_cast<uint32>(std::max(0, static_cast<int32>(due - now)));
}

uint32 SeventyInMs(LkState const& st, float healthPct, uint32 now)
{
    float const lost = 100.0f - healthPct;
    if (!st.pullMs || lost < PACE_FROM_PCT)
        return NO_PACE_MS;

    float const left = std::max(0.0f, healthPct - WINTER_PCT);
    return static_cast<uint32>(left / lost * static_cast<float>(getMSTimeDiff(st.pullMs, now)));
}
}
