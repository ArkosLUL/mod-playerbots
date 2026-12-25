/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCGORMOKSTATE_H
#define PLAYERBOTS_TOCGORMOKSTATE_H

#include "NorthrendBeastsCommon.h"

namespace ToCNorthrendBeasts
{
struct FireBomb
{
    ObjectGuid guid;
    uint32 impactAgeMs = 0;
    uint32 firstSeenMs = 0;
    bool noted = false;
};

struct FireBombState : RefreshStamp
{
    std::optional<uint32> scanMs;
    std::vector<FireBomb> bombs;
};

struct ImpaleResetState : RefreshStamp
{
    ObjectGuid target;
    ObjectGuid caster;
    uint32 dealtMs = 0;
};
}

#endif
