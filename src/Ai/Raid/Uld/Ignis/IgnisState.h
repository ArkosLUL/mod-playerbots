/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDIGNISSTATE_H
#define PLAYERBOTS_ULDIGNISSTATE_H

#include <unordered_map>

#include "Define.h"
#include "ObjectGuid.h"
#include "RaidInstanceState.h"

namespace UldIgnis
{
struct IgnisTankArcState
{
    uint8 slot = 0;
    bool scorchUp = false;
};

extern RaidInstanceState<std::unordered_map<ObjectGuid, ObjectGuid>> ignisTankDrivenConstructGuid;
extern RaidInstanceState<IgnisTankArcState> _ignisTankArcStates;
}

#endif
