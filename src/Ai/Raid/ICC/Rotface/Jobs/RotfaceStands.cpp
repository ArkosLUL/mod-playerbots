/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceStands.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RotfaceCarriers.h"
#include "RotfaceCures.h"
#include "RotfaceHazards.h"
#include "RotfaceKite.h"

using namespace EncounterHelpers;

namespace IccRotface
{
namespace
{
constexpr uint8 STAND_STACK = RF_SLOT_COUNT + 1;
constexpr uint8 STAND_OVERFLOW = STAND_STACK + 1;
constexpr uint8 STAND_TANK = STAND_OVERFLOW + 1;
constexpr uint8 STAND_OOZE_SPOT = STAND_TANK + 1;
constexpr float SLOT_MARGIN = 1.0f + RF_STAND_PARK;
constexpr uint8 OVERFLOW_POINTS = 36;
constexpr float OVERFLOW_GAP_CAP = RF_VILE_GAS_RADIUS + SLOT_MARGIN;
constexpr float LONE_HEALER_REACH = 30.0f;
constexpr float DPS_SPOT_LEAD_DEG = 30.0f;
constexpr float ROUTE_STEP_DEG = 15.0f;
constexpr float GAS_PICK_SLACK = 0.5f;
constexpr size_t HEALERS_OUT_MIN = 3;
constexpr float RANGED_HELD_COST = 1000.0f;
constexpr float HUNTER_HELD_COST = 2000.0f;

using IcecrownHelpers::IsHealer;
using IcecrownHelpers::IsHeroic;

Position SlotSpot(uint8 id)
{
    if (id >= 1 && id <= RF_INNER_SLOTS)
        return RingPoint(RF_INNER_RADIUS, RF_INNER_OFFSET_DEG + (id - 1) * 360.0f / RF_INNER_SLOTS);

    if (id > RF_INNER_SLOTS && id <= RF_SLOT_COUNT)
        return RingPoint(RF_OUTER_RADIUS, RF_OUTER_OFFSET_DEG + (id - 1 - RF_INNER_SLOTS) * 360.0f / RF_OUTER_SLOTS);

    return RingPoint(RF_STACK_DISTANCE, 180.0f);
}

bool IsOuterSlot(uint8 id) { return id > RF_INNER_SLOTS && id <= RF_SLOT_COUNT; }

float SlotGapDeg(uint8 a, uint8 b)
{
    float const gap = std::fabs(BearingDeg(SlotSpot(a)) - BearingDeg(SlotSpot(b)));
    return gap > 180.0f ? 360.0f - gap : gap;
}

Position DpsKiterWait(RfState const& st)
{
    return RingPoint(RF_KITE_RADIUS, 45.0f + 90.0f * OozeQuadrant(st) + DPS_SPOT_LEAD_DEG);
}

Position TankSpot() { return RingPoint(RF_TANK_SPOT_DISTANCE, 0.0f); }

Position DragSpot(Creature* boss)
{
    float const dx = ICC_RF_CENTER.GetPositionX() - boss->GetPositionX();
    float const dy = ICC_RF_CENTER.GetPositionY() - boss->GetPositionY();
    float const len = std::sqrt(dx * dx + dy * dy);
    if (len < 0.1f)
        return TankSpot();

    return Position(ICC_RF_CENTER.GetPositionX() + dx / len * RF_DRAG_DISTANCE,
                    ICC_RF_CENTER.GetPositionY() + dy / len * RF_DRAG_DISTANCE, ICC_RF_CENTER.GetPositionZ());
}

bool SpotUsable(RfState const& st, Player* bot, Position const& spot)
{
    if (WetAt(st, spot, RF_FLOOD_RADIUS + SLOT_MARGIN) || StickyAt(st, spot, RF_STICKY_RADIUS + SLOT_MARGIN))
        return false;

    for (Creature* ooze : Resolve(bot, st.bigOozes))
        if (ooze->GetExactDist2d(spot) < RF_RADIATING_RADIUS + SLOT_MARGIN)
            return false;

    return true;
}

bool SlotUsable(RfState const& st, Player* bot, uint8 id) { return SpotUsable(st, bot, SlotSpot(id)); }

float VileGasPickRange(Player* bot, Creature* boss)
{
    return boss->GetCombatReach() + bot->GetCombatReach() + RF_VILE_GAS_PICK;
}

float VileGasKeep(Player* bot, Creature* boss) { return VileGasPickRange(bot, boss) + RF_VILE_GAS_PICK_MARGIN; }

bool OverflowUsable(RfState const& st, Player* bot, Creature* boss, Player* member, Position const& spot)
{
    return spot.GetExactDist2d(ICC_RF_CENTER) <= RF_OUTER_RADIUS &&
           boss->GetExactDist2d(spot) >= VileGasKeep(member, boss) && SpotUsable(st, bot, spot);
}

Position FindOverflowSpot(RfState const& st, Player* bot, Creature* boss, Player* member,
                          std::vector<Position> const& taken)
{
    float const radius = VileGasKeep(member, boss) + RF_STAND_PARK;
    Position best;
    float bestScore = 0.0f;
    for (uint8 step = 0; step < OVERFLOW_POINTS; ++step)
    {
        float const angle = step * 2.0f * PI_F / OVERFLOW_POINTS;
        Position const spot(boss->GetPositionX() + radius * std::cos(angle),
                            boss->GetPositionY() + radius * std::sin(angle), ICC_RF_CENTER.GetPositionZ());
        if (!OverflowUsable(st, bot, boss, member, spot))
            continue;

        float gap = OVERFLOW_GAP_CAP;
        for (Position const& other : taken)
            gap = std::min(gap, other.GetExactDist2d(spot));

        float const score = member->GetExactDist2d(spot) - 100.0f * std::round(gap);
        if (best == Position() || score < bestScore)
        {
            best = spot;
            bestScore = score;
        }
    }

    return best;
}

bool CoveredByHazard(std::vector<Hazard> const& hazards, Position const& spot)
{
    return std::any_of(hazards.begin(), hazards.end(), [&spot](Hazard const& hazard)
                       { return hazard.at.GetExactDist2d(spot) < hazard.radius + DODGE_TRIGGER; });
}

bool RouteRoundGasPick(PlayerbotAI* botAI, RfState const& st, Creature* boss, Position const& stand,
                       std::vector<Hazard> const& hazards, Position& spot)
{
    Player* bot = botAI->GetBot();
    if (!KeepsOutOfVileGasPick(botAI, boss))
        return false;

    Position const from = bot->GetPosition();
    HazardCircle const pick = VileGasPickCircle(bot, boss);
    if (boss->GetExactDist2d(stand) < pick.second || !SegmentCrossesCircle(from, stand, pick))
        return false;

    float const fromDeg = BearingDeg(from);
    float delta = BearingDeg(stand) - fromDeg;
    if (delta > 180.0f)
        delta -= 360.0f;
    else if (delta <= -180.0f)
        delta += 360.0f;

    float const toDeg = fromDeg + delta;
    int32 const first = static_cast<int32>(std::floor(std::min(fromDeg, toDeg) / ROUTE_STEP_DEG)) + 1;
    int32 const last = static_cast<int32>(std::ceil(std::max(fromDeg, toDeg) / ROUTE_STEP_DEG)) - 1;
    for (int32 step = 0; step <= last - first; ++step)
    {
        int32 const index = delta > 0.0f ? last - step : first + step;
        Position const point = RingPoint(RF_OUTER_RADIUS, index * ROUTE_STEP_DEG);
        if (SegmentCrossesCircle(from, point, pick) || CoveredByHazard(hazards, point) ||
            !ClearOfSpray(st, boss, point.GetPositionX(), point.GetPositionY(), DODGE_TRIGGER))
            continue;

        spot = point;
        return true;
    }

    return false;
}
}

void AssignSlots(RfState& st, Player* bot, Creature* boss, std::vector<Player*> const& members)
{
    std::vector<Player*> healers;
    std::vector<Player*> ranged;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || IsTankPlayer(member) || IsKiterBot(member, st))
            continue;

