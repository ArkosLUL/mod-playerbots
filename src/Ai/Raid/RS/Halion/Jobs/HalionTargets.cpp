/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionTargets.h"

#include "Creature.h"
#include "HalionCommon.h"
#include "HalionThreat.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "RaidDirectTargeting.h"

namespace RsHalion
{
namespace
{
bool IsHalionEnemy(Unit* unit)
{
    switch (unit->GetEntry())
    {
        case NPC_HALION:
        case NPC_TWILIGHT_HALION:
        case NPC_LIVING_INFERNO:
        case NPC_LIVING_EMBER:
            return true;
        default:
            return false;
    }
}
}

Unit* GetHalionTarget(PlayerbotAI* botAI)
{
    if (!IsHalionTargetOwned(botAI))
        return nullptr;

    Player* bot = botAI->GetBot();
    Unit* skull = GetRaidHumanSkull(botAI, &IsHalionEnemy);
    if (skull && skull->InSamePhase(bot))
        return skull;

    Creature* dragon = GetHalionHeldDragon(botAI) ? nullptr : DragonUnit(*LiveState(botAI), bot);
    return dragon && bot->IsValidAttackTarget(dragon) ? dragon : nullptr;
}

bool IsHalionTargetOwned(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return LiveState(botAI) && IsDutyBot(bot) && !IsHealer(bot);
}
}
