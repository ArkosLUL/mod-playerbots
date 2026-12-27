/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingWayOut.h"
#include "Creature.h"
#include "LichKingClock.h"
#include "LichKingRound.h"
#include "LichKingSight.h"
#include "LichKingSpirits.h"
#include "LichKingStands.h"
#include "LichKingTraps.h"
#include "LichKingWalks.h"
#include "Player.h"
#include "Timer.h"
#include <algorithm>
#include <iterator>

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr uint32 WATCH_MS = 22000;
constexpr uint32 SPARE_MS = 2000;
constexpr uint32 SHOCKWAVE_EVERY_MS = 20000;
constexpr uint32 SHOCKWAVE_AHEAD_MS = 8000;
constexpr uint32 SHOCKWAVE_WAIT_MS = 6000;

constexpr uint32 ROUTE_EVERY_MS = 1000;
constexpr float ROUTE_RADII[] = {15.0f, 25.0f, 35.0f, 45.0f, 55.0f};
constexpr float ROUTE_TURN_DEG = 30.0f;
constexpr float ROUTE_MOST = 100.0f;
constexpr float ROUTE_STEP = 2.0f;
constexpr float ROUTE_TRAIL = 3.0f;
constexpr float ROUTE_SHARD = 7.5f;
constexpr float ROUTE_GOAL_R = 61.0f;
constexpr float ROUTE_PAST = 16.0f;
constexpr float SWEPT_COST = 6.0f;
constexpr float ALONE_COST = 15.0f;
constexpr float HEALED_WITHIN = 38.0f;
constexpr float CALMED_WITHIN = 34.0f;
constexpr float FRONT_REACH = 23.5f;
constexpr float FRONT_INSIDE = 2.0f;
constexpr float FRONT_COS = 0.5f;

struct WayCrowd
{
    std::vector<Position> all;
    std::vector<Position> healers;
    std::vector<Position> hunters;
};

bool InFront(Position const& add, Position const& tank, Position const& spot)
{
    float const away = add.GetExactDist2d(spot);
    if (away <= FRONT_INSIDE || away > FRONT_REACH)
        return away <= FRONT_INSIDE;

    float const along = (tank.GetPositionX() - add.GetPositionX()) * (spot.GetPositionX() - add.GetPositionX()) +
                        (tank.GetPositionY() - add.GetPositionY()) * (spot.GetPositionY() - add.GetPositionY());
    return along > FRONT_COS * away * add.GetExactDist2d(tank);
}

bool OutOfReach(std::vector<Position> const& helpers, Position const& spot, float reach)
{
    return !helpers.empty() && std::none_of(helpers.begin(), helpers.end(), [&](Position const& helper)
                                            { return helper.GetExactDist2d(spot) <= reach; });
}

float WayCost(Position const& from, Position const& to, WayCrowd const& crowd)
{
    float cost = 0.0f;
    float const way = from.GetExactDist2d(to);
    for (float walked = ROUTE_STEP; walked <= way; walked += ROUTE_STEP)
    {
        Position const tank = Toward(from, to, walked);
        Position const add = Toward(from, to, walked - ROUTE_TRAIL);
        cost += SWEPT_COST * static_cast<float>(std::count_if(crowd.all.begin(), crowd.all.end(),
                                                              [&](Position const& spot)
                                                              { return InFront(add, tank, spot); }));
        cost += OutOfReach(crowd.healers, tank, HEALED_WITHIN) ? ALONE_COST : 0.0f;
        cost += OutOfReach(crowd.hunters, add, CALMED_WITHIN) ? ALONE_COST : 0.0f;
    }

    return cost;
}

void PickRoute(LkState& st, Player* tank, std::vector<Player*> const& members, bool leads)
{
    WayCrowd crowd;
    if (leads)
        for (Player* member : members)
        {
            if (member == tank || !member->IsAlive() || member->GetVehicle())
                continue;

            crowd.all.push_back(member->GetPosition());
            if (IsLkHealer(member))
                crowd.healers.push_back(member->GetPosition());
            if (member->getClass() == CLASS_HUNTER)
                crowd.hunters.push_back(member->GetPosition());
        }

    Position const from = tank->GetPosition();
    FloorContext const ctx = FloorContextOf(tank);
    bool found = false;
    float least = 0.0f;
    auto const consider = [&](uint8 gap, float risk, float yards, Position const* via)
    {
        float const cost = risk + yards;
        if (found && cost >= least)
            return;

        found = true;
        least = cost;
        st.out.gap = gap;
        st.out.yards = yards;
        st.out.through = via != nullptr;
        if (via)
            st.out.via = *via;
    };

    for (uint8 const gap : {FREE_GAP, HOLDER_GAP})
    {
        Position const goal = GapSpot(st.winterDeg.Get(), gap, ROUTE_GOAL_R);
        consider(gap, WayCost(from, goal, crowd), from.GetExactDist2d(goal), nullptr);
        if (!leads)
            continue;

        for (float const r : ROUTE_RADII)
            for (float deg = 0.0f; deg < 360.0f; deg += ROUTE_TURN_DEG)
            {
                Position const via = PolarSpot({deg, r});
                float const yards = from.GetExactDist2d(via) + via.GetExactDist2d(goal);
                if (yards >= ROUTE_MOST || yards >= least || ShardNear(via, ROUTE_SHARD) ||
                    NearestTrap(st, via) < TRAP_CLEAR + PARK ||
                    !FloorAccepts(tank, via.GetPositionX(), via.GetPositionY(), ctx) ||
                    !SegmentClearOfTraps(st, from, via) || !SegmentClearOfTraps(st, via, goal))
                    continue;

                consider(gap, WayCost(from, via, crowd) + WayCost(via, goal, crowd), yards, &via);
            }
    }
}

