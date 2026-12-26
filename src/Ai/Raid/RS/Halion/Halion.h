/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALION_H
#define PLAYERBOTS_RSHALION_H

#include "Define.h"

class Creature;

namespace RsHalion
{
void OnHalionCreatureUpdate(Creature* creature);
void OnHalionCast(Creature* caster, uint32 spellId);
}

#endif
