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
        TankWalk const walk = FollowGap(cutter, volley, DRAGON, tank, OUT, 4.0f, 1.0f);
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

void TheNextVolleyIsNeverCalledLate()
{
    constexpr uint32_t CORE_TICK = 50;
    constexpr uint32_t BOT_TICK = 100;
    constexpr uint32_t BREATH_CAST = 2000;
    int held = 0;
    for (uint32_t seed = 1; seed <= 200; ++seed)
    {
        uint32_t dice = seed;
        auto const between = [&dice](uint32_t from, uint32_t to)
        {
            dice = dice * 1103515245u + 12345u;
            return from + (dice >> 16) % (to - from + 1);
        };

        uint32_t emote = 16000;
        uint32_t shot = 0;
        uint32_t breath = between(10000, 15000);
        uint32_t castEnds = 0;
        bool lit = false;

        uint32_t due = 21000;
        uint32_t castFrom = 0;
        uint32_t castTo = 0;
        for (uint32_t now = CORE_TICK; now < 300000; now += CORE_TICK)
        {
            if (now >= castEnds)
            {
                if (shot && now >= shot)
                {
                    lit = true;
                    shot = 0;
                }
                else if (now >= emote)
                {
                    shot = now + 5000;
                    emote = now + 29000;
                }
                else if (now >= breath)
                {
                    castEnds = now + BREATH_CAST;
                    breath = now + between(10000, 12000);
                }
            }

            if (now % BOT_TICK)
                continue;

            if (now < castEnds)
            {
                castFrom = now - castTo > BOT_TICK ? now : castFrom;
                castTo = now;
            }

            if (!lit)
                continue;

            lit = false;
            CHECK(due <= now + 200);
            CHECK(now <= due + BREATH_CAST + 300);
            held += now > due + 1000 ? 1 : 0;
            due = NextShot(now, due, castFrom, castTo);
        }
    }

    CHECK(held > 50);
}

struct ClumpRun
{
    float worstGap = 100.0f;
    float nearestFace = PI;
    float farthestFace = 0.0f;
    float walking = 0.0f;
    float broken = 0.0f;
};

struct Clumper
{
    ClumpPlace place;
    Point at;
    Point to;
    bool caster = false;
    bool parked = true;
    float castLeft = 0.0f;
};

