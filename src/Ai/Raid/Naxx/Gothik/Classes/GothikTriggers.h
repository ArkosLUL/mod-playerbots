/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_GOTHIKTRIGGERS_H
#define PLAYERBOTS_GOTHIKTRIGGERS_H

#include "GothikBossHelper.h"
#include "Trigger.h"

class GothikTrigger : public Trigger
{
public:
    static constexpr char const* Name = "gothik";

    GothikTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    GothikBossHelper helper;
};

// A safety net for a bot that started on the dead side or got shoved across it. While the gate is
// shut nobody can cross on purpose.
class GothikWrongSideTrigger : public Trigger
{
public:
    static constexpr char const* Name = "gothik wrong side";

    GothikWrongSideTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    GothikBossHelper helper;
};

#endif
