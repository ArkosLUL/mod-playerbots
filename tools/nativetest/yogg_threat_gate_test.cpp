/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronThreatGate.h"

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
using YoggSaronThreatGate::Margin;
using YoggSaronThreatGate::MayHit;
using YoggSaronThreatGate::Thin;

void AGuardianOnlyTauntedIsLeftToItsTank()
{
    CHECK(!MayHit(0.0f, 0.0f, false));
    CHECK(!MayHit(0.0f, 3000.0f, false));
    CHECK(!MayHit(0.0f, 13600.0f, true));
    CHECK(MayHit(0.0f, 13700.0f, false));
    CHECK(!MayHit(8000.0f, 20000.0f, true));
    CHECK(MayHit(6900.0f, 20000.0f, false));
}

void AHeldGuardianTakesTheRaidUpToItsShare()
{
    CHECK(MayHit(79000.0f, 100000.0f, false));
    CHECK(!MayHit(81000.0f, 100000.0f, false));
    CHECK(MayHit(94000.0f, 100000.0f, true));
    CHECK(!MayHit(96000.0f, 100000.0f, true));
}

void ASettledGuardianIsOpenToTheWholeRaid()
{
    for (float tank = 0.0f; tank <= 60000.0f; tank += 100.0f)
        CHECK(Thin(Margin(tank, 0.0f)) || MayHit(0.0f, tank, false));
}

void TheTankStaysOnAThinGuardianUntilItSettles()
{
    CHECK(Thin(Margin(3000.0f, 2900.0f)));
    CHECK(Thin(Margin(18000.0f, 0.0f)));
    CHECK(!Thin(Margin(18300.0f, 0.0f)));
    CHECK(Thin(Margin(100000.0f, 95000.0f)));
    CHECK(!Thin(Margin(100000.0f, 80000.0f)));
}
}

int main()
{
    AGuardianOnlyTauntedIsLeftToItsTank();
    AHeldGuardianTakesTheRaidUpToItsShare();
    ASettledGuardianIsOpenToTheWholeRaid();
    TheTankStaysOnAThinGuardianUntilItSettles();
    return 0;
}
