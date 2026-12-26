/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JormungarsMoves.h"

#include "GormokSnobolds.h"
#include "IcehowlCharge.h"
#include "JormungarsBile.h"
#include "JormungarsCure.h"
#include "JormungarsPools.h"
#include "JormungarsSpots.h"
#include "NorthrendBeastsState.h"
#include "NorthrendBeastsTanks.h"
#include "NorthrendBeastsTargets.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr float MELEE_BEHIND = 6.0f;
static_assert(MELEE_BEHIND <= WORM_STATIONARY_MELEE_RANGE - 1.0f, "the aim is inside either form's role reach");
constexpr float HUNTER_MIN_RANGE_PAD = 6.0f;
constexpr float REACH_HOLD_SLACK = 1.0f;
constexpr float HOLD_MELEE_DRIFT = 2.5f;
constexpr float HOLD_MELEE_TURN_DEG = 20.0f;
constexpr float HOLD_DRIFT = 6.0f;
constexpr uint32 SEARCH_BACKOFF_MS = 1000;
constexpr uint32 REACH_HOLD_MS = 4000;
constexpr float CURE_NITRO_FROM = 15.0f;

enum SpreadTest : uint8
{
    SPREAD_STRICT,
    SPREAD_WITH_PAIR,
    SPREAD_SKIPPED
};

enum ReachHazard : uint8
{
    REACH_CLEAR,
    REACH_CROSSES,
    REACH_ENDS_IN
};

void NoteHold(Player* bot, std::string const& value) { NoteDerived(bot, "nb.wormhold", value); }

void NoteCure(Player* bot, std::string const& branch, ObjectGuid const& other)
{
    if (RaidObs::Active())
        NoteDerived(bot, "nb.cure", other ? branch + " " + RaidObs::DescribeAssignment(other) : branch);
}

void ReleaseHold(Player* bot, JormungarsMine& mine, std::string const& cause)
{
    mine.hold.reset();
    NoteHold(bot, "release " + cause);
}

WormMember SelfIn(JormungarsState const& state, Player* bot)
{
    if (WormMember const* member = state.Member(bot->GetGUID()))
        return *member;

    WormMember self;
    self.guid = bot->GetGUID();
    self.pos = bot->GetPosition();
    self.role = RoleOf(bot);
    return self;
}

bool HeldOut(JormungarsState const& state, Player* bot, WormMember const& me)
{
    return me.bile && DutyOf(bot) == NO_DUTY && !state.carrierOf.contains(me.guid);
}

bool BackedOff(JormungarsMine const& mine) { return mine.backoffMs && MsSince(*mine.backoffMs) < SEARCH_BACKOFF_MS; }

float WormMeleeRange(bool mobile) { return mobile ? WORM_MOBILE_MELEE_RANGE : WORM_STATIONARY_MELEE_RANGE; }

bool SprayLandsNear(JormungarsState const& state, ObjectGuid const& self, Position const& at)
{
    if (!state.spray)
        return false;

    if (state.spray->target != self)
        return state.spray->targetPos.GetExactDist2d(at) < WORM_SPRAY_TRIGGER;

    return std::ranges::any_of(state.roster, [&](WormMember const& member)
                               { return member.guid != self && member.pos.GetExactDist2d(at) < WORM_SPRAY_TRIGGER; });
}

Position MeleeStand(JormungarsState const& state, WormMember const& me, Position const& worm)
{
    auto const rank = std::ranges::count_if(
        state.roster, [&me](WormMember const& member)
        { return member.bot && member.role == WormRole::Melee && member.guid < me.guid; });
    float const side = rank % 2 == 0 ? 1.0f : -1.0f;
    return Offset(worm, worm.GetOrientation() + RAID_PI + side * Radians(WORM_MELEE_GROUP_DEG), WORM_MELEE_STAND);
}

bool IsLonePeer(std::vector<WormPeer> const& peers, WormPeer const& peer)
{
    return std::ranges::none_of(
        peers, [&peer](WormPeer const& other)
        { return &other != &peer && other.spot.GetExactDist2d(peer.spot) < WORM_SPREAD_TRIGGER; });
}

