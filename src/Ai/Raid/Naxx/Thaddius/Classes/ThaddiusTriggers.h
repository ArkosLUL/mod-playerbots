/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_THADDIUSTRIGGERS_H
#define PLAYERBOTS_THADDIUSTRIGGERS_H

#include "Playerbots.h"
#include "ThaddiusBossHelper.h"
#include "Trigger.h"

// Above this the encounter has effectively just been pulled, which is where a threat redirect is
// worth its cooldown.
static constexpr float NAXX_PULL_HEALTH_PCT = 95.0f;

class ThaddiusPrepullSplitTrigger : public Trigger
{
public:
    static constexpr char const* Name = "thaddius prepull split";

    // Resolving the adds out of combat costs a grid search, so do not run it every tick.
    ThaddiusPrepullSplitTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name, 2000), helper(botAI) {}
    bool IsActive() override;

private:
    ThaddiusBossHelper helper;
};

class ThaddiusPhasePetTrigger : public Trigger
{
public:
    static constexpr char const* Name = "thaddius phase pet";

    ThaddiusPhasePetTrigger(PlayerbotAI* botAI) : ThaddiusPhasePetTrigger(botAI, Name) {}
    bool IsActive() override;

protected:
    ThaddiusPhasePetTrigger(PlayerbotAI* botAI, char const* name) : Trigger(botAI, name), helper(botAI) {}

private:
    ThaddiusBossHelper helper;
};

class ThaddiusPhasePetLoseAggroTrigger : public ThaddiusPhasePetTrigger
{
public:
    static constexpr char const* Name = "thaddius phase pet lose aggro";

    ThaddiusPhasePetLoseAggroTrigger(PlayerbotAI* botAI) : ThaddiusPhasePetTrigger(botAI, Name) {}
    virtual bool IsActive()
    {
        Unit* target = AI_VALUE(Unit*, "current target");
        return ThaddiusPhasePetTrigger::IsActive() && PlayerbotAI::IsTank(bot) && target && target->GetVictim() != bot;
    }
};

class ThaddiusPhaseTransitionTrigger : public Trigger
{
public:
    static constexpr char const* Name = "thaddius phase transition";

    ThaddiusPhaseTransitionTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    ThaddiusBossHelper helper;
};

class ThaddiusPhaseThaddiusTrigger : public Trigger
{
public:
    static constexpr char const* Name = "thaddius phase thaddius";

    ThaddiusPhaseThaddiusTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    ThaddiusBossHelper helper;
};

class ThaddiusRedirectThreatTrigger : public Trigger
{
public:
    static constexpr char const* Name = "thaddius redirect threat";

    ThaddiusRedirectThreatTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    ThaddiusBossHelper helper;
};

#endif