ClumpRun RunVolleyWithTheClump(uint32_t arms, float bearing, float start, float rate, int lag, float held = 0.0f)
{
    constexpr float STEP = 0.1f;
    constexpr float SPEED = 7.0f;
    constexpr float TANK_OUT = 16.0f;
    constexpr float EARLY = 4.0f;
    constexpr float CAST = 2.0f;
    constexpr float KEEP = 4.0f;
    constexpr float AHEAD = 1.0f;
    Volley beams{start + held, start + held + 9.0f};
    Cutter cutter = Beams(bearing, arms);
    cutter.rate = rate;
    ClumpRules const rules;
    Point tank = Polar(DRAGON, PI, TANK_OUT);
    float clump = Signed(PI + rules.flank);

    std::vector<Clumper> crew;
    auto const join = [&](ClumpRow row, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i)
        {
            Clumper member;
            member.place = PlaceInClump(row, i);
            member.at = Polar(DRAGON, clump + member.place.off, member.place.out);
            member.to = member.at;
            member.caster = row != ClumpRow::Melee;
            member.castLeft = member.caster ? 0.3f * static_cast<float>(i) : 0.0f;
            crew.push_back(member);
        }
    };
    join(ClumpRow::Melee, 5);
    join(ClumpRow::Ranged, 10);
    join(ClumpRow::Shooter, 3);

    auto const go = [](Point from, Point to)
    {
        float const left = Distance(from, to);
        return left <= SPEED * STEP ? to : Polar(from, Bearing(from, to), SPEED * STEP);
    };

    ClumpRun run;
    float walked = 0.0f;
    float firedFor = 0.0f;
    for (int tick = 0; beams.endsIn > 0.0f; ++tick)
    {
        float const called = std::max(beams.startsIn - held, 0.0f);
        Volley const volley = beams.startsIn > 0.0f ? Volley{called, called + 9.0f} : beams;
        TankWalk const walk = FollowGap(cutter, volley, DRAGON, tank, TANK_OUT, EARLY, AHEAD);
        if (walk.moves)
            tank = go(tank, Polar(DRAGON, walk.bearing, TANK_OUT));

        float const facing = Bearing(DRAGON, tank);
        float const wanted = TankBearingAtStart(cutter, volley, DRAGON, tank, EARLY);
        clump = ClumpBearing(cutter, volley, DRAGON, wanted, clump, rules);
        bool const firing = Fires(beams, 0.0f);
        for (std::size_t i = 0; i < crew.size(); ++i)
        {
            Clumper& member = crew[i];
            bool const turn = (tick + static_cast<int>(i)) % lag == 0;
            if (member.castLeft > 0.0f && turn &&
                GapLasts(cutter, volley, member.at, KEEP, AHEAD) < std::min(member.castLeft, AHEAD))
            {
                member.castLeft = 0.0f;
                run.broken += 1.0f / static_cast<float>(crew.size());
            }

            member.castLeft -= STEP;
            if (member.castLeft <= 0.0f && turn)
                member.to = ClumpStep(cutter, volley, member.at,
                                      Polar(DRAGON, clump + member.place.off, member.place.out), SPEED);

            member.parked = Distance(member.at, member.to) <= (member.parked ? 1.0f : 0.5f);
            if (member.castLeft <= 0.0f && !member.parked)
                member.at = go(member.at, member.to);
            else if (member.castLeft <= 0.0f && member.caster && turn)
                member.castLeft = CAST;

            if (!firing)
                continue;

            float const off = OffAngle(Bearing(DRAGON, member.at), facing);
            run.worstGap = std::min(run.worstGap, BeamGap(cutter, member.at, 0.0f));
            run.nearestFace = std::min(run.nearestFace, off);
            run.farthestFace = std::max(run.farthestFace, off);
            walked += member.castLeft <= 0.0f && !member.parked ? 1.0f : 0.0f;
            firedFor += 1.0f;
        }

        cutter.bearing += rate * STEP;
        beams.startsIn -= STEP;
        beams.endsIn -= STEP;
    }

    run.walking = walked / std::max(firedFor, 1.0f);
    return run;
}

void TheClumpStaysBetweenTheBeams()
{
    for (uint32_t const arms : {2u, 4u})
        for (float const rate : {-0.13f, -0.158f})
            for (int const lag : {1, 5})
            {
                ClumpRun total;
                for (int step = 0; step < 36; ++step)
                {
                    ClumpRun const run =
                        RunVolleyWithTheClump(arms, static_cast<float>(step) * 10.0f * DEG, 8.0f, rate, lag);
                    total.worstGap = std::min(total.worstGap, run.worstGap);
                    total.nearestFace = std::min(total.nearestFace, run.nearestFace);
                    total.farthestFace = std::max(total.farthestFace, run.farthestFace);
                    total.walking += run.walking / 36.0f;
                    total.broken += run.broken / 36.0f;
                }

                CHECK(total.worstGap > 3.2f);
                CHECK(total.nearestFace > 50.0f * DEG);
                CHECK(total.farthestFace < 137.0f * DEG);
                CHECK(total.walking < 0.5f);
                CHECK(total.broken < 0.5f);
            }
}

void AHeldVolleyStillMissesTheClump()
{
    for (uint32_t const arms : {2u, 4u})
        for (float const held : {1.0f, 2.0f})
            for (int step = 0; step < 36; ++step)
                CHECK(RunVolleyWithTheClump(arms, static_cast<float>(step) * 10.0f * DEG, 8.0f, RATE, 5, held).worstGap >
                      3.2f);
}

