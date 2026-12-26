/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GLUTHKITER_H
#define _PLAYERBOT_GLUTHKITER_H

#include "GluthFight.h"

namespace NaxxGluth
{
struct GluthEncounterState;

bool HasKiter(Player* bot);
bool IsKiter(Player* bot);

std::optional<Stand> KitePlace(Player* bot);
bool TankFormDue(Player* bot);
bool TakeTankForm(Player* bot);
Unit* ZombieToCatch(Player* bot);
bool CatchZombie(Player* bot);
Unit* KiterTarget(Player* bot);

void UpdateKiters(GluthEncounterState& state, Player* bot);
}

#endif
