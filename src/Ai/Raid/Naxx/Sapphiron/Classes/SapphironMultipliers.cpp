/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SapphironMultipliers.h"

#include "DKActions.h"
#include "GenericSpellActions.h"
#include "MovementActions.h"
#include "Playerbots.h"
#include "SapphironActions.h"

float SapphironGenericMultiplier::GetValue(Action* action)
{
    if (!helper.UpdateBossAI())
    {
        return 1.0f;
    }
    if (PlayerbotAI::IsHeal(bot))
    {
        if (helper.IsBreathWindow())
        {
            if (dynamic_cast<SapphironFlightPositionAction*>(action) ||
                dynamic_cast<CastHealingSpellAction*>(action) ||
                dynamic_cast<HealPartyMemberAction*>(action) ||
                dynamic_cast<CastAoeHealSpellAction*>(action) ||
                dynamic_cast<CurePartyMemberAction*>(action))
            {
                return 1.0f;
            }
            return 0.0f;
        }
        if (helper.WaitForExplosion())
        {
            if (dynamic_cast<SapphironFlightPositionAction*>(action) ||
                dynamic_cast<CastHealingSpellAction*>(action) ||
                dynamic_cast<HealPartyMemberAction*>(action) ||
                dynamic_cast<CastAoeHealSpellAction*>(action) ||
                dynamic_cast<CurePartyMemberAction*>(action))
            {
                return 1.0f;
            }
            return 0.0f;
        }
        if (helper.HasLifeDrainInGroup())
        {
            if (dynamic_cast<SapphironGroundPositionAction*>(action) ||
                dynamic_cast<SapphironFlightPositionAction*>(action) ||
                dynamic_cast<CastHealingSpellAction*>(action) ||
                dynamic_cast<HealPartyMemberAction*>(action) ||
                dynamic_cast<CastAoeHealSpellAction*>(action) ||
                dynamic_cast<CurePartyMemberAction*>(action))
            {
                return 1.0f;
            }
            return 0.0f;
        }
    }
    if (dynamic_cast<CastDeathGripAction*>(action) || dynamic_cast<CombatFormationMoveAction*>(action))
    {
        return 0.0f;
    }
    return 1.0f;
}
