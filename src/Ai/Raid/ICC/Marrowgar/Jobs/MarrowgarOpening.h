/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_MARROWGAROPENING_H
#define PLAYERBOTS_MARROWGAROPENING_H

#include "MarrowgarCommon.h"
#include <optional>

namespace IccMarrowgar
{
constexpr float LM_WAITING_RAID_BEARING = 45.0f * DEG;

std::optional<Position> LmWaitingSpot(PlayerbotAI* botAI, Creature* boss);
}

#endif
