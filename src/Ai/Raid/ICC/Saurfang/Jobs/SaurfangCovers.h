/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSAURFANGCOVERS_H
#define PLAYERBOTS_ICCSAURFANGCOVERS_H

#include <vector>

#include "Define.h"
#include "RaidDefensive.h"

class Creature;
class Player;
class PlayerbotAI;

namespace IccSaurfang
{
struct DbsState;

void UpdateCovers(DbsState& state, Creature* boss, std::vector<Player*> const& members, uint32 now);
RaidCover GetDbsCover(PlayerbotAI* botAI);
}

#endif
