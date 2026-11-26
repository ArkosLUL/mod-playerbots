/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCGUNSHIPCANNONS_H
#define PLAYERBOTS_ICCGUNSHIPCANNONS_H

#include "GunshipCommon.h"

namespace IccGunship
{
bool GsbWantsCannon(PlayerbotAI* botAI);
Creature* GsbFreeCannon(PlayerbotAI* botAI);
Unit* GsbCannonTarget(PlayerbotAI* botAI, Unit* cannon);
}

#endif
