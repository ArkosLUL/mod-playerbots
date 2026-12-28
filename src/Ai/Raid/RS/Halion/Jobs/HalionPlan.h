/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONPLAN_H
#define PLAYERBOTS_RSHALIONPLAN_H

// std headers only, tools/nativetest builds this without the server
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <vector>

namespace RsHalionPlan
{
constexpr float PI = 3.14159265f;
constexpr float QUARTER = PI / 2.0f;
constexpr float DEG = PI / 180.0f;

struct Point
{
    float x = 0.0f;
    float y = 0.0f;
};

struct Circle
{
    Point at;
    float radius = 0.0f;
};

inline float Distance(Point a, Point b) { return std::hypot(a.x - b.x, a.y - b.y); }
inline float Bearing(Point from, Point to) { return std::atan2(to.y - from.y, to.x - from.x); }

inline Point Polar(Point from, float bearing, float distance)
{
    return {from.x + distance * std::cos(bearing), from.y + distance * std::sin(bearing)};
}

inline float Turn(float angle, float full)
{
    float const rest = std::fmod(angle, full);
    return rest < 0.0f ? rest + full : rest;
}

inline float Signed(float angle)
{
    float const rest = Turn(angle, 2.0f * PI);
    return rest > PI ? rest - 2.0f * PI : rest;
}

inline float OffAngle(float a, float b) { return std::fabs(Signed(a - b)); }

inline bool Clear(Point at, std::vector<Circle> const& circles)
{
    return std::none_of(circles.begin(), circles.end(),
                        [at](Circle const& circle) { return Distance(at, circle.at) < circle.radius; });
}

enum class Kind : uint8_t
{
    Tank,
    Healer,
    Damage
};

enum class Duty : uint8_t
{
    None = 0,
    PhysicalTank = 1,
    EmberTank = 2,
    TwilightTank = 3,
    OutsideHealer = 4,
    InsideHealer = 5,
    OutsideDamage = 6,
    InsideDamage = 7
};

inline bool IsInsideDuty(Duty duty)
{
    return duty == Duty::TwilightTank || duty == Duty::InsideHealer || duty == Duty::InsideDamage;
}

enum class Fixed : uint8_t
{
    Free,
    Outside,
    Inside
};

struct Member
{
    Kind kind = Kind::Damage;
    uint32_t rank = 0;
    uint32_t standIn = 0;
    Fixed fixed = Fixed::Free;
    Duty held = Duty::None;
};

constexpr uint32_t BEACON_HEALER = 0;
constexpr uint32_t SHIELD_HEALER = 1;

struct RaidSize
{
    bool big = false;
    bool heroic = false;
};

inline std::size_t HealersOutside(std::size_t healers, RaidSize size)
{
    if (healers < 2)
        return 0;

    return size.big && healers > 3 ? 2 : 1;
}

inline std::size_t DamageInside(std::size_t damage, RaidSize size)
{
    if (damage < 2)
        return 0;

    float const share = !size.heroic ? 0.5f : size.big ? 0.41f : 0.4f;
    std::size_t const inside = static_cast<std::size_t>(std::lround(share * static_cast<float>(damage)));
    return std::clamp<std::size_t>(inside, 1, damage - 1);
}

inline std::vector<Duty> Split(std::vector<Member> const& members, RaidSize size)
{
    std::vector<Duty> duty(members.size(), Duty::None);
    for (std::size_t i = 0; i < members.size(); ++i)
        duty[i] = members[i].held;

    auto const pick = [&](Kind kind)
    {
        std::vector<std::size_t> order;
        for (std::size_t i = 0; i < members.size(); ++i)
            if (members[i].kind == kind && duty[i] == Duty::None)
                order.push_back(i);

        std::stable_sort(order.begin(), order.end(),
                         [&](std::size_t a, std::size_t b) { return members[a].rank < members[b].rank; });
        return order;
    };

    std::vector<std::size_t> const tanks = pick(Kind::Tank);
    std::vector<Duty> jobs = {Duty::PhysicalTank, Duty::TwilightTank};
    if (size.big && size.heroic)
        jobs.push_back(Duty::EmberTank);

    std::size_t next = 0;
    for (Duty const job : jobs)
    {
        if (std::find(duty.begin(), duty.end(), job) != duty.end())
            continue;

        std::size_t choice = members.size();
        if (next < tanks.size())
            choice = tanks[next++];
        else
            for (std::size_t j = 0; j < members.size(); ++j)
                if (duty[j] == Duty::None && members[j].standIn &&
                    (choice == members.size() || members[j].standIn > members[choice].standIn))
                    choice = j;

        if (choice != members.size())
            duty[choice] = job;
    }

    for (std::size_t const spare : tanks)
        if (duty[spare] == Duty::None)
            duty[spare] = Duty::OutsideDamage;

    auto const deal = [&](std::vector<std::size_t> const& order, std::size_t first, Fixed firstSide, Duty firstDuty,
                          Duty otherDuty)
    {
        std::size_t open = first;
        for (std::size_t const i : order)
            if (members[i].fixed == firstSide)
            {
                duty[i] = firstDuty;
                open -= open ? 1 : 0;
            }

        for (std::size_t const i : order)
        {
            if (duty[i] != Duty::None)
                continue;

            bool const takes = open && members[i].fixed == Fixed::Free;
            duty[i] = takes ? firstDuty : otherDuty;
            open -= takes ? 1 : 0;
        }
    };

    std::vector<std::size_t> const healers = pick(Kind::Healer);
    deal(healers, HealersOutside(healers.size(), size), Fixed::Outside, Duty::OutsideHealer, Duty::InsideHealer);
    std::vector<std::size_t> const damage = pick(Kind::Damage);
    deal(damage, DamageInside(damage.size(), size), Fixed::Inside, Duty::InsideDamage, Duty::OutsideDamage);

    return duty;
}

struct Arms
{
    Point at;
    float facing = 0.0f;
};

inline float ArmOffset(Arms const& arms, Point p)
{
    Point const from = arms.at;
    float const off = Turn(Bearing(from, p) - arms.facing, QUARTER);
    float const nearest = std::min(off, QUARTER - off);
    return Distance(from, p) * std::sin(nearest);
}

inline float ArmCost(Arms const* arms, Point p, float keep)
{
    return arms ? 10.0f * std::max(0.0f, keep - ArmOffset(*arms, p)) : 0.0f;
}

inline float PathGap(Point from, Point to, Point p)
{
    float const x = to.x - from.x;
    float const y = to.y - from.y;
    float const length = x * x + y * y;
    float const along =
        length > 0.0f ? std::clamp(((p.x - from.x) * x + (p.y - from.y) * y) / length, 0.0f, 1.0f) : 0.0f;
    return Distance({from.x + along * x, from.y + along * y}, p);
}

inline float YardsToClear(Point from, Point to, Circle const& blast, Arms const* arms, float armKeep)
{
    constexpr float STRIDE = 0.5f;
    float const whole = Distance(from, to);
    float const bearing = Bearing(from, to);
    float clear = 0.0f;
    for (float walked = 0.0f; walked < whole; walked += STRIDE)
    {
        Point const at = Polar(from, bearing, walked);
        if (Distance(at, blast.at) < blast.radius || (arms && ArmOffset(*arms, at) < armKeep))
            clear = std::min(walked + STRIDE, whole);
    }

    return clear;
}

inline Point AroundFires(Point from, Point to, std::vector<Circle> const& fires)
{
    constexpr float KEEP = 1.0f;
    constexpr float STRIDE = 20.0f * DEG;
    if (!Clear(from, fires) || !Clear(to, fires))
        return to;

    Circle const* first = nullptr;
    for (Circle const& fire : fires)
        if (PathGap(from, to, fire.at) < fire.radius &&
            (!first || Distance(from, fire.at) < Distance(from, first->at)))
            first = &fire;

    if (!first)
        return to;

    float const here = Bearing(first->at, from);
    float const turn = std::clamp(Signed(Bearing(first->at, to) - here), -STRIDE, STRIDE);
    Point const past = Polar(first->at, here + turn, first->radius + KEEP);
    return Clear(past, fires) ? past : to;
}

inline bool GripLeadsAway(Point ember, Point landing, std::vector<Point> const& infernos)
{
    constexpr float KEEP = 17.0f;
    constexpr float PLAY = 0.1f;
    return std::none_of(infernos.begin(), infernos.end(),
                        [&](Point const& inferno)
                        {
                            float const now = Distance(ember, inferno);
                            return Distance(landing, inferno) < std::max(KEEP, now) ||
                                   PathGap(ember, landing, inferno) < std::min(KEEP, now) - PLAY;
                        });
}

struct BallPlace
{
    Point centre;
    Point dragon;
    float minDragon = 0.0f;
    float maxDragon = 0.0f;
};

inline Point BallSpotNear(BallPlace const& ball, Point want, float radius, std::vector<Circle> const& fires,
                          Arms const* arms, float armKeep)
{
    auto const fits = [&](Point p)
    {
        float const out = Distance(p, ball.dragon);
        return out >= ball.minDragon && out <= ball.maxDragon;
    };

    auto const fine = [&](Point p) { return fits(p) && Clear(p, fires) && (!arms || ArmOffset(*arms, p) >= armKeep); };
    if (fine(want))
        return want;

    Point best = want;
    float bestCost = std::numeric_limits<float>::max();
    for (float out = 0.0f; out <= radius + 0.01f; out += radius / 5.0f)
        for (int step = 0; step < 16; ++step)
        {
            Point const p = Polar(ball.centre, static_cast<float>(step) * PI / 8.0f, out);
            float const cost = Distance(p, want) + (fits(p) ? 0.0f : 100.0f) + (Clear(p, fires) ? 0.0f : 1000.0f) +
                               ArmCost(arms, p, armKeep);
            if (cost < bestCost)
            {
                best = p;
                bestCost = cost;
            }
        }

    return best;
}

inline Point BallSlot(BallPlace const& ball, uint32_t index, uint32_t count, bool melee, float radius,
                      std::vector<Circle> const& fires, Arms const* arms, float armKeep)
{
    float const golden = 2.39996323f;
    float const share = (static_cast<float>(index) + 0.5f) / static_cast<float>(std::max<uint32_t>(count, 1));
    Point want = Polar(ball.centre, golden * static_cast<float>(index), radius * std::sqrt(share));
    float const inward = Bearing(ball.centre, ball.dragon);
    if ((std::cos(Bearing(ball.centre, want) - inward) >= 0.0f) != melee)
        want = {2.0f * ball.centre.x - want.x, 2.0f * ball.centre.y - want.y};

    return BallSpotNear(ball, want, radius, fires, arms, armKeep);
}

inline Point BallSlotAwayFrom(BallPlace const& ball, Point from, float past, float radius,
                              std::vector<Circle> const& fires, Arms const* arms, float armKeep)
{
    return BallSpotNear(ball, Polar(ball.centre, Bearing(from, ball.centre), past), radius, fires, arms, armKeep);
}

inline Point TankStep(Arms const& meteor, Point dragon, Point ball, Point from, float radius)
{
    constexpr float NEAREST = 7.5f;
    constexpr float FARTHEST = 19.5f;

    float const facing = Bearing(dragon, meteor.at);
    float const ballSide = Signed(Bearing(dragon, ball) - facing) < 0.0f ? -1.0f : 1.0f;
    float const inner = facing + PI + ballSide * PI / 4.0f;

    Point best = Polar(meteor.at, inner, radius);
    float bestCost = std::numeric_limits<float>::max();
    for (int step = 0; step < 72; ++step)
    {
        float const bearing = static_cast<float>(step) * 5.0f * DEG;
        Point const p = Polar(meteor.at, bearing, radius);
        float const out = Distance(p, dragon);
        float const swing = Signed(Bearing(dragon, p) - facing) * ballSide;
        float const cost = (out < NEAREST ? 40.0f * (NEAREST - out) : 0.0f) +
                           (out > FARTHEST ? 40.0f * (out - FARTHEST) : 0.0f) + (swing > 0.0f ? 200.0f * swing : 0.0f) +
                           12.0f * std::max(0.0f, 6.0f - ArmOffset(meteor, p)) + 4.0f * OffAngle(bearing, inner) +
                           0.2f * Distance(p, from);
        if (cost < bestCost)
        {
            best = p;
            bestCost = cost;
        }
    }

    return best;
}

inline Point ShooterSlot(Point dragon, float facing, float side, Point from, std::vector<Circle> const& fires,
                         Arms const* arms, float armKeep)
{
    constexpr float NEAREST = 27.0f;
    constexpr float FARTHEST = 33.0f;
    constexpr float FRONT = 97.0f * DEG;
    constexpr float BACK = 130.0f * DEG;
    constexpr float OTHER_FLANK = 15.0f;

    Point best = Polar(dragon, facing + side * QUARTER, NEAREST);
    float bestCost = std::numeric_limits<float>::max();
    for (float const way : {side, -side})
        for (int ring = 0; ring < 4; ++ring)
            for (int step = 0; step < 7; ++step)
            {
                float const out = NEAREST + (FARTHEST - NEAREST) * static_cast<float>(ring) / 3.0f;
                float const angle = FRONT + (BACK - FRONT) * static_cast<float>(step) / 6.0f;
                Point const p = Polar(dragon, facing + way * angle, out);
                float const cost = Distance(p, from) + (way == side ? 0.0f : OTHER_FLANK) +
                                   (Clear(p, fires) ? 0.0f : 1000.0f) + ArmCost(arms, p, armKeep);
                if (cost < bestCost)
                {
                    best = p;
                    bestCost = cost;
                }
            }

    return best;
}

inline Point ShiftStand(Point dragon, Point stand, std::vector<Circle> const& fires, Arms const* arms, float armKeep)
{
    constexpr float STEP = 5.0f * DEG;
    constexpr int STEPS = 6;

    float const bearing = Bearing(dragon, stand);
    float const out = Distance(dragon, stand);
    Point best = stand;
    float bestCost = std::numeric_limits<float>::max();
    for (int step = -STEPS; step <= STEPS; ++step)
    {
        Point const p = Polar(dragon, bearing + STEP * static_cast<float>(step), out);
        float const cost =
            static_cast<float>(std::abs(step)) + (Clear(p, fires) ? 0.0f : 1000.0f) + ArmCost(arms, p, armKeep);
        if (cost < bestCost)
        {
            best = p;
            bestCost = cost;
        }
    }

    return best;
}

inline std::size_t StaysOut(std::vector<Member> const& members, std::vector<Duty> const& duty)
{
    auto const healer = [&](std::size_t i, uint32_t rank)
    { return members[i].kind == Kind::Healer && members[i].rank == rank; };
    bool beacon = false;
    for (std::size_t i = 0; i < members.size(); ++i)
        beacon = beacon || healer(i, BEACON_HEALER);

    std::size_t best = members.size();
    for (std::size_t i = 0; i < members.size(); ++i)
    {
        if (beacon && healer(i, SHIELD_HEALER))
            return i;

        if (duty[i] == Duty::OutsideHealer && (best == members.size() || members[i].rank < members[best].rank))
            best = i;
    }

    return best;
}

struct Cutter
{
    Point pivot;
    float bearing = 0.0f;
    float rate = 0.0f;
    uint32_t arms = 2;

