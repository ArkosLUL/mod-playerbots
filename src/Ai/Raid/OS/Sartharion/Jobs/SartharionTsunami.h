/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SARTHARIONTSUNAMI_H
#define _PLAYERBOT_SARTHARIONTSUNAMI_H

#include "ObjectGuid.h"
#include "SartharionCommon.h"

#include <unordered_set>

namespace OsSartharion
{
TsunamiWave ClassifyTsunamiWave(Player* bot);
void NoteTsunamiHazards(Player* bot, std::unordered_set<ObjectGuid>& traced);
bool WaveClearsY(float y, TsunamiWave wave);

CorridorGroup CorridorGroupFor(Player* bot);
float SafeCorridorY(Player* bot);
float CorridorHoldX(Player* bot);
bool MainTankSplit(Player* bot);
float TankHoldX(Player* bot);
float CorridorToleranceFor(Player* bot);
float RaidLineX(Player* bot);
}

#endif
