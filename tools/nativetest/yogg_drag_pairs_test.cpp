/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronDragPairs.h"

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
using YoggSaronDragPairs::Dragger;
using YoggSaronDragPairs::NOBODY;
using YoggSaronDragPairs::Pair;
using YoggSaronDragPairs::Rank;

constexpr Dragger TANK{true, false, false, false};
constexpr Dragger HUNTER{false, true, true, false};
constexpr Dragger COOLING_HUNTER{false, false, true, false};
constexpr Dragger PALADIN{false, true, false, true};
constexpr Dragger DEATH_KNIGHT{false, true, false, false};
constexpr Dragger BARE{false, false, false, false};

void TheBestCoverRanksFirst()
{
    CHECK(Rank(TANK, true) < Rank(HUNTER, true));
    CHECK(Rank(HUNTER, true) < Rank(PALADIN, true));
    CHECK(Rank(PALADIN, true) < Rank(DEATH_KNIGHT, true));
    CHECK(Rank(DEATH_KNIGHT, true) < Rank(HUNTER, false));
    CHECK(Rank(HUNTER, false) < Rank(BARE, true));
    CHECK(Rank(BARE, true) == Rank(COOLING_HUNTER, true));
    CHECK(Rank(BARE, true) < Rank(COOLING_HUNTER, false));
}

void TheFullestMarkTakesTheBestCoveredDragger()
{
    std::vector<unsigned> const row{Rank(DEATH_KNIGHT, true), Rank(BARE, true), Rank(PALADIN, true)};
    CHECK((Pair({row, row, row}) == std::vector<std::size_t>{2, 0, 1}));
}

void AHunterTakesTheMarkItsShotReaches()
{
    std::vector<unsigned> const far{Rank(DEATH_KNIGHT, true), Rank(PALADIN, true), Rank(HUNTER, false)};
    std::vector<unsigned> const near{Rank(DEATH_KNIGHT, true), Rank(PALADIN, true), Rank(HUNTER, true)};
    CHECK((Pair({far, near, far}) == std::vector<std::size_t>{1, 2, 0}));
}

void TiesKeepTheOrder()
{
    std::vector<unsigned> const row{Rank(DEATH_KNIGHT, true), Rank(DEATH_KNIGHT, true)};
    CHECK((Pair({row, row}) == std::vector<std::size_t>{0, 1}));
}

void AMarkPastTheLastDraggerHasNobody()
{
    std::vector<unsigned> const row{Rank(BARE, true)};
    CHECK((Pair({row, row}) == std::vector<std::size_t>{0, NOBODY}));
    CHECK(Pair({}).empty());
}
}

int main()
{
    TheBestCoverRanksFirst();
    TheFullestMarkTakesTheBestCoveredDragger();
    AHunterTakesTheMarkItsShotReaches();
    TiesKeepTheOrder();
    AMarkPastTheLastDraggerHasNobody();
    std::puts("yogg_drag_pairs_test: ok");

    return 0;
}