    float Spacing() const { return 2.0f * PI / static_cast<float>(std::max<uint32_t>(arms, 1)); }
    float Way() const { return rate > 0.0f ? 1.0f : -1.0f; }
};

inline float Lead(Cutter const& cutter, float spacing, Point p, float seconds)
{
    float const arm = cutter.bearing + cutter.rate * seconds;
    return Turn(cutter.Way() * (Bearing(cutter.pivot, p) - arm), spacing);
}

inline float Lead(Cutter const& cutter, Point p, float seconds) { return Lead(cutter, cutter.Spacing(), p, seconds); }

inline float ArmGap(float out, float angle) { return angle >= QUARTER ? out : out * std::sin(angle); }

inline float BehindGap(Cutter const& cutter, Point p, float seconds)
{
    return ArmGap(Distance(cutter.pivot, p), Lead(cutter, p, seconds));
}

inline float AheadGap(Cutter const& cutter, Point p, float seconds)
{
    return ArmGap(Distance(cutter.pivot, p), cutter.Spacing() - Lead(cutter, p, seconds));
}

inline float BeamGap(Cutter const& cutter, Point p, float seconds)
{
    return std::min(BehindGap(cutter, p, seconds), AheadGap(cutter, p, seconds));
}

struct Volley
{
    float startsIn = 0.0f;
    float endsIn = 0.0f;
};

inline bool Fires(Volley const& volley, float seconds)
{
    return seconds >= volley.startsIn && seconds <= volley.endsIn;
}

inline uint32_t NextShot(uint32_t shotMs, uint32_t dueMs, uint32_t castFromMs, uint32_t castToMs)
{
    constexpr uint32_t EVERY_MS = 29000;
    constexpr uint32_t HELD_MS = 500;
    bool const held = castToMs && shotMs - castToMs <= HELD_MS;
    return (held ? std::clamp(dueMs, castFromMs, shotMs) : shotMs) + EVERY_MS;
}

inline bool WalkMeetsBeam(Cutter const& cutter, Volley const& volley, Point from, Point to, float speed, float keep,
                          float stay)
{
    constexpr float STEP = 0.1f;
    float const length = Distance(from, to);
    float const walk = length / std::max(speed, 0.1f);
    for (float t = 0.0f; t <= walk + stay; t += STEP)
    {
        if (!Fires(volley, t))
            continue;

        float const share = walk > 0.0f ? std::min(t / walk, 1.0f) : 1.0f;
        Point const p = {from.x + (to.x - from.x) * share, from.y + (to.y - from.y) * share};
        if (BeamGap(cutter, p, t) < keep)
            return true;
    }

    return false;
}

inline float GapLasts(Cutter const& cutter, Volley const& volley, Point p, float keep, float horizon)
{
    constexpr float STEP = 0.1f;
    for (float t = 0.0f; t < horizon; t += STEP)
        if (Fires(volley, t) && BeamGap(cutter, p, t) < keep)
            return t;

    return horizon;
}

inline Point InGap(Cutter const& cutter, Point p, float lead, float seconds, float out)
{
    float const now = Lead(cutter, p, seconds);
    return Polar(cutter.pivot, Bearing(cutter.pivot, p) + cutter.Way() * (lead - now), out);
}

struct TankWalk
{
    bool moves = false;
    float bearing = 0.0f;
};

constexpr float TANK_REST_LEAD = 47.0f * DEG;
constexpr float TANK_WAIT_LEAD = 58.0f * DEG;
constexpr float VOLLEY_KNOWN = 40.0f;

inline float TankBearingAtStart(Cutter const& cutter, Volley const& volley, Point dragon, Point tank)
{
    if (volley.startsIn <= 0.0f || volley.startsIn > VOLLEY_KNOWN)
        return Bearing(dragon, tank);

    float const lead = Lead(cutter, QUARTER, tank, volley.startsIn);
    float const step = cutter.Way() * std::max(TANK_REST_LEAD - lead, 0.0f);
    return Bearing(dragon, Polar(cutter.pivot, Bearing(cutter.pivot, tank) + step, Distance(cutter.pivot, tank)));
}

inline TankWalk FollowGap(Cutter const& cutter, Volley const& volley, Point dragon, Point tank, float out, float early,
                          float ahead)
{
    constexpr float STRIDE = 2.0f * DEG;
    constexpr float TURN_MOST = 10.0f * DEG;
    constexpr float BEAM_AT_HIS_BACK = 17.0f * DEG;
    TankWalk walk;
    walk.bearing = Bearing(dragon, tank);
    if (volley.startsIn > early || volley.endsIn <= 0.0f)
        return walk;

    float const at = std::max(volley.startsIn, 0.0f);
    float const lead = Lead(cutter, QUARTER, tank, at);
    bool const crowded = lead > QUARTER - BEAM_AT_HIS_BACK;
    if (lead > TANK_REST_LEAD && !crowded)
        return walk;

    float const turns = std::fabs(cutter.rate);
    float const rest = TANK_REST_LEAD + std::min({turns * ahead, TURN_MOST, turns * (volley.endsIn - at) + STRIDE});
    float const goal = crowded ? TANK_WAIT_LEAD : rest;
    float const bearing = Bearing(cutter.pivot, tank) + cutter.Way() * (goal - lead);
    walk.moves = true;
    walk.bearing = Bearing(dragon, Polar(cutter.pivot, bearing, out));
    return walk;
}

inline float TankWaitBearing(Cutter const& cutter, Volley const& volley, Point dragon, float bearing, float out,
                             float early)
{
    constexpr float NEAREST = 30.0f * DEG;
    constexpr float FARTHEST = 62.0f * DEG;
    if (volley.startsIn <= early || volley.startsIn > VOLLEY_KNOWN)
        return bearing;

    Point const at = Polar(dragon, bearing, out);
    float const lead = Lead(cutter, QUARTER, at, volley.startsIn);
    if (lead >= NEAREST && lead <= FARTHEST)
        return bearing;

    float const off = TANK_WAIT_LEAD - lead;
    float const ahead = off > QUARTER / 2.0f ? off - QUARTER : off;
    float const turned = Bearing(cutter.pivot, at) + cutter.Way() * ahead;
    return Bearing(dragon, Polar(cutter.pivot, turned, Distance(cutter.pivot, at)));
}

constexpr uint32_t STEP_BEHIND = 4;
constexpr uint32_t STEP_AHEAD = 5;
constexpr uint32_t STEP_FAR_AHEAD = 6;

inline std::size_t DealersOnTheDragon(uint32_t step, std::size_t inside)
{
    constexpr std::size_t MOST_BEHIND = 6;
    constexpr std::size_t MOST_FAR_BEHIND = 4;
    if (step > STEP_BEHIND)
        return std::numeric_limits<std::size_t>::max();

    return std::clamp<std::size_t>(inside, 1, step == STEP_BEHIND ? MOST_BEHIND : MOST_FAR_BEHIND);
}

inline std::size_t DealersToStopInside(uint32_t outsideStep, std::size_t inside)
{
    constexpr std::size_t FEWEST = 3;
    if (outsideStep < STEP_FAR_AHEAD || inside < FEWEST)
        return 0;

    return outsideStep == STEP_FAR_AHEAD ? inside / 3 : (2 * inside + 1) / 3;
}

struct Chaser
{
    Point at;
    float speed = 10.0f;
    bool rests = true;
};

struct Homing
{
    bool leads = false;
    Point to;
};

enum class Steer : uint8_t
{
    Stand,
    Lead,
    Halt
};

inline Point LeadSpot(Point home, Chaser const& dragon, float tankSpeed)
{
    constexpr float CHASES_FROM = 20.0f;
    constexpr float NOTICES = 0.2f;
    constexpr float NEAREST = 8.0f;
    constexpr float FARTHEST = 19.0f;
    float const off = Distance(home, dragon.at);
    float const out = CHASES_FROM - off + tankSpeed * (off / std::max(dragon.speed, 1.0f) - NOTICES);
    return Polar(home, Bearing(dragon.at, home), std::clamp(out, NEAREST, FARTHEST));
}

inline Steer SteerHome(Homing& homing, Point home, float play, Chaser const& dragon, Point tank, float tankSpeed,
                       float calm)
{
    constexpr float PASSES_HOME = 3.0f;
    constexpr float REACHES = 19.0f;
    constexpr float SETTLES = 2.0f;
    float const speed = std::max(tankSpeed, 1.0f);
    float const off = Distance(home, dragon.at);
    bool const strayed = off > play;
    bool const reached = Distance(tank, dragon.at) <= REACHES;
    if (!strayed && (dragon.rests || (reached && off <= PASSES_HOME)))
        homing.leads = false;
    else if (strayed && (dragon.rests || (reached && !homing.leads)))
    {
        Point const to = LeadSpot(home, dragon, speed);
        if (homing.leads || Distance(tank, to) / speed + SETTLES <= calm)
            homing = {true, to};
    }

    if (homing.leads)
        return Steer::Lead;

    return reached && !dragon.rests ? Steer::Halt : Steer::Stand;
}

inline Point AnchorOf(Point anchor, Point home, Chaser const& dragon, Homing const& homing)
{
    constexpr float PLAY = 2.0f;
    constexpr float RUNAWAY = 12.0f;
    if (homing.leads)
        return home;

    return Distance(anchor, dragon.at) > (dragon.rests ? PLAY : RUNAWAY) ? dragon.at : anchor;
}

struct ClumpRules
{
    float out = 20.0f;
    float spread = 14.0f * DEG;
    float flank = 97.0f * DEG;
    float idlePlay = 15.0f * DEG;
    float facePlay = 18.0f * DEG;
    float tailPlay = 5.0f * DEG;
    float behindKeep = 6.0f;
    float aheadKeep = 4.5f;
    float spare = 3.0f * DEG;
    float decide = 5.0f;
    float react = 0.4f;
};

inline float ArmAngle(float keep, float out) { return std::asin(std::clamp(keep / std::max(out, 0.1f), 0.0f, 1.0f)); }

inline float LeadBehindTank(Cutter const& cutter, Point dragon, float facing, Point p, float seconds)
{
    constexpr float TANK_OUT = 16.0f;
    float const spacing = cutter.Spacing();
    if (spacing > QUARTER + DEG)
        return Lead(cutter, p, seconds);

    Point const tank = Polar(dragon, facing, TANK_OUT);
    float const behind = Turn(cutter.Way() * (Bearing(cutter.pivot, tank) - Bearing(cutter.pivot, p)), 2.0f * PI);
    return Lead(cutter, tank, seconds) + spacing - behind;
}

inline float GapBearing(Cutter const& cutter, Volley const& volley, Point dragon, float facing, ClumpRules const& rules)
{
    constexpr int STEPS = 40;

    float const wanted = facing + rules.flank;
    float const at = std::max(volley.startsIn, rules.react);
    float const least = rules.spread + ArmAngle(rules.behindKeep, rules.out);
    float const most = cutter.Spacing() - rules.spread - ArmAngle(rules.aheadKeep, rules.out);
    float const lasts = least + rules.spare + std::fabs(cutter.rate) * (volley.endsIn - at);
    float const aim = std::min(lasts, most - rules.spare);
    float best = wanted;
    float bestCost = std::numeric_limits<float>::max();
    for (int step = 0; step <= STEPS; ++step)
    {
        float const share = static_cast<float>(step) / static_cast<float>(STEPS);
        float const bearing = wanted - rules.facePlay + (rules.facePlay + rules.tailPlay) * share;
        float const there = LeadBehindTank(cutter, dragon, facing, Polar(dragon, bearing, rules.out), at);
        float const missed = std::max({least - there, there - most, 0.0f});
        float const cost = missed > 0.0f ? 10.0f + missed : std::fabs(aim - there);
        if (cost < bestCost)
        {
            best = bearing;
            bestCost = cost;
        }
    }

    return Signed(best);
}

inline float ClumpBearing(Cutter const& cutter, Volley const& volley, Point dragon, float facing, float current,
                          ClumpRules const& rules)
{
    float const wanted = facing + rules.flank;
    if (volley.startsIn > rules.decide || volley.endsIn <= 0.0f)
        return OffAngle(current, wanted) <= rules.idlePlay ? current : Signed(wanted);

    float const at = std::max(volley.startsIn, rules.react);
    float const least = rules.spread + ArmAngle(rules.behindKeep, rules.out);
    float const most = cutter.Spacing() - rules.spread - ArmAngle(rules.aheadKeep, rules.out);
    float const now = LeadBehindTank(cutter, dragon, facing, Polar(dragon, current, rules.out), at);
    float const off = Signed(current - wanted);
    bool const holds = off >= -rules.facePlay && off <= rules.tailPlay && now >= least && now <= most;
    return holds ? current : GapBearing(cutter, volley, dragon, facing, rules);
}

inline bool FitsBehindTank(Cutter const& cutter, Volley const& volley, Point dragon, float facing, Point p)
{
    constexpr float KEEP = 3.4f;
    float const arm = ArmAngle(KEEP, Distance(cutter.pivot, p));
    float const lead = LeadBehindTank(cutter, dragon, facing, p, std::max(volley.startsIn, 0.0f));
    return lead >= arm && lead <= cutter.Spacing() - arm;
}

enum class ClumpRow : uint8_t
{
    Melee,
    Ranged,
    Shooter
};

struct ClumpPlace
{
    float off = 0.0f;
    float out = 0.0f;
};

inline ClumpPlace PlaceInClump(ClumpRow row, uint32_t index)
{
    constexpr float COLUMN = 6.0f * DEG;
    constexpr float MELEE_COLUMN = 4.0f * DEG;
    constexpr float MELEE_TAILWARD = 2.0f * DEG;
    constexpr float NEAREST = 14.5f;
    constexpr float ROW = 2.5f;
    constexpr float SHOOTER_OUT = 27.5f;
    constexpr float COLUMNS[5] = {0.0f, -1.0f, 1.0f, -2.0f, 2.0f};

    if (row == ClumpRow::Shooter)
        return {COLUMN * COLUMNS[index % 3], SHOOTER_OUT};

    float const back = static_cast<float>(std::min<uint32_t>(index / 5, 2));
    float const line = row == ClumpRow::Melee ? back : 4.0f - back;
    float const column = COLUMNS[index % 5];
    return {row == ClumpRow::Melee ? MELEE_COLUMN * column + MELEE_TAILWARD : COLUMN * column, NEAREST + ROW * line};
}

inline float ClumpFlank(Cutter const& cutter, Volley const& volley, Point dragon, float facing, ClumpRules const& rules,
                        std::vector<Circle> const& hazards)
{
    constexpr float OFFERS[5] = {0.0f, -15.0f, 15.0f, -25.0f, 25.0f};
    constexpr std::size_t WRONG_GAP = 100;
    bool const fires = volley.startsIn <= VOLLEY_KNOWN && volley.endsIn > 0.0f;

    float best = rules.flank;
    std::size_t fewest = std::numeric_limits<std::size_t>::max();
    for (float const offer : OFFERS)
    {
        ClumpRules offered = rules;
        offered.flank = rules.flank + offer * DEG;
        float const parked = fires ? GapBearing(cutter, volley, dragon, facing, offered) : 0.0f;
        std::size_t hit = 0;
        for (ClumpRow const row : {ClumpRow::Melee, ClumpRow::Ranged, ClumpRow::Shooter})
            for (uint32_t index = 0; index < 5; ++index)
            {
                ClumpPlace const place = PlaceInClump(row, index);
                hit += Clear(Polar(dragon, facing + offered.flank + place.off, place.out), hazards) ? 0 : 1;
                if (fires &&
                    !FitsBehindTank(cutter, volley, dragon, facing, Polar(dragon, parked + place.off, place.out)))
                    hit += WRONG_GAP;
            }

        if (hit < fewest)
        {
            best = offered.flank;
            fewest = hit;
        }
    }

    return best;
}

inline Point ClumpShift(Cutter const& cutter, Volley const& volley, Point dragon, float facing, Point place,
                        ClumpRules const& rules, std::vector<Circle> const& hazards)
{
    constexpr float NEAREST = 12.0f;
    constexpr float FARTHEST = 28.0f;
    constexpr float ROW = 2.0f;
    constexpr float COLUMN = 5.0f;
    constexpr float FACE_KEEP = 45.0f;
    constexpr float TAIL_KEEP = 130.0f;
    constexpr float IN_FIRE = 1000.0f;
    bool const fires = volley.startsIn <= rules.decide && volley.endsIn > 0.0f;
    auto const fits = [&](Point p) { return !fires || FitsBehindTank(cutter, volley, dragon, facing, p); };
    bool const serves = fits(place);
    if (serves && Clear(place, hazards))
        return place;

    Point best = place;
    float bestWay = serves ? IN_FIRE : std::numeric_limits<float>::max();
    for (float off = FACE_KEEP; off <= TAIL_KEEP; off += COLUMN)
        for (float out = NEAREST; out <= FARTHEST; out += ROW)
        {
            Point const p = Polar(dragon, facing + off * DEG, out);
            float const way = Distance(p, place) + (Clear(p, hazards) ? 0.0f : IN_FIRE);
            if (fits(p) && way < bestWay)
            {
                best = p;
                bestWay = way;
            }
        }

    return best;
}

inline Point HoldInGap(Cutter const& cutter, Point from, float seconds)
{
    constexpr float NEAREST = 8.0f;
    constexpr float FARTHEST = 34.0f;
    constexpr float BEHIND_KEEP = 5.5f;
    constexpr float AHEAD_KEEP = 4.0f;
    constexpr float STRIDE = 12.0f * DEG;

    float const out = std::clamp(Distance(cutter.pivot, from), NEAREST, FARTHEST);
    float const least = ArmAngle(BEHIND_KEEP, out);
    float const most = cutter.Spacing() - ArmAngle(AHEAD_KEEP, out);
    float const now = Lead(cutter, from, seconds);
    float const goal = now < least ? std::min(least + STRIDE, most) : std::min(now, most);
    return InGap(cutter, from, goal, seconds, out);
}

inline Point ClumpStep(Cutter const& cutter, Volley const& volley, Point from, Point place, float speed)
{
    constexpr float WALK_KEEP = 3.4f;
    constexpr float STAY = 0.8f;
    constexpr float AIM = 0.6f;
    return WalkMeetsBeam(cutter, volley, from, place, speed, WALK_KEEP, STAY)
               ? HoldInGap(cutter, from, std::max(volley.startsIn, AIM))
               : place;
}

inline Point StepOutOfFire(Cutter const& cutter, Volley const& volley, Point dragon, float facing, Point from,
                           Point to, float speed, std::vector<Circle> const& fires)
{
    constexpr float WALK_KEEP = 3.4f;
    constexpr float STAY = 0.8f;
    constexpr float NEAREST = 10.0f;
    constexpr float FARTHEST = 38.0f;
    constexpr float ROW = 2.0f;
    constexpr int COLUMNS = 72;
    constexpr float REACH = 20.0f;
    constexpr float FACE_KEEP = 45.0f * DEG;
    constexpr float TAIL_KEEP = 130.0f * DEG;
    if (Clear(from, fires) || Clear(to, fires))
        return to;

    float const beamsFor = std::max(volley.endsIn, 0.0f);
    float const off = OffAngle(Bearing(dragon, from), facing);
    auto const flanks = [&](Point p)
    {
        float const there = OffAngle(Bearing(dragon, p), facing);
        return there >= std::min(FACE_KEEP, off) && there <= std::max(TAIL_KEEP, off);
    };
    Point best = to;
    float bestCost = std::numeric_limits<float>::max();
    for (float out = NEAREST; out <= FARTHEST; out += ROW)
        for (int column = 0; column < COLUMNS; ++column)
        {
            Point const p = Polar(cutter.pivot, static_cast<float>(column) * 2.0f * PI / COLUMNS, out);
            float const way = Distance(from, p);
            if (way > REACH || way >= bestCost || !Clear(p, fires) || !flanks(p) ||
                WalkMeetsBeam(cutter, volley, from, p, speed, WALK_KEEP, STAY))
                continue;

            float const cost = way + beamsFor - GapLasts(cutter, volley, p, WALK_KEEP, beamsFor);
            if (cost < bestCost)
            {
                best = p;
                bestCost = cost;
            }
        }

    return best;
}

struct Lull
{
    float startsIn = 0.0f;
    float lasts = 0.0f;
};

inline bool BurstWasted(Lull const& lull, bool holding)
{
    constexpr float BURST_LASTS = 15.0f;
    constexpr float BEGIN = 3.0f;
    constexpr float KEEP = 1.0f;
    return std::min(BURST_LASTS - lull.startsIn, lull.lasts) >= (holding ? KEEP : BEGIN);
}

inline bool DelayCostsUse(float delay, float left, float cooldown)
{
    if (delay >= left)
        return true;

    return cooldown > 0.0f && std::floor((left - delay) / cooldown) < std::floor(left / cooldown);
}

struct RimRules
{
    Point centre;
    float flank = 0.0f;
    float nearest = 32.0f;
    float farthest = 40.0f;
    float beamOut = 35.0f;
    float crowd = 14.0f;
    float beamKeep = 5.0f;
    float stay = 2.0f;
};

inline bool RimPointHolds(Cutter const& cutter, Volley const& volley, Point p, float after, float seconds, float keep)
{
    for (float t = after; t <= after + seconds; t += 0.25f)
        if (Fires(volley, t) && BeamGap(cutter, p, t) < keep)
            return false;

    return true;
}

inline bool RimPointServes(Cutter const& cutter, Volley const& volley, Point from, Point p, float speed,
                           RimRules const& rules, std::vector<Circle> const& hazards, std::vector<Point> const& others)
{
    constexpr float WALK_KEEP = 3.8f;
    constexpr float HOLDS = 0.7f;
    float const walk = Distance(from, p) / std::max(speed, 0.1f);
    return Distance(rules.centre, p) >= rules.nearest - 0.5f && Clear(p, hazards) &&
           RimPointHolds(cutter, volley, p, walk, HOLDS, rules.beamKeep - 1.0f) &&
           !WalkMeetsBeam(cutter, volley, from, p, speed, WALK_KEEP, 0.0f) &&
           std::none_of(others.begin(), others.end(),
                        [&](Point const& other) { return Distance(other, p) < rules.crowd - 1.0f; });
}

inline Point RimPoint(Cutter const& cutter, Volley const& volley, Point from, float speed, RimRules const& rules,
                      std::vector<Circle> const& hazards, std::vector<Point> const& others)
{
    constexpr float WALK_KEEP = 3.8f;
    constexpr float FLANK_PLAY = 60.0f * DEG;

    Point best = HoldInGap(cutter, from, 0.5f);
    float bestCost = std::numeric_limits<float>::max();
    for (float out = rules.nearest; out <= rules.farthest + 0.1f; out += 2.0f)
        for (int step = 0; step < 48; ++step)
        {
            Point const p = Polar(rules.centre, static_cast<float>(step) * 7.5f * DEG, out);
            float const walk = Distance(from, p) / std::max(speed, 0.1f);
            bool const underBeams = volley.startsIn < walk + rules.stay && volley.endsIn > walk;
            if ((underBeams && out > rules.beamOut + 0.1f) || !Clear(p, hazards))
                continue;

            float crowd = 0.0f;
            for (Point const& other : others)
                crowd = std::max(crowd, rules.crowd - Distance(other, p));

            float const off = OffAngle(Bearing(rules.centre, p), rules.flank);
            float const cost = Distance(from, p) + 5.0f * crowd + 20.0f * std::max(0.0f, off - FLANK_PLAY) +
                               (rules.farthest - out) * 0.5f;
            if (cost < bestCost && RimPointHolds(cutter, volley, p, walk, rules.stay, rules.beamKeep) &&
                !WalkMeetsBeam(cutter, volley, from, p, speed, WALK_KEEP, 0.0f))
            {
                best = p;
                bestCost = cost;
            }
        }

    return best;
}

inline Point RimPointOffGates(Cutter const& cutter, Volley const& volley, Point from, float speed,
                              RimRules const& rules, std::vector<Circle> const& hazards,
                              std::vector<Circle> const& gates, std::vector<Point> const& others)
{
    std::vector<Circle> all = hazards;
    all.insert(all.end(), gates.begin(), gates.end());
    Point const off = RimPoint(cutter, volley, from, speed, rules, all, others);
    return RimPointServes(cutter, volley, from, off, speed, rules, all, others)
               ? off
               : RimPoint(cutter, volley, from, speed, rules, hazards, others);
}
}  // namespace RsHalionPlan

#endif
