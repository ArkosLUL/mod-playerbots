/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MarrowgarTriggers.h"

#include "MarrowgarColdflame.h"
#include "MarrowgarDefensives.h"
#include "MarrowgarStands.h"
#include "Position.h"

using namespace IccMarrowgar;

bool IccLmStandTrigger::IsActive()
{
    Position spot;
    return GetLmStandWalk(botAI, spot);
}

bool IccLmColdflameTrigger::IsActive() { return IsLmInColdflame(botAI); }

bool IccLmTankStanceTrigger::IsActive() { return IsLmTankStanceDue(botAI); }

bool IccLmTankDefensiveTrigger::IsActive() { return GetLmTankDefensive(botAI, "lm.defensive") != 0; }

bool IccLmStormCoverTrigger::IsActive() { return GetLmStormCover(botAI) != RaidCover::None; }
