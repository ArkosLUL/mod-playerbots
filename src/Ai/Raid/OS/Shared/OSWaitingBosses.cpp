/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "OSWaitingBosses.h"
#include "OSData.h"
#include "SartharionOpening.h"

RaidWaitingBosses const& OsWaitingBosses()
{
    using RaidPrePullSchedule::Step;
    using RaidPrePullSchedule::StepBit;

    static RaidWaitingBosses const bosses = {
        {.entry = ObsidianSanctum::NpcId::Sartharion,
         .leaderRange = 70.0f,
         .stepsOff = StepBit(Step::Army) | StepBit(Step::Totems) | StepBit(Step::MirrorImage),
         .facing = OsSartharion::RAID_WAITING_BEARING,
         .tankWalkHeld = "sartharion main tank hold",
         .opening = &OsSartharion::SartharionWaitingSpot},
    };
    return bosses;
}
