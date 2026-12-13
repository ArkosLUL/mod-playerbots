/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutMultipliers.h"

#include "Creature.h"
#include "GenericSpellActions.h"
#include "FestergutTanks.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidRedirectThreat.h"

using namespace IccFestergut;

namespace
{
constexpr float BRAKE_AREA_REACH = 14.0f;
}

float IccFestergutBrakeMultiplier::GetValue(Action* action)
{
    if (!action || dynamic_cast<RaidRedirectThreatAction*>(action) || !IsFgBraked(botAI))
        return 1.0f;

    if (dynamic_cast<CastSpellAction*>(action) && IsFgHealHeld(botAI))
        return 0.0f;

    if (dynamic_cast<CastHealingSpellAction*>(action))
        return 1.0f;

    Creature* boss = GetFgBoss(botAI);
    if (!boss)
        return 1.0f;

    Unit* target = action->GetTarget();
    if (target == boss || (!target && AI_VALUE(Unit*, "current target") == boss))
        return 0.0f;

    return IsRaidAreaDamage(botAI, action, _splash) && bot->GetExactDist2d(boss) <= BRAKE_AREA_REACH ? 0.0f : 1.0f;
}
