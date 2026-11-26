/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSVALNASPEARS_H
#define PLAYERBOTS_ICCSVALNASPEARS_H

#include <vector>

#include "SvalnaState.h"

class Item;

namespace IccSvalna
{
void Scan(SsState& st, Player* bot);
void AssignSpears(SsState& st, Player* bot, std::vector<Player*> const& members);
Creature* GetSsSpearToPull(PlayerbotAI* botAI);
Item* GetSsSpearToThrow(PlayerbotAI* botAI);
}

#endif
