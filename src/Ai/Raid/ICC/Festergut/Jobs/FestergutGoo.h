/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCFESTERGUTGOO_H
#define PLAYERBOTS_ICCFESTERGUTGOO_H

#include <vector>

#include "FestergutState.h"

namespace IccFestergut
{
std::vector<Position> LiveGoo(uint32 instanceId, int32 burstLeftMs);
void UpdateFlips(FgState& state, std::vector<Position> const& impacts, int32 sporeLeftMs);
bool GetFgGoo(PlayerbotAI* botAI, std::vector<Position>& impacts);
bool IsFgInGoo(PlayerbotAI* botAI);
bool GetFgGooDodge(PlayerbotAI* botAI, Position& spot);
bool GetFgGooWait(PlayerbotAI* botAI, Position& spot);
bool IsFgGasHeld(PlayerbotAI* botAI);
}

#endif
