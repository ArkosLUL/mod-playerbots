/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSZARITHRIANACTIONS_H
#define PLAYERBOTS_RSZARITHRIANACTIONS_H

#include <vector>

#include "AttackAction.h"

class RsZarithrianAddsAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs zarithrian adds";

    RsZarithrianAddsAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;

private:
    Unit* FindPriorityAdd();
};

class RsZarithrianTankAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs zarithrian tank";

    RsZarithrianTankAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;

private:
    uint32 GetCleaveStacks(Unit* unit);
    Unit* FindBoss();
    void CollectAdds(std::vector<Unit*>& adds);
    bool HoldBoss(Unit* boss);
    bool RunAddsToBoss(Unit* boss, std::vector<Unit*> const& adds);
};

#endif
