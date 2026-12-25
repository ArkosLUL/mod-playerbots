/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_GLUTHACTIONS_H
#define PLAYERBOTS_GLUTHACTIONS_H

#include <utility>

#include "AttackAction.h"
#include "GluthBossHelper.h"
#include "MovementActions.h"
#include "Player.h"
#include "RaidRedirectThreat.h"

class GluthChooseTargetAction : public AttackAction
{
public:
    static constexpr char const* Name = "gluth choose target";

    GluthChooseTargetAction(PlayerbotAI* botAI) : AttackAction(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;

private:
    GluthBossHelper helper;
};

class GluthPositionAction : public RotateAroundTheCenterPointAction
{
public:
    static constexpr char const* Name = "gluth position";

    GluthPositionAction(PlayerbotAI* botAI)
        : RotateAroundTheCenterPointAction(botAI, Name, 3293.61f, -3149.01f, 12.0f, 12), helper(botAI)
    {
    }
    bool Execute(Event event) override;

private:
    GluthBossHelper helper;
};

class GluthSlowdownAction : public Action
{
public:
    static constexpr char const* Name = "gluth slowdown";

    GluthSlowdownAction(PlayerbotAI* botAI) : Action(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;

private:
    GluthBossHelper helper;
};

class GluthTranquilizingShotAction : public Action
{
public:
    static constexpr char const* Name = "gluth tranquilizing shot";

    GluthTranquilizingShotAction(PlayerbotAI* botAI) : Action(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;

private:
    GluthBossHelper helper;
};

class GluthRedirectThreatAction : public RaidRedirectThreatAction
{
public:
    static constexpr char const* Name = "gluth redirect threat";

    GluthRedirectThreatAction(PlayerbotAI* botAI) : RaidRedirectThreatAction(botAI, Name), helper(botAI) {}

protected:
    Player* GetRedirectTank() override;
    Unit* GetThreatDumpTarget() override;

private:
    // Tank and unit this bot is responsible for, both null when there is nothing to redirect.
    std::pair<Player*, Unit*> GetAssignment();

    GluthBossHelper helper;
};

#endif
