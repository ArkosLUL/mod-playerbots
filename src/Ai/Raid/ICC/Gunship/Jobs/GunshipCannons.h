/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCGUNSHIPCANNONS_H
#define PLAYERBOTS_ICCGUNSHIPCANNONS_H

#include "GunshipState.h"

namespace IccGunship
{
bool GsbWantsCannon(PlayerbotAI* botAI);
Creature* GsbOwnCannon(GsbState const& state, Player* bot);
Position GsbBesideCannon(Player* bot, Creature* cannon);
bool GsbSeatFirst(PlayerbotAI* botAI);
void UpdateSeatRush(PlayerbotAI* botAI, GsbState& state, GsbSide const& side, uint32 now);
Unit* GsbCannonTarget(PlayerbotAI* botAI, Unit* cannon);
}

#endif
