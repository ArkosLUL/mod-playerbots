/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionPhysicalMultipliers.h"

#include "AttackAction.h"
#include "ChooseTargetActions.h"
#include "DruidBearActions.h"
#include "DruidCatActions.h"
#include "FollowActions.h"
#include "GenericSpellActions.h"
#include "HalionAdds.h"
#include "HalionCommon.h"
#include "HalionPhaseThree.h"
#include "HalionPhaseThreeActions.h"
#include "HalionPhysical.h"
#include "HalionPhysicalActions.h"
#include "HunterActions.h"
#include "MageActions.h"
#include "PaladinActions.h"
#include "Playerbots.h"
#include "PriestActions.h"
#include "RSShared.h"
#include "ReachTargetActions.h"
#include "ShamanActions.h"
#include "WarriorActions.h"

using namespace RsHalion;

float RsHalionCombustionMultiplier::GetValue(Action* action)
{
    if (RsHalionEngaged(botAI) && RsHalionCombustionNotClear(bot))
    {
        if (dynamic_cast<CurePartyMemberAction*>(action) || dynamic_cast<CastDispelMagicAction*>(action) ||
            dynamic_cast<CastCleanseMagicAction*>(action) || dynamic_cast<CastCleanseSpiritAction*>(action))
            return 0.0f;
    }

    if (PlayerbotAI::IsTank(bot) && !RsHalionAssistTankAsMelee(botAI))
        return 1.0f;

    if (!RsHalionHasCombustion(bot))
        return 1.0f;

    if (RsIsAoeDamageAction(action))
        return 0.0f;

    if (dynamic_cast<MovementAction*>(action) && !dynamic_cast<RsHalionCombustionAction*>(action))
        return 0.0f;

    return 1.0f;
}

float RsHalionMeteorMultiplier::GetValue(Action* action)
{
    if (PlayerbotAI::IsTank(bot) && !RsHalionAssistTankAsMelee(botAI))
        return 1.0f;

    if (RsHalionInTwilight(bot))
        return 1.0f;

    Unit* physBoss = RsHalionAnyPhysicalBoss(botAI);
    if (!physBoss || !physBoss->IsInCombat())
        return 1.0f;

    if (RsHalionHasCombustion(bot) || RsHalionIsCombustionDispeller(botAI) || RsHalionCombustionReturning(bot))
        return 1.0f;

    if (!RsHalionMeteorShouldRally(bot))
        return 1.0f;

    if (dynamic_cast<MovementAction*>(action) && !dynamic_cast<RsHalionMeteorAction*>(action) &&
        !dynamic_cast<RsHalionEnterPortalAction*>(action))
        return 0.0f;

    return 1.0f;
}

float RsHalionMeleeFlankMultiplier::GetValue(Action* action)
{
    if (!RsHalionEngaged(botAI))
        return 1.0f;

    if (dynamic_cast<CastChargeAction*>(action) || dynamic_cast<CastFeralChargeBearAction*>(action) ||
        dynamic_cast<CastFeralChargeCatAction*>(action))
        return 0.0f;

    if (dynamic_cast<AvoidAoeAction*>(action) &&
        (RsHalionEnteringTwilight(botAI, bot) || RsHalionPortalHeldForAdds(botAI)))
        return 1.0f;

    if (PlayerbotAI::IsTank(bot) && dynamic_cast<AvoidAoeAction*>(action))
        return 0.0f;

    if (dynamic_cast<CastDisengageAction*>(action) || dynamic_cast<TankAssistAction*>(action) ||
        dynamic_cast<CastBlinkBackAction*>(action))
        return 0.0f;

    if (dynamic_cast<CombatFormationMoveAction*>(action) || dynamic_cast<FollowAction*>(action))
        return 0.0f;

    if (RsHalionHasCombustion(bot) || RsHalionIsCombustionDispeller(botAI) || RsHalionCombustionReturning(bot))
        return 1.0f;

    Player* const bossTank = RsHalionBossTank(botAI);

    if (Unit* boss = RsHalionPhase1Boss(botAI))
        if (boss->HealthAbovePct(99) && bossTank != bot && dynamic_cast<ReachMeleeAction*>(action))
            return 0.0f;

    Unit* const physBoss = RsHalionAnyPhysicalBoss(botAI);

    if (physBoss && bossTank == bot && dynamic_cast<ReachMeleeAction*>(action))
        return 0.0f;

    if (physBoss)
        if ((!PlayerbotAI::IsTank(bot) || RsHalionAssistTankAsMelee(botAI)) && PlayerbotAI::IsMelee(bot) &&
            bot->GetExactDist2d(physBoss->GetPositionX(), physBoss->GetPositionY()) <= RS_HALION_LINE_MELEE_MAX &&
            dynamic_cast<ReachMeleeAction*>(action))
            return 0.0f;

    return 1.0f;
}
