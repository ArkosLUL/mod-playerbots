/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSBALTHARUSPLACES_H
#define PLAYERBOTS_RSBALTHARUSPLACES_H

#include <vector>

#include "BaltharusState.h"

class Creature;
class Player;
class PlayerbotAI;

namespace RsBaltharus
{
constexpr uint32 BAL_RUN_NONE_FREE = 255;

void DealBaltharusPlaces(BaltharusState& state, std::vector<Player*> const& members);
void DealBaltharusRuns(BaltharusState& state, Player* bot, Creature* boss, std::vector<Player*> const& members);
void UpdateBaltharusStand(BaltharusState& state, Player* bot, Creature* boss);

bool HoldsBaltharusStand(PlayerbotAI* botAI);
bool GetBaltharusRun(PlayerbotAI* botAI, RsMiniboss::Walk& walk);
bool GetBaltharusStand(PlayerbotAI* botAI, RsMiniboss::Walk& walk);
bool IsBaltharusFrontMelee(PlayerbotAI* botAI);
}

#endif
