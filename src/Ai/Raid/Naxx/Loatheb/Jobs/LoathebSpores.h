/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_LOATHEBSPORES_H
#define _PLAYERBOT_LOATHEBSPORES_H

#include "LoathebFight.h"
#include "LoathebState.h"

class Action;
class RaidSplashCache;

namespace NaxxLoatheb
{
inline constexpr float FLOOR_Z = 273.6f;

Point GroupPlace(SeatGroup group);

Creature* OpenSporeOf(Player* bot);
Creature* SporeToMeet(Player* bot);

Unit* SporeToCatch(Player* bot);
bool CatchSpore(Player* bot);
std::optional<Stand> LeadStand(Player* bot);

bool VetoSporeHit(Player* bot, Action* action, RaidSplashCache& splash);

void UpdateSeats(LoathebEncounterState& state, Player* bot);
void UpdateSpores(LoathebEncounterState& state, Player* bot, uint32 now);
}

#endif
