/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSZARITHRIANTANKS_H
#define PLAYERBOTS_RSZARITHRIANTANKS_H

#include <vector>

#include "ZarithrianState.h"

class Creature;
class Player;
class PlayerbotAI;
struct RsRedirect;
struct RsYield;

namespace RsZarithrian
{
void SeatZarithrianTanks(ZarithrianState& state, Player* bot, Creature* boss, std::vector<Player*> const& members,
                         uint32 now);
void UpdateZarithrianYield(ZarithrianState& state, Player* bot, Creature* boss);

bool HoldsZarithrianAlone(ZarithrianState const& state, Player* tank);
Creature* ZarithrianLooseAdd(ZarithrianState const& state, Player* tank, Creature* boss);

Creature* GetZarithrianTaunt(PlayerbotAI* botAI);
bool GetZarithrianYield(PlayerbotAI* botAI, RsYield& yield);
bool GetZarithrianRedirect(PlayerbotAI* botAI, RsRedirect& redirect);
bool IsZarithrianRedirecting(PlayerbotAI* botAI);
}

#endif
