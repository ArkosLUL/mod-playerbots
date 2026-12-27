/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "Aq40WaitingBosses.h"
#include "Aq40Helpers.h"

RaidWaitingBosses const& Aq40WaitingBosses()
{
    static RaidWaitingBosses const bosses = {
        {.entry = Aq40Helpers::Id(Aq40Helpers::Aq40Npcs::NPC_VEKNILASH), .noCountdown = true},
        {.entry = Aq40Helpers::Id(Aq40Helpers::Aq40Npcs::NPC_VEKLOR), .noCountdown = true},
        {.entry = Aq40Helpers::Id(Aq40Helpers::Aq40Npcs::NPC_EYE_OF_CTHUN), .noCountdown = true},
    };
    return bosses;
}
