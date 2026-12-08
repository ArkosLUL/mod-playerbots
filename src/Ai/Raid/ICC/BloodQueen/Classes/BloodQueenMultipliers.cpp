/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenMultipliers.h"

#include "BloodQueenCommon.h"
#include "BloodQueenFear.h"
#include "BloodQueenMindControl.h"
#include "BloodQueenTargets.h"
#include "Creature.h"
#include "GenericSpellActions.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidRedirectThreat.h"
#include "ShamanActions.h"
#include "Timer.h"

using namespace IccBloodQueen;

namespace
{
constexpr float BRAKE_AREA_REACH = 17.0f;
constexpr float SPLASH_HOLD_RANGE = 15.0f;
}

float IccBqlBrakeMultiplier::GetValue(Action* action)
{
    if (!action || dynamic_cast<CastHealingSpellAction*>(action) || dynamic_cast<RaidRedirectThreatAction*>(action) ||
        !IsBqlBraked(botAI))
        return 1.0f;

    Creature* queen = GetBqlQueen(botAI);
    if (!queen)
        return 1.0f;

    Unit* target = action->GetTarget();
    if (target == queen || (!target && AI_VALUE(Unit*, "current target") == queen))
        return 0.0f;

    return IsRaidAreaDamage(botAI, action, _splash) && bot->GetExactDist2d(queen) <= BRAKE_AREA_REACH ? 0.0f : 1.0f;
}

float IccBqlSplashMultiplier::GetValue(Action* action)
{
    if (!action || dynamic_cast<CastHealingSpellAction*>(action) || !IsRaidAreaDamage(botAI, action, _splash))
        return 1.0f;

    uint32 const now = getMSTime();
    if (now != _checkedMs)
    {
        _checkedMs = now;
        _vampireNear = IsBqlVampireInSplash(botAI, SPLASH_HOLD_RANGE);
    }

    return _vampireNear ? 0.0f : 1.0f;
}

float IccBqlAntiFearTotemGuardMultiplier::GetValue(Action* action)
{
    if (bot->getClass() == CLASS_SHAMAN && dynamic_cast<CastSpellAction*>(action) &&
        (IsBqlTremorPending(botAI) || (dynamic_cast<CastCallOfTheElementsAction*>(action) && FearWindowActive())))
        return 0.0f;

    return RaidAntiFearTotemGuardMultiplier::GetValue(action);
}

bool IccBqlAntiFearTotemGuardMultiplier::FearWindowActive() { return IsBqlTremorHeld(botAI); }