bool SpreadFailsAt(std::vector<WormPeer> const& peers, Position const& at, bool withPair)
{
    std::vector<WormPeer const*> close;
    for (WormPeer const& peer : peers)
        if (peer.spot.GetExactDist2d(at) < WORM_SPREAD_TRIGGER)
            close.push_back(&peer);

    return !close.empty() && !(withPair && close.size() == 1 && IsLonePeer(peers, *close.front())) &&
           std::ranges::none_of(close, &WormPeer::walks);
}

WormReason FirstFailedRule(WormPlan const& plan, Position const& at, bool heldSpot, SpreadTest spread)
{
    WormReason first = WormReason::None;
    for (WormCircle const& circle : plan.circles)
        if (circle.trigger > 0.0f && !(spread == SPREAD_SKIPPED && circle.reason == WormReason::Spread) &&
            (first == WormReason::None || circle.reason < first) &&
            circle.centre.GetExactDist2d(at) < circle.trigger)
            first = circle.reason;

    if (first != WormReason::None && first < WormReason::Spew)
        return first;

    bool const atPartner = plan.partner && plan.partner->first.GetExactDist2d(at) <= plan.partner->second;
    float const arc = plan.halfArc + (atPartner ? 0.0f : WORM_SPEW_TRIGGER_PAD);
    if (!plan.cureWalk && std::ranges::any_of(plan.ground.cones, [&](Position const& cone)
                                              { return InCone(cone, at, arc); }))
        return WormReason::Spew;

    if (first == WormReason::None && spread != SPREAD_SKIPPED &&
        SpreadFailsAt(plan.peers, at, spread == SPREAD_WITH_PAIR))
        first = WormReason::Spread;

    if (first != WormReason::None || heldSpot)
        return first;

    if (plan.stand && plan.stand->GetExactDist2d(at) > WORM_HOLD_TRIGGER)
        return plan.standReason;

    return plan.reachCrossesPool ? WormReason::Reach : WormReason::None;
}

std::optional<Position> ReachStop(Player* bot, WormMember const& me, Unit* target)
{
    float reach = 0.0f;
    if (me.Casts())
    {
        float const range = AiOf(bot)->GetRange("spell") + CONTACT_DISTANCE;
        if (bot->IsWithinCombatRange(target, range))
            return {};

        reach = range + bot->GetCombatReach() + target->GetCombatReach() - 1.0f;
    }
    else
    {
        if (bot->IsWithinMeleeRange(target))
            return {};

        reach = bot->GetMeleeRange(target) - 1.0f;
    }
    if (target->GetExactDist2d(bot) <= reach)
        return {};

    return Offset(*target, target->GetAngle(bot), reach);
}

ReachHazard ReachThroughHazard(Player* bot, JormungarsState const& state, WormMember const& me, Unit* target)
{
    if (DutyOf(bot) != NO_DUTY || !target || !target->IsAlive() || (!me.Casts() && HeldOut(state, bot, me)))
        return REACH_CLEAR;

    std::optional<Position> const stop = ReachStop(bot, me, target);
    if (!stop || bot->GetExactDist2d(*stop) > WORM_SEARCH_RADIUS)
        return REACH_CLEAR;

    auto const bileAt = [&](WormMember const& member)
    {
        return member.bile && member.guid != me.guid &&
               state.SpotOf(member).GetExactDist2d(*stop) < WORM_BILE_TRIGGER;
    };
    if (!ClearOf(PoolCircles(state.pools, WORM_POOL_SOON_TICKS, WORM_POOL_TRIGGER_PAD), *stop) ||
        (me.Clean() && std::ranges::any_of(state.roster, bileAt)))
        return REACH_ENDS_IN;

    WormGround const ground = GroundFrom(bot, state.pools);
    return PathBlocked(ground, ground.from, *stop, true) ? REACH_CROSSES : REACH_CLEAR;
}

