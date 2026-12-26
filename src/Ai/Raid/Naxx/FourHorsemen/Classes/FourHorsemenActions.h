/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_FOURHORSEMENACTIONS_H
#define PLAYERBOTS_FOURHORSEMENACTIONS_H

#include <utility>

#include "AttackAction.h"
#include "FourHorsemenBossHelper.h"
#include "Player.h"
#include "RaidRedirectThreat.h"

class HorsemanAttractAlternativelyAction : public AttackAction
{
public:
    static constexpr char const* Name = "horseman attract alternatively";

    HorsemanAttractAlternativelyAction(PlayerbotAI* botAI) : AttackAction(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;

protected:
    FourhorsemanBossHelper helper;
};

class HorsemanAttactInOrderAction : public AttackAction
{
public:
    static constexpr char const* Name = "horseman attack in order";

    HorsemanAttactInOrderAction(PlayerbotAI* botAI) : AttackAction(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;

protected:
    FourhorsemanBossHelper helper;
};

class FourhorsemanRedirectThreatAction : public RaidRedirectThreatAction
{
public:
    static constexpr char const* Name = "four horsemen redirect threat";

    FourhorsemanRedirectThreatAction(PlayerbotAI* botAI) : RaidRedirectThreatAction(botAI, Name), helper(botAI) {}

protected:
    Player* GetRedirectTank() override;
    Unit* GetThreatDumpTarget() override;

private:
    // Tank and horseman this bot is responsible for, both null when there is no assignment.
    std::pair<Player*, Unit*> GetAssignment();

    FourhorsemanBossHelper helper;
};

#endif
