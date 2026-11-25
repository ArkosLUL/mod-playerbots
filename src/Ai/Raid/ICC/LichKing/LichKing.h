/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKING_H
#define PLAYERBOTS_ICCLICHKING_H

#include <vector>

#include "Define.h"
#include "RaidBurstWindow.h"

class PlayerbotAI;

namespace IccLichKing
{
RaidBurstWindow IccLichKingBurstWindow(PlayerbotAI* botAI);
std::vector<uint32> const& GetLkOpenerBosses(PlayerbotAI* botAI);
uint8 IccLichKingResistSchools(PlayerbotAI* botAI, uint8 previous);
}

using IccLichKing::GetLkOpenerBosses;
using IccLichKing::IccLichKingBurstWindow;
using IccLichKing::IccLichKingResistSchools;

#endif
