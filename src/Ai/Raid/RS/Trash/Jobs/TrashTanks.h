/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSTRASHTANKS_H
#define PLAYERBOTS_RSTRASHTANKS_H

#include <vector>

#include "TrashState.h"

class Creature;
class Player;
class PlayerbotAI;
struct RsRedirect;

namespace RsTrash
{
void SeatTrashTanks(TrashState& state, Player* bot, std::vector<Player*> const& members, uint32 now);
bool OwnsTrashMob(TrashState const& state, Player* tank, Creature* mob);

Creature* GetTrashTaunt(PlayerbotAI* botAI);
bool GetTrashRedirect(PlayerbotAI* botAI, RsRedirect& redirect);
}

#endif
