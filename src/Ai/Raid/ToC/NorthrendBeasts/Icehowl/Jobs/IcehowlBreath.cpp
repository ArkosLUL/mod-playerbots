/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "IcehowlBreath.h"

#include <algorithm>
#include <limits>
#include <ranges>
#include <tuple>
#include <utility>

#include "IcehowlCharge.h"
#include "JormungarsPools.h"
#include "NorthrendBeastsState.h"
#include "SpellAuras.h"
#include "SpellMgr.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr uint32 SPELL_ARCTIC_BREATH = 66689;
constexpr float ICEHOWL_BREATH_DEFAULT_CONE_DEG = 24.0f;
constexpr float ICEHOWL_SPREAD_PROBE = ICEHOWL_SPREAD_RANGED_MAX + ICEHOWL_SPREAD_RELATCH_MOVE + 1.0f;
constexpr uint32 ICEHOWL_SPREAD_VICTIM_GRACE_MS = 1000;
constexpr uint32 ICEHOWL_SPREAD_SETTLE_MS = 500;
constexpr int32 ICEHOWL_SPREAD_DAZE_LEAD_MS = 5000;
constexpr uint32 BREATH_ROSTER_INTERVAL_MS = 1000;
constexpr float BREATH_POOL_STEP = 1.0f;
constexpr float BEARING_EPSILON_DEG = 0.001f;

struct BreathBand
{
    float min;
    float max;
    float trigger;
    float arrive;
};

BreathBand BandOf(BreathRole role)
{
    if (role == BREATH_MELEE)
        return {ICEHOWL_SPREAD_MELEE_MIN, ICEHOWL_SPREAD_MELEE_MAX, ICEHOWL_SPREAD_MELEE_TRIGGER,
                ICEHOWL_SPREAD_MELEE_ARRIVE};

    bool const healer = role == BREATH_HEALER;
    return {healer ? ICEHOWL_SPREAD_HEALER_MIN : ICEHOWL_SPREAD_RANGED_MIN,
            healer ? ICEHOWL_SPREAD_HEALER_MAX : ICEHOWL_SPREAD_RANGED_MAX, ICEHOWL_SPREAD_TRIGGER,
            ICEHOWL_SPREAD_ARRIVE};
}

struct BreathStand
{
    Position spot;
    Position icehowl;
    float bearing;
    BreathBand band;
};

template <class State>
auto SeatOf(State& state, ObjectGuid const& guid)
{
    decltype(state.latch->bearings.data()) seat = nullptr;
    auto const slot = state.slots.find(guid);
    if (state.latch && slot != state.slots.end())
        for (auto& bearing : state.latch->bearings)
            if (bearing.step == slot->second)
                seat = &bearing;

    return seat;
}

float BearingAngle(BreathLatch const& latch, int32 step)
{
    return latch.anchor + Radians(static_cast<float>(step) * latch.stepDeg);
}

float PoolCut(Circles const& pools, Position const& from, float angle)
{
    float cut = std::numeric_limits<float>::max();
    for (auto const& [pool, radius] : pools)
    {
        float const ox = pool.GetPositionX() - from.GetPositionX();
        float const oy = pool.GetPositionY() - from.GetPositionY();
        float const along = ox * std::cos(angle) + oy * std::sin(angle);
        float const across2 = ox * ox + oy * oy - along * along;
        if (ox * ox + oy * oy > radius * radius && along > 0.0f && across2 < radius * radius)
            cut = std::min(cut, along - std::sqrt(radius * radius - across2));
    }
    return cut;
}

float RoomLeft(IcehowlBreathState const& state, BreathBearing const& bearing, Unit* icehowl)
{
    Position const& spot = state.latch->spot;
    float const angle = BearingAngle(*state.latch, bearing.step);
    float const drift = (icehowl->GetPositionX() - spot.GetPositionX()) * std::cos(angle) +
                        (icehowl->GetPositionY() - spot.GetPositionY()) * std::sin(angle);
    return std::min(bearing.room - drift, PoolCut(state.pools, *icehowl, angle));
}

bool RoomRanShort(IcehowlBreathState const& state, Unit* icehowl)
{
    return std::ranges::any_of(state.latch->bearings,
                               [&](BreathBearing const& bearing)
                               {
                                   return RoomLeft(state, bearing, icehowl) <
                                          (bearing.meleeOnly ? ICEHOWL_SPREAD_MELEE_ROOM : ICEHOWL_SPREAD_MIN_ROOM);
                               });
}

