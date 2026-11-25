/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSADRAKESCOMMON_H
#define PLAYERBOTS_ICCSINDRAGOSADRAKESCOMMON_H

#include "ICCSindragosaAddsCommon.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;

namespace IccSindragosa
{
constexpr uint8 DRAKE_COUNT = 2;
constexpr char const* DRAKE_NAMES[DRAKE_COUNT] = {"rimefang", "spinestalker"};
constexpr uint8 RIMEFANG = 0;
constexpr uint8 SPINESTALKER = 1;

Creature* DrakeUnit(Player* bot, uint8 index);
int DrakeIndex(Unit* unit);
bool IsDrake(Unit* unit);
Creature* FightingDrake(Player* bot, uint8 index);
bool RimefangUp(Creature* rimefang);
Creature* FocusDrake(PlayerbotAI* botAI);

Creature* GetSgDrake(PlayerbotAI* botAI);
bool IsSgDrakesLive(PlayerbotAI* botAI);
}

#endif
