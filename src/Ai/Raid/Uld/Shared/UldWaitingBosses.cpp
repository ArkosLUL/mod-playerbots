/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "UldWaitingBosses.h"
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
    };
    return bosses;
}
