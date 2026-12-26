/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSBALLKITE_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSBALLKITE_H

#include <optional>
#include <vector>

#include "FactionChampionsBallState.h"
#include "FactionChampionsWalk.h"

namespace ToCFactionChampionsFight
{
void BreakChasedCasts(BallState& state, std::vector<Player*> const& members, std::vector<Unit*> const& champions,
                      uint32 now);

bool StaysPut(Player* bot);
bool KitesFrom(Player* member, Unit* champion);
bool KiteHeld(Player* bot);

std::optional<Position> StepOffSpot(Player* bot);
std::optional<Position> NitroSpot(Player* bot);
std::optional<Position> KiteSpot(Player* bot);
bool WalkStepOff(ChampionsWalk& walk, Player* bot);
bool RunFromChasers(ChampionsWalk& walk, Player* bot);
bool WalkKite(ChampionsWalk& walk, Player* bot);
SpellAt<uint32> SpeedBoostOrder(Player* bot);
}

#endif