WormReach ReachOf(Player* bot, JormungarsState const& state, WormMember const& me, Unit* target, bool heldOut,
                  std::optional<HazardCircle> const& healed)
{
    WormReach reach;
    if (me.role == WormRole::Heal)
    {
        float const heal = AiOf(bot)->GetRange("heal") + bot->GetCombatReach() - 1.0f;
        for (BeastsTankDuty const duty : {HOLD_MOBILE_WORM, HOLD_STATIONARY_WORM})
            if (Player* holder = HolderOf(bot, duty); holder && holder->IsAlive() && holder != bot)
                reach.all.emplace_back(holder->GetPosition(), heal + holder->GetCombatReach());

        if (healed)
            reach.all.push_back(*healed);
        return reach;
    }

    bool const aims = target && target->IsAlive();
    bool const ranged = me.role == WormRole::Ranged;
    if (heldOut && (aims || !ranged))
        reach.any = HealerCircles(state, bot);

    if (ranged && aims)
    {
        reach.all.emplace_back(target->GetPosition(), AiOf(bot)->GetRange("spell") + bot->GetCombatReach() +
                                                          target->GetCombatReach() - 1.0f);
        if (bot->getClass() == CLASS_HUNTER)
            for (WormRead const& worm : state.worms)
                if (worm.Up())
                    reach.floors.emplace_back(worm.pos, WormMeleeRange(worm.mobile) + HUNTER_MIN_RANGE_PAD);
    }
    else if (aims && !heldOut)
    {
        bool const worm = StageOf(target) == BEASTS_STAGE_WORMS;
        if (!worm || !IsWormSubmerged(target))
            reach.all.emplace_back(target->GetPosition(),
                                   (worm ? WormMeleeRange(IsWormMobile(target)) : bot->GetMeleeRange(target)) - 1.0f);
    }
    return reach;
}

void AddSpread(Player* bot, JormungarsState const& state, WormMember const& me, WormRead const* mobile, WormPlan& plan)
{
    for (WormMember const& member : state.roster)
        if (member.guid != me.guid && member.Casts() && member.Clean())
            plan.peers.push_back({state.SpotOf(member), member.bot && me.guid < member.guid});

    WormPeer const* pair = nullptr;
    for (WormPeer const& peer : plan.peers)
        if ((!pair || peer.spot.GetExactDist2d(bot) < pair->spot.GetExactDist2d(bot)) && IsLonePeer(plan.peers, peer))
            pair = &peer;

    for (WormPeer const& peer : plan.peers)
        plan.circles.push_back({WormReason::Spread, peer.spot, 0.0f, WORM_SPREAD_CLEARANCE,
                                static_cast<uint8>(USE_SPREAD | (&peer == pair ? USE_PAIR : 0))});

    if (mobile)
        plan.circles.push_back(
            {WormReason::Spread, mobile->pos, WORM_MELEE_STACK_TRIGGER, WORM_MELEE_STACK_CLEARANCE, USE_SPREAD});
}

