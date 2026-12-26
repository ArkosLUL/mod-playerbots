/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Creature.h"
#include "FourHorsemenBaiters.h"
#include "FourHorsemenFight.h"
#include "FourHorsemenSpread.h"
#include "FourHorsemenStands.h"
#include "FourHorsemenState.h"
#include "FourHorsemenStateWrite.h"
#include "FourHorsemenTanks.h"
#include "FourHorsemenZones.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace NaxxFourHorsemen
{
namespace
{
ObjectGuid VictimOf(Creature* boss)
{
    Unit* victim = boss ? boss->GetVictim() : nullptr;
    return victim ? victim->GetGUID() : ObjectGuid::Empty;
}

void UpdateFight(HorsemenState& state, Player* bot, uint32 now)
{
    FightView const& view = ViewOf(bot);
    state.zeliek = VictimOf(view.sir);
    state.blaumeux = VictimOf(view.lady);
    if (view.stage == Stage::Zeliek && !state.zeliekSinceMs)
        state.zeliekSinceMs = now;

    UpdateTanks(state, bot, now);
    UpdateBaiters(state, bot);
    UpdateRests(state, bot);
    UpdateSlots(state, bot);
    UpdateHeap(state, bot);
}
}

void TickHorsemen(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsAlive() || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    if (!Fighting(bot))
        return;

    HorsemenState& state = horsemenStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!state.fightStartMs)
        state.fightStartMs = now;

    state.refreshedMs = now;
    if (state.sharedTick != WorldTick())
    {
        state.sharedTick = WorldTick();
        UpdateFight(state, bot, now);
    }

    UpdateStep(state, bot);
    NoteDuty(bot);
}
}
