/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionTanks.h"

#include "Log.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SartharionState.h"
#include "SharedDefines.h"

namespace OsSartharion
{
bool MainTankDragDone(Player* bot)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    return state && state->mainTankDragged;
}

uint32 MainTankDragArrivedMs(Player* bot)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    return state ? state->mainTankDragArrivedMs : 0;
}

uint32 MainTankDragStartedMs(Player* bot)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    return state ? state->mainTankDragStartedMs : 0;
}

Unit* DemoralizeTargetFor(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_WARRIOR || !PlayerbotAI::IsMainTank(bot) || !OnThePlatform(bot) ||
        !SartharionEncounterActive(bot))
        return nullptr;

    Unit* boss = GetSartharion(bot);
    if (!boss || boss->GetVictim() != bot || !bot->IsWithinMeleeRange(boss) ||
        boss->GetMaxNegativeAuraModifier(SPELL_AURA_MOD_ATTACK_POWER) < 0)
        return nullptr;

    return botAI->CanCastSpell("demoralizing shout", boss) ? boss : nullptr;
}

void WarnWithoutOffTank(SartharionEncounterState& state, Player* bot)
{
    if (state.offTankWarned || GetOffTank(bot))
        return;

    state.offTankWarned = true;
    LOG_WARN("playerbots", "Obsidian Sanctum: raid has no assist tank, every off-tank behaviour stays inactive");
}
}
