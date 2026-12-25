/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JormungarsTanks.h"

#include "IcehowlCharge.h"
#include "JormungarsCure.h"
#include "JormungarsPools.h"
#include "NorthrendBeastsState.h"
#include "NorthrendBeastsTanks.h"
#include "SpellMgr.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr float WORM_FLOOR_RADIUS = 35.0f;
constexpr float WORM_TAUNT_STAND = 20.0f;
constexpr float WORM_EDGE_MIN = 36.0f;
constexpr float WORM_EDGE_MAX = WORM_SPOT_FLOOR_RADIUS - 2.0f;
constexpr float WORM_EDGE_WORM_MIN = WORM_EDGE_MIN - WORM_TANK_OFFSET - 2.0f;
static_assert(WORM_EDGE_MIN < WORM_EDGE_MAX, "edge band");
constexpr float APPROACH_ARRIVE = 1.0f;
constexpr float APPROACH_REAIM_DISTANCE = 3.0f;
constexpr float DRAG_LEAD = 10.0f;
constexpr float DRAG_SWEEP_RADIUS = 30.0f;
constexpr uint32 DRAG_CURE_WAIT_MS = 6000;
constexpr uint32 DRAG_POOL_HORIZON_TICKS = 15;
constexpr float DRAG_OFFSETS = WORM_MELEE_RING + WORM_TANK_OFFSET + WORM_POOL_CLEARANCE_PAD;

void NoteWormMove(Player* bot, std::string const& branch) { NoteDerived(bot, "nb.wormmove", branch); }

bool IsWormSpewing(Player* bot, Unit* worm)
{
    JormungarsState const* state = WormsOf(bot);
    WormRead const* read = state ? state->Worm(worm->GetGUID()) : nullptr;
    return read && read->spewing;
}

bool TauntInReach(Player* bot, Unit* worm)
{
    AiObjectContext* context = AiOf(bot)->GetAiObjectContext();
    return std::ranges::any_of(
               std::to_array({"taunt", "hand of reckoning", "dark command", "growl"}),
               [&](char const* taunt)
               {
                   SpellInfo const* info = AiOf(bot)->CanCastSpell(taunt, worm)
                                               ? sSpellMgr->GetSpellInfo(AI_VALUE2(uint32, "spell id", taunt))
                                               : nullptr;
                   return info && bot->IsWithinCombatRange(worm, bot->GetSpellMaxRangeForTarget(worm, info)) &&
                          bot->IsWithinLOSInMap(worm);
               }) &&
           EncounterHelpers::CastClassTaunt(AiOf(bot), worm);
}

bool InFlight(Player* bot, WormTankLeg const& leg, WormLeg kind)
{
    return leg.kind == kind && BookedOn(bot, leg.spot) && Travelling(bot, leg.issuedMs);
}

bool StartLeg(BeastsTankAction& tank, Player* bot, WormTankLeg& leg, WormLeg kind, Position const& spot)
{
    if (bot->IsMovementPreventedByCasting())
        return false;

    if (BookedOn(bot, leg.spot))
        Booked(bot).clear();

    leg.kind = kind;
    leg.spot = spot;
    leg.issuedMs = getMSTime();
    return tank.MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false,
                       false, false, MovementPriority::MOVEMENT_COMBAT);
}

bool ApproachSubmerged(BeastsTankAction& tank, Player* bot, Creature* worm, WormTankLeg& leg)
{
    float const stand = IsWormMobile(worm) ? WORM_TAUNT_STAND : WORM_STATIONARY_MELEE_RANGE - 2.0f;
    if (bot->GetExactDist2d(worm) <= stand + APPROACH_ARRIVE || LatchedLane(bot))
    {
        leg.kind = WORM_LEG_NONE;
        return false;
    }

    if (InFlight(bot, leg, WORM_LEG_APPROACH) && worm->GetExactDist2d(leg.approachFrom) < APPROACH_REAIM_DISTANCE)
        return true;

    Position const spot = Offset(*worm, worm->GetAngle(bot), stand);
    float const travel = bot->GetExactDist2d(spot);
    if (!StartLeg(tank, bot, leg, WORM_LEG_APPROACH, spot))
        return false;

    leg.approachFrom = worm->GetPosition();
    NoteWormMove(bot, "approach " + Yards(travel));
    return true;
}

WormRead const* OtherStationary(JormungarsState const& state, Creature* worm)
{
    WormRead const* other = state.UpWorm(false);
    return other && other->guid != worm->GetGUID() ? other : nullptr;
}

bool NeedsDrag(Player* bot, JormungarsState const& state, Creature* worm)
{
    WormRead const* other = OtherStationary(state, worm);
    return (other && worm->GetExactDist2d(other->pos) < WORM_SWEEP_CLEARANCE + WORM_MELEE_RING) ||
           !ClearOf(PoolCircles(state.pools, WORM_POOL_SOON_TICKS, WORM_MELEE_RING), *worm) ||
           (bot->GetMap()->IsHeroic() && ARENA_CENTER.GetExactDist2d(worm) < WORM_EDGE_WORM_MIN);
}

