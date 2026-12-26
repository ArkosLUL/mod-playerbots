/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_FOURHORSEMENTRIGGERS_H
#define PLAYERBOTS_FOURHORSEMENTRIGGERS_H

#include "FourHorsemenBossHelper.h"
#include "Trigger.h"

class FourhorsemanRedirectThreatTrigger : public Trigger
{
public:
    static constexpr char const* Name = "four horsemen redirect threat";

    FourhorsemanRedirectThreatTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    FourhorsemanBossHelper helper;
};

class HorsemanAttractorsTrigger : public Trigger
{
public:
    static constexpr char const* Name = "horseman attractors";

    HorsemanAttractorsTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    FourhorsemanBossHelper helper;
};

class HorsemanExceptAttractorsTrigger : public Trigger
{
public:
    static constexpr char const* Name = "horseman except attractors";

    HorsemanExceptAttractorsTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    FourhorsemanBossHelper helper;
};

#endif
