/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrSoakPlanner.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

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
using namespace TwinValkyrSoakPlanner;

constexpr float ORB_SPEED = 7.0f;
constexpr float RUN_SPEED = 8.4f;

bool Near(Point a, Point b) { return Distance(a, b) < 0.01f; }

Field StackAtOrigin()
{
    Field field;
    field.stack = {0.0f, 0.0f};
    return field;
}

void AnOrbHeadingAtTheStackGoesToTheSoakerFirstOnTheRing()
{
    Field field = StackAtOrigin();
    field.orbs.push_back({1, {40.0f, 0.0f}, {-40.0f, 0.0f}, ORB_SPEED});
    field.soakers.push_back({10, {0.0f, 12.0f}, RUN_SPEED});
    field.soakers.push_back({11, {10.0f, 6.0f}, RUN_SPEED});
    std::vector<Job> const jobs = Plan(field);
    CHECK(jobs.size() == 1);
    CHECK(jobs[0].soaker == 11 && jobs[0].orb == 1);
    CHECK(Near(jobs[0].spot, {TWIN_SOAK_RING, 0.0f}));
}

void AnOrbPassingWideIsLeftAlone()
{
    Field field = StackAtOrigin();
    field.orbs.push_back({1, {40.0f, TWIN_SOAK_THREAT + 1.0f}, {-40.0f, TWIN_SOAK_THREAT + 1.0f}, ORB_SPEED});
    field.soakers.push_back({10, {12.0f, 0.0f}, RUN_SPEED});
    CHECK(Plan(field).empty());
}

void ANearMissIsStillCaught()
{
    Field field = StackAtOrigin();
    field.orbs.push_back({1, {40.0f, 6.0f}, {-40.0f, 6.0f}, ORB_SPEED});
    field.soakers.push_back({10, {12.0f, 6.0f}, RUN_SPEED});
    std::vector<Job> const jobs = Plan(field);
    CHECK(jobs.size() == 1);
    CHECK(std::fabs(Distance(jobs[0].spot, field.stack) - TWIN_SOAK_RING) < 0.01f);
}

void ARestingOrbOrOneAlreadyInsideIsNoJob()
{
    Field field = StackAtOrigin();
    field.orbs.push_back({1, {40.0f, 0.0f}, {-40.0f, 0.0f}, 0.0f});
    field.orbs.push_back({2, {5.0f, 0.0f}, {-40.0f, 0.0f}, ORB_SPEED});
    field.soakers.push_back({10, {12.0f, 0.0f}, RUN_SPEED});
    CHECK(Plan(field).empty());
}

void ALateSoakerFallsBackToTheLastCatch()
{
    Field field = StackAtOrigin();
    field.orbs.push_back({1, {19.0f, 0.0f}, {-40.0f, 0.0f}, ORB_SPEED});
    field.soakers.push_back({10, {TWIN_SOAK_LAST, 8.0f}, RUN_SPEED});
    std::vector<Job> const jobs = Plan(field);
    CHECK(jobs.size() == 1);
    CHECK(Near(jobs[0].spot, {TWIN_SOAK_LAST, 0.0f}));
}

void NobodyInTimeMeansNoJob()
{
    Field field = StackAtOrigin();
    field.orbs.push_back({1, {14.0f, 0.0f}, {-40.0f, 0.0f}, ORB_SPEED});
    field.soakers.push_back({10, {-12.0f, 0.0f}, RUN_SPEED});
    CHECK(Plan(field).empty());
}

void ABlockerMovesTheCatchInward()
{
    Field field = StackAtOrigin();
    field.orbs.push_back({1, {40.0f, 0.0f}, {-40.0f, 0.0f}, ORB_SPEED});
    field.soakers.push_back({10, {11.0f, 3.0f}, RUN_SPEED});
    field.blockers.push_back({20.5f, 0.0f});
    std::vector<Job> const jobs = Plan(field);
    CHECK(jobs.size() == 1);
    CHECK(Near(jobs[0].spot, {TWIN_SOAK_LAST, 0.0f}));

    field.blockers.push_back({9.0f, 4.0f});
    CHECK(Plan(field).empty());
}

