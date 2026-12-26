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

AnubarakPursuit::Point SpikeMotion(Creature* spike, bool marked)
{
    Position to;
    // after a fail it keeps its last victim but stands still until it marks again
    if (Unit* victim = marked ? spike->GetVictim() : nullptr)
        to = victim->GetPosition();
    else if (!spike->movespline->Finalized())
    {
        G3D::Vector3 const end = spike->movespline->FinalDestination();
        to.Relocate(end.x, end.y, end.z);
    }
    else
        return {};

    if (Dist2d(spike->GetPosition(), to) < ANUBARAK_DODGE_STILL)
        return {};

    Vec2 const toward = Toward(spike->GetPosition(), to);
    float const speed = spike->GetSpeed(MOVE_RUN);
    return {toward.x * speed, toward.y * speed};
}

std::vector<AnubarakPursuit::Point> const& DodgeTrack(Player* bot, Creature* spike)
{
    thread_local MsMemo memo;
    thread_local uint32 instanceId = 0;
    thread_local std::vector<AnubarakPursuit::Point> track;
    uint32 const now = getMSTime();
    if (memo.Holds(now) && instanceId == bot->GetInstanceId())
        return track;

    Player* kiter = GetSpikeTarget(bot);
    AnubarakState const* state = kiter ? SweepOf(bot) : nullptr;
    KitePlan const* plan = state ? &state->kitePlan : nullptr;
    bool const planned = plan && plan->valid && plan->kiter == kiter->GetGUID() && plan->candidate.track.size() >= 2;
    track = planned ? AnubarakPursuit::SpikeTrack(PursuitSpike(spike), PathFrom(*plan, kiter), ANUBARAK_DODGE_TRACK_S,
                                                  ANUBARAK_DODGE_TRACK_TICKS)
                    : AnubarakPursuit::MotionTrack(ToPoint(spike->GetPosition()), SpikeMotion(spike, kiter != nullptr),
                                                   ANUBARAK_DODGE_TRACK_S,
                                                   ANUBARAK_DODGE_TRACK_TICKS * AnubarakPursuit::TICK_S);
    memo.Begin(now);
    instanceId = bot->GetInstanceId();
    return track;
}

bool InDodgeDanger(Creature* spike, std::vector<AnubarakPursuit::Point> const& track, SpikeDodgeReach const& reach,
                   Position const& at)
{
    return Dist2d(spike->GetPosition(), at) < reach.danger ||
           !AnubarakPursuit::TrackClear(track, ToPoint(at), reach.lane);
}

bool DodgeWalkClear(Creature* spike, std::vector<AnubarakPursuit::Point> const& track, SpikeDodgeReach const& reach,
                    Position const& from, Position const& to)
{
    return AnubarakPursuit::TrackClear(track, ToPoint(to), reach.clearance) &&
           AnubarakPursuit::TrackClear(track, ToPoint(from), ToPoint(to), reach.lane) &&
           SegmentDistance2d(from, to, spike->GetPosition()) >= reach.danger;
}

bool GetAnubarakSpikeDodgeSpot(Player* bot, Position& out)
{
    Creature* spike = GetPursuingSpike(bot);
    if (!spike)
        return false;

    SpikeDodgeReach const reach = DodgeReach(bot, spike);
    std::vector<HazardCircle> onTrack;
    for (AnubarakPursuit::Point const& point : DodgeTrack(bot, spike))
        onTrack.emplace_back(Position(point.x, point.y, bot->GetPositionZ()), reach.clearance);

    std::vector<HazardCircle> withPatches = onTrack;
    if (AnubarakHeroic(bot))
        for (Position const& patch : PatchPositions(bot))
            withPatches.emplace_back(patch, ANUBARAK_PERMAFROST_SLOW_REACH);

    Position const home = DodgeHome(bot);
    HazardSweepCache cache;
    auto const clearOf = [&](std::vector<HazardCircle> const& hazards)
    {
        return FindNearestPositionClearOfHazards(bot, hazards, ANUBARAK_SPIKE_DODGE_SEARCH, 2.0f,
                                                 static_cast<float>(M_PI) / 8.0f, &home, {}, &cache);
    };
    out = clearOf(withPatches);
    if (out == Position() && withPatches.size() > onTrack.size())
        out = clearOf(onTrack);

    bool const found = !(out == Position());
    RaidObs::NoteDerived(bot, "anub.dodge", !found ? "none" : Dist2d(*bot, *spike) < reach.danger ? "spike" : "lane");
    return found;
}
}

