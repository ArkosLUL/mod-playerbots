/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "IcehowlCharge.h"

#include <algorithm>
#include <cstdio>
#include <limits>

#include "IcehowlCommon.h"
#include "JormungarsPools.h"
#include "NorthrendBeastsState.h"
#include "ObjectAccessor.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr uint32 SPELL_TRAMPLE = 66734;
constexpr float ICEHOWL_CHARGE_BACK = 35.0f;
constexpr float ICEHOWL_CHARGE_REACH = 50.0f;
constexpr float ICEHOWL_CHARGE_REACH_GATE = 46.0f;
static_assert(WORM_SPOT_FLOOR_RADIUS == ICEHOWL_CHARGE_REACH_GATE - 2.0f,
              "the spot floor sits 2 yd inside Icehowl's gate-side charge end");
constexpr float ICEHOWL_TRAMPLE_RADIUS = 12.0f;
constexpr float ICEHOWL_CHARGE_TRIGGER = 14.0f;
constexpr float ICEHOWL_CHARGE_TIGHT_CLEARANCE = 13.0f;
constexpr float ICEHOWL_CENTRE_TOLERANCE = 3.0f;
constexpr float GATE_ANGLE_MIN = 1.0f;
constexpr float GATE_ANGLE_MAX = 2.0f;
constexpr uint32 CHARGE_LATCH_MAX_MS = 12000;
constexpr uint32 CHARGE_REFRESH_GAP_MS = 20000;
constexpr uint32 LANE_NOTE_TTL_MS = 4000;
constexpr float LANE_CIRCLE_SPACING = 4.0f;
constexpr float DODGE_SEARCH_RADIUS = 30.0f;
constexpr float DODGE_ARRIVE = 1.0f;
constexpr uint32 DODGE_LATCH_MS = 5000;

void NoteLane(Map* map, ChargeLane const& lane)
{
    if (!RaidObs::Active())
        return;

    char params[80];
    snprintf(params, sizeof(params), "\"ex\":%.1f,\"ey\":%.1f,\"half\":%.0f", lane.end.GetPositionX(),
             lane.end.GetPositionY(), ICEHOWL_TRAMPLE_RADIUS);
    RaidObs::NoteHazard(map, SPELL_TRAMPLE, lane.start, "lane", params, LANE_NOTE_TTL_MS);
}

void LatchLane(Map* map, ChargeCycle& cycle, float angle, uint32 now)
{
    if (cycle.expired)
        return;

    bool const atGate = angle > GATE_ANGLE_MIN && angle < GATE_ANGLE_MAX;
    cycle.lane = {Offset(ARENA_CENTER, angle, -ICEHOWL_CHARGE_BACK),
                  Offset(ARENA_CENTER, angle, atGate ? ICEHOWL_CHARGE_REACH_GATE : ICEHOWL_CHARGE_REACH)};
    if (cycle.running || !cycle.latchMs)
        NoteLane(map, cycle.lane);

    cycle.latchMs = cycle.latchMs.value_or(now);
}

IcehowlChargePhase FollowCycle(Creature* icehowl, ChargeCycle& cycle, uint32 now)
{
    cycle.passiveMs = now;
    if (cycle.latchMs && getMSTimeDiff(*cycle.latchMs, now) > CHARGE_LATCH_MAX_MS)
    {
        cycle.latchMs.reset();
        cycle.expired = true;
    }

    if (cycle.running)
        return CHARGE_RUN;

    Player* target = ObjectAccessor::GetPlayer(*icehowl, icehowl->GetTarget());
    if (icehowl->GetExactDist2d(ARENA_CENTER) <= ICEHOWL_CENTRE_TOLERANCE)
    {
        if (target && target->IsAlive())
        {
            cycle.gaze = target->GetGUID();
            LatchLane(icehowl->GetMap(), cycle, icehowl->GetAngle(target), now);
        }
        return cycle.gaze ? CHARGE_GAZE : CHARGE_CRASH;
    }

    if (!target && !cycle.gaze)
        return CHARGE_CRASH;

    cycle.running = true;
    if (!cycle.gaze)
        cycle.gaze = target->GetGUID();

    LatchLane(icehowl->GetMap(), cycle, icehowl->GetAngle(ARENA_CENTER.GetPositionX(), ARENA_CENTER.GetPositionY()),
              now);
    return CHARGE_RUN;
}

float DistanceToLane(ChargeLane const& lane, Position const& at)
{
    float const sx = lane.start.GetPositionX();
    float const sy = lane.start.GetPositionY();
    float const dx = lane.end.GetPositionX() - sx;
    float const dy = lane.end.GetPositionY() - sy;
    float const lengthSq = dx * dx + dy * dy;
    float const along = (at.GetPositionX() - sx) * dx + (at.GetPositionY() - sy) * dy;
    float const t = lengthSq > 0.0f ? std::clamp(along / lengthSq, 0.0f, 1.0f) : 0.0f;
    return at.GetExactDist2d(sx + t * dx, sy + t * dy);
}

std::optional<Position> LaneClearSpot(Player* bot, ChargeLane const& lane, float clearance, Circles hazards,
                                      HazardSweepCache& sweep)
{
    float const length = lane.start.GetExactDist2d(lane.end);
    int32 const steps = std::max(1, static_cast<int32>(std::ceil(length / LANE_CIRCLE_SPACING)));
    float const heading = lane.start.GetAngle(&lane.end);
    for (int32 i = 0; i <= steps; ++i)
        hazards.emplace_back(Offset(lane.start, heading, length * static_cast<float>(i) / static_cast<float>(steps)),
                             clearance);

    return ClearSpot(bot, hazards, DODGE_SEARCH_RADIUS, nullptr,
                     [&](float x, float y) { return DistanceToLane(lane, {x, y}) >= clearance; }, sweep);
}

