/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCTWINVALKYRCAMP_H
#define PLAYERBOTS_TOCTWINVALKYRCAMP_H

#include "Position.h"
#include "TwinValkyrCommon.h"

namespace ToCTwinValkyr
{
struct TwinValkyrState;
struct TwinPull;

TwinCamp CampFor(TwinColour raid);
TwinColour SoakColourOf(TwinPull const& pull);
Position CampStackSpot(TwinCamp camp);
Position CampTankSpot(TwinCamp camp, TwinColour twin, size_t tankCount);
Position CampLeadPoint(TwinCamp camp, TwinColour twin, size_t tankCount);
Position CampStepPoint(TwinCamp camp, TwinColour twin, size_t tankCount, Position const& at, uint32 misses);
bool ParkedWalkDue(bool& parked, float distance);
void DealStands(TwinValkyrState& state, Player* bot, uint32 now);

TwinStand GetTwinCampStand(Player* bot);
Position GetTwinTankSpot(Player* bot, Unit* twin);
Position GetTwinLeadPoint(Player* bot, Unit* twin);
Position GetTwinStepPoint(Player* bot, Unit* twin, uint32 misses);
Position TwinTankHome(Position const& spot, Unit* twin);
bool TwinOffTheStack(PlayerbotAI* botAI, Unit* twin);
bool TwinValkyrCampHold(PlayerbotAI* botAI);
bool TwinValkyrStandWalkDue(PlayerbotAI* botAI);
}

#endif
