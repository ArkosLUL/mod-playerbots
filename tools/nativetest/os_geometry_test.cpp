/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "OSGeometry.h"

#include <cstdio>
#include <cstdlib>
#include <vector>

#define CHECK(cond)                                                                \
    do                                                                             \
    {                                                                              \
        if (!(cond))                                                               \
        {                                                                          \
            std::fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); \
            std::exit(1);                                                          \
        }                                                                          \
    } while (0)

namespace
{
using namespace ObsidianSanctum;

constexpr Point ORIGIN{100.0f, 200.0f};

Point Seen(float facing, float offDegrees, float yards)
{
    return Ahead(ORIGIN, facing + Radians(offDegrees), yards);
}

bool Near(Point a, Point b) { return Distance(a, b) < 0.01f; }

void ConesFollowTheFacing()
{
    for (float facing = 0.0f; facing < 6.28f; facing += 0.3f)
    {
        Stance const boss{ORIGIN, facing};
        for (float const side : {-1.0f, 1.0f})
        {
            CHECK(InFrontArc(boss, Seen(facing, side * 48.9f, 59.9f)));
            CHECK(!InFrontArc(boss, Seen(facing, side * 49.1f, 59.9f)));
            CHECK(InFrontArc(boss, Seen(facing, side * 40.9f, 10.0f), 0.0f));
            CHECK(!InFrontArc(boss, Seen(facing, side * 41.1f, 10.0f), 0.0f));

            CHECK(InTailLash(boss, Seen(facing, side * 131.1f, 29.9f)));
            CHECK(!InTailLash(boss, Seen(facing, side * 130.9f, 29.9f)));

            CHECK(InDrakeBreath(boss, Seen(facing, side * 44.9f, 14.9f)));
            CHECK(!InDrakeBreath(boss, Seen(facing, side * 45.1f, 14.9f)));

            CHECK(BehindDrake(boss, Seen(facing, side * 140.1f, 5.0f)));
            CHECK(!BehindDrake(boss, Seen(facing, side * 139.9f, 5.0f)));
        }
        CHECK(!InFrontArc(boss, Seen(facing, 0.0f, 60.1f)));
        CHECK(!InTailLash(boss, Seen(facing, 180.0f, 30.1f)));
        CHECK(!InDrakeBreath(boss, Seen(facing, 0.0f, 15.1f)));
        CHECK(!InTailLash(boss, Seen(facing, 90.0f, 10.0f)));
        CHECK(!InFrontArc(boss, Seen(facing, 90.0f, 10.0f)));
    }
}

void EveryLaneIsCleared()
{
    for (std::int32_t const lane : LEFT_WAVE_Y)
    {
        CHECK(WaveOfLane(lane) == Wave::Left);
        CHECK(!WaveClears(static_cast<float>(lane), Wave::Left));
        CHECK(!WaveClears(lane + 10.4f, Wave::Left) && !WaveClears(lane - 10.4f, Wave::Left));
    }
    for (std::int32_t const lane : RIGHT_WAVE_Y)
    {
        CHECK(WaveOfLane(lane) == Wave::Right);
        CHECK(!WaveClears(static_cast<float>(lane), Wave::Right));
        CHECK(!WaveClears(lane + 10.4f, Wave::Right) && !WaveClears(lane - 10.4f, Wave::Right));
    }

    CHECK(WaveOfLane(533) == Wave::None);
    CHECK(WaveClears(532.0f, Wave::None));

    for (float const y : {502.5f, 508.0f, 513.0f, 551.0f, 561.5f})
        CHECK(WaveClears(y, Wave::Left));
    for (float const y : {489.5f, 526.5f, 535.5f, 537.5f, 574.5f})
        CHECK(WaveClears(y, Wave::Right));
}

void DestinationsStayOnThePlatform()
{
    CHECK(Near(Clamped({3245.0f, 535.0f}), {3245.0f, 535.0f}));
    CHECK(Near(Clamped({3245.0f, 470.0f}), {PLATFORM_MAX_X_TIP, PLATFORM_MIN_Y}));
    CHECK(Near(Clamped({3200.0f, 510.0f}), {PLATFORM_MIN_X_SOUTH, 510.0f}));
    CHECK(Near(Clamped({3200.0f, 530.0f}), {PLATFORM_MIN_X_CORE, 530.0f}));
    CHECK(Near(Clamped({3300.0f, 494.0f}), {PLATFORM_MAX_X_NECK, 494.0f}));
    CHECK(Near(Clamped({3300.0f, 500.0f}), {PLATFORM_MAX_X_SOUTH, 500.0f}));
    CHECK(Near(Clamped({3300.0f, 510.0f}), {PLATFORM_MAX_X_CORE, 510.0f}));
    CHECK(Near(Clamped({3300.0f, 550.0f}), {PLATFORM_MAX_X_WIDE, 550.0f}));

    for (float x = 3190.0f; x <= 3300.0f; x += 1.0f)
    {
        for (float y = 460.0f; y <= 600.0f; y += 1.0f)
        {
            Point const held = Clamped({x, y});
            CHECK(!OffThePlatform(held));
            CHECK(Near(Clamped(held), held));
            CHECK(StandsOnPlatform(held));
            CHECK(std::min(Distance(held, SAFE_AREA_SOUTH), Distance(held, SAFE_AREA_NORTH)) <=
                  RANGE_MARKER_SAFE_RADIUS + 0.01f);
        }
    }

    CHECK(!OffThePlatform({PLATFORM_MIN_X_SOUTH - 0.9f, 510.0f}));
    CHECK(OffThePlatform({PLATFORM_MIN_X_SOUTH - 1.1f, 510.0f}));
    CHECK(OffThePlatform({3245.0f, PLATFORM_MAX_Y + 1.1f}));
    CHECK(StandsOnPlatform({PLATFORM_MIN_X_CORE - 0.4f, 530.0f}));
    CHECK(!StandsOnPlatform({PLATFORM_MIN_X_CORE - 0.6f, 530.0f}));
}

void TheCheapestAllowedStandWins()
{
    std::vector<Point> const stands = {{3.0f, 0.0f}, {1.0f, 0.0f}, {-1.0f, 0.0f}, {2.0f, 0.0f}};
    auto const walk = [](Point point) { return Distance(point, {0.0f, 0.0f}); };
    auto const any = [](Point) { return true; };
    auto const none = [](Point) { return false; };
    auto const far = [](Point point) { return std::abs(point.x) > 1.5f; };

    CHECK(Near(*CheapestStand(stands, walk, any), {1.0f, 0.0f}));
    CHECK(Near(*CheapestStand(stands, walk, far), {2.0f, 0.0f}));
    CHECK(Near(*FirstStand(stands, any), {3.0f, 0.0f}));
    CHECK(!CheapestStand(stands, walk, none));
    CHECK(!FirstStand(std::vector<Point>(), any));
}
}

int main()
{
    ConesFollowTheFacing();
    EveryLaneIsCleared();
    DestinationsStayOnThePlatform();
    TheCheapestAllowedStandWins();
    std::puts("os_geometry_test: ok");
    return 0;
}
