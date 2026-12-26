/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KelthuzadTriggers.h"

#include "KelthuzadProbes.h"
#include "KelthuzadSpellIds.h"
#include "Player.h"

bool KelthuzadTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
        return false;

    NaxxKelthuzad::NoteBoss(helper);
    return true;
}

bool KelthuzadShadowFissureTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
    {
        return false;
    }

    Unit* fissure = helper.GetNearestShadowFissure();
    return fissure && bot->IsWithinDistInMap(fissure, KelthuzadBossHelper::FISSURE_DANGER_RADIUS);
}

bool KelthuzadChainsTrigger::IsActive()
{
    if (!KelthuzadBossHelper::CanCycloneChained(bot))
    {
        return false;
    }

    if (!helper.UpdateBossAI())
    {
        return false;
    }

    Player* chained = helper.GetPlayerWithAura(NaxxSpellIds::ChainsOfKelthuzad);
    return chained && chained != bot;
}
