/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCACTIONS_SAURFANG_H
#define PLAYERBOTS_ICCACTIONS_SAURFANG_H

#include "Action.h"
#include "ICCRaidWideActions.h"
#include "MovementActions.h"
#include "Position.h"
#include "RaidDirectTargeting.h"
#include "RaidRedirectThreat.h"
#include "SaurfangControl.h"
#include "SaurfangTargets.h"

class IccDbsRuneSwapAction : public RaidDirectAttackAction
{
public:
    static constexpr char const* Name = "icc dbs rune swap";

    IccDbsRuneSwapAction(PlayerbotAI* botAI) : RaidDirectAttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccDbsRuneYieldAction : public Action
{
public:
    static constexpr char const* Name = "icc dbs rune yield";

    IccDbsRuneYieldAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccDbsBeastTauntAction : public RaidDirectAttackAction
{
public:
    static constexpr char const* Name = "icc dbs beast taunt";

    IccDbsBeastTauntAction(PlayerbotAI* botAI) : RaidDirectAttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccDbsBeastControlAction : public Action
{
public:
    static constexpr char const* Name = "icc dbs beast control";

    IccDbsBeastControlAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccDbsTricksAction : public RaidRedirectThreatAction
{
public:
    static constexpr char const* Name = "icc dbs tricks";

    IccDbsTricksAction(PlayerbotAI* botAI) : RaidRedirectThreatAction(botAI, Name) {}

protected:
    Player* GetRedirectTank() override { return IccSaurfang::GetDbsTricksTank(botAI); }
    Unit* GetThreatDumpTarget() override { return nullptr; }
};

class IccDbsShadowfuryAction : public Action
{
public:
    static constexpr char const* Name = "icc dbs shadowfury";

    IccDbsShadowfuryAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccDbsRaidCoverAction : public Action
{
public:
    static constexpr char const* Name = "icc dbs raid cover";

    IccDbsRaidCoverAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccDbsRighteousFuryAction : public Action
{
public:
    static constexpr char const* Name = "icc dbs righteous fury";

    IccDbsRighteousFuryAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccDbsMarkHealAction : public Action
{
public:
    static constexpr char const* Name = "icc dbs mark heal";

    IccDbsMarkHealAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccDbsProtectAction : public Action
{
public:
    static constexpr char const* Name = "icc dbs protect";

    IccDbsProtectAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccDbsCastTankDefensiveAction : public Action
{
public:
    static constexpr char const* Name = "icc dbs cast tank defensive";

    IccDbsCastTankDefensiveAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccDbsCastMarkDefensiveAction : public Action
{
public:
    static constexpr char const* Name = "icc dbs cast mark defensive";

    IccDbsCastMarkDefensiveAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccDbsTargetAction : public IccDirectAttackAction
{
public:
    static constexpr char const* Name = "icc dbs target";

    IccDbsTargetAction(PlayerbotAI* botAI) : IccDirectAttackAction(botAI, Name, &IccSaurfang::GetDbsTarget) {}
    bool Execute(Event event) override;
};

class IccDbsKiteEscapeAction : public Action
{
public:
    static constexpr char const* Name = "icc dbs kite escape";

    IccDbsKiteEscapeAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccDbsTyphoonAction : public Action
{
public:
    static constexpr char const* Name = "icc dbs typhoon";

    IccDbsTyphoonAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccDbsFrostTrapAction : public Action
{
public:
    static constexpr char const* Name = "icc dbs frost trap";

    IccDbsFrostTrapAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccDbsOpeningArmyAction : public Action
{
public:
    static constexpr char const* Name = "icc dbs opening army";

    IccDbsOpeningArmyAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccDbsDemonicCircleAction : public Action
{
public:
    static constexpr char const* Name = "icc dbs demonic circle";

    IccDbsDemonicCircleAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccDbsStandAction : public MovementAction
{
public:
    static constexpr char const* Name = "icc dbs stand";

    IccDbsStandAction(PlayerbotAI* botAI) : MovementAction(botAI, Name) {}
    bool Execute(Event event) override;

private:
    bool BookedOn(Position const& spot);

    Position walkSpot;
    uint32 walkIssuedMs = 0;
    bool walking = false;
};

#endif
