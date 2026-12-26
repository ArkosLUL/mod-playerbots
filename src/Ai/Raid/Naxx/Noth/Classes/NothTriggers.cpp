/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NothTriggers.h"

#include "NothProbes.h"
#include "Playerbots.h"

bool NothTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
        return false;

    NaxxNoth::NoteBoss(helper);
    return true;
}

bool NothCurseTrigger::IsActive()
{
    if (!helper.UpdateBossAI() || !NaxxNoth::CanDispelCurse(botAI, bot))
    {
        return false;
    }
    return !helper.GetCursedMembers().empty();
}

bool NothBlinkTrigger::IsActive()
{
    if (!helper.UpdateBossAI() || !PlayerbotAI::IsMainTank(bot))
    {
        return false;
    }
    if (!helper.IsBlinkWindow())
    {
        return false;
    }

    // Taunt targets "current target", so wait for the choose-target node to put the boss back there
    // rather than pulling an add off the assist tank.
    Unit* boss = helper.GetBoss();
    return boss && boss->GetVictim() != bot && AI_VALUE(Unit*, "current target") == boss;
}
