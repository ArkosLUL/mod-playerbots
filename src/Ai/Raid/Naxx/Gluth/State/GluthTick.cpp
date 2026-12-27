/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Creature.h"
#include "GluthDecimate.h"
#include "GluthKiter.h"
#include "GluthSlows.h"
#include "GluthStands.h"
#include "GluthStateWrite.h"
#include "GluthTanks.h"
#include "GluthTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxGluth
{
void TickGluth(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsAlive() || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    if (!Fighting(bot))
        return;

    GluthEncounterState& state = gluthStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!state.fightStartMs)
        state.fightStartMs = now;
    state.refreshedMs = now;

    if (state.sharedTick != WorldTick())
    {
        state.sharedTick = WorldTick();
        UpdateDecimate(state, bot);
        UpdateHolder(state, bot);
        UpdateKiters(state, bot);
        UpdateSlows(state, bot);
        UpdateMarks(state, bot);
    }

    KeepLead(state.lead, bot, ViewOf(bot).boss);
    NoteJob(bot);
}
}
