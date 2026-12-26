/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Creature.h"
#include "NaxxHold.h"
#include "NothBlink.h"
#include "NothStands.h"
#include "NothStateWrite.h"
#include "NothSupport.h"
#include "NothTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxNoth
{
namespace
{
void UpdatePhase(NothEncounterState& state, FightView const& view, uint32 now)
{
    Phase const phase = view.balcony ? Phase::Balcony : Phase::Ground;
    if (state.phase.Get() == phase)
        return;

    state.phase = phase;
    state.phaseMs = now;
    StartBlinkClock(state, view.boss, now);
    if (view.balcony)
        state.balconies = state.balconies.Get() + 1;
}
}

void TickNoth(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsAlive() || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    if (!Fighting(bot))
        return;

    NothEncounterState& state = nothStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!state.fightStartMs)
        state.fightStartMs = now;
    state.refreshedMs = now;

    if (state.sharedTick != WorldTick())
    {
        state.sharedTick = WorldTick();
        FightView const& view = ViewOf(bot);
        Unit* victim = view.boss->GetVictim();
        state.holder = victim ? victim->GetGUID() : ObjectGuid::Empty;
        UpdatePhase(state, view, now);
        UpdateBlink(state, bot, now);
        UpdateCurses(state, bot);
        UpdateKicks(state, bot, now);
        UpdateBurst(state, view, now);
    }

    if (HoldsFire(bot))
        StopDamage(bot, ViewOf(bot).boss);
    NoteJob(bot);
}
}
