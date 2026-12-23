/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "OffensivePotionTrigger.h"

#include "BurstWindowStrategy.h"
#include "Creature.h"
#include "Playerbots.h"

bool OffensivePotionTrigger::IsActive()
{
    if (!sPlayerbotAIConfig.OffensivePotions || !PlayerbotAI::IsDps(bot) || !bot->IsInCombat())
    {
        holdState.Reset();
        return false;
    }

    // without this the action whispers "No items available" to the master every tick
    if (!AI_VALUE2(uint32, "item count", "offensive potion"))
    {
        holdState.Reset();
        return false;
    }

    Unit* target = AI_VALUE(Unit*, "current target");
    Creature* creature = target ? target->ToCreature() : nullptr;
    if (!creature || !(creature->IsDungeonBoss() || creature->isWorldBoss()))
    {
        holdState.Reset();
        return false;
    }

    if (NoTankCanHoldBoss(target))
    {
        holdState.Reset();
        return true;
    }

    return EncounterHelpers::TankHasHeldBoss(bot, target, holdState, POTION_HOLD_MS);
}
