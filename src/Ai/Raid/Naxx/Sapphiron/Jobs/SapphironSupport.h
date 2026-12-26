/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SAPPHIRONSUPPORT_H
#define _PLAYERBOT_SAPPHIRONSUPPORT_H

#include "SapphironFight.h"
#include <string>
#include <vector>

namespace NaxxSapphiron
{
struct SapphironEncounterState;

extern std::vector<std::string> const OTHER_PALADIN_AURAS;
extern std::vector<std::string> const OTHER_FIRE_TOTEMS;

Unit* DrainedPatient(Player* bot);

bool HoldsFrostAura(Player* bot);
bool FrostAuraDue(Player* bot);
bool RaiseFrostAura(Player* bot);
bool IsTotemShaman(Player* bot);
bool FrostTotemDue(Player* bot);
bool DropFrostTotem(Player* bot);

uint32 RaidSaveDue(Player* bot);
bool CastRaidSave(Player* bot);
void UpdateRaidSaver(SapphironEncounterState& state, Player* bot);
}

#endif
