/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronPortalRun.h"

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
using YoggSaronPortalRun::Distance;
using YoggSaronPortalRun::NO_SPOT;
using YoggSaronPortalRun::Outruns;
using YoggSaronPortalRun::Point;
using YoggSaronPortalRun::Relieve;

void NoRayNeverBlocks()
{
    CHECK(Outruns({0.0f, 0.0f}, {40.0f, 0.0f}, 7.0f, {}));
    CHECK(!Outruns({0.0f, 0.0f}, {1.0f, 0.0f}, 0.0f, {}));
}

void AShortRunGoesPastARayTheLongOneDoesNot()
{
    std::vector<Point> const ray = {{4.0f, 12.0f}};
    CHECK(Outruns({0.0f, 0.0f}, {4.0f, 0.0f}, 7.0f, ray));
    CHECK(!Outruns({0.0f, 0.0f}, {20.0f, 0.0f}, 7.0f, ray));
}

void StandingOnThePortalNeedsOnlyTheRayOffIt()
{
    CHECK(Outruns({0.0f, 0.0f}, {0.0f, 0.0f}, 7.0f, {{5.0f, 0.0f}}));
    CHECK(!Outruns({0.0f, 0.0f}, {0.0f, 0.0f}, 7.0f, {{4.0f, 0.0f}}));
}

void ARayBehindTheRunnerStillCounts()
{
    CHECK(!Outruns({0.0f, 0.0f}, {14.0f, 0.0f}, 7.0f, {{-4.0f, 0.0f}}));
    CHECK(Outruns({0.0f, 0.0f}, {14.0f, 0.0f}, 7.0f, {{-5.0f, 0.0f}}));
}

void ACrossedPairIsSwapped()
{
    std::vector<Point> const walkers = {{0.0f, 0.0f}, {30.0f, 0.0f}};
    std::vector<Point> const spots = {{29.0f, 0.0f}, {1.0f, 0.0f}};
    std::vector<int> taken = {0, 1};
    Relieve(walkers, {false, false}, spots, taken);
    CHECK(taken[0] == 1 && taken[1] == 0);
}

void TheLongestWalkIsShortenedEvenWhenTheSumIsNot()
{
    std::vector<Point> const walkers = {{0.0f, 0.0f}, {10.0f, 0.0f}};
    std::vector<Point> const spots = {{10.0f, 0.0f}, {20.0f, 0.0f}};
    std::vector<int> taken = {1, 0};
    Relieve(walkers, {false, false}, spots, taken);
    CHECK(taken[0] == 0 && taken[1] == 1);
}

void AHolderKeepsItsSpot()
{
    std::vector<Point> const walkers = {{0.0f, 0.0f}, {30.0f, 0.0f}};
    std::vector<Point> const spots = {{0.5f, 0.0f}, {-30.0f, 0.0f}};
    std::vector<int> taken = {0, 1};
    Relieve(walkers, {true, false}, spots, taken);
    CHECK(taken[0] == 0 && taken[1] == 1);
}

void AFreeSpotNearerIsTaken()
{
    std::vector<Point> const walkers = {{0.0f, 0.0f}};
    std::vector<Point> const spots = {{30.0f, 0.0f}, {5.0f, 0.0f}};
    std::vector<int> taken = {0};
    Relieve(walkers, {false}, spots, taken);
    CHECK(taken[0] == 1);
}

void AWalkerWithoutASpotIsLeftAlone()
{
    std::vector<Point> const walkers = {{0.0f, 0.0f}, {3.0f, 0.0f}};
    std::vector<Point> const spots = {{1.0f, 0.0f}};
    std::vector<int> taken = {NO_SPOT, 0};
    Relieve(walkers, {false, false}, spots, taken);
    CHECK(taken[0] == NO_SPOT && taken[1] == 0);
}

void NoWalkGetsLongerThanTheLongestWas()
{
    std::vector<Point> walkers;
    std::vector<Point> spots;
    std::vector<int> taken;
    for (int i = 0; i < 10; ++i)
    {
        walkers.push_back({static_cast<float>((i * 37) % 50), static_cast<float>((i * 23) % 40)});
        spots.push_back({static_cast<float>((i * 29) % 50), static_cast<float>((i * 11) % 40)});
        taken.push_back(i);
    }

    float before = 0.0f;
    for (int i = 0; i < 10; ++i)
        before = std::max(before, Distance(walkers[i], spots[taken[i]]));

    Relieve(walkers, std::vector<bool>(10, false), spots, taken);

    std::vector<bool> seen(10, false);
    for (int i = 0; i < 10; ++i)
    {
        CHECK(taken[i] >= 0 && taken[i] < 10 && !seen[taken[i]]);
        seen[taken[i]] = true;
        CHECK(Distance(walkers[i], spots[taken[i]]) <= before);
    }
}
}

int main()
{
    NoRayNeverBlocks();
    AShortRunGoesPastARayTheLongOneDoesNot();
    StandingOnThePortalNeedsOnlyTheRayOffIt();
    ARayBehindTheRunnerStillCounts();
    ACrossedPairIsSwapped();
    TheLongestWalkIsShortenedEvenWhenTheSumIsNot();
    AHolderKeepsItsSpot();
    AFreeSpotNearerIsTaken();
    AWalkerWithoutASpotIsLeftAlone();
    NoWalkGetsLongerThanTheLongestWas();
    std::puts("yogg_portal_run_test: ok");
    return 0;
}
