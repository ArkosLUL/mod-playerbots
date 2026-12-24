/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSZARITHRIANAPPROACH_H
#define PLAYERBOTS_RSZARITHRIANAPPROACH_H

#include "ZarithrianState.h"

class Creature;
class PlayerbotAI;
struct RsCast;

namespace RsZarithrian
{
void UpdateZarithrianApproach(ZarithrianState& state, PlayerbotAI* botAI, Creature* boss, uint32 now);
void TellZarithrianLane(ZarithrianState& state, PlayerbotAI* botAI, Creature* boss);

bool IsNearZarithrianRoom(PlayerbotAI* botAI);
bool IsKeptOffZarithrian(PlayerbotAI* botAI);
bool WaitsForZarithrianPull(PlayerbotAI* botAI);
bool GetZarithrianApproach(PlayerbotAI* botAI, RsMiniboss::Walk& walk);
bool GetZarithrianPull(PlayerbotAI* botAI, RsCast& cast);
}

#endif
