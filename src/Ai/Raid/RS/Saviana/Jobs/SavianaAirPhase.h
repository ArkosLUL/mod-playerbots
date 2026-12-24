/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSSAVIANAAIRPHASE_H
#define PLAYERBOTS_RSSAVIANAAIRPHASE_H

#include <vector>

#include "SavianaState.h"

class Player;

namespace RsSaviana
{
void TrackSavianaMarks(SavianaState& state, std::vector<Player*> const& members, uint32 now);
void UpdateSavianaStep(SavianaState& state, Player* bot);

Position SavianaRunSpot(uint32 run);
}

#endif
