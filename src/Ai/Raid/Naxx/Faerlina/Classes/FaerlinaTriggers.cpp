/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FaerlinaTriggers.h"

#include "FaerlinaProbes.h"
#include "FaerlinaSpellIds.h"
#include "Playerbots.h"

bool FaerlinaTrigger::IsActive()
{
    Unit* boss = AI_VALUE2(Unit*, "find target", "grand widow faerlina");
    if (!boss)
    {
        return false;
    }
    return true;
}

bool FaerlinaFrenzyTrigger::IsActive()
{
    Unit* boss = AI_VALUE2(Unit*, "find target", "grand widow faerlina");
    if (!boss)
    {
        return false;
    }

    NaxxFaerlina::NoteBoss(boss);

    // Only relevant during the actual encounter.
    if (!bot->IsInCombat() && !boss->IsInCombat())
    {
        return false;
    }

    // Frenzy is handled either via a sacrifice (Widow's Embrace) or by removing the enrage.
    if (boss->HasAura(NaxxSpellIds::FaerlinaWidowsEmbrace))
    {
        return false;
    }

    return boss->HasAura(NaxxSpellIds::FaerlinaFrenzy);
}
