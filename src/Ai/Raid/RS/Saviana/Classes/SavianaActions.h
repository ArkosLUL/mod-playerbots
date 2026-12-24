/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSSAVIANAACTIONS_H
#define PLAYERBOTS_RSSAVIANAACTIONS_H

#include "AttackAction.h"
#include "MovementActions.h"
#include "RSData.h"

class RsSavianaConflagrationAction : public MoveAwayFromPlayerWithDebuffAction
{
public:
    static constexpr char const* Name = "rs saviana conflagration";

    RsSavianaConflagrationAction(PlayerbotAI* botAI)
        : MoveAwayFromPlayerWithDebuffAction(botAI, Name, SPELL_FLAME_BEACON, 10.0f) {}
    bool Execute(Event event) override;
};

class RsSavianaAvoidFrontAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs saviana avoid front";

    RsSavianaAvoidFrontAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsSavianaTankPositionAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs saviana tank position";

    RsSavianaTankPositionAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsSavianaMeleeSpreadAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs saviana melee spread";

    RsSavianaMeleeSpreadAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

#endif