bool DragWaits(JormungarsState const& state, WormMember const* me, JormungarsMine& mine)
{
    mine.dragNeededMs = mine.dragNeededMs.value_or(getMSTime());
    if (MsSince(*mine.dragNeededMs) >= DRAG_CURE_WAIT_MS || !me || !me->bile)
        return false;

    std::vector<WormMember const*> const carriers =
        state.Members([](WormMember const& member) { return member.bile; });
    auto const comesHere = [&](WormMember const& walker)
    {
        auto const reach = [&walker](WormMember const* carrier) { return walker.pos.GetExactDist(carrier->pos); };
        return walker.toxin && !walker.bile && !walker.stuck && reach(me) > WORM_CURE_TRIGGER &&
               Lowest(carriers, [&](WormMember const* carrier) { return CureReachable(state, walker, *carrier); },
                      reach) == me;
    };
    return std::ranges::any_of(state.roster, comesHere);
}

bool OnFloor(float x, float y) { return ARENA_CENTER.GetExactDist2d(x, y) <= WORM_FLOOR_RADIUS; }

bool OnEdge(float x, float y)
{
    float const dist = ARENA_CENTER.GetExactDist2d(x, y);
    return dist >= WORM_EDGE_MIN && dist <= WORM_EDGE_MAX;
}

bool DragOffHazards(BeastsTankAction& tank, Player* bot, Creature* worm, WormTankLeg& leg)
{
    bool const inFlight = InFlight(bot, leg, WORM_LEG_DRAG);
    bool const spewing = IsWormSpewing(bot, worm);
    if (spewing && inFlight)
    {
        bot->StopMoving();
        Booked(bot).clear();
    }

    JormungarsState const* state = WormsOf(bot);
    bool const drags = !spewing && !LatchedLane(bot) && bot->IsAlive() && state && state->engaged &&
                       worm->GetVictim() == bot && IsWormMobile(worm);
    bool const needed = drags && NeedsDrag(bot, *state, worm);
    if (!needed)
    {
        if (drags)
            WormMineOf(bot)->dragNeededMs.reset();

        leg.kind = WORM_LEG_NONE;
        return false;
    }

    Circles const pools = PoolCircles(state->pools, DRAG_POOL_HORIZON_TICKS, DRAG_OFFSETS);
    if (inFlight && ClearOf(pools, leg.spot))
        return true;

    if (!inFlight && DragWaits(*state, state->Member(bot->GetGUID()), *WormMineOf(bot)))
    {
        NoteWormMove(bot, "drag wait");
        return false;
    }

    Circles offPools = pools;
    offPools.emplace_back(bot->GetPosition(), FEET_CLEARANCE);
    Circles offAll = offPools;
    if (WormRead const* other = OtherStationary(*state, worm))
        offAll.emplace_back(other->pos, WORM_SWEEP_CLEARANCE + DRAG_OFFSETS);

    Position const lead = Offset(
        *bot, worm->GetExactDist2dSq(*bot) > 0.01f ? worm->GetAngle(bot) : bot->GetOrientation(), DRAG_LEAD);
    HazardSweepCache sweep;
    for (Circles const* hazards : {&offAll, &offPools})
        for (bool const edge : {true, false})
        {
            std::optional<Position> const spot =
                !edge || bot->GetMap()->IsHeroic()
                    ? ClearSpot(bot, *hazards, DRAG_SWEEP_RADIUS, &lead, edge ? &OnEdge : &OnFloor, sweep)
                    : std::nullopt;
            if (!spot)
                continue;

            float const travel = bot->GetExactDist2d(*spot);
            if (!StartLeg(tank, bot, leg, WORM_LEG_DRAG, *spot))
                return false;

            NoteWormMove(bot, (edge ? "drag edge " : "drag ") + Yards(travel));
            return true;
        }

    return false;
}

bool HoldWorm(BeastsTankAction& tank, Player* bot, BeastsTankDuty duty)
{
    WormTankLeg& leg = MineOf(bot).wormTankLeg[duty];
    Creature* worm = BeastOf(bot, duty);
    if (!worm)
    {
        leg.kind = WORM_LEG_NONE;
        return false;
    }

    if (IsWormSubmerged(worm))
        return ApproachSubmerged(tank, bot, worm, leg);

    if (leg.kind == WORM_LEG_APPROACH)
        leg.kind = WORM_LEG_NONE;

    bool const mobile = duty == HOLD_MOBILE_WORM;
    if (worm->GetVictim() != bot && !(mobile && IsWormSpewingAtOtherTank(bot, worm)) && TauntInReach(bot, worm))
        return true;

    if (CurrentTargetOf(bot) != worm)
        return tank.Attack(worm);

    return mobile && DragOffHazards(tank, bot, worm, leg);
}
}

bool IsWormSpewingAtOtherTank(Player* bot, Unit* worm)
{
    Player* victim = HeldBy(worm);
    return victim != bot && IsBeastsTank(victim) && IsWormSpewing(bot, worm);
}

bool HoldMobileWorm(BeastsTankAction& tank, Player* bot) { return HoldWorm(tank, bot, HOLD_MOBILE_WORM); }

bool HoldStationaryWorm(BeastsTankAction& tank, Player* bot) { return HoldWorm(tank, bot, HOLD_STATIONARY_WORM); }
}
