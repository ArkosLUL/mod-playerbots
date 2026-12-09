/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCFESTERGUT_H
#define PLAYERBOTS_ICCFESTERGUT_H

#include <vector>

#include "Define.h"

class PlayerbotAI;

namespace IccFestergut
{
std::vector<uint32> const& GetFgOpenerBosses(PlayerbotAI* botAI);
uint8 IccFestergutResistSchools(PlayerbotAI* botAI, uint8 previous);
bool IccFestergutShadowWantsMastery(PlayerbotAI* botAI);
}

using IccFestergut::GetFgOpenerBosses;
using IccFestergut::IccFestergutResistSchools;
using IccFestergut::IccFestergutShadowWantsMastery;

#endif
