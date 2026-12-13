/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCROTFACECARRIERS_H
#define PLAYERBOTS_ICCROTFACECARRIERS_H

#include <vector>

#include "RotfaceState.h"

namespace IccRotface
{
bool IsFirstCarrier(RfState const& st, Player* carrier, Creature* boss, std::vector<Player*> const& members);
bool CarrierWalks(Player* bot, RfState const& st);
Creature* CarrierTarget(Player* bot, RfState const& st, bool& big);
void UpdateFirstSpot(RfState& st, PlayerbotAI* botAI, Creature* boss);
bool CarrierWades(Player* bot, RfState const& st, Creature* boss);
bool GetRfCarrierWalk(PlayerbotAI* botAI, Position& spot);
bool IsRfCarrierSpotBound(PlayerbotAI* botAI);
bool IsRfCarrierCureHeld(PlayerbotAI* botAI);
bool IsRfCarrierRush(PlayerbotAI* botAI, Position const& spot);
bool IsRfCarrierHeld(PlayerbotAI* botAI);
}

#endif
