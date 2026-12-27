/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxWaitingBosses.h"
#include "Creature.h"
#include "LoathebOpening.h"
#include <cmath>

namespace
{
constexpr uint32 NPC_PATCHWERK = 16028;
constexpr uint32 NPC_GROBBULUS = 15931;
constexpr uint32 NPC_LOATHEB = 16011;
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
    };
    return bosses;
}
