/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FourHorsemenTriggers.h"

#include "FourHorsemenProbes.h"
#include "NaxxRedirectThreat.h"

bool FourhorsemanRedirectThreatTrigger::IsActive()
{
    if (!NaxxCanRedirectThreat(bot))
    {
        return false;
    }
    if (!helper.IsEncounterUp())
    {
        return false;
    }
    // Attractors have a corner to reach and a rotation to keep; nothing they do belongs on a tank.
    if (helper.IsAttracter(bot))
    {
        return false;
    }
    // Pull only. Once the attractor rotation starts, the horsemen change hands and a redirect
    // lands on the wrong player.
    return helper.JustStartCombat();
}

bool HorsemanAttractorsTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
    {
        return false;
    }
    NaxxFourHorsemen::NoteBosses(helper.GetZeliek(), helper.GetBlaumeux());
    return helper.IsAttracter(bot);
}

bool HorsemanExceptAttractorsTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
    {
        return false;
    }
    return !helper.IsAttracter(bot);
}
