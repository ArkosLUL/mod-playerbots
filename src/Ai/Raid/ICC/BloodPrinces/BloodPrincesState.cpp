/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesState.h"

#include <algorithm>

#include "Player.h"
#include "PlayerbotAI.h"

namespace IccBloodPrinces
{
RaidInstanceState<BpcState> bpcStates;

bool InVortex(BpcState const& st, Position const& pos, float reach)
{
    return std::any_of(st.vortices.begin(), st.vortices.end(),
                       [&](Position const& vortex) { return vortex.GetExactDist2d(pos) < reach; });
}

BpcState* LiveState(PlayerbotAI* botAI, Creature** valanar)
{
    Creature* boss = GetBpcValanar(botAI);
    if (valanar)
        *valanar = boss;

    return boss ? bpcStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
}

uint8 OwnedBy(BpcState const& st, Player* bot)
{
    auto const itr = st.tank.find(bot->GetGUID());
    return itr != st.tank.end() ? itr->second : 0;
}
}
