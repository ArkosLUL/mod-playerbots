/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaState.h"

#include "Player.h"
#include "PlayerbotAI.h"

namespace IccValithria
{
RaidInstanceState<VdState> vdStates;
RaidInstanceState<std::unordered_set<ObjectGuid>> vdRtiChecked;

VdState* LiveState(PlayerbotAI* botAI, Creature** valithria)
{
    Creature* her = IsVdLive(botAI) ? GetVdValithria(botAI) : nullptr;
    if (valithria)
        *valithria = her;

    return her ? vdStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
}
}
