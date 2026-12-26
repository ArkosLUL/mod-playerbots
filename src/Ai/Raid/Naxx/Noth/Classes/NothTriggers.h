/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_NOTHTRIGGERS_H
#define PLAYERBOTS_NOTHTRIGGERS_H

#include "NothBossHelper.h"
#include "Trigger.h"

class NothTrigger : public Trigger
{
public:
    static constexpr char const* Name = "noth";

    NothTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    NothBossHelper helper;
};

class NothCurseTrigger : public Trigger
{
public:
    static constexpr char const* Name = "noth curse";

    NothCurseTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    NothBossHelper helper;
};

class NothBlinkTrigger : public Trigger
{
public:
    static constexpr char const* Name = "noth blink";

    NothBlinkTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    NothBossHelper helper;
};

#endif
