/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionPhaseThreeMultipliers.h"

#include "AttackAction.h"
#include "GenericSpellActions.h"
#include "HalionAdds.h"
#include "HalionCommon.h"
#include "HalionPhaseThree.h"
#include "HalionPhaseThreeActions.h"
#include "HalionPhysicalActions.h"
#include "HalionTwilightActions.h"
#include "PetsAction.h"
#include "Playerbots.h"

using namespace RsHalion;

float RsHalionHpBalanceMultiplier::GetValue(Action* action)
{
    if (PlayerbotAI::IsTank(bot) || PlayerbotAI::IsHeal(bot))
        return 1.0f;

    if (!RsHalionRealmThrottled(botAI, bot))
        return 1.0f;

    if (!RsHalionInTwilight(bot) && RsHalionAnyAddAlive(botAI))
        return 1.0f;

    if (!RsHalionLeadingTooMuch(botAI, bot) && !RsHalionInThrottledHalf(bot))
        return 1.0f;

    if (dynamic_cast<RsHalionAvoidConesAction*>(action) ||
        dynamic_cast<RsHalionMeteorAction*>(action) ||
        dynamic_cast<RsHalionCombustionAction*>(action) ||
        dynamic_cast<RsHalionConsumptionAction*>(action) ||
        dynamic_cast<RsHalionCutterAction*>(action) ||
        dynamic_cast<RsHalionP2AvoidConesAction*>(action) ||
        dynamic_cast<RsHalionP2TankPositionAction*>(action) ||
        dynamic_cast<RsHalionEnterPortalAction*>(action) ||
        dynamic_cast<RsHalionHealConsumptionAction*>(action))
        return 1.0f;

    if (dynamic_cast<AttackAction*>(action))
        return 0.0f;

    if (dynamic_cast<PetAttackAction*>(action))
        return 0.0f;

    CastSpellAction* cast = dynamic_cast<CastSpellAction*>(action);
    if (cast && cast->GetTargetName() == "current target")
        return 0.0f;

    return 1.0f;
}

float RsHalionRealmIsolationMultiplier::GetValue(Action* action)
{
    if (!RsHalionEngaged(botAI))
        return 1.0f;

    Unit* target = action->GetTarget();
    if (!target || target == bot)
        return 1.0f;

    Player* member = target->ToPlayer();
    if (!member || !member->IsAlive())
        return 1.0f;

    if (RsHalionInTwilight(member) != RsHalionInTwilight(bot))
        return 0.0f;

    return 1.0f;
}
