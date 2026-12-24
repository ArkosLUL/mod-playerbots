/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGROUND_H
#define PLAYERBOTS_ICCLICHKINGROUND_H

#include <string>
#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
void UpdateRound(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now);

RingPlace const& PlaceOf(LkState const& st, RingLine line);
Position AwayFrom(LkState const& st, Position const& pos, float distance);
bool FacesAway(LkState const& st, Position const& add, Position const& tank, float arcDeg);
bool AtPile(LkState const& st, Position const& pos, float slack);
Position SpiralSpot(Position const& centre, uint8 seat, float spacing);

bool IsEngaging(LkState const& st, Creature* boss);
bool StandsInCamp(Player* member);
bool CampSpot(LkState const& st, LkBotState& bs, Player* bot, Creature* boss, Position& out, std::string& note);
Position HolderSpot(LkState const& st, Creature* boss);
bool IsLkHolderBackward(PlayerbotAI* botAI, Position const& spot, bool backward);

bool CircleSpot(LkState const& st, Player* bot, Position& out);
uint32 GetLkCircleCast(PlayerbotAI* botAI);
}

#endif
