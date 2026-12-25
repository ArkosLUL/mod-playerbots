/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_KELTHUZADTRIGGERS_H
#define PLAYERBOTS_KELTHUZADTRIGGERS_H

#include "KelthuzadBossHelper.h"
#include "Trigger.h"

class KelthuzadTrigger : public Trigger
{
public:
    static constexpr char const* Name = "kel'thuzad";

    KelthuzadTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    KelthuzadBossHelper helper;
};

class KelthuzadShadowFissureTrigger : public Trigger
{
public:
    static constexpr char const* Name = "kel'thuzad shadow fissure";

    KelthuzadShadowFissureTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    KelthuzadBossHelper helper;
};

// Fires on Balance/Restoration druids while a raid member is charmed by Chains of Kel'Thuzad.
class KelthuzadChainsTrigger : public Trigger
{
public:
    static constexpr char const* Name = "kel'thuzad chains";

    KelthuzadChainsTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    KelthuzadBossHelper helper;
};

#endif