void AddRules(Player* bot, JormungarsState const& state, WormMember const& me, Unit* target, bool heldOut,
              WormPlan& plan)
{
    bool const cureWalk = plan.cureWalk;
    std::vector<WormCircle>& circles = plan.circles;
    for (WormPool const& pool : state.pools)
    {
        circles.push_back({WormReason::Pool, pool.pos, PoolRadiusIn(pool) + WORM_POOL_TRIGGER_PAD,
                           PoolRadiusIn(pool, WORM_POOL_SOON_TICKS) + WORM_POOL_CLEARANCE_PAD, USE_HARD | USE_URGENT});
        plan.escapeFirst = plan.escapeFirst || pool.pos.GetExactDist2d(bot) < PoolRadiusIn(pool);
    }

    auto const addSpray = [&circles](Position const& at)
    { circles.push_back({WormReason::Spray, at, WORM_SPRAY_TRIGGER, WORM_SPRAY_CLEARANCE, USE_HARD | USE_URGENT}); };
    if (!cureWalk && state.spray && state.spray->target != me.guid)
        addSpray(state.spray->targetPos);
    else if (!cureWalk && state.spray)
        for (WormMember const& member : state.roster)
            if (member.guid != me.guid &&
                member.pos.GetExactDist2d(state.spray->targetPos) < 2.0f * WORM_SPRAY_TRIGGER)
                addSpray(member.pos);

    for (WormMember const& member : state.roster)
    {
        if (member.guid == me.guid)
            continue;

        if (member.bile && !me.toxin && cureWalk)
            circles.push_back({WormReason::None, state.SpotOf(member), 0.0f, WORM_BILE_CLEARANCE, USE_ESCAPE});
        else if (member.bile && !me.toxin)
            circles.push_back({WormReason::Bile, state.SpotOf(member), WORM_BILE_TRIGGER, WORM_BILE_CLEARANCE,
                               USE_HARD | USE_URGENT});
        else if (heldOut && member.Clean())
            circles.push_back({WormReason::Bile, state.SpotOf(member), WORM_BILE_TRIGGER, WORM_BILE_CLEARANCE,
                               USE_HARD | USE_ESCAPE | USE_CLEAN});
    }

    bool const sweepOnlyWhileCast = me.role == WormRole::Melee && target && target->IsAlive() &&
                                    !(StageOf(target) == BEASTS_STAGE_WORMS && IsWormMobile(target));
    for (WormRead const& worm : state.worms)
        if (worm.UpStationary() && DutyOf(bot) != HOLD_STATIONARY_WORM)
        {
            plan.ground.sweeps.push_back(worm.pos);
            bool const fires = !cureWalk && (worm.sweeping || !sweepOnlyWhileCast);
            circles.push_back({WormReason::Sweep, worm.pos, fires ? WORM_SWEEP_TRIGGER : 0.0f, WORM_SWEEP_CLEARANCE,
                               static_cast<uint8>(USE_HARD | (worm.sweeping ? USE_URGENT : 0))});
        }

    WormRead const* mobile = state.UpWorm(true);
    bool const spreads = !cureWalk && me.Casts() && me.Clean();
    if (spreads && state.UpWorm(false))
        AddSpread(bot, state, me, mobile, plan);
    if (spreads && mobile)
        circles.push_back(
            {WormReason::Clump, mobile->pos, WORM_MELEE_RING, WORM_CASTER_CLUMP_CLEARANCE, USE_HARD});
    if (Creature* gormok = !cureWalk && me.Casts() ? EngagedBeast(bot, GORMOK) : nullptr;
        gormok && !GormokForCarrier(bot))
        circles.push_back({WormReason::None, gormok->GetPosition(), 0.0f, GORMOK_STOMP_CLEARANCE, USE_HARD});

    circles.push_back({WormReason::None, bot->GetPosition(), 0.0f, FEET_CLEARANCE, USE_HARD});
}

bool AnchorDrifted(JormungarsState const& state, WormHold const& hold)
{
    if (!hold.anchor)
        return false;

    WormRead const* worm = state.Worm(hold.anchor);
    if (!worm || !worm->Up())
        return true;

    if (!worm->settled)
        return false;

    float const turn = TurnBetween(hold.anchorPos.GetOrientation(), worm->pos.GetOrientation());
    return worm->pos.GetExactDist2d(hold.anchorPos) > (hold.melee ? HOLD_MELEE_DRIFT : HOLD_DRIFT) ||
           (hold.melee && turn > Radians(HOLD_MELEE_TURN_DEG));
}

char const* ParkedFailure(WormPlan const& plan, WormSpot const& spot)
{
    bool const atPartner = spot.tier == WormTier::Partner || spot.tier == WormTier::Direct;
    SpreadTest const spread = atPartner || spot.tier == WormTier::NoSpread ? SPREAD_SKIPPED
                              : spot.tier == WormTier::Pair                ? SPREAD_WITH_PAIR
                                                                           : SPREAD_STRICT;
    WormReason const failed = FirstFailedRule(plan, spot.at, true, spread);
    if (failed != WormReason::None)
        return Name(failed);

    if (spot.Cures() && !(plan.partner && plan.partner->first.GetExactDist2d(spot.at) <= plan.partner->second))
        return "target";

    return atPartner || Reaches(plan.reach, spot.at, REACH_HOLD_SLACK) ? nullptr : "reach";
}

