/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RazuviousControl.h"
#include "RazuviousFight.h"
#include "RazuviousStands.h"
#include "RazuviousState.h"
#include "RazuviousStateWrite.h"
#include "RazuviousSupport.h"
#include "RazuviousTargets.h"
#include "RazuviousTurns.h"
#include "Timer.h"

namespace NaxxRazuvious
{
namespace
{
constexpr uint32 DAMAGE_HOLD_MOST_MS = 20000;

bool Opens(RazuviousState const& state, Player* bot, uint32 now)
{
    bool const nobodyControls = !state.first.Get() && !state.second.Get() && !state.playerSeats.Get();
    return state.opened || ViewOf(bot).guard || nobodyControls ||
           getMSTimeDiff(state.fightStartMs, now) >= DAMAGE_HOLD_MOST_MS;
}

void UpdateFight(RazuviousState& state, Player* bot, uint32 now)
{
    Unit* victim = ViewOf(bot).boss->GetVictim();
    state.holder = victim ? victim->GetGUID() : ObjectGuid::Empty;
    if (ControlsStudies(bot))
    {
        UpdateControllers(state, bot);
        UpdateTurn(state, bot);
        UpdateHealers(state, bot);
    }
    state.opened = Opens(state, bot, now);
}
}

void TickRazuvious(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsAlive() || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    if (!Fighting(bot))
        return;

    RazuviousState& state = razuviousStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!state.fightStartMs)
        state.fightStartMs = now;

    state.refreshedMs = now;
    if (state.sharedTick != WorldTick())
    {
        state.sharedTick = WorldTick();
        UpdateFight(state, bot, now);
    }

    if (HoldsDamage(bot) && (!PlayerbotAI::IsTank(bot) || !RazuviousTarget(bot)))
        StopDamage(bot);

    NoteDuty(bot);
}
}
