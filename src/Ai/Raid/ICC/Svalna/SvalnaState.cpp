/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SvalnaState.h"

#include "Player.h"
#include "PlayerbotAI.h"

namespace IccSvalna
{
RaidInstanceState<SsState> ssStates;

SsState* LiveState(PlayerbotAI* botAI)
{
    return IsSsLive(botAI) ? ssStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
}
}
