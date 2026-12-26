/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCEHAZARDS_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCEHAZARDS_H

#include <vector>

#include "FactionChampionsDefenceCommon.h"

namespace ToCFactionChampionsFight
{
void UpdateHazards(FactionChampionsDefenceState& state, Player* bot, std::vector<Member> const& members, uint32 now);
void BreakCastsInAoe(FactionChampionsDefenceState& state, std::vector<Member> const& members, uint32 now);

bool InAoe(Player* bot);
std::vector<HazardCircle> AoeClearances(Player* bot);
bool ReachesIntoAoe(Player* bot);
Position AoeDodgeSpot(Player* bot);
}

#endif
