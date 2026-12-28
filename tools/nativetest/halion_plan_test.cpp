/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionPlan.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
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
    Expect(Split(Raid(3, 5, 17), BIG_HEROIC), 1, 2, 3, 10, 7);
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

std::vector<Member> Healers(std::vector<uint32_t> const& ranks)
{
    std::vector<Member> raid = Raid(3, static_cast<int>(ranks.size()), 17);
    for (std::size_t i = 0; i < ranks.size(); ++i)
        raid[3 + i].rank = ranks[i];

    return raid;
}

void TheShieldStaysOutAndTheBeaconGoesIn()
{
    for (std::vector<uint32_t> const& ranks : {std::vector<uint32_t>{0, 1, 2, 3, 4}, {0, 0, 1, 3, 4}, {4, 3, 1, 0, 2}})
    {
        std::vector<Member> raid = Healers(ranks);
        std::size_t const out = StaysOut(raid, Split(raid, BIG_HEROIC));
        CHECK(raid[out].kind == Kind::Healer && raid[out].rank == SHIELD_HEALER);

        for (std::size_t i = 0; i < raid.size(); ++i)
            raid[i].fixed = i == out ? Fixed::Outside : Fixed::Free;

        std::vector<Duty> const back = Split(raid, BIG_HEROIC);
        CHECK(back[out] == Duty::OutsideHealer);
        CHECK(Count(back, Duty::OutsideHealer) == 2);
        int beacons = 0;
        for (std::size_t i = 0; i < raid.size(); ++i)
            beacons += back[i] == Duty::OutsideHealer && raid[i].rank == BEACON_HEALER ? 1 : 0;

        CHECK(beacons == 1);
    }

    for (std::vector<uint32_t> const& ranks : {std::vector<uint32_t>{0, 2, 3, 4}, {1, 2, 3, 4}})
    {
        std::vector<Member> const raid = Healers(ranks);
        std::size_t const out = StaysOut(raid, Split(raid, BIG_HEROIC));
        CHECK(raid[out].rank == ranks[0]);
    }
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

struct LeadRun
{
    float lastMoved = 0.0f;
    float off = 0.0f;
    float farthest = 0.0f;
    int leads = 0;
};

LeadRun RunThePull(Point dragonAt, Point tankAt, float calm, int lag, float play = 5.0f, bool sticks = true)
{
    constexpr float STEP = 0.05f;
    constexpr float SPEED = 7.0f;
    constexpr float REACH = 20.0f;
    constexpr int RECHECK = 8;
    constexpr float RESTS_AFTER = 0.4f;
    Chaser dragon{dragonAt, 10.0f, true};
    Homing homing;
    Point anchor = DRAGON;
    Point goal = tankAt;
    bool chases = Distance(dragonAt, tankAt) > REACH;
    bool moves = false;
    bool led = false;
    LeadRun run;
    for (int tick = 0; tick < 1200; ++tick)
    {
        float const now = static_cast<float>(tick) * STEP;
        if (tick % lag == 0)
        {
            Steer const steer = SteerHome(homing, DRAGON, play, dragon, tankAt, SPEED, calm);
            anchor = AnchorOf(anchor, DRAGON, dragon, homing);
            run.leads += steer == Steer::Lead && !led ? 1 : 0;
            led = steer == Steer::Lead;
            goal = steer == Steer::Halt ? tankAt : led ? homing.to : Polar(anchor, PI, 15.0f);
            moves = Distance(tankAt, goal) > (moves ? 0.7f : 2.0f);
        }

        float const left = Distance(tankAt, goal);
        if (moves)
            tankAt = left <= SPEED * STEP ? goal : Polar(tankAt, Bearing(tankAt, goal), SPEED * STEP);

        moves = moves && Distance(tankAt, goal) > 0.01f;
        float const apart = Distance(dragon.at, tankAt);
        bool const caught = moves ? !sticks && apart < 1.0f : apart <= REACH && tick % RECHECK == 0;
        if (chases && caught)
            chases = false;
        else if (!chases && apart > REACH)
            chases = true;

        if (chases)
        {
            dragon.at = Polar(dragon.at, Bearing(dragon.at, tankAt), std::min(apart, dragon.speed * STEP));
            run.lastMoved = now;
        }

        dragon.rests = now - run.lastMoved >= RESTS_AFTER;
        run.farthest = std::max(run.farthest, Distance(dragon.at, DRAGON));
    }

    run.off = Distance(dragon.at, DRAGON);
    return run;
}

void TheDragonIsLedHomeOnceAndStays()
{
    for (float const play : {4.0f, 5.0f})
        for (bool const sticks : {true, false})
            for (int const lag : {2, 5})
                for (int step = 0; step < 24; ++step)
                {
                    float const bearing = static_cast<float>(step) * 15.0f * DEG;
                    LeadRun const pull =
                        RunThePull(DRAGON, Polar(DRAGON, bearing, 35.0f), 60.0f, lag, play, sticks);
                    CHECK(pull.off <= play);
                    CHECK(pull.lastMoved < 9.0f);
                    CHECK(pull.leads == 1);

                    for (float const off : {6.0f, 12.0f, 25.0f, 38.0f})
                        for (float const side : {0.0f, 90.0f, 180.0f})
                        {
                            Point const strayed = Polar(DRAGON, bearing, off);
                            Point const tank = Polar(strayed, bearing + side * DEG, 16.0f);
                            LeadRun const back = RunThePull(strayed, tank, 60.0f, lag, play, sticks);
                            CHECK(back.off <= play);
                            CHECK(back.lastMoved < 10.0f);
                            CHECK(back.farthest < off + 1.0f);
                            CHECK(back.leads == 1);
                        }
                }
}

void ATankWithoutTimeStopsTheDragon()
{
    for (int step = 0; step < 24; ++step)
    {
        float const bearing = static_cast<float>(step) * 15.0f * DEG;
        LeadRun const run = RunThePull(DRAGON, Polar(DRAGON, bearing, 35.0f), 1.0f, 2);
        CHECK(run.leads == 0);
        CHECK(run.lastMoved < 4.0f);
        CHECK(run.farthest < 16.0f);
    }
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
    float cleaved = 0.0f;
    float tankGap = 100.0f;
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

ClumpRun RunVolleyWithTheClump(uint32_t arms, float bearing, float start, float rate, int lag, float held = 0.0f,
                               Point dragon = DRAGON)
{
    constexpr float STEP = 0.1f;
    constexpr float SPEED = 7.0f;
    constexpr float TANK_OUT = 16.0f;
    constexpr float EARLY = 4.0f;
    constexpr float CAST = 2.0f;
    constexpr float KEEP = 4.0f;
    constexpr float AHEAD = 1.0f;
    constexpr float CLEAVE = 10.0f;
    Volley beams{start + held, start + held + 9.0f};
    Cutter cutter = Beams(bearing, arms);
    cutter.rate = rate;
    ClumpRules const rules;
    float tankBearing = PI;
    bool tankWalks = false;
    Point tank = Polar(dragon, tankBearing, TANK_OUT);
    float clump = Signed(PI + rules.flank);

    std::vector<Clumper> crew;
    auto const join = [&](ClumpRow row, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i)
        {
            Clumper member;
            member.place = PlaceInClump(row, i);
            member.at = Polar(dragon, clump + member.place.off, member.place.out);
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
        bool const waits = volley.startsIn > EARLY;
        if (waits)
        {
            tankBearing = TankWaitBearing(cutter, volley, dragon, tankBearing, TANK_OUT, EARLY);
            Point const stand = Polar(dragon, tankBearing, TANK_OUT);
            tankWalks = Distance(tank, stand) > (tankWalks ? 0.7f : 2.0f);
            tank = tankWalks ? go(tank, stand) : tank;
        }
        else
        {
            TankWalk const walk = FollowGap(cutter, volley, dragon, tank, TANK_OUT, EARLY, AHEAD);
            tankBearing = walk.bearing;
            tank = walk.moves ? go(tank, Polar(dragon, walk.bearing, TANK_OUT)) : tank;
        }

        float const facing = Bearing(dragon, tank);
        Point const from = waits ? Polar(dragon, tankBearing, TANK_OUT) : tank;
        float const wanted = TankBearingAtStart(cutter, volley, dragon, from);
        clump = ClumpBearing(cutter, volley, dragon, wanted, clump, rules);
        bool const firing = Fires(beams, 0.0f);
        run.tankGap = std::min(run.tankGap, firing ? BeamGap(cutter, tank, 0.0f) : run.tankGap);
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
                                      Polar(dragon, clump + member.place.off, member.place.out), SPEED);

            member.parked = Distance(member.at, member.to) <= (member.parked ? 1.0f : 0.5f);
            if (member.castLeft <= 0.0f && !member.parked)
                member.at = go(member.at, member.to);
            else if (member.castLeft <= 0.0f && member.caster && turn)
                member.castLeft = CAST;

            float const off = OffAngle(Bearing(dragon, member.at), facing);
            bool const cleaved = off <= QUARTER && Distance(member.at, tank) <= CLEAVE;
            run.cleaved += cleaved ? STEP / static_cast<float>(crew.size()) : 0.0f;
            if (!firing)
                continue;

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
    for (float const start : {8.0f, 20.0f})
        for (uint32_t const arms : {2u, 4u})
            for (float const rate : {-0.13f, -0.158f})
                for (int const lag : {1, 5})
                {
                    ClumpRun total;
                    for (int step = 0; step < 36; ++step)
                    {
                        ClumpRun const run =
                            RunVolleyWithTheClump(arms, static_cast<float>(step) * 10.0f * DEG, start, rate, lag);
                        total.worstGap = std::min(total.worstGap, run.worstGap);
                        total.nearestFace = std::min(total.nearestFace, run.nearestFace);
                        total.farthestFace = std::max(total.farthestFace, run.farthestFace);
                        total.walking += run.walking / 36.0f;
                        total.broken += run.broken / 36.0f;
                        total.cleaved += run.cleaved;
                        total.tankGap = std::min(total.tankGap, run.tankGap);
                    }

                    CHECK(total.worstGap > 3.2f);
                    CHECK(total.nearestFace > 50.0f * DEG);
                    CHECK(total.farthestFace < 138.0f * DEG);
                    CHECK(total.walking < 0.5f);
                    CHECK(total.broken < 0.5f);
                    CHECK(total.cleaved == 0.0f);
                    CHECK(total.tankGap > 4.0f);
                }
}

void TheClumpHoldsWithTheDragonOffHome()
{
    for (uint32_t const arms : {2u, 4u})
        for (int const lag : {1, 5})
            for (int side = 0; side < 8; ++side)
                for (int step = 0; step < 36; ++step)
                {
                    Point const dragon = Polar(DRAGON, static_cast<float>(side) * 45.0f * DEG, 4.0f);
                    ClumpRun const run = RunVolleyWithTheClump(arms, static_cast<float>(step) * 10.0f * DEG, 20.0f,
                                                               RATE, lag, 0.0f, dragon);
                    CHECK(run.worstGap > 2.5f);
                    CHECK(run.cleaved == 0.0f);
                    CHECK(run.tankGap > 4.0f);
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

float OrbBearing(float seconds)
{
    constexpr float SPEED = 5.5f;
    constexpr Point WAY[15] = {{3117.59f, 547.795f}, {3127.46f, 558.74f},  {3138.04f, 567.951f}, {3154.09f, 574.964f},
                               {3172.56f, 567.493f}, {3181.98f, 555.889f}, {3189.92f, 533.354f}, {3182.31f, 513.42f},
                               {3177.17f, 504.38f},  {3167.88f, 496.837f}, {3152.24f, 490.47f},  {3138.17f, 499.306f},
                               {3126.83f, 506.08f},  {3120.68f, 515.352f}, {3113.71f, 533.538f}};
    float left = seconds * SPEED;
    for (int leg = 0;; leg = (leg + 1) % 15)
    {
        Point const from = WAY[leg];
        Point const to = WAY[(leg + 1) % 15];
        float const length = Distance(from, to);
        if (left <= length)
            return Bearing(PIVOT, Polar(from, Bearing(from, to), left));

        left -= length;
    }
}

void NobodyWalksBackAfterAVolley()
{
    constexpr float STEP = 0.1f;
    constexpr float SPEED = 7.0f;
    constexpr float OUT = 16.0f;
    constexpr float EARLY = 4.0f;
    constexpr float EVERY = 29.0f;
    constexpr int VOLLEYS = 8;
    ClumpRules const rules;
    for (uint32_t const arms : {2u, 4u})
        for (int phase = 0; phase < 44; ++phase)
        {
            Volley volley{21.0f, 30.0f};
            Cutter cutter{PIVOT, OrbBearing(static_cast<float>(phase)), -0.1435f, arms};
            float bearing = PI;
            float clump = Signed(PI + rules.flank);
            Point tank = Polar(DRAGON, bearing, OUT);
            float walked = 0.0f;
            float back = 0.0f;
            float turnedBack = 0.0f;
            float worst = 100.0f;
            int fired = 0;
            for (int tick = 1; fired < VOLLEYS; ++tick)
            {
                bool const waits = volley.startsIn > EARLY;
                Point to = tank;
                if (waits)
                {
                    bearing = TankWaitBearing(cutter, volley, DRAGON, bearing, OUT, EARLY);
                    to = Polar(DRAGON, bearing, OUT);
                }
                else
                {
                    TankWalk const walk = FollowGap(cutter, volley, DRAGON, tank, OUT, EARLY, 1.0f);
                    bearing = walk.bearing;
                    to = walk.moves ? Polar(DRAGON, walk.bearing, OUT) : tank;
                }

                float const far = Distance(tank, to);
                Point const next = far <= SPEED * STEP ? to : Polar(tank, Bearing(tank, to), SPEED * STEP);
                float const facing =
                    TankBearingAtStart(cutter, volley, DRAGON, waits ? Polar(DRAGON, bearing, OUT) : next);
                float const before = clump;
                clump = ClumpBearing(cutter, volley, DRAGON, facing, clump, rules);
                if (fired)
                {
                    walked += Distance(tank, next);
                    back += waits ? Distance(tank, next) : 0.0f;
                    turnedBack += waits ? OffAngle(before, clump) : 0.0f;
                }

                tank = next;
                cutter.bearing = OrbBearing(static_cast<float>(phase) + static_cast<float>(tick) * STEP);
                volley.startsIn -= STEP;
                volley.endsIn -= STEP;
                worst = Fires(volley, 0.0f) ? std::min(worst, BeamGap(cutter, tank, 0.0f)) : worst;
                if (volley.endsIn > 0.0f)
                    continue;

                ++fired;
                volley.startsIn += EVERY;
                volley.endsIn += EVERY;
            }

            CHECK(worst > 6.0f);
            CHECK(walked / static_cast<float>(VOLLEYS - 1) < 20.0f);
            CHECK(back / static_cast<float>(VOLLEYS - 1) < 2.0f);
            CHECK(turnedBack / static_cast<float>(VOLLEYS - 1) < 8.0f * DEG);
        }
}

float MeleeTimeBeforeHisMouth(uint32_t arms, float phase, int lag)
{
    constexpr float STEP = 0.1f;
    constexpr float SPEED = 7.0f;
    constexpr float OUT = 16.0f;
    constexpr float EARLY = 4.0f;
    constexpr float EVERY = 29.0f;
    constexpr uint32_t MELEE = 5;
    ClumpRules const rules;
    Volley volley{21.0f, 30.0f};
    Cutter cutter{PIVOT, OrbBearing(phase), -0.1435f, arms};
    float bearing = PI;
    float clump = Signed(PI + rules.flank);
    Point tank = Polar(DRAGON, bearing, OUT);
    std::vector<Clumper> crew(MELEE);
    for (uint32_t i = 0; i < MELEE; ++i)
    {
        crew[i].place = PlaceInClump(ClumpRow::Melee, i);
        crew[i].at = crew[i].to = Polar(DRAGON, clump + crew[i].place.off, crew[i].place.out);
    }

    auto const go = [](Point from, Point to)
    {
        float const left = Distance(from, to);
        return left <= SPEED * STEP ? to : Polar(from, Bearing(from, to), SPEED * STEP);
    };

    float before = 0.0f;
    float all = 0.0f;
    int fired = 0;
    for (int tick = 1; fired < 6; ++tick)
    {
        bool const waits = volley.startsIn > EARLY;
        if (waits)
        {
            bearing = TankWaitBearing(cutter, volley, DRAGON, bearing, OUT, EARLY);
            tank = go(tank, Polar(DRAGON, bearing, OUT));
        }
        else
        {
            TankWalk const walk = FollowGap(cutter, volley, DRAGON, tank, OUT, EARLY, 1.0f);
            bearing = walk.bearing;
            tank = walk.moves ? go(tank, Polar(DRAGON, walk.bearing, OUT)) : tank;
        }

        Point const from = waits ? Polar(DRAGON, bearing, OUT) : tank;
        clump = ClumpBearing(cutter, volley, DRAGON, TankBearingAtStart(cutter, volley, DRAGON, from), clump, rules);
        for (std::size_t i = 0; i < crew.size(); ++i)
        {
            Clumper& member = crew[i];
            if ((tick + static_cast<int>(i)) % lag == 0)
                member.to = ClumpStep(cutter, volley, member.at,
                                      Polar(DRAGON, clump + member.place.off, member.place.out), SPEED);

            member.at = go(member.at, member.to);
            bool const front = OffAngle(Bearing(DRAGON, member.at), Bearing(DRAGON, tank)) < QUARTER;
            before += fired && front ? 1.0f : 0.0f;
            all += fired ? 1.0f : 0.0f;
        }

        cutter.bearing = OrbBearing(phase + static_cast<float>(tick) * STEP);
        volley.startsIn -= STEP;
        volley.endsIn -= STEP;
        if (volley.endsIn > 0.0f)
            continue;

        ++fired;
        volley.startsIn += EVERY;
        volley.endsIn += EVERY;
    }

    return before / all;
}

void MeleeStandBesideHisMouth()
{
    constexpr int PHASES = 22;
    for (int const lag : {1, 5})
        for (uint32_t const arms : {2u, 4u})
        {
            float share = 0.0f;
            for (int phase = 0; phase < PHASES; ++phase)
                share += MeleeTimeBeforeHisMouth(arms, 2.0f * static_cast<float>(phase), lag) / PHASES;

            CHECK(share < 0.2f);
        }
}

void NobodyWalksThroughAFire()
{
    constexpr float STRIDE = 0.7f;
    std::vector<Circle> const fire = {{{16.0f, 0.0f}, 8.0f}};
    for (float side = -7.5f; side <= 7.5f; side += 1.5f)
    {
        Point at{0.0f, side};
        Point const to{32.0f, 0.0f};
        float walked = 0.0f;
        while (Distance(at, to) > STRIDE && walked < 60.0f)
        {
            at = Polar(at, Bearing(at, AroundFires(at, to, fire)), STRIDE);
            walked += STRIDE;
            CHECK(Clear(at, fire));
        }

        CHECK(walked < 42.0f);
    }

    Point const past{32.0f, 20.0f};
    CHECK(Distance(AroundFires({0.0f, 20.0f}, past, fire), past) < 0.01f);
    Point const inside{16.0f, 2.0f};
    CHECK(Distance(AroundFires({0.0f, 0.0f}, inside, fire), inside) < 0.01f);
}

constexpr float BLAST_KEEP = 13.5f;
constexpr float BLAST_HITS = 12.0f;
constexpr float FALLS = 6.5f;
constexpr float SPARE = 1.0f;
constexpr float SPEED = 7.0f;
constexpr float TICK = 0.1f;
constexpr float REACT = 0.3f;

struct Crossing
{
    float starts = 0.0f;
    float ends = 0.0f;
};

Crossing Cross(Point from, Point to, Arms const& mark, bool last)
{
    Circle const blast{mark.at, BLAST_KEEP};
    Crossing run;
    while (last && YardsToClear(from, to, blast, &mark, 3.5f) / SPEED < FALLS - run.starts - SPARE)
        run.starts += TICK;

    run.starts += REACT;
    run.ends = run.starts + Distance(from, to) / SPEED;
    for (float when = FALLS; when < run.ends; when += TICK)
    {
        Point const at = Polar(from, Bearing(from, to), SPEED * (when - run.starts));
        CHECK(Distance(at, mark.at) > BLAST_HITS);
        CHECK(!last || run.starts <= REACT + TICK || ArmOffset(mark, at) > 1.4f);
    }

    return run;
}

void OneHealerStandsWhileTheOtherCrosses()
{
    constexpr uint32_t COUNT = 11;
    float together = 0.0f;
    float apart = 0.0f;
    for (float const side : {1.0f, -1.0f})
        for (uint32_t marked = 0; marked < COUNT; ++marked)
            for (float facing = 0.0f; facing < 90.0f; facing += 15.0f)
                for (uint32_t healer = 0; healer + 1 < COUNT; ++healer)
                {
                    BallPlace const here{Polar(DRAGON, PI + side * 112.0f * DEG, 15.0f), DRAGON, 9.5f, 20.0f};
                    BallPlace const there{Polar(DRAGON, PI - side * 112.0f * DEG, 15.0f), DRAGON, 9.5f, 20.0f};
                    Arms const mark{BallSlot(here, marked, COUNT, false, 5.0f, {}, nullptr, 3.5f), facing * DEG};
                    Circle const blast{mark.at, BLAST_KEEP};
                    Point from[2];
                    Point to[2];
                    float clear[2];
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        from[i] = BallSlot(here, healer + i, COUNT, false, 5.0f, {}, nullptr, 3.5f);
                        to[i] = BallSlot(there, healer + i, COUNT, false, 5.0f, {blast}, &mark, 3.5f);
                        clear[i] = YardsToClear(from[i], to[i], blast, &mark, 3.5f);
                    }

                    int const last = clear[1] < clear[0] ? 1 : 0;
                    Crossing const first = Cross(from[1 - last], to[1 - last], mark, false);
                    Crossing const second = Cross(from[last], to[last], mark, true);
                    together += first.ends - first.starts;
                    apart += std::max(0.0f, first.ends - second.starts);
                }

    CHECK(apart < 0.3f * together);
}

void ALateArrivalGoesRoundTheMeteor()
{
    Circle const blast{{0.0f, 0.0f}, BLAST_KEEP};
    for (float left = FALLS; left > 0.5f; left -= 0.5f)
        for (float side = -12.0f; side <= 12.0f; side += 3.0f)
        {
            Point at{-16.0f, side};
            Point const to{16.0f, 0.0f};
            for (float when = 0.0f; when < left; when += TICK)
            {
                bool const inTime = YardsToClear(at, to, blast, nullptr, 0.0f) / SPEED < left - when - SPARE;
                Point const next = inTime ? to : AroundFires(at, to, {blast});
                at = Polar(at, Bearing(at, next), std::min(SPEED * TICK, Distance(at, next)));
            }

            CHECK(Distance(at, blast.at) > BLAST_HITS);
        }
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

void ABotLeavesItsPatchUnderTheBeams()
{
    constexpr float STEP = 0.1f;
    constexpr float SPEED = 7.0f;
    constexpr float RADIUS = 9.0f;
    int runs = 0;
    int slow = 0;
    int held = 0;
    for (uint32_t const arms : {2u, 4u})
        for (float const start : {2.0f, 0.0f, -4.0f})
            for (float const out : {14.0f, 22.0f, 28.0f})
                for (int turn = 0; turn < 36; ++turn)
                {
                    Volley volley{start, start + 9.0f};
                    Cutter cutter = Beams(static_cast<float>(turn) * 10.0f * DEG, arms);
                    Point at = Polar(PIVOT, QUARTER, out);
                    if (BeamGap(cutter, at, std::max(start, 0.0f)) < 4.5f)
                        continue;

                    std::vector<Circle> const fires{{at, RADIUS}};
                    Point const spot = at;
                    float worst = 100.0f;
                    float inFire = 0.0f;
                    float inFireHeld = 0.0f;
                    Point holds = at;
                    while (volley.endsIn > 0.0f)
                    {
                        auto const step = [&](Point from, Point to)
                        {
                            float const left = Distance(from, to);
                            return left <= SPEED * STEP ? to : Polar(from, Bearing(from, to), SPEED * STEP);
                        };
                        Point const place = ClumpShift(cutter, volley, DRAGON, PI, spot, ClumpRules{}, fires);
                        Point const to = StepOutOfFire(cutter, volley, DRAGON, PI, at,
                                                       ClumpStep(cutter, volley, at, place, SPEED), SPEED, fires);
                        at = step(at, to);
                        holds = step(holds, ClumpStep(cutter, volley, holds, place, SPEED));
                        inFire += Clear(at, fires) ? 0.0f : STEP;
                        inFireHeld += Clear(holds, fires) ? 0.0f : STEP;
                        cutter.bearing += RATE * STEP;
                        volley.startsIn -= STEP;
                        volley.endsIn -= STEP;
                        if (Fires(volley, 0.0f))
                            worst = std::min(worst, BeamGap(cutter, at, 0.0f));
                    }

                    CHECK(worst > 2.9f);
                    ++runs;
                    slow += inFire > 3.0f ? 1 : 0;
                    held += inFireHeld > 3.0f ? 1 : 0;
                }

    CHECK(slow * 5 < runs);
    CHECK(held * 5 > runs * 4);
}

void TheClumpLeavesAPatch()
{
    ClumpRules const rules;
    Cutter const cutter = Beams(0.0f, 4);
    Volley const quiet{60.0f, 69.0f};
    CHECK(std::fabs(ClumpFlank(cutter, quiet, DRAGON, PI, rules, {}) - rules.flank) < 0.01f);

    std::vector<Circle> const patch{{Polar(DRAGON, PI + rules.flank, 24.0f), 7.0f}};
    float const flank = ClumpFlank(cutter, quiet, DRAGON, PI, rules, patch);
    CHECK(std::fabs(flank - rules.flank) > 10.0f * DEG);
    for (uint32_t index = 0; index < 10; ++index)
    {
        ClumpPlace const place = PlaceInClump(ClumpRow::Ranged, index);
        Point const shifted = ClumpShift(cutter, quiet, DRAGON, PI,
                                         Polar(DRAGON, PI + flank + place.off, place.out), rules, patch);
        float const off = OffAngle(Bearing(DRAGON, shifted), PI);
        CHECK(Clear(shifted, patch));
        CHECK(off > 44.0f * DEG && off < 131.0f * DEG);
        CHECK(Distance(shifted, DRAGON) <= 28.1f);
    }

    Point const place = Polar(DRAGON, PI + rules.flank, 24.0f);
    CHECK(Distance(ClumpShift(cutter, quiet, DRAGON, PI, place, rules, {{DRAGON, 40.0f}}), place) < 0.01f);
}

void APatchNeverSendsTheClumpIntoTheTanksGap()
{
    constexpr float RADIUS = 8.2f;
    int offers = 0;
    int moved = 0;
    ClumpRules const rules;
    for (int side = 0; side < 8; ++side)
        for (int step = 0; step < 36; ++step)
            for (float const patchOff : {97.0f, 112.0f, 130.0f})
            {
                Point const dragon = Polar(DRAGON, static_cast<float>(side) * 45.0f * DEG, 4.0f);
                Volley const volley{4.0f, 13.0f};
                Cutter const cutter = Beams(static_cast<float>(step) * 10.0f * DEG, 4);
                float const facing =
                    TankWaitBearing(cutter, {4.1f, 13.1f}, dragon, static_cast<float>(step) * 7.0f * DEG, 16.0f, 4.0f);
                std::vector<Circle> const patch{{Polar(dragon, facing + patchOff * DEG, 22.0f), RADIUS}};
                ClumpRules offered = rules;
                offered.flank = ClumpFlank(cutter, volley, dragon, facing, rules, patch);
                float const clump = ClumpBearing(cutter, volley, dragon, facing, facing + rules.flank, offered);
                moved += std::fabs(offered.flank - rules.flank) > DEG ? 1 : 0;
                Point const tank = Polar(dragon, facing, 16.0f);
                float const tankLead = Lead(cutter, tank, volley.startsIn);
                for (ClumpRow const row : {ClumpRow::Melee, ClumpRow::Ranged, ClumpRow::Shooter})
                    for (uint32_t index = 0; index < 5; ++index)
                    {
                        ClumpPlace const place = PlaceInClump(row, index);
                        Point const spot = ClumpShift(cutter, volley, dragon, facing,
                                                      Polar(dragon, clump + place.off, place.out), rules, patch);
                        float const behind = Turn(cutter.Way() * (Bearing(PIVOT, tank) - Bearing(PIVOT, spot)), 2.0f * PI);
                        ++offers;
                        CHECK(behind > tankLead);
                        CHECK(BeamGap(cutter, spot, volley.startsIn) > 3.3f);
                    }
            }

    CHECK(offers > 10000);
    CHECK(moved > 200);
}

struct CarrierRun
{
    float worstGap = 100.0f;
    float alone = 100.0f;
};

CarrierRun RunACarrier(uint32_t arms, float bearing, float start, uint32_t index, std::vector<Circle> const& gates)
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

        clump = ClumpBearing(early, before, DRAGON, TankBearingAtStart(early, before, DRAGON, tank), clump, rules);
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

        clump = ClumpBearing(cutter, volley, DRAGON, TankBearingAtStart(cutter, volley, DRAGON, tank), clump,
                             rules);
        std::vector<Point> others;
        for (std::size_t i = 0; i < crew.size(); ++i)
            if (i != index)
                others.push_back(Polar(DRAGON, clump + crew[i].off, crew[i].out));

        RimRules rim;
        rim.centre = PIVOT;
        rim.flank = clump;
        if (!chosen || !RimPointServes(cutter, volley, at, slot, SPEED, rim, {}, others))
            slot = RimPointOffGates(cutter, volley, at, SPEED, rim, {}, gates, others);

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
    std::vector<Circle> const exits{{{3156.04f, 568.27f}, 12.0f}, {{3156.04f, 498.27f}, 12.0f}};
    for (uint32_t const arms : {2u, 4u})
        for (float const start : {12.0f, 1.0f, -1.0f, -4.0f})
            for (std::vector<Circle> const& gates : {std::vector<Circle>{}, exits})
            {
                CarrierRun worst;
                worst.alone = 0.0f;
                for (int step = 0; step < 36; ++step)
                    for (uint32_t const index : {0u, 7u, 13u})
                    {
                        CarrierRun const run =
                            RunACarrier(arms, static_cast<float>(step) * 10.0f * DEG, start, index, gates);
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

void TheEmberTankLeavesTheInferno()
{
    for (float const side : {1.0f, -1.0f})
    {
        Point const tank = Polar(DRAGON, PI, 15.0f);
        BallPlace const ball{Polar(DRAGON, PI + side * 112.0f * DEG, 15.0f), DRAGON, 9.5f, 20.0f};
        Point const slot = BallSlotAwayFrom(ball, tank, 3.0f, 5.0f, {}, nullptr, 3.5f);
        CHECK(std::fabs(Distance(slot, ball.centre) - 3.0f) < 0.01f);
        CHECK(std::fabs(Distance(slot, tank) - Distance(ball.centre, tank) - 3.0f) < 0.01f);
        CHECK(Distance(slot, DRAGON) < 18.5f);
        CHECK(OffAngle(Bearing(DRAGON, slot), PI) < 130.0f * DEG);

        std::vector<Circle> const flame{{slot, 4.0f}};
        Point const moved = BallSlotAwayFrom(ball, tank, 3.0f, 5.0f, flame, nullptr, 3.5f);
        CHECK(Clear(moved, flame));
        CHECK(Distance(moved, ball.centre) <= 5.01f);
        CHECK(Distance(moved, DRAGON) <= 20.01f);
    }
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

void AShooterFindsRoomBesideAnInferno()
{
    int tried = 0;
    int found = 0;
    for (float const side : {1.0f, -1.0f})
        for (int step = 0; step < 7; ++step)
            for (float const out : {27.0f, 33.0f})
                for (int around = 0; around < 12; ++around)
                {
                    float const angle = (97.0f + 5.5f * static_cast<float>(step)) * DEG;
                    Point const from = Polar(DRAGON, PI + side * angle, out);
                    Point const inferno = Polar(from, static_cast<float>(around) * 30.0f * DEG, 10.0f);
                    std::vector<Circle> const crowders{{inferno, 12.0f}};
                    Point const aside = ShooterSlot(DRAGON, PI, side, from, crowders, nullptr, 3.5f);
                    ++tried;
                    found += Clear(aside, crowders) && Distance(aside, from) <= 20.0f ? 1 : 0;
                }

    CHECK(found * 20 >= tried * 19);
}

void FewerShootTheWeakerDragon()
{
    for (std::uint32_t step = 5; step <= 10; ++step)
        CHECK(DealersOnTheDragon(step, 6) > 25);

    CHECK(DealersOnTheDragon(4, 9) == 6);
    CHECK(DealersOnTheDragon(4, 3) == 3);
    CHECK(DealersOnTheDragon(3, 9) == 4);
    CHECK(DealersOnTheDragon(0, 2) == 2);
    CHECK(DealersOnTheDragon(4, 0) == 1);
}

void TheInsideSlowsDownWhenTheOutsideDragonGrows()
{
    for (std::uint32_t step = 0; step <= 5; ++step)
        CHECK(DealersToStopInside(step, 7) == 0);

    CHECK(DealersToStopInside(6, 7) == 2);
    CHECK(DealersToStopInside(7, 7) == 5);
    CHECK(DealersToStopInside(10, 7) == 5);
    CHECK(DealersToStopInside(6, 9) == 3);
    CHECK(DealersToStopInside(8, 9) == 6);
    CHECK(DealersToStopInside(6, 3) == 1);
    CHECK(DealersToStopInside(7, 3) == 2);
    for (std::size_t inside = 0; inside < 3; ++inside)
        CHECK(DealersToStopInside(9, inside) == 0);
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
    TheShieldStaysOutAndTheBeaconGoesIn();
    TheGapsMeasureYardsToTheLine();
    AStandingRaidIsCaughtAndAWaitingOneIsNot();
    TheTankIsNeverHit();
    TheDragonIsLedHomeOnceAndStays();
    ATankWithoutTimeStopsTheDragon();
    TheNextVolleyIsNeverCalledLate();
    TheClumpStaysBetweenTheBeams();
    TheClumpHoldsWithTheDragonOffHome();
    AHeldVolleyStillMissesTheClump();
    NobodyWalksBackAfterAVolley();
    MeleeStandBesideHisMouth();
    NobodyWalksThroughAFire();
    OneHealerStandsWhileTheOtherCrosses();
    ALateArrivalGoesRoundTheMeteor();
    ABotInTheWrongGapStaysInIt();
    ABotLeavesItsPatchUnderTheBeams();
    TheClumpLeavesAPatch();
    APatchNeverSendsTheClumpIntoTheTanksGap();
    ACarrierGetsAloneInTime();
    ACarrierKeepsClearInsideTheRing();
    TheMeteorStepsAreTheTables();
    TheBallKeepsOffTheArms();
    TheEmberTankLeavesTheInferno();
    ShootersStayInRangeAndOutOfTheFire();
    AShooterFindsRoomBesideAnInferno();
    TheTankStepsOffAFlame();
    AGripNeverFeedsTheInferno();
    FewerShootTheWeakerDragon();
    TheInsideSlowsDownWhenTheOutsideDragonGrows();
    ABurstWaitsOnlyWhenTheChangeWouldEatIt();
    AHoldNeverCostsAUse();
    std::puts("halion plan: ok");
    return 0;
}
