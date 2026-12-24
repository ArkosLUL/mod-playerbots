/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SavianaCommon.h"

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "SavianaState.h"

namespace RsSaviana
{
Creature* GetSaviana(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    SavianaState const* state = StateOf(bot);
    Creature* boss = state ? RsMiniboss::CreatureOf(bot, state->boss) : nullptr;
    return boss && boss->IsInCombat() ? boss : nullptr;
}

bool IsSavianaLive(PlayerbotAI* botAI) { return GetSaviana(botAI) != nullptr; }

bool IsSavianaAirborne(PlayerbotAI* botAI)
{
    SavianaState const* state = StateOf(botAI->GetBot());
    return state && state->phase.Get() == SAV_PHASE_AIR;
}

bool IsSavianaUnit(Unit* unit)
{
    return unit && (unit->GetEntry() == NPC_SAVIANA_RAGEFIRE || RsMiniboss::IsCharscale(unit));
}
}
