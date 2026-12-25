/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDHODIRWALK_H
#define PLAYERBOTS_ULDHODIRWALK_H

#include "HodirCommon.h"
#include "HodirState.h"

namespace UldHodir
{
class HodirWalkAction : public MovementAction
{
public:
    using Walk = bool (*)(HodirWalkAction&, Player*);

    HodirWalkAction(PlayerbotAI* botAI, std::string const& name, Walk walk) : MovementAction(botAI, name), _walk(walk) {}
    bool Execute(Event /*event*/) override { return bot->GetInstanceId() && _walk(*this, bot); }

    using MovementAction::JumpTo;
    using MovementAction::MoveInside;
    bool WalkTo(Position const& dest, MovementPriority priority = MovementPriority::MOVEMENT_COMBAT);
    void BreakPinningCast();
    void ReleaseStalledWalk();
    void ReleaseWalkElsewhere(Position const& dest);

private:
    Walk _walk;
};

inline RowAction Walk(HodirWalkAction::Walk walk) { return MakeRow<HodirWalkAction>(walk); }

HodirLeg LegTo(Player* bot, Position const& dest);
bool KeepsLeg(Player* bot, HodirLeg& leg);
}

#endif
