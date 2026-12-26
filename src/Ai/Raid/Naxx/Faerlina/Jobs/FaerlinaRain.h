/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_FAERLINARAIN_H
#define _PLAYERBOT_FAERLINARAIN_H

#include "FaerlinaFight.h"

namespace NaxxFaerlina
{
struct FaerlinaEncounterState;

bool RainedOn(Player* bot, Point at);
std::optional<Stand> RainStep(Player* bot);
bool WaitsForRain(Player* bot);

void UpdateRain(FaerlinaEncounterState& state, Player* bot);
void UpdateDodge(FaerlinaEncounterState& state, Player* bot);
}

#endif
