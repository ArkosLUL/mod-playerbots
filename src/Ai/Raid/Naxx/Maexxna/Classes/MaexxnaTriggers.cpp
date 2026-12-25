/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MaexxnaTriggers.h"

#include "Group.h"
#include "MaexxnaProbes.h"
#include "MaexxnaSpellIds.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "Playerbots.h"

bool MaexxnaTrigger::IsActive()
{
    Unit* boss = AI_VALUE2(Unit*, "find target", "maexxna");
    if (!boss)
    {
        return false;
    }
    NaxxMaexxna::NoteBoss(boss);
    return !PlayerbotAI::IsTank(bot);
}

bool MaexxnaWebWrapTrigger::IsActive()
{
    Unit* boss = AI_VALUE2(Unit*, "find target", "maexxna");
    if (!boss)
    {
        return false;
    }

    // Only relevant during the actual encounter.
    if (!bot->IsInCombat() && !boss->IsInCombat())
    {
        return false;
    }

    // Prefer ranged DPS/casters to break cocoons with minimal movement.
    if (PlayerbotAI::IsTank(bot) || PlayerbotAI::IsHeal(bot) || !PlayerbotAI::IsRanged(bot))
    {
        return false;
    }

    // If any member is web-wrapped, we want to break it.
    if (Group* group = bot->GetGroup())
    {
        for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
        {
            Player* member = ref->GetSource();
            if (!member || !member->IsAlive())
                continue;

            if (member->HasAura(NaxxSpellIds::MaexxnaWebWrapStun))
                return true;
        }
    }

    // Or if the cocoon NPC exists in our target list.
    GuidVector targets = AI_VALUE(GuidVector, "possible targets no los");
    for (ObjectGuid const& guid : targets)
    {
        Unit* unit = botAI->GetUnit(guid);
        if (unit && unit->GetEntry() == NaxxSpellIds::MaexxnaWebWrapEntry)
            return true;
    }

    return false;
}

bool MaexxnaSpiderlingsTrigger::IsActive()
{
    Unit* boss = AI_VALUE2(Unit*, "find target", "maexxna");
    if (!boss)
        return false;

    if (!bot->IsInCombat() && !boss->IsInCombat())
        return false;

    if (!PlayerbotAI::IsTank(bot) || PlayerbotAI::IsMainTank(bot))
        return false;

    GuidVector attackers = AI_VALUE(GuidVector, "attackers");
    for (ObjectGuid const& guid : attackers)
    {
        Unit* unit = botAI->GetUnit(guid);
        if (unit && unit->GetEntry() == NaxxSpellIds::MaexxnaSpiderlingEntry)
            return true;
    }

    return false;
}
