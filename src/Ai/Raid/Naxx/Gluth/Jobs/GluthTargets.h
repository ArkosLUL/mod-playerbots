/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_GLUTHTARGETS_H
#define _PLAYERBOT_GLUTHTARGETS_H

#include "GluthFight.h"

namespace NaxxGluth
{
struct GluthEncounterState;

Unit* GluthTarget(Player* bot);
bool PicksTarget(Player* bot);
bool VetoThreat(Player* bot, Action* action, RaidSplashCache& splash);
bool SparesZombies(Player* bot);

Unit* CrowdedZombie(Player* bot);
bool CastOnCrowd(Player* bot);

void UpdateMarks(GluthEncounterState& state, Player* bot);
}

#endif
