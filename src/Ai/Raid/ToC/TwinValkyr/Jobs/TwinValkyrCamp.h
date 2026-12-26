/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCTWINVALKYRCAMP_H
#define PLAYERBOTS_TOCTWINVALKYRCAMP_H

#include "TwinValkyrCommon.h"

namespace ToCTwinValkyr
{
inline constexpr float TWIN_TANK_OUT = 9.0f;
inline constexpr float TWIN_TANK_LEAD = 5.0f;

TwinCamp CampFor(TwinColour raid);
TwinColour SoakColourOf(TwinPull const& pull);
Position CampStackSpot(TwinCamp camp);
Position TankSpot(TwinFight const& fight, TwinColour twin, float along = -TWIN_TANK_OUT);
Position TankStepSpot(TwinFight const& fight, Unit* twin, uint32 misses);
void DealStands(TwinFight& fight, Player* bot, uint32 now);

TwinStand const& GetTwinCampStand(Player* bot);
bool HoldsCamp(Player* bot);
bool ParkedWalkDue(bool& parked, float distance);
bool StandWalkDue(Player* bot);
bool WalkToStand(RaidWalkAction& walk, Player* bot);
}

#endif