DodgeHold const* GetAnubarakDodgeHold(Player* bot)
{
    AnubarakMine const* mine = MineOf(bot);
    if (!mine || !mine->dodgeHold || !bot->IsAlive() || bot->HasAura(SPELL_MARK) || !AnubarakEngaged(bot))
        return nullptr;

    DodgeHold const& hold = *mine->dodgeHold;
    uint32 const heldMs = getMSTimeDiff(hold.setMs, getMSTime());
    if (heldMs >= ANUBARAK_DODGE_HOLD_MS ||
        (heldMs >= ANUBARAK_DODGE_WALK_MS && Dist2d(*bot, hold.spot) > ANUBARAK_DODGE_HOLD_TRIGGER))
        return nullptr;

    Creature* spike = GetPursuingSpike(bot);
    if (!spike)
        return nullptr;

    Player* kiter = GetSpikeTarget(bot);
    if ((kiter ? kiter->GetGUID() : ObjectGuid::Empty) != hold.kiter)
        return nullptr;

    SpikeDodgeReach const reach = DodgeReach(bot, spike);
    std::vector<AnubarakPursuit::Point> const& track = DodgeTrack(bot, spike);
    if (InDodgeDanger(spike, track, reach, hold.spot) || DodgeWalkClear(spike, track, reach, hold.spot, hold.home))
        return nullptr;

    return &hold;
}

Position DodgeHome(Player* bot)
{
    Position home;
    return (GetAnubarakGatherSpot(bot, home) || GetAnubarakHealerStand(bot, home)) ? home : bot->GetPosition();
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
    Creature* spike = GetPursuingSpike(bot);
    Player* target = spike ? GetSpikeTarget(bot) : nullptr;
    return target &&
           SegmentDistance2d(spike->GetPosition(), target->GetPosition(), spot) < ANUBARAK_SPIKE_LANE_CLEARANCE;
}

bool AnubarakSpikeReachesFirst(Player* bot, Position const& spot, bool backwards)
{
    Creature* spike = GetPursuingSpike(bot);
    float const spikeSpeed = spike ? spike->GetSpeed(MOVE_RUN) : 0.0f;
    float const botSpeed = bot->GetSpeed(backwards ? MOVE_RUN_BACK : MOVE_RUN);
    if (spikeSpeed <= 0.0f || botSpeed <= 0.0f)
        return false;

    float const walkS = Dist2d(*bot, spot) / botSpeed;
    return Dist2d(spike->GetPosition(), spot) / spikeSpeed <= walkS + ANUBARAK_SPIKE_WALK_MARGIN_S;
}

bool AnubarakSpikeDangerAt(Player* bot, Position const& at)
{
    Creature* spike = GetPursuingSpike(bot);
    return spike && InDodgeDanger(spike, DodgeTrack(bot, spike), DodgeReach(bot, spike), at);
}

static bool AnubarakInSpikeDanger(Player* bot)
{
    return !bot->HasAura(SPELL_MARK) && AnubarakEngaged(bot) && AnubarakSpikeDangerAt(bot, *bot);
}

bool AvoidAnubarakSpike(RaidWalkAction& legs, Player* bot)
{
    Position spot;
    if (DodgeHold const* hold = GetAnubarakDodgeHold(bot))
    {
        spot = hold->spot;
        if (Dist2d(*bot, spot) <= ANUBARAK_DODGE_ARRIVE)
            return false;

        if (bot->isMoving() && BookedOn(BookedWalk(bot), spot))
            return true;
    }
    else if (GetAnubarakSpikeDodgeSpot(bot, spot))
        SetAnubarakDodgeHold(bot, spot);
    else
        return false;

    BreakCastPinningTheFeet(bot);
    ReleaseStalledWalk(bot);
    return ForceGo(legs, bot, spot, BookedOn(BookedWalk(bot), spot)) || bot->isMoving();
}

bool IsAnubarakDodgeHeld(Player* bot) { return GetAnubarakDodgeHold(bot) != nullptr; }

static bool AnubarakDodgeWalking(Player* bot)
{
    DodgeHold const* hold = GetAnubarakDodgeHold(bot);
    if (!hold || hold->arrived)
        return false;

    DodgeHold& own = *Mine(bot)->dodgeHold;
    own.arrived = Dist2d(*bot, own.spot) <= ANUBARAK_DODGE_ARRIVE;
    return !own.arrived;
}

bool AnubarakSpikeNearby(Player* bot) { return AnubarakInSpikeDanger(bot) || AnubarakDodgeWalking(bot); }

bool AnubarakWalkClearOfSpike(Player* bot, Position const& to)
{
    Creature* spike = GetPursuingSpike(bot);
    return !spike || DodgeWalkClear(spike, DodgeTrack(bot, spike), DodgeReach(bot, spike), *bot, to);
}
}
