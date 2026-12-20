/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FrostGiantActions.h"

#include "FrostGiantPlague.h"
#include "LastMovementValue.h"
#include "Playerbots.h"

using namespace IccFrostGiant;

namespace
{
constexpr float RFG_REAIM = 2.0f;
}

bool IccRottingFrostGiantPlagueAction::Execute(Event /*event*/)
{
    if (RfgWalk const walk = RfgPairWalk(botAI))
    {
        LastMovement& last = AI_VALUE(LastMovement&, "last movement");
        if (walk.toSpot)
        {
            if (bot->GetExactDist2d(walk.spot) <= RFG_SPOT_ARRIVE)
                return false;

            if (bot->isMoving() && last.msTime &&
                walk.spot.GetExactDist2d(last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY()) <= RFG_SPOT_ARRIVE)
                return true;

            return MoveTo(bot->GetMapId(), walk.spot.GetPositionX(), walk.spot.GetPositionY(),
                          walk.spot.GetPositionZ(), false, false, false, false, MovementPriority::MOVEMENT_COMBAT);
        }

        Player* mate = walk.mate;
        if (bot->GetExactDist2d(mate) <= RFG_PAIR_DISTANCE + 1.0f)
            return false;

        if (bot->isMoving() && last.msTime &&
            mate->GetExactDist2d(last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY()) <= RFG_PAIR_DISTANCE + RFG_REAIM)
            return true;

        return MoveTo(mate, RFG_PAIR_DISTANCE - 1.0f, MovementPriority::MOVEMENT_COMBAT);
    }

    std::vector<EncounterHelpers::HazardCircle> const carriers = RfgCarrierHazards(botAI);
    if (carriers.empty())
        return false;

    Unit* target = AI_VALUE(Unit*, "current target");
    Position const spot = RfgDodgeSpot(bot, carriers, target);
    if (!spot.GetPositionX() && !spot.GetPositionY())
        return false;

    return MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                  false, MovementPriority::MOVEMENT_COMBAT);
}