char const* HoldFailure(Player* bot, JormungarsState const& state, WormMember const& me, WormPlan const& plan,
                        WormHold& hold, ObjectGuid const& partner, std::optional<HazardCircle> const& healed)
{
    bool const walkOnly = !hold.Parks();
    bool const cures = hold.Cures();
    bool const partnerLeft = !partner || partner != hold.partner;
    if (partnerLeft && (hold.tier == WormTier::Detour || hold.tier == WormTier::Partial))
        return "target";

    if (plan.cureWalk && !cures && !(walkOnly && plan.urgent))
        return "cure";

    if (!walkOnly)
    {
        Unit* target = CurrentTargetOf(bot);
        ObjectGuid const aimed = target ? target->GetGUID() : ObjectGuid::Empty;
        if (cures ? partnerLeft : me.role != WormRole::Heal && hold.target != aimed)
            return "target";

        if (hold.form != state.form.Get())
            return "phase";

        if (!cures && AnchorDrifted(state, hold))
            return "drift";

        if (!cures && healed && healed->first.GetExactDist2d(hold.at) > healed->second + REACH_HOLD_SLACK)
            return "heal";
    }

    float const dist = bot->GetExactDist2d(hold.at);
    bool const pushed =
        dist > WORM_HOLD_TRIGGER || (dist > WORM_HOLD_ARRIVE && (plan.urgent || (cures && plan.cureWalk)));
    if (hold.parked ? pushed : dist > WORM_HOLD_ARRIVE)
    {
        char const* cause = UnsafeCause(plan, hold.at, plan.urgent || walkOnly, hold.tier == WormTier::Cross);
        if (hold.parked && !cause)
        {
            hold.parked = false;
            NoteHold(bot, "unpark");
        }
        return cause;
    }

    if (!hold.parked && walkOnly)
        return "arrived";

    char const* cause = ParkedFailure(plan, hold);
    if (!hold.parked && !cause)
    {
        hold.parked = true;
        NoteHold(bot, "park");
    }
    return cause;
}

