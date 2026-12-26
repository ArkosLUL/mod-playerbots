/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCWaitingBosses.h"
#include "FestergutStands.h"

RaidWaitingBosses const& IccWaitingBosses()
{
    static RaidWaitingBosses const bosses = {
        {.entry = IccFestergut::NPC_FG_FESTERGUT,
         .leaderRange = 60.0f,
         .ownPlaceReady = &IccFestergut::IsFgOpeningPlaced},
    };
    return bosses;
}
