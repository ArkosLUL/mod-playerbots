/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ZarithrianTriggers.h"

#include "Playerbots.h"

bool RsZarithrianAddsTrigger::IsActive()
{
    if (PlayerbotAI::IsTank(bot) || PlayerbotAI::IsHeal(bot))
        return false;

    Unit* boss = AI_VALUE2(Unit*, "find target", "general zarithrian");
    if (!boss || !boss->IsAlive())
        return false;

    return true;
}

bool RsZarithrianTankTrigger::IsActive()
{
    if (!PlayerbotAI::IsTank(bot))
        return false;

    Unit* boss = AI_VALUE2(Unit*, "find target", "general zarithrian");
    return boss != nullptr;
}
