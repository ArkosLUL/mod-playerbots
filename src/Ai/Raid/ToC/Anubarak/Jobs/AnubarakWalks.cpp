/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakWalks.h"

#include <cmath>

#include "Playerbots.h"
#include "Timer.h"

namespace ToCAnubarak
{
namespace
{
constexpr uint32 ANUBARAK_STALL_MS = 500;
constexpr float ANUBARAK_BOOKED_TOLERANCE = 0.5f;
}

RaidRows::RowAction Hold(AnubarakHoldAction::Act act) { return RaidRows::MakeRow<AnubarakHoldAction>(act); }

LastMovement& BookedWalk(Player* bot)
{
    return AiOf(bot)->GetAiObjectContext()->GetValue<LastMovement&>("last movement")->Get();
}

bool BookedOn(LastMovement const& last, Position const& spot)
{
    return last.msTime &&
           std::fabs(last.lastMoveShort.GetPositionX() - spot.GetPositionX()) <= ANUBARAK_BOOKED_TOLERANCE &&
           std::fabs(last.lastMoveShort.GetPositionY() - spot.GetPositionY()) <= ANUBARAK_BOOKED_TOLERANCE;
}

void DropForeignBooking(Player* bot, Position const& own)
{
    LastMovement& last = BookedWalk(bot);
    if (last.msTime && last.priority <= MovementPriority::MOVEMENT_COMBAT && !BookedOn(last, own))
        last.clear();
}

void ReleaseStalledWalk(Player* bot)
{
    LastMovement& last = BookedWalk(bot);
    if (!bot->isMoving() && last.msTime && getMSTimeDiff(last.msTime, getMSTime()) > ANUBARAK_STALL_MS)
        last.clear();
}

void BreakCastPinningTheFeet(Player* bot)
{
    if (bot->IsMovementPreventedByCasting())
        bot->InterruptNonMeleeSpells(true);
}

bool WalkInFlight(Player* bot, Position const& spot)
{
    ReleaseStalledWalk(bot);
    return bot->isMoving() && BookedOn(BookedWalk(bot), spot);
}

bool WalkBookedNear(Player* bot, Position const& spot)
{
    ReleaseStalledWalk(bot);
    LastMovement const& last = BookedWalk(bot);
    return bot->isMoving() && last.msTime && Dist2d(spot, last.lastMoveShort) <= ANUBARAK_LEAD_REAIM;
}

void StopWalkTo(Player* bot, Position const& walk, Position const& spot)
{
    if (!WalkInFlight(bot, walk) && !WalkInFlight(bot, spot))
        return;

    bot->StopMoving();
    BookedWalk(bot).clear();
}
}
