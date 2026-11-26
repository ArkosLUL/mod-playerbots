/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSAURFANGPROTECT_H
#define PLAYERBOTS_ICCSAURFANGPROTECT_H

#include <vector>

class Creature;
class Player;
class PlayerbotAI;

namespace IccSaurfang
{
struct DbsState;

void UpdateProtect(DbsState& state, Creature* boss, std::vector<Player*> const& members);
Player* GetDbsProtectTarget(PlayerbotAI* botAI);
}

#endif
