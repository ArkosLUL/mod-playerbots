/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSZARITHRIANPLACES_H
#define PLAYERBOTS_RSZARITHRIANPLACES_H

#include <vector>

#include "ZarithrianState.h"

class Creature;
class Player;
class PlayerbotAI;

namespace RsZarithrian
{
void DealZarithrianPlaces(ZarithrianState& state, std::vector<Player*> const& members);
void UpdateZarithrianStand(ZarithrianState& state, Player* bot, Creature* boss);

bool HoldsZarithrianStand(PlayerbotAI* botAI);
bool GetZarithrianStand(PlayerbotAI* botAI, RsMiniboss::Walk& walk);
}

#endif
