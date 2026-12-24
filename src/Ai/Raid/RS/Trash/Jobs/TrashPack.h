/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSTRASHPACK_H
#define PLAYERBOTS_RSTRASHPACK_H

#include <vector>

#include "TrashState.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace RsTrash
{
void TrackTrashPack(TrashState& state, Player* bot, Creature* unit, uint32 now);

std::vector<Creature*> TrashMobs(TrashState const& state, Player* bot);
bool IsTrashAreaHeld(PlayerbotAI* botAI);

bool OwnsTrashTargeting(PlayerbotAI* botAI);
Unit* GetTrashTarget(PlayerbotAI* botAI);
}

#endif