bool InMeleeArc(BreathLatch const& latch, int32 step)
{
    return static_cast<float>(std::abs(step)) * latch.stepDeg <= ICEHOWL_SPREAD_MELEE_ARC_DEG + BEARING_EPSILON_DEG;
}

bool CanSeat(BreathLatch const& latch, BreathMember const& member, BreathBearing const& bearing)
{
    return member.role == BREATH_MELEE ? InMeleeArc(latch, bearing.step) : !bearing.meleeOnly;
}

void LatchBreath(Player* bot, Unit* icehowl, float anchor, IcehowlBreathState& state)
{
    float const step = IcehowlBreathStepDeg(icehowl);
    BreathLatch& latch = state.latch.emplace(BreathLatch{icehowl->GetPosition(), anchor, step, {}});
    state.dealDirty = true;

    int32 const wanted =
        2 * static_cast<int32>(std::floor(ICEHOWL_SPREAD_HALF_ARC_DEG / step + BEARING_EPSILON_DEG)) + 1;
    int32 const reach = static_cast<int32>(
        std::floor((180.0f - step - ICEHOWL_SPREAD_RELATCH_TURN_DEG) / step + BEARING_EPSILON_DEG));
    int32 full = 0;
    for (int32 i = 0; i <= 2 * reach && full < wanted; ++i)
    {
        int32 const k = (i % 2) ? (i + 1) / 2 : -(i / 2);
        float const angle = BearingAngle(latch, k);
        Position probe = Offset(latch.spot, angle, ICEHOWL_SPREAD_PROBE);
        bool const reached = bot->GetMap()->CheckCollisionAndGetValidCoords(
            bot, latch.spot.GetPositionX(), latch.spot.GetPositionY(), latch.spot.GetPositionZ(), probe.m_positionX,
            probe.m_positionY, probe.m_positionZ);
        float const wall = reached ? latch.spot.GetExactDist2d(probe) : 0.0f;
        float const room = std::min(wall, PoolCut(state.pools, latch.spot, angle));
        bool const meleeOnly = room < ICEHOWL_SPREAD_MIN_ROOM;
        if (meleeOnly && (room < ICEHOWL_SPREAD_MELEE_ROOM || !InMeleeArc(latch, k)))
            continue;

        latch.bearings.push_back({k, room, meleeOnly});
        full += meleeOnly ? 0 : 1;
    }
}

void RebuildRoster(Player* bot, IcehowlBreathState& state)
{
    state.roster.clear();
    for (Player* member : Fighters(bot))
        if (AiOf(member) && !IsBeastsTank(member))
            state.roster.push_back({member->GetGUID(), PlayerbotAI::IsHeal(member)     ? BREATH_HEALER
                                                       : PlayerbotAI::IsRanged(member) ? BREATH_RANGED
                                                                                       : BREATH_MELEE});

    std::ranges::sort(state.roster, {}, [](BreathMember const& member)
                      { return std::pair(member.role, member.guid.GetRawValue()); });
    std::erase_if(state.slots,
                  [&state](auto const& slot)
                  { return std::ranges::find(state.roster, slot.first, &BreathMember::guid) == state.roster.end(); });
    state.rosterMs = state.readMs;
    state.dealDirty = true;
}

void DealBreath(IcehowlBreathState& state)
{
    BreathLatch& latch = *state.latch;
    for (BreathBearing& bearing : latch.bearings)
        bearing.occupants = bearing.healers = 0;

    auto const seat = [](BreathMember const& member, BreathBearing& bearing, int32 change)
    {
        bearing.occupants += change;
        if (member.role == BREATH_HEALER)
            bearing.healers += change;
    };
    for (BreathMember const& member : state.roster)
    {
        BreathBearing* kept = SeatOf(state, member.guid);
        if (kept && CanSeat(latch, member, *kept))
            seat(member, *kept, 1);
        else
            state.slots.erase(member.guid);
    }

    for (BreathMember const& member : std::views::reverse(state.roster))
    {
        BreathBearing* taken = SeatOf(state, member.guid);
        if (!taken)
            continue;

        uint32 emptiest = taken->occupants;
        for (BreathBearing const& bearing : latch.bearings)
            if (CanSeat(latch, member, bearing))
                emptiest = std::min(emptiest, bearing.occupants);

        if (taken->occupants < emptiest + 2)
            continue;

        seat(member, *taken, -1);
        state.slots.erase(member.guid);
    }

    for (BreathMember const& member : state.roster)
    {
        if (state.slots.contains(member.guid))
            continue;

        auto const cost = [&](BreathBearing const& bearing)
        {
            float const off = static_cast<float>(std::abs(bearing.step));
            return member.role == BREATH_HEALER
                       ? std::tuple(bearing.healers, std::fabs(off * latch.stepDeg - ICEHOWL_SPREAD_HEALER_BEARING_DEG),
                                    bearing.occupants, bearing.step)
                       : std::tuple(bearing.occupants, off, 0u, bearing.step);
        };
        BreathBearing* best = nullptr;
        for (BreathBearing& bearing : latch.bearings)
            if (CanSeat(latch, member, bearing) && (!best || cost(bearing) < cost(*best)))
                best = &bearing;

        if (!best)
            continue;

        state.slots[member.guid] = best->step;
        seat(member, *best, 1);
    }
}

