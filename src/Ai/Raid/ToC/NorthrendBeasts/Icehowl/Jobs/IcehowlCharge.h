/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCICEHOWLCHARGE_H
#define PLAYERBOTS_TOCICEHOWLCHARGE_H

#include "NorthrendBeastsWalk.h"

namespace ToCNorthrendBeasts
{
struct ChargeLane;
struct IcehowlChargeState;

inline constexpr float ICEHOWL_CHARGE_CLEARANCE = 16.0f;

void RefreshCharge(Player* bot, IcehowlChargeState& state);
ChargeLane const* LatchedLane(Player* bot);
bool ChargeCycleActive(Player* bot);
float DistanceToCharge(Player* bot, Position const& at);
bool ChargeDodgeDue(Player* bot);
bool ClearChargePath(RaidWalkAction& walk, Player* bot);
}

#endif
