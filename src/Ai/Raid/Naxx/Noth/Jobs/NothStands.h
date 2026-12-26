/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_NOTHSTANDS_H
#define _PLAYERBOT_NOTHSTANDS_H

#include "NothFight.h"

namespace NaxxNoth
{
std::optional<Stand> Place(Player* bot);
bool HasPlace(Player* bot);
void NoteJob(Player* bot);
}

#endif
