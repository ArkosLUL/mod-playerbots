/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSBALTHARUSCOMMON_H
#define PLAYERBOTS_RSBALTHARUSCOMMON_H

#include "Define.h"
#include "Position.h"

class Creature;
class PlayerbotAI;
class Unit;

namespace RsBaltharus
{
constexpr uint32 SPELL_BAL_BLADE_TEMPEST = 75125;
constexpr uint32 SPELL_BAL_SIPHONED_MIGHT = 74507;

constexpr uint32 BAL_DUTY_BOSS = 1;
constexpr uint32 BAL_DUTY_CLONE = 2;
constexpr uint32 BAL_DUTY_WAIT = 3;
constexpr uint32 BAL_DUTY_FREE = 4;

constexpr float BAL_MELEE_REACH = 16.0f;

inline Position const BAL_SPAWN = Position(3153.06f, 389.49f, 86.26f);

Creature* GetBaltharus(PlayerbotAI* botAI);
bool IsBaltharusLive(PlayerbotAI* botAI);
bool IsBaltharusUnit(Unit* unit);
}

#endif
