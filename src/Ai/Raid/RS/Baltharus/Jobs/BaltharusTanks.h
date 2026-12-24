/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSBALTHARUSTANKS_H
#define PLAYERBOTS_RSBALTHARUSTANKS_H

#include <vector>

#include "BaltharusState.h"

class Creature;
class Player;
class PlayerbotAI;
struct RsYield;

namespace RsBaltharus
{
void SeatBaltharusTanks(BaltharusState& state, Player* bot, Creature* boss, std::vector<Player*> const& members,
                        uint32 now);
void UpdateBaltharusYield(BaltharusState& state, Player* bot, Creature* boss);

Creature* BaltharusUnitHeldBy(BaltharusState const& state, Player* tank, Creature* boss);
std::vector<Creature*> BaltharusClonesOf(BaltharusState const& state, Player* tank);

Creature* GetBaltharusTaunt(PlayerbotAI* botAI);
bool GetBaltharusYield(PlayerbotAI* botAI, RsYield& yield);
}

#endif
