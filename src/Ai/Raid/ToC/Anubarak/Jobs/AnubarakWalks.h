/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCANUBARAKWALKS_H
#define PLAYERBOTS_TOCANUBARAKWALKS_H

#include <functional>
#include <string>
#include <utility>

#include "AnubarakCommon.h"
#include "AttackAction.h"
#include "LastMovementValue.h"

namespace ToCAnubarak
{
using RaidRows::RaidWalkAction;

class AnubarakHoldAction : public AttackAction
{
public:
    using Act = std::function<bool(AnubarakHoldAction&, Player*)>;

    AnubarakHoldAction(PlayerbotAI* botAI, std::string const& name, Act act)
        : AttackAction(botAI, name), _act(std::move(act)) {}
    bool Execute(Event /*event*/) override { return _act(*this, bot); }

    using AttackAction::Attack;
    using MovementAction::MoveTo;

private:
    Act _act;
};

RaidRows::RowAction Hold(AnubarakHoldAction::Act act);

LastMovement& BookedWalk(Player* bot);
bool BookedOn(LastMovement const& last, Position const& spot);
void DropForeignBooking(Player* bot, Position const& own);
void ReleaseStalledWalk(Player* bot);
void BreakCastPinningTheFeet(Player* bot);
bool WalkInFlight(Player* bot, Position const& spot);
bool WalkBookedNear(Player* bot, Position const& spot);
void StopWalkTo(Player* bot, Position const& walk, Position const& spot);

template <class Legs>
bool Go(Legs& legs, Player* bot, Position const& to, MovementPriority priority = MovementPriority::MOVEMENT_COMBAT,
        bool backwards = false)
{
    return legs.MoveTo(bot->GetMapId(), to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(), false, false, false,
                       false, priority, true, backwards);
}

template <class Legs>
bool GoUnlessUnderWay(Legs& legs, Player* bot, Position const& to)
{
    return WalkInFlight(bot, to) || Go(legs, bot, to);
}

template <class Legs>
bool GoReaiming(Legs& legs, Player* bot, Position const& to)
{
    if (WalkBookedNear(bot, to))
        return true;

    BreakCastPinningTheFeet(bot);
    return Go(legs, bot, to);
}

template <class Legs>
bool ForceGo(Legs& legs, Player* bot, Position const& to, bool alreadyThere)
{
    LastMovement& last = BookedWalk(bot);
    MovementPriority const held = last.priority;
    bool const lowered = held == MovementPriority::MOVEMENT_FORCED && !alreadyThere;
    if (lowered)
        last.priority = MovementPriority::MOVEMENT_COMBAT;

    bool const issued = Go(legs, bot, to, MovementPriority::MOVEMENT_FORCED);
    if (!issued && lowered)
        last.priority = held;

    return issued;
}
}

#endif
