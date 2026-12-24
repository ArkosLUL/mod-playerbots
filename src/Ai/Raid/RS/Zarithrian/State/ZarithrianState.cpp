/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ZarithrianState.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "ZarithrianStateWrite.h"

namespace RsZarithrian
{
RaidInstanceState<ZarithrianState> zarithrianStates;

void ResetZarithrian(PlayerbotAI* botAI) { zarithrianStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
