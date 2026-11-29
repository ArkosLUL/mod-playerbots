/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionWindows.h"

#include "Player.h"
#include "SartharionDrakes.h"
#include "SartharionState.h"
#include "Unit.h"

namespace OsSartharion
{
bool SartharionDamageImmune(Player* bot)
{
    Unit* boss = GetSartharion(bot);
    return boss && boss->HasAura(SpellId::GiftOfTwilightFire);
}

bool SartharionBurstWindowOpen(Player* bot)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    return state && state->burstWindowOpen;
}

bool MainTankCooldownWindowOpen(Player* bot)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    return (state && state->tankCooldownWindowOpen) || bot->GetHealthPct() < MAIN_TANK_COOLDOWN_PANIC_PCT;
}

void UpdateSartharionWindows(SartharionEncounterState& state, Player* bot)
{
    bool const burst = state.burstWindowOpen || LandedShadron(bot) || ShadronGone(bot);
    state.burstWindowOpen = burst;

    bool tankCooldown = state.tankCooldownWindowOpen;
    if (!tankCooldown)
    {
        if (Unit* shadron = LandedShadron(bot))
            tankCooldown = shadron->GetHealthPct() <= MAIN_TANK_COOLDOWN_SHADRON_PCT;
        else
            tankCooldown = ShadronGone(bot);
    }
    state.tankCooldownWindowOpen = tankCooldown;
}
}
