/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RAZUVIOUSTRIGGERS_H
#define PLAYERBOTS_RAZUVIOUSTRIGGERS_H

#include "RazuviousBossHelper.h"
#include "Trigger.h"

class RazuviousTankTrigger : public Trigger
{
public:
    static constexpr char const* Name = "razuvious tank";

    RazuviousTankTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    RazuviousBossHelper helper;
};

class RazuviousNontankTrigger : public Trigger
{
public:
    static constexpr char const* Name = "razuvious nontank";

    RazuviousNontankTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    RazuviousBossHelper helper;
};

#endif
