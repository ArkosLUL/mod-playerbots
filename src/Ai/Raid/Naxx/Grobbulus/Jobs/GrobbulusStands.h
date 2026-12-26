/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GROBBULUSSTANDS_H
#define _PLAYERBOT_GROBBULUSSTANDS_H

#include "GrobbulusFight.h"

class Action;
class RaidSplashCache;

namespace NaxxGrobbulus
{
struct GrobbulusEncounterState;

std::optional<Stand> TankPlace(Player* bot);
std::optional<Stand> CampPlace(Player* bot);
std::optional<Stand> FightPlace(Player* bot);
bool HoldsPlace(Player* bot);

bool VetoEarlyBurst(Player* bot, Action* action, RaidSplashCache& splash);
bool VetoThreat(Player* bot, Action* action, RaidSplashCache& splash);
void KeepBrake(Player* bot);

void UpdateStop(GrobbulusEncounterState& state, Player* bot);
void UpdateBrake(GrobbulusEncounterState& state, Player* bot);
}

#endif