std::optional<WormPlan> MakePlan(Player* bot, JormungarsState const& state, JormungarsMine& mine)
{
    WormMember const me = SelfIn(state, bot);
    auto const [partner, runs] = PairingOf(state, bot, me);
    ObjectGuid const partnerGuid = partner ? partner->guid : ObjectGuid::Empty;
    auto const runner = state.runnerOf.find(me.guid);
    bool const waits = !partner && me.stuck;
    NoteCure(bot, runs ? "run" : partner ? "seek" : waits ? "wait" : "none",
             waits && runner != state.runnerOf.end() ? runner->second : partnerGuid);

    if (!runs && (DutyOf(bot) == HOLD_MOBILE_WORM || DutyOf(bot) == HOLD_STATIONARY_WORM))
    {
        if (mine.hold)
            ReleaseHold(bot, mine, "target");

        return {};
    }

    if (LatchedLane(bot))
        return {};

    WormPlan plan;
    plan.halfArc = WormSpewHalfArc(AiOf(bot));
    plan.ground = GroundFrom(bot, state.pools);
    if (partner)
    {
        bool const runsFar = runs && RunsFar(*partner);
        plan.partner = HazardCircle(partner->pos, runsFar ? WORM_RUN_TRIGGER : WORM_CURE_TRIGGER);
        plan.cureWalk = bot->GetExactDist(partner->pos) > plan.partner->second;
        if (plan.cureWalk)
            plan.ground.partner = HazardCircle(partner->pos, runsFar ? WORM_RUN_REACH : WORM_CURE_REACH);
    }
    plan.urgent = UrgentAt(state, me, *bot, !plan.cureWalk, plan.halfArc, PinnedCastRemainingMs(bot));

    Unit* target = CurrentTargetOf(bot);
    bool const heldOut = HeldOut(state, bot, me);
    AddRules(bot, state, me, target, heldOut, plan);
    plan.ground.coneArc = plan.halfArc + (plan.cureWalk ? 0.0f : WORM_SPEW_CLEAR_PAD);
    for (WormRead const& worm : state.worms)
    {
        if (worm.UpMobile() && worm.spewArmed)
            plan.ground.cones.push_back(worm.pos);
        if (worm.UpMobile() && (plan.cureWalk ? worm.spewing : worm.spewArmed))
            plan.ground.pathCones.push_back(worm.pos);
    }

    WormRead const* mobile = state.UpWorm(true);
    WormRead const* stationary = state.UpWorm(false);
    if (me.role == WormRole::Melee && me.Clean() && mobile && mobile->settled && target &&
        target->GetGUID() == mobile->guid)
    {
        plan.stand = MeleeStand(state, me, mobile->pos);
        plan.ground.rearOf = mobile->pos;
    }
    else if (heldOut && mine.scatter)
    {
        plan.stand = mine.scatter->spot;
        plan.standReason = WormReason::Bile;
    }
    plan.reachCrossesPool = !plan.cureWalk && ReachThroughHazard(bot, state, me, target) != REACH_CLEAR;
    plan.spreadStrict = bot->GetMap()->IsHeroic() && stationary == &state.worms[SLOT_DREADSCALE];

    std::optional<HazardCircle> healed;
    if (me.role == WormRole::Heal)
    {
        AiObjectContext* context = AiOf(bot)->GetAiObjectContext();
        Unit* hurt = AI_VALUE(Unit*, "party member to heal");
        if (hurt && hurt != bot && hurt->IsAlive())
            healed.emplace(hurt->GetPosition(), AiOf(bot)->GetRange("heal") + bot->GetCombatReach() +
                                                    hurt->GetCombatReach() - 1.0f);
    }
    plan.reach = ReachOf(bot, state, me, target, heldOut, healed);

    if (plan.cureWalk)
        plan.preferNear = partner->pos;
    else if (plan.stand && !heldOut)
        plan.preferNear = *plan.stand;
    else if (!heldOut && me.role == WormRole::Melee && target && target->IsAlive() &&
             StageOf(target) == BEASTS_STAGE_WORMS && !IsWormSubmerged(target))
        plan.preferNear = Offset(*target, target->GetOrientation(), -MELEE_BEHIND);
    else
        plan.preferNear = Jittered(bot);

    if (mine.hold)
    {
        char const* cause = HoldFailure(bot, state, me, plan, *mine.hold, partnerGuid, healed);
        if (!cause)
        {
            mine.hold->checkedMs = state.readMs;
            plan.reason = mine.hold->parked ? WormReason::None : mine.hold->reason;
            return plan;
        }
        ReleaseHold(bot, mine, cause);
    }

    plan.reason = !plan.cureWalk ? FirstFailedRule(plan, *bot, false, SPREAD_STRICT)
                  : runs         ? WormReason::Run
                                 : WormReason::Cure;
    if (!plan.urgent && BackedOff(mine))
        plan.reason = WormReason::None;

    return plan;
}

void SetHold(Player* bot, WormSpot const& spot, bool parked)
{
    JormungarsState const* state = bot->IsAlive() ? WormsOf(bot) : nullptr;
    if (!state || !state->engaged)
        return;

    std::optional<WormHold>& hold = WormMineOf(bot)->hold;
    bool const same = hold && hold->reason == spot.reason && hold->tier == spot.tier &&
                      hold->at.GetExactDist2d(spot.at) <= WALK_SPOT_TOLERANCE;
    if (!same)
    {
        WormMember const me = SelfIn(*state, bot);
        WormHold fresh;
        fresh.form = state->form.Get();
        fresh.melee = !me.Casts();
        if (Unit* target = CurrentTargetOf(bot))
            fresh.target = target->GetGUID();
        if (WormRead const* anchor = state->UpWorm(state->UpWorm(true) != nullptr))
        {
            fresh.anchor = anchor->guid;
            fresh.anchorPos = anchor->pos;
        }
        if (WormMember const* partner = spot.Cures() ? PairingOf(*state, bot, me).partner : nullptr)
            fresh.partner = partner->guid;

        hold = fresh;
        NoteHold(bot, std::string("set ") + Name(spot.reason) + " " + Name(spot.tier));
    }
    static_cast<WormSpot&>(*hold) = spot;
    hold->issuedMs = getMSTime();
    hold->checkedMs = state->readMs;
    hold->parked = parked;
    if (parked)
        NoteHold(bot, "park");
}

