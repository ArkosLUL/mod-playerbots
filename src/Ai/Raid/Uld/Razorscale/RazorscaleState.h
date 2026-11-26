/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDRAZORSCALESTATE_H
#define PLAYERBOTS_ULDRAZORSCALESTATE_H

#include "ObjectGuid.h"
#include "RaidInstanceState.h"

#include <ctime>
#include <unordered_map>

namespace UldRazorscale
{
struct RazorscaleInstanceState
{
    std::unordered_map<ObjectGuid, std::time_t> lastRoleSwapTime;
};

extern RaidInstanceState<RazorscaleInstanceState> razorscaleStates;
}

#endif
