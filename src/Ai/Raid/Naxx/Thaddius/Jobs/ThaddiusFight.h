/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_THADDIUSFIGHT_H
#define _PLAYERBOT_THADDIUSFIGHT_H

#include "NaxxFight.h"
#include <optional>
#include <vector>

namespace NaxxThaddius
{
using namespace Naxxramas;

enum class Phase : uint8
{
    None = 0,
    Adds = 1,
    Crossing = 2,
    Thaddius = 3
};

enum class Side : uint8
{
    None = 0,
    Stalagg = 1,
    Feugen = 2
};

struct FightView
{
    Phase phase = Phase::None;
    Creature* boss = nullptr;
    Creature* stalagg = nullptr;
    Creature* feugen = nullptr;
    std::optional<uint32> shiftInMs;
    std::optional<Unit*> pick;
};

FightView& ViewOf(Player* bot);
void ForgetView(Player* bot);

bool Fighting(Player* bot);
bool InPhase(Player* bot, Phase phase);
bool InRoom(Player* player);

Creature* AddOf(Player* bot, Side side);
Player* BossTank(Player* bot);
bool IsFightUnit(Unit* unit);
}

#endif
