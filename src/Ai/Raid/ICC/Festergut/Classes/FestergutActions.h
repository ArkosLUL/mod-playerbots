/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCACTIONS_FESTERGUT_H
#define PLAYERBOTS_ICCACTIONS_FESTERGUT_H

#include <string>
#include <vector>

#include "Action.h"
#include "EncounterHelpers.h"
#include "ICCRaidWideActions.h"
#include "FestergutTanks.h"
#include "FestergutTargets.h"
#include "MovementActions.h"
#include "Position.h"
#include "RaidDirectTargeting.h"
#include "RaidRedirectThreat.h"

class IccFestergutWalkAction : public MovementAction
{
public:
    IccFestergutWalkAction(PlayerbotAI* botAI, std::string const name) : MovementAction(botAI, name) {}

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

class IccFestergutDodgeGooAction : public IccFestergutWalkAction
{
public:
    static constexpr char const* Name = "icc festergut dodge goo";

    IccFestergutDodgeGooAction(PlayerbotAI* botAI) : IccFestergutWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccFestergutCastPungentDefensiveAction : public Action
{
public:
    static constexpr char const* Name = "icc festergut cast pungent defensive";

    IccFestergutCastPungentDefensiveAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccFestergutCastPungentCoverAction : public Action
{
public:
    static constexpr char const* Name = "icc festergut cast pungent cover";

    IccFestergutCastPungentCoverAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccFestergutCastTankDefensiveAction : public Action
{
public:
    static constexpr char const* Name = "icc festergut cast tank defensive";

    IccFestergutCastTankDefensiveAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccFestergutTankExternalAction : public Action
{
public:
    static constexpr char const* Name = "icc festergut tank external";

    IccFestergutTankExternalAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccFestergutSacrificeHealAction : public Action
{
public:
    static constexpr char const* Name = "icc festergut sacrifice heal";

    IccFestergutSacrificeHealAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccFestergutHolderHealAction : public Action
{
public:
    static constexpr char const* Name = "icc festergut holder heal";

    IccFestergutHolderHealAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccFestergutTankStanceAction : public Action
{
public:
    static constexpr char const* Name = "icc festergut tank stance";

    IccFestergutTankStanceAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccFestergutPetHoldAction : public Action
{
public:
    static constexpr char const* Name = "icc festergut pet hold";

    IccFestergutPetHoldAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;

private:
    std::vector<EncounterHelpers::SavedMinionStance> heldStances;
    std::vector<uint32> heldBuffs;
};

class IccFestergutBloatSwapAction : public RaidDirectAttackAction
{
public:
    static constexpr char const* Name = "icc festergut bloat swap";

    IccFestergutBloatSwapAction(PlayerbotAI* botAI) : RaidDirectAttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccFestergutBloatClearAction : public Action
{
public:
    static constexpr char const* Name = "icc festergut bloat clear";

    IccFestergutBloatClearAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccFestergutRedirectAction : public RaidRedirectThreatAction
{
public:
    static constexpr char const* Name = "icc festergut redirect";

    IccFestergutRedirectAction(PlayerbotAI* botAI) : RaidRedirectThreatAction(botAI, Name) {}

protected:
    Player* GetRedirectTank() override { return IccFestergut::GetFgRedirectTank(botAI); }
    Unit* GetThreatDumpTarget() override { return nullptr; }
};

class IccFestergutBrakeStopAction : public Action
{
public:
    static constexpr char const* Name = "icc festergut brake stop";

    IccFestergutBrakeStopAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

class IccFestergutTargetAction : public IccDirectAttackAction
{
public:
    static constexpr char const* Name = "icc festergut target";

    IccFestergutTargetAction(PlayerbotAI* botAI) : IccDirectAttackAction(botAI, Name, &IccFestergut::GetFgTarget) {}
};

class IccFestergutStandAction : public IccFestergutWalkAction
{
public:
    static constexpr char const* Name = "icc festergut stand";

    IccFestergutStandAction(PlayerbotAI* botAI) : IccFestergutWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

#endif
