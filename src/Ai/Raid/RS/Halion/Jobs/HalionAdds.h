/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONADDS_H
#define PLAYERBOTS_RSHALIONADDS_H

#include "HalionState.h"
#include <vector>

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace RsHalion
{
void UpdateAdds(HalionState& state, Player* bot, uint32 now);

bool CollectsEmbers(HalionState const& state, Player const* player);
bool IsStrayEmber(HalionState const& state, HalionSighting const& ember);
bool InfernoComes(HalionState const& state, Player const* tank, uint32 now);
Creature* LooseInferno(HalionState const& state, Player* bot, uint32 now);
float InfernoLandsIn(HalionState const& state, uint32 now);

Creature* PickAdd(HalionState const& state, Player* bot, uint32 now);
Creature* PickStrayEmber(HalionState const& state, Player* bot);
std::vector<Point> HalionPileAt(PlayerbotAI* botAI);
bool GetHalionDecay(PlayerbotAI* botAI, uint32& spellId, Position& spot);
bool FeedsLeftEmbers(PlayerbotAI* botAI, Unit* target, bool several, bool atSelf);
bool HalionAreaTauntDue(PlayerbotAI* botAI);
bool SparesHalionInferno(PlayerbotAI* botAI);
std::vector<Circle> InfernosTooNear(HalionState const& state, Player* shooter, uint32 now);
}

#endif
