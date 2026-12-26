/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_KELTHUZADSTANDS_H
#define _PLAYERBOT_KELTHUZADSTANDS_H

#include "KelthuzadFight.h"

namespace NaxxKelthuzad
{
bool GoesToTarget(Player* bot);
bool HoldsPlace(Player* bot);
std::optional<Stand> Place(Player* bot);

void UpdateAnchor(KelthuzadEncounterState& state, Player* bot);
void NoteDuty(Player* bot);
}

#endif
