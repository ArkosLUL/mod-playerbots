/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_NAXXTANKS_H
#define _PLAYERBOT_NAXXTANKS_H

#include "Define.h"
#include <vector>

class Player;
class Unit;

namespace Naxxramas
{
uint32 ReadyTaunt(Player* bot, Unit* target);
uint32 SpellCooldownMs(uint32 spellId);
Player* StandInTank(std::vector<Player*> const& group);
}

#endif
