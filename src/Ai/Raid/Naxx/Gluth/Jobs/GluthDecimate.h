/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GLUTHDECIMATE_H
#define _PLAYERBOT_GLUTHDECIMATE_H

#include "GluthFight.h"

class Action;
class RaidSplashCache;

namespace NaxxGluth
{
struct GluthEncounterState;

uint32 DecimateButton(Player* bot);
bool PressDecimateButton(Player* bot);
bool SavesButtons(Player* bot);

Player* DecimatedTank(Player* bot);
bool HealDecimatedTank(Player* bot);
Player* TankToShield(Player* bot);
bool LeavesHealthstone(Player* bot);

bool VetoBurst(Player* bot, Action* action, RaidSplashCache& splash);

void UpdateDecimate(GluthEncounterState& state, Player* bot);
}

#endif
