/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FlameLeviathanState.h"

#include "Player.h"
#include "RaidInstanceState.h"
#include "Timer.h"
#include "Unit.h"

namespace UldFlameLeviathan
{
namespace
{
RaidInstanceState<FlameLeviathanState> flStates;
}

FlameLeviathanState& FlameLeviathanStateFor(Player* bot) { return flStates.For(bot->GetInstanceId()); }

void FlameLeviathanClaimVentChannel(Player* bot)
{
    if (bot)
        FlameLeviathanStateFor(bot).ventClaimedBy = bot->GetGUID();
}

void FlameLeviathanClaimSeat(Player* bot, Unit* demolisher)
{
    if (!bot || !demolisher)
        return;

    FlameLeviathanState& state = FlameLeviathanStateFor(bot);
    state.seatClaims.insert(bot->GetGUID());
    state.claimMs[bot->GetGUID()] = getMSTime();
    state.origin.Set(bot->GetGUID(), demolisher->GetGUID());
}

void FlameLeviathanTakeCrate(Player* bot, Unit* crate) { FlameLeviathanStateFor(bot).cratesTaken.insert(crate->GetGUID()); }
}
