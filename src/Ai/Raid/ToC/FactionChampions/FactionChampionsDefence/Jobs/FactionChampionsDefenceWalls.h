/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCEWALLS_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCEWALLS_H

#include <vector>

#include "FactionChampionsDefenceCommon.h"
#include "FactionChampionsWalk.h"

namespace ToCFactionChampionsFight
{
void UpdateWalls(FactionChampionsDefenceState& state, Player* bot, std::vector<Member> const& members,
                 std::vector<Unit*> const& champions, Unit* killTarget, uint32 now);

bool WallGripHeld(Player* bot);
bool WallGripDue(Player* bot);
bool WalkToWallGrip(ChampionsWalk& walk, Player* bot);
}

#endif
