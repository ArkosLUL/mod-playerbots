/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipState.h"

#include "Player.h"

namespace IccGunship
{
RaidInstanceState<GsbState> sGsbState;

GsbState* StateOf(Player* bot) { return bot->GetInstanceId() ? sGsbState.Find(bot->GetInstanceId()) : nullptr; }

GsbDuty DutyIn(GsbState const& state, Player* bot)
{
    auto const found = state.duty.find(bot->GetGUID());
    return found != state.duty.end() ? found->second : GsbDuty::None;
}
}
