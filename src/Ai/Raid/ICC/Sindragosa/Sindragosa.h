/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSA_H
#define PLAYERBOTS_ICCSINDRAGOSA_H

#include <vector>

#include "Define.h"
#include "RaidBurstWindow.h"

class PlayerbotAI;

namespace IccSindragosa
{
RaidBurstWindow IccSindragosaBurstWindow(PlayerbotAI* botAI);
std::vector<uint32> const& GetSgOpenerBosses(PlayerbotAI* botAI);
uint8 IccSindragosaResistSchools(PlayerbotAI* botAI, uint8 previous);
bool IccSindragosaFrostWantsMastery(PlayerbotAI* botAI);
uint8 IccSindragosaDrakesResistSchools(PlayerbotAI* botAI, uint8 previous);
}

using IccSindragosa::GetSgOpenerBosses;
using IccSindragosa::IccSindragosaBurstWindow;
using IccSindragosa::IccSindragosaDrakesResistSchools;
using IccSindragosa::IccSindragosaFrostWantsMastery;
using IccSindragosa::IccSindragosaResistSchools;

#endif
