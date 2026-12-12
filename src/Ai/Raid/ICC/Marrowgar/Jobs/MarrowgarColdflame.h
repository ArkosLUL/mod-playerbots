/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCMARROWGARCOLDFLAME_H
#define PLAYERBOTS_ICCMARROWGARCOLDFLAME_H

#include <vector>

#include "MarrowgarState.h"

namespace IccMarrowgar
{
void ScanColdflame(LmState& state, Creature* boss, uint32 now);
void GetLmColdflame(PlayerbotAI* botAI, std::vector<Position>& circles);
bool IsLmInColdflame(PlayerbotAI* botAI);
char const* FindLmDodgeSpot(Player* bot, std::vector<Position> const& circles, Position const* preferNear,
                            Position const* leash, Position& spot);
}

#endif
