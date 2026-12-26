/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionTargets.h"

#include "Creature.h"
#include "HalionAdds.h"
#include "HalionCommon.h"
#include "HalionThreat.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "RaidDirectTargeting.h"
#include "Timer.h"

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

    HalionState const* state = LiveState(botAI);
    Creature* add = RealmOf(bot) == HalionRealm::Physical ? PickAdd(*state, bot, getMSTime()) : nullptr;
    if (add)
        return add;

    Creature* dragon = GetHalionHeldDragon(botAI) ? nullptr : DragonUnit(*state, bot);
    return dragon && bot->IsValidAttackTarget(dragon) ? dragon : nullptr;
}

Unit* GetHalionSwing(PlayerbotAI* botAI, Unit* target)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !target || DutyOf(*state, bot) != Duty::PhysicalTank || RealmOf(bot) != HalionRealm::Physical)
        return nullptr;

    Creature* dragon = DragonUnit(*state, bot);
    bool const holds = dragon && dragon->GetVictim() == bot && bot->IsValidAttackTarget(dragon) &&
                       bot->IsWithinMeleeRange(dragon);
    return holds ? dragon : target;
}

bool IsHalionTargetOwned(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return LiveState(botAI) && IsDutyBot(bot) && !IsHealer(bot);
}

bool IsHalionSwingApart(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !IsDutyBot(bot) || DutyOf(*state, bot) != Duty::PhysicalTank)
        return false;

    Creature* dragon = DragonUnit(*state, bot);
    return dragon && bot->GetVictim() == dragon;
}
}
