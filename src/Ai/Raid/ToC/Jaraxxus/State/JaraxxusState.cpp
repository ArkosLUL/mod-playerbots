/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JaraxxusState.h"

#include "JaraxxusStateWrite.h"

namespace ToCJaraxxus
{
RaidInstanceState<JaraxxusState> jaraxxusStates;

JaraxxusState const* StateOf(Player* bot)
{
    bool const inside = bot->IsInWorld() && bot->GetMapId() == TRIAL_OF_THE_CRUSADER_MAP_ID && bot->GetInstanceId();
    return inside ? jaraxxusStates.Find(bot->GetInstanceId()) : nullptr;
}

JaraxxusMine& MineOf(Player* bot) { return jaraxxusStates.For(bot->GetInstanceId()).mine[bot->GetGUID()]; }

bool Finishing(Player* bot)
{
    JaraxxusState const* state = StateOf(bot);
    return state && state->finish.Get();
}
}
