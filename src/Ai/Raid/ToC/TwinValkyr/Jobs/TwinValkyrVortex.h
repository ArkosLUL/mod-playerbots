/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCTWINVALKYRVORTEX_H
#define PLAYERBOTS_TOCTWINVALKYRVORTEX_H

#include "RaidDefensive.h"
#include "TwinValkyrCommon.h"

namespace ToCTwinValkyr
{
Spell* RunningSpell(Creature* twin, uint32 spellId);
bool VortexWalkFits(Player* bot, float walk);
RaidPersonalPick VortexDefensive(Player* bot);
bool CastVortexDefensive(Player* bot);
}

#endif
