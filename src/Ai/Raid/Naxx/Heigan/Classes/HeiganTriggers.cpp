/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HeiganTriggers.h"

#include "Group.h"
#include "HeiganProbes.h"
#include "HeiganSpellIds.h"
#include "NaxxSpellIds.h"
#include "Player.h"
#include "Playerbots.h"

bool HeiganMeleeTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
        return false;

    NaxxHeigan::NoteBoss(helper);
    return !PlayerbotAI::IsRanged(bot);
}

bool HeiganRangedTrigger::IsActive() { return helper.UpdateBossAI() && PlayerbotAI::IsRanged(bot); }

bool HeiganDecrepitFeverTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
    {
        return false;
    }

    // Only relevant for dispellers; keep the check cheap and local.
    switch (bot->getClass())
    {
        case CLASS_PALADIN:
        case CLASS_PRIEST:
        case CLASS_SHAMAN:
            break;
        default:
            return false;
    }

    Group* group = bot->GetGroup();
    if (!group)
    {
        return false;
    }

    float range = botAI->GetRange("heal");
    for (GroupReference* gref = group->GetFirstMember(); gref; gref = gref->next())
    {
        Player* member = gref->GetSource();
        if (!member || !member->IsAlive())
        {
            continue;
        }
        if (!NaxxSpellIds::HasAnyAura(member, {NaxxSpellIds::DecrepitFever10, NaxxSpellIds::DecrepitFever25}))
        {
            continue;
        }
        if (bot->IsWithinDistInMap(member, range))
        {
            return true;
        }
    }
    return false;
}
