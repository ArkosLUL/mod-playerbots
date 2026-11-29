/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionTanks.h"

#include "Log.h"
#include "Player.h"
#include "SartharionState.h"

namespace OsSartharion
{
bool MainTankDragDone(Player* bot)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    return state && state->mainTankDragged;
}

uint32 MainTankDragArrivedMs(Player* bot)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    return state ? state->mainTankDragArrivedMs : 0;
}

uint32 MainTankDragStartedMs(Player* bot)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    return state ? state->mainTankDragStartedMs : 0;
}

void WarnWithoutOffTank(SartharionEncounterState& state, Player* bot)
{
    if (state.offTankWarned || GetOffTank(bot))
        return;

    state.offTankWarned = true;
    LOG_WARN("playerbots", "Obsidian Sanctum: raid has no assist tank, every off-tank behaviour stays inactive");
}
}
