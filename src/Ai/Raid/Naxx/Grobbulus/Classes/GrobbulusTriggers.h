/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_GROBBULUSTRIGGERS_H
#define PLAYERBOTS_GROBBULUSTRIGGERS_H

#include <string>

#include "GenericTriggers.h"
#include "Trigger.h"

// HasAuraTrigger looks the aura up by the trigger's own name, so the subclasses keep this one and their
// Name is only what they're registered under.
class MutatingInjectionTrigger : public HasAuraTrigger
{
public:
    MutatingInjectionTrigger(PlayerbotAI* botAI) : HasAuraTrigger(botAI, "mutating injection", 1) {}
};

class MutatingInjectionMeleeTrigger : public MutatingInjectionTrigger
{
public:
    static constexpr char const* Name = "mutating injection melee";

    MutatingInjectionMeleeTrigger(PlayerbotAI* botAI) : MutatingInjectionTrigger(botAI) {}
    bool IsActive() override;
};

class MutatingInjectionRangedTrigger : public MutatingInjectionTrigger
{
public:
    static constexpr char const* Name = "mutating injection ranged";

    MutatingInjectionRangedTrigger(PlayerbotAI* botAI) : MutatingInjectionTrigger(botAI) {}
    bool IsActive() override;
};

class AuraRemovedTrigger : public Trigger
{
public:
    AuraRemovedTrigger(PlayerbotAI* botAI, std::string name) : Trigger(botAI, name, 1) { this->prev_check = false; }
    virtual bool IsActive() override;

protected:
    bool prev_check;
};

// Same as MutatingInjectionTrigger: the base reads its own name as the aura, so Name only registers.
class MutatingInjectionRemovedTrigger : public HasNoAuraTrigger
{
public:
    static constexpr char const* Name = "mutating injection removed";

    MutatingInjectionRemovedTrigger(PlayerbotAI* botAI) : HasNoAuraTrigger(botAI, "mutating injection") {}
    virtual bool IsActive();
};

class GrobbulusCloudTrigger : public Trigger
{
public:
    static constexpr char const* Name = "grobbulus cloud";

    GrobbulusCloudTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), last_cloud_ms(0) {}
    bool IsActive() override;

private:
    uint32 last_cloud_ms;
    static constexpr uint32 CloudRotationDelayMs = 15000;
};

#endif
