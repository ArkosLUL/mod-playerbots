/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDE_H
#define PLAYERBOTS_ICCPUTRICIDE_H

#include <vector>

#include "Define.h"
#include "RaidBurstWindow.h"

class PlayerbotAI;

namespace IccPutricide
{
RaidBurstWindow IccPutricideBurstWindow(PlayerbotAI* botAI);
std::vector<uint32> const& GetPpOpenerBosses(PlayerbotAI* botAI);
uint8 IccPutricideResistSchools(PlayerbotAI* botAI, uint8 previous);
bool IccPutricideShadowWantsMastery(PlayerbotAI* botAI);
}

using IccPutricide::GetPpOpenerBosses;
using IccPutricide::IccPutricideBurstWindow;
using IccPutricide::IccPutricideResistSchools;
using IccPutricide::IccPutricideShadowWantsMastery;

#endif
