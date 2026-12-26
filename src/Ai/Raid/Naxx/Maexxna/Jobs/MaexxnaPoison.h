/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_MAEXXNAPOISON_H
#define _PLAYERBOT_MAEXXNAPOISON_H

#include "MaexxnaFight.h"

namespace NaxxMaexxna
{
inline constexpr uint32 SPELL_ABOLISH_POISON = 2893;

Player* PoisonedPatient(Player* bot);
Unit* AbolishPatient(Player* bot);

bool IsTotemShaman(Player* bot);
std::optional<Stand> TotemStand(Player* bot);
bool TotemDue(Player* bot);
}

#endif
