/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDRAZORSCALEACTIONS_H
#define PLAYERBOTS_ULDRAZORSCALEACTIONS_H

#include "AttackAction.h"
#include "MovementActions.h"
#include "RaidRows.h"

namespace UldRazorscale
{
class RazorscaleMove : public MovementAction
{
public:
    using Act = bool (*)(RazorscaleMove&, Player*);

    RazorscaleMove(PlayerbotAI* botAI, std::string const& name, Act act) : MovementAction(botAI, name), _act(act) {}
    bool Execute(Event /*event*/) override { return _act(*this, bot); }

    using MovementAction::MoveAway;
    using MovementAction::MoveTo;
    using MovementAction::SetNextMovementDelay;

private:
    Act _act;
};

class RazorscaleHold : public AttackAction
{
public:
    using Act = bool (*)(RazorscaleHold&, Player*);

    RazorscaleHold(PlayerbotAI* botAI, std::string const& name, Act act) : AttackAction(botAI, name), _act(act) {}
    bool Execute(Event /*event*/) override { return _act(*this, bot); }

    using MovementAction::MoveInside;
    using MovementAction::MoveNear;
    using MovementAction::MoveTo;
    using MovementAction::SetNextMovementDelay;

private:
    Act _act;
};

inline RaidRows::RowAction Move(RazorscaleMove::Act act) { return RaidRows::MakeRow<RazorscaleMove>(act); }
inline RaidRows::RowAction Hold(RazorscaleHold::Act act) { return RaidRows::MakeRow<RazorscaleHold>(act); }

void SetMoon(Player* bot, Unit* target);
void SetSkull(Player* bot, Unit* target);
}

#endif
