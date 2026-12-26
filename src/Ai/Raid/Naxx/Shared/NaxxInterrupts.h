/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_NAXXINTERRUPTS_H
#define _PLAYERBOT_NAXXINTERRUPTS_H

#include "Define.h"
#include <string>
#include <vector>

class Player;
class Unit;

namespace Naxxramas
{
uint32 ReadyKick(Player* member, Unit* target);
uint32 KickCooldown(uint32 spellId);

extern std::vector<std::string> const CLASS_KICKS;
}

#endif
