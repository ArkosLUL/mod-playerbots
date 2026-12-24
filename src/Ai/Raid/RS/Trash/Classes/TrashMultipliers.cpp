/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TrashMultipliers.h"

#include "FollowActions.h"
#include "MovementActions.h"
#include "Playerbots.h"
#include "TrashCommon.h"

using namespace RsTrash;

float RsTrashAddsMultiplier::GetValue(Action* action)
{
    if (PlayerbotAI::IsTank(bot) || PlayerbotAI::IsHeal(bot))
        return 1.0f;

    if (!RsTrashActive(botAI, bot))
        return 1.0f;

    if (dynamic_cast<CombatFormationMoveAction*>(action) || dynamic_cast<FollowAction*>(action))
        return 0.0f;

    return 1.0f;
}
