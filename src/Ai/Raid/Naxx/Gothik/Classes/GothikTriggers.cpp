/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GothikTriggers.h"

#include "GothikProbes.h"

bool GothikTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
    {
        return false;
    }

    NaxxGothik::NoteBoss(helper);

    Unit* boss = helper.GetBoss();
    return bot->IsInCombat() || (boss && boss->IsInCombat());
}

bool GothikWrongSideTrigger::IsActive()
{
    return helper.UpdateBossAI() && !GothikBossHelper::IsLiveSide(bot);
}
