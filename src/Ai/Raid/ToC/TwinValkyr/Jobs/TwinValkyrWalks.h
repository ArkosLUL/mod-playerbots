/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCTWINVALKYRWALKS_H
#define PLAYERBOTS_TOCTWINVALKYRWALKS_H

#include "TwinValkyrCommon.h"

namespace ToCTwinValkyr
{
struct TwinWaitBudget;

struct TwinStep
{
    MovementPriority priority = MovementPriority::MOVEMENT_FORCED;
    bool exact = false;
    bool dropOther = false;
    bool backwards = false;
};

LastMovement& BookedWalk(Player* bot);
void ReleaseWalk(Player* bot, Position const& to, bool dropOther);
Position CampFloor(Player* bot, Position const& spot);
void StopPinningCast(Player* bot, bool atOnce);
std::optional<bool> WaitFor(Player* bot, Position const& to, TwinEssenceReason reason, TwinColour swap,
                            TwinWaitBudget& budget);

template <class Walker>
bool GoTo(Walker& walker, Player* bot, Position const& to, TwinStep const& step)
{
    ReleaseWalk(bot, to, step.dropOther);
    return walker.MoveTo(TRIAL_OF_THE_CRUSADER_MAP_ID, to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(), false,
                         false, false, step.exact, step.priority, true, step.backwards) ||
           bot->isMoving();
}
}

#endif
