/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GothikMultipliers.h"

#include <string>

#include "ChooseTargetActions.h"
#include "GenericSpellActions.h"
#include "GothikActions.h"
#include "Playerbots.h"

float GothikGenericMultiplier::GetValue(Action* action)
{
    if (!helper.UpdateBossAI())
    {
        return 1.0f;
    }

    // Targeting belongs to "gothik choose target"; the generic assist actions would copy whatever the
    // tank happens to be on, which loses the kill order the whole tactic rests on.
    context->GetValue<bool>("neglect threat")->Set(true);
    if (dynamic_cast<DpsAssistAction*>(action) || dynamic_cast<TankAssistAction*>(action))
    {
        return 0.0f;
    }

    // On the balcony he is immune and out of reach, and behind the gate he is unreachable. Either way
    // nothing may spend a global or a step on him.
    if (!helper.IsBossAttackable() && AI_VALUE(Unit*, "current target") == helper.GetBoss())
    {
        if (dynamic_cast<CastHealingSpellAction*>(action))
        {
            return 1.0f;
        }
        std::string const name = action->getName();
        if (name == GothikChooseTargetAction::Name || name == GothikStayOnLivingSideAction::Name)
        {
            return 1.0f;
        }
        return 0.0f;
    }

    return 1.0f;
}
