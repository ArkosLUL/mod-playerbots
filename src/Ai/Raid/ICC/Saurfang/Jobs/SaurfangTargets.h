/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSAURFANGTARGETS_H
#define PLAYERBOTS_ICCSAURFANGTARGETS_H

#include <vector>

#include "Define.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace IccSaurfang
{
struct DbsState;

void UpdateMeleeBeast(DbsState& state, std::vector<Player*> const& members, std::vector<Creature*> const& beasts,
                      uint32 now);
void UpdateKill(DbsState& state, Player* bot, std::vector<Creature*> const& beasts);
Unit* GetDbsTarget(PlayerbotAI* botAI);
}

#endif
