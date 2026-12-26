/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJORMUNGARSPOOLS_H
#define PLAYERBOTS_TOCJORMUNGARSPOOLS_H

#include "JormungarsCommon.h"

namespace ToCNorthrendBeasts
{
Circles PoolCircles(std::vector<WormPool> const& pools, uint32 ticks, float pad);
Circles SlimePoolCircles(Player* bot, uint32 ticks, float pad);
Position PushOutOfSlimePools(PlayerbotAI* botAI, Position const& spot);
bool CorpseInSlimePool(Player* dead);
bool InSlimePoolWithoutWorms(Player* bot);
bool LeaveSlimePool(RaidWalkAction& walk, Player* bot);
}

#endif
