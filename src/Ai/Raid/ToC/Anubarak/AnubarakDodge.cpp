/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakDodge.h"

#include <cmath>
#include <utility>
#include <vector>

#include "AnubarakCommon.h"
#include "AnubarakKite.h"
#include "AnubarakStands.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "MoveSpline.h"
#include "Player.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Timer.h"
#include "ToCData.h"

using namespace EncounterHelpers;
using namespace TrialOfTheCrusaderHelpers;

namespace ToCAnubarak
{
namespace
{
constexpr float ANUBARAK_SPIKE_WALK_MARGIN_S = 2.0f;

constexpr int ANUBARAK_DODGE_TRACK_TICKS = 2;
constexpr float ANUBARAK_DODGE_STILL = 0.5f;

static AnubarakPursuit::Point SpikeMotion(Creature* spike)
{
    Position to;
    if (Unit* victim = spike->GetVictim())
        to = victim->GetPosition();
    else if (!spike->movespline->Finalized())
    {
        G3D::Vector3 const end = spike->movespline->FinalDestination();
        to.Relocate(end.x, end.y, end.z);
    }
    else
        return {};

    Vec2 const toward = Delta(spike->GetPosition(), to);
    float const length = Length(toward);
    if (length < ANUBARAK_DODGE_STILL)
        return {};

    float const speed = spike->GetSpeed(MOVE_RUN);
    return {toward.x / length * speed, toward.y / length * speed};
}

static std::vector<AnubarakPursuit::Point> const& DodgeTrack(Player* bot, Creature* spike, AnubarakState& state)
{
    uint32 const now = getMSTime();
    if (state.dodgeTrackMemoValid && state.dodgeTrackMemoMs == now)
        return state.dodgeTrack;

    std::vector<AnubarakPursuit::Point> track;
    Player* kiter = GetSpikeTarget(bot);
    if (!kiter)
        track = AnubarakPursuit::MotionTrack(ToPoint(spike->GetPosition()), SpikeMotion(spike), ANUBARAK_DODGE_TRACK_S,
                                             ANUBARAK_DODGE_TRACK_TICKS * AnubarakPursuit::TICK_S);
    else
    {
        // only read the plan here, judging it can call back into the dodge (the kiter's own ticks judge it)
        KitePlan const& plan = state.kitePlan;
        if (plan.valid && plan.kiter == kiter->GetGUID() && plan.candidate.track.size() >= 2)
            track = AnubarakPursuit::SpikeTrack(PursuitSpike(spike), PathFrom(plan, kiter), ANUBARAK_DODGE_TRACK_S,
                                                ANUBARAK_DODGE_TRACK_TICKS);
        else
            track = AnubarakPursuit::MotionTrack(ToPoint(spike->GetPosition()), SpikeMotion(spike),
                                                 ANUBARAK_DODGE_TRACK_S,
                                                 ANUBARAK_DODGE_TRACK_TICKS * AnubarakPursuit::TICK_S);
    }

    state.dodgeTrack = std::move(track);
    state.dodgeTrackMemoValid = true;
    state.dodgeTrackMemoMs = now;
    return state.dodgeTrack;
}

static bool InDodgeDanger(Creature* spike, std::vector<AnubarakPursuit::Point> const& track,
                          SpikeDodgeReach const& reach, Position const& at)
{
    return Dist2d(spike->GetPosition(), at) < reach.danger ||
           !AnubarakPursuit::TrackClear(track, ToPoint(at), reach.lane);
}

static bool DodgeWalkClear(Creature* spike, std::vector<AnubarakPursuit::Point> const& track,
                           SpikeDodgeReach const& reach, Position const& from, Position const& to)
{
    return AnubarakPursuit::TrackClear(track, ToPoint(to), reach.clearance) &&
           AnubarakPursuit::TrackClear(track, ToPoint(from), ToPoint(to), reach.lane) &&
           SegmentDistance2d(from, to, spike->GetPosition()) >= reach.danger;
}

static Position DodgeHome(Player* bot)
{
    Position home;
    return (GetAnubarakGatherSpot(bot, home) || GetAnubarakHealerStand(bot, home)) ? home : bot->GetPosition();
}

static DodgeHold* ValidDodgeHold(Player* bot)
{
    if (!InToCInstance(bot) || !bot->IsAlive() || bot->HasAura(SPELL_MARK) ||
        !AnubarakEngaged(GET_PLAYERBOT_AI(bot)))
        return nullptr;

    AnubarakState* state = anubarakStates.Find(bot->GetInstanceId());
    if (!state)
        return nullptr;

    auto const it = state->dodgeHolds.find(bot->GetGUID());
    if (it == state->dodgeHolds.end())
        return nullptr;

    DodgeHold& hold = it->second;
    uint32 const heldMs = getMSTimeDiff(hold.setMs, getMSTime());
    if (heldMs >= ANUBARAK_DODGE_HOLD_MS ||
        (heldMs >= ANUBARAK_DODGE_WALK_MS && Dist2d(bot->GetPosition(), hold.spot) > ANUBARAK_DODGE_HOLD_TRIGGER))
        return nullptr;

    Creature* spike = GetPursuingSpike(bot);
    if (!spike)
        return nullptr;

    Player* kiter = GetSpikeTarget(bot);
    if ((kiter ? kiter->GetGUID() : ObjectGuid::Empty) != hold.kiter)
        return nullptr;

    SpikeDodgeReach const reach = DodgeReach(bot, spike);
    std::vector<AnubarakPursuit::Point> const& track = DodgeTrack(bot, spike, *state);
    if (InDodgeDanger(spike, track, reach, hold.spot) || DodgeWalkClear(spike, track, reach, hold.spot, hold.home))
        return nullptr;

    return &hold;
}
}

SpikeDodgeReach DodgeReach(Player* bot, Creature* spike)
{
    if (spike->GetSpeed(MOVE_RUN) > bot->GetSpeed(MOVE_RUN))
        return {ANUBARAK_SPIKE_DANGER_RADIUS_FAST, ANUBARAK_SPIKE_CLEARANCE_FAST, ANUBARAK_SPIKE_LANE_HALF_WIDTH_FAST,
                ANUBARAK_SPIKE_LANE_CLEARANCE_FAST};

    return {ANUBARAK_SPIKE_DANGER_RADIUS, ANUBARAK_SPIKE_CLEARANCE, ANUBARAK_SPIKE_LANE_HALF_WIDTH,
            ANUBARAK_SPIKE_LANE_CLEARANCE};
}

bool AnubarakSpikeLaneCrosses(Player* bot, Position const& spot)
{
    Creature* spike = bot ? GetPursuingSpike(bot) : nullptr;
    Player* target = spike ? GetSpikeTarget(bot) : nullptr;
    return target &&
           SegmentDistance2d(spike->GetPosition(), target->GetPosition(), spot) < ANUBARAK_SPIKE_LANE_CLEARANCE;
}

bool AnubarakSpikeReachesFirst(Player* bot, Position const& spot, bool backwards)
{
    Creature* spike = bot ? GetPursuingSpike(bot) : nullptr;
    float const spikeSpeed = spike ? spike->GetSpeed(MOVE_RUN) : 0.0f;
    float const botSpeed = bot ? bot->GetSpeed(backwards ? MOVE_RUN_BACK : MOVE_RUN) : 0.0f;
    if (spikeSpeed <= 0.0f || botSpeed <= 0.0f)
        return false;

    float const walkS = bot->GetExactDist2d(spot.GetPositionX(), spot.GetPositionY()) / botSpeed;
    return Dist2d(spike->GetPosition(), spot) / spikeSpeed <= walkS + ANUBARAK_SPIKE_WALK_MARGIN_S;
}

bool AnubarakSpikeDangerAt(Player* bot, Position const& at)
{
    Creature* spike = bot ? GetPursuingSpike(bot) : nullptr;
    AnubarakState* state = spike ? anubarakStates.Find(bot->GetInstanceId()) : nullptr;
    return state && InDodgeDanger(spike, DodgeTrack(bot, spike, *state), DodgeReach(bot, spike), at);
}

bool AnubarakInSpikeDanger(Player* bot)
{
    return bot && !bot->HasAura(SPELL_MARK) && AnubarakEngaged(GET_PLAYERBOT_AI(bot)) &&
           AnubarakSpikeDangerAt(bot, bot->GetPosition());
}

bool GetAnubarakSpikeDodgeSpot(Player* bot, Position& out)
{
    Creature* spike = bot ? GetPursuingSpike(bot) : nullptr;
    AnubarakState* state = spike ? anubarakStates.Find(bot->GetInstanceId()) : nullptr;
    if (!state)
        return false;

    SpikeDodgeReach const reach = DodgeReach(bot, spike);
    std::vector<HazardCircle> onTrack;
    for (AnubarakPursuit::Point const& point : DodgeTrack(bot, spike, *state))
        onTrack.emplace_back(Position(point.x, point.y, bot->GetPositionZ()), reach.clearance);

    std::vector<HazardCircle> withPatches = onTrack;
    if (AnubarakHeroic(bot))
        for (Creature* sphere : GetFrostSpheres(bot))
            if (IsPermafrostPatch(sphere))
                withPatches.emplace_back(sphere->GetPosition(), ANUBARAK_PERMAFROST_SLOW_REACH);

    Position const home = DodgeHome(bot);
    HazardSweepCache cache;
    Position spot = FindNearestPositionClearOfHazards(bot, withPatches, ANUBARAK_SPIKE_DODGE_SEARCH, 2.0f,
                                                      static_cast<float>(M_PI) / 8.0f, &home, {}, &cache);
    if (spot == Position() && withPatches.size() > onTrack.size())
        spot = FindNearestPositionClearOfHazards(bot, onTrack, ANUBARAK_SPIKE_DODGE_SEARCH, 2.0f,
                                                 static_cast<float>(M_PI) / 8.0f, &home, {}, &cache);

    if (spot == Position())
    {
        RaidObs::NoteDerived(bot, "anub.dodge", "none");
        return false;
    }

    bool const nearSpike = bot->GetExactDist2d(spike->GetPositionX(), spike->GetPositionY()) < reach.danger;
    RaidObs::NoteDerived(bot, "anub.dodge", nearSpike ? "spike" : "lane");
    out = spot;
    return true;
}

bool GetAnubarakDodgeHold(Player* bot, Position& spot)
{
    DodgeHold const* hold = ValidDodgeHold(bot);
    if (!hold)
        return false;

    spot = hold->spot;
    return true;
}

void SetAnubarakDodgeHold(Player* bot, Position const& spot)
{
    AnubarakState* state = bot ? ReadPhase(GET_PLAYERBOT_AI(bot)) : nullptr;
    if (!state || !GetPursuingSpike(bot))
        return;

    Player* kiter = GetSpikeTarget(bot);
    DodgeHold& hold = state->dodgeHolds[bot->GetGUID()];
    hold.spot = spot;
    hold.home = DodgeHome(bot);
    hold.kiter = kiter ? kiter->GetGUID() : ObjectGuid::Empty;
    hold.setMs = getMSTime();
    hold.arrived = false;
}

bool IsAnubarakDodgeHeld(PlayerbotAI* botAI)
{
    Position spot;
    return botAI && GetAnubarakDodgeHold(botAI->GetBot(), spot);
}

bool AnubarakDodgeWalking(Player* bot)
{
    DodgeHold* hold = ValidDodgeHold(bot);
    if (!hold || hold->arrived)
        return false;

    hold->arrived = Dist2d(bot->GetPosition(), hold->spot) <= ANUBARAK_DODGE_ARRIVE;
    return !hold->arrived;
}

bool AnubarakWalkClearOfSpike(Player* bot, Position const& to)
{
    Creature* spike = bot ? GetPursuingSpike(bot) : nullptr;
    AnubarakState* state = spike ? anubarakStates.Find(bot->GetInstanceId()) : nullptr;
    return !state ||
           DodgeWalkClear(spike, DodgeTrack(bot, spike, *state), DodgeReach(bot, spike), bot->GetPosition(), to);
}
}
