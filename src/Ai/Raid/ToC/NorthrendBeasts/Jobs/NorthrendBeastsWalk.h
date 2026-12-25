/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCNORTHRENDBEASTSWALK_H
#define PLAYERBOTS_TOCNORTHRENDBEASTSWALK_H

#include "LastMovementValue.h"
#include "NorthrendBeastsActions.h"
#include "NorthrendBeastsCommon.h"
#include "ToCSharedActions.h"

namespace ToCNorthrendBeasts
{
inline constexpr uint32 WALK_STALL_MS = 500;

class BeastsWalkAction : public NorthrendBeastsWalkAction
{
public:
    using Go = bool (*)(BeastsWalkAction&, Player*);

    BeastsWalkAction(PlayerbotAI* botAI, std::string const& name, Go go)
        : NorthrendBeastsWalkAction(botAI, name), _go(go) {}
    bool Execute(Event /*event*/) override { return _go(*this, bot); }

    using NorthrendBeastsWalkAction::WalkInFlight;
    using NorthrendBeastsWalkAction::WalkTo;
    bool Stop()
    {
        DropWalk();
        return false;
    }

private:
    Go _go;
};

class BeastsTankAction : public ToCMainTankHoldAction
{
public:
    using Hold = bool (*)(BeastsTankAction&, Player*);

    BeastsTankAction(PlayerbotAI* botAI, std::string const& name, Hold hold)
        : ToCMainTankHoldAction(botAI, name), _hold(hold) {}
    bool Execute(Event /*event*/) override { return _hold(*this, bot); }

    using AttackAction::Attack;
    using ToCMainTankHoldAction::DragBossToAnchor;
    using ToCMainTankHoldAction::MoveTo;

private:
    Hold _hold;
};

inline RowAction BeastsWalk(BeastsWalkAction::Go go) { return MakeRow<BeastsWalkAction>(go); }
inline RowAction BeastsTank(BeastsTankAction::Hold hold) { return MakeRow<BeastsTankAction>(hold); }

LastMovement& Booked(Player* bot);
bool BookedOn(Player* bot, Position const& spot);
void DropForeignBooking(Player* bot, Position const& own);
bool Travelling(Player* bot, uint32 issuedMs);
MoveOutcome RunTo(RaidWalkAction& walk, Player* bot, Position const& spot,
                  MovementPriority priority = MovementPriority::MOVEMENT_FORCED);
void InterruptCast(Player* bot);
}

#endif
