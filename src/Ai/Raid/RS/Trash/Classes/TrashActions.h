/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSTRASHACTIONS_H
#define PLAYERBOTS_RSTRASHACTIONS_H

#include <string>
#include <vector>

#include "AttackAction.h"

class RsTrashAddsAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs trash adds";

    RsTrashAddsAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;

private:
    Unit* FindPriorityAdd();
};

class RsTrashTankAction : public AttackAction
{
public:
    RsTrashTankAction(PlayerbotAI* botAI, std::string const name) : AttackAction(botAI, name) {}

protected:
    bool HoldAt(std::vector<Unit*> const& assigned, float spotX, float spotY, float spotZ, bool moveToSpot,
                bool hasAway, float awayOri);
};

class RsTrashMainTankAction : public RsTrashTankAction
{
public:
    static constexpr char const* Name = "rs trash main tank";

    RsTrashMainTankAction(PlayerbotAI* botAI) : RsTrashTankAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsTrashAssistTankAction : public RsTrashTankAction
{
public:
    static constexpr char const* Name = "rs trash assist tank";

    RsTrashAssistTankAction(PlayerbotAI* botAI) : RsTrashTankAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsTrashRangedAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs trash ranged";

    RsTrashRangedAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

#endif
