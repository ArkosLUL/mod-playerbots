/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGWAYOUT_H
#define PLAYERBOTS_ICCLICHKINGWAYOUT_H

#include "LichKingState.h"
#include <string>
#include <vector>

namespace IccLichKing
{
void UpdateWayOut(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now);
bool IsOnWayOut(LkState const& st, Player* bot);
void WayOutStand(LkState const& st, LkBotState& bs, Player* bot, StandKind& kind, Position& wanted, std::string& note);
}

#endif
