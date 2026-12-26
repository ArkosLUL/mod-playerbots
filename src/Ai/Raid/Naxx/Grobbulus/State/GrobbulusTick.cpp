/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Creature.h"
#include "GrobbulusInjections.h"
#include "GrobbulusStands.h"
#include "GrobbulusStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxGrobbulus
{
void TickGrobbulus(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsAlive() || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    if (!Fighting(bot))
        return;

    GrobbulusEncounterState& state = grobbulusStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!state.fightStartMs)
        state.fightStartMs = now;
    state.refreshedMs = now;

    if (state.sharedTick != WorldTick())
    {
        state.sharedTick = WorldTick();
        Unit* victim = ViewOf(bot).boss->GetVictim();
        state.holder = victim ? victim->GetGUID() : ObjectGuid::Empty;
        UpdateStop(state, bot);
        UpdateBrake(state, bot);
        UpdateInjections(state, bot);
    }
    KeepBrake(bot);
}
}