void ABotInTheWrongGapStaysInIt()
{
    constexpr float STEP = 0.1f;
    constexpr float SPEED = 7.0f;
    for (uint32_t const arms : {2u, 4u})
        for (float const lead : {30.0f * DEG, 45.0f * DEG, 60.0f * DEG})
            for (float const way : {-1.0f, 1.0f})
            {
                Volley volley{0.0f, 9.0f};
                Cutter cutter = Beams(0.0f, arms);
                Point at = Polar(PIVOT, -lead, 20.0f);
                Point const place = Polar(PIVOT, -lead + way * cutter.Spacing(), 20.0f);
                while (volley.endsIn > 0.0f)
                {
                    Point const to = ClumpStep(cutter, volley, at, place, SPEED);
                    float const left = Distance(at, to);
                    at = left <= SPEED * STEP ? to : Polar(at, Bearing(at, to), SPEED * STEP);
                    cutter.bearing += RATE * STEP;
                    volley.startsIn -= STEP;
                    volley.endsIn -= STEP;
                    CHECK(!Fires(volley, 0.0f) || BeamGap(cutter, at, 0.0f) > 2.9f);
                }
            }
}

void TheClumpLeavesAPatch()
{
    ClumpRules const rules;
    CHECK(std::fabs(ClumpFlank(DRAGON, PI, rules, {}) - rules.flank) < 0.01f);

    std::vector<Circle> const patch{{Polar(DRAGON, PI + rules.flank, 24.0f), 7.0f}};
    float const flank = ClumpFlank(DRAGON, PI, rules, patch);
    CHECK(std::fabs(flank - rules.flank) > 10.0f * DEG);
    for (uint32_t index = 0; index < 10; ++index)
    {
        ClumpPlace const place = PlaceInClump(ClumpRow::Ranged, index);
        Point const shifted = ClumpShift(DRAGON, PI, Polar(DRAGON, PI + flank + place.off, place.out), patch);
        float const off = OffAngle(Bearing(DRAGON, shifted), PI);
        CHECK(Clear(shifted, patch));
        CHECK(off > 44.0f * DEG && off < 131.0f * DEG);
        CHECK(Distance(shifted, DRAGON) <= 28.1f);
    }
}

struct CarrierRun
{
    float worstGap = 100.0f;
    float alone = 100.0f;
};

