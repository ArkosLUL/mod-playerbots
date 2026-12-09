/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCACTIONS_MARROWGAR_H
#define PLAYERBOTS_ICCACTIONS_MARROWGAR_H

#include <string>
#include <vector>

#include "Action.h"
#include "ICCRaidWideActions.h"
#include "MarrowgarTargets.h"
#include "MovementActions.h"
#include "Position.h"

class IccLmAttackTargetAction : public IccDirectAttackAction
{
public:
    static constexpr char const* Name = "icc lm attack target";

    IccLmAttackTargetAction(PlayerbotAI* botAI) : IccDirectAttackAction(botAI, Name, &IccMarrowgar::GetLmTarget) {}
};

class IccLmBrakeStopAction : public Action
{
public:
    static constexpr char const* Name = "icc lm brake stop";

    IccLmBrakeStopAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLmWalkAction : public MovementAction
{
public:
    IccLmWalkAction(PlayerbotAI* botAI, std::string const name) : MovementAction(botAI, name) {}

protected:
    Position const* WalkInFlight();
    bool WalkTo(Position const& spot, MovementPriority priority);
    void DropWalk() { walking = false; }

private:
    bool BookedOnWalkSpot();

    Position walkSpot;
    uint32 walkIssuedMs = 0;
    bool walking = false;
};

class IccLmMoveToStandAction : public IccLmWalkAction
{
public:
    static constexpr char const* Name = "icc lm move to stand";

    IccLmMoveToStandAction(PlayerbotAI* botAI) : IccLmWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLmDodgeColdflameAction : public IccLmWalkAction
{
public:
    static constexpr char const* Name = "icc lm dodge coldflame";

    IccLmDodgeColdflameAction(PlayerbotAI* botAI) : IccLmWalkAction(botAI, Name) {}
    bool Execute(Event event) override;

private:
    bool TankWalkClear(std::vector<Position> const& circles);
};

class IccLmTankStanceAction : public Action
{
public:
    static constexpr char const* Name = "icc lm tank stance";

    IccLmTankStanceAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLmCastTankDefensiveAction : public Action
{
public:
    static constexpr char const* Name = "icc lm cast tank defensive";

    IccLmCastTankDefensiveAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLmCastStormCoverAction : public Action
{
public:
    static constexpr char const* Name = "icc lm cast storm cover";

    IccLmCastStormCoverAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLmCastStormDefensiveAction : public Action
{
public:
    static constexpr char const* Name = "icc lm cast storm defensive";

    IccLmCastStormDefensiveAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLmCastStormWrathAction : public Action
{
public:
    static constexpr char const* Name = "icc lm cast storm wrath";

    IccLmCastStormWrathAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLmDeterrenceAction : public Action
{
public:
    static constexpr char const* Name = "icc lm anchor deterrence";

    IccLmDeterrenceAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

#endif
