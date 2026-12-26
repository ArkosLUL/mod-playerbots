/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_MAEXXNACOCOONS_H
#define _PLAYERBOT_MAEXXNACOCOONS_H

#include "MaexxnaFight.h"

namespace NaxxMaexxna
{
struct MaexxnaEncounterState;

bool IsCrew(Player* bot);
Creature* CrewCocoon(Player* bot);
std::optional<Stand> CrewStand(Player* bot);

void UpdateCrews(MaexxnaEncounterState& state, Player* bot);
}

#endif
