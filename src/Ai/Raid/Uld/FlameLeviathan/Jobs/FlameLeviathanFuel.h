/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDFLAMELEVIATHANFUEL_H
#define PLAYERBOTS_ULDFLAMELEVIATHANFUEL_H

#include <vector>

#include "FlameLeviathanState.h"

class Aura;

namespace UldFlameLeviathan
{
bool FlameLeviathanFuelledForThrow(Unit* demolisher);
bool FlameLeviathanHasCrateRoom(FlameLeviathanState const& state, Player* gunner, Unit* demolisher);
bool FlameLeviathanWantsCrateDetour(Player* bot, Unit* demolisher);
std::vector<Player*> FlameLeviathanCratesOwedTo(FlameLeviathanState const& state, Player* bot, Unit* demolisher);
uint32 FlameLeviathanPyriteReserve(Unit* demolisher, Unit* boss);
Aura* FlameLeviathanTrackBarrels(Player* driver, Unit* demolisher, Unit* boss);
bool FlameLeviathanPyriteRunsOut(Player* driver, Aura* own);
bool FlameLeviathanBarrelReady(Unit* demolisher);
bool FlameLeviathanBarrelCostsBoost(Player* driver, Unit* demolisher);
}

#endif
