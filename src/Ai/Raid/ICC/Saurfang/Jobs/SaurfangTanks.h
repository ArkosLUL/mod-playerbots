/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSAURFANGTANKS_H
#define PLAYERBOTS_ICCSAURFANGTANKS_H

#include "Define.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace IccSaurfang
{
struct DbsState;

struct DbsBeastTaunt
{
    Unit* beast = nullptr;
    Unit* target = nullptr;
    char const* second = nullptr;
};

bool RuneYields(Player* bot, Creature* boss);
void CallHumanTank(DbsState& state, Player* sender, Creature* boss, uint32 now);
bool IsDbsSwapTaunter(PlayerbotAI* botAI);
bool IsDbsRuneYielding(PlayerbotAI* botAI);
bool GetDbsBeastTaunt(PlayerbotAI* botAI, DbsBeastTaunt& taunt);
}

#endif
