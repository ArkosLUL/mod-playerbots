/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionPhysicalTriggers.h"

#include "HalionAdds.h"
#include "HalionCommon.h"
#include "HalionPhysical.h"
#include "Playerbots.h"

using namespace RsHalion;

bool RsHalionStartPositionTrigger::IsActive()
{
    Unit* boss = RsHalionPhase1Boss(botAI);
    if (!boss || !boss->HealthAbovePct(98) || !boss->IsInCombat())
        return false;

    return RsHalionBossTank(botAI) != bot;
}

bool RsHalionCombustionTrigger::IsActive()
{
    if (RsHalionInTwilight(bot))
        return false;

    Unit* boss = RsHalionAnyPhysicalBoss(botAI);
    if (!boss || !boss->IsInCombat())
        return false;

    if (RsHalionBossTank(botAI) == bot)
        return false;

    bool const returning = RsHalionCombustionReturning(bot);
    return RsHalionHasCombustion(bot) || returning;
}

bool RsHalionMeteorTrigger::IsActive()
{
    if (RsHalionInTwilight(bot))
        return false;

    if (PlayerbotAI::IsTank(bot) && !RsHalionAssistTankAsMelee(botAI))
        return false;

    Unit* boss = RsHalionAnyPhysicalBoss(botAI);
    if (!boss || !boss->IsInCombat())
        return false;

    if (RsHalionHasCombustion(bot))
        return false;

    return RsHalionMeteorShouldRally(bot);
}

bool RsHalionTankPositionTrigger::IsActive()
{
    if (RsHalionInTwilight(bot))
        return false;

    Unit* boss = RsHalionAnyPhysicalBoss(botAI);
    if (!boss || !boss->IsInCombat())
        return false;

    return RsHalionBossTank(botAI) == bot;
}

bool RsHalionAvoidConesTrigger::IsActive()
{
    if (RsHalionInTwilight(bot))
        return false;

    if (PlayerbotAI::IsTank(bot) && !RsHalionAssistTankAsMelee(botAI))
        return false;

    Unit* boss = RsHalionAnyPhysicalBoss(botAI);
    return boss != nullptr && boss->IsInCombat();
}
