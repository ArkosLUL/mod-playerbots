/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDEPLAGUE_H
#define PLAYERBOTS_ICCPUTRICIDEPLAGUE_H

#include <vector>

#include "PutricideState.h"

namespace IccPutricide
{
void UpdateStoners(PpState& st, std::vector<Player*> const& members);
Player* GetPpSoulstoneTarget(PlayerbotAI* botAI);
void UpdateReceivers(PpState& st, Creature* boss, std::vector<Player*> const& members);
bool PassDue(Player* carrier, Creature* boss);
Player* ReceiveFrom(PpState const& st, Player* bot, Creature* boss);

bool IsPpPlagueCarrier(PlayerbotAI* botAI);
bool IsPpPlagueReceiving(PlayerbotAI* botAI);
bool GetPpPlagueWalk(PlayerbotAI* botAI, Position& spot, char const*& branch);
}

#endif
