/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionPlan.h"

#include <algorithm>
#include <cmath>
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
using namespace RsHalionPlan;

constexpr RaidSize TEN{false, false};
constexpr RaidSize TEN_HEROIC{false, true};
constexpr RaidSize BIG{true, false};
constexpr RaidSize BIG_HEROIC{true, true};
constexpr Point PIVOT{3153.75f, 533.188f};
constexpr Point DRAGON{3156.0f, 533.811f};
constexpr float RATE = -0.143f;

std::vector<Member> Raid(int tanks, int healers, int damage)
{
    std::vector<Member> raid;
    for (int i = 0; i < tanks; ++i)
        raid.push_back({Kind::Tank, static_cast<uint32_t>(i)});

    for (int i = 0; i < healers; ++i)
        raid.push_back({Kind::Healer, static_cast<uint32_t>(i)});

    for (int i = 0; i < damage; ++i)
        raid.push_back({Kind::Damage, static_cast<uint32_t>(i), i < 2 ? 100u + static_cast<uint32_t>(i) : 0u});

    return raid;
}

int Count(std::vector<Duty> const& dealt, Duty duty)
{
    return static_cast<int>(std::count(dealt.begin(), dealt.end(), duty));
}

void Expect(std::vector<Duty> const& dealt, int ember, int healersOut, int healersIn, int damageOut, int damageIn)
{
    CHECK(Count(dealt, Duty::PhysicalTank) == 1);
    CHECK(Count(dealt, Duty::TwilightTank) == 1);
    CHECK(Count(dealt, Duty::EmberTank) == ember);
    CHECK(Count(dealt, Duty::OutsideHealer) == healersOut);
    CHECK(Count(dealt, Duty::InsideHealer) == healersIn);
    CHECK(Count(dealt, Duty::OutsideDamage) == damageOut);
    CHECK(Count(dealt, Duty::InsideDamage) == damageIn);
    CHECK(Count(dealt, Duty::None) == 0);
}

void TheSplitIsTheTables()
{
    Expect(Split(Raid(2, 2, 6), TEN), 0, 1, 1, 3, 3);
    Expect(Split(Raid(2, 3, 5), TEN_HEROIC), 0, 1, 2, 3, 2);
    Expect(Split(Raid(2, 5, 18), BIG), 0, 2, 3, 9, 9);
    Expect(Split(Raid(3, 5, 17), BIG_HEROIC), 1, 2, 3, 11, 6);
}

void AThinRaidStillFillsBothRealms()
{
    std::vector<Duty> const twoTanks = Split(Raid(2, 5, 18), BIG_HEROIC);
    CHECK(Count(twoTanks, Duty::EmberTank) == 1);
    CHECK(twoTanks[8] == Duty::EmberTank);

    std::vector<Duty> const twoHealers = Split(Raid(2, 2, 6), TEN_HEROIC);
    CHECK(Count(twoHealers, Duty::OutsideHealer) == 1);
    CHECK(Count(twoHealers, Duty::InsideHealer) == 1);

    std::vector<Duty> const oneHealer = Split(Raid(2, 1, 7), TEN);
    CHECK(Count(oneHealer, Duty::InsideHealer) == 1);
    CHECK(Split({}, TEN).empty());
}

void PeopleStayWhereTheyStand()
{
    std::vector<Member> raid = Raid(2, 5, 18);
    raid[0].held = Duty::TwilightTank;
    raid[6].fixed = Fixed::Outside;
    raid[24].fixed = Fixed::Inside;
    std::vector<Duty> const dealt = Split(raid, BIG);
    CHECK(dealt[0] == Duty::TwilightTank);
    CHECK(dealt[1] == Duty::PhysicalTank);
    CHECK(dealt[6] == Duty::OutsideHealer);
    CHECK(Count(dealt, Duty::OutsideHealer) == 2);
    CHECK(dealt[24] == Duty::InsideDamage);
    CHECK(Count(dealt, Duty::InsideDamage) == 9);
}

void EachRealmGetsAHeroism()
{
    std::vector<Member> raid = Raid(2, 5, 18);
    raid[7].lust = true;
    raid[8].lust = true;
    std::vector<Duty> const dealt = Split(raid, BIG);
    CHECK(IsInsideDuty(dealt[7]) != IsInsideDuty(dealt[8]));
    CHECK(Count(dealt, Duty::InsideDamage) == 9);
}

Cutter Beams(float bearing, uint32_t arms) { return {PIVOT, bearing, RATE, arms}; }

void TheGapsMeasureYardsToTheLine()
{
    Cutter const cutter = Beams(0.0f, 4);
    Point const middle = Polar(PIVOT, -QUARTER / 2.0f, 16.0f);
    CHECK(std::fabs(BeamGap(cutter, middle, 0.0f) - 16.0f * std::sin(QUARTER / 2.0f)) < 0.01f);
    CHECK(BeamGap(cutter, Polar(PIVOT, 0.0f, 20.0f), 0.0f) < 0.01f);

    Point const ahead = Polar(PIVOT, -10.0f * DEG, 20.0f);
    CHECK(BehindGap(cutter, ahead, 0.0f) < AheadGap(cutter, ahead, 0.0f));
    CHECK(BehindGap(cutter, ahead, 0.5f) < BehindGap(cutter, ahead, 0.0f));
}

