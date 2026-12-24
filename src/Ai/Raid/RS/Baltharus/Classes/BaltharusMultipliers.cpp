/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BaltharusMultipliers.h"

#include "BaltharusActions.h"
#include "Group.h"
#include "Playerbots.h"
#include "RSShared.h"

using namespace RsBaltharus;

float RsBaltharusBrandSafeMultiplier::GetValue(Action* action)
{
    if (PlayerbotAI::IsTank(bot) || !bot->HasAura(SPELL_ENERVATING_BRAND))
        return 1.0f;

    Group* group = bot->GetGroup();
    if (!group)
        return 1.0f;

    if (RsIsAoeDamageAction(action))
        return 0.0f;

    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (member && member != bot && member->IsAlive() &&
            member->GetExactDist2d(bot) < RS_BALTHARUS_BRAND_RANGE)
            return 1.0f;
    }

    if (dynamic_cast<MovementAction*>(action) && !dynamic_cast<RsBaltharusBrandAction*>(action))
        return 0.0f;

    return 1.0f;
}
