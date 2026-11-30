/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakSendPlanner.h"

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
using AnubarakSendPlanner::Candidates;
using AnubarakSendPlanner::Dist;
using AnubarakSendPlanner::LIMITS;
using AnubarakSendPlanner::MEET_CLEAR;
using AnubarakSendPlanner::MEET_RADIUS;
using AnubarakSendPlanner::Need;
using AnubarakSendPlanner::PickHolds;
using AnubarakSendPlanner::PickMeet;
using AnubarakSendPlanner::Point;
using AnubarakSendPlanner::Shooters;
using AnubarakSendPlanner::World;

void APairIsHeldUntilMoreComes()
{
    CHECK(Need(2, 2, 0, 0, true) == 0);
    CHECK(Need(1, 1, 1, 0, true) == 0);
    CHECK(Need(2, 2, 1, 0, true) == 1);
    CHECK(Need(2, 2, 0, 2, true) == 2);
    CHECK(Need(1, 1, 0, 2, true) == 1);
    CHECK(Need(4, 4, 0, 0, true) == 2);
    CHECK(Need(4, 1, 0, 0, true) == 1);
    CHECK(Need(2, 2, 0, 0, false) == 2);
    CHECK(Need(0, 0, 2, 2, true) == 0);
}

void ShootersDropOutOverTheLastShots()
{
    float const health = 753000.0f;
    CHECK(Shooters(20.0f, health) == 14);
    CHECK(Shooters(6.0f, health) == 5);
    CHECK(Shooters(1.0f, health) == 1);
    CHECK(Shooters(0.0f, health) == 1);
}

World Window97()
{
    World world;
    world.patch[0] = {780.0f, 149.0f};
    world.patch[1] = {765.0f, 114.0f};
    world.patches = {world.patch[0], world.patch[1], {710.0f, 138.0f}};
    world.bosses = {{773.0f, 131.0f}};
    world.from[0] = {777.0f, 142.0f};
    world.from[1] = {768.0f, 120.0f};
    world.healers = {{797.0f, 133.0f}, {794.0f, 124.0f}, {794.0f, 127.0f}, {798.0f, 127.0f}, {800.0f, 136.0f}};
    world.raid = world.healers;
    for (Point const& point :
         {Point{791.0f, 133.0f}, Point{793.0f, 134.0f}, Point{791.0f, 122.0f}, Point{790.0f, 137.0f}})
        world.raid.push_back(point);

    world.centre = {745.0f, 135.0f};
    return world;
}

void HoldsStandOffEveryPatch()
{
    World const world = Window97();
    Point holds[2];
    CHECK(PickHolds(world, [](Point) { return true; }, holds));
    for (Point const& hold : holds)
    {
        for (Point const& patch : world.patches)
            CHECK(Dist(hold, patch) >= 16.0f - 0.01f);

        CHECK(Dist(hold, world.bosses[0]) >= 19.0f - 0.01f);
        for (Point const& healer : world.healers)
            CHECK(Dist(hold, healer) <= 34.0f + 0.01f);
    }

    CHECK(Dist(holds[0], holds[1]) >= 24.0f - 0.01f);
    for (int side = 0; side < 2; ++side)
        for (Point const& member : world.raid)
            CHECK(Dist(holds[side], member) >= 4.0f);

    CHECK(Dist(holds[0], world.from[0]) <= 24.0f);
    CHECK(Dist(holds[1], world.from[1]) <= 24.0f);
}

void ARefusedFloorTakesTheNextHold()
{
    World const world = Window97();
    Point first[2];
    CHECK(PickHolds(world, [](Point) { return true; }, first));
    Point second[2];
    Point const refused = first[0];
    CHECK(PickHolds(world, [refused](Point at) { return Dist(at, refused) > 0.1f; }, second));
    CHECK(Dist(second[0], refused) > 0.1f);
    CHECK(!PickHolds(world, [](Point) { return false; }, second));
}

void PatchesOnEverySideLeaveNoHold()
{
    World world = Window97();
    world.patches.clear();
    for (float x = 700.0f; x <= 830.0f; x += 10.0f)
        for (float y = 70.0f; y <= 200.0f; y += 10.0f)
            world.patches.push_back({x, y});

    Point holds[2];
    CHECK(!PickHolds(world, [](Point) { return true; }, holds));
    CHECK(Candidates(world, 0, LIMITS[0]).empty());
}

void TheMeetKeepsTheRimUnlessTheLeadCutsThePatch()
{
    World world;
    world.patch[0] = {763.0f, 117.0f};
    world.patches = {world.patch[0]};
    world.from[0] = {763.0f, 124.0f};
    Point meet;
    CHECK(PickMeet(world, 0, {763.0f, 137.0f}, [](Point) { return true; }, meet));
    CHECK(Dist(meet, {763.0f, 126.0f}) < 0.01f);

    for (Point const hold : {Point{783.0f, 117.0f}, Point{763.0f, 101.0f}, Point{748.0f, 105.0f}})
    {
        CHECK(PickMeet(world, 0, hold, [](Point) { return true; }, meet));
        CHECK(std::abs(Dist(meet, world.patch[0]) - MEET_RADIUS) < 0.01f);
        CHECK(AnubarakPursuit::SegmentDist(meet, hold, world.patch[0]) >= MEET_CLEAR);
    }

    CHECK(PickMeet(world, 0, {783.0f, 117.0f}, [](Point) { return true; }, meet));
    CHECK(Dist(meet, world.from[0]) <= 5.0f);
}

void TheMeetAvoidsAnotherPatchAndTheWall()
{
    World world;
    world.patch[0] = {763.0f, 117.0f};
    world.patches = {world.patch[0], {772.0f, 131.0f}};
    world.from[0] = {763.0f, 124.0f};
    Point const hold = {783.0f, 117.0f};
    Point meet;
    CHECK(PickMeet(world, 0, hold, [](Point) { return true; }, meet));
    for (Point const& patch : world.patches)
        CHECK(AnubarakPursuit::SegmentDist(meet, hold, patch) >= MEET_CLEAR);

    Point const first = meet;
    CHECK(PickMeet(world, 0, hold, [first](Point at) { return Dist(at, first) > 0.1f; }, meet));
    CHECK(Dist(meet, first) > 0.1f);
    CHECK(!PickMeet(world, 0, hold, [](Point) { return false; }, meet));

    world.patches.push_back({775.0f, 117.0f});
    CHECK(!PickMeet(world, 0, hold, [](Point) { return true; }, meet));
}
}  // namespace

int main()
{
    APairIsHeldUntilMoreComes();
    ShootersDropOutOverTheLastShots();
    HoldsStandOffEveryPatch();
    ARefusedFloorTakesTheNextHold();
    PatchesOnEverySideLeaveNoHold();
    TheMeetKeepsTheRimUnlessTheLeadCutsThePatch();
    TheMeetAvoidsAnotherPatchAndTheWall();
    std::printf("anubarak_send_test: ok\n");
    return 0;
}
