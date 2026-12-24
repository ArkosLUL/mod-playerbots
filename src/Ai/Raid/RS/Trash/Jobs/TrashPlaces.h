/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSTRASHPLACES_H
#define PLAYERBOTS_RSTRASHPLACES_H

#include <vector>

#include "TrashState.h"

class Player;
class PlayerbotAI;

namespace RsTrash
{
void PlaceTrashTanks(TrashState& state, Player* bot, std::vector<Player*> const& members);
void UpdateTrashStep(TrashState& state, Player* bot, uint32 now);
void UpdateTrashStand(TrashState& state, Player* bot);

bool HoldsTrashStand(PlayerbotAI* botAI);
bool GetTrashStep(PlayerbotAI* botAI, RsMiniboss::Walk& walk);
bool GetTrashStand(PlayerbotAI* botAI, RsMiniboss::Walk& walk);
bool IsTrashFrontMelee(PlayerbotAI* botAI);
}

#endif
