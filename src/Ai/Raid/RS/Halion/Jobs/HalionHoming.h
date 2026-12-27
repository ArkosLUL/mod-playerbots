/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONHOMING_H
#define PLAYERBOTS_RSHALIONHOMING_H

#include <vector>

#include "HalionState.h"

class Player;

namespace RsHalion
{
void SteerDragon(HalionDragon& dragon, Player* tank, float play, float calm, std::vector<Circle> const& fires,
                 RsHalionPlan::Arms const* arms, uint32 now);
void ReleaseDragon(HalionDragon& dragon);
bool StandsUntilHeRests(HalionState& state, Player* tank, uint32 now);
bool FirstLeadRuns(HalionState const& state, uint32 now);
Point AnchorBy(Point anchor, HalionDragon const& dragon, uint32 now);
bool StandsForDragon(HalionDragon const& dragon, Player* bot);
}

#endif