void AStandingRaidIsCaughtAndAWaitingOneIsNot()
{
    Cutter const cutter = Beams(0.0f, 4);
    Volley const now{0.0f, 9.0f};
    Volley const later{20.0f, 29.0f};
    Point const spot = Polar(PIVOT, -20.0f * DEG, 20.0f);
    CHECK(WalkMeetsBeam(cutter, now, spot, spot, 7.0f, 3.5f, 9.0f));
    CHECK(!WalkMeetsBeam(cutter, later, spot, spot, 7.0f, 3.5f, 9.0f));
}

float WorstTankGap(uint32_t arms, float bearing, float start)
{
    constexpr float STEP = 0.1f;
    constexpr float OUT = 16.0f;
    constexpr float SPEED = 7.0f;
    Volley volley{start, start + 9.0f};
    Cutter cutter = Beams(bearing, arms);
    Point tank = Polar(DRAGON, PI, OUT);
    float worst = 100.0f;
    while (volley.endsIn > 0.0f)
    {
        TankWalk const walk = FollowGap(cutter, volley, DRAGON, tank, OUT, 4.0f, 0.3f);
        if (walk.moves)
        {
            Point const to = Polar(DRAGON, walk.bearing, OUT);
            float const far = Distance(tank, to);
            tank = far <= SPEED * STEP ? to : Polar(tank, Bearing(tank, to), SPEED * STEP);
        }

        cutter.bearing += RATE * STEP;
        volley.startsIn -= STEP;
        volley.endsIn -= STEP;
        if (Fires(volley, 0.0f))
            worst = std::min(worst, BeamGap(cutter, tank, 0.0f));
    }

    return worst;
}

void TheTankIsNeverHit()
{
    for (uint32_t const arms : {2u, 4u})
        for (int step = 0; step < 72; ++step)
            CHECK(WorstTankGap(arms, static_cast<float>(step) * 5.0f * DEG, 6.0f) > 4.0f);
}

void TheMeteorStepsAreTheTables()
{
    Point const tank{3141.05f, 532.55f};
    Point const east{3161.8f, 519.4f};
    Point const west{3161.8f, 547.1f};
    Arms const level{tank, 0.0f};
    for (Point const& ball : {east, west})
    {
        Point const first = TankStep(level, DRAGON, ball, tank, 14.0f);
        CHECK(std::fabs(Distance(first, tank) - 14.0f) < 0.1f);
        CHECK(Distance(first, DRAGON) >= 7.0f && Distance(first, DRAGON) <= 20.0f);
        CHECK(ArmOffset(level, first) >= 5.5f);
        CHECK((first.y > tank.y) == (ball.y < tank.y));

        Point const second = TankStep(level, DRAGON, ball, first, 7.0f);
        CHECK(std::fabs(Distance(second, tank) - 7.0f) < 0.1f);
        CHECK((second.y > tank.y) == (ball.y < tank.y));
    }
}

void TheBallKeepsOffTheArms()
{
    BallPlace const ball{{3161.8f, 547.1f}, DRAGON, 6.0f, 20.0f};
    Arms const arms{{3161.8f, 519.4f}, QUARTER / 2.0f};
    int near = 0;
    for (uint32_t i = 0; i < 22; ++i)
    {
        Point const slot = BallSlot(ball, i, 22, i % 2 == 0, 5.0f, {}, &arms, 3.5f);
        CHECK(Distance(slot, ball.centre) <= 5.01f);
        CHECK(Distance(slot, DRAGON) <= 20.01f);
        near += ArmOffset(arms, slot) < 3.0f ? 1 : 0;
    }

    CHECK(near == 0);
}

void ShootersStayInRangeAndOutOfTheFire()
{
    Point const from = Polar(DRAGON, PI + QUARTER, 28.0f);
    Point const calm = ShooterSlot(DRAGON, PI, 1.0f, from, {}, nullptr, 3.5f);
    CHECK(Distance(calm, from) < 4.0f);

    std::vector<Circle> const mark{{calm, 13.5f}};
    Point const moved = ShooterSlot(DRAGON, PI, 1.0f, calm, mark, nullptr, 3.5f);
    CHECK(Clear(moved, mark));
    for (Point const& slot : {calm, moved})
    {
        float const out = Distance(slot, DRAGON);
        float const off = OffAngle(Bearing(DRAGON, slot), PI);
        CHECK(out > 26.0f && out < 33.5f);
        CHECK(off > 95.0f * DEG && off < 131.0f * DEG);
    }
}

void TheTankStepsOffAFlame()
{
    Point const stand{3141.05f, 532.55f};
    CHECK(Distance(ShiftStand(DRAGON, stand, {}, nullptr, 3.5f), stand) < 0.01f);

    std::vector<Circle> const flame{{stand, 4.0f}};
    Point const moved = ShiftStand(DRAGON, stand, flame, nullptr, 3.5f);
    CHECK(Clear(moved, flame));
    CHECK(Distance(moved, stand) < 6.0f);
    CHECK(std::fabs(Distance(moved, DRAGON) - Distance(stand, DRAGON)) < 0.1f);
}
}

int main()
{
    TheSplitIsTheTables();
    AThinRaidStillFillsBothRealms();
    PeopleStayWhereTheyStand();
    EachRealmGetsAHeroism();
    TheGapsMeasureYardsToTheLine();
    AStandingRaidIsCaughtAndAWaitingOneIsNot();
    TheTankIsNeverHit();
    TheMeteorStepsAreTheTables();
    TheBallKeepsOffTheArms();
    ShootersStayInRangeAndOutOfTheFire();
    TheTankStepsOffAFlame();
    std::puts("halion plan: ok");
    return 0;
}
