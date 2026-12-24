/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SavianaTriggers.h"

#include "Playerbots.h"
#include "RSData.h"

bool RsSavianaConflagrationTrigger::IsActive()
{
    if (!bot->HasAura(SPELL_FLAME_BEACON))
        return false;

    Unit* boss = AI_VALUE2(Unit*, "find target", "saviana ragefire");
    return boss != nullptr;
}

bool RsSavianaTankPositionTrigger::IsActive()
{
    if (!PlayerbotAI::IsMainTank(bot))
        return false;

    Unit* boss = AI_VALUE2(Unit*, "find target", "saviana ragefire");
    return boss != nullptr;
}

bool RsSavianaAvoidFrontTrigger::IsActive()
{
    if (PlayerbotAI::IsTank(bot))
        return false;

    Unit* boss = AI_VALUE2(Unit*, "find target", "saviana ragefire");
    if (!boss)
        return false;

    return !boss->IsLevitating();
}

bool RsSavianaMeleeSpreadTrigger::IsActive()
{
    if (PlayerbotAI::IsTank(bot) || (!PlayerbotAI::IsMelee(bot) && !PlayerbotAI::IsHeal(bot)))
        return false;

    if (bot->HasAura(SPELL_FLAME_BEACON))
        return false;

    Unit* boss = AI_VALUE2(Unit*, "find target", "saviana ragefire");
    if (!boss)
        return false;

    return boss->IsLevitating();
}
