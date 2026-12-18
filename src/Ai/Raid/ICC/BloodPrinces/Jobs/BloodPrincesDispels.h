/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODPRINCESDISPELS_H
#define PLAYERBOTS_ICCBLOODPRINCESDISPELS_H

#include <vector>

#include "BloodPrincesState.h"

namespace IccBloodPrinces
{
void UpdateDispel(BpcState& st, Player* bot, std::vector<Player*> const& members);
Player* GetBpcDispelTarget(PlayerbotAI* botAI, char const*& spell);
bool IsBpcMassDispel(char const* spell);
}

#endif
