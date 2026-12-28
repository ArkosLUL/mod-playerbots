/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCACTIONS_LICHKING_H
#define PLAYERBOTS_ICCACTIONS_LICHKING_H

#include <string>
#include <vector>

#include "Action.h"
#include "EncounterHelpers.h"
#include "ICCRaidWideActions.h"
#include "LichKingTargets.h"
#include "LastMovementValue.h"
#include "MovementActions.h"
#include "Position.h"
#include "RaidDirectTargeting.h"
#include "RaidRedirectThreat.h"
#include "UseItemAction.h"

class IccLkWalkAction : public MovementAction
{
public:
    IccLkWalkAction(PlayerbotAI* botAI, std::string const name) : MovementAction(botAI, name) {}

protected:
    using NitroRule = bool (*)(PlayerbotAI*, Position const&);
    using BackwardRule = bool (*)(PlayerbotAI*, Position const&, bool);

    bool WalkFor(bool (*getter)(PlayerbotAI*, Position&), MovementPriority priority, bool interrupt,
                 NitroRule nitro = nullptr, bool reaim = false, bool preempt = false, BackwardRule backward = nullptr);

private:
    Position const* WalkInFlight();
    bool WalkTo(Position const& spot, MovementPriority priority, bool interrupt, bool reaim, bool preempt,
                bool backward);
    bool BookedOnWalkSpot();

    Position walkSpot;
    uint32 walkIssuedMs = 0;
    bool walking = false;
    bool walkBackward = false;
};

class IccLichKingQuakeAction : public IccLkWalkAction
{
public:
    static constexpr char const* Name = "icc lich king quake";

    IccLichKingQuakeAction(PlayerbotAI* botAI) : IccLkWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingShadowTrapAction : public IccLkWalkAction
{
public:
    static constexpr char const* Name = "icc lich king shadow trap";

    IccLichKingShadowTrapAction(PlayerbotAI* botAI) : IccLkWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingCastTankDefensiveAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king cast tank defensive";

    IccLichKingCastTankDefensiveAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingTankStanceAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king tank stance";

    IccLichKingTankStanceAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingTauntAction : public RaidDirectAttackAction
{
public:
    static constexpr char const* Name = "icc lich king taunt";

    IccLichKingTauntAction(PlayerbotAI* botAI) : RaidDirectAttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingGhoulPickupAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king ghoul pickup";

    IccLichKingGhoulPickupAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingSpiritThrowAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king spirit throw";

    IccLichKingSpiritThrowAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingPlagueCureAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king plague cure";

    IccLichKingPlagueCureAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingPlagueWalkAction : public IccLkWalkAction
{
public:
    static constexpr char const* Name = "icc lich king plague walk";

    IccLichKingPlagueWalkAction(PlayerbotAI* botAI) : IccLkWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingReaperExternalAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king reaper external";

    IccLichKingReaperExternalAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingInfestCoverAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king infest cover";

    IccLichKingInfestCoverAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingSpiritRedirectAction : public RaidRedirectThreatAction
{
public:
    static constexpr char const* Name = "icc lich king spirit redirect";

    IccLichKingSpiritRedirectAction(PlayerbotAI* botAI) : RaidRedirectThreatAction(botAI, Name) {}

protected:
    Player* GetRedirectTank() override;
    Unit* GetThreatDumpTarget() override;
};

class IccLichKingShamblingRedirectAction : public RaidRedirectThreatAction
{
public:
    static constexpr char const* Name = "icc lich king shambling redirect";

    IccLichKingShamblingRedirectAction(PlayerbotAI* botAI) : RaidRedirectThreatAction(botAI, Name) {}

protected:
    Player* GetRedirectTank() override;
    Unit* GetThreatDumpTarget() override;
};

class IccLichKingInfestShieldAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king infest shield";

    IccLichKingInfestShieldAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingInfestLiftAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king infest lift";

    IccLichKingInfestLiftAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingInfestHotAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king infest hot";

    IccLichKingInfestHotAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingInfestWardAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king infest ward";

    IccLichKingInfestWardAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingTranquilizeAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king tranquilize";

    IccLichKingTranquilizeAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingStunAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king stun";

    IccLichKingStunAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingSilenceDispelAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king silence dispel";

    IccLichKingSilenceDispelAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingTotemAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king totem";

    IccLichKingTotemAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingTargetAction : public IccDirectAttackAction
{
public:
    static constexpr char const* Name = "icc lich king target";

    IccLichKingTargetAction(PlayerbotAI* botAI) : IccDirectAttackAction(botAI, Name, &IccLichKing::GetLkTarget) {}
};

class IccLichKingPetHoldAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king pet hold";

    IccLichKingPetHoldAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;

private:
    std::vector<EncounterHelpers::SavedMinionStance> heldStances;
};

class IccLichKingBrakeStopAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king brake stop";

    IccLichKingBrakeStopAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingSplashStopAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king splash stop";

    IccLichKingSplashStopAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingStandAction : public IccLkWalkAction
{
public:
    static constexpr char const* Name = "icc lich king stand";

    IccLichKingStandAction(PlayerbotAI* botAI) : IccLkWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLkHealAction : public Action
{
public:
    using Action::Action;

protected:
    bool StopToHeal();
};

class IccLichKingSplitHealAction : public IccLkHealAction
{
public:
    static constexpr char const* Name = "icc lich king split heal";

    IccLichKingSplitHealAction(PlayerbotAI* botAI) : IccLkHealAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingSpikeHealAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king spike heal";

    IccLichKingSpikeHealAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingHealAheadAction : public IccLkHealAction
{
public:
    static constexpr char const* Name = "icc lich king heal ahead";

    IccLichKingHealAheadAction(PlayerbotAI* botAI) : IccLkHealAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingBeaconAction : public Action
{
public:
    static constexpr char const* Name = "icc lich king beacon";

    IccLichKingBeaconAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccLichKingSoulstoneAction : public UseItemAction
{
public:
    static constexpr char const* Name = "icc lich king soulstone";

    IccLichKingSoulstoneAction(PlayerbotAI* botAI) : UseItemAction(botAI, Name, false, "soulstone") {}
    bool Execute(Event event) override;
};

#endif
