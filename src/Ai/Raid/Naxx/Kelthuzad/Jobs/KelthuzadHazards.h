/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_KELTHUZADHAZARDS_H
#define _PLAYERBOT_KELTHUZADHAZARDS_H

#include "KelthuzadFight.h"

namespace NaxxKelthuzad
{
float FloorZ(Point at);

std::optional<Stand> FissureStep(Player* bot);
uint32 FrozenShield(Player* bot);
bool RaiseFrozenShield(Player* bot);
std::optional<Stand> WeaverStep(Player* bot);
bool WayBlocked(Player* bot, Point to);

void CutCastsInFissures(Player* bot);
void DropTankShield(Player* bot);
void UpdateStep(KelthuzadEncounterState& state, Player* bot);
}

#endif
