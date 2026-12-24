/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronSkullWalk.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <optional>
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
using YoggSaronSkullWalk::Best;
using YoggSaronSkullWalk::Gap;
using YoggSaronSkullWalk::PI;
using YoggSaronSkullWalk::Plan;
using YoggSaronSkullWalk::Point;
using YoggSaronSkullWalk::Samples;

std::vector<Point> const EAST = {{0.0f, 0.0f}, {40.0f, 0.0f}};

void SamplesFollowThePathAndStop()
{
    std::vector<Point> const samples = Samples({{0.0f, 0.0f}, {7.0f, 0.0f}, {7.0f, 40.0f}});
    CHECK(samples.size() == 9);
    CHECK(std::fabs(samples[4].x - 7.0f) < 0.01f && std::fabs(samples[4].y) < 0.01f);
    CHECK(std::fabs(samples.back().x - 7.0f) < 0.01f && std::fabs(samples.back().y - 7.0f) < 0.01f);
}

void ASkullAheadTurnsTheBodyAway()
{
    std::vector<Point> const skulls = {{20.0f, 2.0f}};
    std::optional<Plan> const plan = Best(skulls, EAST, 0.0f, std::nullopt);
    CHECK(plan);
    CHECK(plan->before == 9 && plan->seen == 0);
    CHECK(Gap(plan->heading, 0.0f) > PI / 2.0f - 0.01f);
}

void NoGainMeansNoTurn()
{
    CHECK(!Best({}, EAST, 0.0f, std::nullopt));
    CHECK(!Best({{-5.0f, 0.0f}}, EAST, 0.0f, std::nullopt));
    CHECK(!Best({{50.0f, 0.0f}}, EAST, 0.0f, std::nullopt));
}

void SkullsOnBothSidesLeaveTheFewest()
{
    std::vector<Point> const skulls = {{7.0f, 10.0f}, {7.0f, 12.0f}, {7.0f, -10.0f}};
    std::optional<Plan> const plan = Best(skulls, EAST, PI / 2.0f, std::nullopt);
    CHECK(plan);
    CHECK(plan->seen < plan->before);
    CHECK(std::sin(plan->heading) < 0.0f);
}

void TheTargetBreaksATie()
{
    std::vector<Point> const skulls = {{20.0f, 0.0f}};
    std::optional<Plan> const north = Best(skulls, EAST, 0.0f, PI / 2.0f);
    std::optional<Plan> const south = Best(skulls, EAST, 0.0f, -PI / 2.0f);
    CHECK(north && south);
    CHECK(std::sin(north->heading) > 0.0f);
    CHECK(std::sin(south->heading) < 0.0f);
}
}

int main()
{
    SamplesFollowThePathAndStop();
    ASkullAheadTurnsTheBodyAway();
    NoGainMeansNoTurn();
    SkullsOnBothSidesLeaveTheFewest();
    TheTargetBreaksATie();
    std::printf("yogg_skull_walk_test: ok\n");
    return 0;
}
