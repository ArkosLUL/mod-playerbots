/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONCLUMP_H
#define PLAYERBOTS_RSHALIONCLUMP_H

#include <vector>

#include "HalionState.h"

class Player;
class PlayerbotAI;

namespace RsHalion
{
void UpdateClump(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now);

float BeamHoldsOff(HalionState const& state, Point at, uint32 now);
bool VolleyRuns(HalionState const& state, uint32 now);

Point ClumpPlaceOf(HalionState const& state, Player* bot, uint32 now, bool& urgent);
Point TwilightTankPlaceOf(HalionState& state, Player* bot, uint32 now, bool& urgent);
Point TwilightLurePlaceOf(HalionState const& state, Player* bot, uint32 now);

bool IsHalionSpreeHeld(PlayerbotAI* botAI);
}

#endif
