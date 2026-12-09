/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODPRINCES_H
#define PLAYERBOTS_ICCBLOODPRINCES_H

#include <vector>

#include "Define.h"
#include "RaidBurstWindow.h"

class PlayerbotAI;

namespace IccBloodPrinces
{
RaidBurstWindow IccBloodPrincesBurstWindow(PlayerbotAI* botAI);
std::vector<uint32> const& GetBpcOpenerBosses(PlayerbotAI* botAI);
uint8 IccBloodPrincesResistSchools(PlayerbotAI* botAI, uint8 previous);
bool IccBloodPrincesFireWantsMastery(PlayerbotAI* botAI);
}

using IccBloodPrinces::GetBpcOpenerBosses;
using IccBloodPrinces::IccBloodPrincesBurstWindow;
using IccBloodPrinces::IccBloodPrincesFireWantsMastery;
using IccBloodPrinces::IccBloodPrincesResistSchools;

#endif
