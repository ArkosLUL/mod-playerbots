/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_HEIGANDANCE_H
#define _PLAYERBOT_HEIGANDANCE_H

#include "HeiganFight.h"
#include "HeiganState.h"

class Action;
class RaidSplashCache;

namespace NaxxHeigan
{
bool HasPlace(Player* bot);
bool MeleeOffPlace(Player* bot);
bool RangedOffPlace(Player* bot);
bool Dance(RaidWalkAction& walk, Player* bot);

bool HurryDue(Player* bot);
bool Hurry(Player* bot);

bool VetoUnfinished(Player* bot, Action* action, RaidSplashCache& splash);

void UpdatePack(HeiganEncounterState& state, Player* bot, uint32 now);
bool CarriesPack(Player* bot);
bool PackDue(Player* bot);
bool PackOver(Player* bot);
bool DropPack(Player* bot);

void NoteJob(Player* bot);
}

#endif
