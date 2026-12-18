/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCACTIONS_VALITHRIA_H
#define PLAYERBOTS_ICCACTIONS_VALITHRIA_H

#include <string>
#include <vector>

#include "Action.h"
#include "ICCRaidWideActions.h"
#include "ValithriaTargets.h"
#include "MovementActions.h"
#include "Position.h"
#include "RaidDirectTargeting.h"

class Creature;

class IccVdWalkAction : public MovementAction
{
public:
    IccVdWalkAction(PlayerbotAI* botAI, std::string const name) : MovementAction(botAI, name) {}

protected:
    Position const* WalkInFlight();
    bool WalkTo(Position const& spot, MovementPriority priority, bool interrupt = false);
    void DropWalk() { walking = false; }

private:
    bool BookedOnWalkSpot();

    Position walkSpot;
    uint32 walkIssuedMs = 0;
    bool walking = false;
};

class IccValithriaDodgeAction : public IccVdWalkAction
{
public:
    static constexpr char const* Name = "icc valithria dodge";

    IccValithriaDodgeAction(PlayerbotAI* botAI) : IccVdWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaKiteAction : public IccVdWalkAction
{
public:
    static constexpr char const* Name = "icc valithria kite";

    IccValithriaKiteAction(PlayerbotAI* botAI) : IccVdWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaDreamAction : public MovementAction
{
public:
    static constexpr char const* Name = "icc valithria dream";

    IccValithriaDreamAction(PlayerbotAI* botAI) : MovementAction(botAI, Name) {}
    bool Execute(Event event) override;

private:
    bool FlyTo(Position const& dest);
    bool Land();

    Position flightGoal;
    bool flying = false;
};

class IccValithriaPortalAction : public IccVdWalkAction
{
public:
    static constexpr char const* Name = "icc valithria portal";

    IccValithriaPortalAction(PlayerbotAI* botAI) : IccVdWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaTauntAction : public RaidDirectAttackAction
{
public:
    static constexpr char const* Name = "icc valithria taunt";

    IccValithriaTauntAction(PlayerbotAI* botAI) : RaidDirectAttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaSnareAction : public Action
{
public:
    static constexpr char const* Name = "icc valithria snare";

    IccValithriaSnareAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaVoidAction : public IccVdWalkAction
{
public:
    static constexpr char const* Name = "icc valithria void";

    IccValithriaVoidAction(PlayerbotAI* botAI) : IccVdWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaTargetAction : public IccDirectAttackAction
{
public:
    static constexpr char const* Name = "icc valithria target";

    IccValithriaTargetAction(PlayerbotAI* botAI) : IccDirectAttackAction(botAI, Name, &IccValithria::GetVdTarget) {}
    bool Execute(Event event) override;

private:
    void EndSightWalk();

    Position sightWalkSpot;
    bool sightWalking = false;
};

class IccValithriaInterruptAction : public Action
{
public:
    static constexpr char const* Name = "icc valithria interrupt";

    IccValithriaInterruptAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaBurstKickAction : public Action
{
public:
    static constexpr char const* Name = "icc valithria burst kick";

    IccValithriaBurstKickAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaFreedomAction : public Action
{
public:
    static constexpr char const* Name = "icc valithria freedom";

    IccValithriaFreedomAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaCastTankDefensiveAction : public Action
{
public:
    static constexpr char const* Name = "icc valithria cast tank defensive";

    IccValithriaCastTankDefensiveAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaLustAction : public Action
{
public:
    static constexpr char const* Name = "icc valithria lust";

    IccValithriaLustAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaGuardianSpiritAction : public Action
{
public:
    static constexpr char const* Name = "icc valithria guardian spirit";

    IccValithriaGuardianSpiritAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaBeaconAction : public Action
{
public:
    static constexpr char const* Name = "icc valithria beacon";

    IccValithriaBeaconAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaDistractAction : public Action
{
public:
    static constexpr char const* Name = "icc valithria distract";

    IccValithriaDistractAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaAmplifyAction : public Action
{
public:
    static constexpr char const* Name = "icc valithria amplify";

    IccValithriaAmplifyAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaDreamAuraAction : public Action
{
public:
    static constexpr char const* Name = "icc valithria dream aura";

    IccValithriaDreamAuraAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaDreamMasteryAction : public Action
{
public:
    static constexpr char const* Name = "icc valithria dream mastery";

    IccValithriaDreamMasteryAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaNovaAction : public IccVdWalkAction
{
public:
    static constexpr char const* Name = "icc valithria nova";

    IccValithriaNovaAction(PlayerbotAI* botAI) : IccVdWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaTrapAction : public IccVdWalkAction
{
public:
    static constexpr char const* Name = "icc valithria trap";

    IccValithriaTrapAction(PlayerbotAI* botAI) : IccVdWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaKiteSlowAction : public Action
{
public:
    static constexpr char const* Name = "icc valithria kite slow";

    IccValithriaKiteSlowAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaPetAction : public Action
{
public:
    static constexpr char const* Name = "icc valithria pet";

    IccValithriaPetAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaTankStandAction : public IccVdWalkAction
{
public:
    static constexpr char const* Name = "icc valithria tank stand";

    IccValithriaTankStandAction(PlayerbotAI* botAI) : IccVdWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaRaidStandAction : public IccVdWalkAction
{
public:
    static constexpr char const* Name = "icc valithria raid stand";

    IccValithriaRaidStandAction(PlayerbotAI* botAI) : IccVdWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaRangedStandAction : public IccVdWalkAction
{
public:
    static constexpr char const* Name = "icc valithria ranged stand";

    IccValithriaRangedStandAction(PlayerbotAI* botAI) : IccVdWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccValithriaInnervateAction : public Action
{
public:
    static constexpr char const* Name = "icc valithria innervate";

    IccValithriaInnervateAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
    std::vector<NextAction> getPrerequisites() override;
};

class IccValithriaHealAction : public MovementAction
{
public:
    static constexpr char const* Name = "icc valithria heal";

    IccValithriaHealAction(PlayerbotAI* botAI) : MovementAction(botAI, Name) {}
    bool Execute(Event event) override;

private:
    bool CastHeal(Creature* valithria);
};

class IccValithriaDreamHealAction : public Action
{
public:
    static constexpr char const* Name = "icc valithria dream heal";

    IccValithriaDreamHealAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;

private:
    uint32 stoppedMs = 0;
};

#endif
