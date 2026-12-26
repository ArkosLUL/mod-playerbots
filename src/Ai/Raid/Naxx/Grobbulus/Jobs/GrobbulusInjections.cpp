/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GrobbulusInjections.h"
#include "Creature.h"
#include "GrobbulusState.h"
#include "NaxxSupport.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"
#include <algorithm>
#include <tuple>

namespace NaxxGrobbulus
{
namespace
{
constexpr float BLAST_YARDS = 20.0f;
constexpr float CLEAR_YARDS = 21.0f;
constexpr float SPOT_CLOUD_MARGIN = 4.0f;
constexpr float SPOT_TOLERANCE = 1.5f;
constexpr float AT_SPOT_YARDS = 2.5f;

constexpr uint32 STOPS_AHEAD = 3;
constexpr float STOP_DEGREES = 30.0f;
constexpr float HIS_YARDS = 32.5f;
constexpr float KEEP_STOP_YARDS = 20.0f;

constexpr uint32 BEARINGS = 24;
constexpr float THROUGH_CLOUD_YARDS = 15.0f;
constexpr float PATH_STEP_YARDS = 3.0f;

constexpr uint32 BLAST_FRESH_MS = 5000;

bool CrossesCloud(Player* bot, Point from, Point to)
{
    float const length = Distance(from, to);
    for (float walked = 0.0f; walked < length; walked += PATH_STEP_YARDS)
        if (InCloud(bot, Ahead(from, Bearing(from, to), walked), 0.0f))
            return true;

    return false;
}

std::vector<Point> OthersAt(GrobbulusEncounterState const& state, Player* injected)
{
    std::vector<Point> others;
    for (Player* member : LivingRaiders(injected))
    {
        if (member == injected)
            continue;

        auto const spot = state.spots.find(member->GetGUID());
        others.push_back(spot == state.spots.end() ? At(member)
                                                   : Point{spot->second.GetPositionX(), spot->second.GetPositionY()});
    }
    return others;
}

std::vector<Point> StopsAhead(Player* bot)
{
    std::vector<Point> stops;
    for (uint32 stop = 0; stop <= STOPS_AHEAD; ++stop)
        stops.push_back(Ahead(ROOM_CENTER, HisBearing(bot) + Radians(STOP_DEGREES * stop), HIS_YARDS));

    return stops;
}

float Nearest(std::vector<Point> const& points, Point at)
{
    float nearest = 1000.0f;
    for (Point const& point : points)
        nearest = std::min(nearest, Distance(point, at));

    return nearest;
}

std::optional<Point> SpotFor(GrobbulusEncounterState const& state, Player* injected)
{
    std::vector<Point> spots;
    for (float const yards : {26.0f, 30.0f, 34.0f, 38.0f, 42.0f})
        for (uint32 turn = 0; turn < BEARINGS; ++turn)
            spots.push_back(Ahead(ROOM_CENTER, Radians(turn * 360.0f / BEARINGS), yards));

    Point const own = At(injected);
    std::vector<Point> const others = OthersAt(state, injected);
    std::vector<Point> const stops = StopsAhead(injected);
    auto const dry = [injected](Point at) { return !InCloud(injected, at, SPOT_CLOUD_MARGIN); };
    auto const walk = [injected, own](Point at)
    { return Distance(own, at) + (CrossesCloud(injected, own, at) ? THROUGH_CLOUD_YARDS : 0.0f); };
    std::optional<Point> const clear =
        CheapestStand(spots, walk,
                      [&](Point at)
                      {
                          return Nearest(others, at) >= CLEAR_YARDS && Nearest(stops, at) >= KEEP_STOP_YARDS && dry(at);
                      });
    return clear ? clear : CheapestStand(spots, [&others](Point at) { return -Nearest(others, at); }, dry);
}

bool StandsClear(Player* patient)
{
    std::optional<Stand> const spot = SpotOf(patient);
    if (spot && Distance(At(patient), spot->at) > AT_SPOT_YARDS)
        return false;

    std::vector<Player*> const raid = LivingRaiders(patient);
    return std::none_of(raid.begin(), raid.end(),
                        [patient](Player* member)
                        { return member != patient && Distance(At(member), At(patient)) < CLEAR_YARDS; });
}
}

std::optional<Stand> SpotOf(Player* bot)
{
    GrobbulusEncounterState const& state = GrobbulusStateOf(bot);
    auto const spot = state.spots.find(bot->GetGUID());
    return spot == state.spots.end()
               ? std::nullopt
               : std::optional<Stand>({{spot->second.GetPositionX(), spot->second.GetPositionY()}, SPOT_TOLERANCE, true,
                                       FLOOR_Z});
}

Player* InjectionToCure(Player* bot)
{
    if (!Fighting(bot) || GrobbulusStateOf(bot).injected.empty())
        return nullptr;

    std::vector<Player*> const raid = LivingRaiders(bot);
    std::vector<Player*> patients = raid;
    std::erase_if(patients, [](Player* member) { return !Injected(member) || !StandsClear(member); });
    std::sort(patients.begin(), patients.end(),
              [](Player* lhs, Player* rhs)
              {
                  return std::make_tuple(StandsOff(lhs), lhs->GetGUID()) <
                         std::make_tuple(StandsOff(rhs), rhs->GetGUID());
              });
    for (Player* patient : patients)
        if (Player* curer = Lowest(raid,
                                   [patient](Player* member)
                                   {
                                       return IsDutyBot(member) && !PlayerbotAI::IsTank(member) &&
                                              DiseaseCure(member, patient);
                                   },
                                   [](Player* member)
                                   { return std::make_tuple(!PlayerbotAI::IsHeal(member), member->GetGUID()); }))
            return curer == bot ? patient : nullptr;

    return nullptr;
}

bool CureInjection(Player* bot)
{
    Player* patient = InjectionToCure(bot);
    return patient && AiOf(bot)->CastSpell(DiseaseCure(bot, patient), patient);
}

bool RaidLowAfterBlast(Player* bot)
{
    uint32 const blast = GrobbulusStateOf(bot).raidBlastMs;
    return Fighting(bot) && blast && getMSTimeDiff(blast, getMSTime()) < BLAST_FRESH_MS &&
           LowRaidCover(bot) != RaidCover::None;
}

void UpdateInjections(GrobbulusEncounterState& state, Player* bot)
{
    std::vector<ObjectGuid> injected;
    for (Player* member : LivingRaiders(bot))
    {
        ObjectGuid const guid = member->GetGUID();
        if (Injected(member))
        {
            injected.push_back(guid);
            std::optional<Point> const spot =
                IsDutyBot(member) && !state.spots.count(guid) ? SpotFor(state, member) : std::nullopt;
            if (spot)
                state.spots[guid] = Position(spot->x, spot->y, FLOOR_Z);
        }
        else if (std::find(state.injected.begin(), state.injected.end(), guid) != state.injected.end() &&
                 Nearest(OthersAt(state, member), At(member)) <= BLAST_YARDS)
            state.raidBlastMs = getMSTime();
    }

    for (ObjectGuid const guid : state.injected)
        if (std::find(injected.begin(), injected.end(), guid) == injected.end())
            state.spots.erase(guid);
    state.injected = injected;
}
}
