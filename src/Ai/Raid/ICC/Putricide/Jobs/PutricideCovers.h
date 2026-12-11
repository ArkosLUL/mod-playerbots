/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDECOVERS_H
#define PLAYERBOTS_ICCPUTRICIDECOVERS_H

#include <vector>

#include "PutricideState.h"
#include "RaidDefensive.h"

namespace IccPutricide
{
void UpdateCovers(PpState& st, Creature* boss, std::vector<Player*> const& members);
RaidCover GetPpCover(PlayerbotAI* botAI);
bool IccPutricideShadowWantsMastery(PlayerbotAI* botAI);
}

#endif
