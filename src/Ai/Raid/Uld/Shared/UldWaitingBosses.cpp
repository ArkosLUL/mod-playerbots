/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "UldWaitingBosses.h"
#include "HodirOpening.h"
#include "IgnisCommon.h"
#include "UldScripts.h"
#include "VezaxCommon.h"
#include "VezaxState.h"

RaidWaitingBosses const& UldWaitingBosses()
{
    using RaidPrePullSchedule::Step;
    using RaidPrePullSchedule::StepBit;

    static RaidWaitingBosses const bosses = {
        {.entry = UldVezax::NPC_VEZAX,
         .leaderRange = 90.0f,
         .stepsOff = StepBit(Step::Army),
         .facing = UldVezax::ULDUAR_VEZAX_ARC_ORIENTATION,
         .opening = &UldVezax::VezaxWaitingSpot},
        {.entry = NPC_HODIR,
         .leaderRange = 90.0f,
         .stepsOff = StepBit(Step::Totems),
         .facing = -RaidRows::RAID_PI / 2.0f,
         .opening = &UldHodir::HodirWaitingSpot},
        {.entry = UldIgnis::NPC_IGNIS,
         .leaderRange = 60.0f,
         .stepsOff = StepBit(Step::Totems),
         .facing = -RaidRows::RAID_PI / 2.0f},
    };
    return bosses;
}
