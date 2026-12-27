/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionHoming.h"

#include "HalionCommon.h"
#include "Player.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
using RsHalionPlan::Chaser;
using RsHalionPlan::Steer;

constexpr uint32 RESTS_AFTER_MS = 400;
constexpr float ARM_KEEP = 3.5f;
constexpr uint32 FIRST_LEAD_MS = 9000;
constexpr float FIRST_LEAD_ENDS = 5.0f;

Chaser ChaserOf(HalionDragon const& dragon, uint32 now)
{
    bool const rests = !dragon.movedMs || getMSTimeDiff(dragon.movedMs, now) >= RESTS_AFTER_MS;
    return {dragon.at, dragon.speed, rests};
}

bool JustPulled(HalionState const& state, uint32 now)
{
    return state.stage == HalionStage::Physical && getMSTimeDiff(state.startedMs, now) < FIRST_LEAD_MS;
}
}

void SteerDragon(HalionDragon& dragon, Player* tank, float play, float calm, std::vector<Circle> const& fires,
                 RsHalionPlan::Arms const* arms, uint32 now)
{
    if (!dragon.active || !tank || dragon.victim != tank->GetGUID())
    {
        ReleaseDragon(dragon);
        return;
    }

    dragon.steer = RsHalionPlan::SteerHome(dragon.homing, HALION_HOME, play, ChaserOf(dragon, now), At(tank),
                                           RunSpeed(tank), calm);
    if (dragon.homing.leads)
        dragon.homing.to = RsHalionPlan::ShiftStand(HALION_HOME, dragon.homing.to, fires, arms, ARM_KEEP);
}

void ReleaseDragon(HalionDragon& dragon)
{
    dragon.homing.leads = false;
    dragon.steer = Steer::Stand;
}

bool StandsUntilHeRests(HalionState& state, Player* tank, uint32 now)
{
    HalionDragon& dragon = state.physical;
    if (!JustPulled(state, now) || !dragon.active || dragon.victim != tank->GetGUID() ||
        !RsHalionPlan::StandsForHim(dragon.homing, HALION_HOME, ChaserOf(dragon, now), dragon.movedMs != 0, At(tank),
                                    tank->isMoving()))
        return false;

    dragon.homing.leads = false;
    dragon.steer = Steer::Halt;
    return true;
}

bool FirstLeadRuns(HalionState const& state, uint32 now)
{
    HalionDragon const& dragon = state.physical;
    return JustPulled(state, now) && (!dragon.homing.settled || dragon.homing.leads ||
                                      RsHalionPlan::Distance(dragon.at, HALION_HOME) > FIRST_LEAD_ENDS);
}

Point AnchorBy(Point anchor, HalionDragon const& dragon, uint32 now)
{
    return RsHalionPlan::AnchorOf(anchor, HALION_HOME, ChaserOf(dragon, now), dragon.homing);
}

bool StandsForDragon(HalionDragon const& dragon, Player* bot)
{
    return dragon.steer == Steer::Halt && dragon.victim == bot->GetGUID();
}
}
