/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCROTFACECURES_H
#define PLAYERBOTS_ICCROTFACECURES_H

#include <vector>

#include "RotfaceState.h"

namespace IccRotface
{
void UpdateDispel(RfState& st, std::vector<Player*> const& members, Creature* boss, uint32 now);
Player* GetRfDispelTarget(PlayerbotAI* botAI, char const*& spell);
bool GetRfCureWalk(PlayerbotAI* botAI, Position& spot);
bool IsRfCureWalkHeld(PlayerbotAI* botAI);
char const* GetRfTotemSwap(PlayerbotAI* botAI);
}

#endif
