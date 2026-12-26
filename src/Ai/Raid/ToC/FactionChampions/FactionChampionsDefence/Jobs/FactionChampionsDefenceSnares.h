/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCESNARES_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCESNARES_H

#include <optional>
#include <vector>

#include "FactionChampionsDefenceCommon.h"
#include "FactionChampionsWalk.h"

namespace ToCFactionChampionsFight
{
void UpdateSnares(FactionChampionsDefenceState& state, Player* bot, std::vector<Member> const& members,
                  std::vector<Unit*> const& champions);

SpellAt<uint32> SnareOrder(Player* bot);
SpellAt<uint32> IceChains(Player* bot);
std::optional<Position> IceReach(Player* bot);
bool WalkToIceReach(ChampionsWalk& walk, Player* bot);
}

#endif
