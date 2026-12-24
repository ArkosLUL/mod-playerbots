/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCACTIONS_BLOODQUEEN_H
#define PLAYERBOTS_ICCACTIONS_BLOODQUEEN_H

#include <string>

#include "Action.h"
#include "BloodQueenTanks.h"
#include "BloodQueenTargets.h"
#include "ICCRaidWideActions.h"
#include "MovementActions.h"
#include "Position.h"
#include "RaidAntiFear.h"
#include "RaidDirectTargeting.h"
#include "RaidRedirectThreat.h"

class IccBqlWalkAction : public MovementAction
{
public:
    IccBqlWalkAction(PlayerbotAI* botAI, std::string const name) : MovementAction(botAI, name) {}

protected:
    Position const* WalkInFlight();
    bool WalkTo(Position const& spot, MovementPriority priority, bool interrupt = false);
    void DropWalk()
    {
        walking = false;
        detouring = false;
    }
    bool WalkLeg(Position const& leg, Position const& goal, MovementPriority priority);
    bool StopWalk();
    Position NextLeg(Position const& goal, bool* blocked = nullptr);

private:
    bool BookedOnWalkSpot();

    Position walkSpot;
    uint32 walkIssuedMs = 0;
    bool walking = false;
    Position detour;
    bool detouring = false;
    uint32 legMs = 0;
};

class IccBqlDodgeAction : public IccBqlWalkAction
{
public:
    static constexpr char const* Name = "icc bql dodge";

    IccBqlDodgeAction(PlayerbotAI* botAI) : IccBqlWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlBiteAction : public IccBqlWalkAction
{
public:
    static constexpr char const* Name = "icc bql vampiric bite";

    IccBqlBiteAction(PlayerbotAI* botAI) : IccBqlWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlBiteMeetAction : public IccBqlWalkAction
{
public:
    static constexpr char const* Name = "icc bql bite meet";

    IccBqlBiteMeetAction(PlayerbotAI* botAI) : IccBqlWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlShadowsAction : public IccBqlWalkAction
{
public:
    static constexpr char const* Name = "icc bql swarming shadows";

    IccBqlShadowsAction(PlayerbotAI* botAI) : IccBqlWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlPactAction : public IccBqlWalkAction
{
public:
    static constexpr char const* Name = "icc bql pact of darkfallen";

    IccBqlPactAction(PlayerbotAI* botAI) : IccBqlWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlCastWhirlDefensiveAction : public Action
{
public:
    static constexpr char const* Name = "icc bql cast whirl defensive";

    IccBqlCastWhirlDefensiveAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlCastWhirlCoverAction : public Action
{
public:
    static constexpr char const* Name = "icc bql cast whirl cover";

    IccBqlCastWhirlCoverAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlCastPactCoverAction : public Action
{
public:
    static constexpr char const* Name = "icc bql cast pact cover";

    IccBqlCastPactCoverAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlCastTankDefensiveAction : public Action
{
public:
    static constexpr char const* Name = "icc bql cast tank defensive";

    IccBqlCastTankDefensiveAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlAntiFearAction : public RaidAntiFearAction
{
public:
    static constexpr char const* Name = "icc bql anti fear";

    IccBqlAntiFearAction(PlayerbotAI* botAI) : RaidAntiFearAction(botAI, Name) {}
    bool Execute(Event event) override;
    bool isUseful() override;

protected:
    bool FearWindowActive() override;
};

class IccBqlCarrierFearGuardAction : public Action
{
public:
    static constexpr char const* Name = "icc bql carrier fear guard";

    IccBqlCarrierFearGuardAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlKeeperWardAction : public IccBqlWalkAction
{
public:
    static constexpr char const* Name = "icc bql keeper ward";

    IccBqlKeeperWardAction(PlayerbotAI* botAI) : IccBqlWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlTremorAction : public Action
{
public:
    static constexpr char const* Name = "icc bql tremor totem";

    IccBqlTremorAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlMassDispelAction : public Action
{
public:
    static constexpr char const* Name = "icc bql mass dispel";

    IccBqlMassDispelAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlFrenzyCcAction : public Action
{
public:
    static constexpr char const* Name = "icc bql frenzy cc";

    IccBqlFrenzyCcAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlTankStanceAction : public Action
{
public:
    static constexpr char const* Name = "icc bql tank stance";

    IccBqlTankStanceAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlInnervateAction : public Action
{
public:
    static constexpr char const* Name = "icc bql innervate";

    IccBqlInnervateAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
    std::vector<NextAction> getPrerequisites() override;
};

class IccBqlHealSpreadAction : public Action
{
public:
    static constexpr char const* Name = "icc bql heal spread";

    IccBqlHealSpreadAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlMirrorHealAction : public Action
{
public:
    static constexpr char const* Name = "icc bql mirror heal";

    IccBqlMirrorHealAction(PlayerbotAI* botAI, char const* name = Name, bool urgent = false)
        : Action(botAI, name), urgent(urgent)
    {
    }
    bool Execute(Event event) override;

private:
    bool const urgent;
};

class IccBqlMirrorHealUrgentAction : public IccBqlMirrorHealAction
{
public:
    static constexpr char const* Name = "icc bql mirror heal urgent";

    IccBqlMirrorHealUrgentAction(PlayerbotAI* botAI) : IccBqlMirrorHealAction(botAI, Name, true) {}
};

class IccBqlRedirectAction : public RaidRedirectThreatAction
{
public:
    static constexpr char const* Name = "icc bql redirect";

    IccBqlRedirectAction(PlayerbotAI* botAI) : RaidRedirectThreatAction(botAI, Name) {}

protected:
    Player* GetRedirectTank() override { return IccBloodQueen::GetBqlRedirectTank(botAI); }
    Unit* GetThreatDumpTarget() override { return nullptr; }
};

class IccBqlTauntAction : public RaidDirectAttackAction
{
public:
    static constexpr char const* Name = "icc bql taunt";

    IccBqlTauntAction(PlayerbotAI* botAI) : RaidDirectAttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlBrakeStopAction : public Action
{
public:
    static constexpr char const* Name = "icc bql brake stop";

    IccBqlBrakeStopAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccBqlTargetAction : public IccDirectAttackAction
{
public:
    static constexpr char const* Name = "icc bql target";

    IccBqlTargetAction(PlayerbotAI* botAI) : IccDirectAttackAction(botAI, Name, &IccBloodQueen::GetBqlTarget) {}
};

class IccBqlStandAction : public IccBqlWalkAction
{
public:
    static constexpr char const* Name = "icc bql stand";

    IccBqlStandAction(PlayerbotAI* botAI) : IccBqlWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

#endif
