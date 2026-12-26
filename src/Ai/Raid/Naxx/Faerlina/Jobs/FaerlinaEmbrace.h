/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_FAERLINAEMBRACE_H
#define _PLAYERBOT_FAERLINAEMBRACE_H

#include "FaerlinaFight.h"

namespace NaxxFaerlina
{
struct FaerlinaEncounterState;

Creature* SacrificeOf(Player* bot);

bool IsControlPriest(Player* bot);
bool ControlsWorshipper(Player* bot);
std::optional<Stand> ControlStand(Player* bot);
Unit* ControlTarget(Player* bot);
bool GiveEmbrace(Player* bot);

uint32 TankButton(Player* bot, char const* note);
uint32 TankSaveDue(Player* bot);
bool SaveTank(Player* bot);

void UpdateEmbrace(FaerlinaEncounterState& state, Player* bot);
}

#endif
