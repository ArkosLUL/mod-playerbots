/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrState.h"

#include "TwinValkyrStateWrite.h"

namespace ToCTwinValkyr
{
RaidInstanceState<TwinValkyrState> twinStates;

TwinValkyrState const* StateOf(Player* bot)
{
    bool const inside = bot->IsInWorld() && bot->GetMapId() == TRIAL_OF_THE_CRUSADER_MAP_ID && bot->GetInstanceId();
    return inside ? twinStates.Find(bot->GetInstanceId()) : nullptr;
}

TwinValkyrMine& MineOf(Player* bot) { return twinStates.For(bot->GetInstanceId()).mine[bot->GetGUID()]; }
}
