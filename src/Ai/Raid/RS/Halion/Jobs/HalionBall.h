/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONBALL_H
#define PLAYERBOTS_RSHALIONBALL_H

#include <vector>

#include "HalionState.h"

class Player;

namespace RsHalion
{
bool IsShooter(Player* player);
std::vector<Circle> FiresIn(HalionState const& state, HalionRealm realm, uint32 now);
Point BallCentre(HalionState const& state);
bool MeteorPending(HalionState const& state, uint32 now);
bool WaveFalls(HalionState const& state, uint32 now);
float MeteorLandsIn(HalionState const& state, uint32 now);
Circle MeteorBlast(HalionState const& state);
float ClearOfBlastIn(HalionState const& state, Player* bot, Point to);
float ClearOfArmsIn(HalionState const& state, Player* bot, Point to);

void UpdateMeteor(HalionState& state, Player* bot, uint32 now);
void UpdateBall(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now);
Point BallSlotOf(HalionState& state, Player* bot, uint32 now);
Point TankStandOf(HalionState const& state, Player* bot, uint32 now);
}

#endif
