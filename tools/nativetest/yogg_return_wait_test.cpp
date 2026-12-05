/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronReturnWait.h"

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
using YoggSaronReturnWait::Clock;
using YoggSaronReturnWait::Open;
using YoggSaronReturnWait::WaitOver;
using YoggSaronReturnWait::Way;
using YoggSaronReturnWait::WayOf;

void AnUnheldReturnClosesEightSecondsAfterTheRelease()
{
    CHECK(Open(Clock{0, false, 0}));
    CHECK(Open(Clock{8000, false, 0}));
    CHECK(!Open(Clock{8001, false, 0}));
    CHECK(!WaitOver(Clock{20000, false, 0}));
}

void AHeldReturnStaysOpenThroughItsWaitAndAReturnAfter()
{
    CHECK(Open(Clock{9000, true, 8000}));
    CHECK(Open(Clock{17000, true, 16000}));
    CHECK(!Open(Clock{17001, true, 16001}));
}

void TheWaitEndsAfterEightSeconds()
{
    CHECK(!WaitOver(Clock{8500, true, 7999}));
    CHECK(WaitOver(Clock{8500, true, 8000}));
}

void ASpareTauntLetsAnyTankReturn()
{
    CHECK(WayOf(true, false, false) == Way::Any);
    CHECK(WayOf(true, true, false) == Way::Any);
}

void WithoutOneOnlyAPaladinKeepingHandOfReckoningReturns()
{
    CHECK(WayOf(false, true, false) == Way::Defense);
    CHECK(WayOf(false, false, false) == Way::Hold);
}

void AnOverWaitReturnsWithWhatever()
{
    CHECK(WayOf(false, false, true) == Way::Any);
}
}

int main()
{
    AnUnheldReturnClosesEightSecondsAfterTheRelease();
    AHeldReturnStaysOpenThroughItsWaitAndAReturnAfter();
    TheWaitEndsAfterEightSeconds();
    ASpareTauntLetsAnyTankReturn();
    WithoutOneOnlyAPaladinKeepingHandOfReckoningReturns();
    AnOverWaitReturnsWithWhatever();
    std::printf("yogg_return_wait_test: ok\n");
    return 0;
}