bool ShockwaveNear(LkState const& st, uint32 now)
{
    bool const waited = getMSTimeDiff(st.out.earlyMs, now) >= SHOCKWAVE_WAIT_MS;
    return std::any_of(st.adds.begin(), st.adds.end(),
                       [&](AddInfo const& add)
                       {
                           return add.entry == NPC_LK_SHAMBLING_HORROR && add.victim == st.freeTank &&
                                  (add.shocking || (!waited && getMSTimeDiff(add.shockMs, now) + SHOCKWAVE_AHEAD_MS >=
                                                                   SHOCKWAVE_EVERY_MS));
                       });
}

void SendTank(LkState& st, Player* bot, std::vector<Player*> const& members, uint32 seventyMs, uint32 landsMs,
              uint32 now)
{
    Player* tank = PlayerOf(bot, st.freeTank);
    if (!tank || !IsLkDutyBot(tank) || st.freeTank == st.holder || UnableToAct(tank))
        return;

    if (st.out.tank)
    {
        st.out.through = st.out.through && tank->GetExactDist2d(st.out.via) > UNPARK &&
                         NearestTrap(st, st.out.via) >= TRAP_CLEAR;
        return;
    }

    ShamblingWork const work = ShamblingsFor(st, tank);
    if (!st.out.routeMs || getMSTimeDiff(st.out.routeMs, now) >= ROUTE_EVERY_MS)
    {
        st.out.routeMs = now;
        PickRoute(st, tank, members, work.own != nullptr);
    }

    Position const goal = GapSpot(st.winterDeg.Get(), st.out.gap, ROUTE_GOAL_R);
    uint32 const outMs =
        st.out.through ? RunMs(tank, std::max(0.0f, st.out.yards - ROUTE_PAST)) : ExitRunMs(tank, goal);
    bool const early = work.own && !work.rising && !work.loose && RunMs(tank, st.out.yards) >= seventyMs;
    if (early && !st.out.earlyMs)
        st.out.earlyMs = now;

    if ((!early || ShockwaveNear(st, now)) && outMs + SPARE_MS < seventyMs + landsMs)
        return;

    st.out.tank = st.freeTank;
    if (work.own)
        for (auto const& [healer, held] : st.tankHealerOf)
            if (held == st.freeTank)
                st.out.healer = healer;
}

void SendGroups(LkState& st, std::vector<Player*> const& members, uint32 seventyMs, uint32 landsMs)
{
    uint32 needed[WINTER_GROUPS] = {};
    for (Player* member : members)
    {
        auto const itr = st.winterSlots.find(member->GetGUID());
        if (itr != st.winterSlots.end() && StandsInCamp(member) && !UnableToAct(member))
            needed[itr->second.group] =
                std::max(needed[itr->second.group], ExitRunMs(member, WinterSlotSpot(st, itr->second)));
    }

    for (size_t group = 0; group < WINTER_GROUPS; ++group)
        if (needed[group] && needed[group] + SPARE_MS >= seventyMs + landsMs)
            st.out.groups[group] = true;
}
}

void UpdateWayOut(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    bool const winter = st.phase == IccLichKingPhaseId::Winter1;
    if (!boss->IsInCombat() || (!winter && (st.phase != IccLichKingPhaseId::One || (st.winters & WINTER_FIRST))))
        return;

    uint32 const seventyMs = winter ? 0 : SeventyInMs(st, boss->GetHealthPct(), now);
    if (seventyMs > WATCH_MS && !st.out.leftMs)
        return;

    uint32 const outerMs = PlaceOf(st, RingLine::Outer).stepMs;
    if (!st.out.sided || (!winter && !st.out.leftMs && st.out.sideFor != outerMs))
    {
        PickFirstSide(st, bot, boss, members);
        st.out.sided = true;
        st.out.sideFor = outerMs;
        st.out.routeMs = 0;
    }

    if (winter)
    {
        Player* tank = PlayerOf(bot, st.freeTank);
        if (tank && !st.out.routeMs)
        {
            st.out.routeMs = now;
            PickRoute(st, tank, members, false);
        }

        return;
    }

    uint32 const landsMs = WinterLandsInMs(boss);
    SendTank(st, bot, members, seventyMs, landsMs, now);
    SendGroups(st, members, seventyMs, landsMs);
    if (!st.out.leftMs && (st.out.tank || std::any_of(std::begin(st.out.groups), std::end(st.out.groups),
                                                      [](bool left) { return left; })))
        st.out.leftMs = now;
}

bool IsOnWayOut(LkState const& st, Player* bot)
{
    ObjectGuid const own = bot->GetGUID();
    if (own == st.freeTank)
        return own == st.out.tank && own != st.holder;

    auto const itr = st.winterSlots.find(own);
    return itr != st.winterSlots.end() && StandsInCamp(bot) &&
           (own == st.out.healer || st.out.groups[itr->second.group]);
}

void WayOutStand(LkState const& st, LkBotState& bs, Player* bot, StandKind& kind, Position& wanted, std::string& note)
{
    if (bot->GetGUID() != st.freeTank)
    {
        WinterSlot const& slot = st.winterSlots.at(bot->GetGUID());
        kind = StandKind::Winter;
        wanted = WinterSlotSpot(st, slot);
        note = WinterSlotNote(slot);
        return;
    }

    kind = StandKind::Spirit;
    if (!st.out.through)
    {
        wanted = GapStand(st, bs, bot, note);
        return;
    }

    wanted = st.out.via;
    note = "gap way";
}
}
