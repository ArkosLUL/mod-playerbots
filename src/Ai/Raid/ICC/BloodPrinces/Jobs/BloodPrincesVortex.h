/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODPRINCESVORTEX_H
#define PLAYERBOTS_ICCBLOODPRINCESVORTEX_H

#include "BloodPrincesState.h"

namespace IccBloodPrinces
{
bool InVortexWithoutNode(BpcState const& st, Player* bot);
bool IsBpcInVortex(PlayerbotAI* botAI);
bool FindBpcDodgeSpot(PlayerbotAI* botAI, Position& spot);
}

#endif
