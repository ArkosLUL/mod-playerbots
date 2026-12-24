/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronGazeTurn.h"

#include <cstdio>
#include <cstdlib>
#include <optional>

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
using YoggSaronGazeTurn::Clock;
using YoggSaronGazeTurn::Due;
using YoggSaronGazeTurn::Early;

void TheFirstGazeIsDueSixSecondsIn()
{
    CHECK(!Due({false, std::nullopt, 5999}));
    CHECK(Due({false, std::nullopt, 6000}));
}

void TheNextGazeIsDueThirteenSecondsAfterTheLast()
{
    CHECK(!Due({false, 12999, 60000}));
    CHECK(Due({false, 13000, 60000}));
    CHECK(Due({true, 1000, 60000}));
}

void OnlyAShortBotWithNoWellTurnsEarly()
{
    Clock const due{false, 13000, 60000};
    CHECK(Early(16, false, due));
    CHECK(!Early(17, false, due));
    CHECK(!Early(16, true, due));
    CHECK(!Early(0, false, due));
    CHECK(!Early(16, false, {false, 5000, 60000}));
}
}

int main()
{
    TheFirstGazeIsDueSixSecondsIn();
    TheNextGazeIsDueThirteenSecondsAfterTheLast();
    OnlyAShortBotWithNoWellTurnsEarly();
    std::printf("yogg_gaze_turn_test: ok\n");
    return 0;
}
