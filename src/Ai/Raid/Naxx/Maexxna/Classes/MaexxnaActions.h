/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_MAEXXNAACTIONS_H
#define PLAYERBOTS_MAEXXNAACTIONS_H

#include "AttackAction.h"

class MaexxnaAttackWebWrapAction : public AttackAction
{
public:
    static constexpr char const* Name = "maexxna attack web wrap";

    MaexxnaAttackWebWrapAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}

    bool Execute(Event event) override;
    bool isUseful() override;
};

class MaexxnaTankSpiderlingsAction : public AttackAction
{
public:
    static constexpr char const* Name = "maexxna tank spiderlings";

    MaexxnaTankSpiderlingsAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}

    bool Execute(Event event) override;
    bool isUseful() override;
};

#endif
