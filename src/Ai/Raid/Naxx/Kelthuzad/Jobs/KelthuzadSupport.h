/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_KELTHUZADSUPPORT_H
#define _PLAYERBOT_KELTHUZADSUPPORT_H

#include "KelthuzadFight.h"
#include <string>

namespace NaxxKelthuzad
{
extern std::vector<std::string> const RAID_SAVES;

Player* FrozenPatient(Player* bot);
bool HealFrozen(Player* bot);
uint32 TankButton(Player* bot, char const* note);
uint32 RaidSaveDue(Player* bot);
bool CastRaidSave(Player* bot);

void UpdateRescues(KelthuzadEncounterState& state, Player* bot);
void UpdateRaidSaver(KelthuzadEncounterState& state, Player* bot, uint32 now);
}

#endif
