/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODQUEEN_H
#define PLAYERBOTS_ICCBLOODQUEEN_H

#include <vector>

#include "Define.h"
#include "RaidBurstWindow.h"

class PlayerbotAI;

namespace IccBloodQueen
{
RaidBurstWindow IccBloodQueenBurstWindow(PlayerbotAI* botAI);
std::vector<uint32> const& GetBqlOpenerBosses(PlayerbotAI* botAI);
uint8 IccBloodQueenResistSchools(PlayerbotAI* botAI, uint8 previous);
}

using IccBloodQueen::GetBqlOpenerBosses;
using IccBloodQueen::IccBloodQueenBurstWindow;
using IccBloodQueen::IccBloodQueenResistSchools;

#endif
