/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "XT002Walk.h"

#include <ranges>

namespace UldXT002
{
bool XT002WalkAction::WalkTo(Position const& stand)
{
    return MoveTo(bot->GetMapId(), stand.GetPositionX(), stand.GetPositionY(), stand.GetPositionZ(), false, false,
                  false, false, MovementPriority::MOVEMENT_COMBAT, true);
}

MoveOutcome XT002WalkAction::TakeFirst(std::vector<Position> const& stands)
{
    for (Position const& stand : stands | std::views::take(ULDUAR_XT002_MOVE_CANDIDATE_ATTEMPTS))
    {
        MoveOutcome const outcome =
            TryMoveTo(bot->GetMapId(), stand.GetPositionX(), stand.GetPositionY(), stand.GetPositionZ(), false, false,
                      true, false, MovementPriority::MOVEMENT_COMBAT, true);
        if (outcome != MoveOutcome::NoPath)
            return outcome;
    }

    return MoveOutcome::NoPath;
}

bool XT002WalkAction::Take(std::vector<Position> const& stands)
{
    MoveOutcome const outcome = TakeFirst(stands);
    return outcome != MoveOutcome::NoPath && outcome != MoveOutcome::NotAllowed;
}
}
