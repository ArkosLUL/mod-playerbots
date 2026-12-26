/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCTWINVALKYRCASTS_H
#define PLAYERBOTS_TOCTWINVALKYRCASTS_H

#include "TwinValkyrCommon.h"

namespace ToCTwinValkyr
{
struct TwinValkyrState;

bool InterruptsPact(Player* bot);
bool InterruptPact(Player* bot);

void UpdateOrbCover(TwinValkyrState& state);
char const* OrbCoverSpell(Player* bot);
bool CastOrbCover(Player* bot);
inline bool SavesOrbCover(Player* bot) { return FightOf(bot).pull.engaged; }
}

#endif