WormPlan const* PlanOf(Player* bot)
{
    JormungarsState const* state = bot->IsAlive() ? WormsOf(bot) : nullptr;
    JormungarsMine const* mine = state ? state->MineOf(bot->GetGUID()) : nullptr;
    return mine && mine->plan ? &*mine->plan : nullptr;
}

JormungarsState const* EngagedWorms(Player* bot)
{
    JormungarsState const* state = bot->IsAlive() ? WormsOf(bot) : nullptr;
    return state && state->engaged ? state : nullptr;
}
}

WormRole RoleOf(Player* player)
{
    if (IsBeastsTank(player))
        return WormRole::Tank;

    return PlayerbotAI::IsHeal(player)        ? WormRole::Heal
           : PlayerbotAI::IsRangedDps(player) ? WormRole::Ranged
                                              : WormRole::Melee;
}

bool UrgentAt(JormungarsState const& state, WormMember const& who, Position const& at, bool dodgesSpray, float halfArc,
              uint32 castRemainingMs)
{
    if (!ClearOf(PoolCircles(state.pools, PoolTicksIn(castRemainingMs), 0.0f), at) ||
        (dodgesSpray && SprayLandsNear(state, who.guid, at)))
        return true;

    auto const splashes = [&](WormMember const& member)
    { return member.bile && member.guid != who.guid && member.pos.GetExactDist2d(at) < WORM_SPLASH_RADIUS; };
    if (!who.toxin && std::ranges::any_of(state.roster, splashes))
        return true;

    return std::ranges::any_of(
        state.worms, [&](WormRead const& worm)
        {
            return (worm.UpMobile() && worm.spewing && InSpewDanger(worm.pos, at, halfArc)) ||
                   (worm.UpStationary() && worm.sweeping && !who.stationaryHolder &&
                    worm.pos.GetExactDist2d(at) < WORM_SWEEP_RADIUS);
        });
}

void PlanWormMove(Player* bot, JormungarsState& state)
{
    if (!state.engaged)
    {
        if (state.live && bot->IsAlive())
            NoteCure(bot, "none", ObjectGuid::Empty);
        return;
    }

    JormungarsMine& mine = state.mine[bot->GetGUID()];
    mine.plan = bot->IsAlive() ? MakePlan(bot, state, mine) : std::nullopt;
}

bool IsWormMisplaced(Player* bot)
{
    WormPlan const* plan = PlanOf(bot);
    return plan && plan->reason != WormReason::None;
}

