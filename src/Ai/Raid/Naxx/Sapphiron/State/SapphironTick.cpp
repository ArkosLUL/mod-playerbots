/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SapphironChill.h"
#include "SapphironFlight.h"
#include "SapphironStands.h"
#include "SapphironState.h"
#include "SapphironStateWrite.h"
#include "SapphironSupport.h"
#include "Timer.h"

namespace NaxxSapphiron
{
void TickSapphiron(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsAlive() || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    FightView const& view = ViewOf(bot);
    if (!view.boss)
        return;

    SapphironEncounterState& state = sapphironStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!state.fightStartMs)
        state.fightStartMs = now;
    state.refreshedMs = now;

    if (state.sharedTick != WorldTick())
    {
        state.sharedTick = WorldTick();
        Unit* victim = view.boss->GetVictim();
        state.holder = victim ? victim->GetGUID() : ObjectGuid::Empty;
        UpdateLead(state.lead, bot, view.boss, TankAt(view.tanks, 0), getMSTimeDiff(state.fightStartMs, now));
        UpdateChills(state, bot);
        UpdateFlight(state, bot, now);
        UpdateRaidSaver(state, bot);
    }

    KeepLead(state.lead, bot, view.boss);
    UpdateChillStep(state, bot);
    NoteDuty(bot);
}
}
