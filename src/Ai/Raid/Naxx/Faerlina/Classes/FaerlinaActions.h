/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_FAERLINAACTIONS_H
#define PLAYERBOTS_FAERLINAACTIONS_H

#include "AttackAction.h"

class FaerlinaSacrificeWorshipperAction : public AttackAction
{
public:
    static constexpr char const* Name = "faerlina sacrifice worshipper";

    FaerlinaSacrificeWorshipperAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}

    bool Execute(Event event) override;
    bool isUseful() override;

protected:
    Unit* GetTarget() override;
};

#endif
