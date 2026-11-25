/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCMARROWGARSTATEWRITE_H
#define PLAYERBOTS_ICCMARROWGARSTATEWRITE_H

#include <unordered_set>

#include "ICCMarrowgarState.h"
#include "ObjectGuid.h"
#include "RaidInstanceState.h"

namespace IccMarrowgar
{
extern RaidInstanceState<LmState> lmStates;
extern RaidInstanceState<std::unordered_set<ObjectGuid>> lmRtiChecked;
}

#endif
