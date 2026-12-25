/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDFREYASPORES_H
#define PLAYERBOTS_ULDFREYASPORES_H

#include "FreyaCommon.h"

namespace UldFreya
{
Creature* ConservatorSpore(Player* bot, Unit* conservator);
Position SporeStand(Position const& from, Position const& spore, float range);

std::optional<Position> StandToWalkTo(Player* bot);
bool WalkToSpore(RaidWalkAction& walk, Player* bot);
bool FuryNearRaid(Player* bot);
bool CarryFuryAway(RaidWalkAction& walk, Player* bot);
}

#endif
