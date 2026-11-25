/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCSindragosaDrakesState.h"

#include "ICCSindragosaDrakesCommon.h"
#include "ICCSindragosaDrakesStateWrite.h"
#include "Player.h"
#include "PlayerbotAI.h"

namespace IccSindragosa
{
RaidInstanceState<DrakeState> drakeStates;

uint8 OwnedIndex(DrakeState const& st, Player* bot)
{
    auto const itr = st.tank.find(bot->GetGUID());
    return itr != st.tank.end() && itr->second >= 1 && itr->second <= DRAKE_COUNT ? itr->second : 0;
}

DrakeState const* LiveDrakes(PlayerbotAI* botAI)
{
    return IsSgDrakesLive(botAI) ? drakeStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
}
}
