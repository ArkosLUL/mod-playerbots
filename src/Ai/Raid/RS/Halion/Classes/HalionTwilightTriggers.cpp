/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionTwilightTriggers.h"

#include "HalionCommon.h"
#include "HalionTwilight.h"
#include "RSData.h"
#include "Playerbots.h"

using namespace RsHalion;

bool RsHalionCutterTrigger::IsActive()
{
    if (!RsHalionInTwilight(bot))
        return false;

    Unit* boss = RsHalionTwilightBoss(botAI);
    if (!boss)
        return false;

    return boss->FindNearestCreature(NPC_ORB_CARRIER, 200.0f) != nullptr;
}

bool RsHalionConsumptionTrigger::IsActive()
{
    if (!RsHalionInTwilight(bot))
        return false;

    if (!bot->HasAura(SPELL_MARK_OF_CONSUMPTION) && !bot->HasAura(SPELL_SOUL_CONSUMPTION))
        return false;

    return RsHalionTwilightBoss(botAI) != nullptr;
}

bool RsHalionHealConsumptionTrigger::IsActive()
{
    if (!PlayerbotAI::IsHeal(bot) || !RsHalionInTwilight(bot))
        return false;

    if (!RsHalionIsPhase3(botAI))
        return false;

    return RsHalionConsumptionHealTarget(botAI) != nullptr;
}

bool RsHalionP2TankPositionTrigger::IsActive()
{
    if (RsHalionTwilightTank(botAI) != bot || !RsHalionInTwilight(bot))
        return false;

    return RsHalionTwilightBoss(botAI) != nullptr;
}

bool RsHalionP2AvoidConesTrigger::IsActive()
{
    if (!RsHalionInTwilight(bot))
        return false;

    if (RsHalionTwilightTank(botAI) == bot)
        return false;

    return RsHalionTwilightBoss(botAI) != nullptr;
}
