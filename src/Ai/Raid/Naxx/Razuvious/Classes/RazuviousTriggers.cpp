/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RazuviousTriggers.h"

#include "Playerbots.h"
#include "RaidDifficulty.h"
#include "RazuviousProbes.h"

bool RazuviousTankTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
        return false;

    NaxxRazuvious::NoteBoss(helper.GetBoss());
    return IsRaid25Man(bot) ? bot->getClass() == CLASS_PRIEST : PlayerbotAI::IsTank(bot);
}

bool RazuviousNontankTrigger::IsActive()
{
    if (!IsRaid25Man(bot))
    {
        return helper.UpdateBossAI() && !(PlayerbotAI::IsTank(bot));
    }
    return helper.UpdateBossAI() && !(bot->getClass() == CLASS_PRIEST);
}
