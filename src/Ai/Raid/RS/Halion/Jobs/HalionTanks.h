/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONTANKS_H
#define PLAYERBOTS_RSHALIONTANKS_H

#include <string>
#include <vector>

#include "HalionState.h"

class Player;
class PlayerbotAI;
class Unit;

namespace RsHalion
{
void UpdateExternals(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now);
void CallHumanTanks(HalionState& state, Player* sender, std::vector<Player*> const& members, uint32 now);

uint32 GetHalionTankDefensive(PlayerbotAI* botAI, char const* noteKind);
bool IsHalionTankDefensiveHeld(PlayerbotAI* botAI);

bool HasExternal(Player* tank);
bool CanSacrifice(Player* helper);
Player* GetHalionExternalTarget(PlayerbotAI* botAI, std::string& spell);
Player* GetHalionPreHealTarget(PlayerbotAI* botAI, std::string& spell);
}

#endif
