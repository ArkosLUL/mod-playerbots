/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronThreatGate.h"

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
using YoggSaronThreatGate::Allows;

void ATauntAloneIsNoLead()
{
    CHECK(!Allows(0.0f, 0.0f, false, false));
    CHECK(!Allows(0.0f, 500.0f, false, false));
    CHECK(!Allows(0.0f, 15000.0f, false, false));
}

void FarFromTheTakeoverTheSharesDecide()
{
    CHECK(Allows(70000.0f, 100000.0f, false, false));
    CHECK(!Allows(85000.0f, 100000.0f, false, false));
    CHECK(Allows(85000.0f, 100000.0f, true, false));
    CHECK(!Allows(96000.0f, 100000.0f, true, false));
}

void NoBotStaysWithinOneLandingOfTheTakeover()
{
    CHECK(Allows(10000.0f, 30000.0f, true, false));
    CHECK(!Allows(20000.0f, 30000.0f, true, false));
}

void InTheGuardiansReachTheTakeoverComesSooner()
{
    CHECK(Allows(0.0f, 17000.0f, false, false));
    CHECK(!Allows(0.0f, 17000.0f, false, true));
    CHECK(Allows(0.0f, 19000.0f, false, true));
}
}

int main()
{
    ATauntAloneIsNoLead();
    FarFromTheTakeoverTheSharesDecide();
    NoBotStaysWithinOneLandingOfTheTakeover();
    InTheGuardiansReachTheTakeoverComesSooner();
    std::printf("yogg_threat_gate_test: ok\n");
    return 0;
}
