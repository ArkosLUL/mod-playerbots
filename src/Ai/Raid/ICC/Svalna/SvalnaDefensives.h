/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSVALNADEFENSIVES_H
#define PLAYERBOTS_ICCSVALNADEFENSIVES_H

#include "Define.h"

class PlayerbotAI;

namespace IccSvalna
{
uint32 GetSsTankDefensive(PlayerbotAI* botAI, char const* noteKind);
bool IsSsTankDefensiveHeld(PlayerbotAI* botAI);
}

#endif
