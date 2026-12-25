/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCICEHOWLBREATH_H
#define PLAYERBOTS_TOCICEHOWLBREATH_H

#include "IcehowlCommon.h"

namespace ToCNorthrendBeasts
{
struct IcehowlBreathState;

float IcehowlBreathStepDeg(Unit* anyUnitOnMap);
void RefreshBreath(Player* bot, IcehowlBreathState& state);
bool HasBreathSlot(Player* bot);
bool BreathWalkDue(Player* bot);
bool MoveToBreathStand(BeastsWalkAction& walk, Player* bot);
}

#endif
