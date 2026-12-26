/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_NAXXINTERRUPTS_H
#define _PLAYERBOT_NAXXINTERRUPTS_H

#include "Define.h"
#include <functional>
#include <string>
#include <vector>

class Player;
class Unit;

namespace Naxxramas
{
extern std::vector<std::string> const CLASS_INTERRUPTS;

bool CanPay(Player* member, uint32 spellId);
void CutCast(Player* member);

uint32 ReadyInterrupt(Player* member, Unit* target);
Player* NextInterrupter(Player* bot, Unit* target, std::function<bool(Player*)> const& mayAsk);
}

#endif
