/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONAURAS_H
#define PLAYERBOTS_RSHALIONAURAS_H

#include <vector>

#include "HalionState.h"

class Player;
class PlayerbotAI;

namespace RsHalion
{
void UpdateAuras(HalionState& state, Player* bot, std::vector<Player*> const& members);

bool RunsHalionAura(Player* paladin, HalionRealm realm);
char const* GetHalionAura(PlayerbotAI* botAI);
bool IsHalionAuraHolder(PlayerbotAI* botAI);
bool JudgesHalionLight(PlayerbotAI* botAI);
}

#endif
