/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCWaitingBosses.h"
#include "BloodQueenCommon.h"
#include "BloodQueenOpening.h"
#include "FestergutStands.h"
#include "MarrowgarOpening.h"
#include "RotfaceCommon.h"
#include "RotfaceOpening.h"
#include <cmath>

RaidWaitingBosses const& IccWaitingBosses()
{
    using RaidPrePullSchedule::Step;
    using RaidPrePullSchedule::StepBit;

    static RaidWaitingBosses const bosses = {
        {.entry = IccMarrowgar::NPC_LORD_MARROWGAR,
         .leaderRange = 60.0f,
         .stepsOff = StepBit(Step::Totems),
         .facing = IccMarrowgar::LM_WAITING_RAID_BEARING,
         .opening = &IccMarrowgar::LmWaitingSpot},
        {.entry = IccFestergut::NPC_FG_FESTERGUT,
         .leaderRange = 60.0f,
         .stepsOff = StepBit(Step::Army),
         .ownPlaceReady = &IccFestergut::IsFgOpeningPlaced},
        {.entry = IccRotface::NPC_RF_ROTFACE,
         .leaderRange = 60.0f,
         .stepsOff = StepBit(Step::Army) | StepBit(Step::Totems),
         .facing = static_cast<float>(-M_PI_2),
         .opening = &IccRotface::RfWaitingSpot},
        {.entry = IccBloodQueen::NPC_BQL_BLOOD_QUEEN,
         .leaderRange = 60.0f,
         .stepsOff = StepBit(Step::Totems) | StepBit(Step::MirrorImage) | StepBit(Step::Redirect),
         .facing = static_cast<float>(M_PI),
         .opening = &IccBloodQueen::BqlWaitingSpot},
    };
    return bosses;
}