        if (PlayerbotAI::IsHeal(member))
            healers.push_back(member);
        else if (PlayerbotAI::IsRanged(member))
            ranged.push_back(member);
    }

    std::sort(healers.begin(), healers.end(), IccGuidLess());
    std::sort(ranged.begin(), ranged.end(), IccGuidLess());

    Player* kiter = KiterOf(bot, st);
    Player* lone = healers.size() == 1 && kiter ? healers.front() : nullptr;

    std::unordered_set<ObjectGuid> roster;
    for (Player* member : healers)
        roster.insert(member->GetGUID());
    for (Player* member : ranged)
        roster.insert(member->GetGUID());

    for (auto itr = st.slot.begin(); itr != st.slot.end();)
        itr = roster.count(itr->first) ? std::next(itr) : st.slot.erase(itr);

    bool used[RF_SLOT_COUNT + 2] = {};
    std::vector<uint8> healerSlots;
    std::unordered_map<uint8, float> rangedHeld;
    for (Player* member : ranged)
    {
        auto const held = st.slot.find(member->GetGUID());
        if (held != st.slot.end())
            rangedHeld[held->second] = member->getClass() == CLASS_HUNTER ? HUNTER_HELD_COST : RANGED_HELD_COST;
    }

    bool const heroic = IsHeroic(bot);
    size_t const raidHealers = static_cast<size_t>(std::count_if(members.begin(), members.end(), &IsHealer));
    bool const healersOut = raidHealers >= HEALERS_OUT_MIN;
    auto const ownRing = [healersOut](Player* member, uint8 id)
    { return (healersOut || !PlayerbotAI::IsHeal(member)) == IsOuterSlot(id); };
    auto const take = [&](Player* member, uint8 id)
    {
        used[id] = true;
        if (PlayerbotAI::IsHeal(member) && ownRing(member, id))
            healerSlots.push_back(id);
    };
    std::unordered_map<ObjectGuid, Position> overflow;
    auto const takenSpots = [&](ObjectGuid const& placing)
    {
        std::vector<Position> taken;
        for (uint8 id = 1; id <= RF_SLOT_COUNT; ++id)
            if (used[id])
                taken.push_back(SlotSpot(id));
        for (auto const& entry : overflow)
            taken.push_back(entry.second);
        for (auto const& entry : st.overflow)
            if (entry.first != placing && !overflow.count(entry.first))
                taken.push_back(entry.second);

        return taken;
    };
    auto const spill = [&](Player* member)
    {
        auto const held = st.overflow.find(member->GetGUID());
        Position const spot = held != st.overflow.end() && OverflowUsable(st, bot, boss, member, held->second)
                                  ? held->second
                                  : FindOverflowSpot(st, bot, boss, member, takenSpots(member->GetGUID()));
        if (spot == Position())
            return false;

        overflow[member->GetGUID()] = spot;
        st.slot[member->GetGUID()] = STAND_OVERFLOW;
        return true;
    };

    auto const settle = [&](std::vector<Player*> const& group)
    {
        std::vector<Player*> unplaced;
        std::vector<Player*> otherRing;
        for (Player* member : group)
        {
            auto const held = st.slot.find(member->GetGUID());
            uint8 const id = held != st.slot.end() ? held->second : 0;
            bool const hunterInner = member->getClass() == CLASS_HUNTER && id >= 1 && id <= RF_INNER_SLOTS;
            bool const strayed = member == lone && SlotSpot(id).GetExactDist2d(kiter) > LONE_HEALER_REACH;
            if (id >= 1 && id <= RF_SLOT_COUNT && !used[id] && !hunterInner && !strayed && SlotUsable(st, bot, id))
            {
                if (member != lone && !ownRing(member, id))
                    otherRing.push_back(member);
                else
                    take(member, id);
            }
            else
                unplaced.push_back(member);
        }

        for (Player* member : otherRing)
        {
            uint8 const id = st.slot[member->GetGUID()];
            bool moves = used[id] || ownRing(member, RF_INNER_SLOTS + 1);
            for (uint8 other = 1; other <= RF_SLOT_COUNT && !moves; ++other)
                moves = !used[other] && ownRing(member, other) && SlotUsable(st, bot, other);

            if (moves)
                unplaced.push_back(member);
            else
                take(member, id);
        }

        for (Player* member : unplaced)
        {
            bool const healer = PlayerbotAI::IsHeal(member);
            bool const hunter = member->getClass() == CLASS_HUNTER;
            bool const spread = healer && st.slot.find(member->GetGUID()) == st.slot.end();
            bool const outerRing = ownRing(member, RF_INNER_SLOTS + 1);
            uint8 best = 0;
            float bestScore = 0.0f;
            for (uint8 id = 1; id <= RF_SLOT_COUNT; ++id)
            {
                if (used[id] || (hunter && !IsOuterSlot(id)) || !SlotUsable(st, bot, id))
                    continue;

                bool const wanted = ownRing(member, id);
                Player const* from = member == lone ? kiter : member;
                float score = from->GetExactDist2d(SlotSpot(id)) + (wanted ? 0.0f : 100000.0f);
                auto const bumps = healer ? rangedHeld.find(id) : rangedHeld.end();
                if (bumps != rangedHeld.end())
                    score += bumps->second;

                if (spread && wanted)
                {
                    float gap = 180.0f;
                    for (uint8 other : healerSlots)
                        gap = std::min(gap, SlotGapDeg(id, other));

                    score -= 100.0f * std::round(gap);
                }

                if (!best || score < bestScore)
                {
                    best = id;
                    bestScore = score;
                }
            }

            if (heroic && boss && outerRing && member != lone && (!best || !IsOuterSlot(best)) && spill(member))
                continue;

            if (best)
            {
                take(member, best);
                st.slot[member->GetGUID()] = best;
            }
            else if (hunter)
                st.slot.erase(member->GetGUID());
            else
                st.slot[member->GetGUID()] = STAND_STACK;
        }
    };

    settle(healers);
    settle(ranged);
    st.overflow = std::move(overflow);
}

