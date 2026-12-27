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
constexpr uint32 SUMMON_CAST_MS = 1000;
constexpr float WINTER_PCT = 70.0f;
constexpr uint32 OPENER_MS = 45000;
constexpr float PACE_FROM_PCT = 1.0f;
constexpr uint32 NO_PACE_MS = 600000;
constexpr uint32 WINTER_CARRY_MS = 89000;
constexpr uint32 QUAKE_CARRY_MS = 23500;
}

void UpdatePace(LkState& st, float healthPct, uint32 now)
{
    if (!st.pullMs || st.paceMs || getMSTimeDiff(st.pullMs, now) < OPENER_MS)
        return;

    st.paceMs = now;
    st.pacePct = healthPct;
}

uint32 NextShamblingInMs(LkState const& st, uint32 now)
{
    uint32 const due = st.shamblingMs ? st.shamblingMs + SHAMBLING_PERIOD_MS - SUMMON_CAST_MS
                                      : st.pullMs + FIRST_SHAMBLING_MS;
    return static_cast<uint32>(std::max(0, static_cast<int32>(due - now)));
}

uint32 ShamblingSeenInMs(LkState const& st, uint32 count, uint32 now)
{
    uint32 const due = st.pullMs + FIRST_SHAMBLING_MS + (count - 1) * SHAMBLING_PERIOD_MS + SUMMON_CAST_MS;
    return static_cast<uint32>(std::max(0, static_cast<int32>(due - now)));
}

uint32 SeventyInMs(LkState const& st, float healthPct, uint32 now)
{
    float const lost = st.pacePct - healthPct;
    if (!st.pullMs || lost < PACE_FROM_PCT)
        return NO_PACE_MS;

    float const left = std::max(0.0f, healthPct - WINTER_PCT);
    uint32 const from = st.paceMs ? st.paceMs : st.pullMs;
    return static_cast<uint32>(left / lost * static_cast<float>(getMSTimeDiff(from, now)));
}

uint32 FirstCarryInMs(LkState const& st, uint32 now)
{
    bool const quaked = st.quakeMs && static_cast<int32>(st.quakeMs - st.winterMs) >= 0;
    uint32 const due = quaked ? st.quakeMs + QUAKE_CARRY_MS : st.winterMs + WINTER_CARRY_MS;
    return static_cast<uint32>(std::max(0, static_cast<int32>(due - now)));
}
}
