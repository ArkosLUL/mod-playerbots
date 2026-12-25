/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RazuviousTriggers.h"

#include "Playerbots.h"
#include "RaidDifficulty.h"

bool RazuviousTankTrigger::IsActive()
{
    if (!IsRaid25Man(bot))
    {
        return helper.UpdateBossAI() && PlayerbotAI::IsTank(bot);
    }
    return helper.UpdateBossAI() && bot->getClass() == CLASS_PRIEST;
}

bool RazuviousNontankTrigger::IsActive()
{
    if (!IsRaid25Man(bot))
    {
        return helper.UpdateBossAI() && !(PlayerbotAI::IsTank(bot));
    }
    return helper.UpdateBossAI() && !(bot->getClass() == CLASS_PRIEST);
}