BreathSpread ReadSpread(Player* bot, Creature* icehowl, IcehowlBreathState& state)
{
    uint32 const now = state.readMs;
    if (icehowl->isMoving())
        state.movingMs = now;

    if (icehowl->GetReactState() == REACT_PASSIVE || GetBeastsStageMask(AiOf(bot)) != BEASTS_STAGE_ICEHOWL ||
        LatchedLane(bot))
        return BREATH_OFF;

    Aura const* daze = icehowl->GetAura(SPELL_STAGGERED_DAZE);
    if (daze && daze->GetDuration() > ICEHOWL_SPREAD_DAZE_LEAD_MS)
        return BREATH_DAZE;

    Player* victim = HeldBy(icehowl);
    if (!victim)
        return BREATH_OFF;

    bool const moving = state.movingMs && getMSTimeDiff(*state.movingMs, now) < ICEHOWL_SPREAD_SETTLE_MS;
    if (moving || icehowl->IsWithinMeleeRange(victim))
    {
        state.victimOutMs.reset();
        return !moving ? BREATH_UP : state.latch ? BREATH_MOVING : BREATH_OFF;
    }

    if (!state.latch)
        return BREATH_OFF;

    state.victimOutMs = state.victimOutMs.value_or(now);
    return getMSTimeDiff(*state.victimOutMs, now) < ICEHOWL_SPREAD_VICTIM_GRACE_MS ? BREATH_GRACE : BREATH_OFF;
}

IcehowlBreathState const* BreathFor(Player* bot)
{
    return bot->IsAlive() ? FreshPart(bot, &BeastsFight::breath) : nullptr;
}

std::optional<BreathStand> StandAt(Player* bot, IcehowlBreathState const& state, BreathBearing const& seat)
{
    auto const member = std::ranges::find(state.roster, bot->GetGUID(), &BreathMember::guid);
    Creature* icehowl = EngagedBeast(bot, ICEHOWL);
    if (member == state.roster.end() || !icehowl)
        return std::nullopt;

    BreathBand band = BandOf(member->role);
    band.max = std::min(band.max, RoomLeft(state, seat, icehowl) - 1.0f);
    if (band.max < band.min)
        return std::nullopt;

    float const angle = BearingAngle(*state.latch, seat.step);
    float const wanted = std::clamp(bot->GetExactDist2d(icehowl), band.min, band.max);
    auto const clear = [&](float yards) { return ClearOf(state.pools, Offset(*icehowl, angle, yards)); };
    std::optional<float> yards;
    if (clear(wanted))
        yards = wanted;
    else
        for (float candidate = band.min; candidate <= band.max; candidate += BREATH_POOL_STEP)
            if (clear(candidate) && (!yards || std::fabs(candidate - wanted) < std::fabs(*yards - wanted)))
                yards = candidate;

    if (!yards)
        return std::nullopt;

    return BreathStand{Offset(*icehowl, angle, *yards), icehowl->GetPosition(), angle, band};
}

std::optional<BreathStand> BreathStandOf(Player* bot)
{
    IcehowlBreathState const* state = BreathFor(bot);
    BreathBearing const* seat = state ? SeatOf(*state, bot->GetGUID()) : nullptr;
    bool const moving = seat && state->breath.Get() == BREATH_MOVING;
    std::optional<BreathStand> const stand = seat && !moving ? StandAt(bot, *state, *seat) : std::nullopt;
    if (!ViewOf(bot).tank)
        NoteDerived(bot, "nb.spread", stand || moving ? std::to_string(seat->step) : "none");

    return stand;
}

