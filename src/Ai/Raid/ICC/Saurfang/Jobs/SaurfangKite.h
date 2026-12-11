/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSAURFANGKITE_H
#define PLAYERBOTS_ICCSAURFANGKITE_H

#include <vector>

#include "Define.h"
#include "Position.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace IccSaurfang
{
struct DbsState;

void UpdateKites(DbsState& state, std::vector<Player*> const& members, std::vector<Creature*> const& beasts);
void UpdateTyphoons(DbsState& state, std::vector<Player*> const& members, std::vector<Creature*> const& beasts,
                    uint32 now);
Unit* GetDbsKiteChaser(PlayerbotAI* botAI);
char const* GetDbsKiteEscape(PlayerbotAI* botAI, Position& toward);
Unit* GetDbsTyphoonDuty(PlayerbotAI* botAI);
}

#endif
