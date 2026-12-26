/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCEPEEL_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCEPEEL_H

#include <vector>

#include "FactionChampionsDefenceCommon.h"

namespace ToCFactionChampionsFight
{
void UpdatePeel(FactionChampionsDefenceState& state, Player* bot, std::vector<Member> const& members,
                std::vector<Unit*> const& champions, Unit* killTarget);

SpellAt<uint32> PeelOrder(Player* bot);
bool CastPeel(Player* bot);
bool BreakablePeelAt(Player* bot, Unit* champion);
}

#endif
