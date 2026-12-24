/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SavianaMultipliers.h"

#include "Playerbots.h"
#include "SavianaActions.h"

float RsSavianaBeaconMultiplier::GetValue(Action* action)
{
    if (!bot->HasAura(SPELL_FLAME_BEACON))
        return 1.0f;

    if (dynamic_cast<MovementAction*>(action) && !dynamic_cast<RsSavianaConflagrationAction*>(action))
        return 0.0f;

    return 1.0f;
}

float RsSavianaMeleeSpreadMultiplier::GetValue(Action* action)
{
    if (PlayerbotAI::IsTank(bot) || (!PlayerbotAI::IsMelee(bot) && !PlayerbotAI::IsHeal(bot)))
        return 1.0f;

    if (bot->HasAura(SPELL_FLAME_BEACON))
        return 1.0f;

    Unit* boss = AI_VALUE2(Unit*, "find target", "saviana ragefire");
    if (!boss || !boss->IsLevitating())
        return 1.0f;

    if (dynamic_cast<MovementAction*>(action) && !dynamic_cast<RsSavianaMeleeSpreadAction*>(action))
        return 0.0f;

    return 1.0f;
}
