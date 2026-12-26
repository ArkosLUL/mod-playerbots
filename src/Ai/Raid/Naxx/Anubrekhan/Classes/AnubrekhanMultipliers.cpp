/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubrekhanMultipliers.h"

#include "AttackAction.h"
#include "MovementActions.h"
#include "Playerbots.h"
#include "ReachTargetActions.h"

float AnubrekhanGenericMultiplier::GetValue(Action* action)
{
    if (!helper.UpdateBossAI())
    {
        return 1.0f;
    }

    // The position action hands out slots the generic formation mover would pull everyone back out
    // of, into the one pile Impale punishes. Melee are the exception outside the swarm: they are not
    // positioned at all, so they keep the generic behaviour.
    bool meleeDps = !PlayerbotAI::IsTank(bot) && !PlayerbotAI::IsHeal(bot) && !PlayerbotAI::IsRanged(bot);
    if (dynamic_cast<CombatFormationMoveAction*>(action) && !(meleeDps && !helper.IsSwarmFormation()))
    {
        return 0.0f;
    }

    if (helper.IsSwarmFormation())
    {
        // Nobody gains from a panic move during the swarm: the tank would drop the kite and everyone
        // else would leave the pile that keeps them out of the aura.
        if (dynamic_cast<FleeAction*>(action))
        {
            return 0.0f;
        }

        if (!PlayerbotAI::IsTank(bot))
        {
            // Autoattack: there is nothing in reach from the pile anyway, and swinging means facing
            // whatever the bot last targeted.
            if (dynamic_cast<MeleeAction*>(action))
            {
                return 0.0f;
            }

            // The chases, all of which fire the moment the position action goes quiet and would walk
            // the bot straight back out: "reach melee" and "reach spell" onto a boss that is a whole
            // KiteRadius away by design, and "reach party member to heal" onto the kiting tank.
            if (dynamic_cast<ReachTargetAction*>(action))
            {
                return 0.0f;
            }
        }
    }
    return 1.0f;
}
