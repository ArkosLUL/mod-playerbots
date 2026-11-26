/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SvalnaState.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "SvalnaStateWrite.h"
#include "Timer.h"

namespace IccSvalna
{
RaidInstanceState<SsState> ssStates;

SsState const* LiveState(PlayerbotAI* botAI)
{
    if (!IsSsLive(botAI))
        return nullptr;

    SsState const* st = ssStates.Find(botAI->GetBot()->GetInstanceId());
    return st && st->scanned && getMSTimeDiff(st->scanMs, getMSTime()) <= STATE_STALE_MS ? st : nullptr;
}
}