CarrierRun RunACarrier(uint32_t arms, float bearing, float start, uint32_t index)
{
    constexpr float STEP = 0.1f;
    constexpr float SPEED = 7.0f;
    constexpr float TANK_OUT = 16.0f;
    constexpr float ALONE = 13.0f;
    constexpr float FAR_OUT = 30.0f;
    Volley volley{start, start + 9.0f};
    Cutter cutter = Beams(bearing, arms);
    ClumpRules const rules;
    Point tank = Polar(DRAGON, PI, TANK_OUT);
    float clump = Signed(PI + rules.flank);
    for (float t = 8.0f; t > start; t -= STEP)
    {
        Volley const before{t, t + 9.0f};
        Cutter early = cutter;
        early.bearing -= RATE * (t - start);
        TankWalk const walk = FollowGap(early, before, DRAGON, tank, TANK_OUT, 4.0f, 1.0f);
        if (walk.moves)
            tank = Polar(DRAGON, walk.bearing, TANK_OUT);

        clump = ClumpBearing(early, before, DRAGON, TankBearingAtStart(early, before, DRAGON, tank, 4.0f), clump, rules);
    }

    std::vector<ClumpPlace> crew;
    for (uint32_t i = 0; i < 5; ++i)
        crew.push_back(PlaceInClump(ClumpRow::Melee, i));
    for (uint32_t i = 0; i < 10; ++i)
        crew.push_back(PlaceInClump(ClumpRow::Ranged, i));

    Point at = Polar(DRAGON, clump + crew[index].off, crew[index].out);
    Point slot = at;
    bool chosen = false;
    CarrierRun run;
    for (float t = 0.0f; t < 15.0f; t += STEP)
    {
        TankWalk const walk = FollowGap(cutter, volley, DRAGON, tank, TANK_OUT, 4.0f, 1.0f);
        if (walk.moves)
            tank = Polar(DRAGON, walk.bearing, TANK_OUT);

        clump = ClumpBearing(cutter, volley, DRAGON, TankBearingAtStart(cutter, volley, DRAGON, tank, 4.0f), clump,
                             rules);
        std::vector<Point> others;
        for (std::size_t i = 0; i < crew.size(); ++i)
            if (i != index)
                others.push_back(Polar(DRAGON, clump + crew[i].off, crew[i].out));

        RimRules rim;
        rim.centre = PIVOT;
        rim.flank = clump;
        if (!chosen || !RimPointServes(cutter, volley, at, slot, SPEED, rim, {}, others))
            slot = RimPoint(cutter, volley, at, SPEED, rim, {}, others);

        chosen = true;
        float const left = Distance(at, slot);
        at = left <= SPEED * STEP ? slot : Polar(at, Bearing(at, slot), SPEED * STEP);
        if (Fires(volley, 0.0f))
            run.worstGap = std::min(run.worstGap, BeamGap(cutter, at, 0.0f));

        bool const lonely = std::none_of(others.begin(), others.end(),
                                         [&](Point const& other) { return Distance(other, at) < ALONE; });
        if (lonely && Distance(at, PIVOT) >= FAR_OUT)
            run.alone = std::min(run.alone, t);

        cutter.bearing += RATE * STEP;
        volley.startsIn -= STEP;
        volley.endsIn -= STEP;
    }

    return run;
}

void ACarrierGetsAloneInTime()
{
    for (uint32_t const arms : {2u, 4u})
        for (float const start : {12.0f, 1.0f, -1.0f, -4.0f})
        {
            CarrierRun worst;
            worst.alone = 0.0f;
            for (int step = 0; step < 36; ++step)
                for (uint32_t const index : {0u, 7u, 13u})
                {
                    CarrierRun const run = RunACarrier(arms, static_cast<float>(step) * 10.0f * DEG, start, index);
                    worst.worstGap = std::min(worst.worstGap, run.worstGap);
                    worst.alone = std::max(worst.alone, run.alone);
                }

            CHECK(worst.worstGap > 3.2f);
            CHECK(worst.alone < 8.0f);
        }
}

