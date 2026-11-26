/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGSTATEWRITE_H
#define PLAYERBOTS_ICCLICHKINGSTATEWRITE_H

#include <unordered_set>

#include "LichKingState.h"
#include "ObjectGuid.h"
#include "RaidInstanceState.h"

namespace IccLichKing
{
extern RaidInstanceState<LkState> lkStates;
extern RaidInstanceState<std::unordered_set<ObjectGuid>> lkRtiChecked;
extern RaidInstanceState<LateState> lateStates;
}

#endif
