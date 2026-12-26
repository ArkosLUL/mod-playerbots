/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SAPPHIRONCHILL_H
#define _PLAYERBOT_SAPPHIRONCHILL_H

#include "SapphironFight.h"

namespace NaxxSapphiron
{
struct SapphironEncounterState;

bool InChill(SapphironEncounterState const& state, Point at);
std::optional<Stand> ChillStep(Player* bot);

void UpdateChills(SapphironEncounterState& state, Player* bot);
void UpdateChillStep(SapphironEncounterState& state, Player* bot);
}

#endif
