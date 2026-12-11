/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSAURFANGTRAPS_H
#define PLAYERBOTS_ICCSAURFANGTRAPS_H

#include <vector>

#include "Define.h"

class Creature;
class Player;
class PlayerbotAI;

namespace IccSaurfang
{
struct DbsState;

void UpdateTraps(DbsState& state, Creature* boss, std::vector<Player*> const& members, uint32 now);
bool IsDbsFrostTrapDue(PlayerbotAI* botAI);
}

#endif
