/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronBrainPace.h"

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
using YoggSaronBrainPace::DEFAULT_PCT_PER_MS;
using YoggSaronBrainPace::FinishDue;
using YoggSaronBrainPace::FinishMs;
using YoggSaronBrainPace::LustOnBrain;
using YoggSaronBrainPace::LustWorth;
using YoggSaronBrainPace::PctPerMs;

constexpr unsigned LEAD_MS = 5500;
constexpr unsigned FLOOR_MS = 8000;
constexpr float MEASURED = 0.0009f;

void TheDefaultStandsUntilThereIsAMeasure()
{
    CHECK(PctPerMs(0.0f, 0) == DEFAULT_PCT_PER_MS);
    CHECK(PctPerMs(2.0f, 2999) == DEFAULT_PCT_PER_MS);
    CHECK(PctPerMs(0.0f, 9000) == DEFAULT_PCT_PER_MS);
    CHECK(std::fabs(PctPerMs(18.0f, 20000) - 0.0009f) < 0.00001f);
}

void AWalkInIsNoMeasure()
{
    CHECK(PctPerMs(0.3f, 5000) == DEFAULT_PCT_PER_MS);
    CHECK(std::fabs(PctPerMs(2.0f, 5000) - 0.0004f) < 0.00001f);
    CHECK(!FinishDue(32.7f, PctPerMs(0.3f, 5000), 31000, LEAD_MS, FLOOR_MS));
    CHECK(FinishDue(32.7f, PctPerMs(0.3f, 5000), 10900, LEAD_MS, FLOOR_MS));
}

void NothingIsLeftAtTheGoal()
{
    CHECK(FinishMs(30.0f, MEASURED) == 0);
    CHECK(FinishMs(28.0f, MEASURED) == 0);
    CHECK(FinishMs(32.0f, 0.001f) >= 1990 && FinishMs(32.0f, 0.001f) <= 2010);
}

void ALateRaidNeverHolds()
{
    CHECK(FinishDue(36.0f, MEASURED, 9600, LEAD_MS, FLOOR_MS));
    CHECK(FinishDue(34.0f, MEASURED, 10000, LEAD_MS, FLOOR_MS));
}

void AnEarlyRaidHolds()
{
    CHECK(!FinishDue(36.0f, MEASURED, 14000, LEAD_MS, FLOOR_MS));
    CHECK(!FinishDue(32.0f, MEASURED, 10000, LEAD_MS, FLOOR_MS));
    CHECK(!FinishDue(31.0f, MEASURED, 30000, LEAD_MS, FLOOR_MS));
}

void TheOldLineIsTheLatestStart()
{
    CHECK(FinishDue(30.1f, 0.002f, 8000, LEAD_MS, FLOOR_MS));
    CHECK(!FinishDue(30.1f, 0.002f, 8001, LEAD_MS, FLOOR_MS));
}

void ASlowRaidStartsEarlier()
{
    CHECK(FinishDue(32.0f, 0.0005f, 10400, LEAD_MS, FLOOR_MS));
    CHECK(!FinishDue(32.0f, 0.001f, 10400, LEAD_MS, FLOOR_MS));
}

void HeroismGoesOnABrainThatIsBehind()
{
    CHECK(LustOnBrain(3, 53.1f, 0));
    CHECK(!LustOnBrain(3, 53.0f, 0));
    CHECK(!LustOnBrain(2, 75.0f, 0));
    CHECK(!LustOnBrain(4, 60.0f, 0));
    CHECK(!LustOnBrain(3, 60.0f, 1));
}

void ALateTripKeepsHeroism()
{
    CHECK(LustWorth(20500, LEAD_MS));
    CHECK(!LustWorth(20499, LEAD_MS));
    CHECK(!LustWorth(0, LEAD_MS));
}
}

int main()
{
    TheDefaultStandsUntilThereIsAMeasure();
    AWalkInIsNoMeasure();
    NothingIsLeftAtTheGoal();
    ALateRaidNeverHolds();
    AnEarlyRaidHolds();
    TheOldLineIsTheLatestStart();
    ASlowRaidStartsEarlier();
    HeroismGoesOnABrainThatIsBehind();
    ALateTripKeepsHeroism();
    std::puts("yogg_brain_pace_test: ok");
    return 0;
}
