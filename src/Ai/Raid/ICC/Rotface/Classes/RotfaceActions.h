/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCACTIONS_ROTFACE_H
#define PLAYERBOTS_ICCACTIONS_ROTFACE_H

#include <string>

#include "Action.h"
#include "ICCRaidWideActions.h"
#include "MovementActions.h"
#include "Position.h"
#include "RaidDirectTargeting.h"
#include "RotfaceTargets.h"

class IccRotfaceWalkAction : public MovementAction
{
public:
    IccRotfaceWalkAction(PlayerbotAI* botAI, std::string const name) : MovementAction(botAI, name) {}

protected:
    Position const* WalkInFlight();
    bool WalkTo(Position const& spot, MovementPriority priority, bool supersede = false);
    void DropWalk() { walking = false; }
    void StopWalk();

private:
    bool BookedOnWalkSpot();

    Position walkSpot;
    uint32 walkIssuedMs = 0;
    bool walking = false;
};

class IccRotfaceDodgeAction : public IccRotfaceWalkAction
{
public:
    static constexpr char const* Name = "icc rotface dodge";

    IccRotfaceDodgeAction(PlayerbotAI* botAI) : IccRotfaceWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccRotfaceLustAction : public Action
{
public:
    static constexpr char const* Name = "icc rotface lust";

    IccRotfaceLustAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccRotfaceSacrificeAction : public Action
{
public:
    static constexpr char const* Name = "icc rotface sacrifice";

    IccRotfaceSacrificeAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccRotfaceShieldAction : public Action
{
public:
    static constexpr char const* Name = "icc rotface shield";

    IccRotfaceShieldAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccRotfaceFreedomAction : public Action
{
public:
    static constexpr char const* Name = "icc rotface freedom";

    IccRotfaceFreedomAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccRotfaceTotemAction : public Action
{
public:
    static constexpr char const* Name = "icc rotface totem";

    IccRotfaceTotemAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccRotfaceCastTankDefensiveAction : public Action
{
public:
    static constexpr char const* Name = "icc rotface cast tank defensive";

    IccRotfaceCastTankDefensiveAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccRotfaceCastInfectedDefensiveAction : public Action
{
public:
    static constexpr char const* Name = "icc rotface cast infected defensive";

    IccRotfaceCastInfectedDefensiveAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccRotfaceDispelAction : public Action
{
public:
    static constexpr char const* Name = "icc rotface dispel";

    IccRotfaceDispelAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccRotfaceOozeTauntAction : public RaidDirectAttackAction
{
public:
    static constexpr char const* Name = "icc rotface ooze taunt";

    IccRotfaceOozeTauntAction(PlayerbotAI* botAI) : RaidDirectAttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccRotfaceKiteAction : public IccRotfaceWalkAction
{
public:
    static constexpr char const* Name = "icc rotface kite";

    IccRotfaceKiteAction(PlayerbotAI* botAI) : IccRotfaceWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccRotfaceCarrierAction : public IccRotfaceWalkAction
{
public:
    static constexpr char const* Name = "icc rotface carrier";

    IccRotfaceCarrierAction(PlayerbotAI* botAI) : IccRotfaceWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccRotfaceCureWalkAction : public IccRotfaceWalkAction
{
public:
    static constexpr char const* Name = "icc rotface cure walk";

    IccRotfaceCureWalkAction(PlayerbotAI* botAI) : IccRotfaceWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccRotfaceFreerWalkAction : public IccRotfaceWalkAction
{
public:
    static constexpr char const* Name = "icc rotface freer walk";

    IccRotfaceFreerWalkAction(PlayerbotAI* botAI) : IccRotfaceWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccRotfaceTargetAction : public IccDirectAttackAction
{
public:
    static constexpr char const* Name = "icc rotface target";

    IccRotfaceTargetAction(PlayerbotAI* botAI) : IccDirectAttackAction(botAI, Name, &IccRotface::GetRfTarget) {}
    bool Execute(Event event) override;
};

class IccRotfaceStandAction : public IccRotfaceWalkAction
{
public:
    static constexpr char const* Name = "icc rotface stand";

    IccRotfaceStandAction(PlayerbotAI* botAI) : IccRotfaceWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

#endif
