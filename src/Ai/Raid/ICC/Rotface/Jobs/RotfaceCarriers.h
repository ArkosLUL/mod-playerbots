/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCROTFACECARRIERS_H
#define PLAYERBOTS_ICCROTFACECARRIERS_H

#include "RotfaceState.h"

namespace IccRotface
{
bool CarrierWalks(Player* bot, RfState const& st);
Creature* CarrierTarget(Player* bot, RfState const& st, bool& big);
bool GetRfCarrierWalk(PlayerbotAI* botAI, Position& spot);
bool IsRfCarrierRush(PlayerbotAI* botAI, Position const& spot);
bool IsRfCarrierHeld(PlayerbotAI* botAI);
}

#endif
