/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONSNARE_H
#define PLAYERBOTS_RSHALIONSNARE_H

#include "Define.h"

class PlayerbotAI;

namespace RsHalion
{
uint32 GetHalionShift(PlayerbotAI* botAI);
bool RetakeForm(PlayerbotAI* botAI, uint32 spellId);
}

#endif