void UpdateStand(RfState& st, Player* bot, Creature* boss)
{
    Stand& stand = st.stands[bot->GetGUID()];
    uint8 id = 0;
    Position spot;
    if (bot->IsAlive() && !IsCarrierBot(bot, st) && !st.cureWalk.count(bot->GetGUID()) &&
        !IsKiterFreeWalker(bot, st))
    {
        if (bot->GetGUID() == st.holder)
        {
            id = STAND_TANK;
            spot = st.dragging ? DragSpot(boss) : TankSpot();
        }
        else if (IsKiterBot(bot, st))
        {
            Creature* ooze = nullptr;
            KiteMode const mode = ModeOf(bot, st, ooze);
            if (mode == KiteMode::Spot)
            {
                id = STAND_OOZE_SPOT;
                spot = IsTankPlayer(bot) ? OozeSpot(st) : DpsKiterWait(st);
            }
        }
        else
        {
            auto const held = st.slot.find(bot->GetGUID());
            auto const spilled = st.overflow.find(bot->GetGUID());
            if (spilled != st.overflow.end())
            {
                id = STAND_OVERFLOW;
                spot = spilled->second;
            }
            else if (held != st.slot.end() && held->second != STAND_OVERFLOW)
            {
                id = held->second;
                spot = SlotSpot(id);
            }
        }
    }

    if (!id)
    {
        stand.held = false;
        return;
    }

    if (!stand.held || stand.id != id || stand.spot.GetExactDist2d(spot) > 0.5f)
    {
        stand.id = id;
        stand.spot = spot;
        stand.held = true;
        stand.parked = false;
    }

    float const distance = bot->GetExactDist2d(stand.spot);
    stand.parked = stand.parked ? distance <= RF_STAND_UNPARK : distance <= RF_STAND_PARK;
}

