/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RaidWaitingGeometry.h"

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
using namespace RaidWaitingGeometry;

constexpr KeepOut BOSS{{100.0f, -50.0f}, 26.0f};
constexpr float ROUNDING = 0.01f;

void ALegKeepsItsNearestPointOutside()
{
    CHECK(LegClear({60.0f, -80.0f}, {140.0f, -80.0f}, BOSS));
    CHECK(!LegClear({60.0f, -70.0f}, {140.0f, -70.0f}, BOSS));
    CHECK(LegClear({60.0f, -50.0f}, {70.0f, -50.0f}, BOSS));
    CHECK(!LegClear({100.0f, -50.0f}, {100.0f, -50.0f}, BOSS));
}

void ASpotOutsideTheCircleIsKept()
{
    Point const spot{100.0f, -20.0f};
    Point const place = PlaceOnWay({100.0f, 20.0f}, spot, BOSS);
    CHECK(place.x == spot.x && place.y == spot.y);
}

void ASpotNearTheBossBecomesTheEdgeOnTheWay()
{
    Point const place = PlaceOnWay({100.0f, 20.0f}, {100.0f, -45.0f}, BOSS);
    CHECK(std::abs(place.x - 100.0f) < ROUNDING);
    CHECK(Distance(place, BOSS.centre) >= BOSS.radius);
    CHECK(Distance(place, BOSS.centre) < BOSS.radius + 1.0f);
}

void ABotAlreadyTooCloseStepsStraightOut()
{
    Point const place = PlaceOnWay({110.0f, -50.0f}, {101.0f, -50.0f}, BOSS);
    CHECK(place.x > 126.0f);
    CHECK(std::abs(place.y + 50.0f) < ROUNDING);
}

void EveryDetourArrivesWithoutCuttingTheCircle()
{
    for (int fromStep = 0; fromStep < 72; ++fromStep)
        for (int toStep = 0; toStep < 72; ++toStep)
            for (float fromOut : {26.0f, 27.56f, 28.0f, 45.0f})
                for (float toOut : {26.05f, 33.0f, 60.0f})
                {
                    Point at = Ahead(BOSS.centre, Radians(fromStep * 5.0f), fromOut + ROUNDING);
                    Point const goal = Ahead(BOSS.centre, Radians(toStep * 5.0f), toOut);
                    int legs = 0;
                    while (Distance(at, goal) > ROUNDING)
                    {
                        CHECK(++legs <= 8);
                        Point const next = NextLeg(at, goal, BOSS);
                        CHECK(LegGap(at, next, BOSS.centre) >= BOSS.radius - ROUNDING);
                        at = next;
                    }
                }
}

void DefaultPlacesStayOutsideAndApart()
{
    for (float bearing : {0.0f, 1.3f, 3.0f, -2.2f})
        for (float castRadius : {20.0f, 37.0f, 43.0f})
            for (Seat seat : {Seat::Tank, Seat::Melee, Seat::Caster})
            {
                std::size_t const count = seat == Seat::Tank ? 4 : 20;
                std::vector<Point> places;
                for (std::size_t i = 0; i < count; ++i)
                {
                    Point const place = DefaultPlace(BOSS, bearing, castRadius, seat, i);
                    CHECK(Distance(place, BOSS.centre) >= BOSS.radius);
                    for (Point const& other : places)
                        CHECK(Distance(place, other) >= 2.5f);

                    places.push_back(place);
                }
            }
}

void ARouteIsMeasuredOnEveryLegAndBackToItsStart()
{
    std::vector<Point> const route = {{0.0f, 0.0f}, {100.0f, 0.0f}, {100.0f, 80.0f}};
    CHECK(std::abs(RouteGap({50.0f, -30.0f}, {50.0f, -30.0f}, route) - 30.0f) < ROUNDING);
    CHECK(std::abs(RouteGap({130.0f, 40.0f}, {130.0f, 60.0f}, route) - 30.0f) < ROUNDING);
    CHECK(RouteGap({40.0f, 40.0f}, {60.0f, 40.0f}, route) < ROUNDING);
    CHECK(RouteGap({50.0f, -30.0f}, {50.0f, 30.0f}, route) < ROUNDING);
    CHECK(RouteGap({50.0f, -30.0f}, {50.0f, 30.0f}, {}) > 1000.0f);
}

void TheFrontRowsKeepOffARouteThatRunsPastTheStop()
{
    std::vector<Point> const route = {{BOSS.centre.x - 17.5f, BOSS.centre.y + 0.2f},
                                      {BOSS.centre.x + 2.2f, BOSS.centre.y - 0.8f},
                                      BOSS.centre,
                                      {BOSS.centre.x - 19.0f, BOSS.centre.y - 6.0f},
                                      {BOSS.centre.x - 40.0f, BOSS.centre.y - 60.0f}};
    Point const tooNear = DefaultPlace(BOSS, 0.0f, 37.0f, Seat::Tank, 0);
    CHECK(RouteGap(tooNear, tooNear, route) < BOSS.radius);

    KeepOut const covered = CoverRouteAhead(BOSS, 0.0f, route);
    CHECK(std::abs(covered.radius - (BOSS.radius + 2.2f)) < ROUNDING);
    for (Seat seat : {Seat::Tank, Seat::Melee, Seat::Caster})
        for (std::size_t i = 0; i < 15; ++i)
        {
            Point const place = DefaultPlace(covered, 0.0f, 37.0f, seat, i);
            CHECK(RouteGap(place, place, route) >= BOSS.radius);
        }
}

