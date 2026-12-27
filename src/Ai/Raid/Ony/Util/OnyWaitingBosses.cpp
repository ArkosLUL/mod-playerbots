/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "OnyWaitingBosses.h"
#include "OnyData.h"
#include <cmath>

RaidWaitingBosses const& OnyWaitingBosses()
{
    using RaidPrePullSchedule::Step;
    using RaidPrePullSchedule::StepBit;

    static RaidWaitingBosses const bosses = {
        {.entry = OnyHelpers::NpcId::Onyxia,
         .leaderRange = 70.0f,
         .stepsOff = StepBit(Step::Totems),
         .facing = static_cast<float>(M_PI)},
    };
    return bosses;
}
