/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_RAZUVIOUSCONTROL_H
#define _PLAYERBOT_RAZUVIOUSCONTROL_H

#include "RazuviousFight.h"

namespace NaxxRazuvious
{
bool IsController(Player* bot);
bool IsPriestDuty(Player* bot);

std::optional<Stand> StagePlace(Player* bot);
bool Staged(Player* bot);

std::optional<Stand> ControlStand(Player* bot);
Unit* StudyToControl(Player* bot);
bool CastControl(Player* bot);
Creature* CrystalToUse(Player* bot);
bool UseCrystal(Player* bot);

void UpdateControllers(RazuviousState& state, Player* bot);
}

#endif
