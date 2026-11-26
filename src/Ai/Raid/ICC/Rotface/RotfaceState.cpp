/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceState.h"

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"

namespace IccRotface
{
RaidInstanceState<RfState> rfStates;

RfState* LiveState(PlayerbotAI* botAI, Creature** boss)
{
    Creature* rotface = GetRfBoss(botAI);
    if (boss)
        *boss = rotface;

    return rotface ? rfStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
}
}
