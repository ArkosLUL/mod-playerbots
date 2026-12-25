/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThaddiusMultipliers.h"

#include "AttackAction.h"
#include "FollowActions.h"
#include "GenericSpellActions.h"
#include "MovementActions.h"
#include "Playerbots.h"
#include "ReachTargetActions.h"
#include "ThaddiusActions.h"

float ThaddiusPrepullMultiplier::GetValue(Action* action)
{
    if (!dynamic_cast<FollowAction*>(action))
        return 1.0f;

    // Same gate the trigger and the action use, so follow is never suppressed while staging has
    // nothing to move the bot to - that combination leaves it standing in the room.
    if (!helper.IsPrepullStagingUsable())
        return 1.0f;

    // Once a bot is parked the staging action returns false so it can still buff and drink, which
    // hands the tick to "follow". That drags it off the spot, staging pulls it back, and the two
    // fight over it on the ramp. Kill follow for as long as the split is held instead - unlike
    // removing the strategy outright (the Thorim approach) this cannot leak, since it is re-decided
    // every tick.
    return 0.0f;
}

float ThaddiusGenericMultiplier::GetValue(Action* action)
{
    if (!helper.UpdateBossAI())
    {
        return 1.0f;
    }
    if (dynamic_cast<CombatFormationMoveAction*>(action))
        return 0.0f;

    if (helper.IsPhasePet())
    {
        if (dynamic_cast<FollowAction*>(action))
            return 0.0f;

        if (bot->getClass() == CLASS_ROGUE && action->getName() == "sprint")
            return 0.0f;

        if (dynamic_cast<ThaddiusAttackNearestPetAction*>(action))
            return 2.0f;

        if (!PlayerbotAI::IsTank(bot))
        {
            if (dynamic_cast<ReachSpellAction*>(action))
                return 0.0f;
        }

        // Threat redirects are NaxxThreatRedirectMultiplier's job. The rest of the main-tank buffs
        // (Beacon of Light, Earth Shield, Thorns) are still wanted during the pet phase.
        if (dynamic_cast<ReachPartyMemberToHealAction*>(action))
        {
            return 0.0f;
        }
    }

    Unit* target = AI_VALUE(Unit*, "current target");
    if (helper.IsPhasePet() && !PlayerbotAI::IsTank(bot) && helper.PetSyncSuppress(target))
    {
        if (dynamic_cast<MeleeAction*>(action))
            return 0.0f;

        if (dynamic_cast<CastSpellAction*>(action) && !dynamic_cast<CastHealingSpellAction*>(action))
            return 0.0f;
    }
    // magnetic pull
    // uint32 curr_timer = eventMap->GetTimer();
    // // if (curr_phase == 2 && bot->GetPositionZ() > 312.5f && dynamic_cast<MovementAction*>(action))
    // {
    // if (curr_phase == 2 && (curr_timer % 20000 >= 18000 || curr_timer % 20000 <= 2000) &&
    // dynamic_cast<MovementAction*>(action))
    // {
    //     // MotionMaster *mm = bot->GetMotionMaster();
    //     // mm->Clear();
    //     return 0.0f;
    // }
    // thaddius phase
    // if (curr_phase == 8 && dynamic_cast<FleeAction*>(action))
    // {
    //         return 0.0f;
    // }
    return 1.0f;
}
