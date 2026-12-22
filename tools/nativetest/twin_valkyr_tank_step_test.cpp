/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrTankStep.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>

// Not assert: these have to fail under NDEBUG too.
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
using namespace TwinValkyrTankStep;

constexpr float STACK = 4.0f;
constexpr float REACH = 10.0f;
constexpr float LANE = 2.5f;

bool Near(float a, float b) { return std::fabs(a - b) < 0.01f; }

Point StepFor(Point twin, uint32_t misses = 0) { return {StepAlong(twin, LANE, STACK, REACH, misses), LANE}; }

void ATwinJustOutOfReachIsPassedByTheBaseStep()
{
    Point const twin{-6.1f, LANE};
    CHECK(Near(Distance(twin, StepFor(twin)), TWIN_STEP_PAST + TWIN_STEP_PER_YARD * (std::hypot(10.1f, LANE) - REACH)));
}

void AFartherTwinIsPassedByMoreAndTheTankStillStopsShortOfTheStack()
{
    Point const twin{-11.0f, LANE};
    Point const step = StepFor(twin);
    CHECK(Distance(twin, step) > TWIN_STEP_PAST + 3.0f);
    CHECK(step.x < STACK);
}

void ATwinBesideTheLaneIsPassedByTheSameDistance()
{
    Point const twin{-8.0f, -3.0f};
    float const beyond = std::hypot(12.0f, 3.0f) - REACH;
    CHECK(Near(Distance(twin, StepFor(twin)), TWIN_STEP_PAST + TWIN_STEP_PER_YARD * beyond));
}

void EachMissStepsDeeperButNeverPastTheStack()
{
    Point const twin{-7.0f, LANE};
    CHECK(Near(StepFor(twin, 1).x - StepFor(twin).x, TWIN_STEP_DEEPER));
    CHECK(Near(StepFor(twin, 9).x, STACK));
}

void TheTankGoesAllTheWayHomeToATwinInsideTheGap()
{
    Point const spot{-9.0f, LANE};
    Point const home = HomeOf(spot, {-4.0f, LANE});
    CHECK(Near(Distance(home, spot), 0.0f));
}

void TheTankStopsShortOfItsSpotForATwinPastTheGap()
{
    Point const spot{-9.0f, LANE};
    Point const twin{-1.5f, LANE};
    CHECK(Near(Distance(HomeOf(spot, twin), twin), TWIN_HOME_GAP));
    CHECK(Near(Distance(HomeOf(spot, {6.0f, LANE}), spot), TWIN_HOME_SHORT));
}
}

int main()
{
    ATwinJustOutOfReachIsPassedByTheBaseStep();
    AFartherTwinIsPassedByMoreAndTheTankStillStopsShortOfTheStack();
    ATwinBesideTheLaneIsPassedByTheSameDistance();
    EachMissStepsDeeperButNeverPastTheStack();
    TheTankGoesAllTheWayHomeToATwinInsideTheGap();
    TheTankStopsShortOfItsSpotForATwinPastTheGap();
    std::printf("twin_valkyr_tank_step_test: ok\n");
    return 0;
}
