/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCVALITHRIASTATEWRITE_H
#define PLAYERBOTS_ICCVALITHRIASTATEWRITE_H

#include <unordered_set>

#include "ObjectGuid.h"
#include "RaidInstanceState.h"
#include "ValithriaState.h"

namespace IccValithria
{
extern RaidInstanceState<VdState> vdStates;
extern RaidInstanceState<std::unordered_set<ObjectGuid>> vdRtiChecked;
}

#endif
