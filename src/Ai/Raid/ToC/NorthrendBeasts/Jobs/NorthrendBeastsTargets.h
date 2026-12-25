/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCNORTHRENDBEASTSTARGETS_H
#define PLAYERBOTS_TOCNORTHRENDBEASTSTARGETS_H

#include "NorthrendBeastsCommon.h"

namespace ToCNorthrendBeasts
{
uint32 StageOf(Unit* unit);
Unit* DpsPick(Player* bot);
template <uint32 Stage>
Unit* DpsPickIn(Player* bot)
{
    Unit* pick = DpsPick(bot);
    return pick && StageOf(pick) == Stage ? pick : nullptr;
}
}

#endif
