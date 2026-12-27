/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Creature.h"
#include "HeiganClock.h"
#include "HeiganDance.h"
#include "HeiganFight.h"
#include "HeiganStateWrite.h"
#include "HeiganSupport.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxHeigan
{
namespace
{
void UpdateHolder(HeiganEncounterState& state, Player* bot, uint32 now)
{
    Unit* victim = ViewOf(bot).boss->GetVictim();
    state.holder = victim ? victim->GetGUID() : ObjectGuid::Empty;
    if (!state.tankHeldMs && victim && victim == BossTank(bot))
        state.tankHeldMs = now;

    UpdateLead(state.lead, bot, ViewOf(bot).boss, BossTank(bot), getMSTimeDiff(state.fightStartMs, now));
}
}

void TickHeigan(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsAlive() || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    if (!Fighting(bot))
        return;

    HeiganEncounterState& state = heiganStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!state.fightStartMs)
        state.fightStartMs = now;
    state.refreshedMs = now;

    if (state.sharedTick != WorldTick())
    {
        state.sharedTick = WorldTick();
        UpdateClock(state, ViewOf(bot).boss, now);
        UpdateHolder(state, bot, now);
        UpdatePack(state, bot, now);
        UpdateFever(state, bot);
        UpdateBurst(state, bot, now);
    }

    KeepLead(state.lead, bot, ViewOf(bot).boss);
    NoteJob(bot);
}
}
