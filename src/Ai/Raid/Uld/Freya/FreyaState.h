/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDFREYASTATE_H
#define PLAYERBOTS_ULDFREYASTATE_H

#include "Define.h"
#include "RaidInstanceState.h"

namespace UldFreya
{
struct FreyaArmyState
{
    uint32 ghoulMark = 0;
};

extern RaidInstanceState<FreyaArmyState> freyaArmyStates;
}

#endif
