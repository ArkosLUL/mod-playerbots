/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FrostGiantState.h"

#include "FrostGiantStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace IccFrostGiant
{
namespace
{
constexpr uint32 RFG_STATE_STALE_MS = 1000;
}

RaidInstanceState<RfgState> sRfgState;

RfgState const* LiveState(PlayerbotAI* botAI)
{
    if (!RfgGiant(botAI))
        return nullptr;

    RfgState const* state = sRfgState.Find(botAI->GetBot()->GetInstanceId());
    if (!state || !state->updatedMs || getMSTimeDiff(state->updatedMs, getMSTime()) > RFG_STATE_STALE_MS)
        return nullptr;

    return state;
}
}
