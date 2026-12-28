/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionWalks.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>

#include "HalionBall.h"
#include "HalionCarriers.h"
#include "HalionClump.h"
#include "HalionCommon.h"
#include "HalionHoming.h"
#include "HalionPortals.h"
#include "HalionThreat.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Spell.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
using RsHalionPlan::Clear;
using RsHalionPlan::Distance;

constexpr float START_OFF = 2.0f;
constexpr float BEAM_START_OFF = 1.0f;
constexpr float STOP_OFF = 0.7f;
constexpr float CROSS_FROM = 6.0f;
constexpr float ESCAPE_FROM = 1.0f;
constexpr float HURRY_NOW = 0.3f;
constexpr float HURRY_PORTAL = 1.0f;
constexpr float CROSS_SPARE = 1.0f;
constexpr float SAME_SPOT = 0.5f;
constexpr float NO_HURRY = 60.0f;
constexpr float DETOUR_BEFORE = 6.0f;
constexpr float MOUTH_KEEP = 13.0f;
constexpr uint32 FIRST_LEAD_MS = 9000;
constexpr uint32 FIRST_LEAD_STARTS_MS = 3000;
constexpr float FIRST_LEAD_ENDS = 5.0f;
constexpr std::array<char const*, 9> STEP_NAMES = {"none",   "stand", "cross", "carry", "escape",
                                                   "portal", "beam",  "halt",  "lure"};

struct Walk
{
    HalionStep step = HalionStep::None;
    Point to;
};

bool Settled(HalionMine& mine, Point from, Point to, float play = START_OFF)
{
    float const off = Distance(from, to);
    mine.parked = off <= (mine.parked ? play : STOP_OFF);
    return mine.parked;
}

bool KeepsStill(HalionState const& state, Player* bot, uint32 now)
{
    HalionRealm const realm = RealmOf(bot);
    return StandsForDragon(DragonIn(state, realm), bot) && Clear(At(bot), FiresIn(state, realm, now));
}

bool WaitsForTheFirstLead(HalionState const& state, Player* bot, uint32 now)
{
    if (state.stage != HalionStage::Physical || getMSTimeDiff(state.startedMs, now) >= FIRST_LEAD_MS ||
        !PlayerbotAI::IsMelee(bot) || IsHealer(bot) || DutyOf(state, bot) == Duty::PhysicalTank ||
        !IsDutyBot(HolderOf(state, bot, Duty::PhysicalTank)))
        return false;

    HalionDragon const& dragon = state.physical;
    bool const held = dragon.heldMs && getMSTimeDiff(dragon.heldMs, now) >= FIRST_LEAD_STARTS_MS;
    return !held || dragon.homing.leads || Distance(dragon.at, HALION_HOME) > FIRST_LEAD_ENDS;
}

std::vector<Circle> WithTheMouth(HalionState const& state, Player* bot, std::vector<Circle> circles = {})
{
    HalionDragon const& dragon = DragonIn(state, RealmOf(bot));
    Player* tank = dragon.active ? PlayerOf(bot, dragon.victim) : nullptr;
    if (tank && tank != bot && (IsTankPlayer(tank) || OwnsDragon(state, tank)))
        circles.push_back({At(tank), MOUTH_KEEP});

    return circles;
}

Walk Still(Player* bot) { return {bot->isMoving() ? HalionStep::Halt : HalionStep::None, At(bot)}; }

Walk Lure(HalionMine& mine, Point from, Point to)
{
    return {Settled(mine, from, to, BEAM_START_OFF) ? HalionStep::None : HalionStep::Lure, to};
}

bool StandsInPatch(HalionState const& state, Player* bot, uint32 now)
{
    std::vector<Circle> fires = FiresIn(state, HalionRealm::Physical, now);
    Point const mark = state.meteor.arms.at;
    std::erase_if(fires, [mark](Circle const& fire) { return Distance(fire.at, mark) < SAME_SPOT; });
    return !Clear(At(bot), fires);
}

Walk CrossTo(HalionState& state, Player* bot, Point to, uint32 now)
{
    float const left = MeteorLandsIn(state, now) - CROSS_SPARE;
    if (state.meteor.lastHealer == bot->GetGUID())
    {
        if (ClearOfArmsIn(state, bot, to) < left && !StandsInPatch(state, bot, now))
            return Still(bot);

        state.meteor.lastHealer.Clear();
    }

    bool const inTime = ClearOfBlastIn(state, bot, to) < left;
    return {HalionStep::Cross, inTime ? to : RsHalionPlan::AroundFires(At(bot), to, {MeteorBlast(state)})};
}

Walk PlanOutside(HalionState& state, Player* bot, uint32 now)
{
    HalionMine& mine = state.mine[bot->GetGUID()];
    Point const from = At(bot);
    if (LuresDragon(state, bot))
        return Lure(mine, from, TankStandOf(state, bot, now));

    if (HalionCarrier const* carrier = CarrierOf(state, bot))
        return {Settled(mine, from, carrier->slot) ? HalionStep::None : HalionStep::Carry,
                RsHalionPlan::AroundFires(from, carrier->slot, WithTheMouth(state, bot))};

    Point portal;
    bool waits = false;
    if (GetPortalWalk(state, bot, now, portal, waits))
        return {waits && Settled(mine, from, portal) ? HalionStep::None : HalionStep::Portal,
                RsHalionPlan::AroundFires(from, portal,
                                          WithTheMouth(state, bot, FiresIn(state, HalionRealm::Physical, now)))};

    if (KeepsStill(state, bot, now) || WaitsForTheFirstLead(state, bot, now))
        return Still(bot);

    bool const tank = DutyOf(state, bot) == Duty::PhysicalTank;
    Point const to = tank ? TankStandOf(state, bot, now) : BallSlotOf(state, bot, now);
    bool const settled = Settled(mine, from, to);
    if (tank && state.meteor.onTank)
        return {settled ? HalionStep::None : HalionStep::Cross, to};

    float const off = Distance(from, to);
    if (!tank && state.meteor.ballCrosses && MeteorPending(state, now) && off > CROSS_FROM)
        return CrossTo(state, bot, to, now);

    if (off > ESCAPE_FROM && !Clear(from, FiresIn(state, HalionRealm::Physical, now)))
        return {HalionStep::Escape, to};

    return {settled ? HalionStep::None : HalionStep::Stand,
            RsHalionPlan::AroundFires(from, to, WithTheMouth(state, bot))};
}

