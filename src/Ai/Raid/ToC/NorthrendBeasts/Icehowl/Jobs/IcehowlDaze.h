/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCICEHOWLDAZE_H
#define PLAYERBOTS_TOCICEHOWLDAZE_H

#include <vector>

#include "IcehowlCommon.h"

namespace ToCNorthrendBeasts
{
char const* GetIcehowlDazeLust(PlayerbotAI* botAI);

bool IcehowlDazeBurstOpen(PlayerbotAI* botAI);

std::vector<char const*> const& IcehowlDazeCooldowns(Player* bot);
}

#endif
