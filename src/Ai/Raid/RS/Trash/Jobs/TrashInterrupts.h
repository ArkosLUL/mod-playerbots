/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSTRASHINTERRUPTS_H
#define PLAYERBOTS_RSTRASHINTERRUPTS_H

#include <string>
#include <vector>

#include "TrashState.h"

class Player;
class PlayerbotAI;
struct RsCast;

namespace RsTrash
{
void TrackFlameWaves(TrashState& state, Player* bot, uint32 now);

std::vector<std::string> TrashInterruptNodes();
bool HoldsTrashInterrupts(PlayerbotAI* botAI);
bool GetTrashInterrupt(PlayerbotAI* botAI, RsCast& cast);
bool GetTrashDisarm(PlayerbotAI* botAI, RsCast& cast);
}

#endif
