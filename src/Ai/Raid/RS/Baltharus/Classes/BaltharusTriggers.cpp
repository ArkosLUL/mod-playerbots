/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BaltharusTriggers.h"

#include "Playerbots.h"
#include "RSData.h"

bool RsBaltharusBrandTrigger::IsActive()
{
    if (!bot->HasAura(SPELL_ENERVATING_BRAND))
        return false;

    Unit* boss = AI_VALUE2(Unit*, "find target", "baltharus the warborn");
    return boss != nullptr;
}

bool RsBaltharusTankPositionTrigger::IsActive()
{
    if (!PlayerbotAI::IsTank(bot))
        return false;

    Unit* boss = AI_VALUE2(Unit*, "find target", "baltharus the warborn");
    return boss != nullptr;
}

bool RsBaltharusHealerPositionTrigger::IsActive()
{
    if (!PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsTank(bot))
        return false;

    Unit* boss = AI_VALUE2(Unit*, "find target", "baltharus the warborn");
    return boss != nullptr;
}

bool RsBaltharusAvoidFrontTrigger::IsActive()
{
    if (PlayerbotAI::IsTank(bot))
        return false;

    Unit* boss = AI_VALUE2(Unit*, "find target", "baltharus the warborn");
    return boss != nullptr;
}
