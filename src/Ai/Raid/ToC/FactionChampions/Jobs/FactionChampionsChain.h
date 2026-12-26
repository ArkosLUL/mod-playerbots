/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSCHAIN_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSCHAIN_H

#include "FactionChampionsState.h"
#include "Position.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace ToCFactionChampionsFight
{
struct GripOrder
{
    Unit* target = nullptr;
    Position stand;
    bool walkOnly = false;

    explicit operator bool() const { return target != nullptr; }
};

void CloseChain(GripChainState& chain);
void AdvanceChain(Player* bot, GripChainState& chain, uint32 now);
void StartChain(Player* bot, GripChainState& chain, Unit* target);

Creature* ChainTarget(Player* bot);
std::vector<ObjectGuid> ChainGuards(Player* bot);
bool ChainGuarded(Player* bot, Unit* champion);
bool HasChainLink(Player* bot);
GripOrder ChainGripOrder(Player* bot);

bool FactionChampionsChainReady(Player* bot);
bool FactionChampionsChainGripDue(PlayerbotAI* botAI);
}

#endif
