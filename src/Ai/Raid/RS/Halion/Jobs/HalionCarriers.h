/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONCARRIERS_H
#define PLAYERBOTS_RSHALIONCARRIERS_H

#include <vector>

#include "HalionState.h"

class Player;
class PlayerbotAI;
class Unit;

namespace RsHalion
{
void UpdateCarriers(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now);
void UpdateFreedom(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now);

HalionCarrier const* CarrierOf(HalionState const& state, Player const* player);
bool IsLateCarrier(HalionCarrier const& carrier, uint32 now);
bool IsOverdueCarrier(HalionCarrier const& carrier, uint32 now);
bool AwaitsHealth(HalionCarrier const& carrier, Player* player);
bool HealsHimself(HalionState const& state, Player* player);

Player* GetHalionDispelTarget(PlayerbotAI* botAI);
char const* HalionDispelName(Player* player);
bool IsHalionCureEarly(PlayerbotAI* botAI, Unit* target);
Player* GetHalionFreedomTarget(PlayerbotAI* botAI);
}

#endif