MoveOutcome IssueDodge(RaidWalkAction& walk, Player* bot, Position const& spot, bool replacing)
{
    if (replacing)
        Booked(bot).clear();

    MoveOutcome const outcome = RunTo(walk, bot, spot);
    if (outcome != MoveOutcome::Duplicate && outcome != MoveOutcome::Waiting)
        return outcome;

    if (bot->isMoving())
        return outcome == MoveOutcome::Duplicate ? MoveOutcome::Issued : outcome;

    Booked(bot).clear();
    return RunTo(walk, bot, spot);
}
}

void RefreshCharge(Player* bot, IcehowlChargeState& state)
{
    Creature* icehowl = EngagedBeast(bot, ICEHOWL);
    if (!icehowl || icehowl->GetReactState() != REACT_PASSIVE)
    {
        state.cycle.reset();
        state.phase = IsIcehowlStaggered(icehowl)       ? CHARGE_DAZE
                      : HasIcehowlFrothingRage(icehowl) ? CHARGE_RAGE
                                                        : CHARGE_NONE;
        state.gaze = ObjectGuid::Empty;
        return;
    }

    if (!state.cycle || getMSTimeDiff(state.cycle->passiveMs, state.readMs) > CHARGE_REFRESH_GAP_MS)
        state.cycle.emplace().startMs = state.readMs;

    state.phase = FollowCycle(icehowl, *state.cycle, state.readMs);
    state.gaze = state.cycle->gaze;
}

ChargeLane const* LatchedLane(Player* bot)
{
    IcehowlChargeState const* state = FreshPart(bot, &BeastsFight::charge);
    return state && state->cycle && state->cycle->latchMs ? &state->cycle->lane : nullptr;
}

bool ChargeCycleActive(Player* bot)
{
    IcehowlChargeState const* state = FreshPart(bot, &BeastsFight::charge);
    return state && state->cycle && (state->cycle->latchMs || MsSince(state->cycle->startMs) <= CHARGE_LATCH_MAX_MS);
}

float DistanceToCharge(Player* bot, Position const& at)
{
    ChargeLane const* lane = LatchedLane(bot);
    return lane ? DistanceToLane(*lane, at) : std::numeric_limits<float>::max();
}

bool ChargeDodgeDue(Player* bot) { return DistanceToCharge(bot, *bot) < ICEHOWL_CHARGE_TRIGGER; }

bool ClearChargePath(RaidWalkAction& walk, Player* bot)
{
    std::optional<BeastsLeg>& leg = MineOf(bot).chargeDodge;
    ChargeLane const* lane = LatchedLane(bot);
    if (!lane)
    {
        leg.reset();
        return false;
    }

    auto const end = [bot](std::string const& branch, bool acted)
    {
        NoteDerived(bot, "nb.dodge", branch);
        return acted;
    };
    if (!AiOf(bot)->CanMove())
        return end("stunned", false);

    float const fromLane = DistanceToLane(*lane, *bot);
    bool const inLane = fromLane < ICEHOWL_TRAMPLE_RADIUS;
    if (leg && MsSince(leg->issuedMs) < DODGE_LATCH_MS &&
        DistanceToLane(*lane, leg->spot) >= ICEHOWL_CHARGE_TIGHT_CLEARANCE)
    {
        if (bot->GetExactDist2d(leg->spot) <= DODGE_ARRIVE)
            return end("clear", false);

        if (!leg->parked && BookedOn(bot, leg->spot) && !bot->IsMovementPreventedByCasting() &&
            Travelling(bot, leg->issuedMs))
            return end("hold", true);
    }
    bool const replacing = leg && !leg->parked;
    leg.reset();

    HazardSweepCache sweep;
    Circles const pools = SlimePoolCircles(bot, WORM_POOL_SOON_TICKS, WORM_POOL_CLEARANCE_PAD);
    std::optional<Position> spot = LaneClearSpot(bot, *lane, ICEHOWL_CHARGE_CLEARANCE, pools, sweep);
    bool const tight = !spot;
    if (tight && fromLane >= ICEHOWL_CHARGE_TIGHT_CLEARANCE && ClearOf(pools, *bot))
    {
        leg = BeastsLeg{bot->GetPosition(), getMSTime(), true};
        return end("clear", false);
    }

    if (tight)
        spot = LaneClearSpot(bot, *lane, ICEHOWL_CHARGE_TIGHT_CLEARANCE, pools, sweep);

    if (!spot && !pools.empty())
        spot = LaneClearSpot(bot, *lane, ICEHOWL_CHARGE_TIGHT_CLEARANCE, {}, sweep);

    if (!spot)
        return end("none", inLane);

    InterruptCast(bot);
    std::string const travel = "move " + Yards(bot->GetExactDist2d(*spot));
    switch (IssueDodge(walk, bot, *spot, replacing))
    {
        case MoveOutcome::Issued:
            leg = BeastsLeg{*spot, getMSTime(), false};
            return end(tight ? "tight" : travel, true);
        case MoveOutcome::AlreadyThere:
            return end("clear", false);
        default:
            return end("locked", inLane);
    }
}
}
