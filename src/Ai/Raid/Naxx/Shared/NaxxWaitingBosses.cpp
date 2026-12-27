/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxWaitingBosses.h"
#include "Creature.h"
#include "FourHorsemenStands.h"
#include "LoathebOpening.h"
#include "MaexxnaStands.h"
#include <cmath>

namespace
{
constexpr uint32 NPC_PATCHWERK = 16028;
constexpr uint32 NPC_GROBBULUS = 15931;
constexpr uint32 NPC_LOATHEB = 16011;
constexpr uint32 NPC_ANUBREKHAN = 15956;
constexpr uint32 NPC_FAERLINA = 15953;
constexpr uint32 NPC_MAEXXNA = 15952;
constexpr uint32 NPC_HEIGAN = 15936;
constexpr uint32 NPC_THANE_KORTHAZZ = 16064;
constexpr float THANE_CORNER_BEARING = -65.0f * static_cast<float>(M_PI) / 180.0f;
constexpr float MAEXXNA_RAID_BEARING = 100.0f * static_cast<float>(M_PI) / 180.0f;
constexpr uint32 NPC_GLUTH = 15932;
constexpr uint32 NPC_THADDIUS = 15928;
constexpr uint32 NPC_STALAGG = 15929;
constexpr uint32 NPC_FEUGEN = 15930;
constexpr uint32 NPC_RAZUVIOUS = 16061;
constexpr uint32 NPC_STITCHED_GIANT = 16025;
constexpr float GIANTS_JOIN_RANGE = 300.0f;

bool AreStitchedGiantsDead(Creature* grobbulus)
{
    return !grobbulus->FindNearestCreature(NPC_STITCHED_GIANT, GIANTS_JOIN_RANGE);
}
}  // namespace

RaidWaitingBosses const& NaxxWaitingBosses()
{
    using RaidPrePullSchedule::Step;
    using RaidPrePullSchedule::StepBit;

    static RaidWaitingBosses const bosses = {
        {.entry = NPC_PATCHWERK,
         .leaderRange = 80.0f,
         .facing = static_cast<float>(M_PI),
         .stop = Position(3102.75f, -3145.54f, 294.063f)},
        {.entry = NPC_GROBBULUS,
         .leaderRange = 80.0f,
         .facing = 0.0f,
         .stop = Position(3249.86f, -3309.42f, 292.6f),
         .roomReady = &AreStitchedGiantsDead},
        {.entry = NPC_LOATHEB,
         .leaderRange = 60.0f,
         .stepsOff = StepBit(Step::Army) | StepBit(Step::Totems),
         .facing = static_cast<float>(M_PI_2),
         .opening = &NaxxLoatheb::LoathebWaitingSpot},
        {.entry = NPC_ANUBREKHAN,
         .leaderRange = 60.0f,
         .stepsOff = StepBit(Step::Totems),
         .facing = static_cast<float>(M_PI)},
        {.entry = NPC_FAERLINA,
         .leaderRange = 60.0f,
         .stepsOff = StepBit(Step::Totems),
         .facing = static_cast<float>(-M_PI_2),
         .company = true},
        {.entry = NPC_MAEXXNA,
         .leaderRange = 60.0f,
         .stepsOff = StepBit(Step::Totems),
         .facing = MAEXXNA_RAID_BEARING,
         .opening = &NaxxMaexxna::MaexxnaWaitingSpot},
        {.entry = NPC_HEIGAN,
         .leaderRange = 60.0f,
         .stepsOff = StepBit(Step::Totems),
         .facing = static_cast<float>(M_PI_2),
         .tankWalkHeld = "heigan dance melee"},
        {.entry = NPC_THANE_KORTHAZZ,
         .leaderRange = 80.0f,
         .stepsOff = StepBit(Step::Totems) | StepBit(Step::MirrorImage) | StepBit(Step::Redirect) |
                     StepBit(Step::Potion),
         .facing = THANE_CORNER_BEARING,
         .company = true,
         .openingInSight = false,
         .opening = &NaxxFourHorsemen::HorsemenWaitingSpot},
        {.entry = NPC_GLUTH, .noCountdown = true},
        {.entry = NPC_THADDIUS, .noCountdown = true},
        {.entry = NPC_STALAGG, .noCountdown = true},
        {.entry = NPC_FEUGEN, .noCountdown = true},
        {.entry = NPC_RAZUVIOUS, .noCountdown = true},
    };
    return bosses;
}
