/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSSAVIANAPLACES_H
#define PLAYERBOTS_RSSAVIANAPLACES_H

#include <vector>

#include "SavianaState.h"

class Creature;
class Player;
class PlayerbotAI;

namespace RsSaviana
{
inline Position const SAV_STACK = Position(3152.4f, 619.4f, 78.6f);

void DealSavianaPlaces(SavianaState& state, std::vector<Player*> const& members);
void UpdateSavianaStand(SavianaState& state, Player* bot, Creature* boss);

bool SavianaPlaceSpot(SavianaState const& state, Player* bot, Position& spot);
bool HoldsSavianaStand(PlayerbotAI* botAI);
bool GetSavianaRun(PlayerbotAI* botAI, RsMiniboss::Walk& walk);
bool GetSavianaSideStep(PlayerbotAI* botAI, RsMiniboss::Walk& walk);
bool GetSavianaStand(PlayerbotAI* botAI, RsMiniboss::Walk& walk);
bool IsSavianaFrontMelee(PlayerbotAI* botAI);
}

#endif
