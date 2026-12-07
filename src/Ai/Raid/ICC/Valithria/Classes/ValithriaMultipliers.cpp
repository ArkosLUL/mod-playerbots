/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaMultipliers.h"

#include "GenericSpellActions.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "ShamanActions.h"
#include "ValithriaCommon.h"
#include "ValithriaTargets.h"

using namespace IccValithria;

float IccValithriaSplashMultiplier::GetValue(Action* action)
{
    if (dynamic_cast<CastHealingSpellAction*>(action) || !IsRaidAreaDamage(botAI, action, _splash))
        return 1.0f;

    return IsVdSplashHeld(botAI) ? 0.0f : 1.0f;
}

float IccValithriaDreamTotemMultiplier::GetValue(Action* action)
{
    if (!dynamic_cast<CastTotemAction*>(action) && !dynamic_cast<CastCallOfTheElementsAction*>(action))
        return 1.0f;

    return Dreaming(botAI->GetBot()) ? 0.0f : 1.0f;
}
