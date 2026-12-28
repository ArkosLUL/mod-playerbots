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
#include "RaidRedirectThreat.h"

class RsHalionWalkAction : public MovementAction
{
public:
    RsHalionWalkAction(PlayerbotAI* botAI, std::string const name) : MovementAction(botAI, name) {}

protected:
    bool WalkFor(bool (*getter)(PlayerbotAI*, Position&), MovementPriority priority, bool interrupt,
                 bool busyWhileWalking = false);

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

class RsHalionEscapeAction : public RsHalionWalkAction
{
public:
    static constexpr char const* Name = "rs halion escape";

    RsHalionEscapeAction(PlayerbotAI* botAI) : RsHalionWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionLureAction : public RsHalionWalkAction
{
public:
    static constexpr char const* Name = "rs halion lure";

    RsHalionLureAction(PlayerbotAI* botAI) : RsHalionWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionCarryAction : public RsHalionWalkAction
{
public:
    static constexpr char const* Name = "rs halion carry";

    RsHalionCarryAction(PlayerbotAI* botAI) : RsHalionWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionCrossAction : public RsHalionWalkAction
{
public:
    static constexpr char const* Name = "rs halion cross";

    RsHalionCrossAction(PlayerbotAI* botAI) : RsHalionWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionBeamAction : public RsHalionWalkAction
{
public:
    static constexpr char const* Name = "rs halion beam";

    RsHalionBeamAction(PlayerbotAI* botAI) : RsHalionWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionHaltAction : public MovementAction
{
public:
    static constexpr char const* Name = "rs halion halt";

    RsHalionHaltAction(PlayerbotAI* botAI) : MovementAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionStandAction : public RsHalionWalkAction
{
public:
    static constexpr char const* Name = "rs halion stand";

    RsHalionStandAction(PlayerbotAI* botAI) : RsHalionWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionTargetAction : public RaidDirectAttackAction
{
public:
    static constexpr char const* Name = "rs halion target";

    RsHalionTargetAction(PlayerbotAI* botAI) : RaidDirectAttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionTauntAction : public RaidDirectAttackAction
{
public:
    static constexpr char const* Name = "rs halion taunt";

    RsHalionTauntAction(PlayerbotAI* botAI) : RaidDirectAttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionGripAction : public Action
{
public:
    static constexpr char const* Name = "rs halion grip";

    RsHalionGripAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionRedirectAction : public RaidRedirectThreatAction
{
public:
    static constexpr char const* Name = "rs halion redirect";

    RsHalionRedirectAction(PlayerbotAI* botAI) : RaidRedirectThreatAction(botAI, Name) {}

protected:
    Player* GetRedirectTank() override;
    Unit* GetThreatDumpTarget() override;
};

class RsHalionPullAction : public Action
{
public:
    static constexpr char const* Name = "rs halion pull";

    RsHalionPullAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionDispelAction : public Action
{
public:
    static constexpr char const* Name = "rs halion dispel";

    RsHalionDispelAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionLustAction : public Action
{
public:
    static constexpr char const* Name = "rs halion lust";

    RsHalionLustAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionTankDefensiveAction : public Action
{
public:
    static constexpr char const* Name = "rs halion tank defensive";

    RsHalionTankDefensiveAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionExternalAction : public Action
{
public:
    static constexpr char const* Name = "rs halion external";

    RsHalionExternalAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionPreHealAction : public Action
{
public:
    static constexpr char const* Name = "rs halion pre heal";

    RsHalionPreHealAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionRaidCoverAction : public Action
{
public:
    static constexpr char const* Name = "rs halion raid cover";

    RsHalionRaidCoverAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionFreedomAction : public Action
{
public:
    static constexpr char const* Name = "rs halion freedom";

    RsHalionFreedomAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionShiftAction : public Action
{
public:
    static constexpr char const* Name = "rs halion shift";

    RsHalionShiftAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionAuraAction : public Action
{
public:
    static constexpr char const* Name = "rs halion aura";

    RsHalionAuraAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionHoldAction : public Action
{
public:
    static constexpr char const* Name = "rs halion hold";

    RsHalionHoldAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionSpikeHealAction : public Action
{
public:
    static constexpr char const* Name = "rs halion spike heal";

    RsHalionSpikeHealAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionSelfHealAction : public Action
{
public:
    static constexpr char const* Name = "rs halion self heal";

    RsHalionSelfHealAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionTankBuffAction : public Action
{
public:
    static constexpr char const* Name = "rs halion tank buff";

    RsHalionTankBuffAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionDecayAction : public Action
{
public:
    static constexpr char const* Name = "rs halion decay";

    RsHalionDecayAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionExposeAction : public Action
{
public:
    static constexpr char const* Name = "rs halion expose";

    RsHalionExposeAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionCurseAction : public Action
{
public:
    static constexpr char const* Name = "rs halion curse";

    RsHalionCurseAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionHealAheadAction : public Action
{
public:
    static constexpr char const* Name = "rs halion heal ahead";

    RsHalionHealAheadAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionGroupHealAction : public Action
{
public:
    static constexpr char const* Name = "rs halion group heal";

    RsHalionGroupHealAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionChainHealAction : public Action
{
public:
    static constexpr char const* Name = "rs halion chain heal";

    RsHalionChainHealAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionInnervateAction : public Action
{
public:
    static constexpr char const* Name = "rs halion innervate";

    RsHalionInnervateAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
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
