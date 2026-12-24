/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONACTIONS_H
#define PLAYERBOTS_RSHALIONACTIONS_H

#include <string>

#include "Action.h"
#include "LastMovementValue.h"
#include "MovementActions.h"
#include "Position.h"
#include "RaidDirectTargeting.h"

class RsHalionWalkAction : public MovementAction
{
public:
    RsHalionWalkAction(PlayerbotAI* botAI, std::string const name) : MovementAction(botAI, name) {}

protected:
    bool WalkFor(bool (*getter)(PlayerbotAI*, Position&), MovementPriority priority, bool interrupt);

private:
    bool Booked(Position const& spot);
    bool WalkTo(Position const& spot, MovementPriority priority, bool interrupt);

    Position walkSpot;
    uint32 walkIssuedMs = 0;
    bool walking = false;
};

class RsHalionPortalAction : public RsHalionWalkAction
{
public:
    static constexpr char const* Name = "rs halion portal";

    RsHalionPortalAction(PlayerbotAI* botAI) : RsHalionWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionTargetAction : public RaidDirectAttackAction
{
public:
    static constexpr char const* Name = "rs halion target";

    RsHalionTargetAction(PlayerbotAI* botAI) : RaidDirectAttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionRealmHealAction : public Action
{
public:
    static constexpr char const* Name = "rs halion realm heal";

    RsHalionRealmHealAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

#endif
