/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSAURFANGCONTROL_H
#define PLAYERBOTS_ICCSAURFANGCONTROL_H

#include <vector>

#include "Define.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace IccSaurfang
{
struct DbsState;

void UpdateControl(DbsState& state, Creature* boss, std::vector<Player*> const& members,
                   std::vector<Creature*> const& beasts, uint32 now);
Unit* GetDbsControlDuty(PlayerbotAI* botAI, char const*& spell);
void UpdateStun(DbsState& state, std::vector<Player*> const& members, std::vector<Creature*> const& beasts);
void UpdateTricks(DbsState& state, Creature* boss, std::vector<Player*> const& members, uint32 now);
Player* GetDbsTricksTank(PlayerbotAI* botAI);
bool IsDbsStunRogue(PlayerbotAI* botAI);
void UpdateShadowfury(DbsState& state, Creature* boss, std::vector<Player*> const& members,
                      std::vector<Creature*> const& beasts, uint32 now);
Unit* GetDbsShadowfuryDuty(PlayerbotAI* botAI);
}

#endif
