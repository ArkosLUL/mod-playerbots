/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronShoutTurn.h"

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
using YoggSaronShoutTurn::Deadly;
using YoggSaronShoutTurn::Moment;
using YoggSaronShoutTurn::Soon;
using YoggSaronShoutTurn::Step;
using YoggSaronShoutTurn::StepOf;

void AHeavyPileIsDeadlyOnlyUnderTheLineAndUncovered()
{
    CHECK(Deadly({80.0f, 600, 0, true}));
    CHECK(!Deadly({80.0f, 599, 0, true}));
    CHECK(!Deadly({80.0f, 900, 0, false}));
    CHECK(!Deadly({80.0f, 900, 9000, true}));
    CHECK(Deadly({80.0f, 900, 4000, true}));
}

void ALowTankMakesALighterPileDeadlyAnywhere()
{
    CHECK(Deadly({20.0f, 500, 9000, false}));
    CHECK(!Deadly({20.0f, 499, 0, false}));
    CHECK(!Deadly({25.0f, 500, 0, false}));
}

void TheTaunterStagesBeforeThePileIsDeadly()
{
    CHECK(Soon({80.0f, 450, 0, false}));
    CHECK(!Soon({80.0f, 449, 0, false}));
    CHECK(StepOf({true, false, 0, 0}) == Step::Stage);
    CHECK(StepOf({false, false, 0, 0}) == Step::None);
}

void TheShoutWaitsForTheProtection()
{
    CHECK(StepOf({true, true, 0, 0}) == Step::Cover);
    CHECK(StepOf({true, true, 9800, 0}) == Step::Shout);
    CHECK(StepOf({false, false, 9800, 0}) == Step::Shout);
}

void AShortProtectionIsNotShoutedOn()
{
    CHECK(StepOf({true, true, 5999, 0}) == Step::None);
    CHECK(StepOf({true, true, 6000, 0}) == Step::Shout);
}

void TheSecondShoutFollowsTheFirst()
{
    CHECK(StepOf({true, true, 0, 4000}) == Step::Stage);
    CHECK(StepOf({true, true, 0, 1500}) == Step::Cover);
    CHECK(StepOf({true, true, 9900, 1400}) == Step::Cover);
    CHECK(StepOf({true, true, 8700, 200}) == Step::Shout);
}
}

int main()
{
    AHeavyPileIsDeadlyOnlyUnderTheLineAndUncovered();
    ALowTankMakesALighterPileDeadlyAnywhere();
    TheTaunterStagesBeforeThePileIsDeadly();
    TheShoutWaitsForTheProtection();
    AShortProtectionIsNotShoutedOn();
    TheSecondShoutFollowsTheFirst();
    std::printf("yogg_shout_turn_test: ok\n");
    return 0;
}