void TheStackItselfNeverBlocksItsOwnCatch()
{
    Field field = StackAtOrigin();
    field.orbs.push_back({1, {40.0f, 0.0f}, {-40.0f, 0.0f}, ORB_SPEED});
    field.soakers.push_back({10, {TWIN_SOAK_RING, 2.0f}, RUN_SPEED});
    field.blockers.push_back({1.0f, 0.0f});
    field.blockers.push_back({0.0f, -1.0f});
    std::vector<Job> const jobs = Plan(field);
    CHECK(jobs.size() == 1);
    CHECK(Near(jobs[0].spot, {TWIN_SOAK_RING, 0.0f}));
}

void AHeldSoakerOnItsSpotKeepsTheJob()
{
    Field field = StackAtOrigin();
    field.orbs.push_back({1, {14.0f, 0.0f}, {-40.0f, 0.0f}, ORB_SPEED});
    field.soakers.push_back({10, {TWIN_SOAK_RING, 0.5f}, RUN_SPEED});
    field.soakers.push_back({11, {TWIN_SOAK_RING, -0.2f}, RUN_SPEED});
    field.held.push_back({10, 1, {TWIN_SOAK_RING, 0.0f}});
    std::vector<Job> const jobs = Plan(field);
    CHECK(jobs.size() == 1);
    CHECK(jobs[0].soaker == 10);
}

void AWallOrbPastTheTankIsCaughtFartherOut()
{
    Field field = StackAtOrigin();
    field.orbs.push_back({1, {-40.0f, 0.0f}, {40.0f, 0.0f}, ORB_SPEED});
    field.soakers.push_back({10, {-20.0f, -4.0f}, RUN_SPEED});
    field.blockers.push_back({-13.0f, 2.5f});
    CHECK(Plan(field).empty());

    field.wall = {-1.0f, 0.0f};
    std::vector<Job> const jobs = Plan(field);
    CHECK(jobs.size() == 1);
    CHECK(Near(jobs[0].spot, {-22.0f, 0.0f}));
}

void AnInwardOrbGetsNoOuterCatch()
{
    Field field = StackAtOrigin();
    field.wall = {-1.0f, 0.0f};
    field.orbs.push_back({1, {40.0f, 0.0f}, {-40.0f, 0.0f}, ORB_SPEED});
    field.soakers.push_back({10, {22.0f, -4.0f}, RUN_SPEED});
    field.blockers.push_back({13.0f, 2.5f});
    CHECK(Plan(field).empty());
}

void TwoOrbsTwoSoakersTheUrgentOneFirst()
{
    Field field = StackAtOrigin();
    field.orbs.push_back({1, {40.0f, 0.0f}, {-40.0f, 0.0f}, ORB_SPEED});
    field.orbs.push_back({2, {0.0f, 20.0f}, {0.0f, -40.0f}, ORB_SPEED});
    field.soakers.push_back({10, {8.0f, 8.0f}, RUN_SPEED});
    field.soakers.push_back({11, {12.0f, -2.0f}, RUN_SPEED});
    std::vector<Job> const jobs = Plan(field);
    CHECK(jobs.size() == 2);
    CHECK(jobs[0].orb == 2 && jobs[0].soaker == 10);
    CHECK(jobs[1].orb == 1 && jobs[1].soaker == 11);
}
}

int main()
{
    AnOrbHeadingAtTheStackGoesToTheSoakerFirstOnTheRing();
    AnOrbPassingWideIsLeftAlone();
    ANearMissIsStillCaught();
    ARestingOrbOrOneAlreadyInsideIsNoJob();
    ALateSoakerFallsBackToTheLastCatch();
    NobodyInTimeMeansNoJob();
    ABlockerMovesTheCatchInward();
    TheStackItselfNeverBlocksItsOwnCatch();
    AHeldSoakerOnItsSpotKeepsTheJob();
    TwoOrbsTwoSoakersTheUrgentOneFirst();
    AWallOrbPastTheTankIsCaughtFartherOut();
    AnInwardOrbGetsNoOuterCatch();
    std::printf("twin_valkyr_soak_test: ok\n");
    return 0;
}