bool IsOnStand(BreathStand const& stand, Position const& at, float degrees, float yards)
{
    float const distance = stand.icehowl.GetExactDist2d(at);
    return distance >= stand.band.min - yards && distance <= stand.band.max + yards &&
           TurnBetween(stand.icehowl.GetAngle(&at), stand.bearing) <= Radians(degrees);
}
}

float IcehowlBreathStepDeg(Unit* anyUnitOnMap)
{
    SpellCone const* row =
        sSpellMgr->GetSpellCone(sSpellMgr->GetSpellIdForDifficulty(SPELL_ARCTIC_BREATH, anyUnitOnMap));
    float const cone = row && row->cone_degrees > 0 ? static_cast<float>(row->cone_degrees)
                                                    : ICEHOWL_BREATH_DEFAULT_CONE_DEG;
    return cone / 2.0f + ICEHOWL_SPREAD_MARGIN_DEG;
}

void RefreshBreath(Player* bot, IcehowlBreathState& state)
{
    Creature* icehowl = EngagedBeast(bot, ICEHOWL);
    if (icehowl)
        state.pools = SlimePoolCircles(bot, WORM_POOL_SOON_TICKS, WORM_POOL_CLEARANCE_PAD);
    else
    {
        state.slots.clear();
        state.rosterMs.reset();
        state.movingMs.reset();
    }

    BreathSpread const spread = icehowl ? ReadSpread(bot, icehowl, state) : BREATH_OFF;
    state.breath = spread;
    if (spread == BREATH_OFF || spread == BREATH_DAZE)
    {
        state.latch.reset();
        state.victimOutMs.reset();
        state.arc = 0;
        return;
    }

    if (spread == BREATH_UP)
    {
        float const anchor = icehowl->GetAngle(icehowl->GetVictim()) + RAID_PI;
        if (!state.latch || icehowl->GetExactDist2d(state.latch->spot) > ICEHOWL_SPREAD_RELATCH_MOVE ||
            TurnBetween(anchor, state.latch->anchor) > Radians(ICEHOWL_SPREAD_RELATCH_TURN_DEG) ||
            RoomRanShort(state, icehowl))
            LatchBreath(bot, icehowl, Position::NormalizeOrientation(anchor), state);
    }

    state.arc = static_cast<uint32>(state.latch->bearings.size());
    if (state.latch->bearings.empty())
        return;

    if (!state.rosterMs || getMSTimeDiff(*state.rosterMs, state.readMs) >= BREATH_ROSTER_INTERVAL_MS)
        RebuildRoster(bot, state);

    if (std::exchange(state.dealDirty, false))
        DealBreath(state);
}

bool HasBreathSlot(Player* bot)
{
    IcehowlBreathState const* state = BreathFor(bot);
    return state && SeatOf(*state, bot->GetGUID());
}

bool BreathWalkDue(Player* bot)
{
    std::optional<BreathStand> const stand = BreathStandOf(bot);
    if (!stand || !AiOf(bot)->CanMove() ||
        IsOnStand(*stand, *bot, ICEHOWL_SPREAD_TRIGGER_DEG, stand->band.trigger))
        return false;

    BeastsView const& view = ViewOf(bot);
    if (!view.heal)
        return !view.ranged || !IsIcehowlStaggered(view.engaged[ICEHOWL]);

    AiObjectContext* context = AiOf(bot)->GetAiObjectContext();
    Unit* target = AI_VALUE(Unit*, "party member to heal");
    Position const& spot = stand->spot;
    float const reach = AiOf(bot)->GetRange("heal") + 1.0f + sPlayerbotAIConfig.ContactDistance;
    return !target ||
           (target->GetDistance2d(spot.GetPositionX(), spot.GetPositionY()) - bot->GetCombatReach() <= reach &&
            target->IsWithinLOS(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ()));
}

bool MoveToBreathStand(BeastsWalkAction& walk, Player* bot)
{
    std::optional<BreathStand> const stand = BreathStandOf(bot);
    if (!stand || IsOnStand(*stand, *bot, ICEHOWL_SPREAD_ARRIVE_DEG, stand->band.arrive))
        return walk.Stop();

    Position const* spot = walk.WalkInFlight();
    return (spot && IsOnStand(*stand, *spot, ICEHOWL_SPREAD_TRIGGER_DEG, stand->band.trigger)) ||
           walk.WalkTo(stand->spot);
}
}
