/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSSAVIANACOMMON_H
#define PLAYERBOTS_RSSAVIANACOMMON_H

#include "Define.h"
#include "Position.h"

class Creature;
class PlayerbotAI;
class Unit;

namespace RsSaviana
{
constexpr uint32 SPELL_SAV_FLAME_BREATH_10 = 74403;
constexpr uint32 SPELL_SAV_FLAME_BREATH_25 = 74404;
constexpr uint32 SPELL_SAV_BLAST = 74456;
constexpr uint32 SPELL_SAV_ENRAGE = 78722;

constexpr uint32 SAV_PHASE_GROUND = 1;
constexpr uint32 SAV_PHASE_AIR = 2;

constexpr uint32 SAV_DUTY_BOSS = 1;
constexpr uint32 SAV_DUTY_SECOND = 2;

constexpr float SAV_MELEE_REACH = 10.0f;

inline Position const SAV_LANDING = Position(3151.07f, 636.44f, 78.7f);

Creature* GetSaviana(PlayerbotAI* botAI);
bool IsSavianaLive(PlayerbotAI* botAI);
bool IsSavianaAirborne(PlayerbotAI* botAI);
bool IsSavianaUnit(Unit* unit);
}

#endif
