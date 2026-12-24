/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionTwilightMultipliers.h"

#include "AttackAction.h"
#include "DruidBearActions.h"
#include "DruidCatActions.h"
#include "FollowActions.h"
#include "GenericSpellActions.h"
#include "HalionCommon.h"
#include "HalionPhaseThree.h"
#include "HalionPhaseThreeActions.h"
#include "HalionTwilight.h"
#include "HalionTwilightActions.h"
#include "PaladinActions.h"
#include "Playerbots.h"
#include "PriestActions.h"
#include "RSData.h"
#include "ReachTargetActions.h"
#include "ShamanActions.h"
#include "WarlockActions.h"
#include "WarriorActions.h"

using namespace RsHalion;

float RsHalionP2Multiplier::GetValue(Action* action)
{
    if (!RsHalionInTwilight(bot))
        return 1.0f;

    if (dynamic_cast<CastChargeAction*>(action) || dynamic_cast<CastFeralChargeBearAction*>(action) ||
        dynamic_cast<CastFeralChargeCatAction*>(action))
        return 0.0f;

    if (dynamic_cast<CastCreateSoulstoneAction*>(action) || dynamic_cast<UseSoulstoneHealerAction*>(action)
        || dynamic_cast<UseSoulstoneMasterAction*>(action) || dynamic_cast<UseSoulstoneSelfAction*>(action)
        || dynamic_cast<UseSoulstoneTankAction*>(action))
        return 0.0f;

    if (!RsHalionTwilightBoss(botAI))
    {
        if (bot->HasAura(SPELL_MARK_OF_CONSUMPTION) || bot->HasAura(SPELL_SOUL_CONSUMPTION))
            return 1.0f;

        if (!RsHalionEnteringTwilight(botAI, bot) &&
            !dynamic_cast<RsHalionP2AvoidConesAction*>(action) &&
            !dynamic_cast<RsHalionCutterAction*>(action) &&
            (dynamic_cast<MovementAction*>(action) || dynamic_cast<AttackAction*>(action)))
            return 0.0f;

        return 1.0f;
    }

    if (RsHalionConsumptionNotClear(botAI))
    {
        if (dynamic_cast<CurePartyMemberAction*>(action) || dynamic_cast<CastDispelMagicAction*>(action) ||
            dynamic_cast<CastCleanseMagicAction*>(action) || dynamic_cast<CastCleanseSpiritAction*>(action))
            return 0.0f;
    }

    if (bot->HasAura(SPELL_MARK_OF_CONSUMPTION) || bot->HasAura(SPELL_SOUL_CONSUMPTION))
    {
        if (dynamic_cast<MovementAction*>(action) && !dynamic_cast<RsHalionConsumptionAction*>(action))
            return 0.0f;
        return 1.0f;
    }

    Player* const twilightTank = RsHalionTwilightTank(botAI);

    if (twilightTank != bot && RsHalionCutterShouldMove(bot))
    {
        if ((bot->getClass() == CLASS_ROGUE || bot->getClass() == CLASS_WARRIOR) &&
            !dynamic_cast<MeleeAction*>(action) &&
            !dynamic_cast<RsHalionCutterAction*>(action) &&
            !dynamic_cast<RsHalionEnterPortalAction*>(action) &&
            !dynamic_cast<RsHalionP2AvoidConesAction*>(action))
            return 0.0f;

        if (RsHalionCutterBeamDanger(botAI, bot) &&
            !dynamic_cast<RsHalionCutterAction*>(action) &&
            !dynamic_cast<RsHalionEnterPortalAction*>(action) &&
            !dynamic_cast<RsHalionP2AvoidConesAction*>(action))
            return 0.0f;
    }

    if (twilightTank != bot && dynamic_cast<ReachMeleeAction*>(action))
        return 0.0f;

    if (dynamic_cast<CombatFormationMoveAction*>(action) || dynamic_cast<FollowAction*>(action))
        return 0.0f;

    return 1.0f;
}
