/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSZARITHRIANCOMMON_H
#define PLAYERBOTS_RSZARITHRIANCOMMON_H

#include "Define.h"
#include "Position.h"

class Creature;
class PlayerbotAI;
class Unit;

namespace RsZarithrian
{
constexpr uint32 SPELL_ZAR_CLEAVE_ARMOR = 74367;
constexpr uint32 SPELL_ZAR_ROAR = 74384;

constexpr uint32 ZAR_PHASE_ALONE = 1;
constexpr uint32 ZAR_PHASE_ADDS = 2;
constexpr uint32 ZAR_PHASE_BURN = 3;

constexpr uint32 ZAR_DUTY_BOSS = 1;
constexpr uint32 ZAR_DUTY_ADDS = 2;

constexpr uint32 ZAR_ROAR_NONE = 0;
constexpr uint32 ZAR_ROAR_COMING = 1;
constexpr uint32 ZAR_ROAR_OVER = 2;

constexpr uint32 ZAR_SWAP_STACKS = 2;
constexpr float ZAR_MELEE_REACH = 16.0f;
constexpr float ZAR_BOSS_DRIFT = 15.0f;

inline Position const ZAR_BOSS_SPOT = Position(3014.0f, 530.0f, 89.2f);
inline Position const ZAR_TANK_SPOT = Position(3000.0f, 531.0f, 89.6f);
inline Position const ZAR_PLATFORM = Position(3010.0f, 531.0f, 89.3f);

Creature* FindZarithrian(PlayerbotAI* botAI);
Creature* GetZarithrian(PlayerbotAI* botAI);
bool IsZarithrianLive(PlayerbotAI* botAI);
bool IsZarithrianAtSpot(Creature* boss);
bool IsZarithrianUnit(Unit* unit);
}

#endif
