/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubrekhanState.h"

#include "AnubrekhanFight.h"
#include "AnubrekhanStands.h"
#include "AnubrekhanStateWrite.h"
#include "AnubrekhanSwarm.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxAnubrekhan
{
void TickAnubrekhan(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsAlive() || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    FightView const& view = ViewOf(bot);
    if (!view.boss)
        return;

    AnubrekhanEncounterState& state = anubrekhanStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!state.fightStartMs)
        state.fightStartMs = now;
    state.refreshedMs = now;

    Unit* victim = view.boss->GetVictim();
    state.holder = victim ? victim->GetGUID() : ObjectGuid::Empty;

    UpdateSwarm(state, bot);
    UpdateSlot(state, bot);
    NoteDuty(bot);
}
}
