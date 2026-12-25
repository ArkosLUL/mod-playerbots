/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_HEIGANTRIGGERS_H
#define PLAYERBOTS_HEIGANTRIGGERS_H

#include "HeiganBossHelper.h"
#include "Trigger.h"

class HeiganMeleeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "heigan melee";

    HeiganMeleeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    virtual bool IsActive();

private:
    HeiganBossHelper helper;
};

class HeiganRangedTrigger : public Trigger
{
public:
    static constexpr char const* Name = "heigan ranged";

    HeiganRangedTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    HeiganBossHelper helper;
};

class HeiganDecrepitFeverTrigger : public Trigger
{
public:
    static constexpr char const* Name = "heigan decrepit fever";

    HeiganDecrepitFeverTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    HeiganBossHelper helper;
};

#endif