bool RepositionForWorms(RaidWalkAction& walk, Player* bot)
{
    if (!IsWormMisplaced(bot))
        return false;

    auto const end = [bot](std::string const& branch, bool acted)
    {
        NoteDerived(bot, "nb.wormmove", branch);
        return acted;
    };
    if (!AiOf(bot)->CanMove())
        return end("stunned", false);

    WormPlan const& plan = *PlanOf(bot);
    JormungarsMine& mine = *WormMineOf(bot);
    bool const onHold = mine.hold && BookedOn(bot, mine.hold->at);
    if (onHold && MsSince(mine.hold->issuedMs) < WORM_WALK_LATCH_MS && Travelling(bot, mine.hold->issuedMs))
        return end(std::string("hold ") + Name(mine.hold->reason), true);

    if (bot->IsMovementPreventedByCasting() && !plan.urgent)
        return end("locked", false);

    std::optional<WormSpot> const spot = mine.hold ? std::optional<WormSpot>(*mine.hold) : FindWormSpot(bot, plan);
    if (!spot)
    {
        if (!plan.urgent)
            mine.backoffMs = getMSTime();

        return end(std::string("none ") + Name(plan.reason), plan.urgent);
    }

    InterruptCast(bot);
    std::optional<Position>& issued = MineOf(bot).wormWalk;
    if (onHold || (issued && BookedOn(bot, *issued)))
        Booked(bot).clear();

    DropForeignBooking(bot, spot->at);
    float const travel = bot->GetExactDist2d(spot->at);
    switch (RunTo(walk, bot, spot->at,
                  plan.urgent || spot->Cures() ? MovementPriority::MOVEMENT_FORCED : MovementPriority::MOVEMENT_COMBAT))
    {
        case MoveOutcome::Issued:
            SetHold(bot, *spot, false);
            issued = spot->at;
            end("move " + Yards(travel) + " " + Name(spot->reason) + " " + Name(spot->tier), true);
            if (spot->Cures() && travel > CURE_NITRO_FROM && EncounterHelpers::UseNitroBoosts(bot) && RaidObs::Active())
                RaidObs::Note(bot, "nb.nitro", "cure " + Yards(travel));

            return true;
        case MoveOutcome::AlreadyThere:
            if (spot->Parks())
                SetHold(bot, *spot, true);

            return end("clear", false);
        default:
            return end("locked", plan.urgent);
    }
}

bool IsWormSpotHeld(Player* bot)
{
    JormungarsState const* state = bot->IsAlive() ? WormsOf(bot) : nullptr;
    JormungarsMine const* mine = state ? state->MineOf(bot->GetGUID()) : nullptr;
    return mine && mine->hold && state->IsFresh(*mine->hold);
}

bool IsWormWalkInFlight(Player* bot)
{
    JormungarsState const* state = WormsOf(bot);
    JormungarsMine const* mine = state ? state->MineOf(bot->GetGUID()) : nullptr;
    return mine && mine->hold && !mine->hold->parked && MsSince(mine->hold->issuedMs) < WORM_WALK_LATCH_MS &&
           bot->isMoving() && mine->hold->at.GetExactDist2d(Booked(bot).lastMoveShort) <= WALK_SPOT_TOLERANCE;
}

bool WormReachCrossesPool(Player* bot)
{
    JormungarsState const* state = EngagedWorms(bot);
    if (!state)
        return false;

    JormungarsMine& mine = *WormMineOf(bot);
    ReachHazard const hazard = ReachThroughHazard(bot, *state, SelfIn(*state, bot), CurrentTargetOf(bot));
    if (hazard == REACH_CLEAR)
    {
        mine.reachHoldMs.reset();
        return false;
    }

    if (!BackedOff(mine))
        return true;

    if (hazard != REACH_ENDS_IN)
        return false;

    mine.reachHoldMs = mine.reachHoldMs.value_or(getMSTime());
    return MsSince(*mine.reachHoldMs) < REACH_HOLD_MS;
}

bool WormReachIntoSpew(Player* bot)
{
    JormungarsState const* state = EngagedWorms(bot);
    Unit* target = state && DutyOf(bot) == NO_DUTY ? CurrentTargetOf(bot) : nullptr;
    std::optional<Position> const stop =
        target && target->IsAlive() ? ReachStop(bot, SelfIn(*state, bot), target) : std::nullopt;
    if (!stop)
        return false;

    float const coneArc = WormSpewHalfArc(AiOf(bot)) + WORM_SPEW_CLEAR_PAD;
    return std::ranges::any_of(
        state->worms, [&](WormRead const& worm)
        { return worm.UpMobile() && worm.spewArmed && SpewBlocksWalk(*bot, *stop, worm.pos, coneArc); });
}

bool IsBileCarrierHeldOut(Player* bot)
{
    JormungarsState const* state = EngagedWorms(bot);
    WormMember const* me = state ? state->Member(bot->GetGUID()) : nullptr;
    return me && me->bile && DutyOf(bot) == NO_DUTY;
}
}
