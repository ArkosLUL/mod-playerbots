/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronArmyTurn.h"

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
using YoggSaronArmyTurn::ArmyUp;
using YoggSaronArmyTurn::Due;
using YoggSaronArmyTurn::Moment;
using YoggSaronArmyTurn::Open;

Moment Deadly(float yoggPct)
{
    Moment moment;
    moment.yoggPct = yoggPct;
    moment.deadly = true;
    return moment;
}

void AnArmyIsForADeadlyPileUnderTheLine()
{
    CHECK(Due(Deadly(9.9f)));
    CHECK(!Due(Deadly(10.0f)));

    Moment calm = Deadly(5.0f);
    calm.deadly = false;
    CHECK(!Due(calm));
    CHECK(Open(calm));
}

void AnAreaTauntAndABeaconGoFirst()
{
    Moment moment = Deadly(5.0f);
    moment.areaTaunt = true;
    CHECK(!Open(moment));

    moment = Deadly(5.0f);
    moment.markWindow = true;
    CHECK(!Open(moment));
}

void OneArmyAtATime()
{
    Moment moment = Deadly(5.0f);
    moment.channelling = true;
    CHECK(ArmyUp(moment));
    CHECK(!Due(moment));

    moment = Deadly(5.0f);
    moment.ghouls = 3;
    CHECK(!Due(moment));
    moment.ghouls = 2;
    CHECK(Due(moment));
}
}

int main()
{
    AnArmyIsForADeadlyPileUnderTheLine();
    AnAreaTauntAndABeaconGoFirst();
    OneArmyAtATime();
    return 0;
}
