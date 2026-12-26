/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "ThaddiusCharges.h"
#include "ThaddiusSplit.h"
#include "ThaddiusState.h"
#include "ThaddiusStateWrite.h"
#include "Timer.h"

namespace NaxxThaddius
{
void TickThaddius(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsAlive() || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    FightView const& view = ViewOf(bot);
    if (!view.boss)
        return;

    ThaddiusEncounterState& state = thaddiusStates.For(bot->GetInstanceId());
    state.refreshedMs = getMSTime();
    if (state.sharedTick != WorldTick())
    {
        state.sharedTick = WorldTick();
        Unit* victim = view.boss->GetVictim();
        state.phase = view.phase;
        state.holder = victim ? victim->GetGUID() : ObjectGuid::Empty;
        UpdateSplit(state, bot);
        UpdateCharges(state, bot);
    }

    KeepHold(bot);
    NoteCamp(bot);
}
}