void ACarrierKeepsClearInsideTheRing()
{
    std::vector<Circle> const patches{{Polar(PIVOT, -QUARTER, 40.0f), 12.0f}};
    RimRules rules;
    rules.centre = PIVOT;
    rules.flank = -QUARTER;
    for (uint32_t const arms : {2u, 4u})
        for (int step = 0; step < 72; ++step)
            for (Volley const& volley : {Volley{1.0f, 10.0f}, Volley{-4.0f, 5.0f}, Volley{15.0f, 24.0f}})
            {
                Cutter const cutter = Beams(static_cast<float>(step) * 5.0f * DEG, arms);
                Point const from = Polar(PIVOT, -QUARTER, 20.0f);
                if (Fires(volley, 0.0f) && BeamGap(cutter, from, 0.0f) < 6.0f)
                    continue;

                Point const slot = RimPoint(cutter, volley, from, 7.0f, rules, patches, {});
                CHECK(Clear(slot, patches));
                CHECK(!WalkMeetsBeam(cutter, volley, from, slot, 7.0f, 2.9f, 0.5f));
                CHECK(Distance(slot, PIVOT) >= 19.0f && Distance(slot, PIVOT) <= 40.6f);
            }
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
    BallPlace const ball{{3161.8f, 547.1f}, DRAGON, 9.5f, 20.0f};
    int crossed = 0;
    for (float const facing : {0.0f, 5.0f * DEG, QUARTER / 2.0f})
        for (uint32_t i = 0; i < 22; ++i)
        {
            Arms const arms{{3161.8f, 519.4f}, facing};
            Point const slot = BallSlot(ball, i, 22, i % 2 == 0, 5.0f, {}, &arms, 3.5f);
            CHECK(Distance(slot, ball.centre) <= 5.01f);
            CHECK(Distance(slot, DRAGON) >= 9.49f && Distance(slot, DRAGON) <= 20.01f);
            CHECK(ArmOffset(arms, slot) > 3.0f);
            crossed += ArmOffset(arms, BallSlot(ball, i, 22, i % 2 == 0, 5.0f, {}, nullptr, 3.5f)) < 3.0f ? 1 : 0;
        }

    CHECK(crossed > 20);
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

void ABurstWaitsOnlyWhenTheChangeWouldEatIt()
{
    CHECK(!BurstWasted({14.0f, 12.0f}, false));
    CHECK(BurstWasted({11.0f, 12.0f}, false));
    CHECK(BurstWasted({0.0f, 4.0f}, false));
    CHECK(!BurstWasted({5.0f, 0.0f}, false));
    CHECK(!BurstWasted({5.0f, 2.0f}, false));
    CHECK(BurstWasted({13.5f, 12.0f}, true));
    CHECK(!BurstWasted({14.5f, 12.0f}, true));
    CHECK(!BurstWasted({5.0f, 0.0f}, true));
}

void AHoldNeverCostsAUse()
{
    CHECK(DelayCostsUse(20.0f, 130.0f, 120.0f));
    CHECK(!DelayCostsUse(20.0f, 145.0f, 120.0f));
    CHECK(!DelayCostsUse(20.0f, 115.0f, 120.0f));
    CHECK(DelayCostsUse(20.0f, 250.0f, 60.0f));
    CHECK(DelayCostsUse(20.0f, 18.0f, 0.0f));
    CHECK(!DelayCostsUse(20.0f, 300.0f, 0.0f));
}

void AGripNeverFeedsTheInferno()
{
    Point const inferno{3141.0f, 532.0f};
    Point const landing = Polar(inferno, 0.0f, 25.0f);
    CHECK(GripLeadsAway(Polar(inferno, 0.0f, 8.0f), landing, {inferno}));
    CHECK(GripLeadsAway(Polar(inferno, 40.0f * DEG, 14.0f), landing, {inferno}));
    CHECK(!GripLeadsAway(Polar(inferno, 0.0f, 30.0f), landing, {inferno}));
    CHECK(!GripLeadsAway(Polar(inferno, PI, 8.0f), landing, {inferno}));
    CHECK(!GripLeadsAway(Polar(inferno, 0.0f, 8.0f), Polar(inferno, 0.0f, 16.0f), {inferno}));
    CHECK(!GripLeadsAway(Polar(inferno, 0.0f, 8.0f), landing, {inferno, Polar(landing, 0.0f, 10.0f)}));
    CHECK(GripLeadsAway(Polar(inferno, PI, 8.0f), landing, {}));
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
    TheNextVolleyIsNeverCalledLate();
    TheClumpStaysBetweenTheBeams();
    AHeldVolleyStillMissesTheClump();
    ABotInTheWrongGapStaysInIt();
    TheClumpLeavesAPatch();
    ACarrierGetsAloneInTime();
    ACarrierKeepsClearInsideTheRing();
    TheMeteorStepsAreTheTables();
    TheBallKeepsOffTheArms();
    ShootersStayInRangeAndOutOfTheFire();
    TheTankStepsOffAFlame();
    AGripNeverFeedsTheInferno();
    ABurstWaitsOnlyWhenTheChangeWouldEatIt();
    AHoldNeverCostsAUse();
    std::puts("halion plan: ok");
    return 0;
}
