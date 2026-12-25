/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDXT002WALK_H
#define PLAYERBOTS_ULDXT002WALK_H

#include "XT002Common.h"

namespace UldXT002
{
class XT002WalkAction : public MovementAction
{
public:
    using Walk = bool (*)(XT002WalkAction&, Player*);

    XT002WalkAction(PlayerbotAI* botAI, std::string const& name, Walk walk, bool onFreeLegs)
        : MovementAction(botAI, name), _walk(walk), _onFreeLegs(onFreeLegs) {}
    bool isPossible() override { return !_onFreeLegs || bot->CanFreeMove(); }
    bool Execute(Event /*event*/) override { return bot->GetInstanceId() && _walk(*this, bot); }

    bool WalkTo(Position const& stand);
    MoveOutcome TakeFirst(std::vector<Position> const& stands);
    bool Take(std::vector<Position> const& stands);

private:
    Walk _walk;
    bool _onFreeLegs;
};

inline RowAction Walk(XT002WalkAction::Walk walk, bool onFreeLegs = true)
{
    return MakeRow<XT002WalkAction>(walk, onFreeLegs);
}
}

#endif