Walk PlanInside(HalionState& state, Player* bot, uint32 now)
{
    HalionMine& mine = state.mine[bot->GetGUID()];
    Point const from = At(bot);
    if (state.clump.known && LuresDragon(state, bot))
        return Lure(mine, from, TwilightLurePlaceOf(state, bot, now));

    if (HalionCarrier const* carrier = CarrierOf(state, bot))
    {
        bool const calm = VolleyOf(state, now).startsIn > DETOUR_BEFORE;
        return {Settled(mine, from, carrier->slot, BEAM_START_OFF) ? HalionStep::None : HalionStep::Carry,
                calm ? RsHalionPlan::AroundFires(from, carrier->slot, WithTheMouth(state, bot)) : carrier->slot};
    }

    Point portal;
    bool waits = false;
    if (GetPortalWalk(state, bot, now, portal, waits))
    {
        bool const calm = VolleyOf(state, now).startsIn > DETOUR_BEFORE;
        return {HalionStep::Portal,
                calm ? RsHalionPlan::AroundFires(
                           from, portal, WithTheMouth(state, bot, FiresIn(state, HalionRealm::Twilight, now)))
                     : portal};
    }

    if (!state.clump.known)
        return {};

    if (KeepsStill(state, bot, now))
        return Still(bot);

    bool urgent = false;
    std::vector<Circle> const fires = FiresIn(state, HalionRealm::Twilight, now);
    Point const to =
        DutyOf(state, bot) == Duty::TwilightTank
            ? TwilightTankPlaceOf(state, bot, now, urgent)
            : RsHalionPlan::StepOutOfFire(CutterNow(state, now), VolleyOf(state, now), state.clump.dragon,
                                          state.clump.facing, from, ClumpPlaceOf(state, bot, now, urgent),
                                          RunSpeed(bot), fires);
    if (Settled(mine, from, to, VolleyRuns(state, now) ? BEAM_START_OFF : START_OFF))
        return {HalionStep::None, to};

    if (urgent)
        return {HalionStep::Beam, to};

    if (Distance(from, to) > ESCAPE_FROM && !Clear(from, fires))
        return {HalionStep::Escape, to};

    bool const calm = VolleyOf(state, now).startsIn > DETOUR_BEFORE;
    return {HalionStep::Stand, calm ? RsHalionPlan::AroundFires(from, to, WithTheMouth(state, bot, fires)) : to};
}

float SecondsToSpare(HalionState const& state, Player* bot, HalionMine const& mine, uint32 now)
{
    Point const from = At(bot);
    switch (mine.step)
    {
        case HalionStep::Escape:
        case HalionStep::Carry:
        case HalionStep::Lure:
            return HURRY_NOW;
        case HalionStep::Portal:
            return HURRY_PORTAL;
        case HalionStep::Beam:
            return std::max(BeamHoldsOff(state, from, now), HURRY_NOW);
        case HalionStep::Cross:
            return MeteorLandsIn(state, now) - Distance(from, mine.to) / RunSpeed(bot) - CROSS_SPARE;
        default:
            return NO_HURRY;
    }
}
}

void DealCrossing(HalionState& state, std::vector<Player*> const& members, uint32 now)
{
    HalionMeteor& meteor = state.meteor;
    if (meteor.healersDealt || !meteor.ballCrosses || !MeteorPending(state, now))
        return;

    meteor.healersDealt = true;
    std::size_t crossing = 0;
    float least = std::numeric_limits<float>::max();
    for (Player* member : LivingIn(members, HalionRealm::Physical))
    {
        if (!IsHealer(member) || CarrierOf(state, member))
            continue;

        Point const to = BallSlotOf(state, member, now);
        if (Distance(At(member), to) <= CROSS_FROM)
            continue;

        ++crossing;
        float const clearIn = ClearOfArmsIn(state, member, to);
        if (IsDutyBot(member) && clearIn < least)
        {
            least = clearIn;
            meteor.lastHealer = member->GetGUID();
        }
    }

    if (crossing < 2)
        meteor.lastHealer.Clear();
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

void HurryCasters(HalionState& state, std::vector<Player*> const& members, uint32 now)
{
    for (Player* member : members)
    {
        Spell* cast = IsDutyBot(member) ? member->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
        if (!cast || cast->getState() != SPELL_STATE_PREPARING)
            continue;

        PlanWalk(state, member, now);
        float const left = static_cast<float>(cast->GetCastTimeRemaining()) / 1000.0f;
        if (left > SecondsToSpare(state, member, state.mine[member->GetGUID()], now))
            GET_PLAYERBOT_AI(member)->RequestSpellInterrupt();
    }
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
