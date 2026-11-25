/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCFestergutState.h"

#include "Creature.h"
#include "ICCFestergutStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"

namespace IccFestergut
{
RaidInstanceState<FgState> fgStates;

FgState const* LiveState(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    return bot && bot->GetInstanceId() && GetFgBoss(botAI) ? fgStates.Find(bot->GetInstanceId()) : nullptr;
}

Position const& ActiveFarAnchor(FgState const& state) { return ICC_FG_FAR_ANCHORS[state.farAnchor.Get() == 2 ? 1 : 0]; }

void NoteFgTankDefensive(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = GetFgBoss(botAI);
    FgState* state = boss && bot->GetInstanceId() ? fgStates.Find(bot->GetInstanceId()) : nullptr;
    if (state && boss->GetVictim() == bot && BlightStacks(boss) >= FG_BLIGHT_MINOR)
        state->minorSpent[bot->GetGUID()] = state->blightCycle;
}
}
