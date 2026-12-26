/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThaddiusTriggers.h"

#include "NaxxRedirectThreat.h"
#include "ThaddiusProbes.h"

bool ThaddiusRedirectThreatTrigger::IsActive()
{
    if (!NaxxCanRedirectThreat(bot) || !bot->IsInCombat())
    {
        return false;
    }
    if (!helper.UpdateBossAI())
    {
        return false;
    }

    if (helper.IsPhasePet())
    {
        // Pull only - after that both pets stay parked on their tanks.
        Unit* pet = helper.GetAssignedPetForBot();
        return pet && pet->GetHealthPct() > NAXX_PULL_HEALTH_PCT;
    }

    // The transition and the first seconds after Thaddius stands up are one fresh pull: he
    // activates with an empty threat table.
    Unit* boss = helper.GetBoss();
    return boss && boss->GetHealthPct() > NAXX_PULL_HEALTH_PCT;
}

bool ThaddiusPrepullSplitTrigger::IsActive() { return helper.IsPrepullStagingUsable(); }

bool ThaddiusPhasePetTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
    {
        return false;
    }
    return helper.IsPhasePet();
}

bool ThaddiusPhaseTransitionTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
    {
        return false;
    }
    NaxxThaddius::NoteBoss(helper);
    return helper.IsPhaseTransition();
}

bool ThaddiusPhaseThaddiusTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
    {
        return false;
    }
    return helper.IsPhaseThaddius();
}
