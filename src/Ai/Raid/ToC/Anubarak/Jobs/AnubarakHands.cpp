/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakHands.h"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "AnubarakDodge.h"
#include "AnubarakKite.h"
#include "AnubarakPhases.h"
#include "AnubarakSideTanks.h"
#include "AnubarakStands.h"
#include "Creature.h"
#include "ObjectAccessor.h"
#include "PaladinHelper.h"
#include "Player.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Timer.h"
#include "ToCData.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCAnubarak
{
namespace
{
constexpr float ANUBARAK_KITE_CATCH_HORIZON_S = 20.0f;

constexpr float ANUBARAK_KITE_HAND_RESERVE_S = 2.5f;
constexpr float ANUBARAK_KITE_HAND_CLOSE_S = 1.5f;
constexpr float ANUBARAK_KITE_OWN_AFTER_HAND_S = 0.8f;

constexpr float ANUBARAK_KITE_OWN_LOW_HEALTH_PCT = 50.0f;

constexpr uint32 ANUBARAK_PROTECT_CLAIM_MS = 1500;

constexpr float ANUBARAK_ESCORT_SHORT = 20.0f;
constexpr float ANUBARAK_ESCORT_SPIKE_CLEARANCE = 15.0f;
constexpr float ANUBARAK_ESCORT_SPIKE_CLEARANCE_FAST = ANUBARAK_SPIKE_CLEARANCE_FAST;
constexpr float ANUBARAK_ESCORT_RINGS[] = {15.0f, 20.0f, 25.0f};
constexpr float ANUBARAK_ESCORT_PATCH_RINGS[] = {15.0f, 17.5f, 20.0f};
constexpr float ANUBARAK_ESCORT_COMMIT_S = 4.0f;
constexpr float ANUBARAK_ESCORT_REAIM = 6.0f;
constexpr float ANUBARAK_ESCORT_CENTRE_REACH = 45.0f;
constexpr int ANUBARAK_ESCORT_TRACK_TICKS = 5;
constexpr float ANUBARAK_FREEDOM_HAND_DUE_S = 3.0f;

constexpr float ANUBARAK_SHADOW_TURNS_DEG[] = {0.0f, 15.0f, -15.0f, 30.0f, -30.0f};

std::string ProtectRole(Player* bot, ProtectClaim const& claim)
{
    std::string const role = claim.need && claim.protector == bot->GetGUID()  ? "hop"
                             : claim.kiter == bot->GetGUID() && claim.selfDue ? "self"
                                                                              : "none";
    RaidObs::NoteDerived(bot, "anub.protect", role);
    return role;
}

struct EscortCase
{
    Player* paladin;
    Player* kiter;
    Creature* spike;
    std::vector<Position> patches;
    float spikeClearance;
    float laneClearance;
};

EscortCase CaseOf(Player* paladin, Player* kiter, Creature* spike, AnubarakState const& state)
{
    bool const fast = spike->GetSpeed(MOVE_RUN) > paladin->GetSpeed(MOVE_RUN);
    return {paladin,
            kiter,
            spike,
            PatchPositions(kiter, state),
            fast ? ANUBARAK_ESCORT_SPIKE_CLEARANCE_FAST : ANUBARAK_ESCORT_SPIKE_CLEARANCE,
            DodgeReach(paladin, spike).laneClearance};
}

template <class Clear>
bool NearestOnRings(Player* paladin, Position const& centre, float const (&rings)[3], Clear const& clear, Position& out)
{
    std::vector<Position> ring;
    for (float radius : rings)
        for (uint32 i = 0; i < ANUBARAK_RING_BEARINGS; ++i)
            if (Position const raw = Offset(centre, RingBearing(i), radius); clear(raw))
                ring.push_back(raw);

    std::sort(ring.begin(), ring.end(),
              [paladin](Position const& a, Position const& b) { return Dist2d(*paladin, a) < Dist2d(*paladin, b); });
    for (Position const& raw : ring)
        if (Position valid; OnFloor(paladin, raw, valid))
        {
            out = valid;
            return true;
        }

    return false;
}

bool ShadowSpot(EscortCase const& c, Position& out)
{
    Position const base = Dist2d(*c.kiter, ANUBARAK_ROOM_CENTER) > ANUBARAK_ESCORT_SHORT
                              ? StepToward(*c.kiter, ANUBARAK_ROOM_CENTER, ANUBARAK_ESCORT_SHORT)
                              : ANUBARAK_ROOM_CENTER;
    auto const clear = [&c](Position const& raw)
    {
        return Dist2d(raw, *c.spike) >= c.spikeClearance &&
               SegmentDistance2d(*c.spike, *c.kiter, raw) >= c.laneClearance &&
               Dist2d(raw, *c.kiter) <= ANUBARAK_HOP_RANGE - 1.0f &&
               !AnyWithin(c.patches, raw, ANUBARAK_HEALER_PATCH_CLEARANCE);
    };

    for (float degrees : ANUBARAK_SHADOW_TURNS_DEG)
    {
        Vec2 const arm = Rotate(Delta(ANUBARAK_ROOM_CENTER, base), degrees * ANUBARAK_DEG_TO_RAD);
        Position const raw = Offset(ANUBARAK_ROOM_CENTER, arm, 1.0f);
        Position valid;
        if (clear(raw) && OnFloor(c.paladin, raw, valid))
        {
            out = valid;
            return true;
        }
    }

    return NearestOnRings(c.paladin, *c.kiter, ANUBARAK_ESCORT_RINGS, clear, out);
}

bool CatchPost(EscortCase const& c, AnubarakState& state, KitePlan const& plan, float catchS, Position& out)
{
    AnubarakPursuit::Point const catchPoint = plan.outcome.catchPoint;
    Position const catchPos(catchPoint.x, catchPoint.y, c.kiter->GetPositionZ());
    EscortPostLatch& latch = state.escortPost;
    if (latch.valid && latch.kiter == c.kiter->GetGUID() &&
        Dist2d(latch.catchPoint, catchPos) <= ANUBARAK_ESCORT_REAIM &&
        Dist2d(latch.post, *c.spike) >= c.spikeClearance &&
        SegmentDistance2d(*c.spike, catchPos, latch.post) >= c.laneClearance)
    {
        out = latch.post;
        return true;
    }

    latch = EscortPostLatch();
    AnubarakPursuit::EscortRules rules;
    rules.centre = ToPoint(ANUBARAK_ROOM_CENTER);
    rules.centreReach = ANUBARAK_ESCORT_CENTRE_REACH;
    rules.patchClearance = ANUBARAK_HEALER_PATCH_CLEARANCE;
    rules.trackClearance = c.spikeClearance;
    rules.laneClearance = c.laneClearance;
    std::vector<AnubarakPursuit::Point> const track = AnubarakPursuit::SpikeTrack(
        PursuitSpike(c.spike), PathFrom(plan, c.kiter), catchS, ANUBARAK_ESCORT_TRACK_TICKS);
    for (AnubarakPursuit::Point const& post : AnubarakPursuit::EscortPosts(
             catchPoint, ToPoint(*c.spike), ToPoint(*c.kiter), ToPoint(*c.paladin), track, ToPoints(c.patches), rules))
    {
        Position valid;
        if (OnFloor(c.paladin, Position(post.x, post.y, c.paladin->GetPositionZ()), valid))
        {
            latch = {true, c.kiter->GetGUID(), catchPos, valid};
            out = valid;
            return true;
        }
    }

    return false;
}

bool PatchPost(EscortCase const& c, AnubarakState& state, KitePlan const& plan, Position& out)
{
    Position const& centre = plan.patchPos;
    auto const clear = [&](Position const& raw)
    {
        return Dist2d(raw, *c.spike) >= c.spikeClearance &&
               SegmentDistance2d(*c.spike, centre, raw) >= c.laneClearance &&
               SegmentDistance2d(*c.kiter, centre, raw) >= c.laneClearance &&
               Dist2d(raw, ANUBARAK_ROOM_CENTER) <= ANUBARAK_ESCORT_CENTRE_REACH &&
               !AnyWithin(c.patches, raw, ANUBARAK_HEALER_PATCH_CLEARANCE);
    };

    EscortPatchLatch& latch = state.escortPatch;
    if (latch.valid && latch.kiter == c.kiter->GetGUID() && latch.patch == plan.patchGuid &&
        Dist2d(latch.post, *c.spike) >= c.spikeClearance)
    {
        out = latch.post;
        return true;
    }

    if (!NearestOnRings(c.paladin, centre, ANUBARAK_ESCORT_PATCH_RINGS, clear, out))
        return false;

    latch = {true, c.kiter->GetGUID(), plan.patchGuid, out};
    return true;
}

bool EscortSpot(EscortCase const& c, AnubarakState& state, KitePlan const& plan, EscortRead& escort)
{
    EscortPatchLatch const& latched = state.escortPatch;
    AnubarakKiteBoost boost;
    bool const waits = plan.candidate.patch >= 0 && AiOf(c.kiter) &&
                       ((latched.valid && latched.kiter == c.kiter->GetGUID() && latched.patch == plan.patchGuid) ||
                        SpeedBoostRunning(c.kiter) || ReadySpeedBoost(c.kiter, boost));
    if (!waits)
        state.escortPatch = EscortPatchLatch();

    escort.patchPost = waits && PatchPost(c, state, plan, escort.spot);
    escort.post = escort.patchPost;
    if (escort.patchPost)
        return true;

    float const catchS = CatchLeftS(plan);
    bool const commit = catchS >= 0.0f && catchS <= ANUBARAK_ESCORT_COMMIT_S;
    if (!commit)
        state.escortPost = EscortPostLatch();

    escort.post = commit && CatchPost(c, state, plan, catchS, escort.spot);
    return escort.post || ShadowSpot(c, escort.spot);
}

Player* StandbyEscort(Player* kiter, AnubarakState& state)
{
    auto const qualifies = [kiter](Player* paladin)
    {
        return paladin && paladin != kiter && paladin->IsAlive() && AiOf(paladin) && !paladin->HasAura(SPELL_MARK) &&
               HandReady(paladin) && !AnubarakSideTankBusy(paladin);
    };

    Player* kept = state.standbyKiter == kiter->GetGUID() ? ObjectAccessor::GetPlayer(*kiter, state.standby) : nullptr;
    if (qualifies(kept))
        return kept;

    Player* best =
        Lowest(ProtectorOrder(kiter), qualifies, [kiter](Player* paladin) { return Dist2d(*kiter, *paladin); });
    state.standbyKiter = kiter->GetGUID();
    state.standby = best ? best->GetGUID() : ObjectGuid::Empty;
    return best;
}

void RefreshEscort(Player* bot, AnubarakState& state)
{
    EscortRead& escort = state.escort;
    uint32 const now = getMSTime();
    if (escort.memo.Holds(now))
        return;

    escort = EscortRead();
    escort.memo.Begin(now);

    Creature* spike = AnubarakHeroic(bot) ? GetPursuingSpike(bot) : nullptr;
    Player* kiter = spike ? GetSpikeTarget(bot) : nullptr;
    if (!kiter || AnubarakKiterImmune(kiter))
        return;

    KitePlan const& plan = PlanKite(kiter, spike, state);
    if (HandKite(plan) && plan.hand != kiter->GetGUID())
    {
        if (Player* paladin = LivingPlayer(bot, plan.hand))
        {
            escort.paladin = plan.hand;
            escort.spotValid = EscortSpot(CaseOf(paladin, kiter, spike, state), state, plan, escort);
        }

        return;
    }

    Player* standby = AiOf(kiter) && !kiter->HasAura(SPELL_FORBEARANCE) ? StandbyEscort(kiter, state) : nullptr;
    if (!standby)
        return;

    escort.paladin = standby->GetGUID();
    escort.standby = true;
    escort.spotValid = ShadowSpot(CaseOf(standby, kiter, spike, state), escort.spot);
}

void RefreshFreedom(Player* bot, AnubarakState& state)
{
    FreedomRead& freedom = state.freedom;
    uint32 const now = getMSTime();
    if (freedom.memo.Holds(now))
        return;

    freedom = FreedomRead();
    freedom.memo.Begin(now);

    Player* kiter = GetSpikeTarget(bot);
    if (!kiter || !UnitOnPermafrost(kiter) || kiter->HasAura(ai::paladin::SPELL_HAND_OF_FREEDOM))
        return;

    RefreshProtection(bot, state);
    ObjectGuid const protector = state.protect.protector;
    ObjectGuid handDue;
    if (Creature* spike = AnubarakHeroic(bot) ? GetPursuingSpike(bot) : nullptr)
    {
        KitePlan const& plan = PlanKite(kiter, spike, state);
        float const left = CatchLeftS(plan);
        if (HandKite(plan) && left >= 0.0f && left <= ANUBARAK_FREEDOM_HAND_DUE_S)
            handDue = plan.hand;
    }

    auto const frees = [&](Player* paladin)
    {
        PlayerbotAI* paladinAI = paladin->getClass() == CLASS_PALADIN && paladin->IsAlive() ? AiOf(paladin) : nullptr;
        return paladinAI && paladin->GetGUID() != protector && paladin->GetGUID() != handDue &&
               !ai::paladin::HasAnyPaladinHandFromCaster(kiter, paladin) &&
               (paladin == kiter ||
                (paladin->IsWithinDistInMap(kiter, ANUBARAK_HOP_RANGE) && paladin->IsWithinLOSInMap(kiter))) &&
               paladinAI->CanCastSpell("hand of freedom", kiter);
    };

    freedom.kiter = kiter->GetGUID();
    std::vector<Player*> order = {kiter};
    if (!frees(kiter))
        order = ProtectorOrder(bot);

    auto const freer = std::find_if(order.begin(), order.end(), frees);
    if (freer != order.end())
        freedom.paladin = (*freer)->GetGUID();
}

EscortRead const* EscortDutyOf(Player* bot)
{
    AnubarakState const* state = bot->getClass() == CLASS_PALADIN ? StateOf(bot) : nullptr;
    return state && state->escort.paladin == bot->GetGUID() && state->escort.spotValid ? &state->escort : nullptr;
}
}

void RefreshProtection(Player* bot, AnubarakState& state)
{
    ProtectClaim& claim = state.protect;
    uint32 const now = getMSTime();
    if (!claim.memo.Begin(now))
        return;

    claim.need = false;
    claim.spikeInImmunityRange = false;
    claim.spikeFaster = false;
    claim.standReachable = false;
    claim.heroic = AnubarakHeroic(bot);
    claim.selfDue = false;

    Creature* spike = GetPursuingSpike(bot);
    Player* kiter = spike ? GetSpikeTarget(bot) : nullptr;
    ObjectGuid const kiterGuid = kiter ? kiter->GetGUID() : ObjectGuid::Empty;
    if (kiterGuid != claim.kiter)
    {
        claim.kiter = kiterGuid;
        claim.protector.Clear();
        claim.passed.clear();
    }

    if (!kiter)
        return;

    float const spikeDist = Dist2d(*spike, *kiter);
    bool const immune = AnubarakKiterImmune(kiter);
    bool const forbearance = kiter->HasAura(SPELL_FORBEARANCE);
    KitePlan const& plan = PlanKite(kiter, spike, state);
    float const catchLeft = CatchLeftS(plan);
    bool const caught = catchLeft >= 0.0f;
    float const impaleMs = (caught ? catchLeft : ANUBARAK_KITE_CATCH_HORIZON_S) * IN_MILLISECONDS;

    AnubarakKiteBoost boost;
    int const boostTick = plan.candidate.boostTick;
    bool const boostFirst =
        AiOf(kiter) && claim.heroic && boostTick >= 0 &&
        (plan.outcome.handS < 0.0f || static_cast<float>(boostTick) * AnubarakPursuit::TICK_S <= plan.outcome.handS) &&
        ReadySpeedBoost(kiter, boost);
    bool const handDue =
        caught && impaleMs <= ANUBARAK_KITE_HAND_LEAD_S * IN_MILLISECONDS &&
        spikeDist <= ANUBARAK_IMPALE_REACH + std::max(0.0f, spike->GetSpeed(MOVE_RUN) - KiterRunSpeed(kiter)) *
                                                 ANUBARAK_KITE_HAND_CLOSE_S &&
        KiterRunSpeed(kiter) <= spike->GetSpeed(MOVE_RUN) && !boostFirst;
    claim.spikeInImmunityRange = spikeDist <= ANUBARAK_KITE_IMMUNITY_RANGE;
    claim.spikeFaster = caught;

    using AnubarakKitePlanner::Ending;
    bool const handKite = HandKite(plan);
    bool const selfHand = handKite && plan.hand == kiterGuid;
    bool const ownPlanned = plan.outcome.ownS >= 0.0f;
    claim.standReachable = (plan.outcome.ending == Ending::Patch || plan.outcome.ending == Ending::PatchHand) &&
                           !claim.spikeInImmunityRange;
    bool const teleportPlanned = plan.outcome.teleportS >= 0.0f;
    claim.need = !immune && !forbearance && !selfHand && handDue &&
                 (handKite || (!claim.standReachable && !ownPlanned && !teleportPlanned));

    if (!claim.protector.IsEmpty() && !immune)
    {
        if (!claim.need)
            claim.protector.Clear();
        else if (!LivingPlayer(bot, claim.protector) || getMSTimeDiff(claim.claimMs, now) >= ANUBARAK_PROTECT_CLAIM_MS)
        {
            claim.passed.push_back(claim.protector);
            claim.protector.Clear();
        }
    }

    if (claim.need && claim.protector.IsEmpty())
    {
        auto const serves = [&](Player* paladin)
        {
            return paladin && paladin != kiter && paladin->IsAlive() && AiOf(paladin) &&
                   std::find(claim.passed.begin(), claim.passed.end(), paladin->GetGUID()) == claim.passed.end() &&
                   paladin->IsWithinDistInMap(kiter, ANUBARAK_HOP_RANGE) && paladin->IsWithinLOSInMap(kiter) &&
                   HandReady(paladin);
        };

        Player* pick = handKite && !selfHand ? ObjectAccessor::GetPlayer(*bot, plan.hand) : nullptr;
        if (!serves(pick) && state.standbyKiter == kiterGuid && !state.standby.IsEmpty())
            pick = ObjectAccessor::GetPlayer(*bot, state.standby);

        if (!serves(pick))
        {
            std::vector<Player*> const order = ProtectorOrder(bot);
            auto const first = std::find_if(order.begin(), order.end(), serves);
            pick = first != order.end() ? *first : nullptr;
        }

        if (pick)
        {
            claim.protector = pick->GetGUID();
            claim.claimMs = now;
        }
    }

    if (!immune)
    {
        bool const ownDue = caught && impaleMs <= ANUBARAK_KITE_OWN_LEAD_S * IN_MILLISECONDS;
        bool const low = kiter->GetHealthPct() <= ANUBARAK_KITE_OWN_LOW_HEALTH_PCT;
        bool const ownNow = ownPlanned && low;
        bool const ownForced = claim.protector.IsEmpty() && !claim.standReachable &&
                               (low || KiterRunSpeed(kiter) <= spike->GetSpeed(MOVE_RUN));
        claim.selfDue = (selfHand && handDue && !forbearance) || ownNow || (ownDue && (ownPlanned || ownForced));
    }
    else if (plan.handLanded && plan.candidate.own && kiter->getClass() != CLASS_PALADIN && OwnImmunitySpell(kiter))
    {
        float const left = HandLeftS(kiter);
        claim.selfDue = left > 0.0f && left <= ANUBARAK_KITE_OWN_AFTER_HAND_S;
    }
}

void RefreshPaladinDuties(Player* bot, AnubarakState& state)
{
    RefreshEscort(bot, state);
    RefreshFreedom(bot, state);
}

std::vector<Player*> ProtectorOrder(Player* bot)
{
    std::vector<std::pair<uint8, Player*>> ranked;
    for (Player* member : BotsOf(bot))
    {
        if (member->getClass() != CLASS_PALADIN || member->HasAura(SPELL_MARK))
            continue;

        uint8 rank = PlayerbotAI::IsHeal(member) ? 2 : 0;
        if (IsAnubarakTankPlayer(member))
            rank = GetAnubarakBurrowerTankSide(member) >= 0 && !AnubarakSideTankBusy(member) ? 1 : 3;

        ranked.emplace_back(rank, member);
    }

    std::sort(ranked.begin(), ranked.end(), [](auto const& a, auto const& b)
              { return a.first != b.first ? a.first < b.first : a.second->GetGUID() < b.second->GetGUID(); });

    std::vector<Player*> order;
    for (auto const& entry : ranked)
        order.push_back(entry.second);

    return order;
}

bool AnubarakHandReserved(Player* bot)
{
    AnubarakState const* state = bot->getClass() == CLASS_PALADIN && AnubarakHeroic(bot) ? StateOf(bot) : nullptr;
    if (!state)
        return false;

    KitePlan const& plan = state->kitePlan;
    ObjectGuid const guid = bot->GetGUID();
    bool const planned = HandKite(plan) && plan.hand == guid;
    bool const claimed = state->protect.protector == guid && state->protect.kiter == plan.kiter;
    if (!plan.valid || (!planned && !claimed))
        return false;

    float const left = CatchLeftS(plan);
    if (left < 0.0f || left > ANUBARAK_KITE_HAND_RESERVE_S)
        return false;

    Player* kiter = ObjectAccessor::GetPlayer(*bot, plan.kiter);
    return kiter && kiter->HasAura(SPELL_MARK) && !UnderHandOfProtection(kiter);
}

bool AnubarakSwarmFreedomHeld(Player* bot)
{
    if (bot->getClass() != CLASS_PALADIN || !AnubarakLeechingSwarmActive(bot))
        return false;

    PlayerbotAI* botAI = AiOf(bot);
    Unit* target = botAI->IsMovementImpaired(bot) && !ai::paladin::HasAnyPaladinHandFromCaster(bot, bot)
                       ? bot
                       : botAI->GetAiObjectContext()->GetValue<Unit*>("party member snared target")->Get();
    Player* player = target ? target->ToPlayer() : nullptr;
    return player && IsAnubarakTankPlayer(player) && !player->isMoving();
}

Player* GetAnubarakKiterToFree(Player* bot)
{
    if (bot->getClass() != CLASS_PALADIN || !AnubarakEngaged(bot))
        return nullptr;

    AnubarakState const* state = StateOf(bot);
    bool const duty = state && state->freedom.paladin == bot->GetGUID();
    RaidObs::NoteDerived(bot, "anub.freedom", duty ? "cast" : "none");
    return duty ? ObjectAccessor::GetPlayer(*bot, state->freedom.kiter) : nullptr;
}

Player* GetAnubarakKiterToProtect(Player* bot)
{
    AnubarakState const* state = bot->getClass() == CLASS_PALADIN ? StateOf(bot) : nullptr;
    return state && ProtectRole(bot, state->protect) == "hop" ? LivingPlayer(bot, state->protect.kiter) : nullptr;
}

bool AnubarakKiterNeedsImmunity(Player* bot)
{
    AnubarakState const* state = StateOf(bot);
    return state && ProtectRole(bot, state->protect) == "self";
}

bool IsAnubarakEscort(Player* bot) { return EscortDutyOf(bot) != nullptr; }

bool AnubarakHopEscortDue(Player* bot)
{
    if (bot->getClass() != CLASS_PALADIN || !AnubarakEngaged(bot))
        return false;

    EscortRead const* escort = EscortDutyOf(bot);
    bool const off = escort && Dist2d(*bot, escort->spot) > ANUBARAK_ESCORT_HOLD;
    RaidObs::NoteDerived(bot, "anub.escort",
                         !escort             ? "none"
                         : escort->standby   ? "standby"
                         : escort->patchPost ? "patch"
                         : escort->post      ? "post"
                         : off               ? "walk"
                                             : "hold");
    return off;
}

bool WalkAnubarakEscort(RaidWalkAction& legs, Player* bot)
{
    EscortRead const* escort = EscortDutyOf(bot);
    return escort && GoReaiming(legs, bot, GetAnubarakPatchSafeLeg(bot, escort->spot));
}
}
