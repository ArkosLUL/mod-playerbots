/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionAddsTriggers.h"

#include "HalionAdds.h"
#include "HalionCommon.h"
#include "HalionPhysical.h"
#include "Playerbots.h"

using namespace RsHalion;

bool RsHalionAddsTrigger::IsActive()
{
    if (RsHalionInTwilight(bot))
        return false;

    if (PlayerbotAI::IsTank(bot) || PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsMelee(bot))
        return false;

    if (RsHalionHasCombustion(bot))
        return false;

    if (!RsHalionEngaged(botAI))
        return false;

    return RsHalionAnyAddAlive(botAI);
}

bool RsHalionAddTankTrigger::IsActive()
{
    if (!RsHalionEngaged(botAI))
        return false;

    return RsHalionTanksAdds(botAI, bot);
}
