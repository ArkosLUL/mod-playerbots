/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCMARROWGAR_H
#define PLAYERBOTS_ICCMARROWGAR_H

#include <vector>

#include "Define.h"
#include "RaidBurstWindow.h"

class PlayerbotAI;

namespace IccMarrowgar
{
std::vector<uint32> const& GetLmOpenerBosses(PlayerbotAI* botAI);
RaidBurstWindow GetLmBurstWindow(PlayerbotAI* botAI);
uint8 GetLmResistSchools(PlayerbotAI* botAI, uint8 previous);
}

#endif