Stand const* HeldStand(PlayerbotAI* botAI)
{
    RfState const* st = LiveState(botAI);
    if (!st)
        return nullptr;

    auto const itr = st->stands.find(botAI->GetBot()->GetGUID());
    return itr != st->stands.end() && itr->second.held ? &itr->second : nullptr;
}

HazardCircle VileGasPickCircle(Player* bot, Creature* boss)
{
    return {boss->GetPosition(), std::min(VileGasKeep(bot, boss), boss->GetExactDist2d(bot) - GAS_PICK_SLACK)};
}

float VileGasKeepIn(Player* bot, Creature* boss)
{
    return VileGasPickRange(bot, boss) - RF_VILE_GAS_KEEP_IN_MARGIN;
}

bool KeepsOutOfVileGasPick(PlayerbotAI* botAI, Creature* boss)
{
    Player* bot = botAI->GetBot();
    Stand const* stand = HeldStand(botAI);
    return stand && (IsOuterSlot(stand->id) || stand->id == STAND_OVERFLOW) && IsHeroic(bot) &&
           boss->GetExactDist2d(bot) >= VileGasKeep(bot, boss) - RF_VILE_GAS_PICK_MARGIN;
}

bool IsRfHoldingStand(PlayerbotAI* botAI) { return HeldStand(botAI) != nullptr; }

bool GetRfStandWalk(PlayerbotAI* botAI, Position& spot)
{
    Creature* boss = nullptr;
    RfState const* st = LiveState(botAI, &boss);
    Stand const* stand = st ? HeldStand(botAI) : nullptr;
    if (!stand || stand->parked)
        return false;

    if (!ClearOfSpray(*st, boss, stand->spot.GetPositionX(), stand->spot.GetPositionY(), DODGE_TRIGGER))
        return false;

    std::vector<Hazard> const& hazards = HazardsFor(botAI, *st);
    if (CoveredByHazard(hazards, stand->spot))
        return false;

    if (!RouteRoundGasPick(botAI, *st, boss, stand->spot, hazards, spot))
        spot = stand->spot;

    return true;
}

bool IsRfMovementOwned(PlayerbotAI* botAI)
{
    return IsRfHoldingStand(botAI) || IsRfKiteHeld(botAI) || IsRfCarrierHeld(botAI) || IsRfCureWalkHeld(botAI) ||
           IsRfFreerWalkHeld(botAI);
}
}
