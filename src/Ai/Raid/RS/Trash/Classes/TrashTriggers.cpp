/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TrashTriggers.h"

#include "Playerbots.h"
#include "TrashCommon.h"

using namespace RsTrash;

bool RsTrashAddsTrigger::IsActive()
{
    if (PlayerbotAI::IsTank(bot) || PlayerbotAI::IsHeal(bot))
        return false;

    return RsTrashActive(botAI, bot);
}

bool RsTrashMainTankTrigger::IsActive()
{
    if (!PlayerbotAI::IsMainTank(bot))
        return false;

    return RsTrashActive(botAI, bot);
}

bool RsTrashAssistTankTrigger::IsActive()
{
    if (!PlayerbotAI::IsAssistTank(bot))
        return false;

    return RsTrashActive(botAI, bot);
}

bool RsTrashRangedTrigger::IsActive()
{
    if (PlayerbotAI::IsTank(bot))
        return false;

    if (!PlayerbotAI::IsRanged(bot) && !PlayerbotAI::IsHeal(bot))
        return false;

    return RsTrashActive(botAI, bot);
}

bool RsTrashMeleeFlankTrigger::IsActive()
{
    if (PlayerbotAI::IsTank(bot) || PlayerbotAI::IsHeal(bot) || !PlayerbotAI::IsMelee(bot))
        return false;

    return RsTrashActive(botAI, bot);
}
