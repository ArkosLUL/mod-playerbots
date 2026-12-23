/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGSIGHT_H
#define PLAYERBOTS_ICCLICHKINGSIGHT_H

#include "LichKingState.h"

namespace IccLichKing
{
bool ShardNear(Position const& spot, float within);
bool InSight(Player* bot, Position const& from, Position const& to);
bool InSight(Player* bot, Position const& from, Unit const* target);
bool SeesFight(LkState const& st, Player* bot, Position const& spot, Unit const* target);
bool IsLkRearBlind(PlayerbotAI* botAI);
}

#endif
