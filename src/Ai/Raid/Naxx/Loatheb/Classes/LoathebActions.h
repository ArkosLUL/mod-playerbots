/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_LOATHEBACTIONS_H
#define PLAYERBOTS_LOATHEBACTIONS_H

#include "AttackAction.h"
#include "LoathebBossHelper.h"
#include "MovementActions.h"

class LoathebPositionAction : public MovementAction
{
public:
    static constexpr char const* Name = "loatheb position";

    LoathebPositionAction(PlayerbotAI* botAI) : MovementAction(botAI, Name), helper(botAI) {}
    virtual bool Execute(Event event);

private:
    LoathebBossHelper helper;
};

class LoathebChooseTargetAction : public AttackAction
{
public:
    static constexpr char const* Name = "loatheb choose target";

    LoathebChooseTargetAction(PlayerbotAI* botAI) : AttackAction(botAI, Name), helper(botAI) {}
    virtual bool Execute(Event event);

private:
    LoathebBossHelper helper;
};

#endif
