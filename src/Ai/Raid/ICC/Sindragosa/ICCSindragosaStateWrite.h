/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSASTATEWRITE_H
#define PLAYERBOTS_ICCSINDRAGOSASTATEWRITE_H

#include <unordered_set>

#include "ICCSindragosaState.h"
#include "ObjectGuid.h"
#include "RaidInstanceState.h"

namespace IccSindragosa
{
extern RaidInstanceState<SgState> sgStates;
extern RaidInstanceState<std::unordered_set<ObjectGuid>> sgRtiChecked;
}

#endif
