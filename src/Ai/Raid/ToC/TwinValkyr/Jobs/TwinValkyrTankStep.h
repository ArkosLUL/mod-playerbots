/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCTWINVALKYRTANKSTEP_H
#define PLAYERBOTS_TOCTWINVALKYRTANKSTEP_H

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace TwinValkyrTankStep
{
inline constexpr float TWIN_STEP_PAST = 7.5f;
inline constexpr float TWIN_STEP_PER_YARD = 0.8f;
inline constexpr float TWIN_STEP_DEEPER = 2.0f;
inline constexpr float TWIN_HOME_GAP = 6.3f;
inline constexpr float TWIN_HOME_SHORT = 2.4f;

struct Point
{
    float x = 0.0f;
    float y = 0.0f;
};

inline float Distance(Point a, Point b) { return std::hypot(a.x - b.x, a.y - b.y); }

inline float StepAlong(Point twin, float lane, float stackAlong, float reach, uint32_t misses)
{
    float const beyond = std::max(Distance(twin, {stackAlong, 0.0f}) - reach, 0.0f);
    float const past = TWIN_STEP_PAST + TWIN_STEP_PER_YARD * beyond + TWIN_STEP_DEEPER * static_cast<float>(misses);
    float const across = lane - twin.y;
    return std::min(twin.x + std::sqrt(std::max(past * past - across * across, 0.0f)), stackAlong);
}

inline Point HomeOf(Point spot, Point twin)
{
    float const gap = Distance(spot, twin);
    float const shortBy = std::clamp(gap - TWIN_HOME_GAP, 0.0f, TWIN_HOME_SHORT);
    if (shortBy <= 0.0f)
        return spot;

    return {spot.x + (twin.x - spot.x) * shortBy / gap, spot.y + (twin.y - spot.y) * shortBy / gap};
}
}

#endif