void ARouteBehindTheStopOrFarAheadMovesNobody()
{
    std::vector<Point> const behind = {BOSS.centre, {BOSS.centre.x + 20.0f, BOSS.centre.y}};
    CHECK(std::abs(CoverRouteAhead(BOSS, RAID_PI, behind).radius - BOSS.radius) < ROUNDING);

    std::vector<Point> const farAhead = {BOSS.centre, {BOSS.centre.x + 60.0f, BOSS.centre.y}};
    CHECK(std::abs(CoverRouteAhead(BOSS, 0.0f, farAhead).radius - BOSS.radius) < ROUNDING);
    CHECK(CoverRouteAhead(BOSS, 0.0f, {}).radius == BOSS.radius);
}

void ACompanionInFrontNoticesTheTankSooner()
{
    KeepOut const boss{{0.0f, 0.0f}, 23.0f};
    Point const tank{40.0f, 0.0f};
    CHECK(NoticedAhead(tank, boss, {}) == 0.0f);
    CHECK(std::abs(NoticedAhead(tank, boss, {{10.0f, 0.0f}}) - 10.0f) < ROUNDING);
    CHECK(NoticedAhead(tank, boss, {{-10.0f, 0.0f}}) == 0.0f);
    CHECK(NoticedAhead(tank, boss, {{10.0f, 24.0f}}) == 0.0f);
    CHECK(std::abs(NoticedAhead(tank, boss, {{30.0f, 0.0f}}) - 17.0f) < ROUNDING);
    CHECK(NoticedAhead({20.0f, 0.0f}, boss, {{10.0f, 0.0f}}) == 0.0f);

    float const aside = NoticedAhead(tank, boss, {{5.0f, 8.7f}});
    CHECK(aside > 3.0f);
    CHECK(aside < 5.0f);
}

void PlacesKeepOffTheBossesCompany()
{
    std::vector<Point> const company = {{BOSS.centre.x + 9.0f, BOSS.centre.y + 4.0f},
                                        {BOSS.centre.x - 6.0f, BOSS.centre.y - 8.0f},
                                        {BOSS.centre.x + 2.0f, BOSS.centre.y - 7.0f}};
    std::vector<Point> const route = CompanyRoute(BOSS.centre, company);
    KeepOut const covered = CoverRouteAhead(BOSS, 0.0f, route);
    CHECK(std::abs(covered.radius - (BOSS.radius + 9.0f)) < ROUNDING);
    for (Seat const seat : {Seat::Tank, Seat::Melee, Seat::Caster})
        for (std::size_t i = 0; i < 9; ++i)
        {
            Point const place = DefaultPlace(covered, 0.0f, 37.0f, seat, i);
            for (Point const& member : company)
                CHECK(Distance(place, member) >= BOSS.radius);
        }

    CHECK(CompanyRoute(BOSS.centre, {}).empty());
    std::vector<Point> const sides = CompanyRoute({0.0f, 0.0f}, {{0.0f, 20.0f}, {20.0f, 0.0f}});
    CHECK(std::abs(RouteGap({10.0f, 10.0f}, {10.0f, 10.0f}, sides) - 10.0f) < ROUNDING);
}

void TheMainTankStandsInFront()
{
    Point const tank = DefaultPlace(BOSS, 0.0f, 37.0f, Seat::Tank, 0);
    CHECK(std::abs(tank.y - BOSS.centre.y) < ROUNDING);
    CHECK(std::abs(tank.x - (BOSS.centre.x + BOSS.radius + TANK_GAP)) < ROUNDING);
    CHECK(DefaultPlace(BOSS, 0.0f, 37.0f, Seat::Melee, 0).x > tank.x);
}
}  // namespace

int main()
{
    ALegKeepsItsNearestPointOutside();
    ASpotOutsideTheCircleIsKept();
    ASpotNearTheBossBecomesTheEdgeOnTheWay();
    ABotAlreadyTooCloseStepsStraightOut();
    EveryDetourArrivesWithoutCuttingTheCircle();
    DefaultPlacesStayOutsideAndApart();
    ARouteIsMeasuredOnEveryLegAndBackToItsStart();
    TheFrontRowsKeepOffARouteThatRunsPastTheStop();
    ARouteBehindTheStopOrFarAheadMovesNobody();
    TheMainTankStandsInFront();
    ACompanionInFrontNoticesTheTankSooner();
    PlacesKeepOffTheBossesCompany();
    std::printf("raid_waiting_geometry_test: OK\n");
    return 0;
}
