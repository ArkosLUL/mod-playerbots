/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SAPPHIRONFLIGHT_H
#define _PLAYERBOT_SAPPHIRONFLIGHT_H

#include "SapphironFight.h"
#include <string>
#include <vector>

namespace NaxxSapphiron
{
struct SapphironEncounterState;

extern std::vector<std::string> const BOLT_BREAKERS;

bool Hides(Player* bot);
std::optional<Stand> HideStand(Player* bot);

bool AttackHeld(Player* bot);
bool PicksTarget(Player* bot);
Unit* SapphironTarget(Player* bot);
bool VetoAttack(Player* bot, Action* action, RaidSplashCache& splash);
bool VetoThreat(Player* bot, Action* action, RaidSplashCache& splash);
bool LeavesTaunts(Player* bot);
bool VetoBurst(Player* bot, Action* action, RaidSplashCache& splash);

void UpdateFlight(SapphironEncounterState& state, Player* bot, uint32 now);
}

#endif
