/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NorthrendBeastsState.h"

#include "PlayerbotAI.h"

namespace ToCNorthrendBeasts
{
RaidInstanceState<BeastsState> beastsStates;

Unit* GetEngagedBeast(PlayerbotAI* botAI, NorthrendBeast beast)
{
    Map* map = nullptr;
    BeastsState* state = ReadBeasts(botAI, map);
    return state ? ResolveEngaged(map, state->beasts[Index(beast)]) : nullptr;
}

uint32 GetBeastsStageMask(PlayerbotAI* botAI)
{
    Map* map = nullptr;
    BeastsState* state = ReadBeasts(botAI, map);
    return state ? state->stage.Get() : 0;
}
}
