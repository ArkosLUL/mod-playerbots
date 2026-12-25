/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JormungarsPools.h"

#include "IcehowlCharge.h"
#include "NorthrendBeastsState.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr uint32 POOL_PUSH_PASSES = 2;
constexpr uint32 POOL_RISE_TICKS = 3;

std::optional<Position> FindPoolExit(Player* bot, JormungarsState const& state)
{
    if (state.pools.empty())
        return {};

    WormGround const ground = GroundFrom(bot, state.pools);
    auto const onFloor = [&](float x, float y)
    {
        return ARENA_CENTER.GetExactDist2d(x, y) <= WORM_SPOT_FLOOR_RADIUS &&
               DistanceToCharge(bot, {x, y}) >= ICEHOWL_CHARGE_CLEARANCE;
    };
    auto const reachable = [&](float x, float y)
    { return onFloor(x, y) && !PathBlocked(ground, ground.from, {x, y}, true); };

    Circles const pools = PoolCircles(state.pools, WORM_POOL_SOON_TICKS, WORM_POOL_CLEARANCE_PAD);
    Position const prefer = Jittered(bot);
    HazardSweepCache sweep;
    auto const search = [&](SpotTest const& accept)
    { return ClearSpot(bot, pools, WORM_SEARCH_RADIUS, &prefer, accept, sweep); };

    std::optional<Position> spot;
    Unit* target = CurrentTargetOf(bot);
    if (target && target->IsAlive() && !ViewOf(bot).heal)
    {
        float const reach = (ViewOf(bot).ranged ? AiOf(bot)->GetRange("spell") + bot->GetCombatReach() +
                                                      target->GetCombatReach()
                                                : bot->GetMeleeRange(target)) -
                            1.0f;
        spot = search([&](float x, float y) { return target->GetExactDist2d(x, y) <= reach && reachable(x, y); });
    }
    if (!spot)
        spot = search(reachable);

    return spot ? spot : search(onFloor);
}
}

Circles PoolCircles(std::vector<WormPool> const& pools, uint32 ticks, float pad)
{
    Circles circles;
    for (WormPool const& pool : pools)
        circles.emplace_back(pool.pos, PoolRadiusIn(pool, ticks) + pad);

    return circles;
}

Circles SlimePoolCircles(Player* bot, uint32 ticks, float pad)
{
    JormungarsState const* state = WormsOf(bot);
    return state ? PoolCircles(state->pools, ticks, pad) : Circles();
}

Position PushOutOfSlimePools(PlayerbotAI* botAI, Position const& spot)
{
    Position out = spot;
    if (!botAI)
        return out;

    Circles const pools = SlimePoolCircles(botAI->GetBot(), WORM_POOL_SOON_TICKS, WORM_POOL_CLEARANCE_PAD);
    for (uint32 pass = 0; pass < POOL_PUSH_PASSES; ++pass)
    {
        for (HazardCircle const& pool : pools)
        {
            float const off = pool.first.GetExactDist2d(out);
            if (off >= pool.second)
                continue;

            auto const edge = [&pool, &spot](Position const& toward)
            {
                Position at = Offset(pool.first, pool.first.GetAngle(&toward), pool.second);
                at.m_positionZ = spot.GetPositionZ();
                return at;
            };
            Position const pushed = edge(off > FEET_CLEARANCE ? out : ARENA_CENTER);
            out = ARENA_CENTER.GetExactDist2d(pushed) > WORM_SPOT_FLOOR_RADIUS ? edge(ARENA_CENTER) : pushed;
        }
    }
    return out;
}

bool CorpseInSlimePool(Player* dead)
{
    return !ClearOf(SlimePoolCircles(dead, POOL_RISE_TICKS, WORM_POOL_TRIGGER_PAD), *dead);
}

bool InSlimePoolWithoutWorms(Player* bot)
{
    JormungarsState const* state = bot->IsAlive() ? WormsOf(bot) : nullptr;
    return state && !state->engaged && !state->pools.empty() &&
           !ClearOf(PoolCircles(state->pools, PoolTicksIn(PinnedCastRemainingMs(bot)), WORM_POOL_TRIGGER_PAD), *bot);
}

bool LeaveSlimePool(RaidWalkAction& walk, Player* bot)
{
    std::optional<BeastsLeg>& leg = MineOf(bot).poolExit;
    if (!InSlimePoolWithoutWorms(bot))
    {
        leg.reset();
        return false;
    }

    auto const end = [bot](std::string const& branch, bool acted)
    {
        NoteDerived(bot, "nb.poolmove", branch);
        return acted;
    };
    if (!AiOf(bot)->CanMove())
        return end("stunned", false);

    if (leg && BookedOn(bot, leg->spot))
    {
        if (MsSince(leg->issuedMs) < WORM_WALK_LATCH_MS && Travelling(bot, leg->issuedMs) &&
            ClearOf(SlimePoolCircles(bot, 0, WORM_POOL_TRIGGER_PAD), leg->spot))
            return end("hold", true);

        Booked(bot).clear();
    }
    leg.reset();

    std::optional<Position> const spot = FindPoolExit(bot, *WormsOf(bot));
    if (!spot)
        return end("none", false);

    InterruptCast(bot);
    DropForeignBooking(bot, *spot);
    std::string const travel = "move " + Yards(bot->GetExactDist2d(*spot));
    switch (RunTo(walk, bot, *spot))
    {
        case MoveOutcome::Issued:
            leg = BeastsLeg{*spot, getMSTime(), false};
            return end(travel, true);
        case MoveOutcome::AlreadyThere:
            return end("clear", false);
        default:
            return end("locked", true);
    }
}
}
