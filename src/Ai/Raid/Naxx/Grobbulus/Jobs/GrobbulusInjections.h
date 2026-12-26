/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GROBBULUSINJECTIONS_H
#define _PLAYERBOT_GROBBULUSINJECTIONS_H

#include "GrobbulusFight.h"

namespace NaxxGrobbulus
{
struct GrobbulusEncounterState;

std::optional<Stand> SpotOf(Player* bot);

Player* InjectionToCure(Player* bot);
bool CureInjection(Player* bot);

bool RaidLowAfterBlast(Player* bot);

void UpdateInjections(GrobbulusEncounterState& state, Player* bot);
}

#endif
