/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfacePlaces.h"

#include <algorithm>
#include <cmath>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RotfaceKite.h"
#include "Timer.h"

namespace IccRotface
{
namespace
{
constexpr float PLACE_MARGIN = 1.0f + RF_STAND_PARK;
constexpr float PLACE_KEEP_MARGIN = DODGE_TRIGGER + RF_STAND_PARK;
constexpr float SPACING_HEROIC = RF_VILE_GAS_RADIUS + RF_STAND_PARK;
constexpr float SPACING_NORMAL = 5.0f;
constexpr float CROWD_COST = 3.0f;
constexpr float CROWD_STAY = 6.0f;
constexpr float SWITCH_GAIN = 10.0f;
constexpr float NEXT_FLOOD_COST = 15.0f;
constexpr float HEAL_GAP_COST = 3.0f;
constexpr float LONE_KITER_COST = 2.0f;
constexpr float KITER_HEAL_REACH = 38.0f;
constexpr float LONE_HEALER_REACH = 30.0f;
constexpr float KEEP_SLACK = 3.0f;
constexpr float KEEP_SLACK_HUNTER = 0.5f;
constexpr float INNER_BAND = 1.5f;
constexpr float FLOOD_RING = 40.0f;
constexpr float FLOOD_OFF_DEG = 19.0f;
constexpr float OUTER_RADII[] = {16.75f, 18.5f, 20.25f, RF_PLACE_OUT};
constexpr int32 PLACE_BEARINGS = 72;
constexpr int32 KITE_RING_SAMPLES = 36;
constexpr size_t HEALERS_OUT_MIN = 3;
constexpr uint32 OPENING_MS = 10000;

using IcecrownHelpers::IsHealer;
using IcecrownHelpers::IsHeroic;

std::vector<Position> RingPoints(float radius, int32 count)
{
    std::vector<Position> points;
    for (int32 i = 0; i < count; ++i)
        points.push_back(RingPoint(radius, i * 360.0f / count));

    return points;
}

std::vector<Position> const& OuterCandidates()
{
    static std::vector<Position> const points = []()
    {
        std::vector<Position> all;
        for (float radius : OUTER_RADII)
        {
            std::vector<Position> const ring = RingPoints(radius, PLACE_BEARINGS);
            all.insert(all.end(), ring.begin(), ring.end());
        }

        return all;
    }();
    return points;
}

std::vector<Position> const& InnerCandidates()
{
    static std::vector<Position> const points = RingPoints(RF_INNER_RADIUS, PLACE_BEARINGS);
    return points;
}

std::vector<Position> const& KiteRing()
{
    static std::vector<Position> const points = RingPoints(RF_KITE_RADIUS, KITE_RING_SAMPLES);
    return points;
}

bool FloodsNext(RfState const& st, Position const& at)
{
    if (st.lastWetQuadrant < 0)
        return false;

    float const middle = 45.0f + 90.0f * ((st.lastWetQuadrant + 1) % 4);
    return RingPoint(FLOOD_RING, middle - FLOOD_OFF_DEG).GetExactDist2d(at) < RF_FLOOD_RADIUS + PLACE_MARGIN ||
           RingPoint(FLOOD_RING, middle + FLOOD_OFF_DEG).GetExactDist2d(at) < RF_FLOOD_RADIUS + PLACE_MARGIN;
}

char const* LostTo(RfState const& st, Position const& at)
{
    if (WetAt(st, at, RF_FLOOD_RADIUS + PLACE_KEEP_MARGIN))
        return "flood";

    return StickyAt(st, at, RF_STICKY_RADIUS + PLACE_KEEP_MARGIN) ? "sticky" : "range";
}
}

float VileGasPickRange(Player* bot, Creature* boss)
{
    return boss->GetCombatReach() + bot->GetCombatReach() + RF_VILE_GAS_PICK;
}

float VileGasKeep(Player* bot, Creature* boss) { return VileGasPickRange(bot, boss) + RF_VILE_GAS_PICK_MARGIN; }

bool KeepsOuterPlace(RfState const& st, Player* member) { return st.healersOut || !PlayerbotAI::IsHeal(member); }

RfPlacing::RfPlacing(RfState const& st, Player* bot, Creature* boss, std::vector<Player*> const& members)
    : st(st),
      bot(bot),
      boss(boss),
      anchor(boss->GetExactDist2d(ICC_RF_CENTER) <= RF_BOSS_DRIFT + 1.0f ? boss->GetPosition() : ICC_RF_CENTER),
      spacing(IsHeroic(bot) ? SPACING_HEROIC : SPACING_NORMAL),
      kiter(KiterOf(bot, st))
{
    size_t liveHealers = 0;
    std::vector<Player*> ranged;
    for (Player* member : members)
    {
        bool const heals = PlayerbotAI::IsHeal(member);
        if (!member->IsAlive() || !IsDutyBot(member) || IsTankPlayer(member) || IsKiterBot(member, st) ||
            (!heals && !PlayerbotAI::IsRanged(member)))
            continue;

        liveHealers += heals ? 1 : 0;
        if (!IsCarrierBot(member, st) && !st.cureWalk.count(member->GetGUID()) && !IsKiterFreeWalker(member, st))
            (heals ? healers : ranged).push_back(member);
    }

    if (liveHealers == 1 && !healers.empty() && kiter)
        lone = healers.front();

    std::sort(healers.begin(), healers.end(), IccGuidLess());
    std::sort(ranged.begin(), ranged.end(), IccGuidLess());
    holders = healers;
    holders.insert(holders.end(), ranged.begin(), ranged.end());
}

bool RfPlacing::InBand(Player* member, Position const& at, float slack) const
{
    float const out = at.GetExactDist2d(ICC_RF_CENTER);
    if (!KeepsOuterPlace(st, member))
        return std::fabs(out - RF_INNER_RADIUS) <= INNER_BAND + slack;

    return out <= RF_PLACE_OUT + DODGE_TRIGGER && anchor.GetExactDist2d(at) >= VileGasKeep(member, boss) - slack;
}

bool RfPlacing::Usable(Player* member, Position const& at) const
{
    if (!InBand(member, at, 0.0f) || WetAt(st, at, RF_FLOOD_RADIUS + PLACE_MARGIN) ||
        StickyAt(st, at, RF_STICKY_RADIUS + PLACE_MARGIN) ||
        (member == lone && at.GetExactDist2d(kiter) > LONE_HEALER_REACH))
        return false;

    std::vector<Creature*> const oozes = Resolve(bot, st.bigOozes);
    return std::none_of(oozes.begin(), oozes.end(), [&at](Creature* ooze)
                        { return ooze->GetExactDist2d(at) < RF_RADIATING_RADIUS + PLACE_MARGIN; });
}

bool RfPlacing::Kept(Player* member, Position const& at) const
{
    return InBand(member, at, member->getClass() == CLASS_HUNTER ? KEEP_SLACK_HUNTER : KEEP_SLACK) &&
           !WetAt(st, at, RF_FLOOD_RADIUS + PLACE_KEEP_MARGIN) &&
           !StickyAt(st, at, RF_STICKY_RADIUS + PLACE_KEEP_MARGIN) &&
           (member != lone || at.GetExactDist2d(kiter) <= LONE_HEALER_REACH);
}

float RfPlacing::Crowd(Player* member, Position const& at) const
{
    float cost = 0.0f;
    for (auto const& [guid, place] : st.places)
        if (guid != member->GetGUID())
            cost += CROWD_COST * std::max(0.0f, spacing - place.GetExactDist2d(at));

    return cost;
}

float RfPlacing::HealGap(Player* healer, Position const& at) const
{
    std::vector<Position> spots{at};
    for (Player* other : healers)
    {
        auto const held = other != healer ? st.places.find(other->GetGUID()) : st.places.end();
        if (held != st.places.end())
            spots.push_back(held->second);
    }

    float gap = 0.0f;
    for (Position const& point : KiteRing())
    {
        float reach = spots.front().GetExactDist2d(point);
        for (Position const& spot : spots)
            reach = std::min(reach, spot.GetExactDist2d(point));

        gap = std::max(gap, reach - KITER_HEAL_REACH);
    }

    return gap;
}

float RfPlacing::Cost(Player* member, Position const& at, Position const& from) const
{
    float cost = at.GetExactDist2d(from) + Crowd(member, at) + (FloodsNext(st, at) ? NEXT_FLOOD_COST : 0.0f);
    if (member == lone)
        cost += LONE_KITER_COST * at.GetExactDist2d(kiter);
    else if (PlayerbotAI::IsHeal(member))
        cost += HEAL_GAP_COST * HealGap(member, at);

    return cost;
}

bool RfPlacing::Find(Player* member, Position& at, float& cost) const
{
    bool found = false;
    Position const from = member->GetPosition();
    auto const consider = [&](Position const& spot)
    {
        if ((found && spot.GetExactDist2d(from) >= cost) || !Usable(member, spot))
            return;

        float const price = Cost(member, spot, from);
        if (found && price >= cost)
            return;

        found = true;
        cost = price;
        at = spot;
    };

    consider(from);
    for (Position const& spot : KeepsOuterPlace(st, member) ? OuterCandidates() : InnerCandidates())
        consider(spot);

    return found;
}

bool RfPlacing::Stays(Player* member, Position const& at) const
{
    if (!Usable(member, at))
        return false;

    auto const held = st.places.find(member->GetGUID());
    if (held == st.places.end() || !Kept(member, held->second))
        return Crowd(member, at) <= CROWD_STAY;

    return Cost(member, at, at) <= Cost(member, held->second, at);
}

void AssignPlaces(RfState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    size_t const raidHealers = static_cast<size_t>(std::count_if(members.begin(), members.end(), &IsHealer));
    st.healersOut = raidHealers >= HEALERS_OUT_MIN;

    RfPlacing const placing(st, bot, boss, members);
    std::vector<Player*> const& holders = placing.Holders();
    for (auto itr = st.places.begin(); itr != st.places.end();)
    {
        ObjectGuid const guid = itr->first;
        if (std::any_of(holders.begin(), holders.end(), [guid](Player* holder) { return holder->GetGUID() == guid; }))
        {
            ++itr;
            continue;
        }

        if (Player* released = ObjectAccessor::FindPlayer(guid))
            NoteDerived(released, "rf.place", "none");

        itr = st.places.erase(itr);
    }

    for (Player* member : holders)
    {
        Position const here = member->GetPosition();
        auto const held = st.places.find(member->GetGUID());
        Position at;
        float cost = 0.0f;
        if (held == st.places.end())
        {
            if (placing.Find(member, at, cost))
                SetPlace(st, member, at, getMSTimeDiff(st.engagedMs, now) < OPENING_MS ? "start" : "back");

            continue;
        }

        Position const place = held->second;
        if (!placing.Kept(member, place))
        {
            if (placing.Find(member, at, cost))
                SetPlace(st, member, at, LostTo(st, place));

            continue;
        }

        bool const idle = !member->isMoving() && !member->HasUnitState(UNIT_STATE_LOST_CONTROL);
        if (idle && here.GetExactDist2d(place) > RF_STAND_UNPARK && placing.Stays(member, here))
            SetPlace(st, member, here, "here");
        else if (placing.Crowd(member, place) > SWITCH_GAIN && placing.Find(member, at, cost) &&
                 cost + SWITCH_GAIN < placing.Cost(member, place, here))
            SetPlace(st, member, at, "crowd");
    }
}
}
