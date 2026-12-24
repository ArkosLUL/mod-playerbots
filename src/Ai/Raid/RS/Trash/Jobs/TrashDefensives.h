/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSTRASHDEFENSIVES_H
#define PLAYERBOTS_RSTRASHDEFENSIVES_H

#include "RaidBurstWindow.h"
#include "TrashState.h"

class Player;
class PlayerbotAI;
struct RsCast;

namespace RsTrash
{
void CallTrashHumanTanks(TrashState const& state, Player* sender);

bool GetTrashDefensive(PlayerbotAI* botAI, RsCast& cast);
bool IsTrashDefensiveHeld(PlayerbotAI* botAI);
RaidBurstWindow TrashBurst(PlayerbotAI* botAI);
}

#endif
