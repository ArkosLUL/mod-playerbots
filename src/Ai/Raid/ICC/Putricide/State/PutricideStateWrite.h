/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDESTATEWRITE_H
#define PLAYERBOTS_ICCPUTRICIDESTATEWRITE_H

#include "PutricideState.h"
#include "RaidInstanceState.h"

namespace IccPutricide
{
extern RaidInstanceState<PpState> ppStates;
extern RaidInstanceState<PpOpening> ppOpenings;
}

#endif
