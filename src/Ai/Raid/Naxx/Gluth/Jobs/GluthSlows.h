/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GLUTHSLOWS_H
#define _PLAYERBOT_GLUTHSLOWS_H

#include "GluthFight.h"
#include <string>
#include <vector>

namespace NaxxGluth
{
struct GluthEncounterState;

std::optional<Stand> SlowPlace(Player* bot);
bool SlowDue(Player* bot);
bool LaySlow(Player* bot);
bool KeepsEarthbind(Player* bot);

void UpdateSlows(GluthEncounterState& state, Player* bot);

extern std::vector<std::string> const EARTHBIND_REPLACERS;
}

#endif
