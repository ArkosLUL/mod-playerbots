/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_GOTHIKACTIONS_H
#define PLAYERBOTS_GOTHIKACTIONS_H

#include "AttackAction.h"
#include "GothikBossHelper.h"
#include "MovementActions.h"

class GothikChooseTargetAction : public AttackAction
{
public:
    static constexpr char const* Name = "gothik choose target";

    GothikChooseTargetAction(PlayerbotAI* botAI) : AttackAction(botAI, Name), helper(botAI) {}

    bool Execute(Event event) override;
    bool isUseful() override;

private:
    GothikBossHelper helper;
};

class GothikStayOnLivingSideAction : public MovementAction
{
public:
    static constexpr char const* Name = "gothik stay on living side";

    GothikStayOnLivingSideAction(PlayerbotAI* botAI) : MovementAction(botAI, Name), helper(botAI) {}

    bool Execute(Event event) override;
    bool isUseful() override;

private:
    GothikBossHelper helper;
};

#endif
