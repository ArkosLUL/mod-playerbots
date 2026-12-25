/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesState.h"

#include <algorithm>

#include "BloodPrincesStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace IccBloodPrinces
{
namespace
{
constexpr uint32 STATE_STALE_MS = 1000;
}

RaidInstanceState<BpcState> bpcStates;

bool InVortex(BpcState const& st, Position const& pos, float reach)
{
    return std::any_of(st.vortices.begin(), st.vortices.end(),
                       [&](Position const& vortex) { return vortex.GetExactDist2d(pos) < reach; });
}

BpcState const* LiveState(PlayerbotAI* botAI)
{
    BpcState const* st = GetBpcValanar(botAI) ? bpcStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
    return st && st->scanned && getMSTimeDiff(st->scanMs, getMSTime()) <= STATE_STALE_MS ? st : nullptr;
}

BpcState const* OpeningState(PlayerbotAI* botAI)
{
    return GetBpcIdleValanar(botAI) ? bpcStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
}

BpcState const* StandState(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    return st ? st : OpeningState(botAI);
}

uint8 OwnedBy(BpcState const& st, Player* bot)
{
    auto const itr = st.tank.find(bot->GetGUID());
    return itr != st.tank.end() ? itr->second : 0;
}
}
