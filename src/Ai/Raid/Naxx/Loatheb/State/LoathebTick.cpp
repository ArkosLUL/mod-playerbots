/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Creature.h"
#include "LoathebAura.h"
#include "LoathebDoom.h"
#include "LoathebSpores.h"
#include "LoathebStands.h"
#include "LoathebStateWrite.h"
#include "LoathebTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxLoatheb
{
void TickLoatheb(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsAlive() || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    if (!Fighting(bot))
        return;

    LoathebEncounterState& state = loathebStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!state.fightStartMs)
        state.fightStartMs = now;
    state.refreshedMs = now;

    if (state.sharedTick != WorldTick())
    {
        state.sharedTick = WorldTick();
        Unit* victim = ViewOf(bot).boss->GetVictim();
        state.holder = victim ? victim->GetGUID() : ObjectGuid::Empty;
        UpdateSeats(state, bot);
        UpdateSpores(state, bot, now);
        UpdateAura(state, bot, now);
        UpdateDoom(state, bot, now);
        UpdateBurst(state, bot);
        CallHumanTank(bot);
    }

    LeaveIceBlock(bot);
    NoteJob(bot);
}
}
