/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MimironState.h"

#include "Player.h"
#include "RaidInstanceState.h"

namespace UldMimiron
{
namespace
{
RaidInstanceState<MimironObsState> mimironObsStates;
RaidInstanceState<MimironFightState> mimironFightStates;
RaidInstanceState<std::unordered_map<ObjectGuid, uint32>> mimironFireDodges;
RaidInstanceState<MimironHandoverState> mimironHandoverStates;
}

MimironObsState& MimironObsStateFor(Player* bot) { return mimironObsStates.For(bot->GetInstanceId()); }

std::unordered_map<ObjectGuid, uint32>& MimironFireDodgesFor(Player* bot)
{
    return mimironFireDodges.For(bot->GetInstanceId());
}

MimironFightState& MimironFightStateFor(Player* bot) { return mimironFightStates.For(bot->GetInstanceId()); }

MimironHandoverState& MimironHandoverStateFor(Player* bot) { return mimironHandoverStates.For(bot->GetInstanceId()); }
}
