/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionWalks.h"

#include <array>
#include <cstddef>

#include "HalionBall.h"
#include "HalionCarriers.h"
#include "HalionCommon.h"
#include "HalionPortals.h"
#include "Player.h"
#include "PlayerbotAI.h"

namespace RsHalion
{
namespace
{
using RsHalionPlan::Clear;
using RsHalionPlan::Distance;

constexpr float START_OFF = 2.0f;
constexpr float STOP_OFF = 0.7f;
constexpr float CROSS_FROM = 6.0f;
constexpr float ESCAPE_FROM = 1.0f;
constexpr std::array<char const*, 6> STEP_NAMES = {"none", "stand", "cross", "carry", "escape", "portal"};

struct Walk
{
    HalionStep step = HalionStep::None;
    Point to;
};

bool Settled(HalionMine& mine, Point from, Point to)
{
    float const off = Distance(from, to);
    mine.parked = off <= (mine.parked ? START_OFF : STOP_OFF);
    return mine.parked;
}

Walk PlanOutside(HalionState& state, Player* bot, uint32 now)
{
    HalionMine& mine = state.mine[bot->GetGUID()];
    Point const from = At(bot);
    if (HalionCarrier const* carrier = CarrierOf(state, bot))
        return {Settled(mine, from, carrier->slot) ? HalionStep::None : HalionStep::Carry, carrier->slot};

    Point portal;
    if (GetPortalWalk(state, bot, now, portal))
        return {HalionStep::Portal, portal};

    bool const tank = DutyOf(state, bot) == Duty::PhysicalTank;
    Point const to = tank ? TankStandOf(state, now) : BallSlotOf(state, bot, now);
    bool const settled = Settled(mine, from, to);
    if (tank && state.meteor.onTank)
        return {settled ? HalionStep::None : HalionStep::Cross, to};

    float const off = Distance(from, to);
    if (!tank && state.meteorOn == HalionMark::Ball && MeteorPending(state, now) && off > CROSS_FROM)
        return {HalionStep::Cross, to};

    if (off > ESCAPE_FROM && !Clear(from, FiresIn(state, HalionRealm::Physical, now)))
        return {HalionStep::Escape, to};

    return {settled ? HalionStep::None : HalionStep::Stand, to};
}

Walk PlanInside(HalionState& state, Player* bot, uint32 now)
{
    Point portal;
    if (GetPortalWalk(state, bot, now, portal))
        return {HalionStep::Portal, portal};

    return {};
}
}

void PlanWalk(HalionState& state, Player* bot, uint32 now)
{
    Walk walk;
    if (IsDutyBot(bot) && bot->IsAlive())
        walk = RealmOf(bot) == HalionRealm::Twilight ? PlanInside(state, bot, now) : PlanOutside(state, bot, now);

    HalionMine& mine = state.mine[bot->GetGUID()];
    mine.step = walk.step;
    mine.to = walk.to;
    NoteDerived(bot, "hal.walk", STEP_NAMES[static_cast<std::size_t>(walk.step)]);
}

bool IsHalionMovementOwned(PlayerbotAI* botAI) { return LiveState(botAI) && IsDutyBot(botAI->GetBot()); }

bool GetHalionStep(PlayerbotAI* botAI, HalionStep step, Position& spot)
{
    HalionMine const* mine = LiveState(botAI) ? MineOf(botAI->GetBot()) : nullptr;
    if (!mine || mine->step != step)
        return false;

    spot = Spot(mine->to);
    return true;
}
}
