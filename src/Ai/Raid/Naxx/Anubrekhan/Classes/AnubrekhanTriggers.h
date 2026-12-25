/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ANUBREKHANTRIGGERS_H
#define PLAYERBOTS_ANUBREKHANTRIGGERS_H

#include "AnubrekhanBossHelper.h"
#include "Trigger.h"

class AnubrekhanTrigger : public Trigger
{
public:
    static constexpr char const* Name = "anub'rekhan";

    AnubrekhanTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class AnubrekhanLocustSwarmTrigger : public Trigger
{
public:
    static constexpr char const* Name = "anub'rekhan locust swarm";

    AnubrekhanLocustSwarmTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    AnubrekhanBossHelper helper;
};

#endif
