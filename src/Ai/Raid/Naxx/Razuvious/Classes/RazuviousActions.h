/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RAZUVIOUSACTIONS_H
#define PLAYERBOTS_RAZUVIOUSACTIONS_H

#include "AttackAction.h"
#include "MovementActions.h"
#include "RazuviousBossHelper.h"

class RazuviousUseObedienceCrystalAction : public MovementAction
{
public:
    static constexpr char const* Name = "razuvious use obedience crystal";

    RazuviousUseObedienceCrystalAction(PlayerbotAI* botAI) : MovementAction(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;

private:
    RazuviousBossHelper helper;
};

class RazuviousTargetAction : public AttackAction
{
public:
    static constexpr char const* Name = "razuvious target";

    RazuviousTargetAction(PlayerbotAI* botAI) : AttackAction(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;

private:
    RazuviousBossHelper helper;
};

#endif
