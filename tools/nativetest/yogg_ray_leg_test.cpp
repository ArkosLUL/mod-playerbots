/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronRayLeg.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>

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
using YoggSaronRayLeg::Gap;
using YoggSaronRayLeg::Leg;
using YoggSaronRayLeg::Threatens;

constexpr float RAY = 9.0f;
constexpr float LEG = 6.0f;

bool Near(float a, float b) { return std::abs(a - b) < 0.01f; }

void AStandingRayCountsByItsDistanceAlone()
{
    Leg const standing{0.0f, 0.0f, 0.0f, 0.0f};
    CHECK(Near(Gap(standing, 3.0f, 4.0f), 5.0f));
    CHECK(Threatens(standing, 8.9f, 0.0f, RAY, LEG));
    CHECK(!Threatens(standing, 9.1f, 0.0f, RAY, LEG));
}

void AComingRayCountsFromFartherOff()
{
    Leg const coming{0.0f, 0.0f, 9.0f, 0.0f};
    CHECK(Near(Gap(coming, 14.9f, 0.0f), 5.9f));
    CHECK(Threatens(coming, 14.9f, 0.0f, RAY, LEG));
    CHECK(!Threatens(coming, 15.1f, 0.0f, RAY, LEG));
}

void ALeavingRayCountsOnlyWhileNear()
{
    Leg const leaving{0.0f, 0.0f, -9.0f, 0.0f};
    CHECK(Near(Gap(leaving, 10.0f, 0.0f), 10.0f));
    CHECK(Threatens(leaving, 8.9f, 0.0f, RAY, LEG));
    CHECK(!Threatens(leaving, 9.1f, 0.0f, RAY, LEG));
}

void APassingRayCountsBesideItsLeg()
{
    Leg const passing{0.0f, 0.0f, 9.0f, 0.0f};
    CHECK(Near(Gap(passing, 9.0f, 5.9f), 5.9f));
    CHECK(Threatens(passing, 9.0f, 5.9f, RAY, LEG));
    CHECK(!Threatens(passing, 9.0f, 6.1f, RAY, LEG));
}
}

int main()
{
    AStandingRayCountsByItsDistanceAlone();
    AComingRayCountsFromFartherOff();
    ALeavingRayCountsOnlyWhileNear();
    APassingRayCountsBesideItsLeg();
    std::puts("yogg_ray_leg_test: ok");
    return 0;
}
