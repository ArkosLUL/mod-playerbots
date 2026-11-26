/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenState.h"

#include <algorithm>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"

namespace IccBloodQueen
{
RaidInstanceState<BqlState> bqlStates;

bool InShadow(BqlState const& st, Position const& pos, float reach)
{
    return std::any_of(st.shadows.begin(), st.shadows.end(),
                       [&](Position const& shadow) { return shadow.GetExactDist2d(pos) < reach; });
}

TankRole RoleOf(BqlState const& st, Player* bot)
{
    auto const itr = st.tank.find(bot->GetGUID());
    return itr != st.tank.end() ? static_cast<TankRole>(itr->second) : TankRole::None;
}

BqlState* LiveState(PlayerbotAI* botAI, Creature** queen)
{
    Creature* boss = GetBqlQueen(botAI);
    if (queen)
        *queen = boss;

    return boss ? bqlStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
}

Player* MainTank(BqlState const& st, Player* bot)
{
    Player* main = st.mainTank ? ObjectAccessor::GetPlayer(*bot, st.mainTank) : nullptr;
    return main && main->IsAlive() && IccSameInstance(bot, main) ? main : nullptr;
}
}
