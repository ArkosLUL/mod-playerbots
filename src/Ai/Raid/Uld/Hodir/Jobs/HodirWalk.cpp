/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HodirWalk.h"

#include <algorithm>

#include "LastMovementValue.h"
#include "Playerbots.h"
#include "Timer.h"

namespace UldHodir
{
bool HodirWalkAction::WalkTo(Position const& dest, MovementPriority priority)
{
    return MoveTo(bot->GetMapId(), dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ(), false, false, false,
                  false, priority);
}

void HodirWalkAction::BreakPinningCast()
{
    if (bot->IsMovementPreventedByCasting())
        botAI->RequestSpellInterrupt();
}

void HodirWalkAction::ReleaseStalledWalk()
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    if (!bot->isMoving() && last.msTime && getMSTimeDiff(last.msTime, getMSTime()) > ULDUAR_HODIR_STALL_MS)
        last.clear();
}

void HodirWalkAction::ReleaseWalkElsewhere(Position const& dest)
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    if (last.msTime && last.priority <= MovementPriority::MOVEMENT_COMBAT &&
        last.lastMoveShort.GetExactDist2d(&dest) > ULDUAR_HODIR_STORM_CLOUD_COLLECT_PARK)
        last.clear();
}

HodirLeg LegTo(Player* bot, Position const& dest) { return {dest, bot->GetExactDist2d(&dest)}; }

bool KeepsLeg(Player* bot, HodirLeg& leg)
{
    float const remaining = bot->GetExactDist2d(&leg.dest);
    if (IsEmptyPosition(leg.dest) || remaining > leg.dist + ULDUAR_HODIR_DODGE_SLIP)
        return false;

    leg.dist = std::min(leg.dist, remaining);
    return true;
}
}
