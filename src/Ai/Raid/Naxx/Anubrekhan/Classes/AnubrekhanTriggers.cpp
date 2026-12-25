/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubrekhanTriggers.h"

#include "Playerbots.h"

bool AnubrekhanTrigger::IsActive()
{
    Unit* boss = AI_VALUE2(Unit*, "find target", "anub'rekhan");
    if (!boss)
        return false;

    return bot->IsInCombat() || boss->IsInCombat();
}

bool AnubrekhanLocustSwarmTrigger::IsActive()
{
    return helper.UpdateBossAI() && helper.IsSwarmFormation();
}
