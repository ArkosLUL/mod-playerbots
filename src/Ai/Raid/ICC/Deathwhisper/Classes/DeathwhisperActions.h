/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCACTIONS_DEATHWHISPER_H
#define PLAYERBOTS_ICCACTIONS_DEATHWHISPER_H

#include <vector>

#include "Action.h"
#include "ICCRaidWideActions.h"
#include "DeathwhisperCommon.h"
#include "DeathwhisperTanks.h"
#include "DeathwhisperTargets.h"
#include "MovementActions.h"
#include "RaidDirectTargeting.h"
#include "RaidRedirectThreat.h"

class IccDeathwhisperDodgeAction : public MovementAction
{
public:
    IccDeathwhisperDodgeAction(PlayerbotAI* botAI, std::string const name) : MovementAction(botAI, name) {}

protected:
    bool Dodge(std::vector<IccDeathwhisper::LdwHazard> const& hazards, IccDeathwhisper::LdwHazardKind kind);
};

class IccDarkReckoningAction : public IccDeathwhisperDodgeAction
{
public:
    static constexpr char const* Name = "icc dark reckoning";

    IccDarkReckoningAction(PlayerbotAI* botAI) : IccDeathwhisperDodgeAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperDodgeAction : public IccDeathwhisperDodgeAction
{
public:
    static constexpr char const* Name = "icc lady deathwhisper dodge";

    IccLadyDeathwhisperDodgeAction(PlayerbotAI* botAI) : IccDeathwhisperDodgeAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperCleaveAction : public MovementAction
{
public:
    static constexpr char const* Name = "icc lady deathwhisper cleave";

    IccLadyDeathwhisperCleaveAction(PlayerbotAI* botAI) : MovementAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperHealerAction : public MovementAction
{
public:
    static constexpr char const* Name = "icc lady deathwhisper healer";

    IccLadyDeathwhisperHealerAction(PlayerbotAI* botAI) : MovementAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperDoorAction : public MovementAction
{
public:
    static constexpr char const* Name = "icc lady deathwhisper door";

    IccLadyDeathwhisperDoorAction(PlayerbotAI* botAI) : MovementAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperCenterAction : public MovementAction
{
public:
    static constexpr char const* Name = "icc lady deathwhisper center";

    IccLadyDeathwhisperCenterAction(PlayerbotAI* botAI) : MovementAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperPurgeAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper purge";

    IccLadyDeathwhisperPurgeAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperVolleyCoverAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper volley cover";

    IccLadyDeathwhisperVolleyCoverAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperDefensiveAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper defensive";

    IccLadyDeathwhisperDefensiveAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperFrostboltAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper frostbolt";

    IccLadyDeathwhisperFrostboltAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperBoltKickAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper bolt kick";

    IccLadyDeathwhisperBoltKickAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperDominateMindAction : public MovementAction
{
public:
    static constexpr char const* Name = "icc lady deathwhisper dominate mind";

    IccLadyDeathwhisperDominateMindAction(PlayerbotAI* botAI) : MovementAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperTauntAction : public RaidDirectAttackAction
{
public:
    static constexpr char const* Name = "icc lady deathwhisper taunt";

    IccLadyDeathwhisperTauntAction(PlayerbotAI* botAI) : RaidDirectAttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperRedirectAction : public RaidRedirectThreatAction
{
public:
    static constexpr char const* Name = "icc lady deathwhisper redirect";

    IccLadyDeathwhisperRedirectAction(PlayerbotAI* botAI) : RaidRedirectThreatAction(botAI, Name) {}
    bool Execute(Event event) override;

protected:
    Player* GetRedirectTank() override { return IccDeathwhisper::LdwRedirectTank(botAI); }
    Unit* GetThreatDumpTarget() override { return IccDeathwhisper::LdwBoss(botAI); }
};

class IccLadyDeathwhisperKiteAction : public MovementAction
{
public:
    static constexpr char const* Name = "icc lady deathwhisper kite";

    IccLadyDeathwhisperKiteAction(PlayerbotAI* botAI) : MovementAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperPlatformAction : public MovementAction
{
public:
    static constexpr char const* Name = "icc lady deathwhisper platform";

    IccLadyDeathwhisperPlatformAction(PlayerbotAI* botAI) : MovementAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperFrostTrapAction : public MovementAction
{
public:
    static constexpr char const* Name = "icc lady deathwhisper frost trap";

    IccLadyDeathwhisperFrostTrapAction(PlayerbotAI* botAI) : MovementAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperBlastCoverAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper blast cover";

    IccLadyDeathwhisperBlastCoverAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperTakeoverAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper takeover";

    IccLadyDeathwhisperTakeoverAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperPickupNitroAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper pickup nitro";

    IccLadyDeathwhisperPickupNitroAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperTargetAction : public IccDirectAttackAction
{
public:
    static constexpr char const* Name = "icc lady deathwhisper target";

    IccLadyDeathwhisperTargetAction(PlayerbotAI* botAI)
        : IccDirectAttackAction(botAI, Name, &IccDeathwhisper::LdwTarget) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperCapSwapAction : public RaidDirectAttackAction
{
public:
    static constexpr char const* Name = "icc lady deathwhisper cap swap";

    IccLadyDeathwhisperCapSwapAction(PlayerbotAI* botAI) : RaidDirectAttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperThreatDropAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper threat drop";

    IccLadyDeathwhisperThreatDropAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperSecondTauntAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper second taunt";

    IccLadyDeathwhisperSecondTauntAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperStunAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper stun";

    IccLadyDeathwhisperStunAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperSalvationAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper salvation";

    IccLadyDeathwhisperSalvationAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperSnareAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper snare";

    IccLadyDeathwhisperSnareAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperShadeFreeAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper shade free";

    IccLadyDeathwhisperShadeFreeAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperShadeEscapeAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper shade escape";

    IccLadyDeathwhisperShadeEscapeAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperPushStopAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper push stop";

    IccLadyDeathwhisperPushStopAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperSplashStopAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper splash stop";

    IccLadyDeathwhisperSplashStopAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLadyDeathwhisperHealFirstAction : public Action
{
public:
    static constexpr char const* Name = "icc lady deathwhisper heal first";

    IccLadyDeathwhisperHealFirstAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

#endif
