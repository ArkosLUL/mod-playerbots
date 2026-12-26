/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NorthrendBeastsWalk.h"

namespace ToCNorthrendBeasts
{
LastMovement& Booked(Player* bot)
{
    AiObjectContext* context = AiOf(bot)->GetAiObjectContext();
    return AI_VALUE(LastMovement&, "last movement");
}

bool BookedOn(Player* bot, Position const& spot)
{
    WorldLocation const& booked = Booked(bot).lastMoveShort;
    return std::fabs(booked.GetPositionX() - spot.GetPositionX()) <= WALK_SPOT_TOLERANCE &&
           std::fabs(booked.GetPositionY() - spot.GetPositionY()) <= WALK_SPOT_TOLERANCE;
}

void DropForeignBooking(Player* bot, Position const& own)
{
    LastMovement& last = Booked(bot);
    if (last.msTime && last.priority <= MovementPriority::MOVEMENT_COMBAT && !BookedOn(bot, own))
        last.clear();
}

bool Travelling(Player* bot, uint32 issuedMs) { return bot->isMoving() || MsSince(issuedMs) < WALK_STALL_MS; }

MoveOutcome RunTo(RaidWalkAction& walk, Player* bot, Position const& spot, MovementPriority priority)
{
    return walk.TryMoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false,
                          false, true, priority, true);
}

void InterruptCast(Player* bot)
{
    if (bot->IsMovementPreventedByCasting())
        bot->InterruptNonMeleeSpells(true);
}
}
