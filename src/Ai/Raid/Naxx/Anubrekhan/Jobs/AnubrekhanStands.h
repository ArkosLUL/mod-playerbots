/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_ANUBREKHANSTANDS_H
#define _PLAYERBOT_ANUBREKHANSTANDS_H

#include "AnubrekhanFight.h"

namespace NaxxAnubrekhan
{
struct AnubrekhanEncounterState;

std::optional<Stand> SwarmStand(Player* bot);
std::optional<Stand> GuardStand(Player* bot);
std::optional<Stand> Place(Player* bot);

bool PlacedInSwarm(Player* bot);
bool WaitsAtWall(Player* bot);
bool HoldsGuards(Player* bot);

void UpdateSlot(AnubrekhanEncounterState& state, Player* bot);
void NoteDuty(Player* bot);
}

#endif
