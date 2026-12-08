/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MarrowgarMultipliers.h"

#include "Creature.h"
#include "GenericSpellActions.h"
#include "MarrowgarCommon.h"
#include "MarrowgarState.h"
#include "MarrowgarTargets.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"

using namespace IccMarrowgar;

float IccLmBrakeMultiplier::GetValue(Action* action)
{
    if (!action || dynamic_cast<CastHealingSpellAction*>(action) || !IsLmBraked(botAI))
        return 1.0f;

    Creature* boss = GetLmBoss(botAI);
    if (!boss)
        return 1.0f;

    Unit* target = action->GetTarget();
    if (target == boss || (!target && AI_VALUE(Unit*, "current target") == boss))
        return 0.0f;

    if (!IsRaidAreaDamage(botAI, action, _splash) && action->getName() != "killing spree")
        return 1.0f;

    return bot->GetExactDist2d(boss) <= LM_COMBAT_REACH || (target && target->GetExactDist2d(boss) <= LM_COMBAT_REACH)
               ? 0.0f
               : 1.0f;
}
