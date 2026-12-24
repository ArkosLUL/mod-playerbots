/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSSAVIANATANKS_H
#define PLAYERBOTS_RSSAVIANATANKS_H

#include <vector>

#include "SavianaState.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;
struct RsYield;

namespace RsSaviana
{
void SeatSavianaTanks(SavianaState& state, Creature* boss, std::vector<Player*> const& members, uint32 now);
void UpdateSavianaYield(SavianaState& state, Player* bot, Creature* boss);

Creature* GetSavianaTaunt(PlayerbotAI* botAI);
bool GetSavianaYield(PlayerbotAI* botAI, RsYield& yield);
Unit* GetSavianaTarget(PlayerbotAI* botAI);
}

#endif
