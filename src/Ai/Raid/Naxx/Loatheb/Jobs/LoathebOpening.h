/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_LOATHEBOPENING_H
#define _PLAYERBOT_LOATHEBOPENING_H

#include "Position.h"
#include <optional>

class Creature;
class PlayerbotAI;

namespace NaxxLoatheb
{
std::optional<Position> LoathebWaitingSpot(PlayerbotAI* botAI, Creature* boss);
}

#endif
