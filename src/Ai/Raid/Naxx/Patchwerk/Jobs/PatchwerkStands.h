/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_PATCHWERKSTANDS_H
#define _PLAYERBOT_PATCHWERKSTANDS_H

#include "PatchwerkFight.h"

namespace NaxxPatchwerk
{
struct PatchwerkEncounterState;

std::optional<Stand> Place(Player* bot);
bool HoldsPlace(Player* bot);
bool HoldsHim(Player* bot);
void NoteDuty(Player* bot);

void UpdateLayout(PatchwerkEncounterState& state, Player* bot);
}

#endif
